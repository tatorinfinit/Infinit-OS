# infinit OS 0.0001

**Complete System Reference Manual**

Version 0.0001 · 64-bit long mode · freestanding C and x86-64 assembly  
Audience: new users, power users, and system administrators  
Scope: opcode level through high-level user interface

---

# Part 0 — Navigation Tutorials for Beginners

This part teaches you how to find your way around this manual and around the
system itself. Read it first if you have never used a command-line operating
system. Every tutorial is a sequence of small steps you can perform in order.
Nothing here assumes you know what a command, a file, or a directory is.

## Chapter 0.A. How to Read This Manual

### 0.A.1 The three audiences
The manual is written for three readers at once:

| Reader | Wants | Where to Start |
|--------|-------|----------------|
| Beginner | To use the machine without breaking it | Part 0, then Part I |
| Power user | To write TPL and tasm programs | Part III, Part IV |
| Administrator | To install, network, and diagnose | Part XII, Part XIII |

You do not have to read the parts in order. Each part stands alone.

### 0.A.2 How the parts are organised
| Part | Title | Read It When |
|------|-------|--------------|
| 0 | Navigation Tutorials | You are new |
| I | Getting Started | You want the basics |
| II | The Shell and Everyday Commands | You want daily commands |
| III | The TPL Programming Language | You want to script |
| IV | tasm Assembler | You want raw speed |
| V | Tasks and the Scheduler | You want multitasking |
| VI | Drives, Disks, IFS2 | You want storage |
| VII | Network and Internet | You want the network |
| VIII | Media | You want video, audio, images, 3D |
| IX | ted Text Editor | You want to edit files |
| X | Accounts and Security | You want logins |
| XI | Settings | You want configuration |
| XII | System Administration | You install or engineer |
| XIII | Hardware Tiers | You choose hardware |
| XIV | Keyboard and Screen | You want key bindings |
| XV | Source Map | You want the code |

### 0.A.3 The conventions used here
| Convention | Meaning |
|------------|---------|
| `monospace` | Something you type, or a filename |
| `>` | The TPL prompt; what you see before typing |
| **Bold** | A defined term, defined in the Glossary |
| Tables | Reference material, not reading |
| Numbered steps | Do these in order |
| "Not implemented" | The feature does not exist; do not look for it |

### 0.A.4 A note on honesty
This manual describes the system as it is, not as it might be. Where a feature
is missing — servers, textures, sound recording — the manual says so plainly
instead of describing a workaround as if it were the feature.

## Chapter 0.B. Your First Session

### 0.B.1 Step one: reach the prompt
1. Start the system (Chapter 2).
2. Wait for the `>` prompt.
3. If you see a login prompt instead, log in as `root` with password `root`.

### 0.B.2 Step two: look around
Type each line, then press Enter:

```
help
ver
time
date
space
```

What each one showed you:

| Command | What You Learned |
|---------|------------------|
| `help` | The command list exists |
| `ver` | The version is 0.0001 |
| `time` | The clock works |
| `date` | The calendar works |
| `space` | The disk has space |

### 0.B.3 Step three: make and read a file
```
put note.txt hello
open note.txt
dir
```

You have now written a file, read it back, and listed the disk.

### 0.B.4 Step four: clean up
```
del note.txt
dir
```

The file is gone. This is the whole daily loop: write, read, list, delete.

## Chapter 0.C. Finding a Command When You Do Not Know Its Name

### 0.C.1 The three-step lookup
1. Read the command index in Chapter 43.
2. If the name is unknown, read the part that covers the topic.
3. If still stuck, use `help <command>` for one command's summary.

### 0.C.2 Topic-to-part quick map
| I Want To... | Go To |
|--------------|-------|
| Move around the disk | Part II |
| Write a script | Part III |
| Write fast code | Part IV |
| Run two things at once | Part V |
| Use the network | Part VII |
| Play a video or sound | Part VIII |
| Edit a file | Part IX |
| Log in as another user | Part X |
| Install to a real disk | Chapter 44 |
| Boot from a CD | Chapter 45 |
| Choose hardware | Part XIII |

## Chapter 0.D. Beginner Mistakes and Their Fixes

| Symptom | Cause | Fix |
|---------|-------|-----|
| `command not found` | Typo or unknown name | Check Chapter 43 |
| `file not found` | Wrong directory | `dir` to see where you are |
| `permission denied` | Not logged in as root | `login root` / `root` |
| Screen full of text | Output scrolled | `page` to page through |
| Nothing responds | A program is running | `esc` or `reset` |
| Disk full | Too many files | `del` old files |
| Lost mouse | Released by Ctrl+Alt | Click the window |

## Chapter 0.E. The Ten Commands to Learn First

| Order | Command | Why |
|-------|---------|-----|
| 1 | `help` | Shows what exists |
| 2 | `dir` | Shows where you are |
| 3 | `open` | Reads a file |
| 4 | `echo` | Writes a file |
| 5 | `del` | Removes a file |
| 6 | `cls` | Clears the screen |
| 7 | `ver` | Confirms the system |
| 8 | `time` | Confirms the clock |
| 9 | `page` | Handles long output |
| 10 | `reset` | Recovers from a hang |

Learn these ten and you can use the machine. Everything else is refinement.

---

# Introduction

## 0.1 How infinit OS Bootstraps Itself

infinit OS is a self-bootstrapping operating system: it starts the machine with no help from any other operating system. When the computer is powered on, the PC's BIOS loads the first 512 bytes of the disk — the Master Boot Record (MBR) — and transfers control to it. The MBR is hand-written x86-16 assembly that reads the kernel image from disk into memory, then the kernel performs a 16-bit → 32-bit → 64-bit transition, builds its own page tables, loads its own segment table (GDT), and calls its C entry point, `kmain`. From that moment on, infinit runs entirely on its own code: its own scheduler, its own filesystem driver, its own disk driver, its own shell. There is no Linux, no Windows, no third-party bootloader, and no runtime underneath it. It is self-hosting from the first instruction to the last.

The bootstrap chain, in brief:

1. **BIOS** loads the MBR at address `0x7c00` and jumps to it.
2. **MBR (`boot/mbr.S`)** reads the kernel sectors from LBA 1 into address `0x8000` using BIOS disk services, then jumps to the kernel trampoline.
3. **Entry trampoline (`boot/entry.S`)** enables the A20 line, switches from real mode to protected mode to long mode (64-bit), builds identity-mapped page tables covering 4 GiB, loads the GDT, and calls `kmain`.
4. **`kmain` (`boot/kernel.c`)** initializes the shell, storage, scheduler, and input, then presents the login prompt.

Full opcode-by-opcode detail is in Part XII, Chapter 34.

## 0.2 The Custom Assembler: tasm

At the heart of the system is **tasm**, a custom x86-64 assembler built directly into the shell. Unlike a conventional assembler that is a separate program invoked from a command line, tasm lives inside the `>` prompt. You can enter `tasm` mode and write raw CPU instructions — `mov`, `add`, `cmp`, `je`, `jne`, `jmp`, `prn`, `halt`, `loop`, `until`, `sleep`, and more — one line at a time. tasm assembles them into real machine code and executes them immediately, without writing a file to disk unless you ask it to. Because tasm is part of the operating system itself, it can be used to extend, debug, and bootstrap the OS from within the OS.

tasm supports labels (written with a leading colon, e.g. `:start`), register names (`rax`, `rbx`, `rcx`, `rdx`, and so on), and named variables created with `set`. Full details are in Part IV.

## 0.3 Speed: TPL and tasm at Native Speed

infinit OS runs code at two levels, and both are fast:

- **TPL interpreted mode.** Most shell commands are read and carried out line by line. This is flexible and easy, suitable for everyday use and scripting.
- **TPL compiled mode (JIT).** Core constructs — `eko`, `set`, `math`, `if`, `when`, `unless` — are lowered by a just-in-time compiler into tasm machine code and executed directly by the CPU. There is no interpreter overhead for these constructs; they run at native x86-64 speed.
- **tasm native mode.** Instructions written in tasm are assembled into actual machine code and run by the processor without any translation layer at runtime.

Because the system uses no interrupts and no preemptive timer, there are no context-switch storms or interrupt latencies. The CPU does exactly what you tell it, when you tell it. Details are in Part XII, Chapter 38.

## 0.4 User Control: What the User Can Do

infinit OS gives the user direct, unrestricted access to the machine. There is no sandbox, no permission model, and no privileged subsystem that the user cannot reach. Once logged in, the user at the `>` prompt controls the hardware and the kernel through the same interfaces the kernel uses internally.

### 0.4.1 Direct hardware access
From the `>` prompt, a user can:

- **Issue raw x86-64 machine code.** Enter `tasm` mode and write instructions such as `mov`, `add`, `cmp`, `je`, `jne`, `jmp`, `prn`, `halt`, `loop`, `until`, `sleep`, `set`, and `out`-style port operations. tasm assembles them into real machine code and executes them immediately.
- **Access I/O ports directly.** There is no I/O permission bitmap and no ring-3 restriction. A tasm program can read and write hardware ports (for example, the PS/2 controller at `0x64`/`0x60`, the UART at `0x3F8`, or the AHCI BAR registers) without going through a driver.
- **Read and write physical memory.** Memory above 1 MiB is laid out at fixed physical addresses (see Part XII, Chapter 36). A user program running under tasm can read or write any of those addresses, including the VGA scrollback buffer at `0x400000`, the AHCI command buffers at `0x320000`, and the per-task storage at `0x800000+`.
- **Control the disk and filesystem.** The user can format disks, create and delete files, read and write raw sectors, and switch between drives with `drive N`. There is no protected filesystem boundary preventing a user from overwriting the boot loader or the kernel image.
- **Control the scheduler.** The user can start background tasks (`task name.tpl`), list them (`tasks`), stop them (`hault name`), change the scheduling policy (`settings rm on`), and give one program the whole CPU (`solo on`).

### 0.4.2 Default accounts and authority
Three accounts ship with the system:

| User | Password | Privilege level |
|------|----------|-----------------|
| root | root | Full administrative access |
| infinit | 0001 | Full user access |
| tator | tator | Full user access |

There is no concept of a "limited" or "guest" account. Every logged-in account has the same ability to run tasm, access hardware, format disks, and modify system files. Account names and passwords can be changed with the `account` command (Part X, Chapter 29).

### 0.4.3 The optional template sandbox
The only restriction available is **opt-in**. The `template` commands let an administrator limit which commands are available:

| Command | Effect |
|---------|--------|
| `template run` | Limit commands to a saved whitelist. |
| `template exit` | Leave template mode. |
| `template off` | Disable template restrictions until `template on`. |
| `template on` | Re-enable template restrictions. |
| `template save` | Keep the command list across a reboot. |

By default the template sandbox is off. The user is not restricted unless they explicitly enable restrictions.

---

## 0.5 Why infinit OS Is Unrestricted

infinit OS is unrestricted by design. Unlike Linux, Windows, or macOS, it does not separate the user from the kernel with privilege rings, system calls, or hardware-enforced memory protection. The reasons are rooted in its construction:

### 0.5.1 No CPU privilege rings
A traditional OS runs user programs in ring 3 and the kernel in ring 0. The CPU enforces this separation: ring-3 code cannot execute privileged instructions, access I/O ports, or modify page tables without trapping to the kernel.

infinit OS does not use this model. After the 16-bit → 32-bit → 64-bit transition, the processor enters long mode and calls `kmain`. From that point forward, all code — kernel, shell, tasm programs, and user scripts — runs at the same privilege level. There is no ring-3 sandbox. The CPU does not block a user program from executing `cli`, `hlt`, `lgdt`, or `out`.

### 0.5.2 No syscall or sysenter interface
A traditional OS exposes a system-call interface (for example, `syscall` on x86-64 Linux) so user programs can request kernel services in a controlled way. infinit OS has no such interface.

The **only** privilege transition in the entire operating system is the single `call kmain` from the entry trampoline (`boot/entry.S`). After that, there are no gates, no `syscall`/`sysenter`, no interrupt vector table (IDT), and no task state segment (TSS). A user program does not "ask the kernel" to do something; it does it directly, or it runs shell/TPL/tasm code that manipulates hardware and memory itself.

### 0.5.3 Poll-driven design, no interrupts
A traditional OS relies on interrupts: the keyboard, mouse, timer, disk, and network card all raise interrupts that the kernel handles through an IDT. infinit OS has no IDT. Everything — keyboard, mouse, disk, scheduler — is **polled**. The kernel repeatedly asks each device, "anything new?" There is no asynchronous kernel takeover of the CPU. The user's code runs until it yields or finishes.

### 0.5.4 No malloc, no process isolation
infinit OS has no heap allocator and no per-process address spaces. Memory is a fixed physical map (Part XII, Chapter 36). There is no `mmap`, no `brk`, and no `malloc`. Every program sees the same physical memory. A tasm program can read the keyboard buffer, the clipboard, the command history, or the IFS scratch area simply by addressing the right physical location.

### 0.5.5 Freestanding C, no libc
The kernel is compiled freestanding (`-ffreestanding -nostdlib -nodefaultlibs`). There is no C standard library, no dynamic linker, and no runtime underneath the OS. The user is not protected from the kernel; the user *is* effectively running with kernel authority.

### 0.5.6 Design philosophy: the user is the administrator
infinit OS assumes the person sitting at the keyboard is the administrator. There is no separate "admin mode" to elevate into, because there is no lower mode to elevate from. If you can log in, you can format the disk, overwrite the kernel, shut down the machine, or execute arbitrary machine code. The system trusts the user completely by default.

---

## 0.6 The TPL Language

TPL (Template) is the built-in programming language and interactive shell of infinit OS. Everything typed at the `>` prompt is TPL. TPL is designed to be simple enough for a new user to type `dir` or `put name text`, yet powerful enough to write loops, decisions, variables, and compiled programs.

### 0.6.1 Two execution modes
TPL works in two modes:

| Mode | What happens | Speed | Best for |
|------|--------------|-------|----------|
| Interpreted | Each line is read and carried out immediately by the shell loop. | Slower, but flexible. | Everyday commands, interactive use, simple scripts. |
| Compiled (JIT) | Core constructs are lowered by a just-in-time compiler into tasm machine code and executed directly by the CPU. | Native x86-64 speed; no interpreter overhead. | Performance-critical loops, math, repeated operations. |

**Compiled to machine code (fast):** `eko`, `set`, `math`, `if`, `when`, `unless`.

**Always interpreted (flexible):** a bare variable name, `until`, `while`, `fmath`, and the file commands (`put`, `dir`, `cd`, `open`, etc.).

### 0.6.2 Core language words
| Word | Purpose | Mode |
|------|---------|------|
| `eko` / `echo` / `say` | Print text to the screen. | Compiled |
| `set name value` | Store a value under a name. | Compiled |
| `math expression` | Integer arithmetic (`+ - * / % ** ^`). | Compiled |
| `fmath expression` | Decimal (floating-point) arithmetic. | Interpreted |
| `if` / `when` | Do something when a condition is true. | Compiled |
| `unless` | Do something when a condition is false. | Compiled |
| `until` | Repeat until a condition is met. | Interpreted |
| `while` | Repeat while a condition is true. | Interpreted |
| `def name body` | Define a reusable block. | Interpreted |
| `edit name body` | Change an existing block. | Interpreted |
| `call name` | Run a named block. | Interpreted |
| `goto label` | Jump to a labeled position. | Interpreted |
| `list name` | Create or edit a named list of lines (ends with `end`). | Interpreted |

Typing a bare name looks up its stored value.

