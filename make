#!/usr/bin/env bash
# Build infinit OS disk image + ISO. Version from VERSION (default 0.0003).
set -e
export LC_ALL=C
here=$(cd "$(dirname "$0")" && pwd)
# last field of VERSION line, e.g. "infinit os 0.0003" → 0.0003
ver=$(awk '{print $NF}' "$here/VERSION" 2>/dev/null || echo 0.0003)
ver=${ver:-0.0003}
# Per-version build folder: dist/builds/0.0001|0.0002|0.0003
build_dir="$here/dist/builds/${ver}"
mkdir -p "$build_dir" "$here/dist/images"
# ISO / product title (user-facing): infinitos0.0003 — suite can override
iso_title=${INFINIT_ISO_TITLE:-infinitos${ver}}
# ISO9660 volume id (uppercase, safe chars) — INFINIT_ISO_LABEL wins when set
if [[ -n ${INFINIT_ISO_LABEL:-} ]]; then
  iso_label=$(printf '%s' "$INFINIT_ISO_LABEL" | tr 'a-z' 'A-Z' | tr -c 'A-Z0-9_.' '_' | cut -c1-32)
else
  iso_label=$(printf '%s' "$iso_title" | tr 'a-z' 'A-Z' | tr -c 'A-Z0-9_.' '_' | cut -c1-32)
fi
iso_label=${iso_label:-INFINITOS}
out=${1:-"$build_dir/infinit-os-${ver}.img"}
cc=$(command -v cc || command -v gcc)
as=$(command -v as)
ld=$(command -v ld)
objcopy=$(command -v objcopy)
dd=$(command -v dd)
[[ -n "$cc" && -n "$as" && -n "$ld" && -n "$objcopy" && -n "$dd" ]] || {
  echo "need cc as ld objcopy dd" >&2
  exit 1
}
work=$(mktemp -d /tmp/infinit-os.XXXXXX)
trap 'rm -rf "$work"' EXIT
"$as" --32 -o "$work/mbr.o" "$here/boot/mbr.S"
"$ld" -m elf_i386 -Ttext 0x7c00 --oformat binary -o "$work/mbr.bin" "$work/mbr.o"
sz=$(wc -c < "$work/mbr.bin")
[[ "$sz" -eq 512 ]] || { echo "mbr $sz"; exit 1; }
cflags="-O2 -ffreestanding -fno-stack-protector -fno-builtin -nostdlib -mno-red-zone -fno-pic -fno-pie -I$here/boot"
# Optional fmath arena knobs (build-time full control):
#   INF_FMATH_BYTES=8388608 INF_FMATH_DIGITS=2000000 INF_FMATH_DIV=80 INF_FMATH_BASE=0x04800000 ./make
[[ -n ${INF_FMATH_BYTES:-} ]] && cflags="$cflags -DFMATH_BYTES=${INF_FMATH_BYTES}"
[[ -n ${INF_FMATH_DIGITS:-} ]] && cflags="$cflags -DFMATH_MAX_DIGITS=${INF_FMATH_DIGITS}"
[[ -n ${INF_FMATH_DIV:-} ]] && cflags="$cflags -DFMATH_DIV_SIG=${INF_FMATH_DIV}"
[[ -n ${INF_FMATH_BASE:-} ]] && cflags="$cflags -DFMATH_BASE=${INF_FMATH_BASE}"
[[ -n ${INF_FMATH_CHUNK:-} ]] && cflags="$cflags -DFMATH_CHUNK=${INF_FMATH_CHUNK}"
# Identity-map size in bytes (2 MiB pages). Tables live above the stack.
#   INF_PAGE_BYTES=8589934592 ./make    # 8 GiB
#   INF_PAGE_BYTES=4294967296 ./make    # 4 GiB (default)
[[ -n ${INF_PAGE_BYTES:-} ]] && cflags="$cflags -DPAGE_MAP_BYTES=${INF_PAGE_BYTES}"
# Module selection from infinit-build (dist/modules.env). Missing file = all on.
mod_env="$here/dist/modules.env"
if [[ -f $mod_env ]]; then
  # shellcheck disable=SC1090
  . "$mod_env"
