# Infinit OS 0.0003 — Technical breakdown for compatibility layers

**Audience:** hobby OS authors who want to interoperate with Infinit OS (read/write IFS2 disks, speak InfinitMail/repo UDP, boot Infinit images, or host a guest that behaves like Infinit) **without guessing**.

**Honesty:** This document describes the **as-built** 0.0003 system from the live tree under `boot/`. Constants and layouts are taken from those sources. Where behavior is policy (not a wire format), it says so.

**Companion docs (user-facing):** [`../USER-MANUAL.md`](../USER-MANUAL.md), [`INFINITMAIL.md`](INFINITMAIL.md), [`REMOTE.md`](REMOTE.md), [`HARDWARE.md`](HARDWARE.md), [`../LAYOUT.md`](../LAYOUT.md).

---

## 0. One-paragraph model

Infinit OS 0.0003 is a **freestanding 64-bit x86-64** OS: BIOS/MBR → long mode → one kernel image. There is **no Linux ABI, no ELF userspace, no POSIX syscalls**. “Programs” are **TPL scripts** and **tasm** (in-kernel x86-64 JIT) sharing one shell runner. Storage is **IFS2** on **AHCI SATA**. Networking is **RTL8139** with **TCP client-only** plus **UDP services** (mail 7421, repos 7422, sites 7424). Display is **VGA text 80×25** plus optional **640×480 framebuffer** and Bochs VBE for graphics.

A compatibility layer is usually one or more of:

1. **Disk/FS peer** — read/write IFS2 volumes Infinit mounts.
2. **Network peer** — speak InfinitMail / repo / site UDP.
3. **Boot peer** — produce or boot Infinit-shaped MBR+kernel images.
4. **Remote console peer** — serial/TCP shell + `display` VGA dump (InfinitLink).
5. **Behavioral twin** — another OS that accepts the same shell/TPL/tasm surface.

---

## 1. What Infinit is (and is not)

| Is | Is not |
|----|--------|
| Bare-metal / QEMU x86-64, long mode | ARM, RISC-V, Apple Silicon guest |
| BIOS/CSM + AHCI SATA | Pure UEFI-only (current scope) |
| One linked kernel (`boot/*.c` + `*.S`) | Distro with packages / libc apps |
| TPL + tasm as the guest programming model | POSIX process model |
| IFS2 whole-volume filesystem | ext4/FAT/NTFS (foreign volumes are protected) |
| Cooperative tasks (`NTASK` 4) | Preemptive IDT scheduler for user code |
| Polled drivers for many paths | Full IRQ-driven driver stack for all devices |

**Tree version string:** root `VERSION` → `infinit os 0.0003`. ISO title convention: `infinitos0.0003`.

**Live boot sources (host-side):** `boot/` — see line counts in §17. Kernel rebuild is **host-only** (`./make`); the guest has no C toolchain for the OS image.

---

## 2. Hardware contract

### 2.1 Required for a normal boot

| Piece | Expectation | Source / notes |
|-------|-------------|----------------|
| CPU | x86-64 long mode (`+lm`) | `entry.S` enables PAE, LME, paging |
| Firmware | BIOS / CSM / legacy boot | MBR at LBA 0 |
| Disk | AHCI SATA (PCI class `01:06`) | `boot/ahci.c` |
| Sector size | 512 bytes | `SECTOR 512` |
| Keyboard | PS/2 and/or UHCI USB | `boot/mouse.c` also UHCI |
| Display | VGA text at `0xb8000` | `boot/kernel.c` |
| RAM | Identity-map **4 GiB** at boot; QEMU default often 512 MiB | `entry.S` |

### 2.2 Optional but used when present

