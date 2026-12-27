> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# Infinit OS 0.0003 — What's New

**Version:** `infinit os 0.0003`  
**Release name:** Longview  
**ISO title:** `infinitos0.0003`  
**Guest script:** `run scripts/whatsnew.tpl`

This document matches the live tree. This ISO seeds `scripts`, `custom`, `demos`, `docs`, and `boot`. `extras/ai` and `extras/gcs` are not in the tree.

---

## Identity and login

- Boot banner: **infinit OS** / **0.0003** only (quiet login).
- Default account: **root** / **root**. Extra accounts come from `user add` only.
- Login shows a pipe-separated account list in privilege order (`root | admin | …`).
- `user hide|show NAME`; `users` / `user list` match that pipe form (`*` marks hidden for admins).
- After login: **root** cwd is `/`; other users start at `/users/<name>`.

## Path visibility

- Non-root only sees own home unless granted browse: `permit grant USER see PATH|*`.
- Shell and HomeDesk honor `auth_may_see`; denied paths print `need permission`.
- Democracy / auth state lives under `/users/root/auth/` (no top-level `/gov`).

## Download and Clank (easy save)

Default save location is **the directory you are in**.

| Command | Effect |
|---------|--------|
| `download URL` | Fetch and save into **cwd** |
| `download URL to DIR` | Save into `DIR` |
| `download URL to here` / `.` / `cwd` | Current directory |
| `download URL to home` / `downloads` | `users/<you>/download` |
| `download to DIR` | Sticky default folder |
| `download URL as NAME` | Choose the file name |
| `clank download URL [to DIR] [as NAME]` | Same save path via clank |
| `clank save` / `clank get` / `clank dl` | Aliases of `clank download` |
| `clank www.google.com` | Browse page as text (up/down, q/esc) |

Aliases for download: `dl`, `get`, `fetch`. Bring the link up with `link on` if needed.

## Accounts, caps, democracy

- Passwords stored as `H:<hex>` (legacy plaintext upgraded once).
- `permit grant|revoke|inherit`; `gov on|off|voter|propose|vote|tally|show`.
- Optional delithium ballot seal: `gov delithium on`.
- **Root is cosmic-locked:** root password and root-tier targets cannot be changed by vote.
- Democracy **on:** customize via proposals/votes. Democracy **off:** only root manages caps.
- Auto-tally, one ballot per voter, shields under `users/root/auth/`.

## HomeDesk

- `homedesk` — desktop on the linear framebuffer. Floor is 640×480. Wallpapers are PNGs in `/backgrounds/`.
- Factory wallpaper: `infinit.png` (`/backgrounds/default`). Default fit is stretch, so a resolution change resamples the picture. Add more PNGs (at least 64×64) and use **walls refresh** or right-click **Add wall**.
- The shell window opens with `infinit OS 0.0003`. It is a separate process until right-click → Shell preferences → Same process. Saved in `homedesk.shell`.
- Launcher row cabbagé opens the current folder. A folder enters, a file opens, and .. goes up.
- Right-click: Open, Copy, Cut, Paste, Move, Delete, Rename, Edit, Properties, stamps, Add wall. Arrows and Enter drive that menu, the launcher, and search.
- Ctrl+/ path bar; **C** compositor; USB mouse + PS/2 + Ctrl+arrows. The pointer has a light core, a soft shadow, and an optional neon rim.
- Esc closes the desk and returns to the shell prompt `>`. Guide: [`HomeDesk`](HomeDesk).

## Graphics, sound, draw

- `png`, `fb`, `draw` (cube/pyramid/ball), `draw drive` (Land Drive), `draw dvd`.
- `infhose`, `screensaver`, `sound`, `mouse`.

## TPL 0.0003 and tasm

- Interactive shell and scripting language; `tasm` is in-kernel x86-64.
- `fmath` any-size decimal engine; `defaults`/`preset` knobs; cooperative `task`/`schedule`.
- Run scripts with `run file.tpl` or `./file.tpl`.

## Long lines and long scripts