### 0.6.3 Math operators
| Operator | Meaning | Example | Result |
|----------|---------|---------|--------|
| `+` | addition | `math 2 + 3` | `5` |
| `-` | subtraction | `math 10 - 4` | `6` |
| `*` | multiplication | `math 3 * 4` | `12` |
| `/` | division | `math 8 / 2` | `4` |
| `%` | remainder | `math 7 % 3` | `1` |
| `**` | power | `math 2 ** 3` | `8` |
| `^` | XOR (exclusive or) | `math 5 ^ 3` | `6` |

### 0.6.4 Compiling TPL to a file
```
compile file.tpl
```
Writes a tasm assembly version of `file.tpl` to `file.tpl.tasm`. The resulting file can be inspected or run with `tasm file.tasm`.

### 0.6.5 Time and clock
| Command | Effect |
|---------|--------|
| `time` | Print the current clock using the current face. |
| `time 12` / `time 24` | 12-hour or 24-hour clock face. |
| `time date` / `time iso` / `time short` / `time clock` / `time long` / `time full` | Change the clock display face. |
| `time set YYYY-MM-DD HH:MM:SS` | Set the system clock. Example: `time set 2026-12-04 15:04:05`. |

Full details are in Part III (Chapters 6–11).

---

## 0.7 The tasm Language

tasm is the custom x86-64 assembler built directly into the shell. It is not a separate program on disk; it lives inside the `>` prompt and is part of the kernel itself (`boot/kernel.c`).

### 0.7.1 Entering and leaving tasm
```
tasm
```
The prompt changes to `tasm>`. Type instructions, one per line. Type `end` to return to the normal prompt. Press **Home** to cancel without running.

To assemble and run a file:
```
tasm name
```

### 0.7.2 Instructions
| Instruction | Effect |
|-------------|--------|
| `eko` / `echo` / `say` | Print the following text from machine code. |
| `prn [reg]` | Print the value of a register (defaults to `rax`). |
| `mov dst, src` | Move a value into a register or name. |
| `add dst, src` | Add `src` to `dst`. |
| `cmp a, b` | Compare two values (sets flags for jumps). |
| `je label` | Jump if equal (previous comparison was equal). |
| `jne label` | Jump if not equal. |
| `jmp label` | Unconditional jump to a label. |
| `inc reg` | Increment register by 1. |
| `dec reg` | Decrement register by 1. |
| `set name = value` | Assign a value to a named register/variable. |
| `until reg == value` | Loop until register equals value. |
| `loop n` | Loop `n` times. |
| `sleep seconds` | Pause for the given number of seconds. |
| `halt` | Return from machine code (equivalent to `ret`). |
| `rem` / `#` | Comment (ignored). |

Labels are written with a leading colon, e.g. `:start`.

### 0.7.3 Registers and variables
tasm understands common register names (`rax`, `rbx`, `rcx`, `rdx`, and so on). The `set` command maps variable names to registers, so a name like `n` can be used in place of a register in later instructions.

### 0.7.4 Memory layout for tasm
| Physical address | Purpose |
|------------------|---------|
| `0x310000` | tasm JIT code buffer (`acode`) — where assembled machine code lives. |
| `0x318000` | tasm string pool — where text strings for `eko` are stored. |
| `0x300000` | Raw CPU machine-code buffer (`cpu` command). |

### 0.7.5 Example tasm session
```
infinit> tasm
tasm> eko from the assembler
tasm> end
```

Full details are in Part IV (Chapters 12–13).

---

## 0.8 How infinit OS Differs from Unix, Linux, Minix, BSD, and Windows

infinit OS is a from-scratch, 64-bit hobby operating system written in freestanding C and x86-64 assembly (about 11,000 lines). It is not a variant of Unix, Linux, Minix, BSD, or Windows, and it does not run on top of any of them. It boots the machine itself and exposes its own internals from the first instruction to the shell.

### 0.8.1 The short answer
| System | What it is | infinit OS relationship |
|--------|------------|-------------------------|
| Unix | Original 1970s operating system family; multi-user, preemptive, file-oriented | Not Unix; no multi-user kernel, no signals, no `fork`, no `exec` |
| Linux | Monolithic Unix-like kernel with VFS, ELF, glibc, systemd | Not Linux; no ELF loader, no VFS, no libc, no systemd |
| Minix | Microkernel teaching OS; user-space servers and drivers | Not Minix; no microkernel, no user-space servers, no IPC |
| BSD | Unix derivative (FreeBSD/OpenBSD/NetBSD); monolithic, ports, jails | Not BSD; no ports, no jails, no `cdev`, no sysctl |
| Windows | Hybrid NT kernel; Win32 API, NTFS, registry, drivers | Not Windows; no NT, no Win32, no NTFS, no registry |

### 0.8.2 Side-by-side construction
| Subsystem | Unix / Linux / BSD | Minix | Windows | infinit OS |
|-----------|--------------------|-------|---------|------------|
| Boot | Bootloader (GRUB, UEFI) → kernel | Bootloader → microkernel | UEFI/BIOS → bootmgr → NT loader | BIOS → MBR → 16/32/64-bit → `kmain` |
| Kernel shape | Monolithic (Linux/BSD); microkernel (Minix) | Microkernel | Hybrid NT | Single freestanding kernel; no user/kernel split |
| Privilege | Ring 0 kernel, ring 3 user | Ring 0 microkernel, ring 3 servers | Ring 0 kernel, ring 3 user | No rings; one `call kmain` |
| System calls | `syscall`/`sysenter`, many numbers | IPC messages | Win32 API / NT syscalls | None |
| Interrupts | IDT + IRQ handlers | IDT + IPC | IDT + IRQL | None; polled I/O |
| Scheduling | Preemptive, timer-driven | Preemptive | Preemptive, priority | Cooperative, 4 task slots |
| Memory | Virtual memory, per-process page tables | VM + IPC | Virtual memory, pagefile | Fixed physical map, identity 4 GiB, no `malloc` |
| Filesystem | ext4/XFS/NTFS/FFS + VFS | Minix FS | NTFS/ReFS | IFS2 custom, no VFS |
| Shell | External (bash, zsh, PowerShell) | External | External | TPL built into kernel |
| Assembler | External (gas, nasm, masm) | External | External | tasm built in, JIT |
| Networking | BSD sockets, servers | BSD sockets | Winsock, servers | Client-only, no `listen`/`accept` |
| Isolation | Users, permissions, namespaces | Users, IPC isolation | Users, ACLs, UAC | None; full hardware access |

### 0.8.3 How infinit OS is constructed
1. **Boot.** `boot/mbr.S` is a 512-byte BIOS boot record. It loads the kernel and switches the CPU from 16-bit real mode to 32-bit protected mode and then 64-bit long mode. `boot/entry.S` builds page tables and a GDT, then calls `kmain`.
2. **Kernel.** `boot/kernel.c` contains the shell, TPL interpreter, tasm JIT, scheduler, and all command implementations. There is no separate kernel/user boundary; `kmain` is the only entry point.
3. **Drivers.** `boot/ahci.c` drives SATA disks through polled DMA. `boot/net.c` drives an RTL8139-class NIC with a client-only TCP/IP stack. `boot/house.c` drives VGA, AC97 audio, PNG, and the 3D wireframe renderer. `boot/mouse.c` polls PS/2 and USB mice.
4. **Storage.** IFS2 is a custom filesystem with a superblock, 64-byte directory entries, and a 24-hole free map. There is no VFS and no mount table; `ifs.c` is the only filesystem code.
5. **Language.** TPL is the shell and a scripting language. tasm is a built-in assembler that JIT-compiles to x86-64 machine code. The C kernel is compiled with `cc`, `as`, and `ld` into a freestanding image.
6. **No runtime.** There is no libc, no dynamic linker, no package manager, and no system service manager. The kernel image is the entire system.

### 0.8.4 What this means
- **No compatibility layer.** You cannot run Linux ELF binaries, Windows `.exe` files, or BSD packages. There is no ABI to be compatible with.
- **No protection.** A bug in a TPL program or tasm snippet can overwrite the kernel, format the disk, or hang the machine. There is no sandbox.
- **No server model.** The network stack can open outbound connections but cannot listen. It is a client, not a host.
- **Full exposure.** Every internal structure is visible and modifiable from the shell. This is the design goal, not an accident.
- **Deterministic.** With no interrupts and no preemption, the CPU executes exactly what is written, in the order written.

infinit OS is therefore best understood as a single-address-space, polled, self-hosting operating system with a built-in shell and assembler — not as a small Unix, not as a Minix clone, and not as a Windows alternative.

---

# Part I — Getting Started (for New Users)

## Chapter 1. What infinit OS Is

### 1.1 The role of an operating system
A computer is a collection of hardware parts: a processor that performs arithmetic, memory that holds data while the power is on, a disk that remembers data when the power is off, a screen, a keyboard, and a mouse. None of these parts know how to talk to one another without a program coordinating them.

An **operating system** is that coordinating program. It starts first, takes control of the hardware, and gives you a place to type commands. When you "use a computer," you are really talking to its operating system.

### 1.2 What infinit OS is not
infinit OS is not Linux, not Windows, not macOS, and not a program that runs on top of another operating system. It is a self-contained, from-scratch operating system written in C and x86-64 assembly. It boots a PC (or a virtual PC under QEMU) directly from a disk image, claims the hardware itself, and presents you with a text prompt called **TPL**.

Everything — screen output, keyboard input, disk reads and writes, network access, sound — is driven by code inside this project. There is no other operating system underneath it.

## Chapter 2. Starting the System

### 2.1 From a terminal (windowed mode)
Open a terminal on the host machine (the Linux PC this project lives on) and run:

```
infinit
```

This starts infinit OS in a resizable window.

### 2.2 Full-screen mode
```
infinit full
```
Press **Ctrl+Alt+F** to toggle between windowed and full-screen while running.

### 2.3 The QEMU runner
```
./run-qemu
```
This does the same thing as `infinit`. It finds QEMU, its libraries, and the display on this machine automatically.

### 2.4 Serial-only mode (no display)
```
INF_SERIAL=1 infinit
```
This keeps the display off and sends output to the serial port instead. Useful for headless testing.

### 2.5 What you see at startup
After a moment the screen shows:

```
infinit OS 0.0001
login:
```

This is the **login screen**. The operating system is asking who you are before it lets you use the machine.

## Chapter 3. Logging In

### 3.1 Default accounts
Three accounts ship with the system:

| User | Password |
|------|----------|
| root | root |
| infinit | 0001 |
| tator | tator |

### 3.2 Logging in step by step
1. At `login:` type the user name and press **Enter**.
2. At `pass:` type the password and press **Enter**. Passwords are not shown as you type.
3. The screen clears and shows the **prompt**:

```
>
```

The `>` character means the system is ready to accept a command. This is called the **prompt**.

### 3.3 Returning to the login screen
Type `logout` at the prompt, or `halt`. Either returns you to `login:`.

### 3.4 Powering down
Type `off`. The machine powers down.

---

# Part II — The Shell and Everyday Commands

## Chapter 4. Using the Prompt

### 4.1 The prompt rule
You type a word (a command), press **Enter**, and the operating system does it. That is the entire relationship between you and the shell.

### 4.2 Prompt variants
- `>` — the normal prompt.
- `prompt user` — changes the prompt to `infinit>`.
- `prompt dir` — appends the current folder path to the prompt.
- `prompt nolast` — stops the last typed command from remaining on the screen.
- `prompt last` — restores the default behavior (last command stays on screen).

### 4.3 First commands to try
| Command | Effect |
|---------|--------|
| `ruby` | Prints a "machine record": a summary of OS, filesystem, screen, shell, CPU, and memory. Recommended first command. |
| `time` | Prints the current clock. |
| `dir` | Lists files and folders in the current directory. (`ls` is the same.) |
| `pwd` | Prints the path of the current directory ("print working directory"). |
| `clear` | Wipes the screen and redraws the boot banner. |
| `logout` | Returns to the login screen. |
| `off` | Powers the machine down. |

## Chapter 5. Folders and Files

### 5.1 Concepts
A **file** is a container that holds something: a note, a program, a picture. A **folder** (also called a **directory**) is a container that holds other containers.

You begin inside a folder called `root`. The star symbol `*` on the status line marks the disk you are currently using.

### 5.2 Directory commands
| Command | Effect |
|---------|--------|
| `dir` | List the contents of the current folder. Folders end with `/`. |
| `ls` | Same as `dir`. |
| `cd *path*` | Change into the folder *path*. Example: `cd /root/work`. |
| `cd ..` | Move up one folder (to the parent). |
| `cd` (alone) | Print the current folder path (same as `pwd`). |
| `pwd` | Print the working directory path. |
| `mkdir *name*` | Create a new folder named *name*. |

### 5.3 File commands
| Command | Effect |
|---------|--------|
| `open *name*` | Open *name*. Text files are printed on screen; folders are listed. (`dir` on a folder works too.) |
| `put *name* *text*` | Write *text* into a file named *name*, creating or overwriting it. (`write` is the same.) |
| `write *name* *text*` | Same as `put`. |
| `del *name*` | Delete the file *name*. Only works if the target is a file, not a non-empty folder. |
| `ren *old* *new*` | Rename file *old* to *new*. |
| `copy *old* *new*` | Copy file *old* to a new file *new*. |
| `stat *name*` | Print the size of *name* in bytes. |

### 5.4 Paths
A **path** is the full address of a file or folder, starting from the top (`/root`). You can use full paths anywhere a name is expected:

```
cd /root/work
put /root/work/note hello
open /root/work/note
```

### 5.5 Directory navigation helpers
| Command | Effect |
|---------|--------|
| `-dir` | Go to the parent folder and remember where you were. |
| `+dir` | Return to the folder you were in before the last `-dir`. |

### 5.6 Disk space
| Command | Effect |
|---------|--------|
| `space` | Show free sectors on the current disk. The ceiling is the disk size. |
| `alloc *name* *bytes*` | Create a file of exactly *bytes* bytes, filled with a placeholder byte. |

---

# Part III — The TPL Programming Language

## Chapter 6. TPL Overview

### 6.1 What TPL is
**TPL** (Template) is the built-in programming language and interactive shell of infinit OS. Everything you type at the `>` prompt is TPL.

TPL works in two modes:
1. **Interpreted** — each line is read and carried out immediately. This is easy and flexible but slower.
2. **Compiled (JIT)** — some lines are translated into real machine code ("tasm") and executed directly by the CPU. This is fast.

### 6.2 Compiled vs. interpreted words
**Compiled to machine code (fast):** `eko`, `set`, `math`, `if`, `when`, `unless`.

**Always interpreted (flexible):** a bare variable name, `until`, `while`, `fmath`, and the file commands (`put`, `dir`, `cd`, etc.).

### 6.3 Compiling to a file
```
compile *file.tpl*
```
Writes a tasm assembly version of *file.tpl* to *file.tasm*.

## Chapter 7. Basic Language Words

### 7.1 Printing text: eko
```
eko *words*
```
Prints the words typed next to it. Example:
```
eko hello there
```
Output: `hello there`

The aliases `echo` and `say` do the same thing.

### 7.2 Variables: set
```
set *name* *value*
```
Stores *value* under the name *name*. Example:
```
set n 5
```

### 7.3 Arithmetic: math
```
math *expression*
```
Evaluates a numeric expression.

| Operator | Meaning |
|----------|---------|
| `+` | addition |
| `-` | subtraction |
| `*` | multiplication |
| `/` | division |
| `%` | remainder |
| `**` | power |
| `^` | XOR (exclusive or) |

Examples:
```
math 2 + 3       → 5
math 2 ** 3      → 8
math 5 ^ 3       → 6
```

### 7.4 Decimal arithmetic: fmath
`fmath` performs decimal (floating-point) math instead of integer math.

### 7.5 Names
Typing a bare name looks up its stored value and uses it.

## Chapter 8. Decisions and Repetition

