# infinit OS
Turn a PC on and start typing.
The shell speaks TPL. tasm is right there when you want the processor.
One disc is the whole machine. Boot 0.0003 and log in as root / root.
Manuals, TPL, and tasm: https://github.com/tatorinfinit/Infinit-OS/wiki
Author: Tator Infinit  
Full system reference: `USER-MANUAL.md` (Parts 0–XVI, Chapters 0–52)  
License: Custom infinit OS License — see `LICENSE`

---

## 1. Overview

infinit OS is an operating system for x86‑64 personal computers. The entire system—boot loader, kernel, shell, programming languages, filesystem, device drivers, network stack, and media decoders—resides in a single freestanding kernel image built from source files in `boot/`. It boots directly on physical PC hardware and in QEMU without any external runtime or host operating system.

**The system provides full control.** From the first instruction the CPU executes to the last byte of machine code, infinit OS exposes every layer to the user. There are no hidden subsystems, no protected kernel spaces, and no privilege rings that stand between the user and the hardware. The user can inspect, modify, and run any code on the machine with no restrictions imposed by the operating system itself.

The system is bootstrapped from a 512‑byte Master Boot Record that loads the kernel, switches the CPU from 16‑bit real mode through 32‑bit protected mode into 64‑bit long mode, builds its own page tables and global descriptor table, and calls the C entry point `kmain`. From that single transition onward, all code—kernel, shell, TPL scripts, and tasm assembler output—runs at the same privilege level. Raw x86‑64 machine code can be written with tasm, TPL constructs compiled to native speed, and executed directly on the CPU. There is no interpreter overhead for core operations, no system-call gate, and no interrupt vector table. All activity is polled, deterministic, and operates under user control.

This README provides a concise but thorough technical overview. Complete command references, on‑disk formats, engineering detail, and the licensing terms are in `USER-MANUAL.md` and `LICENSE`.

---

## 2. Provenance, Development Machine, and License

### 2.1 Author
infinit OS 0.0001 is developed by **Tator Infinit**. Authorship covers the kernel, boot code, TPL language, tasm assembler, drivers, decoders, documentation, and build system.

### 2.2 Development and target machine
Development and testing were performed on an x86‑64 Linux host machine, using QEMU for execution. The target machine class is a standard BIOS‑booted PC with the following devices:

- AHCI SATA disk controller
- PS/2 keyboard and mouse; USB mouse polling supported
- VGA text mode and 640×480 framebuffer
- PCI RTL8139‑class Ethernet controller (vendor `0x10EC`, device `0x8139`)
- AC97 audio codec
- UART serial port at `0x3F8`

The same kernel image runs on physical hardware and under QEMU (`./run-qemu`, `infinit`, `infinit full`, `infinit window`, `INF_SERIAL=1 infinit`).

### 2.3 Custom license
Distribution and use are governed by the custom infinit OS License in the `LICENSE` file. The license terms are summarised below; the full text controls.

- **Personal use** on owned hardware is permitted without restriction.
- **Commercial use** as an end‑user operating system—including commercial deployment and use as a server platform—is permitted without modification for sale.
- **Distribution** of the OS or any derivative for commercial or educational purposes is restricted to the official source designated by the author, or to sources later designated official by the author.
- **Personal, non‑profit sharing** is permitted; profit from distribution is not.
- **Educational use** is allowed on a non‑profit basis, including classroom use by a teacher with students. Redistribution or sale of the OS in an educational context requires authorisation.
- **Modification and forking** for personal use are permitted. Re‑branding, passing off the work as another party’s, and distribution of forks for profit or re‑branding require explicit written authorisation from the author.
- The software is provided **“as‑is”** without warranty. The author retains all rights in infinit OS and its components, including TPL and tasm.

execution is governed solely by the interfaces defined in this system.

---

## 3. System Structure

The architecture is a single freestanding kernel image with all subsystems integrated. There is no external runtime, package loader, or separate service layer.

