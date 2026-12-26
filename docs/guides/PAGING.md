# Page tables / identity map (bytes)

The guest identity-maps physical memory with **2 MiB pages**. You set the covered size in **bytes**. Page-table pages live in a fixed arena **above the stack**, so growing the map cannot crush the kernel or stack.

## Layout (safe)

| Region | Address | Notes |
|--------|---------|--------|
| Kernel | `0x8000` … `_end` | Code + data + BSS |
| Stack | `0x200000` down | Grows toward kernel |
| **Page-table arena** | `0x01000000` … +16 MiB | Double-buffered PML4/PDPT/PDs (above stack, below AHCI) |

## Build-time

```bash
INF_PAGE_BYTES=4294967296 ./make          # 4 GiB (default)
INF_PAGE_BYTES=8589934592 ./make          # 8 GiB
INF_PAGE_BYTES=17179869184 ./make         # 16 GiB
```

Size is rounded up to a multiple of 2 MiB. The arena caps how large a map you can build (default arena 16 MiB of table pages ⇒ many TiB of 2 MiB mappings in theory; practical cap is RAM / MMIO need).

## Runtime

```text
pages                 # status
pages status
pages 8g              # 8 GiB
pages 512m
pages 65536k
pages bytes 4294967296
```

Rebuilds tables in the arena and reloads `CR3`. Does **not** move the stack, kernel, IFS, or fmath arenas.

## Notes

- Default **4 GiB** covers typical AHCI MMIO below 4G.
- Minimum **16 MiB**.
- QEMU `-m` should be large enough for the map you choose if you need that RAM present.