A line, a variable, the text in a variable, and a routine body grow until that shell's memory is full. The shell prints `memory full` when it is. The shell you type into has 48 MiB for this text. HomeDesk's shell has another 48 MiB. Each of the 4 background scripts has 2 MiB. `fmath` stores the full decimal in `$ans` when its arena can hold it. You can define 12 routines and 16 lists. `$1` through `$9` keep 63 characters each. At the prompt, `inc` and `dec` are machine instructions. A TPL variable changes when you `set` it.

## Storage and install

- IFS2 on AHCI; safe format; install lists `windows` / `linux` / `bsd` / `other` and requires a typed match before wipe.
- Live CD/DVD boot keeps SATA disks for persistent writes.

## Network, mail, remote

- Clank HTTP client; InfinitMail UDP **7421**; repos **7422**; sites **7424**; `cable` serial.
- `./infinit remote` puts the guest serial on TCP port 7420. This tree has no `infinit-remote` program. See [`Boot`](Boot).

## Distribution-ready default build (ISO for DVD / USB)

```bash
./make                    # kernel + reseed + El Torito ISO (default)
INF_NO_RESEED=1 ./make    # keep existing data.img
infinit iso-boot          # QEMU El Torito path (bare-metal DVD check)
```

**Ship:** `dist/builds/0.0003/infinit-os-0.0003.iso` (DVD) and `.img` (USB). The pointer file is `dist/CURRENT`.

- **DVD:** burn the ISO (BIOS/CSM + AHCI + USB legacy). El Torito floppy + CHS/LBA MBR.
- **USB:** `./write-usb /dev/sdX` (dd of the boot `.img`; do not dd the ISO).
- QEMU check: `infinit` (HDD) and `infinit iso-boot` (CD). Both were run on this build through `ruby`.

`./make` is the build that works in this tree. `./infinit-build` needs `tools/host/suite_core.py`, which is not here. With reseed left on, `./make` copies `guest/root/backgrounds/infinit.png` onto the data disk. `INF_NO_RESEED=1 ./make` keeps that disk and still refreshes the ISO.

**Seeded by `./make`:** `scripts`, `custom`, `demos`, `docs`, `guest/root`, `boot`.  
**Not in this tree’s seed:** `extras/ai`, `extras/gcs` (no suite manifest to turn them on).  
Hardware modules (AHCI, net, house/png, mouse, mail, sound, cable, paging) stay on.

Pointers: `dist/CURRENT`, `dist/latest`, `latest-build`. Guides: [`Boot`](Boot), [`Boot`](Boot).

## QEMU early-boot hang fix (keep bare metal)

QEMU TCG could hang after the splash or after `ok param manager` when boot `step()` used `sleep_ms` → `getc_nb`, which called `auth_gov_poll` (IFS) before `storage_bringup`.

**As built:**

- Boot delays use **`boot_pause_ms`** (pause only) during splash/`step`.
- Early `view_ok` / `storage_up` gating avoids IFS in VGA status before disks are ready.
- **Login keyboard (QEMU):** `getc_nb` reads serial/PS/2 **before** USB/mail/gov side polls; those polls arm only **after login** (`polls_armed`). Otherwise UHCI `mouse_poll` starved key input at `user:` / `pass:`.
- PS/2 aux init keeps scancode translation so QEMU keys match the keymap.
- **`boot/mbr.S` left alone** — LBA + CHS El Torito/USB path unchanged.

**Check:** `./infinit` (click the window) or `INF_SERIAL=1` / InfinitLink — login `root` / `root` → `>`. Guide: [`Boot`](Boot).

## Guest quick start

```
infinit
# login root / root
ruby
run scripts/whatsnew.tpl
homedesk
link on
clank www.google.com
cd scripts
clank download http://example.com/a.txt
```

## Related docs

| Doc | Role |
|-----|------|
| [`User-Manual`](User-Manual) | Full system reference |
| [`LEARN.md`](LEARN.md) | Fast tour |
| [`Clank`](Clank) | HTTP client |
| [`Boot`](Boot) | Seed and ISO |
| [`guides/TECHNICAL-BREAKDOWN-0.0003.md`](guides/TECHNICAL-BREAKDOWN-0.0003.md) | Compatibility / internals |