| Layer | Implementation | Function |
|---|---|---|
| Boot | `boot/mbr.S`, `boot/entry.S`, `boot/bones.S` | BIOS load, 16→32→64‑bit transition, page tables, GDT, entry to `kmain` |
| Kernel and shell | `boot/kernel.c` | `kmain`, TPL interpreter and JIT, tasm assembler, scheduler, command dispatch |
| Storage | `boot/ahci.c`, `boot/ifs.c` | PCI discovery, AHCI DMA, IFS2 filesystem, IFS1 conversion, disk classification |
| Network | `boot/net.c` | RTL8139 driver, ARP, IPv4, UDP, TCP client, DHCP, DNS, ICMP, `clank` |
| Graphics and sound | `boot/house.c`, `boot/png.c` | VGA text, framebuffer, PNG decode, `infhose` media, AC97 audio, `draw` |
| Input | `boot/kernel.c`, `boot/mouse.c`, `boot/bones.S` | PS/2 and UART polling, USB/PS2 mouse polling, port‑I/O helpers |
| Build | `./make`, `./build-os`, `boot/kernel.ld` | Freestanding compile, link at `0x8000`, disk and ISO image creation |

A complete file map with line counts is in `USER-MANUAL.md`, Part XV.

### 3.1 Execution model

- One privilege level after the single transition `call kmain` from the entry trampoline.
- No interrupt descriptor table, no timer IRQ, no system‑call gate.
- All asynchronous activity is polled: keyboard, mouse, disk completion, network rings, and scheduler advancement.
- Cooperative multitasking with four task slots.
- Fixed physical memory map; no heap allocator.

Determinism follows from the model: a program runs until it yields, waits for input, sleeps, or completes, without asynchronous pre‑emption by timer interrupts.

---

## 4. Boot Sequence

1. BIOS loads the 512‑byte MBR to `0x0000:0x7C00`.
2. `boot/mbr.S` checks BIOS extensions (`INT 13h AH=41h`), reads the kernel sector count patched at offset `0x1B4`, loads the kernel from LBA 1 to `0x8000` with extended reads (`INT 13h AH=42h`, maximum 32 sectors per call), and far‑jumps to `0x8000`.
3. `boot/entry.S` enables A20, loads the GDT, enters protected mode, builds identity‑mapped page tables at `0x1000`/`0x2000` using 2 MiB pages covering 4 GiB, enables PAE and long mode, and far‑jumps to the 64‑bit entry.
4. The 64‑bit entry sets the stack at `0x90000`, passes the boot drive in `rdi`, and calls `kmain`.
5. `kmain` initialises logging, history, clipboard, task binding, serial output, storage, default files, configuration, and mouse, then presents the login prompt and enters the TPL loop (`tty`).

Opcode‑level detail is in `USER-MANUAL.md`, Chapter 34. Disk‑ and CD‑installation and boot procedures are documented in `USER-MANUAL.md`, Chapters 44–45.

---

## 5. Memory Map

Physical addresses are fixed by design; the boot identity map makes 4 GiB addressable.

| Physical address | Assignment |
|---|---|
| `0x8000+` | Kernel image: `.boot`, `.text`, `.rodata`, `.data`, payload, `.bss` |
| `0x200000` | TPL source lines and variable storage |
| `0x300000` | Raw machine‑code buffer (`cpu` command) |
| `0x310000` | tasm JIT code buffer (`acode`) |
| `0x318000` | tasm string pool |
| `0x320000–0x330000` | AHCI command structures and data buffer |
| `0x340000–0x360000` | IFS2 scratch: directory, block, superblock |
| `0x400000` | VGA scrollback text; attributes at `0x40A000` |
| `0x500000` | General file‑read scratch |
| `0x580000` | Command history |
| `0x590000` | Clipboard |
| `0x600000` | `ted` editor buffer |
| `0x700000` | IFS1‑to‑IFS2 conversion staging |
| `0x800000+` | Per‑task source storage, four tasks |
| `0x03400000` | Network receive ring |
| `0x03404000` | Network transmit ring |
| `0x03410000` | `clank` page body buffer (48 000 bytes) |

---

## 6. User Control

User control is a defining property.

### 6.1 Direct access
From the `>` prompt a logged‑in user can:

- Execute tasm instructions assembled to native x86‑64 machine code.
- Access I/O ports and physical memory directly through kernel code or raw machine‑code mechanisms.
- Control disks with `drive`, `format`, `install`, and raw filesystem operations.
- Start, list, halt, schedule, and prioritise tasks with `task`, `tasks`, `hault`, `schedule`, `settings rm`, and `solo`.
- Inspect and modify all system structures, files, variables, history, and clipboard contents.

