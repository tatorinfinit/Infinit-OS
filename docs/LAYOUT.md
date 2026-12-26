# infinit-os directory layout

## Root (entry points only)

| Path | Role |
|------|------|
| `make` | Distribution-ready build (kernel + reseed + ISO) into `dist/builds/<VERSION>/` |
| `infinit-build` | Build suite CLI + `gui` — custom names, every feature, full ISO |
| `infinit-gui` | GTK runner (ISO + optional data) |
| `infinit` | QEMU launcher (finds tree via `boot/` + `make`) |
| `run-qemu` | Calls `./infinit` |
| `build-os` | Wrapper → `tools/host/build-os` |
| `suite/` | `manifest.json` + suite README |
| `LICENSE` / `VERSION` / `README.md` | Project metadata |
| `USER-MANUAL.md` | Symlink → `docs/USER-MANUAL.md` |
| `latest-build` | Symlink → `dist/latest` (newest build folder) |
| `demos` / `custom` / `scripts` | Symlinks → matching folders under `guest/` |

## `boot/` — guest kernel (do not relocate)

All freestanding OS sources. Linked by `./make`.

## `guest/` — content seeded into the guest

| Path | Role |
|------|------|
| `demos/` | Optional examples (off in default dist seed) |
| `custom/` | Drop your own files → guest path `/custom` |
| `scripts/` | Starter scripts on every build (`whatsnew.tpl`, …) |

## `docs/` — documentation

| Path | Role |
|------|------|
| `LEARN.md` | Fast learning path (start here as a beginner) |
| `WHAT-IS-NEW-0.0003.md` | Comprehensive 0.0003 what's new |
| `USER-MANUAL.md` | Canonical complete manual |
| `LAYOUT.md` | This folder map |
| `CLANK-MANUAL.md` / `.txt` | Clank / proxy + easy download |
| `BUILD-ISO.md` | Custom ISO / seed guide |
| `books/BIG-BOOK-OF-INFINIT-OS.md` | Narrative book |
| `guides/` | Extra guides (boot, build, ted, overview, InfinitMail) |
| `guides/BOOT-GUIDE.md` | QEMU / DVD / USB boot; early-boot and login keyboard notes |
| `guides/INFINITMAIL.md` | InfinitMail: what it is for, how to use it, how it works |
| `guides/REMOTE.md` | InfinitLink: easy TCP/serial remote from Linux/Windows |
| `guides/HARDWARE.md` | CPUs / boards to build or sell with infinit OS (no Windows license) |
| `guides/TECHNICAL-BREAKDOWN-0.0003.md` | Full technical / compatibility-layer breakdown (boot, IFS2, memory, UDP, shell) |

## `dist/` — build outputs

**Newest kernel build right now: `0.0003`.** Open `dist/CURRENT` or `dist/builds/NEWEST`.

| Path | Role |
|------|------|
| `CURRENT` | Plain-text pointer to the newest kernel build (includes built date/time) |
| `builds/NEWEST` | Version number only (`0.0003`) |
| `builds/0.0003/` | **NEWEST** — current kernel + images (`BUILT`, `STAMP.json`) |
| `builds/0.0001/` | Archived older images |
| `builds/0.0002/` | Reserved for 0.0002 |
| `builds/stamps/` | Every build archived by **day / hour / visual clock name** |
| `builds/stamps/LATEST` | Path + time of the newest stamp |
| `builds/stamps/current` | Symlink → newest stamp folder |
| `latest` | Symlink → `builds/0.0003` |
| `images/` | Convenience symlinks to the newest build |
| `images/current` | Same as `latest` |
| `stage/` | Staged folders for ISO (from manifest) |

### Build stamps (date + time)

Each `./make` or `infinit-build` run writes a stamp under:

`dist/builds/stamps/YYYY-MM-DD/<hour>/<visual-time>-<name>/`

Example: `dist/builds/stamps/2026-12-16/2pm/2-30pm-22s-0.0003/`

- **Day folder:** `2026-12-16`
- **Hour folder:** `2pm` (12-hour am/pm)
- **Stamp folder:** `2-30pm-22s-0.0003` (time of day, minute, second, build name)
- Inside: `BUILT`, `STAMP.json`, and copies of `.img` / `-data.img` / `.iso`

Full release ISO (`infinit-build iso`) embeds **`DATA.IMG`** (seeded IFS2) so you can boot with only the `.iso`. See [`BUILD-ISO.md`](BUILD-ISO.md).

## `tools/`

| Path | Role |
|------|------|
| `tools/host/` | `page`, `write_iso.py`, `iso_bundle.py`. `suite_core.py` is the build-suite entry and is **not in this tree**; use `./make`. |
| `host/templates/` | Sample `.tpl` helpers for glTF/OBJ import/view |
| `assets/` | Sample `cube.model` / `cube.png` for host viewers |
| `devtools/` | Optional toolchains (`osdevtoolsforlinux`) |

## `extras/`

| Path | Role |
|------|------|
| `ai/` | Experimental guest AI scripts |
| `gcs/` | Global Chat Suite templates |

## `media/`

Host-side media (showcase video, etc.). Not seeded into the guest.

## `archive/`

Legacy copies (`build-snapshot`, `manuals-legacy`). Not required to build or run.
