# Infinit OS — Boot Guide (0.0003)

How to boot Infinit OS in **QEMU** and on **bare metal** (DVD / USB), what you should see, and how early boot is kept safe.

**Sources:** `boot/mbr.S`, `boot/entry.S`, `boot/kernel.c` (`kmain` / `prepare` / `splash`), `infinit` launcher  
**Official images:** `dist/builds/0.0003/` (pointer: `dist/CURRENT`, `dist/latest`)

---

## 1. Official images (where it is)

| File | Role |
|------|------|
| `dist/builds/0.0003/infinit-os-0.0003.img` | Boot disk / USB (`dd`) |
| `dist/builds/0.0003/infinit-os-0.0003-data.img` | Seeded IFS2 data disk |
| `dist/builds/0.0003/infinit-os-0.0003.iso` | DVD / El Torito CD |
| `dist/CURRENT` | Version + paths for the newest build |

`dist/CURRENT` and `dist/images/current` name this folder. There is no `infinit-os-0.0003.*` symlink in the repo root. A copy of the same three images is also in `/home/oem/Desktop/infinit0sdisfr`.

People who download the boot disk and the data disk, and start those two files, follow [`BOOT-IMAGES.md`](BOOT-IMAGES.md).

Build:

The finished build is already in that folder. Read `dist/CURRENT` for the stamp. Ship the `.iso`. Use the `.img` only for USB.

```bash
cd /home/oem/Desktop/infinit-os
./make                    # kernel + reseed + ISO
INF_NO_RESEED=1 ./make    # keep existing data.img
```

---

## 2. Boot in QEMU (recommended)

Prefer the **`infinit`** launcher (AHCI buses, data disk, NIC, serial). Do not hand-roll `-hda` IDE-only unless you know the guest needs AHCI.

```bash
./infinit                 # windowed HDD boot (order=c)
./infinit full            # full screen
INF_SERIAL=1 ./infinit    # headless serial log (smoke tests)
./infinit iso-boot        # El Torito CD boot (order=d) — bare-metal DVD path in QEMU
./run-qemu                # bash alias → ./infinit
```

Login: **`root` / `root`**. Prompt after login: `>`.

**Serial smoke (expect `ready` then `user:`):**

```bash
INF_SERIAL=1 ./infinit
INF_SERIAL=1 ./infinit iso-boot
```

### What a good boot prints (serial)

```
          infinit OS
             0.0003
booting
  ok  long mode
  ok  page tables 4 GiB
  ok  serial 115200
  ok  ps/2 keyboard
  ok  tsc timer
  ok  param manager
  ok  fmath arena
  ok  defaults
  ok  infinitmail
  ok  p2p repo
  ok  cable link
  ok  sound
  ok  tpl core
  ok  tasm
  ok  64-bit disk
… drive lines …
  ok  pci usb / usb mouse   (when present)
  ok  tty
ready
…
user:
```

Then the quiet login banner (**infinit OS** / **0.0003**) and the pipe-separated account list.

---

## 3. Bare metal

Firmware: **BIOS or CSM/legacy**, **AHCI** SATA, **USB legacy** on if you use USB keyboard, Secure Boot off. See [`HARDWARE.md`](HARDWARE.md).

### DVD / CD

1. Burn `infinit-os-0.0003.iso`.  
2. Boot the optical drive.  
3. Image is **El Torito floppy** emulation with an Infinit **MBR** (INT13 LBA + **CHS fallback** when extensions are missing).

### USB stick

Write the **boot `.img`** (not a raw isohybrid of the El Torito ISO — that needs isolinux catalogs this tree does not ship):

```bash
./write-usb /dev/sdX
# refuses /dev/sda; asks for YES
```

Same as `dd if=dist/builds/0.0003/infinit-os-0.0003.img of=/dev/sdX …`.

Keyboard/mouse on iron: PS/2 is initialized early; UHCI USB after storage. Enable USB legacy in firmware if the USB keyboard is silent before OS USB init.

---

## 4. Boot chain (as built)

```
BIOS / CSM
  → MBR (boot/mbr.S) @ LBA 0 → 0x7c00
      INT13 LBA (AH=0x42); CHS fallback if extensions missing
      loads kernel sectors from LBA 1 → 0x8000 (≤32 sectors per call)
  → entry.S @ 0x8000
      A20, GDT, protected → long mode, identity map 4 GiB
      BSS clear, call kmain
  → splash (pause-only; no keyboard poll yet)
  → prepare() boot steps
      serial / PS/2 / TSC / param / fmath / defaults /
      mail / repo / cable / sound / TPL / tasm
      storage_bringup()  → storage_up = 1
      mouse_init (UHCI + PS/2)
  → login → tty
```