### 6.2 Accounts
Three accounts ship by default, each with full system authority:

| User | Password |
|---|---|
| `root` | `root` |
| `infinit` | `0001` |
| `tator` | `tator` |

There is no reduced‑privilege account class. Account names and passwords are managed with `account`, `account name`, and `account pass`.

### 6.3 Optional restriction
The `template` commands provide an opt‑in whitelist:

`template run`, `template exit`, `template on`, `template off`, `template save`

Template restriction is disabled by default and enabled only by explicit user action.

---

## 7. Shell, TPL, and tasm

### 7.1 Shell overview
The shell is TPL; the prompt is `>`. Commands dispatch directly to kernel C functions. Persistence, history recall, clipboard sharing with `ted`, screen scrolling, and prompt variants (`prompt user`, `prompt dir`, `prompt nolast`, `prompt last`) are provided in the kernel.

### 7.2 TPL language
TPL is both the interactive shell language and the scripting language. Programs are text files (`.tpl`) executed with `run`, invoked by name, or started in the background with `task`.

Two execution modes are available:

| Mode | Constructs | Execution |
|---|---|---|
| Interpreted | Bare names, `until`, `while`, `fmath`, file and device commands | Line‑by‑line dispatch in the shell loop |
| JIT‑compiled | `eko`/`echo`/`say`, `set`, `math`, `if`, `when`, `unless` | Lowered to tasm machine code and executed natively |

Core facilities include:

- Output: `eko`, `echo`, `say`
- Variables: `set name value`; bare‑name lookup; `inc`, `dec`; `input`
- Integer arithmetic: `math` with `+ - * / % ** ^`
- Fixed‑point arithmetic: `fmath` with three decimal places
- Control: `if`, `when`, `unless`, `until`, `while`, `goto`, `call`
- Definitions: `def`, `edit`, `list` … `end`
- Housekeeping: `clear`, `reset`, `home`, `exit`, `ruby`
- Time: `time`, clock faces (`12`, `24`, `date`, `iso`, `short`, `clock`, `long`, `full`), and `time set YYYY‑MM‑DD HH:MM:SS`
- Compilation to file: `compile file.tpl` writes a tasm version for inspection and execution

Full syntax and examples are in `USER-MANUAL.md`, Part III.

### 7.3 tasm assembler
tasm is an assembler integrated into the kernel and invoked from the shell.

Entry and exit:

```
tasm          ; enter tasm> mode
end           ; return to TPL prompt
Home          ; cancel without execution
tasm name     ; assemble and run a file
```

Operation:

1. Instructions are read line‑by‑line inside the shell.
2. The assembler resolves labels written as `:label`, register names such as `rax`, `rbx`, `rcx`, `rdx`, and variable names mapped to registers by `set`.
3. Machine code is generated into the JIT buffer at `0x310000`.
4. Strings for output are placed in the string pool at `0x318000`.
5. The generated code is called and executed directly by the CPU.

Instruction set:

| Instruction | Function |
|---|---|
| `eko` / `echo` / `say` | Print text from machine code |
| `prn [reg]` | Print register value; default `rax` |
| `mov dst, src` | Move value |
| `add dst, src` | Add source to destination |
| `cmp a, b` | Compare and set flags |
| `je label`, `jne label`, `jmp label` | Conditional and unconditional jumps |
| `inc reg`, `dec reg` | Increment and decrement |
| `set name = value` | Bind a name to a value/register |
| `until reg == value` | Loop until condition |
| `loop n` | Repeat `n` times |
| `sleep seconds` | Delay while polling other subsystems |
| `halt` | Return from generated code (`ret`) |
| `rem`, `#` | Comment |

Example:

```
tasm> mov rax, 5
tasm> add rax, 3
tasm> prn rax
tasm> eko from the assembler
tasm> halt
tasm> end
```

TPL constructs compiled to machine code and standalone tasm programs therefore execute without interpreter overhead. Interpreted TPL retains flexibility for file, device, and control operations. Hardware‑level software requiring device registers, PCI discovery, programmed I/O, or memory‑mapped I/O is implemented in freestanding C in the kernel and rebuilt into the image; procedures are in `USER-MANUAL.md`, Chapters 13A–13B.

---

## 8. Filesystem: IFS2