| Piece | Role |
|-------|------|
| RTL8139 | `link` / `clank` / UDP mail·repo·site (`boot/net.c`) |
| AC97 | PCM in `house.c`; PC speaker beep in `sound.c` |
| Bochs DISPI (VBE) | `png` / `draw` / `infhose` / Land Drive |
| Second COM (null-modem) | `cable` at 38400 8N1 (`COM1` `0x3f8`, `COM2` `0x2f8`) |
| CMOS RTC | `time` / tasm `cmos_r`/`cmos_w` (ports `0x70`/`0x71`) |

### 2.3 Official QEMU shape (compatibility target)

The `infinit` launcher attaches **AHCI** buses with `ide-hd` / `ide-cd` on them. **IDE-only** attachments can leave a black screen or break IFS login. Prefer:

- Boot disk: `dist/builds/<ver>/infinit-os-<ver>.img` (`-boot order=c`) via `./infinit`
- Data disk: sibling `-data.img`
- El Torito check: `./infinit iso-boot` (`-boot order=d` with ISO as cdrom; HDD still attached for persistence)
- Guest NIC: RTL8139; often `guestfwd tcp:10.0.2.100:80` → host `page` proxy
- Remote: `-serial tcp:0.0.0.0:7420,server,nowait` when InfinitLink is used
- Headless: `INF_SERIAL=1` — expect serial lines through `ready` then `user:`

**Policy:** never point Infinit tools at the host’s live Linux disk (`/dev/sda`).

---

## 3. Boot chain (exact)

```
BIOS loads MBR (LBA 0) → 0x7c00
  mbr.S: INT 13h extensions (AH=0x42); CHS fallback if extensions missing
  loads N sectors from LBA 1 → physical 0x8000
  N = u16 at MBR offset 0x1b4 (after "TPB" mark)
  chunks ≤ 32 sectors, stay inside one 64 KiB segment window
  far jump 0x0000:0x8000
entry.S (_boot16 @ 0x8000):
  A20, GDT, protected mode
  identity-map 4 GiB (2 MiB pages)
  clear BSS (_payload … _end)
  long mode, stack 0x90000
  call kmain(bios_drive_in_dl)
kmain:
  storage_up=0, view_ok=0 → splash → prepare() → view_ok=1 → login → tty
```

### 3.1 MBR on-disk layout (`boot/mbr.S`)

| Offset | Content |
|--------|---------|
| `0x000` | 16-bit MBR code |
| `0x1b0` | ASCII **`TPB`** + pad (Infinit boot mark) |
| `0x1b4` | **`sec_patch`**: `u16` kernel sector count (patched by `./make`) |
| `0x1be` | Partition table entry 0 (active; start LBA 1; length patched) |
| `0x1fe` | `0xAA55` |

**Compat rule:** a volume is an Infinit **boot** disk if the TPB mark is present at `0x1b0` before you treat partition kinds. Installer code uses that mark so it does not confuse Infinit boot disks with foreign OSes.

**Bare metal:** DVD uses El Torito floppy + this MBR; USB uses `dd` of the boot `.img`. QEMU kernel early-boot fixes do **not** alter `mbr.S`.

### 3.2 Link address (`boot/kernel.ld`)

- Entry: `_boot16`
- Load / link base: **`0x8000`**
- Sections: `.boot`, `.text`, `.rodata`, `.data`, `.bss`
- Symbols: `_payload`, `_end`

Kernel size in sectors is written into the MBR word; IFS on a boot disk begins **after** that many sectors from LBA 0 (filesystem base LBA ≈ `1 + kernel_sectors` in practice via volume `base_*` — see IFS2).

### 3.3 `prepare()` and early-boot gating (`boot/kernel.c`)

Order (high level): long mode / page tables → serial → PS/2 → TSC → param arena → `fmath_init` → defaults → mail/repo/cable/sound → TPL/tasm markers → **`storage_bringup`** (`storage_up = 1`) → seed/config → **`mouse_init`** → `ready`.