fi
mod_on() {
  local key="INF_MOD_$1"
  local val="${!key-1}"
  case "$val" in
    0|false|off|no|NO|False|Off) return 1 ;;
    *) return 0 ;;
  esac
}
compile_c_mod() {
  # $1=id  $2=boot relative source (.c)  $3=extra cflags
  local id=$1 src=$2 extra=${3:-}
  if mod_on "$id"; then
    "$cc" $cflags $extra -c -o "$work/$id.o" "$here/boot/$src"
  else
    echo "module $id: stub (disabled in suite)"
    "$cc" $cflags -c -o "$work/$id.o" "$here/tools/host/stubs/${id}_stub.c"
  fi
}
"$cc" $cflags -c -o "$work/entry.o" "$here/boot/entry.S"
"$cc" $cflags -c -o "$work/bones.o" "$here/boot/bones.S"
"$cc" $cflags -c -o "$work/kernel.o" "$here/boot/kernel.c"
# fmath + defaults are required (always real objects)
"$cc" $cflags -mno-sse -mno-sse2 -c -o "$work/fmath.o" "$here/boot/fmath.c"
"$cc" $cflags -c -o "$work/defaults.o" "$here/boot/defaults.c"
"$cc" $cflags -c -o "$work/auth.o" "$here/boot/auth.c"
"$cc" $cflags -c -o "$work/delithium.o" "$here/boot/delithium.c"
"$cc" $cflags -c -o "$work/ahci.o" "$here/boot/ahci.c"
"$cc" $cflags -c -o "$work/ifs.o" "$here/boot/ifs.c"
compile_c_mod png png.c
compile_c_mod house house.c
compile_c_mod net net.c
compile_c_mod mouse mouse.c
compile_c_mod mail mail.c
compile_c_mod repo repo.c
compile_c_mod cable cable.c
compile_c_mod sound sound.c
python3 - "$work/mbr.bin" "$work/mbr_blob.c" << 'PY'
import pathlib, sys
b = pathlib.Path(sys.argv[1]).read_bytes()
if len(b) != 512:
    raise SystemExit("mbr blob")
vals = ",".join(str(x) for x in b)
pathlib.Path(sys.argv[2]).write_text(
    "const unsigned char mbr_embed[512]={%s};\n" % vals)
PY
"$cc" $cflags -c -o "$work/mbr_blob.o" "$work/mbr_blob.c"
"$cc" $cflags -c -o "$work/paging.o" "$here/boot/paging.c"
"$ld" -nostdlib -no-pie -static -T "$here/boot/kernel.ld" -o "$work/kernel.elf" \
  "$work/entry.o" "$work/bones.o" "$work/kernel.o" "$work/fmath.o" "$work/defaults.o" "$work/auth.o" "$work/delithium.o" "$work/ahci.o" "$work/ifs.o" \
  "$work/png.o" "$work/house.o" "$work/net.o" "$work/mouse.o" "$work/mail.o" "$work/repo.o" "$work/cable.o" "$work/sound.o" "$work/paging.o" "$work/mbr_blob.o"
"$objcopy" -O binary "$work/kernel.elf" "$work/kernel.bin"
ks=$(wc -c < "$work/kernel.bin")
secs=$(( (ks + 511) / 512 ))
need=$(( secs * 512 - ks ))
if (( need > 0 )); then
  dd if=/dev/zero bs=1 count=$need of="$work/pad" status=none 2>/dev/null || dd if=/dev/zero bs=1 count=$need of="$work/pad" 2>/dev/null
  cat "$work/kernel.bin" "$work/pad" > "$work/body.bin"
else
  cp "$work/kernel.bin" "$work/body.bin"
fi
cp "$work/mbr.bin" "$work/mbr.p"
# Patch kernel sector count at 0x1b4 (436)
lo=$(( secs & 255 )); hi=$(( (secs >> 8) & 255 ))
printf '%b' "$(printf '\\%03o\\%03o' "$lo" "$hi")" | dd of="$work/mbr.p" bs=1 seek=436 conv=notrunc status=none 2>/dev/null || true
# 8 MiB image = 16384 sectors; partition starts at LBA 1 → length 16383
# (old 65535 lied about size and broke El Torito / BIOS INT13 on CD boot)
disk_secs=16384
part_len=$(( disk_secs - 1 ))
b0=$(( part_len & 255 ))
b1=$(( (part_len >> 8) & 255 ))
b2=$(( (part_len >> 16) & 255 ))
b3=$(( (part_len >> 24) & 255 ))
printf '%b' "$(printf '\\%03o\\%03o\\%03o\\%03o' "$b0" "$b1" "$b2" "$b3")" \
  | dd of="$work/mbr.p" bs=1 seek=458 conv=notrunc status=none 2>/dev/null || true
dd if=/dev/zero of="$work/disk.img" bs=512 count=$disk_secs status=none 2>/dev/null \
  || dd if=/dev/zero of="$work/disk.img" bs=512 count=$disk_secs
dd if="$work/mbr.p" of="$work/disk.img" conv=notrunc status=none 2>/dev/null || dd if="$work/mbr.p" of="$work/disk.img" conv=notrunc
dd if="$work/body.bin" of="$work/disk.img" bs=512 seek=1 conv=notrunc status=none 2>/dev/null || dd if="$work/body.bin" of="$work/disk.img" bs=512 seek=1 conv=notrunc
cp "$work/disk.img" "$out"
# 64 MiB SATA data disk (IFS formatted on first boot if empty)
data=${out%.img}-data.img
if [[ ! -f "$data" ]]; then
  dd if=/dev/zero of="$data" bs=1048576 count=64 status=none 2>/dev/null || \
    dd if=/dev/zero of="$data" bs=1048576 count=64