### 8.1 Volume model
IFS2 is a whole‑disk filesystem. The boot‑disk layout is:

| Region | Location |
|---|---|
| MBR | LBA 0 |
| Kernel | LBA 1 to `ksecs` |
| Filesystem base | `(ksecs + 1 + 7) & ~7` |
| Superblock | Filesystem base, 1 sector |
| Root directory | Base + 8, 8 sectors (4 KiB) |
| Free‑space pointer | Base + 16 |

A standalone data disk begins with the superblock at its filesystem base.

### 8.2 On‑disk structures

- Sector size: 512 bytes; addresses are 64‑bit LBA stored as low/high pairs.
- Superblock: magic `IFS2`, version 2, total sectors, root LBA and length, free pointer, volume base, hole count, and up to 24 free holes of 12 bytes each.
- Directory entry: 64 bytes — name (40 bytes), LBA low/high, file size, sector count, flags (`1` file, `2` directory), padding/high bits.
- Allocation: bump pointer with first‑fit hole reuse and coalescing, maximum 24 holes.
- Paths: absolute from `/root`; no `.` or `..` entries; parent tracking uses an in‑memory stack of depth 16.

### 8.3 Commands and detection
File operations include `dir`/`ls`, `cd`, `pwd`, `mkdir`, `open`, `put`/`write`, `del`, `ren`, `copy`, `stat`, `space`, `alloc`, `drives`, `drive N`, and `format`.

At boot the system classifies disks as: infinit boot disk, mounted IFS2 volume, IFS1 volume eligible for conversion (up to eight files staged, reformatted, and replayed), foreign bootable disk with the `0x55AA` signature left untouched, and blank disk formatted and seeded as IFS2.

Shell types are represented as text and converted on demand: text, decimal integer, fixed‑point value, boolean 0/1, named definition, and file. No enforced record types, arrays, or pointers exist in TPL.

Engineering detail is in `USER-MANUAL.md`, Part VI and Chapter 19.

---

## 9. Storage Driver

`boot/ahci.c` discovers AHCI controllers by PCI class `0x01`, subclass `0x06`, through ports `0xCF8`/`0xCFC`, reads BAR5, and enables memory and bus‑master operation. Ports are initialised by polling link state and status registers. Commands are issued as 32‑byte command‑list entries with a 512‑byte command table, a single physical‑region descriptor, and a 48‑bit LBA H2D FIS. Completion is polled through command‑issue and task‑file status registers.

Operations are `READ DMA EXT (0x25)`, `WRITE DMA EXT (0x35)`, and `IDENTIFY`/`IDENTIFY PACKET`, one to 32 sectors per transfer.

---

## 10. Tasks and Scheduler

Four task slots are provided. Scheduling is cooperative:

- Default policy: round‑robin.
- Optional policy: rate‑monotonic (`settings rm on`), shortest period first.

Commands include `task file.tpl`, `tasks`, `hault [name|id]`, `schedule file N`, `schedule save/restore name`, `cont [back|fg]`, and `solo on/off`. The scheduler advances from polling loops rather than a timer interrupt; `reset` resets shell state, while `hault` terminates tasks.

---

## 11. Network

### 11.1 Hardware and stack
The network subsystem in `boot/net.c` drives an RTL8139‑class PCI controller. Receive and transmit rings are at `0x03400000` and `0x03404000` and are polled.

Implemented protocols: Ethernet, ARP, IPv4 with checksum, UDP, TCP client, DHCP, DNS A‑record resolution, and ICMP echo.

### 11.2 Operation
- `link on` initialises the controller and performs DHCP (Discover, Offer, Request, Acknowledge; transaction `0x494E4654`; options for gateway, DNS, and server). On DHCP failure, fallback addressing is applied: `10.2.0.15`, gateway `10.2.0.2`, DNS `10.2.0.3`.
- `link`, `link eth`, and `link usb` report state.
- `link ping` sends three ICMP echo requests to the gateway.
- `link off` closes the controller.
- `tether` runs `tether.tpl` to bring the link up through TPL.
- TCP connections are outbound: ephemeral ports `41000–59999`, SYN handshake, PSH+ACK data transfer, FIN close.
- DNS queries use ID `0x1234`, source port `12345`, destination port `53`.
- `clank URL` fetches and renders a page in a 48×76 text interface. HTTPS URLs and non‑literal hosts are routed through the configured proxy at `10.0.2.100:80`; literal IPv4 HTTP requests are sent directly. Response headers are stripped before rendering.