| Guard | Behavior |
|-------|----------|
| `view_ok` | Cleared in `kmain` until after `prepare`; `putc` still serializes; `log_ch`/`view_draw` skipped |
| `storage_up` | Cleared until after `storage_bringup`; `status_text` skips `ifs_*`; `getc_nb` skips `auth_gov_poll` |
| `boot_pause_ms` | Used by splash and boot `step()` — pause loops only (no `getc_nb`) |
| `sleep_ms` | Still polls keys/cancel after subsystems are up; do not use for pre-storage boot steps |

**Why:** On QEMU TCG, `sleep_ms` → `getc_nb` → `auth_gov_poll` → IFS before disks were ready hung after `ok param manager` (and splash previously hung the same way). Gating + pause-only boot delays fix QEMU without changing the MBR El Torito/CHS path.

User-facing boot map: [`BOOT-GUIDE.md`](BOOT-GUIDE.md).

---

## 4. Calling convention and “ABI”

There is **no syscall table**. Guest code does not `syscall` into a kernel ABI.

| Layer | Convention |
|-------|------------|
| C kernel | System V AMD64 (args in `rdi,rsi,rdx,rcx,…`); freestanding, no libc |
| `bones.S` exports | `port_in*`/`port_out*`, `mem_copy`/`mem_set`/`mem_move`, `u64_div`/`u64_div10`, `vga_copy`/`vga_fill` — same SysV |
| tasm JIT | Emits x86-64 into buffer `@ 0x310000`; integer regs; **no** `in`/`out`, **no** memory operands in the built instruction set |
| TPL | Interpreted / partially lowered to tasm; variables, defs, tasks in kernel structures |

**Compatibility implication:** a foreign OS cannot “run Infinit binaries.” Peers interoperate via **disk formats**, **UDP packets**, **serial console text**, and optionally **reimplementing the shell language**.

---

## 5. Memory map (physical, selected)

Identity-mapped. Values from live `boot/` defines and assignments:

| Address | Size / role | File |
|---------|-------------|------|
| `0x000007c00` | MBR / early stack | `mbr.S`, `entry.S` |
| `0x00001000`–`0x00006fff` | Page tables (cleared/built in `entry.S`) | `entry.S` |
| `0x00008000` | Kernel load / `_boot16` | `kernel.ld` |
| `0x00090000` | Long-mode stack | `entry.S` |
| `0xb8000` | VGA text (80×25 words) | `kernel.c` |
| `0x310000` | tasm JIT code | `kernel.c` (`acode`) |
| `0x318000` | tasm strings | USER-MANUAL / kernel |
| `0x31a000` | tasm expand | USER-MANUAL / kernel |
| `0x320000` | AHCI command lists | `ahci.c` `AHCI_CLB` |
| `0x324000` | AHCI FIS | `AHCI_FB` |
| `0x326000` | AHCI command tables | `AHCI_CT` |
| `0x330000` | AHCI PRDT buffer | `AHCI_BUF` |
| `0x340000` | IFS directory entries window | `ifs.c` `dents` |
| `0x350000` | IFS block buffer | `ifs.c` `block` |
| `0x360000` | IFS superblock buffer (1 sector) | `ifs.c` `super` |
| `0x400000` | Scroll log characters | `kernel.c` `logch` |
| `0x40A000` | Scroll log attributes | `kernel.c` `logat` |
| `0x500000` | File-read scratch | `ifs.c` `scratch` |
| `0x580000` | Command history (`HISTN`×`HISTC`) | `kernel.c` |
| `0x600000` | `ted` buffer (`TEDN` 8192) | `kernel.c` |
| `0x02000000` | House file load | `house.c` `H_FILE` |
| `0x02400000` | Inflate scratch | `H_INFL` |
| `0x02800000` | RGB | `H_RGB` |
| `0x02C00000` | PCM | `H_PCM` |
| `0x03200000` / `0x03300000` | Draw verts / faces | `DRAW_V` / `DRAW_F` |
| `0x03400000` | NIC RX | `net.c` `N_RX` |
| `0x03404000` | NIC TX | `N_TX` |
| `0x0340C000` | NIC frames | `N_FR` |
| `0x03410000` | Clank / page buffer (`PG_N` 48000) | `N_PG` |
| `0x03700000` | Site page staging | `repo.c` `SITE_BUF` |
| `0x04000000` | FB shadow 640×480×32bpp | `house.c` `SH_BUF` |
| `0x04200000` | UHCI frames / mouse | `mouse.c` `U_BASE` |
| `0x04800000` | fmath arena (`FMATH_BASE`, default 2 MiB) | `fmath.h` |

