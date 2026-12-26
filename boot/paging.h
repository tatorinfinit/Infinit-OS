/* Identity-map size and page-table arena.
   User sets map size in BYTES (build: INF_PAGE_BYTES, run: `pages bytes N`).
   Tables live above the stack so growing the map cannot crush kernel/stack. */
#ifndef INFINIT_PAGING_H
#define INFINIT_PAGING_H

/* 2 MiB large pages (PS bit). */
#define PAGE_2M (0x200000ULL)

/*
 * Stack at 0x200000 grows down. AHCI DMA rings live at 0x320000+.
 * Keep the table arena well clear of both (and of IFS/fmath higher up).
 */
#ifndef PAGE_TABLE_BASE
#define PAGE_TABLE_BASE 0x01000000ULL /* 16 MiB */
#endif

/* Max bytes reserved for PML4/PDPT/PD pages (does not steal from IFS/fmath). */
#ifndef PAGE_TABLE_ARENA
#define PAGE_TABLE_ARENA (16ULL * 1024ULL * 1024ULL) /* → ends at 32 MiB */
#endif

/* Default identity map: 4 GiB (covers typical AHCI MMIO below 4G). */
#ifndef PAGE_MAP_BYTES
#define PAGE_MAP_BYTES (4ULL * 1024ULL * 1024ULL * 1024ULL)
#endif

/* Minimum: 4 GiB so AHCI/PCI MMIO below 4G stays mapped. */
#define PAGE_MAP_BYTES_MIN (4ULL * 1024ULL * 1024ULL * 1024ULL)

/* Ceiling per slot (arena is double-buffered): each 4 KiB PD covers 1 GiB. */
#define PAGE_MAP_BYTES_MAX \
    (((PAGE_TABLE_ARENA / 2ULL / 4096ULL) - 2ULL) * (512ULL * PAGE_2M))

#endif