The stack is specified as **client‑only**: it provides outbound connection, name resolution, configuration, diagnostics, and web retrieval for applications running on the machine.

---

## 12. Graphics, Video, Sound, and 3‑D

### 12.1 Text display
The primary display is VGA text mode with an 80×25 screen, scrollback at `0x400000`, paging, status‑row reporting live/scroll state, current disk, and current directory. The `ted` editor operates on the same display surface.

### 12.2 Images — PNG
`png file.png` (and `open` on a PNG) displays a decoded image.

- Colour types 0, 2, 3, 4, 6; 8 bits per sample; maximum 1024×1024; non‑interlaced.
- Full DEFLATE decoding (stored, fixed, and dynamic Huffman), Adler‑32 verification, and Paeth filtering.
- Output is BGRA in a software framebuffer.

Implementation is in `boot/png.c`.

### 12.3 Video and audio — infhose
`infhose movie` and `house` play the native `INFHOSE` container:

- Magic `INFHOSE`; frames encoded as length‑prefixed PNG, raw RGB, or PCM payloads.
- Default frame rate 8 fps.
- Audio is 16‑bit PCM at 48 kHz to the AC97 codec. Playback uses a fixed frame buffer and polled refill.

`q` or `Esc` returns to the shell.

### 12.4 3‑D — `draw`
`draw` renders a software wireframe model at 640×480:

- Built‑in cube (8 vertices, 12 faces), `draw int`, `draw float`, and `draw [float] file`.
- Model files contain text lines `v x y z` and `f a b c`, up to 4 096 vertices and 4 096 triangular faces.
- Rotation uses a 64‑entry sine table around the Y axis, perspective division by `z + 180`, and Bresenham line rasterisation into a CPU framebuffer, approximately 25 fps.

The renderer is a **wireframe path**: lines are drawn without filled rasterisation, shading, texture sampling, or depth buffering. Texture images are displayed through the PNG path as separate 2‑D images. Host‑side conversion of external glTF assets to `v`/`f` geometry, with the first texture emitted as PNG, is documented in `USER-MANUAL.md`, Chapters 13C–13D and 51.8. Conversion tools `gltftex.py`, `gltfcvt.py`, `gltfview.tpl`, and `gltftexview.tpl` support that workflow without kernel modification.

### 12.5 Sound
Audio output is AC97 PCM playback. The buffer is fixed at 4 096 frames (≈ 85 ms at 48 kHz). Short PCM streams and `infhose` audio segments are the supported playback formats.

---

## 13. Editor, Accounts, and Settings

- Editor: `ted name` opens or creates a file. Keys include arrows, Home/End, Page Up/Down, Enter, Ctrl+S save, Ctrl+Q quit, and Ctrl+Z cancel. The editor shares the shell clipboard, excluding passwords.
- Accounts: `account`, `account name NEW`, `account pass OLD NEW`.
- Settings: `settings`, `recall on/off`, `settings rm on/off`.
- Prompt and screen: `prompt`, `clear`/`cls`/`paper`, `home`, `reset`, `page`, status‑row scroll indicators.

Keyboard, editor, media, and status references are consolidated in `USER-MANUAL.md`, Part XIV.

---

## 14. Building, Installing, and Booting

### 14.1 Build requirements and products
Requirements: `cc`/`gcc`, `as`, `ld`, `objcopy`, `dd`; `genisoimage` or `mkisofs` for ISO creation.

```sh
./make
./build-os /path/to/folder
```

Products:

| File | Size | Contents |
|---|---|---|
| `infinit-os-0.0001.img` | 8 MiB | MBR and kernel boot disk |
| `infinit-os-0.0001-data.img` | 64 MiB | IFS2 data disk, initialised on first boot |
| `infinit-os-0.0001.iso` | — | Bootable CD image, when ISO tools are present |

The build compiles all freestanding C and assembly sources with `-ffreestanding -nostdlib -nodefaultlibs`, links at `0x8000` with `boot/kernel.ld`, converts to a flat binary, patches the kernel sector count into the MBR, and writes the disk images.