**VGA text geometry:** `COLS=80`, `VROWS=23` scroll rows; row 23 status; row 24 input. Scrollback `LOGN=512` lines.

**Key codes (internal):** `K_UP 0x100`, `K_DN 0x101`, `K_PGUP 0x102`, `K_PGDN 0x103`, `K_HOME 0x104`, `K_END 0x105`, `K_LEFT 0x106`, `K_RIGHT 0x107`, `K_DEL 0x108`.

---

## 6. Disk I/O (AHCI)

**File:** `boot/ahci.c`

- Scan PCI for class `0x01` / subclass `0x06` (SATA AHCI).
- Up to **`PMAX` 16** ports; present if SSTS DET == 3.
- ATAPI signature `0xeb140101` marked optical (listed, not formatted as IFS data).
- Reads/writes: ATA commands **`0x25`** (READ DMA EXT) / **`0x35`** (WRITE DMA EXT); 48-bit LBA as **two `u32` halves** (`lba_lo`, `lba_hi`).
- Max sectors per issue: **`MAXSEC` 32**.
- Identify: `0xec` (ATA) / `0xa1` (ATAPI IDENTIFY PACKET).

**Compat rule:** emulate or provide AHCI + 512-byte sectors. Pure IDE PIO without AHCI is outside the tested Infinit path.

---

## 7. IFS2 filesystem (on-disk) — primary FS compat surface

**File:** `boot/ifs.c`  
**Magic:** bytes `I F S 2` at the start of the **superblock sector**.

### 7.1 Volume kinds (installer / `ifs_kind`)

| Code | Word | Meaning |
|------|------|---------|
| 0 | disc | Optical / ATAPI |
| 1 | infinit boot | Bootable Infinit (TPB + kernel) |
| 2 | infinit files | IFS2 data volume |
| 3 | empty | Blank / formattable |
| 4 | windows | Protected foreign |
| 5 | linux | Protected foreign |
| 6 | bsd | Protected foreign |
| 7 | other | Protected foreign |

**Policy:** `format` / install wipe **only** blank or Infinit layouts unless the user names the OS word (`windows`/`linux`/`bsd`/`other`) or confirms in `install look`. Foreign signatures are not auto-wiped.

### 7.2 Superblock (1 sector at volume `base_lo`/`base_hi`)

Little-endian `u32` fields (`w32`/`r32` in `ifs.c`):

| Offset | Field |
|--------|-------|
| 0–3 | `'I''F''S''2'` |
| 4 | version word (`2`) |
| 8 | `total_lo` (sector count low) |
| 12 | `total_hi` |
| 16 | `root_lo` (root directory LBA low) |
| 20 | `root_hi` |
| 24 | `root_secs` (root dir size in sectors; default **8**) |
| 28 | `free_lo` (bump allocator tip) |
| 32 | `free_hi` |
| 36 | `base_lo` (super LBA; FS start) |
| 40 | `base_hi` |
| 44 | `nhole` (free-list hole count, max `FMAX` 24) |
| 48+ | holes: each 12 bytes = `lo`, `hi`, `n` (sector run) |

On a **boot disk**, FS base is after the kernel image (MBR stays; kernel sectors reserved). On a **data disk**, base is typically LBA 0 (whole image is IFS2).

### 7.3 Directory entry (`struct dent`) — **64 bytes**

