# Infinit OS — document map

**Version:** 0.0003

| Document | Contents |
|----------|----------|
| [`WHAT-IS-NEW-0.0003.md`](WHAT-IS-NEW-0.0003.md) | Comprehensive 0.0003 what's new |
| [`USER-MANUAL.md`](USER-MANUAL.md) | System reference (shell, storage, mail, build, internals) |
| [`guides/BOOT-GUIDE.md`](guides/BOOT-GUIDE.md) | QEMU + bare-metal boot, early-boot/keyboard notes |
| [`guides/NETWORKING.md`](guides/NETWORKING.md) | `link`, UDP hosts, repos, marts, ports |
| [`guides/HOMEDESK.md`](guides/HOMEDESK.md) | Desktop, compositor, Res/Wall, F9, ted/shell |
| [`guides/TPL-TASM.md`](guides/TPL-TASM.md) | TPL language + tasm JIT |
| [`guides/INFINITMAIL.md`](guides/INFINITMAIL.md) | Mail protocol and commands |
| [`guides/REMOTE.md`](guides/REMOTE.md) | InfinitLink from the host |
| [`CLANK-MANUAL.md`](CLANK-MANUAL.md) | HTTP/clank client + easy download |
| [`LAYOUT.md`](LAYOUT.md) | Repository tree |
| [`BUILD-ISO.md`](BUILD-ISO.md) | Seed and ISO |

Build and run (distribution-ready by default):

```
./make
./infinit
```

Login: `root` / `root` (click the QEMU window so keys go to the guest). Inside the guest: `run scripts/whatsnew.tpl`.
