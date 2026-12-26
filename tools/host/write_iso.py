#!/usr/bin/env python3
"""Build the infinit OS distribution ISO.

El Torito 1.44 MB floppy (the MBR + kernel), the 8 MB HDD image, and a
seeded IFS2 DATA.IMG so one disc carries the boot path and the filesystem.
"""
import argparse
import datetime
import os
import shutil
import struct
import subprocess
import sys
import tempfile

SECTOR = 512
FLOPPY_BYTES = 1474560  # 80 * 2 * 18
DATA_BYTES = 64 * 1024 * 1024
NAME_MAX = 39


def pass_hash(plain):
    h = 5381
    for ch in "infinit-0.0003-auth" + plain:
        h = ((h << 5) + h + ord(ch)) & 0xFFFFFFFF
    return h ^ 0xA5A5C3C3


class IFS2(object):
    """On-disk IFS2. Matches boot/ifs.c: super at 0, root at 8, files after 16."""

    def __init__(self, sectors):
        self.total = sectors
        self.image = bytearray(sectors * SECTOR)
        self.free = 16
        self.root = 8
        self.dirs = {8: bytearray(8 * SECTOR)}
        self.by_path = {"/": 8}

    def alloc(self, n):
        if self.free + n > self.total:
            raise RuntimeError("IFS2 full")
        lba = self.free
        self.free += n
        return lba

    def _dent(self, dir_lba, name, lba, size, secs, flags):
        blob = self.dirs[dir_lba]
        raw = name.encode("utf-8")[:NAME_MAX]
        for off in range(0, len(blob), 64):
            if blob[off] != 0:
                continue
            blob[off : off + len(raw)] = raw
            struct.pack_into("<IIIHH", blob, off + 40, lba, 0, size, secs & 0xFFFF, flags)
            blob[off + 56] = (secs >> 16) & 0xFF
            blob[off + 57] = (secs >> 24) & 0xFF
            return
        raise RuntimeError("directory full: " + name)

    def mkdir(self, parent, name):
        lba = self.alloc(4)
        self.dirs[lba] = bytearray(4 * SECTOR)
        self._dent(parent, name, lba, 0, 4, 2)
        return lba

    def put(self, parent, name, data):
        if isinstance(data, str):
            data = data.encode("utf-8")
        n = len(data)
        secs = max(1, (n + SECTOR - 1) // SECTOR)
        lba = self.alloc(secs)
        buf = bytearray(secs * SECTOR)
        buf[:n] = data
        start = lba * SECTOR
        self.image[start : start + len(buf)] = buf
        self._dent(parent, name, lba, n, secs, 1)

    def ensure(self, path):
        path = "/" + path.strip("/")
        if path == "/":
            return self.root
        cur = self.root
        built = ""
        for part in path.strip("/").split("/"):
            built += "/" + part
            if built in self.by_path:
                cur = self.by_path[built]
                continue
            cur = self.mkdir(cur, part)
            self.by_path[built] = cur
        return cur

    def add_file(self, path, data):
        path = path.strip("/")
        if "/" in path:
            parent, name = path.rsplit("/", 1)
            dest = self.ensure(parent)
        else:
            dest, name = self.root, path
        self.put(dest, name, data)

    def finish(self):
        for lba, blob in self.dirs.items():
            start = lba * SECTOR
            self.image[start : start + len(blob)] = blob
        superblock = bytearray(SECTOR)
        superblock[0:4] = b"IFS2"
        struct.pack_into("<IIIIIIIII", superblock, 4,
                         2, self.total, 0, self.root, 0, 8, self.free, 0, 0)
        # base_lo/base_hi/nhole stay 0. Layout of the pack:
        # 4 ver, 8 total_lo, 12 total_hi, 16 root_lo, 20 root_hi,
        # 24 root_secs, 28 free_lo, 32 free_hi. base follows at 36.
        self.image[0:SECTOR] = superblock
        return self.image


def ok_name(name):
    if not name or name in (".", ".."):
        return ""
    if name.startswith(".") or name.startswith("~"):
        return ""
    out = []
    for ch in name:
        if ch in "/ ":
            ch = "_"
        if ord(ch) < 32 or ord(ch) == 127:
            continue
        out.append(ch)
    name = "".join(out)[:NAME_MAX]
    if not name or name in (".", ".."):
        return ""
    return name


def seed_tree(fs, host_dir, guest_dir):
    if not os.path.isdir(host_dir):
        return 0
    n = 0
    for dirpath, dirnames, filenames in os.walk(host_dir):
        dirnames[:] = [d for d in dirnames if ok_name(d)]
        rel = os.path.relpath(dirpath, host_dir)
        base = guest_dir if rel == "." else guest_dir.rstrip("/") + "/" + rel.replace(os.sep, "/")
        for fn in filenames:
            leaf = ok_name(fn)
            if not leaf:
                continue
            src = os.path.join(dirpath, fn)
            if not os.path.isfile(src):
                continue
            if os.path.getsize(src) > 8 * 1024 * 1024:
                continue
            with open(src, "rb") as fh:
                data = fh.read()
            dest = leaf if base in ("", "/") else base.strip("/") + "/" + leaf
            fs.add_file(dest, data)
            n += 1
    return n


def build_filesystem(root, dest):
    sectors = DATA_BYTES // SECTOR
    fs = IFS2(sectors)
    n = 0
    n += seed_tree(fs, os.path.join(root, "guest", "scripts"), "/scripts")
    n += seed_tree(fs, os.path.join(root, "guest", "custom"), "/custom")
    n += seed_tree(fs, os.path.join(root, "guest", "demos"), "/demos")
    n += seed_tree(fs, os.path.join(root, "guest", "root"), "/")
    n += seed_tree(fs, os.path.join(root, "docs"), "/docs")
    n += seed_tree(fs, os.path.join(root, "boot"), "/boot")
    fs.add_file("readme", "infinit OS 0.0003 64-bit\n")
    fs.add_file("VERSION", "infinit os 0.0003\n")
    fs.ensure("users/root/home/software")
    fs.add_file("users/root/admin", "1\n")
    fs.add_file("users/root/pass", "H:%08x\n" % pass_hash("root"))
    fs.add_file("users/root/home/software/readme",
                "software for this user lives here\n")
    blob = fs.finish()
    with open(dest, "wb") as fh:
        fh.write(blob)
    return n


def list_names(image, lba, secs):
    blob = image[lba * SECTOR : (lba + secs) * SECTOR]
    found = []
    for off in range(0, len(blob), 64):
        if blob[off] == 0:
            continue
        name = blob[off:off + 40].split(b"\0", 1)[0].decode("utf-8", "replace")
        lba_lo, _hi, size, secs_lo, flags = struct.unpack_from("<IIIHH", blob, off + 40)
        secs_n = secs_lo | (blob[off + 56] << 16) | (blob[off + 57] << 24)
        found.append((name, lba_lo, size, secs_n, flags))
    return found


def assert_seed(path):
    with open(path, "rb") as fh:
        image = fh.read(64 * 1024)
        fh.seek(0)
        magic = fh.read(4)
    if magic != b"IFS2":
        raise SystemExit("DATA.IMG is not IFS2")
    with open(path, "rb") as fh:
        image = fh.read()
    root = list_names(image, 8, 8)
    names = [item[0] for item in root]
    for need in ("readme", "scripts", "custom", "docs", "boot", "users"):
        if need not in names:
            raise SystemExit("IFS2 root missing " + need)
    return names


def floppy_from(boot_img, secs, dest):
    need = (secs + 1) * SECTOR
    with open(boot_img, "rb") as fh:
        raw = fh.read(need)
    if len(raw) < need:
        raise SystemExit("boot image shorter than kernel")
    if raw[0x1B0:0x1B3] != b"TPB" or raw[510:512] != b"\x55\xaa":
        raise SystemExit("boot image has no Infinit MBR")
    ksecs = raw[0x1B4] | (raw[0x1B5] << 8)
    if ksecs != secs:
        raise SystemExit("kernel sector count %s != %s" % (ksecs, secs))
    if need > FLOPPY_BYTES:
        raise SystemExit("kernel does not fit a 1.44 MB El Torito floppy")
    image = bytearray(FLOPPY_BYTES)
    image[:need] = raw
    # Partition length = floppy sectors minus the MBR, same as the last DVD.
    struct.pack_into("<I", image, 0x1CA, (FLOPPY_BYTES // SECTOR) - 1)
    with open(dest, "wb") as fh:
        fh.write(image)


def copy_tree(src, dst):
    if not os.path.isdir(src):
        return
    os.makedirs(dst, exist_ok=True)
    for dirpath, dirnames, filenames in os.walk(src):
        dirnames[:] = [d for d in dirnames if not d.startswith(".")]
        rel = os.path.relpath(dirpath, src)
        target = dst if rel == "." else os.path.join(dst, rel)
        os.makedirs(target, exist_ok=True)
        for fn in filenames:
            if fn.startswith(".") or fn.startswith("~"):
                continue
            s = os.path.join(dirpath, fn)
            if os.path.isfile(s):
                shutil.copy2(s, os.path.join(target, fn))


def write_readme(path, title):
    text = """infinit OS release ISO
%s
=============================================
BOOT.IMG / FLOPPY.IMG  - El Torito boot image (kernel + MBR)
DATA.IMG              - seeded IFS2 disk (scripts, docs, custom, users)
scripts/ custom/ docs/ boot/  - same tree on the CD

DVD:  burn this .iso (BIOS/CSM, AHCI, USB legacy on)
USB:  dd the boot .img  (./write-usb /dev/sdX). Do not dd this ISO.
QEMU: ./infinit iso-boot
      ./infinit path/to/this.iso   extracts DATA.IMG once

Login: root / root
""" % title
    with open(path, "w") as fh:
        fh.write(text)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--boot-img", required=True)
    ap.add_argument("--body", default="")
    ap.add_argument("--secs", type=int, required=True)
    ap.add_argument("--title", default="infinitos0.0003")
    ap.add_argument("--label", default="INFINITOS0.0003")
    ap.add_argument("--stage", default="")
    ap.add_argument("--data-img", default="")
    args = ap.parse_args()
    root = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
    if not os.path.isfile(args.boot_img):
        raise SystemExit("missing boot image")
    if not shutil.which("genisoimage") and not shutil.which("mkisofs"):
        raise SystemExit("need genisoimage or mkisofs")
    tool = shutil.which("genisoimage") or shutil.which("mkisofs")

    os.makedirs(os.path.dirname(os.path.abspath(args.out)) or ".", exist_ok=True)
    data_path = args.data_img or os.path.join(os.path.dirname(args.out), "DATA.IMG")
    keep = os.environ.get("INF_NO_RESEED", "")
    already = False
    if keep and os.path.isfile(data_path) and os.path.getsize(data_path) >= SECTOR:
        with open(data_path, "rb") as fh:
            already = fh.read(4) == b"IFS2"
    if not already:
        nfiles = build_filesystem(root, data_path)
        names = assert_seed(data_path)
        print("IFS2 %s  (%s files, root: %s)" % (data_path, nfiles, " ".join(names)))
    else:
        print("IFS2 kept %s" % data_path)

    stage = tempfile.mkdtemp(prefix="infinit-iso-")
    try:
        floppy_from(args.boot_img, args.secs, os.path.join(stage, "FLOPPY.IMG"))
        shutil.copy2(args.boot_img, os.path.join(stage, "BOOT.IMG"))
        shutil.copy2(data_path, os.path.join(stage, "DATA.IMG"))
        write_readme(os.path.join(stage, "README.TXT"), args.title)
        with open(os.path.join(stage, "TITLE.TXT"), "w") as fh:
            fh.write(args.title + "\n")
        with open(os.path.join(stage, "VERSION"), "w") as fh:
            fh.write("infinit os 0.0003\n")
        # Live tree wins. A prebuilt stage fills anything the tree does not have.
        copy_tree(os.path.join(root, "guest", "scripts"), os.path.join(stage, "scripts"))
        copy_tree(os.path.join(root, "guest", "custom"), os.path.join(stage, "custom"))
        copy_tree(os.path.join(root, "guest", "demos"), os.path.join(stage, "demos"))
        copy_tree(os.path.join(root, "guest", "root"), os.path.join(stage, "guest-root"))
        copy_tree(os.path.join(root, "docs"), os.path.join(stage, "docs"))
        copy_tree(os.path.join(root, "boot"), os.path.join(stage, "boot"))
        if args.stage and os.path.isdir(args.stage):
            for leaf in os.listdir(args.stage):
                src = os.path.join(args.stage, leaf)
                dst = os.path.join(stage, leaf)
                if os.path.isdir(src) and not os.path.isdir(dst):
                    copy_tree(src, dst)
        cmd = [
            tool,
            "-o", args.out,
            "-V", args.label[:32],
            "-A", args.title[:128],
            "-p", args.title[:128],
            "-sysid", "LINUX",
            "-iso-level", "3",
            "-l",
            "-b", "FLOPPY.IMG",
            "-c", "BOOT.CAT",
            "-pad",
            stage,
        ]
        run = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True)
        if run.returncode != 0:
            sys.stderr.write(run.stderr)
            raise SystemExit("genisoimage failed")
        if run.stderr:
            # genisoimage writes the size summary on stderr
            line = run.stderr.strip().splitlines()[-1]
            print(line)
    finally:
        shutil.rmtree(stage, ignore_errors=True)

    if not os.path.isfile(args.out) or os.path.getsize(args.out) < FLOPPY_BYTES:
        raise SystemExit("ISO missing")
    print("ISO %s  (%s bytes)  %s" % (
        args.out, os.path.getsize(args.out),
        datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")))
    return 0


if __name__ == "__main__":
    sys.exit(main() or 0)