```c
struct dent {
    char name[40];   /* NAME 40; NUL-ish C string in practice */
    u32  lba_lo;
    u32  lba_hi;
    u32  size;       /* file byte size */
    u16  secs;       /* low 16 of sector count */
    u16  flags;      /* 1 = file, 2 = directory */
    u8   pad[8];     /* pad[0], pad[1] extend secs to 32-bit */
};
```

Effective sector count:  
`secs | (pad[0]<<16) | (pad[1]<<24)` (`dent_secs` / `set_secs`).

Directory tables are **contiguous sector runs** of dents (root uses `root_secs`, often 8 → 8×512/64 = **64 entries** at root capacity for that default). Nested dirs allocate their own sector runs.

**I/O chunking:** file put/copy/alloc uses **`CHUNK` 16** sectors at a time. Name limit **`NAME` 40**. Max volumes **`VMAX` 16**, dir depth stack **`DMAX` 16**, free holes **`FMAX` 24**.

### 7.4 In-memory FS scratch (not on disk)

| Address | Use |
|---------|-----|
| `0x340000` | Current directory `dents` |
| `0x350000` | One-sector / work `block` |
| `0x360000` | Super |
| `0x500000` | Large scratch |

### 7.5 Typical guest paths (seeded)

`users/<name>/` (with `pass`, mail trees), `demos/`, `scripts/`, `custom/`, `ai/`, config files such as `account.cfg`, `theme.cfg`, `prompt.cfg`, `defaults.cfg`, `presets/`, `saver.cfg`.

**Accounts:** password file `users/<name>/pass`. Default admin after seed: **`root` / `root`**. Compat logins historically also include demo names; treat `users/*/pass` as authoritative.

### 7.6 What a FS compat layer must implement

1. Detect `IFS2` magic; parse super + holes.
2. Walk directory sector runs; parse 64-byte dents; honor `flags==2` as directories.
3. Read/write file extents (`lba_*`, `secs`, `size`).
4. Allocate via bump `free_*` and/or hole list; rewrite super.
5. **Never** format foreign kinds 4–7 without explicit user intent.
6. Respect boot-disk base LBA (skip MBR+kernel).

Host-side seeding for this tree is `tools/host/write_iso.py` (`IFS2` class, used by `./make`). `infinit-build` looks for `tools/host/suite_core.py`, which is not in this tree.

---

## 8. Shell, TPL, and tasm (behavioral surface)

### 8.1 Session model

1. Login prompt (`user:` / password) — serial clients must wait for `user:` and send **CR (`\r`)**.
2. Prompt default: `` `> ` `` (configurable via `prompt`).
3. Line editor: caret, history (`HISTN` 32 × `HISTC` 160 @ `0x580000`), clipboard, scrollback.
4. Dispatch: top-level commands (Appendix A of USER-MANUAL) → builtins → defs → `./file` / `run` → URL-ish tokens → `clank`.

**Important:** a bare name ending in `.tpl` is rejected (`use ./ or run`). Scripts: `./file.tpl` or `run file.tpl`.

### 8.2 TPL (language + shell)

- Same runner as interactive shell; TPL 0.0003 mechanics (connectors `then`/`and`/`or`/`not`, `if`/`until`/`while`/`def`, `$vars`).
- Caps: lines, line length, variables, variable text, and def bodies grow until that shell's pool is full (`memory full`). The kernel shell pool is 48 MiB and the HomeDesk shell pool is another 48 MiB. Def count **`MAXDEF` 12**. List count **`MAXLIST` 16**. Call parameters `$1`…`$9` keep 63 characters. Tasks **`NTASK` 4**, each with a 2 MiB script pool. Cooperative preemption at line boundaries / inside `until`/`sleep` (slice charges, not hardware context switch). At the prompt, `inc` and `dec` are tasm instructions.
- `math` / `fmath` for numbers; fmath is arbitrary-precision decimal in arena `@ FMATH_BASE`.
- `go <rest>` expands `$vars` then `run_line`; use this for dynamic command execution from scripts.
- `$` expansion is **not** applied on every command path. `put`, `open`, `go`, and `fb` expand.