**MBR policy:** bare-metal DVD/USB depend on `boot/mbr.S` (TPB mark, sector count at `0x1b4`, LBA+CHS). QEMU fixes in `kernel.c` do **not** change that MBR path.

---

## 5. Early-boot safety (QEMU hang fix, 2026-12-19)

Older QEMU TCG boots could **hang after the splash** or right after **`ok param manager`**.

| Cause | Detail |
|-------|--------|
| `sleep_ms` → `getc_nb` too early | Polled USB / mail / **auth IFS** before those subsystems were up |
| `auth_gov_poll` | Called `ifs_*` before `storage_bringup` |
| `view_draw` / `status_text` | Could touch IFS before disks were ready |

**As built now:**

- Splash and boot `step()` use **`boot_pause_ms`** (CPU `pause` loops only) — no `getc_nb`.  
- Early boot keeps **`view_ok = 0`** so `putc` is serial-only until after `prepare`.  
- `status_text` skips `ifs_path` / `ifs_place` until `storage_up`.  
- **`polls_armed`**: after login, `getc_nb` may drain USB mouse lightly; it does **not** run IFS `auth_gov_poll` or mail/repo on every key wait (that made the shell ignore keys). Mail/repo run once after each command via `shell_side_poll`.  
- PS/2 keyboard config keeps scancode translation (`0x40`) after aux mouse init (`boot/mouse.c`).  
- After `ready`, normal `sleep_ms` (with cancel keys) is fine.

Verified: HDD/`iso-boot` → `user:`; login `root`/`root` → `>`; shell `ruby` / `eko` / `pwd` respond.

**QEMU window tip:** click the Infinit window so it has focus, then type at `user:`. Ctrl+Alt releases the mouse grab.

---

## 6. Manuals inside the guest

After login (seeded data disk):

```
dir docs
open docs/USER-MANUAL.md
open docs/WHAT-IS-NEW-0.0003.md
open docs/guides/BOOT-GUIDE.md
run scripts/whatsnew.tpl
```

Host copies live under `docs/`; full ISO / `./make` seed puts them on the data disk when the docs folder is enabled.

Canonical host paths:

| Doc | Role |
|------|------|
| [`docs/USER-MANUAL.md`](../USER-MANUAL.md) | Full reference (Ch. 2 = build/run) |
| [`docs/WHAT-IS-NEW-0.0003.md`](../WHAT-IS-NEW-0.0003.md) | Release notes |
| [`docs/BUILD-ISO.md`](../BUILD-ISO.md) | Dist ISO / DVD / USB |
| [`docs/guides/TECHNICAL-BREAKDOWN-0.0003.md`](TECHNICAL-BREAKDOWN-0.0003.md) | Boot chain + memory map |
| [`docs/guides/HARDWARE.md`](HARDWARE.md) | Bare-metal boards |

---

## 7. Troubleshooting

| Symptom | Fix |
|---------|-----|
| Hang after splash / after `ok param manager` | Rebuild from current `boot/kernel.c` (early-boot gating above); do not use a pre-fix image |
| Black screen, IDE-only QEMU | Use `./infinit` (AHCI); IDE-only can break IFS login |
| `disk read failed` on CD in SeaBIOS | Prefer `infinit iso-boot` after rebuild; bare metal uses CHS fallback MBR |
| USB stick not bootable | `dd` the **`.img`**, not a broken isohybrid of the raw El Torito ISO |
| No keyboard on iron | PS/2 for bring-up; enable USB legacy; wait until after `ok usb` / `pci usb` |
| Wrong image | Check `dist/CURRENT` and stamp under `dist/builds/stamps/` |

---

## 8. Quick reference

| Task | Command |
|------|---------|
| Build | `./make` |
| QEMU HDD | `./infinit` |
| QEMU El Torito | `./infinit iso-boot` |
| Headless smoke | `INF_SERIAL=1 ./infinit` |
| USB | `./write-usb /dev/sdX` |
| What's new (guest) | `run scripts/whatsnew.tpl` |
| System info | `ruby` |

---

*Also available as `docs/guides/BOOT-GUIDE.md` on a seeded data disk / ISO.*
