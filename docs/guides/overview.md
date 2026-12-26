# Infinit OS 0.0003 — Overview

This is a from-scratch 64-bit operating system booted via BIOS/MBR.

**Version.** OS banner: `infinit OS 0.0003`. ISO title: `infinitos0.0003`. Shell help identifies the language as `tpl 0.0003`. See `VERSION` in the repo root.

**Boot chain**
```
BIOS → MBR → 16-bit real → 32-bit protected → 64-bit long mode → kmain
```

Kernel C, headers, and x86-64 assembly live in `boot/`.

**Shell**
- TPL (Template Language) prompt `>`
- About 100 dispatch names plus aliases (see `USER-MANUAL.md` Appendix A)
- Connectors: `and` / `also` / `plus` / `but` / `yet` / `however` / `although` / `after` / `before` / `or` / `else` / `otherwise` / `nor`
- Print with `eko` / `echo` / `say` (supports `$var`); write files with `put` / `write`

**Assembler — tasm**
- JIT at `0x310000`, string table at `0x318000`
- Instructions: `mov`, `add`, `cmp`, `je` / `jne` / `jmp`, `inc` / `dec`, `sleep`, `halt`, `eko`, `prn`, `set`, `until` / `loop`
- No memory operands, no multiply/divide, no port I/O instructions from tasm

**Filesystem — IFS2**
- Superblock, 64-byte directory entries, 24-slot free map, 512-byte sectors
- Commands: `open`, `put`, `write`, `ted`, `copy`, `paste`, `move`, `del`, `ren`, `mkdir`, `dir` / `ls`, `stat`, `space`, `alloc`
- Path component `..` works; there are no on-disk `.` / `..` entries

**Devices**
- NIC: RTL8139 (PCI, client-only TCP; no bind/listen/accept)
- AHCI SATA disk
- Bochs DISPI framebuffer: default 640×480, runtime modes 80×50…7680×4320 (any aspect); optional virtual canvas with bilinear scale
- AC97 playback (no recording)
- No interrupts; polled I/O only

**Accounts**
- Factory login is `root` / `root` only. `./make` does not create `infinit` or `tator`.
- `user add NAME` creates another account. Prompts are `user:` and `pass:`.

**Included in this tree**
- `boot/` — kernel and drivers
- `guest/scripts`, `guest/custom`, `guest/demos`, `guest/root` (factory wallpaper `infinit.png`)
- Docs: `docs/USER-MANUAL.md`, `docs/CLANK-MANUAL.md`, `docs/guides/`

**Build**
- Host toolchain required: `cc`, `as`, `ld`, `objcopy`, `dd`, and `genisoimage` or `mkisofs`
- `./make` writes `dist/builds/0.0003/infinit-os-0.0003.img` (8 MiB), `infinit-os-0.0003-data.img` (64 MiB), and `infinit-os-0.0003.iso`
- Run with `./infinit` (window / `full` / `INF_SERIAL=1`) or `./infinit iso-boot`

---

*Full reference: `docs/USER-MANUAL.md`. Language detail also in `docs/CLANK-MANUAL.md`.*