Reference interpreter for language intent (host, separate tree): TPL 0.0003 under the author’s `tpl` workdir — Infinit’s kernel mirrors the mechanics **without** calling that tree at runtime.

### 8.3 tasm

- JIT buffer `@ 0x310000`.
- Ops: mov/add/sub/mul/div/mod, bitwise, cmp/jcc, for/fn/loop, `prn`, `eko`, `sleep`, `beep`, `time`/`cmos_*`, etc. (USER-MANUAL Part IV).
- **Limits:** no port I/O ops, no memory operands in the built set.
- Mix with TPL in one script (`tasm` … `end`).

### 8.4 Display dump (remote compat)

Commands `display` / `shot` / `screenshot` / `screen dump|…` print:

```
---DISPLAY---
…80-column VGA text rows…
---END---
```

Sanitized printable text; used by host InfinitLink “Show display”.

---

## 9. Networking

### 9.1 Link layer

- Driver: RTL8139 (`boot/net.c`).
- `link on` → DHCP (QEMU user-net typically `10.0.2.15` / gateway `10.0.2.2`).
- **TCP is client-only** (no listen socket in guest).

### 9.2 HTTP / clank

- Guest fetches via TCP; in QEMU often to `10.0.2.100:80` host proxy (`tools/host/page`).
- That helper answers `GET /gh/PATH` from the GitHub `marts` branch, `GET /fetch?u=` for an http or https address, and `GET /mine/NAME` from `tools/host/mine` or `INF_HOST_DIR`. A body over 47000 bytes is refused and nothing is written. A download address is one shell word, kept whole up to 199 characters.
- Bare `www.` / `http` / `.com` tokens can dispatch to `clank`.

### 9.3 InfinitMail — UDP **7421**

**File:** `boot/mail.c` · **Guide:** `docs/guides/INFINITMAIL.md`

- Magic prefix: **`IM01` + type letter**.
- Textual key/value body (newline-separated), e.g. chat:

```
IM01C
from=user@domain
nick=…
to=…
text=…          # or sealed hex form when seal on
```

| Type | Role |
|------|------|
| `IM01P` (+ related) | Presence |
| `IM01W` | Who / online |
| `IM01C` | Chat |
| `IM01M` | Mail / share-shaped |
| `IM01F` / `IM01R` | Find / intro (IP exchange) |
| `IM01X` | Opaque relay through rendezvous |
| `IM01S` / `IM01G` | Directory gossip |

**Seal (default on):** XOR-style seal from from+to addresses; hex in packet (`sealed=1`, `data=`). Rendezvous may forward **opaque** blobs without reading bodies. This is a light peer seal, not modern PKI.

On-disk mail under `users/<login>/mail/` (`profile`, `inbox`, `sent`, `download`).

### 9.4 Repos / marts / sites

**File:** `boot/repo.c`

| UDP port | Role |
|----------|------|
| **7422** | Repos (`REPO_UDP`) |
| **7424** | P2P sites (`SITE_UDP`) |

Chunking: `REPO_CHUNK` 1024; whole datagram preference `REPO_WHOLE_MAX` ~1100; site pages up to `SITE_MAX` 12000 staged at `0x03700000`.

### 9.5 Cable (serial peer)

38400 8N1 on COM1/COM2 — text chat/relay between machines (`boot/cable.c`). Fits QEMU serial and null-modem; not a TCP server.

### 9.6 InfinitLink (host remote)

- `./infinit remote` opens the QEMU serial on TCP port 7420. `INF_REMOTE_PORT` changes it.
- This tree does not include `infinit-remote` or `tools/host/infinit_remote.py`.
- The bytes on that port are the same serial console as a person at the prompt.

---

## 10. Graphics and sound

