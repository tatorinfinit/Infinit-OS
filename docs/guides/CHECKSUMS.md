# Check the download

Every file on the 0.0003 Longview release has a SHA256 sum. The list is [SHA256SUMS](https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/SHA256SUMS). The same lines are in this tree as `docs/SHA256SUMS`. The sums are taken after the disc is written.

| File | Bytes | SHA256 |
| --- | --- | --- |
| `infinit-os-0.0003.iso` | 79591424 | `93ddeac503eb6b3759163171c38db3a6564a94e121b22035181e3ad1e94cab94` |
| `infinitos.zip` | 79591992 | `f1108fb4461824ff710951df2838594fed235ced28d57feb75138f8d5ca118d1` |
| `infinit-os-0.0003.img` | 8388608 | `f8f7c7ece874ee66ad3f94f0405b347d7b6ed62ddc3ee654b817fe0e02a33db6` |
| `infinit-os-0.0003-data.img` | 67108864 | `484c6d8b17f396ace03154daba0968db411ada3c0ea5d267fa3bd7e5496bce4d` |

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
