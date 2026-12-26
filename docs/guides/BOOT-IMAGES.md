# Boot the two disks

The ISO is one disc with everything inside it. These two files are that same system split apart, for a person who wants the boot disk and the file disk on their own.

| File | What it is | Size |
| --- | --- | --- |
| [infinit-os-0.0003.img](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003.img) | Boot disk. The kernel. 991 sectors. | 8,388,608 bytes |
| [infinit-os-0.0003-data.img](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003-data.img) | IFS2 file disk. Accounts, scripts, desktop, manuals. | 67,108,864 bytes |

SHA256 of the boot disk: `61f0f9710d675510576b8a73264a5aa6916ae630c04c16bb2b7530d2b41bbe7a`

SHA256 of the data disk: `3b49302ed9099382371e04c539a732b1ef738dcd68f94fb8077c5d464ac9ee4a`

The ISO, the zip, and these two disks are listed together in [SHA256SUMS](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/SHA256SUMS). How to check them is [CHECKSUMS.md](CHECKSUMS.md). The zip hash is the zip, not the ISO inside it.

Login is `root` / `root`. The prompt is `>`.

Keep the names beside each other. The launcher looks for `infinit-os-0.0003-data.img` next to `infinit-os-0.0003.img`.

## What each disk does

The boot disk starts the machine. It does not hold your files. The data disk is the filesystem. Scripts, HomeDesk, mail, and `/docs` are on the data disk. Use both. A machine that has only the boot disk reaches the shell and then has no seeded files.

The ISO already contains both, plus the El Torito floppy used when a DVD boots. You do not need a third download for that floppy.

Burn the ISO for a DVD. Do not write the ISO to a USB stick with `dd`.

## QEMU, from the source tree

Put both files in `dist/builds/0.0003/` under those names, or pass the boot disk on the command line. The data disk must sit next to it with `-data` in the name.

```
./infinit
./infinit /path/infinit-os-0.0003.img
```

`./infinit` boots the boot disk (order `c`) and attaches the data disk. `./infinit iso-boot` boots the ISO instead. Click the window so the keyboard reaches the guest.

## QEMU, with the two files only

Both disks go on an AHCI bus. The boot disk is port 0. The data disk is port 1. The guest reads IFS2 from that second port.

```
qemu-system-x86_64 \
  -cpu qemu64,+lm,+pae,+nx,+sse2 \
  -machine pc -smp 2 -m 2048 \
  -vga std \
  -device ahci,id=ahci \
  -drive if=none,id=boot,file=infinit-os-0.0003.img,format=raw \
  -device ide-hd,drive=boot,bus=ahci.0 \
  -drive if=none,id=data,file=infinit-os-0.0003-data.img,format=raw \
  -device ide-hd,drive=data,bus=ahci.1 \
  -boot order=c \
  -device piix3-usb-uhci,id=uhci \
  -device usb-mouse,bus=uhci.0 \
  -netdev user,id=net0 \
  -device rtl8139,netdev=net0 \
  -soundhw ac97 \
  -name "infinit OS 0.0003"
```

What you should see: the banner `infinit OS` / `0.0003`, the line `ready`, then `user:`. Type `root`, then `root`. `ruby` prints `os  infinit OS 0.0003`.

If the window never takes keys, click it. If the screen stays at the firmware, the boot disk is not on AHCI port 0, or `-boot order=c` is missing. A plain `-hda` IDE disk is the wrong bus.

`INF_MEM` on the launcher is 2048 MiB. That is the `-m 2048` above. The desktop wallpaper needs that room.

## USB

Write the boot disk to the stick. The stick becomes the boot disk.

```
./write-usb /dev/sdX
```

That command asks you to type `YES`. It refuses `/dev/sda`. It writes `infinit-os-0.0003.img` only.

The data disk is still a second drive. On a real machine, put `infinit-os-0.0003-data.img` on a second SATA disk and leave the USB stick as the boot device. The kernel looks for IFS2 on the AHCI disks after it starts. The stick alone boots the kernel. The second disk is the files.

Do not write the data image over the boot stick. Do not write the ISO to the stick.

## After you are in

```
dir
ruby
homedesk
```

`dir` lists the data disk. `/docs/USER-MANUAL.md` is the manual on that disk. `homedesk` opens the desktop. Esc returns to `>`.

The walkthrough from login onward is [Walkthroughs](https://github.com/tatorinfinit/Infinit-OS/wiki/Walkthroughs). Every command is [Commands](https://github.com/tatorinfinit/Infinit-OS/wiki/Commands).
