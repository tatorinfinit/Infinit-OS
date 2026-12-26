# infinit OS
Turn a PC on and start typing.
The shell speaks TPL. tasm is right there when you want the processor.
One disc is the whole machine. Boot 0.0003 and log in as root / root.

**Version:** infinit OS 0.0003 (`VERSION`)  
**Manual:** [`docs/USER-MANUAL.md`](docs/USER-MANUAL.md) — the same text as the root `USER-MANUAL.md`  
**Inside a booted system:** `/docs/USER-MANUAL.md`  
**License:** `LICENSE`

This file matches the 0.0003 manuals and the kernel in `boot/`. The 0.0001 README is archived on the [0.0001 release](https://github.com/tatorinfinit/Infinit-OS/releases/download/osrelease/README-0.0001.md).

## What it is

Freestanding 64-bit OS in long mode. The image includes the TPL shell, the tasm assembler, IFS2 on AHCI, an RTL8139 network client, InfinitMail, P2P repos and sites, a cable UART link, sound, PNG, infhose, draw, and HomeDesk. Sources are under `boot/`.

TCP HTTP is client-only (`clank`). InfinitMail, repos, and sites host UDP on ports **7421**, **7422**, and **7424**. There is no Unix syscall ABI. Devices are polled.

## Run it

The release disc is the full OS. Boot [`infinit-os-0.0003.iso`](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003). [`infinitos.zip`](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinitos.zip) is that same ISO. Login is `root` / `root`. Click the QEMU window so the keyboard goes to the guest.

From this tree:

```
./make
./infinit
```

| Command | Effect |
|---------|--------|
| `./make` | Kernel, IFS2 data disk, and the El Torito ISO in `dist/builds/0.0003/` |
| `./infinit` | Windowed QEMU, hard-disk boot |
| `./infinit full` | Full screen |
| `./infinit iso-boot` | Boot the ISO as a CD |
| `./infinit cd` | Prefer the CD, keep the data disk attached |
| `INF_SERIAL=1 ./infinit` | Serial console, no window |
| `./write-usb /dev/sdX` | Write the boot `.img` to a USB stick |

Burn the `.iso` for DVD. Do not `dd` the ISO onto USB. The USB image is `dist/builds/0.0003/infinit-os-0.0003.img`. The data disk is `infinit-os-0.0003-data.img`. `dist/CURRENT` names the newest build.

The same two disks are on the release, for a boot that does not use the ISO. The boot disk is [`infinit-os-0.0003.img`](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003.img). The file disk is [`infinit-os-0.0003-data.img`](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003-data.img). How to start them is [`docs/guides/BOOT-IMAGES.md`](docs/guides/BOOT-IMAGES.md).

`./infinit-build` calls `tools/host/suite_core.py`. That file is not in this tree, so the suite does not run. `./make` is the build.

Checked on the 2026-12-26 image: hard-disk boot reaches `ready`, login is `root` / `root`, and the HomeDesk shell window opens with `infinit OS 0.0003`. Arrows and Enter drive the right-click menu, the launcher, and search. cabbagé opens the folder. A physical DVD has not been burned from this machine.

## After login

The prompt is `>`. `help` prints `tpl 0.0003`. Root starts at `/`.

```
eko hello
math 2 + 2
fmath 22 / 7
dir
put note.txt hello
ted note.txt
run scripts/whatsnew.tpl
./scripts/hello.tpl
homedesk
link on
clank example.com
```

| Keys | Effect |
|------|--------|
| `ted` | Full-screen editor, 256 KiB. Ctrl+S saves. Ctrl+Q quits. A missing file starts empty. |
| `homedesk` | Desktop. The shell window opens with `infinit OS 0.0003` and runs the kernel TPL and tasm runner. It is a separate process until Shell preferences is set to Same process. Wallpaper `/backgrounds/infinit.png` stretches when the resolution changes. The launcher row cabbagé opens the current folder. Right-click runs Open, Copy, Cut, Paste, Move, Delete, Rename, Edit, Properties, stamps, and Add wall. Esc returns to the text shell. |
| `run name` | Runs `name`, `name.tpl`, `name.tasm`, then `scripts/…` |
| `./file.tpl` | Runs that file |
| `file.tpl` | Rejected. The shell prints `use ./ or run`. |
| `logout` | Back to the login prompt |
| `off` | Halt. Needs halt permission. |

`math` is integer `+ - * / % **`. `^` is xor. `fmath` is the any-size decimal engine. `eko`, `echo`, and `say` print. `set name = value` stores a variable. `def` … `end` is a routine.

## TPL and tasm

TPL is the shell and the script language. tasm is the in-kernel x86-64 assembler (`tasm`, `asm`, `tatorsasm`). They share one runner. There is no mode switch.

```
tasm
mov rax, 6
mul rax, 7
prn rax
end
```

`end` assembles and runs. Home cancels. Unresolved labels and open blocks do not run. tasm has no `in`/`out` and no memory operands. Decimals stay in `fmath`.

| Cap | Value |
|-----|------:|
| Script lines | 256 |
| Characters on a line | 160 |
| Variables | 32 |
| Defs | 12 |
| Bytes in one def | 1024 |
| Lists | 16 |
| tasm streams | 4 |

Full language: [`docs/guides/TPL-TASM.md`](docs/guides/TPL-TASM.md).

## What the disc contains

`./make` seeds `guest/scripts/`, `guest/custom/`, `guest/demos/`, `guest/root/`, and `docs/` into the IFS2 data disk inside the ISO. Factory wallpaper is `infinit.png`. Starter scripts include `scripts/hello.tpl` and `scripts/whatsnew.tpl`. Demos include `demos/fb_pixels.tpl` and `demos/subpx_streams.tpl`.

`extras/ai` and `extras/gcs` are not in this tree.

## Manuals

The manuals in `docs/` are the manuals on the disc (`/docs`) and on the [wiki](https://github.com/tatorinfinit/Infinit-OS/wiki).

| Document | What it covers |
|----------|----------------|
| [`docs/LEARN.md`](docs/LEARN.md) | Where each manual is |
| [`docs/USER-MANUAL.md`](docs/USER-MANUAL.md) | System reference |
| [`docs/WHAT-IS-NEW-0.0003.md`](docs/WHAT-IS-NEW-0.0003.md) | What 0.0003 changed |
| [`docs/guides/TPL-TASM.md`](docs/guides/TPL-TASM.md) | TPL and tasm |
| [`docs/guides/ted-guide.md`](docs/guides/ted-guide.md) | ted |
| [`docs/guides/HOMEDESK.md`](docs/guides/HOMEDESK.md) | Desktop |
| [`docs/guides/BOOT-GUIDE.md`](docs/guides/BOOT-GUIDE.md) | QEMU and bare metal |
| [`docs/guides/NETWORKING.md`](docs/guides/NETWORKING.md) | `link`, repos, marts |
| [`docs/guides/INFINITMAIL.md`](docs/guides/INFINITMAIL.md) | Mail |
| [`docs/CLANK-MANUAL.md`](docs/CLANK-MANUAL.md) | `clank` and `download` |
| [`docs/BUILD-ISO.md`](docs/BUILD-ISO.md) | Seed and ISO |
| [`docs/LAYOUT.md`](docs/LAYOUT.md) | Tree notes |

## This tree

```
boot/          kernel sources
guest/         scripts, custom, demos, root files seeded into the OS
docs/          manuals
dist/builds/   infinit-os-0.0003.iso, .img, and -data.img
tools/host/    page proxy, ISO writer, QEMU helper
make           build
infinit        QEMU launcher
write-usb      write the boot image to a stick
```

`dist/builds/0.0001/` keeps older images. `0.0002` is reserved.