### 8.1 Conditional execution
| Word | Effect |
|------|--------|
| `if` | Do something when a condition is true. |
| `when` | Same as `if`. |
| `unless` | Do something when a condition is false. |

### 8.2 Loops
| Word | Effect |
|------|--------|
| `until` | Repeat until a condition is met. |
| `while` | Repeat while a condition is true. |

### 8.3 Reusable blocks
| Word | Effect |
|------|--------|
| `def *name* *body*` | Define a reusable block named *name*. |
| `edit *name* *body*` | Change an existing block *name*. |
| `call *name*` | Run the block named *name*. |
| `goto *label*` | Jump to a labeled position. |

### 8.4 Lists
| Word | Effect |
|------|--------|
| `list *name*` | Create or edit a named list of lines. Ends with `end`. |

## Chapter 9. Shell Housekeeping

| Command | Effect |
|---------|--------|
| `clear` | Wipe the work area and redraw the banner. |
| `reset` | Drop variables, lists, definitions, and tasks. |
| `home` | Cancel tasm mode, direct mode, a list, or a loop and return to the prompt. |
| `exit` | Ask to leave the current mode. |
| `ruby` | Print the machine record (os, fs, screen, shell, cpu, memory). |
| `time` | Print the clock. See Chapter 11 for faces. |
| `time set *YYYY-MM-DD HH:MM:SS` | Set the system clock. Example: `time set 2026-12-04 15:04:05`. |
| `time 12` / `time 24` / `time date` / `time iso` / `time short` / `time clock` / `time long` / `time full` | Change the clock display face. |

## Chapter 10. Running Programs

| Command | Effect |
|---------|--------|
| `run *file*` | Read *file* one line at a time and run it like TPL. |
| `*name*.tpl` | Typing a file name runs that TPL program. |
| `task *name*.tpl` | Run *name*.tpl in the background while the prompt stays available. |

## Chapter 11. Time and Clock

| Command | Effect |
|---------|--------|
| `time` | Print current clock using current face. |
| `time 12` | 12-hour clock face. |
| `time 24` | 24-hour clock face. |
| `time date` | Date face. |
| `time iso` | ISO 8601 face. |
| `time short` | Short face. |
| `time clock` | Clock face. |
| `time long` | Long face. |
| `time full` | Full face. |
| `time set *YYYY-MM-DD HH:MM:SS` | Set the clock. |

---

# Part IV — tasm Assembler

## Chapter 12. tasm Overview

**tasm** is the built-in assembler. It lets you write raw x86-64 machine-code instructions at the prompt and execute them.

### 12.1 Entering tasm
```
tasm
```
The prompt changes to `tasm>`. Type instructions, one per line. Type `end` to return to the normal prompt. Press **Home** to cancel.

### 12.2 Running a tasm file
```
tasm *name*
```
Assembles and runs the file *name*.

## Chapter 13. tasm Instructions

| Instruction | Effect |
|-------------|--------|
| `eko` / `echo` / `say` | Print the following text from machine code. |
| `prn *reg*` | Print the value of register *reg* (defaults to `rax`). |
| `mov *dst*, *src*` | Move a value into a register or name. |
| `add *dst*, *src*` | Add *src* to *dst*. |
| `cmp *a*, *b*` | Compare two values (sets flags for jumps). |
| `je *label*` | Jump if equal (previous comparison was equal). |
| `jne *label*` | Jump if not equal. |
| `jmp *label*` | Unconditional jump to a label. |
| `inc *reg*` | Increment register by 1. |
| `dec *reg*` | Decrement register by 1. |
| `set *name* = *value*` | Assign a value to a named register/variable. |
| `until *reg* == *value*` | Loop until register equals value. |
| `loop *n*` | Loop *n* times. |
| `sleep *seconds*` | Pause for the given number of seconds. |
| `halt` | Return from machine code (equivalent to `ret`). |
| `rem` | Comment (ignored). |

Labels are written with a leading colon, e.g. `:start`.

### 12.3 Registers
tasm understands common register names (`rax`, `rbx`, `rcx`, `rdx`, etc.) and maps variable names to registers when you `set` them.

### 12.4 Example tasm session
```
infinit> tasm
tasm> eko from the assembler
tasm> end
```

## Chapter 13A. Making Software for infinit OS

There is no application binary interface, no package manager, and no user-space loader. Software for infinit OS is therefore written in one of three forms, all of which live inside the kernel image or on the IFS2 disk.

### 13A.1 The three kinds of software
| Kind | Language | How it runs | Distribution |
|------|----------|-------------|--------------|
| Script | TPL | `run file.tpl` or `task file.tpl` | Copy the text file to the disk |
| Assembly | tasm | JIT-assembled and executed by the shell | Type it in, or store it as text and replay it |
| Kernel code | C / x86-64 asm | Rebuild the kernel image | Replace `boot/kernel.c` (or another source file) and run `./make` |

There is no fourth kind. You cannot ship a Linux ELF binary or a Windows `.exe`; there is no loader for them.

### 13A.2 Writing a TPL program
A TPL program is a text file. Create it with `ted` or `put`:

```
ted hello.tpl
```

Type:

```
echo hello from infinit
set name = world
echo name
```

Save with **Ctrl+S**, quit with **Ctrl+Q**, then run:

```
run hello.tpl
```

Run it in the background:

```
task hello.tpl
```

List and stop it:

```
tasks
hault hello.tpl
```

A TPL program can use variables, `if`, `while`, `until`, `def`, and any shell command. It cannot use C libraries, open files directly, or call hardware; it asks the shell to do those things.

### 13A.3 Writing a tasm program
tasm is the built-in assembler. Enter it with:

```
tasm
```

Type instructions:

```
eko from tasm
mov rax, 5
add rax, 3
prn rax
halt
```

End with `end`. The assembler JIT-compiles the instructions to x86-64 machine code in the `acode` region and runs them. To keep the source, paste it into a file with `ted` and replay it later.

`compile` can translate a simple TPL fragment into tasm:

```
compile set x = 4
```

The result is assembly text, not a standalone executable. You still run it through tasm.

### 13A.4 Writing kernel code
Kernel software is C and x86-64 assembly compiled with `cc`, `as`, and `ld` into the freestanding image. There is no libc and no dynamic linker. To add a command:

1. Edit `boot/kernel.c` (or add a new source file and include it in `./make`).
2. Implement the command as a C function.
3. Add a `streq(cmd, "name")` branch in the command dispatcher.
4. Run `./make`.
5. Boot the new image.

This is how the built-in commands, drivers, and `draw` itself are made. A third party can do the same, but the result is a new kernel, not a portable application.

### 13A.5 Packaging and distribution
| Method | How |
|--------|-----|
| Data disk | Put the `.tpl` or `.tasm` file into the host folder used by `./make` or `./build-os`, then rebuild the data disk image. |
| `put` | `put program.tpl <text>` at the prompt. |
| `ted` | Create and edit the file inside infinit OS. |
| External server | Host the file on an HTTP server and fetch it with `clank`, then save it with `put`. |
| Disk transfer | Mount `infinit-os-0.0001-data.img` on another machine and copy files in. |

There is no package repository and no installer. The user runs the file directly.

### 13A.6 A complete example: a number-guessing script
Create `guess.tpl`:

```
set secret = 7
input "Guess 1-10? " guess
if guess == secret then echo correct
if guess != secret then echo wrong
```

Run:

```
run guess.tpl
```

The script uses text variables, `input`, and `if`. It has no types, no functions, and no libraries; that is the whole programming model.

### 13A.7 Debugging and limits
| Tool | Use |
|------|-----|
| `echo` / `eko` | Print a value |
| `stat` | Check a file exists and its size |
| `open` | Read a file back |
| `tasks` | See running scripts |
| `hault` | Stop a runaway script |
| `reset` | Reset the shell |

Limits: no `fork`, no `exec`, no shared libraries, no network server, no GPU, no file permissions. A program is a text file or a kernel rebuild; there is no sandbox between it and the machine.

---

## Chapter 13B. Making Hardware-Level Software

Hardware-level software means code that talks directly to a device: a disk controller, a network card, a sound codec, a serial port, or a custom card. In infinit OS this is always kernel code. There is no user-space driver model, no dynamic module loader, and no privilege boundary to cross.

### 13B.1 The rules of the machine
| Rule | Consequence |
|------|-------------|
| No interrupts | The driver must poll status registers; it cannot wait for an IRQ |
| No user/kernel split | All driver code runs at the same level as the shell |
| Fixed physical memory | Buffers are at fixed addresses; there is no `malloc` |
| No DMA allocation API | The driver uses the fixed DMA regions (for example `0x320000` for AHCI, `0x03400000` for the NIC) |
| No dynamic loading | The driver is compiled into the kernel image |
| No recovery | A bad register write can hang or corrupt the machine |

### 13B.2 The anatomy of a driver
Every driver in the kernel has the same five parts:

1. **Probe** — find the device. PCI drivers scan bus/slot/function and read vendor/device IDs.
2. **Initialise** — enable the device, map BARs, reset queues, set up fixed buffers.
3. **Read** — poll a status register, copy data from a port or memory-mapped region.
4. **Write** — wait for ready, write data to a port or memory-mapped region.
5. **Command hook** — expose the driver to the shell with a `streq(cmd, "name")` branch.

### 13B.3 Port I/O example: the serial port
The kernel already contains a minimal serial driver:

```c
static void serial_init(void) {
    outb(0x3f8 + 1, 0);
    outb(0x3f8 + 3, 0x80);
    outb(0x3f8 + 0, 3);
    outb(0x3f8 + 1, 0);
    outb(0x3f8 + 3, 3);
    outb(0x3f8 + 2, 0xc7);
    outb(0x3f8 + 4, 0x0b);
}

static void serial_out(char c) {
    while (!(inb(0x3f8 + 5) & 0x20)) { }
    outb(0x3f8, (unsigned char)c);
}
```

`outb` and `inb` are thin wrappers around the assembly helpers in `boot/bones.S`. A new port driver follows the same pattern: initialise the controller, poll a ready bit, then read or write bytes.

### 13B.4 Memory-mapped I/O example: a PCI device
PCI drivers use `pci_read`/`pci_write` (or the copies in `house.c`) to find a device and enable it:

```c
u32 id = pci_read(bus, slot, fun, 0);
u32 bar = pci_read(bus, slot, fun, 0x10) & ~0xfu;
u32 cmd = pci_read(bus, slot, fun, 4);
pci_write(bus, slot, fun, 4, cmd | 0x6);   /* enable memory + I/O */
```

Then the driver reads and writes the BAR address as ordinary memory:

```c
volatile u32 *regs = (volatile u32 *)bar;
regs[0] = 1;          /* write a register */
while (!(regs[1] & 1)) { }   /* poll a status bit */
```

The AHCI, AC97, and RTL8139 drivers all use this shape.

### 13B.5 Adding a driver to the kernel
1. Create `boot/mydrv.c` (or add the code to an existing source file).
2. Implement `mydrv_init`, `mydrv_read`, `mydrv_write`.
3. Add the source to `./make` (the build already compiles every `.c` in `boot/`).
4. Call `mydrv_init()` from `kmain` or from the storage/network bring-up.
5. Add a command branch:

```c
if (streq(cmd, "mydrv")) {
    mydrv_cmd(rest);
    return 0;
}
```

6. Rebuild with `./make` and boot the new image.

There is no `.ko`, no `insmod`, and no driver signing. The driver is part of the kernel.

### 13B.6 Talking to hardware from tasm
tasm is a JIT assembler for the shell, but its instruction set is deliberately small (`mov`, `add`, `cmp`, jumps, `eko`, `prn`, `halt`). It does not expose `in`/`out` or memory-mapped register access. For hardware access you write C in the kernel. The `cpu` command can run raw machine-code bytes from `0x300000`, but that is a debugging tool, not a driver framework.

### 13B.7 Debugging hardware code
| Symptom | Likely cause | Check |
|---------|--------------|-------|
| Machine hangs at boot | Bad BAR or register write | Add `serial_out` markers |
| Device not found | Wrong vendor/device ID or PCI scan | Print `id` for every slot |
| No data | Ready bit never set | Poll the status register and print it |
| Data corruption | DMA buffer overlap | Confirm the fixed buffer address |
| Disk not visible | AHCI not initialised | `drives` should list the port |

Because there is no interrupt and no error isolation, the only debugging tools are the serial port, the screen, and `reset`.

### 13B.8 The boundary
Hardware-level software in infinit OS is therefore:
- compiled into the kernel,
- polled, not interrupt-driven,
- based on fixed physical buffers,
- exposed to the shell as a command,
- and completely unrestricted.

There is no driver API to learn; there is only the hardware and the C code that writes to it.

---

## Chapter 13C. glTF, Skeletal Animation, and Texturing

### 13C.1 What glTF is
glTF 2.0 is a JSON-based 3D asset format. A `.gltf` file contains:
- JSON describing scenes, nodes, meshes, materials, skins, animations, and textures.
- Buffers of binary data (embedded as data URIs or external `.bin` files).
- Accessors and buffer views that describe how to read positions, normals, UVs, indices, joints, and weights.
- Images for textures, usually PNG or JPEG.

It is designed for runtime delivery: a game engine or viewer parses the JSON, loads the buffers, skins the mesh, samples textures, and renders.

### 13C.2 What infinit OS `draw` can read
`draw` reads a plain text file with two line types:

```
v x y z
f a b c
```

It has:
- no JSON parser,
- no base64 or binary buffer loader,
- no accessor or buffer-view logic,
- no skinning,
- no animation,
- no texture sampling,
- no depth buffer.

Therefore **infinit OS cannot open a glTF file directly**, and a TPL or tasm script cannot add that ability without changing the OS.

### 13C.3 Auto skeletal animation and auto texturing
| Feature | glTF | infinit OS draw |
|---------|------|-----------------|
| Mesh geometry | Yes | Only after conversion to v/f |
| Node transforms | Yes | Converter can apply them |
| Skins / joints / weights | Yes | Not supported |
| Animations | Yes | Not supported |
| Materials | Yes | Not supported |
| Textures / UVs | Yes | Not supported |
| Auto texturing | No standard auto mapping | Not supported |
| Auto skeletal animation | No; animations are authored | Not supported |

There is no automatic way to turn a glTF skin or animation into the wireframe renderer. The only automatic part is extracting static geometry.

### 13C.4 The script-only workflow
Two TPL scripts are added without changing the kernel:

| File | Role |
|------|------|
| `gltfcvt.py` | Host-side converter: glTF → `v`/`f` model (static bind pose) |
| `gltfview.tpl` | Runs `draw` on the converted model |
| `gltfimport.tpl` | Prints the three-step instructions |

Procedure:
1. On the host: `python3 gltfcvt.py model.gltf`
2. Copy `model.model` to the infinit data disk (or paste it with `ted`).
3. In infinit OS: `run gltfview.tpl`
4. Enter `model.model` at the prompt.

The converter applies node transforms and triangulates primitives, but ignores skins, animations, materials, and textures. The result is a static wireframe.

### 13C.5 What real glTF support would require
To open glTF natively, the OS would need:
1. A JSON parser.
2. A buffer loader for data URIs and external files.
3. Accessor/buffer-view decoding.
4. A scene graph and node transform code.
5. A skinning path (joint matrices, weights).
6. An animation mixer.
7. A texture loader and sampler (the PNG decoder exists, but `draw` does not use it).
8. A depth buffer and filled-triangle rasteriser.

That is an OS change, not a script. Until then, glTF is a host-side conversion, and the OS sees only `v`/`f` text.

---

## Chapter 13D. Viewing a glTF Model with Its Texture

### 13D.1 What this achieves
infinit OS `draw` is wireframe-only and cannot sample textures. This chapter adds a host-side converter that produces **two** files the OS can display:

