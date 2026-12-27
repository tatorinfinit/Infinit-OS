# infinit OS
Turn a PC on and start typing.
The shell speaks TPL. tasm is right there when you want the processor.
One disc is the whole machine. Boot 0.0003 Longview and log in as root / root.
The shell keeps long lines, long scripts, and as many variables as its memory allows.

Download the release, check the SHA256 sums, then boot. Login is `root` / `root`.

## Download

The release is the machine. This page is the map for those files.

| File | Bytes | What it is |
| --- | --- | --- |
| [infinit-os-0.0003.iso](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003.iso) | 79591424 | Boot this. It is the full OS. Longview. |
| [infinitos.zip](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinitos.zip) | 79591992 | That ISO plus a short `README.txt`, stored uncompressed. |
| [infinit-os-0.0003.img](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003.img) | 8388608 | Boot disk. Use it with the data disk. |
| [infinit-os-0.0003-data.img](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003-data.img) | 67108864 | File disk. IFS2. |
| [SHA256SUMS](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/SHA256SUMS) | | The four hashes, in `sha256sum -c` form. |

The same sums are in [`docs/SHA256SUMS`](docs/SHA256SUMS). How to check them is [`docs/guides/CHECKSUMS.md`](docs/guides/CHECKSUMS.md).

```
sha256sum -c SHA256SUMS
```

Each line should end in `OK`. Check the zip before you unzip it. After you unzip, check the ISO with the ISO line. The zip hash is not the ISO hash.

## Boot

Login is `root` / `root`. Click the QEMU window so the keyboard reaches the guest.

| How | What you start |
| --- | --- |
| DVD | Burn `infinit-os-0.0003.iso` and select it in the firmware menu. |
| QEMU, the two disks | The command is in [`docs/guides/BOOT-IMAGES.md`](docs/guides/BOOT-IMAGES.md). |
| QEMU, the ISO | `./infinit iso-boot` from this tree, after `./make` has written an ISO. For the release ISO, boot that file as a CD. |
| USB | Do not `dd` the ISO onto a stick. `./write-usb /dev/sdX` writes only the boot image. It asks you to type `YES` and it refuses `/dev/sda`. The data disk is a second SATA disk, not the stick. |

The boot disk alone reaches a shell and has no seeded files. The data disk is the files. The ISO already holds both.

## After you are in

The prompt is `>`. The manuals on the release disc are at `/docs`. The same text is [`docs/USER-MANUAL.md`](docs/USER-MANUAL.md) and the [wiki](https://github.com/tatorinfinit/Infinit-OS/wiki).

Sharing a file with one person, or as a named pool, is [`docs/guides/MARTS.md`](docs/guides/MARTS.md). The shell reads the network during `marts list`, `repo search`, and `repo get`, and once after each command. It does not listen while the prompt is idle.

The checksum page and the mart page are in this repository and on the wiki. They were not added to the 2026-12-26 00:59 disc.

## This repository

The download above is the OS. This tree is the source that builds a kernel.

`boot/` is what `./make` compiles. `./make` needs `cc`, `as`, `ld`, `objcopy`, and `dd`. Python 3 runs `tools/host/write_iso.py` to write the ISO. The script writes `dist/builds/0.0003/infinit-os-0.0003.img`. If the data image is missing, it creates 64 MiB of zeros. That blank disk is not the release data disk, and this tree does not rebuild the seeded files that are already on the release.

```
./make
./infinit
```

`./infinit` boots the image `./make` just wrote. `./infinit iso-boot` boots the ISO. `./infinit-build` is not in this tree.

The license is [`LICENSE`](LICENSE).

## Install from the system you are using

The installer runs while Windows or Linux is booted. It asks where the files come from and where they go. The system you are using is not erased. A USB stick is the usual disk. Nothing is written until you type `YES`.

The programs are on the release [host-installer](https://github.com/tatorinfinit/Infinit-OS/releases/tag/host-installer): `infinit-os-install.exe` and `infinit-os-install.AppImage`. The source is [`tools/host/infinit-install`](tools/host/infinit-install).

infinitmart installs into a folder you name. You choose GitHub, an address, or a folder already on the computer. No disk is changed for that.