| Feature | Interface | Notes |
|---------|-----------|-------|
| VGA text | default UI | white-on-black `0x0f`; block cursor |
| Framebuffer API | `fb pixel|line|box|clear|ink|peek|show` | shadow `@ 0x04000000`, 640×480×32 `0x00RRGGBB`; `fb show` blits |
| PNG | `png path` / `open` | decode rejects interlaced / oversized |
| Draw / Land Drive | `draw …`, `draw drive` | wireframe / driving game in `house.c` |
| Screensaver | `screensaver` (+ `saver`/`ss` aliases) | ascii / tpl / png / blank |
| PC speaker | `sound` / `beep` | mono PIT |
| AC97 | unmute + `ac97_play` PCM | true stereo binaural not available on PC speaker |

---

## 11. Tasks, scheduling, defaults

| Knob | Value / behavior |
|------|------------------|
| `NTASK` | 4 cooperative tasks |
| Slice | line-boundary charges (`TSLICE` / `SCHED_SLICE` in kernel) |
| `schedule` | periodic file run; `schedule save|restore`; `settings rm` rate-monotonic |
| `defaults`/`preset` | persistent knobs (`boot/defaults.c`); presets on IFS |
| `template` | command allow-list (`template.cfg`) |
| `solo` | foreground program gets CPU preference |

---

## 12. Install / live media policy (compat + safety)

- Live CD/DVD boot remains supported; persistent writes go to attached SATA/IFS disks.
- Install copies running kernel + embedded MBR onto **empty or Infinit boot** disks; refuses foreign OS partitions unless the user types the OS word or confirms in `install look`.
- ISO build: `tools/host/write_iso.py` (floppy El Torito → HD El Torito → pure Python fallback). Official run path still prefers **HDD boot** + ISO as data/cdrom.

---

## 13. Image and build artifacts (host)

| Artifact | Role |
|----------|------|
| `infinit-os-<ver>.img` | Boot disk (MBR+kernel+optional IFS) |
| `infinit-os-<ver>-data.img` | IFS2 data disk |
| `infinit-os-<ver>.iso` | Optical image |
| `dist/CURRENT` | Newest pointer + **built timestamp** |
| `dist/builds/stamps/YYYY-MM-DD/<hour>/<visual>-<name>/` | Per-build archive |

Build: `./make` (kernel/ISO shell) or `./infinit-build` (modules, seed, custom names). Module stubs when optional drivers off: `dist/modules.env` / `tools/host/stubs`.

---

## 14. Compatibility layer cookbook

### A. “I want to read Infinit disks from my OS / host tool”

Implement §7 (IFS2). Start read-only: super → root dents → file extents. Use 512-byte LBAs. Test against `dist/builds/0.0003/*-data.img`.

### B. “I want Infinit to see my disk”

Write a valid IFS2 super + root directory; keep names ≤40; `flags` 1/2; consistent `size`/`secs`. For bootable media also provide TPB MBR + kernel sectors (§3) or ship data-only and let Infinit boot its own image.

### C. “I want chat/mail with Infinit boxes”

UDP 7421, `IM01*` framing (§9.3). Bring `link on` + `mail on` on Infinit; match `from`/`to` addresses for seal. LAN broadcast/presence first; add explicit IPs with `mail add` when needed.

### D. “I want remote control like InfinitLink”

Expose a **serial console** (or QEMU serial TCP). Speak the shell: wait for `user:`, login, wait for `>`, send commands ending in `\r`. Parse `---DISPLAY---` dumps for screen.

### E. “I want a language-compatible twin”

Reimplement TPL 0.0003 + tasm subset + the command index (USER-MANUAL Appendix A). You will not binary-run Infinit kernel modules; you match **behavior and files**.

### F. “I want networking sites/repos”

UDP 7422/7424; study `boot/repo.c` packet builders the same way as mail (textual/chunked UDP). Keep datagrams within the whole/chunk limits.

### G. What you should **not** assume