| File | Produced by | Viewed with |
|------|-------------|-------------|
| `model.model` | `gltftex.py` | `draw model.model` |
| `model.png` | `gltftex.py` | `png model.png` |
| `model.hose` | `gltftex.py` | `infhose model.hose` |

The model is shown as a rotating wireframe; the texture is shown as a 2D image. They are not mapped together — that would require a textured rasteriser in the kernel.

### 13D.2 The converter
`gltftex.py` is a host-side Python script. It:
1. Parses the glTF JSON.
2. Loads buffers (data URIs or external `.bin`).
3. Reads POSITION accessors and indices.
4. Applies node transforms.
5. Writes `model.model` (`v`/`f` lines, max 4,096 each).
6. Extracts the first texture image and writes `model.png`.
7. Wraps the PNG in a one-frame `model.hose` for `infhose`.

It ignores skins, animations, and all but the first texture.

### 13D.3 Step-by-step
1. Host:
   ```
   python3 gltftex.py model.gltf
   ```
   Output directory: `model_tex/` containing `model.model`, `model.png`, `model.hose`.

2. Copy the three files to the infinit data disk (host folder used by `./make`, or paste with `ted`).

3. In infinit OS:
   ```
   run gltftexview.tpl
   ```
   Enter `model.model` at the prompt. The wireframe rotates; press a key to exit.

4. View the texture:
   ```
   png model.png
   ```
   or:
   ```
   infhose model.hose
   ```

### 13D.4 The TPL viewer
`gltftexview.tpl`:
```
echo gltftexview - view model and texture
input "Model file (v/f): " m
if m == "" then echo no file
if m != "" then draw m
echo now press a key to view texture
echo run: png model.png
echo or:   infhose model.hose
```

### 13D.5 Limits
- No UV mapping: the texture is a separate 2D image.
- No skeletal animation: only the bind pose.
- One texture only: the first material's baseColor image.
- 4,096 vertex / 4,096 face cap.
- 1024x1024 PNG cap in the OS decoder.

### 13D.6 What would be needed for true textured 3D
A kernel change adding:
1. `vt` UV parsing in `load_model`.
2. A PNG texture loader that keeps the BGRA buffer.
3. A triangle rasteriser with UV interpolation.
4. A texture sampler.
5. A depth buffer.

Until then, the model and texture are shown side by side, not mapped.

---

---

# Part V — Tasks and the Scheduler

## Chapter 14. Multitasking Overview

infinit can run more than one program at a time. This is **cooperative multitasking** managed by a tiny scheduler with four task slots. There is no timer interrupt; the kernel switches tasks when a running task yields (sleeps, waits for a key, or finishes a line).

## Chapter 15. Task Commands

| Command | Effect |
|---------|--------|
| `task *name*.tpl` | Run *name*.tpl as a background task; prompt stays up. |
| `tasks` | List each running task. |
| `hault *name*` | Stop the named task. |
| `hault` (alone) | Stop every running task. |
| `schedule *file* *N*` | Run *file* every *N* ticks; kernel switches between tasks. |
| `schedule` | Show the current scheduler state. |
| `schedule save *name*` | Save the task list to a file. |
| `schedule restore *name*` | Restore a saved task list. |
| `cont` | Bring a paused job back. |
| `cont back` | Leave a job running in the background. |
| `cont fg` | Take the screen for a job until it ends, or until Ctrl+C / Ctrl+Z. |
| `solo on` | Give one program the whole CPU. |
| `solo off` | Share the CPU again (default). |

## Chapter 16. Scheduler Policies

| Policy | Behavior |
|--------|----------|
| Round robin (default) | Each task gets a turn in sequence. |
| Rate-monotonic (`settings rm on`) | The task with the shorter period runs first. A task that refuses to yield has the CPU taken back by the kernel. |

---

# Part VI — Drives, Disks, and the IFS2 Filesystem

## Chapter 17. Storage Overview