### 14.2 Installation
The boot image is written to a USB device or equivalent boot medium:

```sh
dd if=infinit-os-0.0001.img of=/dev/sdX bs=1M conv=fsync
```

The data image may be written to a second device. The documented procedure, CD burning, firmware boot selection, and QEMU execution are in `USER-MANUAL.md`, Chapters 33, 44, and 45.

### 14.3 Execution modes
`infinit` (windowed), `infinit full`, `infinit window`, `./run-qemu`, and `INF_SERIAL=1 infinit` (serial only). Ctrl+Alt+F toggles full screen in QEMU; Ctrl+Alt releases the mouse.

---

## 15. Hardware Range

The same kernel image operates across a wide hardware range because fixed memory regions and polled drivers scale primarily with CPU speed:

| Tier | Typical configuration | Operational characteristics |
|---|---|---|
| Low‑end | 1–2 core, ≈ 1 GHz, 512 MiB–2 GiB RAM, small SSD | Text shell, TPL, tasm, IFS2, networking, PNG, wireframe, and short audio operate within fixed buffers; large images and concurrent transfers should be sized to CPU capacity |
| High‑end | Multi‑core workstation, 32–128 GiB RAM, NVMe host storage | Identical kernel and feature set; faster builds, image decoding, transfers, and QEMU execution |

Single‑core execution, fixed buffers, the 48 000‑byte `clank` body buffer, and the 4 096‑frame audio buffer define computational ceilings independent of installed RAM. A tier matrix, programming guidance for 2‑D, 3‑D, network, and sound, and low‑end administration procedures are in `USER-MANUAL.md`, Part XIII and Chapter 52.

---

## 16. Documentation Map

The authoritative reference is `USER-MANUAL.md`. Principal sections:

| Manual part | Subject |
|---|---|
| Part 0 | Navigation tutorials and first‑session procedures |
| Introduction §§0.1–0.8 | Bootstrap, tasm, speed, user control, unrestricted design, TPL, tasm, comparative architecture |
| Parts I–II | Getting started, login, shell, folders and files |
| Part III | TPL language |
| Parts IV and 13A‑13D | tasm, software construction, hardware‑level software, glTF conversion and texture viewing |
| Part V | Tasks and scheduler |
| Parts VI and 19A‑19B | Drives, IFS2 format, storage model, variables and types, task control |
| Part VII | Network hardware, link commands, protocols, client model |
| Part VIII | PNG, infhose, `draw`, and end‑to‑end rendering pipeline |
| Part IX | `ted` editor |
| Parts X–XI | Accounts, settings, template sandbox |
| Part XII | Build, boot chain, `kmain`, memory map, AHCI, polled design, network and media internals |
| Part XIII | Low‑end to high‑end hardware, network/GPU‑less 2‑D/3‑D/sound operation, model import |
| Parts XIV‑XV | Keyboard/screen reference and source map |
| Part XVI and Chapter 46 | Installation, CD boot, architecture breakdown |
| Chapter 52 | Low‑end administration and engineering checklist |

---

## 17. Source Map

| File | Role |
|---|---|
| `boot/mbr.S` | 16‑bit MBR; kernel load |
| `boot/entry.S` | 16/32/64‑bit transition; page tables; GDT |
| `boot/bones.S` | Port I/O, block move, division, VGA helpers |
| `boot/kernel.ld` | Linker script, base `0x8000` |
| `boot/kernel.c` | TPL, tasm JIT, scheduler, shell, commands, `kmain` |
| `boot/ifs.c` | IFS2 filesystem, IFS1 conversion, disk classification |
| `boot/ahci.c` | PCI discovery and AHCI SATA DMA |
| `boot/net.c` | NIC driver, TCP/IP client stack, DHCP, DNS, `clank` |
| `boot/house.c` | Framebuffer, `infhose`, AC97 audio, `draw` |
| `boot/png.c` | PNG and DEFLATE decoder |
| `boot/mouse.c` | PS/2 and USB mouse polling |
| `./make`, `./build-os` | Build and image generation |
| `USER-MANUAL.md` | Complete system reference manual |
| `LICENSE` | Custom infinit OS License |
| `README.md` | This overview |

---

*infinit OS 0.0001 — Developed by Tator Infinit. See `LICENSE` and `USER-MANUAL.md` for full terms.*
