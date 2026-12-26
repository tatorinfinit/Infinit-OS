# Infinit OS 0.0003 — how this tree is built

The release is made from the repo root. There is no separate `build_os.py` step and no isolinux image.

From the repo root:

```bash
./make
```

That writes:

| File | Role |
|------|------|
| `dist/builds/0.0003/infinit-os-0.0003.img` | Boot disk. USB uses this file. |
| `dist/builds/0.0003/infinit-os-0.0003-data.img` | IFS2 data disk |
| `dist/builds/0.0003/infinit-os-0.0003.iso` | El Torito DVD. This is the file to distribute. |
| `dist/CURRENT` | Stamp and paths for that build |

`INF_NO_RESEED=1 ./make` rebuilds the kernel and the ISO and leaves the data disk as it is.

`./infinit-build` is a wrapper around `tools/host/suite_core.py`. That file is not in this tree, so do not use `infinit-build` here.

Boot the result with `./infinit` (hard disk) or `./infinit iso-boot` (the DVD path). Login is `root` / `root`.

Full steps: `docs/BUILD-ISO.md` and `docs/guides/BOOT-GUIDE.md`.