At boot, infinit claims every AHCI disk and disc:
- A blank disk, or an old IFS1 disk, becomes **IFS2** (infinit's native format).
- The boot disk keeps its loader; its files start after the kernel.
- The star `*` on the status line marks the disk you are on.

## Chapter 18. Drive Commands

| Command | Effect |
|---------|--------|
| `drive *N*` | Switch to disk number *N*. |
| `format` | Wipe the current disk's files. The loader is not touched. |

**Warning:** `format` destroys all user files on the current disk. Do not point a drive at the Linux host disk.

## Chapter 19. The IFS2 On-Disk Format (administrator reference)

IFS2 uses 512-byte sectors with 64-bit logical block addresses (LBA) stored as low/high 32-bit pairs.

### 19.1 Volume layout
| Region | Location |
|--------|----------|
| LBA 0 | MBR (TPB boot mark, or foreign partition table) |
| LBA 1 .. ksecs | Kernel image |
| `base = (ksecs + 1 + 7) & ~7` | Start of filesystem area |
| `base` | Superblock (1 sector) |
| `base + 8` | Root directory (8 sectors = 4 KiB) |
| `base + 16` | Free-space pointer (start of data area) |

### 19.2 Superblock (1 sector, 512 bytes)
| Offset | Field |
|--------|-------|
| 0 | Magic `"IFS2"` |
| 4 | Version (2) |
| 8 / 12 | Total sectors (lo / hi) |
| 16 / 20 | Root directory LBA (lo / hi) |
| 24 | Root directory length in sectors |
| 28 / 32 | Free-space pointer LBA (lo / hi) |
| 36 / 40 | Volume base LBA (lo / hi) |
| 44 | Hole count (`nhole`) |
| 48 + i×12 | Hole i = `{lo, hi, n}` (max 24 holes) |

### 19.3 Directory entry (64 bytes, 8 per sector)
| Field | Size | Meaning |
|-------|------|---------|
| `name` | 40 bytes | File or folder name (empty if `name[0] == 0`) |
| `lba_lo` | 4 bytes | Data LBA low |
| `lba_hi` | 4 bytes | Data LBA high |
| `size` | 4 bytes | File size in bytes |
| `secs` | 2 bytes | Sector count (extended via pad bytes) |
| `flags` | 2 bytes | 1 = file, 2 = directory |
| `pad` | 8 bytes | Reserved / high bits of sector count |

### 19.4 Allocation
Space is managed with a bump pointer plus a first-fit hole list (maximum 24 holes). Freed regions either roll the pointer back, coalesce with an adjacent hole, or become a new hole.

### 19.5 Path handling
There are no `.` or `..` directory entries. The parent is tracked in an in-memory directory stack (depth 16). `snap`/`restore` preserve the current directory across operations.

### 19.6 Disk detection at boot (`storage_bringup`)
| LBA 0 content | Action |
|---------------|--------|
| TPB mark (`0x1B0`) | Boot disk; mount IFS2 after kernel, or format+seed if blank, or leave foreign alone. |
| `"IFS2"` magic | Mount directly (base = 0). |
| `"IFS1"` magic | Convert: stage up to 8 files, format IFS2, replay files into it. |
| `0x55AA` at 510/511 | Foreign bootable disk (Windows/Linux/BSD) — left untouched. |
| All zeros | Format + seed a fresh IFS2 volume. |

## Chapter 19A. Storage, Files, Variables, and Types — A Learning Guide

This chapter teaches the storage model in the order a beginner meets it: disks, then partitions, then formatting, then files, then variables and types. Each section has commands you can type and the result you should see.

### 19A.1 Disks, drives, and partitions
| Term | Meaning in infinit OS |
|------|-----------------------|
| Disk | A physical AHCI/SATA device (or a disc image). |
| Drive | A number assigned to a detected disk, shown by `drives`. |
| Partition | A foreign partition table entry on a non-infinit disk. infinit OS does not create partitions; it uses whole disks. |
| Volume | An IFS2 filesystem on a disk. The boot disk has the kernel first, then the filesystem. |

Commands:

```
drives
```

Lists every detected disk with its kind (`boot`, `ifs`, `raw`, `disc`), model, and sector count.

```
drive 0
```

Switches the current filesystem to drive 0 and prints the current path. Use the number shown by `drives`.

```
part
```

Shows the partition table of each disk and offers `delete windows`, `delete linux`, `delete bsd`, or `keep`. This is destructive on foreign disks; it does not create an infinit partition.

### 19A.2 Formatting
```
format
```

Formats the **current** disk's filesystem as IFS2 and seeds it. The boot loader is not touched. All user files on that disk are destroyed.

There is no confirmation prompt and no undo. This is intentional (Chapter 19B).

### 19A.3 Files and directories
| Task | Command | Example |
|------|---------|---------|
| Create or overwrite a file | `put` / `write` | `put note.txt hello` |
| Read a file | `open` | `open note.txt` |
| Edit a file | `ted` | `ted note.txt` |
| Delete a file | `del` | `del note.txt` |
| Rename | `ren` | `ren old.txt new.txt` |
| Copy | `copy` | `copy a.txt b.txt` |
| Make a directory | `mkdir` | `mkdir work` |
| Change directory | `cd` | `cd work` |
| Print working directory | `pwd` | `pwd` |
| List directory | `dir` / `ls` | `dir` |
| Show file size | `stat` | `stat note.txt` |
| Show free space | `space` | `space` |

A first session:

```
put note.txt hello
open note.txt
stat note.txt
dir
del note.txt
```

### 19A.4 Variables
Variables are created with `set`:

```
set name = Tator
set count = 10
```

Rules:
- A name starts with a letter or underscore, then letters, digits, or underscores.
- The value is stored as text; there is no separate number type.
- `set` requires an `=` sign.
- Use `inc` and `dec` to change a numeric value:

```
inc count
dec count 2
```

- `math` evaluates an integer expression and prints the result:

```
math 2 + 3 * 4
```

- `fmath` evaluates a fixed-point expression with three decimal places:

```
fmath 1.5 + 2.25
```

- `input` reads a line from the keyboard into a variable:

```
input "Name? " name
```

### 19A.5 Types
infinit OS has no type system in the C sense. The shell stores everything as text and converts on demand:

| Type | How it is stored | How it is used |
|------|------------------|----------------|
| Text | Character buffer | `echo`, `open`, `put`, `ted` |
| Integer | Decimal text | `math`, `inc`, `dec`, `if` comparisons |
| Fixed-point float | Decimal text with three implied decimals | `fmath`, `draw float` |
| Boolean | Integer 0 or 1 | `if`, `when`, `unless` |
| Definition | Named text block | `def name text`, `edit name` |
| File | IFS2 directory entry + data sectors | `put`, `open`, `ted` |

There are no arrays, structures, pointers, or user-defined types. A "complex" value is a text string or a file.

### 19A.6 Other stored information
| Store | Command | Lifetime |
|-------|---------|----------|
| Variables | `set` | Current shell session |
| Definitions | `def` / `edit` | Current shell session |
| Template | `template` | Saved with `template save` |
| Schedule | `schedule` | Saved with `schedule save name` |
| Accounts | `account` | Saved with `account save` |
| Files | `put` / `ted` | On the IFS2 disk until deleted |

### 19A.7 A complete learning exercise
1. `drives` — see the disks.
2. `drive 0` — select the data disk.
3. `mkdir school` — make a directory.
4. `cd school` — enter it.
5. `put lesson.txt infinit has no safety net` — write a file.
6. `open lesson.txt` — read it.
7. `set name = Tator` — create a variable.
8. `input "Age? " age` — read a number.
9. `math age + 1` — add one.
10. `stat lesson.txt` — check the size.
11. `del lesson.txt` — remove it.
12. `cd ..` is not available; use `cd /` to return to the root.

## Chapter 19B. Storage Safety, Task Killing, and the Home Desk

### 19B.1 Why infinit OS has no storage safety
infinit OS is built on a single rule: **the user is the operating system's supervisor, not its tenant.** There is no safety layer because a safety layer would require a authority above the user. The design removes that authority on purpose.

| Safety feature in other systems | infinit OS |
|--------------------------------|------------|
| File permissions | None |
| User namespaces / containers | None |
| Confirmation before destructive commands | None |
| Undo / trash / recycle bin | None |
| Journaling / atomic writes | None |
| Automatic backups | None |
| Read-only system partition | None |
| Sandboxed drivers | None |

This is not an oversight. It is the product: every command runs with full hardware access, and every mistake is the user's to make and to fix. The manual therefore warns before destructive commands but never blocks them.

### 19B.2 The destructive commands
| Command | Effect | Recovery |
|---------|--------|----------|
| `format` | Destroys all files on the current disk | Reinstall or restore from an external copy |
| `del name` | Deletes a file or empty directory | None |
| `part` → `delete windows/linux/bsd` | Deletes a foreign partition entry | Restore from backup |
| `install` | Writes the OS image to a disk | Reinstall |
| `drive N` | Selects a disk; a following `format` hits that disk | None |

There is no `rm -rf` guard, no `Are you sure?`, and no privileged mode. The only brake is the user's attention.

### 19B.3 Killing a task
Tasks are the four cooperative slots described in Part V.

```
tasks
```

Lists tasks with id, name, and state.

```
task program.tpl
```

Starts a task in the background.

```
hault
```

Halts every running task.

```
hault 2
```

Halts task 2 (1-based id from `tasks`).

```
hault name.tpl
```

Halts the task with that name.

```
cont
```

Continues the last halted task.

```
cont 2
```

Continues task 2.

```
reset
```

Resets the shell and clears all recording state. It does not halt tasks; use `hault` for that.

Killing a task is immediate: the scheduler marks the slot state 2 and never runs it again. There is no cleanup, no signal handler, and no destructor. Any files the task was writing are left as they are.

### 19B.4 The home desk
The status line shows `home desk` when the desk is active and `live` when a full-screen application has taken over.

```
home
```

Returns to the home desk: clears the screen, resets scroll, cancels recording, and prints the TPL banner. It does not halt tasks and does not change the current directory.

The home desk is the normal prompt surface. `cls` / `clear` / `paper` also clear the screen and return to the banner. `reset` is the stronger command: it resets shell state.

### 19B.5 The learning summary
- Storage is whole-disk IFS2; there are no infinit partitions.
- `format` is the big red button; there is no undo.
- Files are text; variables are text; types are conventions, not enforced.
- `hault` kills tasks; `cont` resumes them; `reset` resets the shell.
- `home` returns to the home desk.
- Safety is deliberately absent so that the user remains unrestricted.

---

---

# Part VII — Network and Internet

## Chapter 20. Network Hardware

### 20.1 The network interface controller
infinit OS includes a built-in Ethernet networking stack driven directly from the operating system kernel. The stack talks to a physical network interface controller (NIC) through raw I/O ports and memory-mapped registers. There is no external networking library: the entire stack (Ethernet framing, ARP, IPv4, UDP, TCP, DHCP, DNS, ICMP) is written inside this project, in `boot/net.c`.

### 20.2 The RTL8139-class PCI Ethernet controller
infinit targets an RTL8139-class PCI Ethernet controller:
- Vendor ID: `0x10EC`
- Device ID: `0x8139`

The NIC is discovered by scanning the PCI bus (buses 0–7, slots 0–31, functions 0–7) through I/O ports `0xCF8` and `0xCFC`. When a matching device is found, the OS enables memory-space and bus-master access on it.

### 20.3 Receive and transmit rings
The driver reserves two ring buffers in physical memory:
- Receive (RX) ring: physical address `0x03400000`
- Transmit (TX) ring: physical address `0x03404000`

Incoming Ethernet frames are placed in the RX ring by the NIC; outgoing frames are built by the OS and placed in the TX ring. Because infinit OS uses no interrupts, the driver polls these rings to discover received frames and to confirm transmitted frames.

### 20.4 What the network hardware does not do
The RTL8139-class NIC provides only an Ethernet link. It does not, by itself, provide IP addressing, DNS, or any server capability. All of those layers are implemented in software inside infinit OS, and all of them are client-side only (see Chapter 23).

### 20.5 Phone tether protocol
The phone's closed tether protocol is intentionally not part of the operating system; it lives in a separate phone application. The `tether` command runs `tether.tpl`, a pure TPL script, to turn the Ethernet link on. It does not implement the phone protocol; it only brings the link up.

---

## Chapter 21. Link Commands

### 21.1 The `link` command family
The `link` command controls the Ethernet link and reports its state. All link commands are entered at the `>` prompt.

### 21.2 `link` (show status)
Typing `link` alone prints the current link status and the IP addresses assigned to this machine.

### 21.3 `link on`
`link on` initializes the Ethernet link:
1. Opens the NIC (`nic_open`).
2. Starts DHCP to obtain an IP address, gateway, and DNS server.
3. If DHCP fails, applies a fallback configuration:
   - IP address: `10.2.0.15`
   - Gateway: `10.2.0.2`
   - DNS server: `10.2.0.3`

After `link on`, the machine is ready to make outbound network connections.

### 21.4 `link off`
`link off` shuts down the link (`nic_close`). After this, no network traffic can be sent or received until `link on` is run again.

### 21.5 `link usb`
`link usb` reports whether a USB controller is present (it scans PCI class `0x0C` / subclass `0x03`). It does not drive a phone or implement tethering over USB; it only reports controller presence.

### 21.6 `link eth`
`link eth` shows Ethernet link status and IP addresses. This is the same information shown by `link` alone.

### 21.7 `link ping`
`link ping` sends three ICMP echo-request packets (protocol 1, type 8) to the configured gateway and waits for replies. Use this to verify that the local Ethernet link and gateway are reachable.

### 21.8 `tether`
`tether` runs the pure TPL script `tether.tpl` to turn the Ethernet link on. It is equivalent to bringing the link up from a TPL program rather than from a built-in C command.

### 21.9 Step-by-step: bringing the link up
1. At the `>` prompt, type `link on` and press **Enter**.
2. Wait for DHCP to complete. If DHCP fails, the fallback address `10.2.0.15` is used automatically.
3. Type `link` to confirm the assigned IP address, gateway, and DNS server.
4. Type `link ping` to verify the gateway responds.
5. The link is now up. You can run `clank` to fetch web pages (Chapter 23).

---

## Chapter 22. IP and Transport Protocols

### 22.1 Protocol stack overview
infinit OS implements a small, hand-written TCP/IP stack in `boot/net.c`. There is no libc and no external networking code. The layers are:

| Layer | Protocol | Purpose |
|-------|----------|---------|
| Link | Ethernet | Frame delivery on the local network (RTL8139 NIC) |
| Resolution | ARP | Resolve an IP address to a MAC address |
| Network | IPv4 | Packet delivery across networks, with header checksum |
| Transport | UDP | Connectionless datagram transport |
| Transport | TCP client | Reliable stream connection (outbound only) |
| Configuration | DHCP | Obtain IP, gateway, and DNS automatically |
| Name service | DNS | Resolve hostnames to IPv4 addresses (A records) |
| Diagnostics | ICMP | Ping / echo requests |

### 22.2 ARP (Address Resolution Protocol)
ARP maps an IPv4 address to a MAC address on the local Ethernet segment. The driver broadcasts an ARP request and waits for an ARP reply before sending an IP packet to a neighbor.

### 22.3 IPv4
IPv4 packets carry a header checksum. The stack builds and transmits IPv4 datagrams and parses incoming ones. There is no IP fragmentation or reassembly beyond what the stack needs for its own client traffic.

### 22.4 UDP
UDP is supported as a connectionless transport. It is used where the stack needs lightweight datagram delivery, but infinit OS exposes no user-facing UDP server or listener.

### 22.5 TCP client (outbound connections only)
TCP is implemented as a **client-only** transport:

- `tcp_open(ip, port)` performs a client connection:
  1. Resolves the target's MAC address via ARP.
  2. Sends an RST+ACK segment (`0x14`) to drop any previous connection state.
  3. Picks a local ephemeral port, starting at `41000` and staying below `60000`.
  4. Performs a three-way handshake (up to four attempts):
     - Sends SYN (`0x02`)
     - Expects SYN+ACK (`0x12`)
     - Sends ACK (`0x10`)
     - Sets the connection flag `tcp_on = 1`
- `tcp_round(req, rn, body, cap, got)` sends data with PSH+ACK (`0x18`), receives in-order data with acknowledgments, and closes with FIN (`0x11`) when the peer finishes, the link is idle, or data transfer is complete.
- `tcp_tx` sends a raw TCP segment.

**There is no `listen`, no `accept`, no `bind`, and no server socket.** Consequently, infinit OS cannot accept inbound TCP connections. It can only connect outbound to servers that already exist elsewhere.

### 22.6 DHCP (Dynamic Host Configuration Protocol)
`dhcp_go()` performs the DORA exchange:
1. **D**iscover — broadcast `req[0] = 1` from source port `68` to destination port `67` on `255.255.255.255`, transaction ID `0x494E4654`.
2. **O**ffer — wait for a server offer.
3. **R**equest — send `req[0] = 3` to request the offered address.
4. **A**cknowledge — parse the server ACK.

DHCP parses these options:
- Option 3: router/gateway
- Option 6: DNS server
- Option 54: DHCP server
- Option 53: DHCP message type

If DHCP fails, the fallback configuration (Section 21.3) is applied.

### 22.7 DNS A-record lookup
`dns_a(host, *ip)` resolves a hostname to an IPv4 address:
- Query ID: `0x1234`
- Flags: `0x0100` (standard query, recursion desired)
- QTYPE = 1 (A record), QCLASS = 1 (IN)
- Source port `12345`, destination port `53`
- Parses the answer for a record with TYPE = 1, CLASS = 1, RDLENGTH = 4

### 22.8 ICMP ping
ICMP (protocol 1) echo requests (type 8) are sent by `link ping`. Three echoes are sent to the gateway and replies are awaited.

### 22.9 Ports used
| Purpose | Port(s) | Direction |
|---------|---------|-----------|
| DHCP client | `68` → `67` | outbound |
| DNS client | `12345` → `53` | outbound |
| TCP client (ephemeral) | `41000`–`59999` | outbound |
| HTTP (web fetch) | `80` | outbound |
| ICMP ping | protocol `1`, type `8` | outbound |

infinit OS opens **no inbound ports** and listens on **no port**.

### 22.10 "No libc"
The network stack header states: "infinit OS link. Ethernet, DHCP, and a tty page. The phone's closed tether protocol is not in here. No libc." Every byte of the stack is written for this OS and linked freestanding.

---

## Chapter 23. Client-Only Networking Model

### 23.1 infinit OS networking is client-only
The single most important fact about infinit OS networking is this:

> **infinit OS can act only as a network client. It cannot act as a network server.**

Every connection the OS makes is outbound: it opens a connection to an IP address and port that already exist on another machine. It never waits for another machine to connect to it.

### 23.2 What "client-only" means
- `tcp_open` always initiates the connection; it never waits passively.
- There is no backlog queue for incoming connections.
- There is no server socket bound to a local port.
- The OS never accepts a connection from a peer.
- The OS never hosts data for another machine to fetch.

### 23.3 What infinit OS cannot do (no listen / accept / bind)
The networking stack in `boot/net.c` contains no implementation of:
- `bind()` — associate a local port with a socket
- `listen()` — mark a socket as accepting incoming connections
- `accept()` — accept an incoming connection from a peer
- `server socket` — any persistent listening endpoint

Because these are absent, infinit OS cannot:
- Host a website on port 80 for other machines to visit
- Host a file server
- Host a script or a folder of scripts for other machines to run
- Accept a remote login or remote shell connection

### 23.4 How to start a server — the direct answer
**You cannot start a server on infinit OS.** The operating system has no server capability. There is no command, no tasm instruction, and no TPL word that makes infinit OS listen for incoming connections. Any attempt to "start a server" on this machine will fail because the code to accept inbound connections does not exist in the OS.

To run a network server, you must use a different machine (for example, a Linux PC, a Raspberry Pi, a VPS, or any device running an operating system with a TCP/IP stack that supports `listen`/`accept`) and connect to it from infinit OS as a client.

### 23.5 What would be required to host a service
To make infinit OS capable of hosting a service, you would need to add to `boot/net.c`:
- A server socket data structure bound to a local port
- A `listen` backlog and an `accept` path
- A TCP state machine that handles SYN segments arriving from peers
- A scheduler or polling loop that services incoming connections
- Application code (e.g., an HTTP server or file server) to serve requests

None of this exists in infinit OS 0.0001, and adding it would be a substantial engineering project.

### 23.6 How to connect to a remote server
Although infinit OS cannot host a server, it can connect to one. The primary user-facing tool is `clank`.

`clank *URL*` fetches a web page over raw TCP and renders it on the text screen (48 rows × 76 columns):

1. Parses the URL into scheme, host, port, and path.
2. If the scheme is `https`, or the host is not a bare IPv4 address, the request is routed through the slirp proxy at `10.0.2.100:80` with `GET /fetch?u=<urlencoded> HTTP/1.0`.
3. Otherwise, it connects directly to the parsed IPv4 address and port and sends `GET path HTTP/1.0`.
4. DNS lookup (`dns_a`) is performed when a hostname is given instead of a bare IP.
5. The response is received; headers are stripped at the split point `\r\n\r\n`, and the body is rendered as HTML or plain text.
6. Press `q`, **Esc**, or **Ctrl+Z** to return to the shell.

Example:
```
clank https://www.google.com
```
This enters an interactive Google search mode.

The fetched page body is stored at buffer `0x03410000` (`PG_N = 48000` bytes) during display.

### 23.7 Step-by-step: connecting to a server with clank
1. Bring the Ethernet link up: `link on`
2. Confirm the IP configuration: `link`
3. Test reachability: `link ping`
4. Fetch a page from an external server: `clank http://example.com` (substitute the server you want)
5. Press `q`, **Esc**, or **Ctrl+Z** to exit and return to the shell.

The server must already be running on the remote machine. infinit OS only opens the client side of the connection.

### 23.8 Hosting a script or folder of scripts
**infinit OS cannot host a script or a folder of scripts over the network.** Because there is no server socket, no `listen`, and no `accept`, another machine cannot connect to infinit OS to retrieve a script or list a folder.

Options if you need to share scripts from infinit OS:
- **Put the scripts on an external server** and use `clank` (infinit OS as client) to fetch them. For example, host `script.tpl` on an HTTP server and fetch its contents with `clank http://server/script.tpl`, then save it locally with `put`.
- **Transfer scripts by disk**: write scripts to the IFS2 data disk (`infinit-os-0.0001-data.img`), then mount that disk on another machine to copy the files.
- **Type or paste scripts directly** at the `>` prompt using `put name text`, or create them in the `ted` editor.
- **Run scripts locally**: once a `.tpl` file exists on the IFS2 disk, run it with `run name.tpl` or `task name.tpl` (background). This is local execution, not network hosting.

In short: infinit OS can *run* scripts and can *fetch* content from an external server, but it cannot *serve* scripts or folders to other machines.

### 23.9 Summary: what infinit OS networking can and cannot do

| Action | Can infinit OS do it? | Notes |
|--------|----------------------|-------|
| Bring up an Ethernet link | Yes | `link on`, DHCP or fallback |
| Ping a gateway | Yes | `link ping`, ICMP |
| Resolve a hostname | Yes | DNS A-record lookup |
| Open an outbound TCP connection | Yes | `tcp_open`, ephemeral ports 41000–59999 |
| Fetch a web page | Yes | `clank`, via slirp proxy or direct HTTP |
| Listen for inbound connections | No | No `listen`/`accept`/`bind` |
| Accept a connection from another machine | No | No server socket |
| Host a website or file server | No | No server capability |
| Host a script or folder of scripts | No | No inbound connections |
| Run a local TPL script | Yes | `run`, `task`, `ted` |

---

# Part VIII — Media (Video, Audio, Images, 3D)

## Chapter 24. Images: png
```
png *picture.png*
```
Displays a PNG image. `open *picture.png*` does the same. Press **q** or **Esc** to return.

Supported: color types 0, 2, 3, 4, 6; 8 bits per sample; maximum 1024×1024; no interlace. Uses full DEFLATE (stored/fixed/dynamic Huffman), Adler32 checksums, and Paeth filtering. Output is BGRA.

## Chapter 25. Video: house / infhose
```
house
```
or
```
infhose *movie*
```
Plays an `infhose` video file with sound.

The `infhose` container format:
- Magic `INFHOSE` at offset 0; byte 7 = 1.
- Each frame: 4-byte length + payload.
- Payload may be PNG image data, raw RGB data, or PCM audio.
- Default frame rate: 8 fps.
- Audio: 16-bit or 64-bit PCM at 48,000 Hz, mixed to AC97 codec output.

Press **q** or **Esc** to return.

## Chapter 26. 3-D wireframe: draw
```
draw
```
Draws a rotating wireframe cube (default).

```
draw float
```
Smooth (floating-point) motion.

```
draw int
```
Integer (default) motion.

A model file consists of `v` (vertex) and `f` (face) lines. With no file, a built-in cube is drawn. Rendering uses perspective projection (divide by Z+180) and Bresenham line drawing at 640×480.

## Chapter 26A. How draw Works End to End

### 26A.1 The command surface
`draw` is a shell command implemented in `house.c` as `house_draw`. It has four forms:

| Form | Meaning |
|------|---------|
| `draw` | Built-in cube, integer math |
| `draw int` | Built-in cube, integer math (explicit) |
| `draw float` | Built-in cube, fixed-point float math |
| `draw *file*` | Load a model text file, integer math |
| `draw float *file*` | Load a model text file, float math |

The command prints `draw int` or `draw float`, then the vertex and face counts, then enters a rotation loop. Any key exits and prints `draw stop`.

### 26A.2 The model file format
A model file is plain text. Two line types are recognised:

```
v x y z
f a b c
```

- `v` defines a vertex. Up to 4,096 vertices are stored.
- `f` defines a triangular face by three 1-based vertex indices. Up to 4,096 faces are stored.
- Blank lines and lines starting with `#` are ignored.
- There is no material, texture, normal, or UV data. Extra tokens on a line are ignored.
- The parser reads exactly three indices per face; quads and n-gons are not supported.

The built-in cube is 8 vertices and 12 triangles, defined in `cube_model`.

### 26A.3 The rendering pipeline
1. **Load.** `ifs_stat` and `ifs_read` copy the file into the `H_FILE` buffer. `load_model` parses `v` and `f` lines into `DRAW_V` (integer array) and `DRAW_F` (16-bit index array).
2. **Transform.** `project` rotates every vertex around the Y axis using a 64-entry sine table. The rotation angle advances by one step per frame.
3. **Project.** Perspective divide by `z + 180` (clamped to 20 minimum), then scale to 640 x 480. The projected coordinates go into the `xy` array at `0x03100000`.
4. **Rasterise.** For each face, three Bresenham lines are drawn into the CPU pixel buffer. There is no fill, no shading, and no depth test.
5. **Present.** `fb_on(640, 480)` selects the framebuffer, `fb_clear` clears it, and the buffer is copied to the screen. The loop runs at roughly 25 fps (`os_wait(40)`), or until a key is pressed.

All of this runs on the CPU. There is no GPU driver, no shader, and no hardware acceleration.

### 26A.4 Shapes and complex models
The design is deliberately small:

| Property | Value |
|----------|-------|
| Primitives | Points (vertices) and lines (triangle edges) |
| Max vertices | 4,096 |
| Max faces | 4,096 |
| Face type | Triangle only |
| Shading | None |
| Textures | None |
| Z-buffer | None; hidden surfaces are not removed |
| Backface culling | None |
| Resolution | 640 x 480 |
| Rotation | 64 steps around Y |

A "complex" model is therefore a large list of triangles. The practical limit is CPU time: 4,096 faces produce 12,288 line draws per frame. On a low-end machine this is the heaviest 3D workload; on a high-end machine it is still single-threaded.

### 26A.5 From a high-level language to the CPU
infinit OS has three language layers, and `draw` sits at the top of them:

| Layer | What it is | How it reaches the CPU |
|-------|------------|------------------------|
| TPL | Shell script language | Interpreted line by line; commands call C functions such as `house_draw` |
| tasm | Built-in assembler | JIT-compiles to x86-64 machine code in the `acode` region and executes it |
| C / asm | Kernel and drivers | Compiled by `cc`/`as`/`ld` into the freestanding kernel image |

A TPL program can call `draw` like any other command:

```
set i 0
while i < 3
  draw int
  set i i + 1
end
```

The interpreter parses the `while`, runs `draw int`, and returns to the loop. The actual drawing is still C code inside the kernel. If you need the drawing loop itself in assembly, you write it with `tasm`; the JIT emits the machine code and the CPU executes it directly. The `compile` command can translate a simple TPL fragment into tasm, but the resulting code still calls the same C drawing routine.

The full path is:

```
TPL text -> TPL interpreter -> command dispatch -> house_draw (C)
tasm text -> tasm JIT -> x86-64 machine code -> CPU
C/asm     -> cc/as/ld -> kernel image -> CPU
```

There is no operating-system API, no window server, and no graphics library. `draw` is a single function that writes pixels into a software framebuffer; the CPU does every operation.

### 26A.6 What would be needed for textured or filled 3D
To go beyond wireframe, `house.c` would need:

1. A `vt` texture-coordinate parser and a per-vertex UV array.
2. A PNG texture loader that keeps the decoded BGRA buffer (the `png` decoder already exists).
3. A triangle rasteriser with perspective-correct UV interpolation.
4. A texture sampler with wrapping and filtering.
5. A depth buffer for hidden-surface removal.

None of these are present. Until they are added, `draw` is a wireframe renderer with no texture support.

---

---

# Part IX — The ted Text Editor

## Chapter 27. Starting ted
```
ted *name*
```
Opens (or creates) *name* in the editor. A path works, e.g. `ted /root/work/note`.

## Chapter 28. Editing keys
| Key | Effect |
|-----|--------|
| Arrows | Move within the file. |
| **Home** / **End** | Jump to start / end of line. |
| **Page Up** / **Page Down** | Move by page. |
| **Enter** | Start a new line. |
| **Ctrl+S** | Save the file. |
| **Ctrl+Q** | Quit. Press twice to abandon unsaved changes. |
| **Ctrl+Z** | Cancel and leave without saving. |

A missing file starts empty and is written to disk on **Ctrl+S**. The bottom row lists the keys; the row above shows your position in the file. The editor shares the clipboard with the shell, except a password is never copied.

---

# Part X — Accounts and Security

## Chapter 29. Account Commands

| Command | Effect |
|---------|--------|
| `account` | Show the current account. |
| `account name NEW` | Rename the account to NEW. |
| `account pass OLD NEW` | Change the password from OLD to NEW. |

Default accounts: `root`/`root`, `infinit`/`0001`, `tator`/`tator`.

---

# Part XI — Settings and Configuration

## Chapter 30. Settings Commands

| Command | Effect |
|---------|--------|
| `settings` | Show recall and rm (both start off). |
| `recall on` | Turn on command history recall (Up/Down arrows). |
| `recall off` | Turn off command history recall. |
| `settings rm on` | Turn on rate-monotonic scheduling. |
| `settings rm off` | Turn off rate-monotonic scheduling (round robin). |

Settings are persistent across reboots when saved.

## Chapter 31. Template sandbox
| Command | Effect |
|---------|--------|
| `template run` | Limit commands to a saved whitelist. |
| `template exit` | Leave template mode. |
| `template off` | Disable template restrictions until `template on`. |
| `template on` | Re-enable template restrictions. |
| `template save` | Keep the command list across a reboot. |

---

# Part XII — System Administration and Engineering

## Chapter 32. Build Process

### 32.1 Requirements
`cc`/`gcc`, `as`, `ld`, `objcopy`, `dd`. For the ISO image: `genisoimage` or `mkisofs`.

### 32.2 Running the build
```
./make
```
Or to build from another folder:
```
./build-os /path/to/folder
```

### 32.3 Build steps (in order)
1. Assemble `boot/mbr.S` (16-bit), link at `0x7c00`, assert exactly 512 bytes.
2. Compile every C/assembly file freestanding: `-ffreestanding -fno-stack-protector -fno-builtin -nostdlib -mno-red-zone -fno-pic -fno-pie -O2`.
3. Link with `boot/kernel.ld` at base `0x8000`: `.boot` first, then `.text/.rodata/.data/.bss`; discard `.eh_frame/.comment/.note*`.
4. `objcopy` to a flat binary; compute kernel sector count and patch it into the MBR at offset `0x1B4`.
5. Build an 8 MiB `infinit-os-0.0001.img`: MBR at LBA 0, kernel body from LBA 1.
6. Create a 64 MiB `*-data.img` (IFS-formatted on first boot).
7. Optionally wrap the disk image in an ISO (`-hard-disk-boot`).

### 32.4 Output files
| File | Meaning |
|------|---------|
| `infinit-os-0.0001.img` | 8 MiB boot disk image (MBR + kernel). |
| `infinit-os-0.0001-data.img` | 64 MiB data disk (IFS2 on first boot). |
| `infinit-os-0.0001.iso` | Bootable CD image (if genisoimage/mkisofs present). |

## Chapter 33. Running

| Command | Effect |
|---------|--------|
| `infinit` | Windowed mode. |
| `infinit full` | Full-screen mode. |
| `infinit window` | Windowed mode. |
| `./run-qemu` | Same as `infinit`. |
| `INF_SERIAL=1 infinit` | Serial-only, no display. |

**Hot keys:** `Ctrl+Alt+F` toggles full screen. `Ctrl+Alt` releases the mouse.

**Safety:** Do not point a drive at the Linux host disk.

## Chapter 34. The Boot Chain (opcode by opcode)

### 34.1 BIOS → MBR (`boot/mbr.S`, 16-bit real mode)
The BIOS loads the first 512 bytes (MBR) to address `0x7c00` and jumps there.

1. `cli`; zero `%ds`, `%es`, `%ss`; stack at `0x7c00`; save the boot drive number from `%dl`.
2. `INT 0x13, AH=0x41` (BIOS disk extensions check) with `BX=0x55AA`. Fail if carry set or `BX != 0xAA55`.
3. Read the kernel sector count from `sec_patch` (offset `0x1B4`).
4. Loop `INT 0x13, AH=0x42` (extended read) using a Disk Address Packet, loading from LBA 1 to address `0x8000`. Each BIOS read is capped at 32 sectors and never crosses a 64 KiB boundary.
5. `ljmp $0x0000, $0x8000` — jump to the 16-bit trampoline.
6. On failure: print `"infinit OS: disk read failed"` via `INT 0x10, AH=0x0E` and `hlt`.

The MBR also carries the `"TPB"` mark at `0x1B0`, the kernel sector count at `0x1B4`, a partition entry at `0x1BE`, and the `0xAA55` boot signature at `0x1FE`.

### 34.2 16 → 32 → 64-bit transition (`boot/entry.S`)
`_boot16` (at `0x8000`):
- Enable A20 via port `0x92`.
- `lgdt gdt_desc`; set CR0.PE; far-jump to `pm32`.

`pm32` (32-bit protected mode):
- Reload segments with selector `0x10`; stack at `0x7c00`.
- Zero `0x1000–0x7000`; build page tables: PML4 at `0x1000` → PDPT at `0x2000` → page directories using **2 MiB pages**, identity-mapping **4 GiB** (required so AHCI MMIO at high physical addresses is reachable).
- Enable PAE (CR4.PAE), set EFER.LME (MSR `0xC0000080`), set CR0.PG (paging). Far-jump to `lm64`.

`lm64` (64-bit long mode):
- Reload segments with selector `0x20`; stack at `0x90000`; zero `rbp`.
- Zero-extend the boot drive from `dl` into `rdi`; `call kmain`.
- `hlt` forever.

### 34.3 The GDT
Five descriptors: null, 32-bit code (`0x08`), 32-bit data (`0x10`), 64-bit code (`0x18`), 64-bit data (`0x20`). Loaded once at boot, never reloaded.

### 34.4 Important: no interrupts
There is **no IDT, no TSS, no interrupt gate, no `syscall`/`sysenter`, and no timer IRQ.** The only privilege transition in the entire OS is the single `call kmain` from `lm64`. Everything after boot — keyboard, mouse, disk, scheduler — is **polled**, not interrupt-driven.

## Chapter 35. `kmain` (`boot/kernel.c`)
After entry, `kmain`:
1. Sets TPL line buffers.
2. Calls `log_init`, `hist_init`, `clip_init`, `task_bind`, `serial_init`, `splash`.
3. Calls `prepare`: prints the boot banner ("long mode / page tables 1 GiB / serial / ps2 keyboard / tpl core / tasm / 64-bit disk"), brings up storage (`storage_bringup`), seeds default files, loads template/prompt/account config, initializes the mouse.
4. Calls `login()`, then `tty()` — the interactive shell loop that never returns.

## Chapter 36. Memory Map (physical, fixed addresses)

There is **no malloc** and **no paging beyond the boot identity map.** Memory above 1 MiB is hand-partitioned:

| Physical address | Subsystem |
|------------------|-----------|
| `0x8000+` | Linked kernel: `.boot`, `.text`, `.rodata`, `.data`, `_payload`, `.bss` |
| `0x200000` | TPL source lines, variable names/text |
| `0x300000` | Raw CPU machine-code buffer (`cpu` command) |
| `0x310000` | tasm JIT code buffer (`acode`) |
| `0x318000` | tasm string pool |
| `0x320000–0x330000` | AHCI command lists / FIS / command table / data buffer |
| `0x340000–0x360000` | IFS directory / block / superblock scratch |
| `0x400000` | VGA scrollback text (`0x40A000` attributes) |
| `0x500000` | General file-read scratch |
| `0x580000` | Command history |
| `0x590000` | Clipboard |
| `0x600000` | `ted` editor buffer |
| `0x700000` | IFS1→IFS2 conversion staging |
| `0x800000+` | Per-task source storage (4 tasks) |

## Chapter 37. Storage driver: AHCI SATA (`boot/ahci.c`)

### 37.1 PCI discovery
Brute-scans PCI bus 0–7, slot 0–31, function 0–7 via ports `0xCF8`/`0xCFC`. Matches class `0x01` / subclass `0x06` (SATA AHCI). Reads BAR5 (offset `0x24`), masks low 4 bits, sets command register `|= 0x6` (Memory Space Enable + Bus Master Enable).

### 37.2 Port bring-up
Sets `GHC.AE = 1`. For each implemented port with `SSTS.DET == 3` (device present): clears ST/FRE, waits for CR/FR idle, programs command-list base and FIS base, clears SERR/IS, enables FIS receive and ST. Signature `0xEB140101` = ATAPI; otherwise ATA disk.

### 37.3 Command issue (`ahci_issue`)
Builds a 32-byte command-list entry (CFL=5, write/packet bits) and a 512-byte command table with an H2D FIS using 48-bit LBA, one PRDT entry pointing at the shared 16 KiB buffer, sets `CI`, polls `CI`/`TFD`/`IS` for completion (no interrupts).

### 37.4 Public operations
| Operation | ATA command |
|-----------|-------------|
| `sata_read` | `READ DMA EXT (0x25)` |
| `sata_write` | `WRITE DMA EXT (0x35)` |
| `sata_ident` | `IDENTIFY (0xEC)` / `IDENTIFY PACKET (0xA1)` |

1–32 sectors per transfer. Model string read from ATA words 27–46 (byte-swapped). Sector count from words 100–103 (48-bit) if word 83 bit 10 is set, else words 60–61 (28-bit).

## Chapter 38. The "no interrupts" design

Everything asynchronous is polled:
- **Keyboard:** busy-polls PS/2 status `0x64`/`0x60` and UART `0x3F8+5` in `getc_nb()`.
- **Mouse:** `mouse_poll()` reads USB HID interrupt packets, called from inside `getc_nb()`. USB UHCI controller found by PCI class `0x0C/0x03/0x00`.
- **Scheduler tick:** `sched_hit()` called from busy-wait loops (`sleep_ms`, `getc`, `os_wait`), not a timer. The scheduler is cooperative — tasks yield; the kernel preempts only a non-yielding task at a safe point.

## Chapter 39. Network stack (`boot/net.c`)

### 39.1 Scope and design principle
The network stack lives in `boot/net.c` (1118 lines). It is a hand-written, freestanding TCP/IP stack with no libc and no external networking code. Every byte is written for infinit OS.

### 39.2 Client-only design
The stack is **client-only**. It implements outbound connections (`tcp_open`, `tcp_round`, `tcp_tx`) but no `bind`, no `listen`, no `accept`, and no server socket. The OS can connect to servers elsewhere, but it cannot accept inbound connections or host any service (see Part VII, Chapter 23).

### 39.3 Ethernet and the NIC
- Controller: RTL8139-class PCI Ethernet controller (vendor `0x10EC`, device `0x8139`)
- Discovery: PCI scan of buses 0–7, slots 0–31, functions 0–7 via ports `0xCF8`/`0xCFC`
- RX ring: physical address `0x03400000`
- TX ring: physical address `0x03404000`
- Driver entry: `nic_open` (line 97); shutdown: `nic_close`
- All receive/transmit activity is polled (no interrupt-driven NIC)

### 39.4 Protocols implemented
| Protocol | Role |
|----------|------|
| ARP | Resolve IPv4 address to MAC address on the local segment |
| IPv4 | Packet delivery with header checksum |
| UDP | Connectionless datagram transport (no user-facing server) |
| TCP client | Three-way handshake, data transfer, FIN close (outbound only) |
| DHCP | DORA exchange to obtain IP, gateway, and DNS |
| DNS | A-record lookup (ID `0x1234`, source port `12345` → dest `53`) |
| ICMP | Ping echo requests (protocol 1, type 8) |

### 39.5 TCP connection flow (`tcp_open`)
1. ARP-resolve the target's MAC address.
2. Send RST+ACK (`0x14`) to drop any previous connection state.
3. Pick a local ephemeral port starting at `41000`, below `60000`.
4. Three-way handshake (up to four attempts): SYN (`0x02`) → expect SYN+ACK (`0x12`) → send ACK (`0x10`) → set `tcp_on = 1`.

### 39.6 Data transfer and close (`tcp_round`)
- Send data with PSH+ACK (`0x18`).
- Receive in-order data with acknowledgments.
- Close with FIN (`0x11`) when the peer finishes, the link is idle, or data transfer is complete.

### 39.7 DHCP (`dhcp_go`)
DORA: Discover (`req[0] = 1`), Offer, Request (`req[0] = 3`), Acknowledge. Source port `68` → destination `67`, broadcast `255.255.255.255`, transaction ID `0x494E4654`. Parses options 3 (gateway), 6 (DNS), 54 (server), 53 (type). On failure, fallback: IP `10.2.0.15`, gateway `10.2.0.2`, DNS `10.2.0.3`.

### 39.8 DNS (`dns_a`)
Query ID `0x1234`, flags `0x0100`, QTYPE = 1 (A), QCLASS = 1 (IN). Parses an answer record with TYPE = 1, CLASS = 1, RDLENGTH = 4.

### 39.9 Web fetch (`fetch_url`, `clank`)
`fetch_url` (line 649) parses scheme, host, port, and path. For `https` URLs or hosts that are not bare IPv4 addresses, the request is routed through the slirp proxy at `10.0.2.100:80` as `GET /fetch?u=<urlencoded> HTTP/1.0`. Otherwise it sends `GET path HTTP/1.0` directly to the parsed IP:port. `clank` (lines 936/956) fetches and displays the page in a 48 × 76 text UI; headers are stripped at `\r\n\r\n` by `show_page` (line 768); the page body sits at buffer `0x03410000` (`PG_N = 48000`).

### 39.10 Ports used
| Purpose | Port(s) | Direction |
|---------|---------|-----------|
| DHCP client | `68` → `67` | outbound |
| DNS client | `12345` → `53` | outbound |
| TCP client (ephemeral) | `41000`–`59999` | outbound |
| HTTP (web fetch) | `80` | outbound |
| ICMP ping | protocol `1`, type `8` | outbound |

infinit OS opens no inbound ports and listens on no port.

---

## Chapter 40. Media internals (`boot/house.c`, `boot/png.c`)
- `infhose`: magic `INFHOSE`; frames of `[u32 length][payload]`; payload may be PNG, raw RGB, or PCM; default 8 fps; AC97 audio at 48 kHz.
- PNG: color types 0/2/3/4/6, 8-bit, max 1024×1024, no interlace; full DEFLATE; Adler32; Paeth; BGRA output.
- `draw`: wireframe cube, 8 vertices / 12 faces, perspective projection, Bresenham lines, 640×480.

---

# Part XIII — Hardware: Low-End to High-End

This part is written for administrators and engineers who must decide what
hardware to run infinit OS on, and what the system can and cannot do at each
tier. It covers the network on constrained machines, programming 2D graphics,
3D graphics and sound at both ends of the range, and the exact procedure for
importing a 3D model with textures — including an honest statement of what the
current rendering path supports.

## Chapter 51. Hardware Tiers

### 51.1 The Two Tiers

| Tier | Typical Machine | CPU | RAM | Disk | Use Case |
|------|-----------------|-----|-----|------|----------|
| Low-end | Old laptop, thin client, embedded PC | 1–2 cores, 1 GHz class | 512 MiB – 2 GiB | 8–32 GiB SSD or CF | Terminal, file server client, teaching, instrumentation |
| High-end | Workstation | 8–32 cores, 3–5 GHz | 32–128 GiB | NVMe, 1 TiB+ | Build host, media work, many 4 KiB tasks |

Both tiers run the same kernel image. There is no tuning switch, no
configuration file and no feature detection beyond the PCI and disk scans
described in Chapter 48. The difference is entirely in how much work the
machine can do per second.

### 51.2 What Low-End Hardware Changes

The kernel is 11,000 lines of freestanding C and assembly with no libc and no
runtime. Its fixed costs are small:

| Resource | Fixed Requirement | Notes |
|----------|-------------------|-------|
| RAM below 4 GiB | Identity-mapped | All kernel addresses are physical |
| Kernel image | A few hundred KiB | Loaded at `0x8000` |
| TPL source buffer | 64 KiB at `0x200000` | One program at a time per task |
| JIT code region | 32 KiB at `0x310000` | Shared by all tasks |
| VGA scrollback | 80x25 at `0x400000` | Fixed size, never grows |
| Task source | 4 x 64 KiB at `0x800000` | Four tasks maximum |

Nothing here scales with installed RAM. A 512 MiB machine and a 128 GiB
machine both use the same fixed regions. The practical limit on low-end
hardware is **CPU speed**, because everything is polled (Chapter 46).

### 51.3 Low-End Networking

Networking on a constrained machine works, with caveats:

| Concern | Low-End Behaviour | Guidance |
|---------|-------------------|----------|
| NIC detection | PCI scan for vendor `0x10EC` device `0x8139` | A supported NIC is mandatory; no fallback |
| RX ring | 4 KiB at `0x03400000` | Fixed; a busy link can overflow under load |
| TX ring | 4 KiB at `0x03404000` | Fixed; long pages must be sent in rounds |
| Polling cost | Every character typed polls the keyboard, not the NIC | Incoming traffic is only handled between commands |
| Large pages | `clank` reads 48,000 bytes into `0x03410000` | Slow CPU means slow transfer, not failure |
| Concurrent transfers | One `tcp_on` flag, one remote host | Serialise downloads; do not overlap |

Practical rules for low-end networking:

1. Use `link` and `link ip` to confirm the link before any transfer.
2. Fetch one page at a time; the 48,000-byte body buffer is the hard ceiling.
3. Prefer `clank` over `slurp` when the remote side is HTTP.
4. Do not expect to serve; see Chapter 50.
5. If the link is 100 Mbit and the CPU is slow, the bottleneck is the CPU.

### 51.4 Programming 2D on Low-End Hardware

2D drawing is the best-supported workload on a weak machine, because it is
pure CPU and a fixed framebuffer:

| Operation | Cost | Low-End Notes |
|-----------|------|---------------|
| `cls` | Fill 80x25 | Instant |
| `draw` (wireframe cube) | 12 edges, Bresenham | Fine on any CPU |
| `draw float` | Same, floating point | Slightly slower; still fine |
| `png <file>` | Inflate + unfilter, max 1024x1024 | The heaviest 2D operation; expect seconds |
| `ted` | Full-screen text editor | Fine |
| `page` | Scrollback paging | Fine |

Guidance: keep PNGs small (a 256x256 image is 65,536 pixels) and avoid
1024x1024 art on a 1 GHz machine.

### 51.5 Programming 3D on Low-End Hardware

The 3D path is a single wireframe cube renderer (Chapter 28). It is honest to
state its limits:

| Capability | Supported | Not Supported |
|------------|-----------|---------------|
| Geometry | `v` and `f` lines | Quads, n-gons, materials |
| Projection | Perspective, Z+180 | Orthographic camera control |
| Rasterisation | Bresenham lines | Filled triangles |
| Shading | None (wireframe) | Flat, Gouraud, Phong |
| Textures | None in `draw` | UV mapping, texture sampling |
| Depth | Painter's order by face | Z-buffer |
| Resolution | 640x480 | Other modes |

On a low-end machine this is actually the right workload: 12 edges and 8
vertices is trivial for any CPU. On a high-end machine the same code runs
identically; there is no acceleration path because there is no GPU driver.

### 51.6 Programming Sound on Low-End Hardware

Sound uses the AC97 codec over PCI (Chapter 29):

| Aspect | Detail |
|--------|--------|
| PCM format | 16-bit stereo, 48 kHz |
| Buffer | 4,096 frames at `0x320000` |
| Playback | `play <file>` for `.pcm` or embedded PCM in `.hose` |
| Recording | Not implemented |
| Mixing | None; one stream at a time |

Low-end guidance: 4,096 frames at 48 kHz is about 85 ms of audio. A slow CPU
that cannot refill the buffer in time will produce gaps. Keep PCM files short
and avoid other heavy work during playback.

### 51.7 High-End Hardware

High-end machines gain nothing in features but gain in comfort:

| Area | High-End Benefit |
|------|------------------|
| Build | `./make` completes faster |
| PNG | Large images decode quickly |
| QEMU | More RAM and CPU for the VM |
| Disk | NVMe makes `dd` installs fast |
| Networking | Same protocol, faster transfers |
| 3D | Same wireframe, drawn faster |
| Sound | Same 4,096-frame buffer, easier to keep full |

There is no code path that uses more than one core, more than 4 GiB, or a GPU.
A high-end machine is a faster low-end machine.

### 51.8 Importing a 3D Model with Textures

This is the complete procedure, including the part that does not exist yet.

**Step 1 — Produce a model file.** The `draw` command reads a text file of
`v` and `f` lines:

```
v 0 0 0
v 1 0 0
v 1 1 0
v 0 1 0
v 0 0 1
v 1 0 1
v 1 1 1
v 0 1 1
f 1 2 3 4
f 5 6 7 8
f 1 2 6 5
f 2 3 7 6
f 3 4 8 7
f 4 1 5 8
```

**Step 2 — Convert from your authoring tool.** Most tools export Wavefront
OBJ. Keep only the `v` and `f` lines, and triangulate or keep quads as faces.
Delete `vt`, `vn`, `usemtl`, `mtllib` and `o` lines; the parser ignores them
but they add noise. A shell one-liner:

```sh
grep -E '^(v|f) ' model.obj > model.txt
```

**Step 3 — Copy the file to the data disk.** The host folder you pass to
`./build-os` or `./make` is the source of the data disk image. Rebuild, or
write the file into the running guest with `ted`.

**Step 4 — Draw it.**

```
draw
```

**Step 5 — Textures: the honest answer.** `draw` does not sample textures.
There is no UV data in the file format, no texture unit and no per-pixel
shading. Loading a PNG is possible with `png <file>`, which decodes to BGRA
at `0x0500000` (Chapter 29), but the 3D path never reads that buffer.

To get textured 3D you would have to add, in `house.c`:

1. A `vt` (texture coordinate) parser and a per-vertex UV array.
2. A PNG texture loader that keeps the decoded BGRA buffer (already available).
3. A triangle rasteriser with perspective-correct UV interpolation.
4. A texture sampler with wrapping and a simple filter.
5. A depth buffer if you want hidden-surface removal.

None of these exist. Until they do, the supported answer is: **import geometry
only, render wireframe, and use `png` for 2D images.**

### 51.9 Capability Matrix by Tier

| Capability | Low-End | High-End | Notes |
|------------|---------|----------|-------|
| Boot | Yes | Yes | Same image |
| TPL | Yes | Yes | CPU-bound |
| tasm | Yes | Yes | JIT, 32 KiB region |
| IFS2 disk | Yes | Yes | AHCI required |
| Network client | Yes, slower | Yes | One host at a time |
| Network server | No | No | Not implemented |
| 2D text | Yes | Yes | 80x25 |
| 2D image | Yes, small | Yes, large | PNG <= 1024x1024 |
| 3D wireframe | Yes | Yes | 640x480 |
| 3D textured | No | No | Not implemented |
| Sound out | Yes, short | Yes, short | AC97, 4,096 frames |
| Sound in | No | No | Not implemented |
| Multi-core | No | No | Single core |
| GPU | No | No | No driver |

# Part XIV — Keyboard and Screen Reference

## Chapter 41. Keyboard keys

| Key | Effect at prompt |
|-----|------------------|
| Left / Right | Move cursor |
| **Home** / **End** | Start / end of line (**Ctrl+A** / **Ctrl+E** same) |
| **Ctrl+D** | Delete character under cursor |
| Up / Down | Recall previous commands |
| **Page Up** / **Page Down** | Scroll whole screen |
| **Ctrl+X** | Cut line |
| **Ctrl+V** | Paste line |
| **Ctrl+C** | Copy line (when idle); background a running job |
| **Esc** | Leave current mode |
| **p** | Pause a running job |
| **Ctrl+Z** | Cancel a job from any mode |

Inside `ted`:
| Key | Effect |
|-----|--------|
| **Ctrl+S** | Save |
| **Ctrl+Q** | Quit (twice to abandon unsaved) |
| **Ctrl+Z** | Cancel and leave |

Inside media (png, house, draw):
| Key | Effect |
|-----|--------|
| **q** / **Esc** | Return to shell |

## Chapter 42. Status row
The bottom status row shows:
- `live` — or `scroll A-B of T` while scrolling history,
- plus the current disk and directory.

## Chapter 43. Error and trouble handling
| Situation | Response |
|-----------|----------|
| Command does nothing / error appears | Check spelling; commands are short words: `dir`, `put`, `cd`. |
| Stuck in a program | Press **Esc**, or **Ctrl+Z** to cancel. |
| Screen is messy | Type `clear`, or log out and back in. |
| Forgotten password | Use a default account (Chapter 3). |
| Disk read failed at boot | Check that the disk image is present and not the Linux host disk. |

---

# Part XV — Source Map

| File | Lines | Role |
|------|-------|------|
| `boot/mbr.S` | 114 | 16-bit BIOS MBR; loads kernel |
| `boot/entry.S` | 100 | 16→32→64-bit transition; page tables; GDT |
| `boot/bones.S` | 125 | Port I/O; block move; divide; VGA fill |
| `boot/kernel.ld` | — | Linker script; base `0x8000` |
| `boot/kernel.c` | 6500 | TPL, tasm JIT, scheduler, shell, commands |
| `boot/ifs.c` | 1337 | IFS2 filesystem; IFS1 conversion; disk classify |
| `boot/ahci.c` | 264 | PCI discovery; AHCI SATA DMA |
| `boot/net.c` | 1118 | NIC; IP/UDP/TCP/DHCP/DNS; clank |
| `boot/house.c` | 952 | infhose video; AC97 audio; draw |
| `boot/png.c` | 453 | PNG / DEFLATE decoder |
| `boot/mouse.c` | 277 | USB / PS/2 mouse polling |

---

# Glossary

| Term | Definition |
|------|------------|
| OS | Operating system; the program that runs the hardware and gives you a place to type. |
| Prompt / TPL | The `>` where you type; also the name of the built-in language. |
| tasm | Built-in assembler; write raw x86-64 instructions at the prompt. |
| IFS2 | infinit's native disk format (superblock, directories, hole map). |
| AHCI / SATA | Disk controller standard driven directly by the OS. |
| LBA | Logical Block Address; a sector's number on the disk. |
| Long mode | The CPU's 64-bit operating mode. |
| Identity map | Page-table arrangement where virtual address equals physical address. |
| Poll | Repeatedly ask hardware "anything new?" instead of using interrupts. |
| Task / scheduler | A running program; the component that shares the CPU between tasks. |
| JIT | Just-in-time compilation; TPL lines turned into machine code and run immediately. |
| Cooperative multitasking | Tasks share the CPU by yielding; no timer preemption. |
| MBR | Master Boot Record; first 512 bytes of a disk, contains the boot loader. |
| GDT | Global Descriptor Table; defines CPU memory segments. |
| PAE | Physical Address Extension; enables more than 4 GiB of physical addressing. |

---

# Part XVI — Installation and CD‑boot

## Chapter 44. Installing infinit OS

infinit OS is distributed as disk images that can be written to a USB stick or burned to a CD‑ROM. The following steps describe a typical installation on a PC that can boot from a USB drive or a CD.

### 44.1 Prerequisites

- A host Linux (or macOS) machine with `dd`, `cp`, or a GUI disk‑image writer.
- The three disk images produced by `./make`:
  - `infinit-os-0.0001.img` — 8 MiB boot disk (MBR + kernel).
  - `infinit-os-0.0001-data.img` — 64 MiB data disk (IFS2 filesystem).
  - optionally `infinit-os-0.0001.iso` for CD‑boot.

### 44.2 Writing the boot disk (USB)

```bash
dd if=infinit-os-0.0001.img of=/dev/sdX bs=1M conv=fsync
```
Replace `/dev/sdX` with the correct device identifier (use `lsblk` to list). This writes the MBR and kernel to the stick.

### 44.3 Writing the data disk (optional)

The data disk is not bootable; it holds the IFS2 filesystem with default files. It can be written to a second USB stick or left for later use inside a VM.

```bash
dd if=infinit-os-0.0001-data.img of=/dev/sdY bs=1M conv=fsync
```

### 44.4 Booting from the new media

1. Insert the boot USB (or CD) and restart the machine.
2. Enter the firmware boot menu (often F12, F10, or Del) and select the USB drive or CD‑ROM.
3. The BIOS loads the MBR at `0x7c00` and jumps to the 16‑bit trampoline.
4. The MBR reads the kernel from LBA 1 into address `0x8000` and jumps to the entry trampoline.
5. The trampoline enables A20, switches to protected mode, builds page tables, loads the GDT, and calls `kmain`.
6. The screen shows the login prompt `login:`; use one of the default accounts (`root/root`, `infinit/0001`, `tator/tator`).

### 44.5 From an existing QEMU session

If you are already running infinit under QEMU (`./run-qemu`), you can “install” by copying the images to the host’s disk and booting from them, or simply continue using the QEMU session; no further steps are required.

## Chapter 45. Booting from CD

infinit OS can also be booted from a CD‑ROM image (`infinit-os-0.0001.iso`). This is useful for machines that lack a USB port or for demonstration purposes.

### 45.1 Creating the CD image

The ISO is already produced by `./make` when `genisoimage` or `mkisofs` is available:

```bash
./make   # generates infinit-os-0.0001.iso
```

### 45.2 Burning the ISO

- **Linux:** `wodim dev=/dev/sr0 -v infinit-os-0.0001.iso` or `genisoimage -o cd.iso infinit-os-0.0001.iso`.
- **macOS:** Use Disk Utility or `hdiutil convert -format UDTO -o cd.img infinit-os-0.0001.iso` then burn with `drutil burn cd.img`.
- **Windows:** Use the built‑in “Burn files to disc” wizard or third‑party tools such as ImgBurn.

### 45.3 Booting from the CD

1. Insert the burned disc and reboot.
2. Enter the firmware boot menu and select the CD‑ROM drive.
3. The BIOS proceeds exactly as with a USB stick: MBR → kernel → `kmain` → login prompt.

(If the firmware does not support booting from CD, the ISO can be used with QEMU: `./run-qemu` will automatically load the ISO.)

--- 

# Architecture breakdown (Chapter 46)

## Chapter 46. Architecture Overview – From Opcode to High‑Level

infinit OS is a from‑scratch 64‑bit hobby operating system written almost entirely in freestanding C and hand‑tuned x86‑64 assembly. The following sections give a **opcode‑by‑opcode** and **data‑path** view of the system, suitable for both a beginner who wants to understand what happens after power‑on and an engineer who may wish to extend the kernel.

### 46.1 Cold‑boot sequence (opcode‑level)

1. **BIOS POST** – The motherboard performs basic hardware checks and then reads the first 512 bytes of the boot device into memory address `0x7c00`. This is the **Master Boot Record (MBR)**.
2. **MBR (`boot/mbr.S`, 16‑bit real mode)** – The MBR is a tiny 512‑byte program that:
   - Enters protected mode via `lgdt`.
   - Reads the kernel sector count from offset `0x1B4`.
   - Executes a loop of `INT 0x13, AH=0x42` (extended read) to load the kernel from LBA 1 into linear address `0x8000`. Each BIOS read is limited to 32 sectors and must not cross a 64 KiB boundary.
   - Jumps far to `0x0000:0x8000` (`ljmp $0x0000, $0x8000`) to hand control to the 16‑bit trampoline.
3. **Entry trampoline (`boot/entry.S`)** – This file performs the **16 → 32 → 64‑bit transition**:
   - Enables the A20 line via port `0x92`.
   - Loads the Global Descriptor Table (GDT) with `lgdt`.
   - Sets the PE bit in CR0 to switch to protected mode.
   - Far‑jumps to a 32‑bit code segment.
   - In 32‑bit mode: disables the low 1 MiB mapping, sets up page‑directory entries, enables PAE (CR4.PAE), loads the CR3 (page‑table pointer).
   - Switches to long mode (64‑bit) by setting the EFER.LME MSR (`0xC0000080`) and the PG bit in CR0.
   - Far‑jumps to the 64‑bit entry point `lm64`.
4. **Long‑mode entry (`lm64`)** – The processor now runs in IA‑32e mode:
   - Segments are re‑loaded with a 64‑bit code selector (`0x20`) and a data selector (`0x20`).
   - The stack is set to `0x90000`.
   - The boot drive number (originally in `dl`) is zero‑extended into `rdi`.
   - `call kmain` transfers control to the C kernel.
5. **`kmain` (`boot/kernel.c`)** – The kernel’s main entry point performs:
   - Initialisation of low‑level subsystems: `log_init`, `hist_init`, `clip_init`, `task_bind`, `serial_init`, `splash`.
   - Calls `prepare`, which prints the boot banner, brings up storage (`storage_bringup`), seeds default files, loads template/prompt/account configuration, and initialises the mouse.
   - Presents the interactive login prompt (`login()` then `tty()`).

### 46.2 Memory map (physical, fixed addresses)

Because infinit OS is freestanding and has no virtual memory, every kernel component lives at a hard‑wired physical address. The map (taken from Chapter 36) is reproduced here for quick reference:

| Physical address | Subsystem |
|------------------|-----------|
| `0x8000+` | Linked kernel: `.boot`, `.text`, `.rodata`, `.data`, `_payload`, `.bss` |
| `0x200000` | TPL source lines, variable names/text |
| `0x300000` | Raw CPU machine‑code buffer (`cpu` command) |
| `0x310000` | tasm JIT code buffer (`acode`) |
| `0x318000` | tasm string pool |
| `0x320000–0x330000` | AHCI command lists / FIS / command table / data buffer |
| `0x340000–0x360000` | IFS directory / block / superblock scratch |
| `0x400000` | VGA scrollback text (`0x40A000` attributes) |
| `0x500000` | General file‑read scratch |
| `0x580000` | Command history |
| `0x590000` | Clipboard |
| `0x600000` | `ted` editor buffer |
| `0x700000` | IFS1→IFS2 conversion staging |
| `0x800000+` | Per‑task source storage (4 tasks) |

No `malloc`, no paging beyond the identity‑map used during boot, and no dynamic page‑table updates after `kmain` starts.

### 46.3 Core subsystems (high‑level)

| Subsystem | Implementation detail | Key files |
|-----------|----------------------|-----------|
| **Boot** | 16‑bit MBR → 32‑bit trampoline → 64‑bit entry; no external bootloader. | `boot/mbr.S`, `boot/entry.S` |
| **Kernel** | Single `kmain` C function; freestanding compilation; no libc. | `boot/kernel.c` |
| **Scheduler** | Cooperative, 4 task slots; no timer interrupt; yields via `sleep`, I/O, or explicit `hault`. | `boot/kernel.c` (task list) |
| **Storage** | AHCI SATA driver (`boot/ahci.c`), IFS2 filesystem (`boot/ifs.c`), whole‑disk model, no partitions. | `boot/ahci.c`, `boot/ifs.c` |
| **Network** | Client‑only TCP/IP stack, RTL8139 NIC, polled rings, DHCP+DNS fallback, `clank` web fetch. | `boot/net.c` |
| **Media** | VGA text, PNG decoder, `infhose` video/audio, wireframe 3‑D renderer (`draw`). | `boot/house.c`, `boot/png.c` |
| **Input** | PS/2/UART keyboard polling, mouse polling, serial console. | `boot/bones.S`, `boot/mouse.c` |
| **Assembler / JIT** | `tasm` inside the shell; JIT code buffer at `0x310000`; compiled TPL constructs run at native speed. | `boot/kernel.c` |
| **Shell / TPL** | Interpreted language with two modes (interpreted vs JIT‑compiled). | `boot/kernel.c` |

### 46.4 Privilege model

- **No rings.** After the initial `call kmain`, all code (kernel, shell, TPL programs, tasm snippets) runs at the same privilege level. There is no ring‑3 / ring‑0 split, no IDT, no `syscall`/`sysenter`, and no trap gates.
- **Only privilege transition** is the single `call kmain` from the entry trampoline. After that the CPU is effectively in “supervisor” mode for the whole session.

### 46.5 I/O model – polled, not interrupt‑driven

- **Keyboard / mouse:** busy‑poll PS/2 status registers (`0x64`/`0x60`) and UART `0x3F8+5`.
- **Scheduler:** `sched_hit()` called from busy‑wait loops (`sleep_ms`, `getc`, `os_wait`), not from a timer IRQ.
- **Disk (AHCI):** driver polls CI/TFD/IS status registers; no interrupt handlers.
- **Network:** RX/TX rings are polled; the NIC never raises an IRQ.

### 46.6 What the system is **not**

- No multi‑user security, no user namespaces, no permission bits.
- No preemptive multitasking, no timer‑driven preemption.
- No virtual memory, no `malloc`, no `mmap`.
- No server networking (no `listen`/`accept`/`bind`).
- No GPU driver, no 3‑D rasterisation, no texture sampling.
- No sound recording, only playback of short PCM streams.

### 46.7 Comparison with a traditional OS (quick table)

| Feature | Linux / Windows / BSD | infinit OS |
|---------|----------------------|------------|
| Boot loader | GRUB, UEFI, bootmgr | BIOS → MBR → 16/32/64‑bit trampoline |
| Privilege | Ring 0 kernel, ring 3 user | One privilege level after `kmain` |
| System calls | `syscall`/`sysenter`, dozens of numbers | None (only `call kmain`) |
| Interrupts | IDT, IRQ handlers for devices | Polled I/O, no IDT |
| Scheduling | Preemptive, timer‑driven | Cooperative, 4 slots, no timer |
| Memory | Virtual memory, per‑process page tables, `malloc` | Fixed physical map, identity‑mapped 4 GiB, no `malloc` |
| Filesystem | VFS, ext4/XFS/NTFS, mount table | IFS2 custom format, whole‑disk, no VFS |
| Shell | External (bash, zsh, PowerShell) | TPL built into kernel |
| Assembler | External (gas, nasm, masm) | `tasm` built‑in, JIT |
| Networking | Full TCP/IP stack, servers, `listen`/`accept` | Client‑only, no `listen`/`accept` |
| Isolation | Users, namespaces, containers | None – user has full hardware access |
| 3‑D | GPU drivers, OpenGL/Vulkan | Wireframe software renderer, no textures |
| Sound | ALSA, PulseAudio, etc. | AC97 playback only, short PCM buffers |

--- 

# Low‑End Administration and Engineering (Chapter 52)

## Chapter 52. Low‑End Administration and Engineering

This chapter is written for administrators or engineers who must run infinit OS on constrained hardware (old laptops, thin clients, embedded PCs) and wish to understand what the system can do, how to configure it, and which workloads are safe.

### 52.1 Typical low‑end configuration

| Component | Minimum recommended | Reason |
|-----------|---------------------|--------|
| CPU | 1 GHz single‑core (or 2 core) | All code is single‑threaded; polling dominates |
| RAM | 512 MiB – 2 GiB | Fixed kernel footprint < 200 MiB; leaves room for TPL programs |
| Disk | 8 MiB boot + 32 MiB data (IFS2) | Small IFS2 volumes fit easily; larger data disks possible |
| NIC | RTL8139‑class PCI or USB‑to‑Ethernet adapter | Supported out‑of‑the‑box; no special driver |
| VGA | Standard VGA (640×480) | Framebuffer at `0x400000`; sufficient for text and wireframe 3‑D |

### 52.2 Boot‑time checks

- `drives` will list detected disks; if none are present, the system falls back to a blank IFS2 format on the first boot disk.
- `link` will attempt DHCP; if no DHCP server is reachable, the fallback `10.2.0.15/255.255.255.0` is used.
- The system prints a banner with the amount of free sectors; verify that the expected disk size matches.

### 52.3 Network on low‑end hardware

- **One connection at a time.** Because the stack is client‑only and uses a single `tcp_on` flag, concurrent outbound transfers will serialize; do not attempt multiple `clank` sessions simultaneously.
- **Body‑buffer ceiling.** `clank` stores the fetched page body at `0x03410000` (48 000 bytes). On a slow CPU the transfer may take several seconds; do not expect gigabit speeds.
- **DHCP fallback.** If DHCP fails, the static IP `10.2.0.15` is assigned; ensure the local gateway is reachable at `10.2.0.2` and DNS at `10.2.0.3`.

### 52.4 2‑D workloads

- `cls`/`clear` instantly fill the 80×25 text screen.
- `png <file>` is the heaviest operation; keep PNGs ≤ 256×256 on a 1 GHz machine to avoid several‑second pauses.
- `draw` (wireframe cube) is cheap; even a 1 GHz CPU can sustain ~25 fps.

### 52.5 3‑D workloads

- The sole 3‑D capability is the wireframe cube renderer (`draw`). It draws 12 edges and 8 vertices; this is trivial for any CPU.
- Do not expect filled‑triangle shading, texture mapping, or orthographic cameras—those features are absent.
- If you need any of those, the OS would need a kernel change (see Chapter 51.8).

### 52.6 Sound on low‑end hardware

- AC97 codec outputs 16‑bit stereo at 48 kHz.
- The internal buffer holds 4 096 frames (~85 ms). A very slow CPU may under‑run the buffer; keep PCM files short (< 1 second) and avoid other CPU‑intensive work during playback.

### 52.7 Administration tasks suitable for low‑end hardware

| Task | Feasibility on low‑end | Comments |
|------|------------------------|----------|
| `drives`, `dir`, `put`, `del`, `ren`, `copy`, `stat`, `space` | Yes | Simple file operations, no heavy I/O |
| `link on/off`, `link ping`, `clank` a single page | Yes | One at a time; respect the 48 KB body buffer |
| `task run`, `tasks`, `hault`, `solo on/off` | Yes | Cooperative multitasking works fine |
| `template` sandbox on/off | Yes | No performance impact |
| Rebuilding the kernel (`./make`) | **No** (or very slow) | Compilation is CPU‑intensive; use a more powerful machine for kernel edits |
| Adding new C drivers | **No** (requires recompile) | Same as above |
| Writing TPL scripts | Yes | Scripts are interpreted, minimal CPU |
| Importing 3‑D geometry (v/f lines) and running `draw` | Yes | Only wireframe, no textures |
| Playing short PCM sounds | Yes | Keep under 1 second |

### 52.8 What to avoid on low‑end hardware

- Running multiple `clank` fetches in parallel.
- Loading 1024×1024 PNGs.
- Attempting to run kernel‑level code (`./make`, driver additions) on the same machine.
- Expecting server‑type networking (no `listen`/`accept`).
- Long‑duration audio playback without ensuring the CPU can refill the 4 KB buffer.

### 52.9 Quick checklist for a low‑end deployment

1. Verify `drives` shows the expected boot and data disks.  
2. Run `link on`; confirm IP via `link`.  
3. Test a single `clank http://example.com`; note the time to first byte.  
4. Run `draw`; ensure ~25 fps.  
5. Play a short `.hose` or `.pcm` sample with `infhose`/`play`.  
6. Keep PNGs ≤ 256×256 if you need images.  
7. If you need to add a driver or rebuild the kernel, move those steps to a more capable host and copy the resulting images.

--- 

# Importing a 3‑D model with textures (expanded note)

The manual already contains a concise section (Chapter 51.8) that explains the limits of `draw` regarding textures. For completeness, the following expanded note can be placed right after that section:

> **Expanded note – texture‑aware workflow (host‑side only)**  
> 1. **Convert the glTF model on the host** using `gltftex.py`. The script extracts the first mesh’s vertex/face data into `model.model` (v/f lines) and the first texture image into `model.png`.  
> 2. **Copy the two files** into the infinit data disk (or paste with `ted`).  
> 3. **Run `draw model.model`** to see a wireframe representation of the geometry.  
> 4. **View the texture separately** with `png model.png` or `infhose model.hose`.  
> 5. **No UV mapping** is performed; the texture appears as a 2‑D image overlaid outside the 3‑D view.  
> 6. **To achieve true textured 3‑D**, a kernel modification would be required (see Chapter 51.8, items 1‑5): a `vt` parser, a PNG texture loader, a triangle rasteriser with UV interpolation, a texture sampler, and a depth buffer. Until such code exists, `draw` + `png` remain independent.

--- 

*End of manual — infinit OS 0.0001*