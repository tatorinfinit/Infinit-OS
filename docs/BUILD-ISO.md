# Add files & build a full Infinit OS ISO

This guide is the one place for **putting new files and software into the guest
filesystem before you build**, and for making a **single ISO** that boots on
**bare metal from DVD or USB** with boot, storage, and hardware support.

Default distribution seed: `scripts`, `custom`, `guest-root`, `docs` (demos / ai / gcs off).

## What you need

Only the project tree and the usual host tools (`cc`, `as`, `ld`, `python3`,
`qemu-system-x86_64`). Optional but recommended: `genisoimage` / `mkisofs` /
`xorriso` (for a full CD tree). `isoinfo` (from cdrkit/genisoimage) lets the
launcher extract `DATA.IMG` from the ISO.

```bash
cd /home/oem/Desktop/infinit-os
./make
```

`tools/host/suite_core.py` is not in this tree, so `./infinit-build` exits immediately. `./make` is the distribution build: kernel, IFS2 data disk, and the El Torito ISO at `dist/builds/0.0003/infinit-os-0.0003.iso`.

## Where to put files (before build)

| Put files here | Guest path after seed | Also on CD? |
|----------------|------------------------|-------------|
| `guest/custom/` | `/custom` | yes |
| `guest/demos/` | `/demos` | yes |
| `guest/scripts/` | `/scripts` | yes |
| `guest/root/` | `/` (IFS root) | no (seed only) |
| `docs/` | `/docs` | yes |
| `extras/ai/` | `/ai` | yes |
| `extras/gcs/` | `/gcs` | yes |

Root shortcuts: `custom` → `guest/custom`, `demos` → `guest/demos`,
`scripts` → `guest/scripts`.

### Easiest: drop into `guest/custom/`

```bash
cp myprog.tpl guest/custom/
# or a whole tree:
cp -a ~/my-software guest/custom/my-software
```

### Or register any host folder

```bash
./infinit-build add-folder /path/to/myfiles myfiles
# seed into IFS2  +  stage onto the ISO  (defaults)
./infinit-build list
```

Flags:

```bash
./infinit-build add-folder ./stuff stuff --no-seed   # ISO/CD only
./infinit-build set folder stuff seed true
./infinit-build disable folder docs
```

