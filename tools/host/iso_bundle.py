#!/usr/bin/env python3
"""Pull DATA.IMG out of an Infinit OS ISO for the host launcher."""
import os
import subprocess
import sys


def _extract(iso, dest):
    os.makedirs(os.path.dirname(os.path.abspath(dest)) or ".", exist_ok=True)
    part = dest + ".part"
    names = ["/DATA.IMG;1", "/DATA.IMG"]
    listed = subprocess.run(
        ["isoinfo", "-i", iso, "-f"],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        universal_newlines=True,
    )
    if listed.returncode == 0:
        for line in listed.stdout.splitlines():
            if "DATA.IMG" in line.upper() and line not in names:
                names.append(line.strip())
    for name in names:
        with open(part, "wb") as out:
            run = subprocess.run(["isoinfo", "-i", iso, "-x", name], stdout=out)
        if run.returncode == 0 and os.path.getsize(part) >= 512:
            with open(part, "rb") as fh:
                magic = fh.read(4)
            if magic == b"IFS2":
                os.replace(part, dest)
                return dest
    if os.path.exists(part):
        os.remove(part)
    return ""


def ensure_data(iso, dest):
    if os.path.isfile(dest) and os.path.getsize(dest) >= 512:
        with open(dest, "rb") as fh:
            if fh.read(4) == b"IFS2":
                return dest
    return _extract(iso, dest)


def main(argv):
    if len(argv) == 4 and argv[1] == "ensure-data":
        got = ensure_data(argv[2], argv[3])
        if not got:
            return 1
        print(got)
        return 0
    sys.stderr.write("usage: iso_bundle.py ensure-data ISO DEST\n")
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv))
