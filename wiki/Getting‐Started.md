> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)


# Getting started

Boot the disc. Log in. Type. The machine is ready when you see `>`.

[Walkthroughs](Walkthroughs) stay with you for the first hour, in plain language and then with the real commands.

## 1. Get the OS

Download [infinit-os-0.0003.iso](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003.iso) or unzip [infinitos.zip](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinitos.zip). Both are the same full system, built 2026-12-26 00:59. The kernel is 991 sectors.

## 2. Boot it

| Where | What to do |
| --- | --- |
| QEMU, from the source tree | `./infinit iso-boot` |
| QEMU, ISO only | Boot the ISO as a CD (`-boot order=d`) with the disc attached |
| DVD | Burn the ISO and boot it from the firmware menu |
| Two disks, no ISO | [Boot the two disks](Boot-Images). Boot image on AHCI port 0, data image on port 1 |
| Inside the OS | Manuals are already at `/docs` |

Click the QEMU window so the keyboard goes to infinit OS.

## 3. Log in

```
user: root
pass: root
```

The prompt is `>`. `ruby` prints the version. `help` prints `tpl 0.0003` and a short map.

## 4. Do something

```
eko hello
math 2 + 2
dir
homedesk
ted /docs/USER-MANUAL.md
run scripts/whatsnew.tpl
```

Esc leaves HomeDesk. Arrows and Enter drive the right-click menu, the launcher, and search. In ted, Ctrl+S saves and Ctrl+Q quits.

## 5. Next

- [TPL](TPL) if you want to write a script
- [TASM](TASM) if you want machine code
- [User manual](User-Manual) for every command