fi
echo "infinit OS $ver  $out  ($secs kernel sectors)"
echo "sata data  $data"
iso=${out%.img}.iso
# ISO builder: floppy 1.44 → floppy 2.88 → hard-disk → pure Python.
# Never abort the build over ISO; disk image above already succeeded.
write_iso="$here/tools/host/write_iso.py"
iso_ok=0
if [[ -f $write_iso ]]; then
  py=$(command -v python3 || command -v python || true)
  if [[ -n $py ]]; then
    iso_args=(
      --out "$iso"
      --boot-img "$out"
      --body "$work/body.bin"
      --secs "$secs"
      --title "$iso_title"
      --label "$iso_label"
    )
    # Include staged guest tree + seeded data disk when present (full release ISO).
    # Prefer:  infinit-build iso   so DATA.IMG is formatted/seeded first.
    stage_dir="$here/dist/stage"
    [[ -d $stage_dir ]] && iso_args+=(--stage "$stage_dir")
    [[ -f $data ]] && iso_args+=(--data-img "$data")
    if "$py" "$write_iso" "${iso_args[@]}"; then
      iso_ok=1
    fi
  else
    echo "write_iso: no python3" >&2
  fi
else
  echo "missing $write_iso" >&2
fi
if [[ $iso_ok -ne 1 || ! -f $iso ]]; then
  echo "ISO not written (img/data still ok): $iso" >&2
fi
# Point "newest" helpers at this version
ln -sfn "builds/${ver}" "$here/dist/latest"
ln -sfn "../builds/${ver}" "$here/dist/images/current"
ln -sfn "../builds/${ver}/infinit-os-${ver}.img" "$here/dist/images/infinit-os-${ver}.img"
ln -sfn "../builds/${ver}/infinit-os-${ver}-data.img" "$here/dist/images/infinit-os-${ver}-data.img"
ln -sfn "../builds/${ver}/infinit-os-${ver}.iso" "$here/dist/images/infinit-os-${ver}.iso"
ln -sfn "../builds/${ver}/infinit-os-${ver}.iso" "$here/dist/images/${iso_title}.iso"
# Root stays clean: only latest-build → dist/latest (images live under dist/)
ln -sfn "dist/latest" "$here/latest-build"
# Clear old NEWEST/CURRENT markers in other version folders
for d in "$here"/dist/builds/[0-9]*; do
  [[ -d $d ]] || continue
  # Keep stamped day/hour archives; only clear markers in version folders
  case "$(basename "$d")" in
    stamps) continue ;;
  esac
  rm -f "$d/NEWEST" "$d/CURRENT"
done
# Date/time stamp this build: stamps/YYYY-MM-DD/<hour>/<visual-time>-<ver>/
stamp_out=$("$here/tools/host/stamp_build.py" \
  --root "$here" \
  --build-dir "$build_dir" \
  --name "$ver" \
  --version "$ver" \
  --boot "$build_dir/infinit-os-${ver}.img" \
  --data "$build_dir/infinit-os-${ver}-data.img" \
  --iso "$build_dir/infinit-os-${ver}.iso" 2>&1) || true
printf '%s\n' "$stamp_out"
STAMP_REL=$(printf '%s\n' "$stamp_out" | sed -n 's/^STAMP_REL=//p' | tail -1)
STAMP_HUMAN=$(printf '%s\n' "$stamp_out" | sed -n 's/^STAMP_HUMAN=//p' | tail -1)
STAMP_VISUAL=$(printf '%s\n' "$stamp_out" | sed -n 's/^STAMP_VISUAL=//p' | tail -1)
STAMP_DAY=$(printf '%s\n' "$stamp_out" | sed -n 's/^STAMP_DAY=//p' | tail -1)
STAMP_HOUR=$(printf '%s\n' "$stamp_out" | sed -n 's/^STAMP_HOUR=//p' | tail -1)
# Mark this folder as the newest kernel build
printf '%s\n' "$ver" > "$here/dist/builds/NEWEST"
printf '%s\n' "$ver" > "$build_dir/NEWEST"
printf 'yes\n' > "$build_dir/CURRENT"
cat > "$here/dist/CURRENT" <<EOF
NEWEST KERNEL BUILD: infinit OS ${ver}
Built:   ${STAMP_HUMAN:-unknown}
Visual:  ${STAMP_VISUAL:-unknown}   (day ${STAMP_DAY:-?} / hour ${STAMP_HOUR:-?})
Stamp:   ${STAMP_REL:-dist/builds/stamps/…}
Folder:  dist/builds/${ver}/
Boot:    dist/builds/${ver}/infinit-os-${ver}.img
Data:    dist/builds/${ver}/infinit-os-${ver}-data.img
ISO:     dist/builds/${ver}/infinit-os-${ver}.iso  (title ${iso_title})
Also:    dist/latest            → builds/${ver}
         latest-build           → dist/latest
         dist/images/current    → builds/${ver}
         dist/builds/NEWEST     → ${ver}
         dist/builds/stamps/LATEST → newest day/hour stamp