- Linux syscalls, ELF dynamic linking, or `/proc`.
- Stable IRQ-driven completion for all devices (many paths poll).
- That ISO-alone El Torito HDD boot works in every SeaBIOS.
- That IDE-without-AHCI matches official storage.
- That seal equals cryptography suitable for hostile WAN.

---

## 15. Wire-level and on-disk checklist (print this)

- [ ] MBR `0xAA55`, optional `TPB` @ `0x1b0`, sector count @ `0x1b4`
- [ ] Kernel loaded at `0x8000`, long mode, 4 GiB identity map
- [ ] AHCI + 512 B sectors + 48-bit LBA halves
- [ ] IFS2 magic, super field table, 64-byte dents, flags 1/2
- [ ] Boot FS base after kernel; data FS often LBA 0
- [ ] VGA 80×25 @ `0xb8000`; display dump markers
- [ ] UDP 7421 `IM01*`; 7422 repos; 7424 sites
- [ ] TCP client-only; HTTP often via host proxy in QEMU
- [ ] Serial 38400 cable; InfinitLink serial TCP ~7420
- [ ] Login `users/<name>/pass`; default seed `root`/`root`
- [ ] No foreign wipe without explicit OS word

---

## 16. Suggested reading order for foreign OS authors

1. This document (§0–§7, §14).
2. `boot/mbr.S`, `boot/entry.S`, `boot/kernel.ld` (boot).
3. `boot/ahci.c` + `boot/ifs.c` (storage — **highest value for disk compat**).
4. `boot/mail.c` + `docs/guides/INFINITMAIL.md` (UDP peer).
5. `boot/net.c`, `boot/repo.c` (link + P2P).
6. `boot/kernel.c` shell dispatch / TPL / tasm sections (behavioral twin).
7. `docs/USER-MANUAL.md` Parts I–IV and Appendix A (command surface).
8. `tools/host/write_iso.py` IFS seed and El Torito ISO (`./make`). `suite_core.py` is not in this tree.

---

## 17. Source map (live `boot/`, approximate lines)

| File | Role | ~Lines |
|------|------|--------|
| `kernel.c` | Shell, TPL, tasm, UI, accounts, install hooks | 11000+ |
| `repo.c` | Repos / marts / sites UDP | 2250 |
| `mail.c` | InfinitMail | 2059 |
| `ifs.c` | IFS2 | 1482 |
| `house.c` | PNG/draw/fb/Land Drive/PCM | 1341 |
| `net.c` | RTL8139, clank, download | 1356 |
| `fmath.c` | Arbitrary decimal | 1191 |
| `defaults.c` | Presets / knobs | 704 |
| `mouse.c` | UHCI | 478 |
| `png.c` | PNG decode | 453 |
| `cable.c` | Null-modem text | 321 |
| `ahci.c` | SATA | 264 |
| `sound.c` | Beep / AC97 unmute | 195 |
| `bones.S` | Port/mem/VGA helpers | 125 |
| `mbr.S` | BIOS MBR | 117 |
| `entry.S` | Long-mode trampoline | 100 |
| `kernel.ld` | Link script | 24 |
| `fmath.h` / `defaults.h` | Knobs | small |

Host tools that matter for compat: `tools/host/write_iso.py`, `page`, `iso_bundle.py`. `suite_core.py` is not in this tree.

---

## 18. Versioning and contact surface

- **OS version:** 0.0003 (`VERSION`).
- **License:** root `LICENSE` (v0.0001) — personal use allowed; commercial redistribution of the OS needs author authorization. Building a **separate** hobby OS that interoperates is a peer project; do not ship Infinit’s code or trademarked product as yours without permission.
- **Build stamps:** `dist/builds/stamps/…` record when an image was produced.

---

*End of technical breakdown for Infinit OS 0.0003. When in doubt, the live `boot/` sources and a hex dump of a known-good `-data.img` win over older manuals.*
