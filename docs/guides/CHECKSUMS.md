# Check the download

Every file on the 0.0003 release has a SHA256 sum. The list is [SHA256SUMS](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/SHA256SUMS). The same lines are in this tree as `docs/SHA256SUMS`.

| File | Bytes | SHA256 |
| --- | --- | --- |
| `infinit-os-0.0003.iso` | 79517696 | `cf85d811bc795a52eab8ac561e186336a3be7efe6db161a020b1285723f5d7a6` |
| `infinitos.zip` | 79518460 | `b11aba518e7c059d1d1ec56868fdb6d565f001c73185696d7c15c1c44b5616a7` |
| `infinit-os-0.0003.img` | 8388608 | `61f0f9710d675510576b8a73264a5aa6916ae630c04c16bb2b7530d2b41bbe7a` |
| `infinit-os-0.0003-data.img` | 67108864 | `3b49302ed9099382371e04c539a732b1ef738dcd68f94fb8077c5d464ac9ee4a` |

Check them on the computer that downloaded them, before you boot. These sums are not computed inside infinit OS. The guest has no SHA256 command.

```
sha256sum -c SHA256SUMS
```

Each line should end in `OK`. One file at a time:

```
sha256sum infinit-os-0.0003.iso
sha256sum infinit-os-0.0003.img
sha256sum infinit-os-0.0003-data.img
sha256sum infinitos.zip
```

The printed hash must match the table. A mismatch means the file changed on the way. Download it again.

`infinitos.zip` is the ISO plus a short `README.txt`, stored uncompressed. Its hash is the hash of the zip, not of the ISO inside it. After you unzip, check the ISO with the ISO line.

The boot disk and the data disk are a pair. [Boot the two disks](BOOT-IMAGES.md) is how to start them. The ISO is the one disc that already holds both.

## After a mart download

A file you get with `repo get` is not hashed. The command prints `saved users/<you>/repo/download/NAME N bytes whole`, or `bytes chunked` when the file is larger than 1100 bytes. `stat` that same path prints `N bytes`.

The publisher's `users/<you>/repo/public/manifest` is text. Each `repo publish` appends one line, `name size`. It does not replace an older line for that name. `repo unpublish` deletes the file and leaves the line. The size `repo get` prints is the size of the file the host read from `public/`, not a hash of it.

The SHA256 list above is only for the four release files on the computer that downloaded them.