EOF
cat > "$here/dist/builds/README.txt" <<EOF
infinit OS versioned builds
===========================

NEWEST KERNEL BUILD:  ${ver}   ← read dist/CURRENT or dist/builds/NEWEST
Built:                ${STAMP_HUMAN:-unknown}

  dist/builds/0.0001/   archived (older)
  dist/builds/0.0002/   reserved
  dist/builds/${ver}/   NEWEST — current kernel + images
  dist/builds/stamps/   every build by day / hour / visual clock name
    YYYY-MM-DD/<Nh-am|pm>/<N-MMam|pm-SSs-${ver}>/

Shortcuts (all point at ${ver}):
  dist/CURRENT           plain-text pointer to newest (+ built time)
  dist/builds/NEWEST     version number only (${ver})
  dist/builds/stamps/LATEST  newest stamped archive path
  dist/latest            → builds/${ver}
  dist/images/current    → same
  latest-build           → dist/latest (repo root)

Build with:  ./make   or   ./infinit-build build
EOF
cat > "$build_dir/README.txt" <<EOF
NEWEST KERNEL BUILD — infinit OS ${ver}
Built: ${STAMP_HUMAN:-unknown}
Stamp: ${STAMP_REL:-…}

This folder is the current kernel/image build (VERSION in the repo root).

  Boot:  infinit-os-${ver}.img
  Data:  infinit-os-${ver}-data.img
  ISO:   infinit-os-${ver}.iso   (title ${iso_title})

Pointers:  dist/CURRENT   dist/builds/NEWEST   dist/latest   latest-build
Stamps:    dist/builds/stamps/YYYY-MM-DD/<hour>/<visual-time>-${ver}/

Older trees:  dist/builds/0.0001/ (archived)   dist/builds/0.0002/ (reserved)
EOF
echo "builds  $build_dir"
echo "NEWEST  infinit OS ${ver}  (dist/CURRENT)"
echo "built   ${STAMP_HUMAN:-unknown}"
echo "stamp   ${STAMP_REL:-…}"
echo "latest  $here/dist/latest -> builds/${ver}"
echo ""
# Distribution-ready default: stage + reseed data disk + refresh ISO.
# Skip with INF_NO_RESEED=1 (keep existing IFS2 data). Skip when a parent
# infinit-build already owns seeding (INF_SUITE_BUILD=1).
if [[ "${INF_NO_RESEED:-0}" != "1" && "${INF_SUITE_BUILD:-0}" != "1" ]]; then
  py=$(command -v python3 || command -v python || true)
  if [[ -n $py && -f $here/tools/host/suite_core.py ]]; then
    echo "dist-ready: staging + reseeding data disk from suite manifest…"
    if INF_SUITE_BUILD=1 "$py" - <<PY
import os, sys
sys.path.insert(0, os.path.join("$here", "tools", "host"))
from suite_core import (
    load_manifest, stage_folders, seed_data_img, build_iso_with_stage,
    resolve_identity, version_build_dir, write_build_report, refresh_latest_links,
)
man = load_manifest()
ident = resolve_identity(man)
staged = stage_folders(man) if man.get("options", {}).get("stage_sources", True) else []
build_dir = version_build_dir(ident["name"])
out_img = os.path.join(build_dir, "{}.img".format(ident["basename"]))
data = out_img[:-4] + "-data.img"
if man.get("options", {}).get("seed_data", True) and os.path.isfile(data):
    seed_data_img(man, data)
iso = out_img[:-4] + ".iso"
if man.get("options", {}).get("build_iso", True):
    build_iso_with_stage(man, out_img, iso, ident=ident)
write_build_report(man, out_img, staged, ident=ident)
refresh_latest_links(ident, out_img, iso)
print("dist-ready: reseeded {} + ISO".format(data))
PY
    then
      echo "dist-ready: OK (scripts/custom/docs seeded; demos/ai/gcs off)"
    else
      echo "dist-ready: reseed step failed (img still built); try: infinit-build build --reseed" >&2
    fi
  else
    echo "dist-ready: skipped (need python3 + suite_core)" >&2
  fi
elif [[ "${INF_NO_RESEED:-0}" = "1" ]]; then
  echo "note: INF_NO_RESEED=1 — data disk kept; reseed with infinit-build build --reseed"
fi
echo "run:     ./infinit     guest: run scripts/whatsnew.tpl"
