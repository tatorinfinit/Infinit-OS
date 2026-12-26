/* Runtime identity-map rebuild. Tables only in PAGE_TABLE_BASE arena —
   never moves the stack or kernel image. No libc. */
#include "paging.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

void eko(const char *s);
void prints(const char *s);
void putc(char c);
void mem_set(void *d, u64 v, u64 n);

static u64 page_map_bytes = PAGE_MAP_BYTES;
static u64 page_cr3 = PAGE_TABLE_BASE; /* active root (A or B slot) */

static void put_u64(u64 v) {
    char b[24];
    int n = 0, i;
    if (!v) {
        putc('0');
        return;
    }
    while (v && n < 24) {
        b[n++] = (char)('0' + (v % 10));
        v /= 10;
    }
    for (i = n - 1; i >= 0; i--) putc(b[i]);
}

u64 page_map_get_bytes(void) { return page_map_bytes; }
u64 page_table_base(void) { return PAGE_TABLE_BASE; }
u64 page_table_arena(void) { return PAGE_TABLE_ARENA; }

/* Rebuild identity map covering [0, bytes). bytes rounded up to 2 MiB.
   Builds into the inactive half of the arena, then switches CR3 — never
   mutates the live tables (that would fault). */
int page_map_set_bytes(u64 bytes) {
    u64 npages, npd, i, j, phys, slot, max_pd, need;
    u64 *pml4, *pdpt, *pd;

    if (bytes < PAGE_MAP_BYTES_MIN) bytes = PAGE_MAP_BYTES_MIN;
    if (bytes > PAGE_MAP_BYTES_MAX) bytes = PAGE_MAP_BYTES_MAX;
    bytes = (bytes + PAGE_2M - 1) & ~(PAGE_2M - 1);

    npages = bytes / PAGE_2M;
    npd = (npages + 511) / 512;
    /* Each slot gets half the arena: PML4+PDPT+PDs must fit. */
    max_pd = (PAGE_TABLE_ARENA / 2 / 4096) - 2;
    if (npd > max_pd) {
        npd = max_pd;
        npages = npd * 512;
        bytes = npages * PAGE_2M;
    }
    if (npd < 1) return -1;

    need = (npd + 2) * 4096ULL;
    /* Pick the half that is not currently active. */
    if (page_cr3 == PAGE_TABLE_BASE)
        slot = PAGE_TABLE_BASE + PAGE_TABLE_ARENA / 2;
    else
        slot = PAGE_TABLE_BASE;

    mem_set((void *)slot, 0, need);

    pml4 = (u64 *)slot;
    pdpt = (u64 *)(slot + 0x1000);
    pml4[0] = (slot + 0x1000) | 0x3;

    for (i = 0; i < npd; i++) {
        pd = (u64 *)(slot + 0x2000 + i * 0x1000);
        pdpt[i] = (slot + 0x2000 + i * 0x1000) | 0x3;
        phys = i * 512ULL * PAGE_2M;
        for (j = 0; j < 512; j++) {
            if (i * 512 + j >= npages) break;
            pd[j] = (phys + j * PAGE_2M) | 0x83ULL; /* P+W+PS */
        }
    }

    __asm__ volatile("mov %0, %%cr3" : : "r"(slot) : "memory");
    page_cr3 = slot;
    page_map_bytes = bytes;
    return 0;
}

void page_map_status(void) {
    prints("pages map ");
    put_u64(page_map_bytes);
    prints(" bytes  cr3 ");
    put_u64(page_cr3);
    prints(" arena ");
    put_u64(PAGE_TABLE_BASE);
    prints("+");
    put_u64(PAGE_TABLE_ARENA);
    eko("");
    prints("pages min ");
    put_u64(PAGE_MAP_BYTES_MIN);
    prints("  max ");
    put_u64(PAGE_MAP_BYTES_MAX);
    eko(" (tables double-buffered; stack/kernel untouched)");
}