In the GUI (`./infinit-build gui`): **Folders** tab → Browse… → enable **seed**
and **stage** → **Add to manifest**. Use **Open guest/custom/** for the drop
folder.

### Seed vs stage

- **seed** — copy into the persistent IFS2 data disk (`DATA.IMG`). This is what
  the guest sees as `/demos`, `/custom`, `/docs`, … after login.
- **stage** — copy into the ISO9660 tree on the CD (readable from the CD side;
  also what you browse when you mount the ISO on Linux).

For software you want inside the running OS filesystem, turn **seed** on.

## Custom build names

Every build can have its own name, ISO title, volume label, and file basename:

```bash
./infinit-build set name mycool
./infinit-build set title MyCoolOS
./infinit-build set volume_label MYCOOLOS
./infinit-build name mycool          # shortcut for set name
./infinit-build list                 # shows identity + outputs path
```

Or one shot:

```bash
./infinit-build full --name mycool --title MyCoolOS
./infinit-build iso --name mycool --title MyCoolOS --all
```

Outputs land in `dist/builds/<name>/` as `<basename>.img`, `-data.img`, and `.iso`
(default basename `infinit-os-<name>`).

GUI: **Name** tab → type the build name / title / label → **Full ISO**.

## Select every feature

```bash
./infinit-build enable-all   # every option, module, folder (seed+stage)
./infinit-build full         # enable-all + reseed ISO (optional --name)
```

Optional kernel modules (png, house, net, mouse, mail, repo, cable, sound) are
really compiled in or replaced with stubs. Required modules (mbr, entry, bones,
kernel, fmath, defaults, ahci, ifs) always stay on. `house` needs `png`;
`mail`/`repo` need `net`.

## Build the full release ISO

```bash
./infinit-build iso
# or named + every feature:
./infinit-build full --name mycool
```

`iso` is the same as `./infinit-build build --reseed`. This:

1. Stages enabled folders → `dist/stage/` → CD tree  
2. Builds the boot `.img` (kernel; optional modules from the manifest)  
3. Formats the data disk as **IFS2** and seeds demos, scripts, custom, docs, ai, gcs, guest/root  
4. Writes `dist/builds/<name>/<basename>.iso` with **`DATA.IMG`
   embedded** (seeded persistence + features in one file)

GUI: open **Infinit OS Build Suite** → set names on **Name** → **Full ISO**
(or **Select all** then **Build + reseed**).

### Kernel-only (fast, no reseed)

```bash
./make                      # kernel + reseed + El Torito ISO
INF_NO_RESEED=1 ./make      # keep the data disk, still refresh the ISO
```

`./infinit-build build` is the same idea only when `suite_core.py` is present. It is not present here.

## Bare metal: DVD or USB

The release `.iso` is **El Torito floppy** emulation with the Infinit **MBR**
(INT13 LBA + **CHS fallback**). Burn that ISO for DVD/CD.

For **USB**, write the boot **`.img`** with `./write-usb` (dd). Syslinux
`isohybrid` needs isolinux catalogs this tree does not ship, so USB of the raw
El Torito ISO is **not** the supported path.

Full boot map and early-boot notes: [`guides/BOOT-GUIDE.md`](guides/BOOT-GUIDE.md).

### DVD / CD

1. Burn `dist/builds/0.0003/infinit-os-0.0003.iso` with any burner.  
2. Firmware: **BIOS/CSM** (or UEFI CSM), **AHCI** SATA, **USB legacy** on, Secure Boot off.  
3. Boot from the optical drive.  
4. Persistent storage uses an attached AHCI disk when present (`install` / data disk).

### USB stick

Write the **boot `.img`**. The helper refuses `/dev/sda` and asks for `YES`:

```bash
./write-usb /dev/sdX
# same as:
sudo dd if=dist/builds/0.0003/infinit-os-0.0003.img of=/dev/sdX bs=4M status=progress oflag=sync
```

### QEMU check of the bare-metal path

```bash
./infinit                                           # HDD (AHCI) — day-to-day
INF_SERIAL=1 ./infinit                              # headless → ready / user:
./infinit iso-boot                                  # El Torito order=d
INF_SERIAL=1 ./infinit iso-boot                     # headless CD path
./infinit dist/builds/0.0003/infinit-os-0.0003.iso  # extract DATA.IMG, HDD boot
```

Kernel early-boot is QEMU-safe (`boot_pause_ms`, `storage_up` before
`auth_gov_poll`); **`boot/mbr.S` is not changed** by that fix.

## Boot with only the ISO (host launcher)

```bash
./infinit-gui          # pick infinit-os-0.0003.iso
./infinit iso-boot     # true CD boot (DVD/USB path)
./infinit dist/builds/0.0003/infinit-os-0.0003.iso
```

What happens on `infinit path.iso` (HDD boot helper):

1. Launcher extracts **`DATA.IMG`** from the ISO into a writable sibling.  
2. Attaches that file as the SATA data disk (persistence).  
3. Boots the sibling `.img` (or scratch) with the ISO as CD.

Login: **root** / **root**

## Outputs

Under `dist/builds/<name>/` (default name = OS version; also linked from
`dist/images/` and `latest-build`):

| File | Role |
|------|------|
| `<basename>.img` | Boot HDD / USB image (kernel + MBR) — **USB `dd` this** |
| `<basename>-data.img` | Seeded IFS2 disk (same bytes as ISO `DATA.IMG`) |
| `<basename>.iso` | **Ship for DVD** — El Torito floppy + stage + `DATA.IMG` |

Default basename is `infinit-os-<name>` (e.g. `infinit-os-0.0003`).

Inside the ISO:

```
BOOT.IMG / FLOPPY.IMG   El Torito boot (kernel + MBR)
DATA.IMG                seeded persistent filesystem
scripts/ custom/ docs/ boot/ …
README.TXT              DVD/USB map
```

## Checklist: new software on the next build

1. Copy files into `guest/custom/` (or `add-folder`).  
2. Confirm the folder is **enabled** with **seed** (and **stage** if you want it
   on the CD): `./infinit-build list`  
3. `./make` or `./infinit-build build`  
4. Burn/dd the new `.iso`, or `infinit iso-boot`  
5. In the guest: `dir /custom` (or your dest name)

## Troubleshooting

| Symptom | Fix |
|---------|-----|
| `disk read failed` on CD | Rebuild (CHS fallback MBR + El Torito); try `./infinit iso-boot` |
| USB stick not bootable | `dd` the **`.img`** (`./write-usb`); do not rely on isohybrid of the El Torito ISO |
| Hang after splash / `ok param manager` in QEMU | Rebuild current `boot/kernel.c` (early-boot pause + `storage_up` gating); see BOOT-GUIDE |
| ISO missing scripts/docs | `./make` reseeds by default; check `infinit-build list` |
| Blank `/custom` after boot | Reseed: `./make` or `infinit-build build` |
| No keyboard on iron | Enable USB legacy in firmware; PS/2 works for bring-up |

More layout detail: [`LAYOUT.md`](LAYOUT.md). Learning path: [`LEARN.md`](LEARN.md).
