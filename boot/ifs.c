/* IFS2. Light directories on every ATA disk.
   64-bit LBA kept as a high and low half so the
   freestanding kernel never calls a divide helper for addresses.
   Boot disks keep the MBR and the kernel. Their file system
   starts after the kernel. A foreign signature is never wiped.
   No libc. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

void eko(const char *s);
void prints(const char *s);
void putc(char c);
void mem_copy(void *d, const void *s, u64 n);
void mem_set(void *d, u64 v, u64 n);
void u64_div10(u64 v, u64 *q, u64 *r);

int ahci_init(void);
int ahci_count(void);
int ahci_atapi(int port);
int sata_ident(int port);
int sata_read(int port, u32 lba_lo, u32 lba_hi, u32 count, void *buf);
int sata_write(int port, u32 lba_lo, u32 lba_hi, u32 count, const void *buf);
void ahci_model(int port, char *dst);
void ahci_sectors(int port, u32 *lo, u32 *hi);

#define VMAX 16
#define DMAX 16
#define NAME 40
#define FMAX 24
#define CHUNK 16

struct dent {
    char name[NAME];
    u32 lba_lo;
    u32 lba_hi;
    u32 size;
    u16 secs;
    u16 flags;
    u8 pad[8];
};

struct ext {
    u32 lo, hi, n;
};

struct vol {
    int port;
    int boot;
    int kind;
    int mounted;
    u32 base_lo, base_hi;
    u32 total_lo, total_hi;
    u32 root_lo, root_hi, root_secs;
    u32 free_lo, free_hi;
    char model[41];
    struct ext hole[FMAX];
    int nhole;
};

static struct vol vol[VMAX];
static int nvol, cur, ready, depth, mark;
static int format_files; /* 0 = first sector only, 1 = also scan every file */
static struct dent *dents = (struct dent *)0x340000UL;
static u8 *block = (u8 *)0x350000UL;
static u8 *super = (u8 *)0x360000UL;
static u8 *scratch = (u8 *)0x500000UL;
static u32 dlo[DMAX], dhi[DMAX], dsec[DMAX];
static char dnm[DMAX][NAME];
static u32 slo[DMAX], shi[DMAX], ssec[DMAX];
static char snm[DMAX][NAME];
static int sdepth;

static u32 r32(const u8 *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}
static void w32(u8 *p, u32 v) {
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
    p[2] = (u8)(v >> 16);
    p[3] = (u8)(v >> 24);
}
static int streq(const char *a, const char *b) {
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}
static int lba_cmp(u32 alo, u32 ahi, u32 blo, u32 bhi) {
    if (ahi != bhi) return ahi < bhi ? -1 : 1;
    if (alo != blo) return alo < blo ? -1 : 1;
    return 0;
}

static void lba_add(u32 *lo, u32 *hi, u32 n) {
    u32 s = *lo + n;
    if (s < *lo) *hi += 1;
    *lo = s;
}
static void copy_name(char *d, const char *s) {
    int i = 0;
    while (s[i] && i < NAME - 1) {
        d[i] = s[i];
        i++;
    }
    while (i < NAME) d[i++] = 0;
}
static int good_name(const char *s) {
    int n = 0;
    if (!s || !s[0]) return 0;
    if (streq(s, ".") || streq(s, "..")) return 0;
    while (s[n]) {
        if (s[n] == '/' || s[n] == ' ') return 0;
        n++;
        if (n >= NAME) return 0;
    }
    return 1;
}
static int blank(const u8 *p) {
    int i;
    for (i = 0; i < 512; i++)
        if (p[i]) return 0;
    return 1;
}
static int is_ifs2(const u8 *p) {
    return p[0] == 'I' && p[1] == 'F' && p[2] == 'S' && p[3] == '2' && r32(p + 4) == 2;
}
static int is_ifs1(const u8 *p) {
    return p[0] == 'I' && p[1] == 'F' && p[2] == 'S' && p[3] == '1';
}
static int is_tpb(const u8 *p) {
    return p[0x1b0] == 'T' && p[0x1b1] == 'P' && p[0x1b2] == 'B';
}
static void print_num(u64 v) {
    char b[24];
    int n = 0;
    u64 q, r;
    if (!v) {
        putc('0');
        return;
    }
    while (v) {
        u64_div10(v, &q, &r);
        b[n++] = (char)('0' + (char)r);
        v = q;
    }
    while (n--) putc(b[n]);
}
static int cap_of(void) {
    u32 s = dsec[depth];
    if (!s || s > 8) s = 8;
    return (int)s * 8;
}
static int load_dir(void) {
    u32 s = dsec[depth];
    if (!s || s > 8) s = 8;
    dsec[depth] = s;
    mem_set(dents, 0, 4096);
    return sata_read(vol[cur].port, dlo[depth], dhi[depth], s, dents);
}
static int flush_dir(void) {
    u32 s = dsec[depth];
    if (!s || s > 8) s = 8;
    return sata_write(vol[cur].port, dlo[depth], dhi[depth], s, dents);
}
static int flush_super(void) {
    struct vol *x = &vol[cur];
    mem_set(super, 0, 512);
    super[0] = 'I';
    super[1] = 'F';
    super[2] = 'S';
    super[3] = '2';
    w32(super + 4, 2);
    w32(super + 8, x->total_lo);
    w32(super + 12, x->total_hi);
    w32(super + 16, x->root_lo);
    w32(super + 20, x->root_hi);
    w32(super + 24, x->root_secs);
    w32(super + 28, x->free_lo);
    w32(super + 32, x->free_hi);
    w32(super + 36, x->base_lo);
    w32(super + 40, x->base_hi);
    w32(super + 44, (u32)x->nhole);
    {
        int i;
        for (i = 0; i < x->nhole && i < FMAX; i++) {
            w32(super + 48 + i * 12, x->hole[i].lo);
            w32(super + 52 + i * 12, x->hole[i].hi);
            w32(super + 56 + i * 12, x->hole[i].n);
        }
    }
    return sata_write(x->port, x->base_lo, x->base_hi, 1, super);
}
static void load_holes(struct vol *x) {
    u32 n = r32(super + 44);
    int i;
    x->nhole = 0;
    if (n > FMAX) return;
    for (i = 0; i < (int)n; i++) {
        x->hole[i].lo = r32(super + 48 + i * 12);
        x->hole[i].hi = r32(super + 52 + i * 12);
        x->hole[i].n = r32(super + 56 + i * 12);
    }
    x->nhole = (int)n;
}
static u32 dent_secs(const struct dent *d) {
    return (u32)d->secs | ((u32)d->pad[0] << 16) | ((u32)d->pad[1] << 24);
}
static void set_secs(struct dent *d, u32 s) {
    d->secs = (u16)s;
    d->pad[0] = (u8)(s >> 16);
    d->pad[1] = (u8)(s >> 24);
}
static int alloc_secs(u32 n, u32 *lo, u32 *hi) {
    struct vol *x = &vol[cur];
    int i;
    u32 elo, ehi;
    if (!n) return -1;
    for (i = 0; i < x->nhole; i++) {
        if (x->hole[i].n < n) continue;
        *lo = x->hole[i].lo;
        *hi = x->hole[i].hi;
        if (x->hole[i].n == n) {
            x->hole[i] = x->hole[x->nhole - 1];
            x->nhole--;
        } else {
            lba_add(&x->hole[i].lo, &x->hole[i].hi, n);
            x->hole[i].n -= n;
        }
        return flush_super();
    }
    elo = x->free_lo;
    ehi = x->free_hi;
    lba_add(&elo, &ehi, n);
    if (lba_cmp(elo, ehi, x->total_lo, x->total_hi) > 0) return -1;
    *lo = x->free_lo;
    *hi = x->free_hi;
    x->free_lo = elo;
    x->free_hi = ehi;
    return flush_super();
}
static void free_secs(u32 lo, u32 hi, u32 n) {
    struct vol *x = &vol[cur];
    u32 endlo, endhi;
    int i;
    if (!n) return;
    endlo = lo;
    endhi = hi;
    lba_add(&endlo, &endhi, n);
    if (endlo == x->free_lo && endhi == x->free_hi) {
        x->free_lo = lo;
        x->free_hi = hi;
        flush_super();
        return;
    }
    for (i = 0; i < x->nhole; i++) {
        u32 hlo = x->hole[i].lo, hhi = x->hole[i].hi;
        u32 hendlo = hlo, hendhi = hhi;
        lba_add(&hendlo, &hendhi, x->hole[i].n);
        if (hendlo == lo && hendhi == hi) {
            x->hole[i].n += n;
            flush_super();
            return;
        }
        if (endlo == hlo && endhi == hhi) {
            x->hole[i].lo = lo;
            x->hole[i].hi = hi;
            x->hole[i].n += n;
            flush_super();
            return;
        }
    }
    if (x->nhole >= FMAX) return;
    x->hole[x->nhole].lo = lo;
    x->hole[x->nhole].hi = hi;
    x->hole[x->nhole].n = n;
    x->nhole++;
    flush_super();
}
static int write_chunks(u32 lo, u32 hi, const u8 *data, u32 n, u32 secs, int fill) {
    u32 done = 0;
    while (secs) {
        u32 chunk = secs > CHUNK ? CHUNK : secs;
        u32 bytes = chunk * 512;
        mem_set(block, 0, bytes);
        if (done < n) {
            u32 m = n - done;
            if (m > bytes) m = bytes;
            if (data) mem_copy(block, data + done, m);
            else if (fill) mem_set(block, (u64)fill, m);
        }
        if (sata_write(vol[cur].port, lo, hi, chunk, block)) return -1;
        lba_add(&lo, &hi, chunk);
        done += bytes;
        secs -= chunk;
    }
    return 0;
}

static int find_name(const char *n) {
    int i, c = cap_of();
    for (i = 0; i < c; i++) {
        if (dents[i].name[0] && streq(dents[i].name, n)) return i;
    }
    return -1;
}
static int free_slot(void) {
    int i, c = cap_of();
    for (i = 0; i < c; i++)
        if (!dents[i].name[0]) return i;
    return -1;
}
static void snap(void) {
    mem_copy(slo, dlo, sizeof dlo);
    mem_copy(shi, dhi, sizeof dhi);
    mem_copy(ssec, dsec, sizeof dsec);
    mem_copy(snm, dnm, sizeof dnm);
    sdepth = depth;
}
static void restore(void) {
    mem_copy(dlo, slo, sizeof dlo);
    mem_copy(dhi, shi, sizeof dhi);
    mem_copy(dsec, ssec, sizeof dsec);
    mem_copy(dnm, snm, sizeof dnm);
    depth = sdepth;
    load_dir();
}
static int enter_at(int i) {
    char nm[NAME];
    u32 lo, hi, secs;
    int k;
    if (depth + 1 >= DMAX) return -1;
    lo = dents[i].lba_lo;
    hi = dents[i].lba_hi;
    secs = dents[i].secs ? dents[i].secs : 1;
    for (k = 0; k < NAME; k++) nm[k] = dents[i].name[k];
    depth++;
    dlo[depth] = lo;
    dhi[depth] = hi;
    dsec[depth] = secs;
    for (k = 0; k < NAME; k++) dnm[depth][k] = nm[k];
    return load_dir();
}
static void go_root(void) {
    depth = 0;
    dlo[0] = vol[cur].root_lo;
    dhi[0] = vol[cur].root_hi;
    dsec[0] = vol[cur].root_secs ? vol[cur].root_secs : 8;
    dnm[0][0] = 0;
    load_dir();
}
/* 0 missing, 1 file, 2 directory. slot set for a real entry. */
static int lookup(const char *path, int *slot) {
    char comp[NAME];
    const char *p = path;
    int i, k;
    *slot = -1;
    if (!p) return 0;
    if (*p == '/') {
        go_root();
        while (*p == '/') p++;
    }
    if (!*p) return 2;
    for (;;) {
        k = 0;
        while (*p && *p != '/' && k < NAME - 1) comp[k++] = *p++;
        comp[k] = 0;
        if (*p && *p != '/') return 0;
        while (*p == '/') p++;
        if (streq(comp, ".")) {
            if (!*p) return 2;
            continue;
        }
        if (streq(comp, "..")) {
            if (depth > 0) depth--;
            load_dir();
            if (!*p) return 2;
            continue;
        }
        i = find_name(comp);
        if (i < 0) return 0;
        if (*p) {
            if (dents[i].flags != 2) return 0;
            if (enter_at(i)) return 0;
            continue;
        }
        *slot = i;
        return dents[i].flags == 2 ? 2 : 1;
    }
}
static void split_last(const char *path, char *parent, char *base) {
    int n = 0, cut = -1, i, k;
    parent[0] = 0;
    base[0] = 0;
    if (!path) return;
    while (path[n]) n++;
    while (n > 1 && path[n - 1] == '/') n--;
    for (i = 0; i < n; i++)
        if (path[i] == '/') cut = i;
    if (cut < 0) {
        k = 0;
        while (k < n && k < NAME - 1) {
            base[k] = path[k];
            k++;
        }
        base[k] = 0;
        return;
    }
    if (cut == 0) {
        parent[0] = '/';
        parent[1] = 0;
    } else {
        k = 0;
        while (k < cut && k < 159) {
            parent[k] = path[k];
            k++;
        }
        parent[k] = 0;
    }
    k = 0;
    i = cut + 1;
    while (i < n && k < NAME - 1) base[k++] = path[i++];
    base[k] = 0;
}
static int select_vol(int v) {
    if (v < 0 || v >= VMAX || !vol[v].mounted) return -1;
    cur = v;
    mark = -1;
    go_root();
    return 0;
}

static int mkdir_here(const char *name) {
    int slot, k;
    u32 lo, hi;
    if (!good_name(name)) return -1;
    if (find_name(name) >= 0) return -2;
    slot = free_slot();
    if (slot < 0) return -1;
    if (alloc_secs(4, &lo, &hi)) return -1;
    mem_set(block, 0, 2048);
    if (sata_write(vol[cur].port, lo, hi, 4, block)) return -1;
    copy_name(dents[slot].name, name);
    dents[slot].lba_lo = lo;
    dents[slot].lba_hi = hi;
    dents[slot].size = 0;
    dents[slot].secs = 4;
    dents[slot].flags = 2;
    for (k = 0; k < 8; k++) dents[slot].pad[k] = 0;
    return flush_dir();
}
static int put_here(const char *name, const u8 *data, u32 n) {
    int slot, k, grew = 0;
    u32 lo, hi, secs, olds = 0, olo = 0, ohi = 0;
    if (!good_name(name)) return -1;
    secs = (n + 511) >> 9;
    if (!secs) secs = 1;
    slot = find_name(name);
    if (slot >= 0) {
        if (dents[slot].flags == 2) return -1;
        olds = dent_secs(&dents[slot]);
        if (olds >= secs) {
            lo = dents[slot].lba_lo;
            hi = dents[slot].lba_hi;
        } else {
            olo = dents[slot].lba_lo;
            ohi = dents[slot].lba_hi;
            if (alloc_secs(secs, &lo, &hi)) return -1;
            grew = 1;
        }
    } else {
        slot = free_slot();
        if (slot < 0) return -1;
        if (alloc_secs(secs, &lo, &hi)) return -1;
        copy_name(dents[slot].name, name);
        for (k = 0; k < 8; k++) dents[slot].pad[k] = 0;
    }
    if (write_chunks(lo, hi, data, n, secs, 0)) return -1;
    dents[slot].lba_lo = lo;
    dents[slot].lba_hi = hi;
    set_secs(&dents[slot], secs);
    dents[slot].size = n;
    dents[slot].flags = 1;
    if (flush_dir()) return -1;
    if (grew) free_secs(olo, ohi, olds);
    return 0;
}

static int put_fill(const char *name, u32 n) {
    int slot, k, grew = 0;
    u32 lo, hi, secs, olds = 0, olo = 0, ohi = 0;
    if (!good_name(name)) return -1;
    secs = (n + 511) >> 9;
    if (!secs) secs = 1;
    slot = find_name(name);
    if (slot >= 0) {
        if (dents[slot].flags == 2) return -1;
        olds = dent_secs(&dents[slot]);
        if (olds >= secs) {
            lo = dents[slot].lba_lo;
            hi = dents[slot].lba_hi;
        } else {
            olo = dents[slot].lba_lo;
            ohi = dents[slot].lba_hi;
            if (alloc_secs(secs, &lo, &hi)) return -1;
            grew = 1;
        }
    } else {
        slot = free_slot();
        if (slot < 0) return -1;
        if (alloc_secs(secs, &lo, &hi)) return -1;
        copy_name(dents[slot].name, name);
        for (k = 0; k < 8; k++) dents[slot].pad[k] = 0;
    }
    if (write_chunks(lo, hi, 0, n, secs, 'A')) return -1;
    dents[slot].lba_lo = lo;
    dents[slot].lba_hi = hi;
    set_secs(&dents[slot], secs);
    dents[slot].size = n;
    dents[slot].flags = 1;
    if (flush_dir()) return -1;
    if (grew) free_secs(olo, ohi, olds);
    return 0;
}

static void seed(void) {
    const char *t = "infinit OS 0.0001 64-bit\n";
    int n = 0;
    mkdir_here("root");
    mkdir_here("usr");
    mkdir_here("scripts");
    mkdir_here("users");
    while (t[n]) n++;
    put_here("readme", (const u8 *)t, (u32)n);
}
static int format_vol(int v) {
    struct vol *x = &vol[v];
    u32 rlo, rhi, flo, fhi;
    if (!x->total_lo && !x->total_hi) return -1;
    rlo = x->base_lo;
    rhi = x->base_hi;
    lba_add(&rlo, &rhi, 8);
    flo = x->base_lo;
    fhi = x->base_hi;
    lba_add(&flo, &fhi, 16);
    if (lba_cmp(flo, fhi, x->total_lo, x->total_hi) > 0) return -1;
    x->root_lo = rlo;
    x->root_hi = rhi;
    x->root_secs = 8;
    x->free_lo = flo;
    x->free_hi = fhi;
    x->nhole = 0;
    cur = v;
    if (flush_super()) return -1;
    mem_set(block, 0, 4096);
    if (sata_write(x->port, rlo, rhi, 8, block)) return -1;
    x->mounted = 1;
    return 0;
}

static int goto_dir(const char *parent) {
    int slot, k;
    if (!parent || !parent[0]) return 1;
    k = lookup(parent, &slot);
    if (k != 2) return 0;
    if (slot >= 0 && enter_at(slot)) return 0;
    return 1;
}
static void show_vol(int i) {
    struct vol *x = &vol[i];
    print_num((u64)i);
    if (x->kind == 2) prints(" disc ");
    else {
        if (x->boot) prints(" boot");
        if (x->mounted) prints(" ifs");
        else if (!x->boot) prints(" raw");
        putc(' ');
    }
    if (x->model[0]) prints(x->model);
    else prints("drive");
    if (x->kind != 2 && (x->total_lo || x->total_hi)) {
        putc(' ');
        print_num(((u64)x->total_hi << 32) | x->total_lo);
        prints(" sec");
    }
    if (i == cur && x->mounted) prints(" *");
    putc('\n');
}
static int take_ifs1(int port) {
    u8 *dir = scratch;
    int i, n = 0;
    if (sata_read(port, 1, 0, 8, dir)) return 0;
    for (i = 0; i < 64 && n < 8; i++) {
        u8 *e = dir + i * 64;
        u32 size, start, cap;
        int k;
        if (!e[0]) continue;
        start = r32(e + 48);
        size = r32(e + 52);
        cap = r32(e + 56);
        if (!size || size > 1024) continue;
        if (cap && size > cap * 512) continue;
        {
            u8 *dst = (u8 *)0x700000UL + (u32)n * 1088;
            for (k = 0; k < 39 && e[k]; k++) dst[k] = e[k];
            dst[k] = 0;
            w32(dst + 40, size);
            if (sata_read(port, start, 0, 1, block)) continue;
            mem_copy(dst + 44, block, size);
            n++;
        }
    }
    return n;
}
static void drop_ifs1(int n) {
    int i;
    for (i = 0; i < n; i++) {
        u8 *src = (u8 *)0x700000UL + (u32)i * 1088;
        put_here((char *)src, src + 44, r32(src + 40));
    }
}

int storage_bringup(void) {
    int n, i, pick = -1, any = -1;
    nvol = 0;
    cur = -1;
    ready = 0;
    depth = 0;
    mark = -1;
    n = ahci_init();
    if (n < 1) {
        eko("sata: none");
        return 0;
    }
    for (i = 0; i < n && nvol < VMAX; i++) {
        struct vol *x = &vol[nvol];
        int saved = 0;
        mem_set(x, 0, sizeof *x);
        x->port = i;
        x->kind = ahci_atapi(i) ? 2 : 1;
        sata_ident(i);
        ahci_model(i, x->model);
        ahci_sectors(i, &x->total_lo, &x->total_hi);
        if (x->kind == 2) {
            nvol++;
            continue;
        }
        if (sata_read(i, 0, 0, 1, block)) {
            nvol++;
            continue;
        }
        if (is_tpb(block)) {
            u32 ksecs = (u32)block[0x1b4] | ((u32)block[0x1b5] << 8);
            u32 base;
            x->boot = 1;
            if (ksecs >= 8 && ksecs <= 2048) {
                base = (ksecs + 1 + 7) & ~7u;
                if (base <= ksecs) base = ksecs + 8;
                x->base_lo = base;
                if (!sata_read(i, base, 0, 1, super)) {
                    if (is_ifs2(super)) {
                        x->mounted = 1;
                    } else if (blank(super)) {
                        if (!format_vol(nvol)) {
                            select_vol(nvol);
                            seed();
                        }
                    }
                }
            }
        } else if (is_ifs2(block)) {
            x->mounted = 1;
        } else if (is_ifs1(block)) {
            saved = take_ifs1(i);
            if (!format_vol(nvol)) {
                select_vol(nvol);
                seed();
                drop_ifs1(saved);
            }
        } else if (block[510] == 0x55 && block[511] == 0xaa) {
            /* Windows, Linux, BSD, or another bootable disk. Leave it. */
        } else if (blank(block)) {
            if (!format_vol(nvol)) {
                select_vol(nvol);
                seed();
            }
        }
        if (x->mounted && !x->root_lo && !x->root_hi) {
            if (!sata_read(i, x->base_lo, x->base_hi, 1, super) && is_ifs2(super)) {
                x->total_lo = r32(super + 8);
                x->total_hi = r32(super + 12);
                x->root_lo = r32(super + 16);
                x->root_hi = r32(super + 20);
                x->root_secs = r32(super + 24);
                x->free_lo = r32(super + 28);
                x->free_hi = r32(super + 32);
                load_holes(x);
            } else x->mounted = 0;
        } else if (x->mounted) {
            /* format_vol already filled the fields and wrote them */
        }
        nvol++;
    }
    for (i = 0; i < nvol; i++) {
        if (!vol[i].mounted) continue;
        if (any < 0) any = i;
        if (!vol[i].boot && pick < 0) pick = i;
    }
    if (pick < 0) pick = any;
    if (pick >= 0) select_vol(pick);
    ready = cur >= 0;
    for (i = 0; i < nvol; i++) show_vol(i);
    if (!ready) eko("no data disk");
    return nvol;
}

void ifs_drives(void) {
    int i;
    if (!nvol) {
        eko("sata: none");
        return;
    }
    for (i = 0; i < nvol; i++) show_vol(i);
}
int ifs_use(int index) {
    if (index < 0 || index >= nvol) return -1;
    if (select_vol(index)) return -1;
    ready = 1;
    return 0;
}

static int classify(int i);
static const char *kind_name(int k);
static int bytes_has(const u8 *p, int n, const char *s) {
    int m = 0, i, k;
    if (!p || !s) return 0;
    while (s[m]) m++;
    if (m < 1 || n < m) return 0;
    for (i = 0; i + m <= n; i++) {
        for (k = 0; k < m; k++)
            if (p[i + k] != (u8)s[k]) break;
        if (k == m) return 1;
    }
    return 0;
}
/* Foreign file signatures. 4 windows, 5 linux, 6 bsd, 7 other, 0 none. */
static int sig_in(const u8 *p, int n) {
    if (bytes_has(p, n, "NTFS") || bytes_has(p, n, "BOOTMGR") || bytes_has(p, n, "MSDOS") ||
        bytes_has(p, n, "FAT32") || bytes_has(p, n, "EXFAT"))
        return 4;
    if (bytes_has(p, n, "FreeBSD") || bytes_has(p, n, "OpenBSD") || bytes_has(p, n, "NetBSD"))
        return 6;
    if (bytes_has(p, n, "Linux") || bytes_has(p, n, "EXT4") || bytes_has(p, n, "EXT3") ||
        bytes_has(p, n, "EXT2"))
        return 5;
    if (bytes_has(p, n, "EFI PART")) return 7;
    return 0;
}
static void scan_tree(int *foreign, int *left, int depth_left) {
    int i, c;
    if (!foreign || !left || *foreign >= 4 || *left <= 0 || depth_left < 0) return;
    c = cap_of();
    for (i = 0; i < c; i++) {
        u32 lo, hi, sz;
        int fl, od;
        if (*foreign >= 4 || *left <= 0) return;
        if (!dents[i].name[0]) continue;
        fl = dents[i].flags;
        lo = dents[i].lba_lo;
        hi = dents[i].lba_hi;
        sz = dents[i].size;
        if (fl == 2) {
            if (depth_left > 0 && depth + 1 < DMAX && enter_at(i) == 0) {
                od = depth;
                scan_tree(foreign, left, depth_left - 1);
                depth = od;
                load_dir();
            }
            continue;
        }
        if (fl != 1) continue;
        (*left)--;
        {
            u32 nsec = 1;
            int n, knd;
            if (sz > 512) nsec = 2;
            if (sz > 1024) nsec = 4;
            if (sata_read(vol[cur].port, lo, hi, nsec, block)) continue;
            n = (int)sz;
            if (n < 1 || n > (int)nsec * 512) n = (int)nsec * 512;
            knd = sig_in(block, n);
            if (knd >= 4) *foreign = knd;
        }
    }
}
/* 0 clean, >=4 foreign signature in a file, 7 if the walk stopped early. */
static int files_foreign(int v) {
    int foreign = 0, left = 64, saved;
    if (v < 0 || v >= nvol || !vol[v].mounted) return 0;
    saved = cur;
    snap();
    if (select_vol(v)) {
        restore();
        return 0;
    }
    scan_tree(&foreign, &left, 6);
    restore();
    if (saved >= 0 && saved < nvol && vol[saved].mounted) select_vol(saved);
    if (left <= 0 && foreign < 4) return 7;
    return foreign;
}
void ifs_format_files(int on) { format_files = on ? 1 : 0; }
int ifs_format_cur(void) {
    int v = cur;
    int k;
    if (v < 0 || v >= nvol) return -1;
    if (vol[v].kind == 2) return -1;
    k = classify(v);
    if (k == 4 || k == 5 || k == 6 || k == 7 || k == 0) {
        eko(kind_name(k));
        return -1;
    }
    if (format_files) {
        int f = files_foreign(v);
        if (f >= 4) {
            prints("signature ");
            eko(kind_name(f));
            return -1;
        }
        eko("format files");
    } else eko("format sector");
    if (format_vol(v)) return -1;
    if (select_vol(v)) return -1;
    seed();
    ready = 1;
    return 0;
}

void ifs_path(char *d, int n) {
    int i, p = 0, k;
    if (!d || n < 2) return;
    if (!ready || cur < 0) {
        d[0] = 'n';
        d[1] = 'o';
        d[2] = 'n';
        d[3] = 'e';
        d[4] = 0;
        return;
    }
    if (depth <= 0) {
        d[0] = '/';
        d[1] = 0;
        return;
    }
    for (i = 1; i <= depth && p < n - 1; i++) {
        d[p++] = '/';
        k = 0;
        while (dnm[i][k] && p < n - 1) d[p++] = dnm[i][k++];
    }
    d[p] = 0;
}
void ifs_place(char *d, int n) {
    char b[8];
    int p = 0, k = 0;
    u32 v;
    if (!d || n < 2) return;
    if (cur < 0 || cur >= nvol) {
        d[0] = 'n';
        d[1] = 'o';
        d[2] = 'n';
        d[3] = 'e';
        d[4] = 0;
        return;
    }
    if (vol[cur].kind == 2) {
        d[0] = 'd';
        d[1] = 'i';
        d[2] = 's';
        d[3] = 'c';
        p = 4;
    } else {
        d[0] = 's';
        d[1] = 'a';
        d[2] = 't';
        d[3] = 'a';
        p = 4;
    }
    v = (u32)vol[cur].port;
    if (!v) b[k++] = '0';
    else {
        char t[4];
        int n2 = 0;
        while (v) {
            t[n2++] = (char)('0' + (v % 10));
            v /= 10;
        }
        while (n2) b[k++] = t[--n2];
    }
    b[k] = 0;
    k = 0;
    while (b[k] && p < n - 1) d[p++] = b[k++];
    d[p] = 0;
}
static void list_here(void) {
    int i, c = cap_of(), any = 0;
    for (i = 0; i < c; i++) {
        if (!dents[i].name[0]) continue;
        prints(dents[i].name);
        if (dents[i].flags == 2) putc('/');
        putc('\n');
        any++;
    }
    (void)any;
}
void ifs_ls(void) {
    if (!ready) {
        eko("no disk");
        return;
    }
    list_here();
}
/* Enumerate directory names for HomeDesk icons. out[i] is NAME bytes. */
int ifs_names(const char *path, char out[][40], unsigned char *isdir, int max) {
    int i, c, n = 0, slot = -1, k;
    if (!ready || max < 1 || !out) return -1;
    snap();
    if (path && path[0]) {
        k = lookup(path, &slot);
        if (k != 2) {
            restore();
            return -1;
        }
        if (slot >= 0) {
            if (enter_at(slot)) {
                restore();
                return -1;
            }
        }
    }
    c = cap_of();
    for (i = 0; i < c && n < max; i++) {
        int j;
        if (!dents[i].name[0]) continue;
        for (j = 0; j < 40; j++) out[n][j] = 0;
        for (j = 0; j < NAME - 1 && dents[i].name[j]; j++) out[n][j] = dents[i].name[j];
        if (isdir) isdir[n] = (dents[i].flags == 2) ? 1 : 0;
        n++;
    }
    restore();
    return n;
}
void ifs_list(const char *path) {
    int slot, k;
    if (!ready) {
        eko("no disk");
        return;
    }
    if (!path || !path[0]) {
        list_here();
        return;
    }
    snap();
    k = lookup(path, &slot);
    if (k == 2 && slot < 0) {
        list_here();
        restore();
        return;
    }
    if (k == 2) {
        if (!enter_at(slot)) list_here();
        restore();
        return;
    }
    if (k == 1) {
        prints(dents[slot].name);
        putc('\n');
        restore();
        return;
    }
    restore();
    eko("no file");
}
int ifs_cd(const char *path) {
    int slot, k;
    if (!ready) return -1;
    if (!path || !path[0]) return 1;
    snap();
    k = lookup(path, &slot);
    if (k == 2 && slot < 0) {
        mark = -1;
        return 0;
    }
    if (k == 2) {
        if (enter_at(slot)) {
            restore();
            return -1;
        }
        mark = -1;
        return 0;
    }
    restore();
    return -1;
}
int ifs_up(void) {
    if (!ready) return -1;
    if (depth <= 0) return 1;
    mark = depth;
    depth--;
    load_dir();
    return 0;
}

int ifs_back(void) {
    if (!ready || mark < 1 || mark >= DMAX) return -1;
    depth = mark;
    mark = -1;
    load_dir();
    return 0;
}

/* Desk shell keeps its own directory. Same layout in kernel.c. */
struct ifs_cwd {
    int cur, depth, mark, ready;
    unsigned dlo[16], dhi[16], dsec[16];
    char dnm[16][40];
};
void ifs_cwd_save(struct ifs_cwd *s) {
    int i, k;
    if (!s) return;
    s->cur = cur;
    s->depth = depth;
    s->mark = mark;
    s->ready = ready;
    for (i = 0; i < DMAX; i++) {
        s->dlo[i] = dlo[i];
        s->dhi[i] = dhi[i];
        s->dsec[i] = dsec[i];
        for (k = 0; k < NAME; k++) s->dnm[i][k] = dnm[i][k];
    }
}
int ifs_cwd_load(const struct ifs_cwd *s) {
    int i, k;
    if (!s || !ready || !s->ready) return -1;
    if (s->cur < 0 || s->cur >= nvol) return -1;
    if (s->depth < 0 || s->depth >= DMAX) return -1;
    cur = s->cur;
    depth = s->depth;
    mark = s->mark;
    for (i = 0; i < DMAX; i++) {
        dlo[i] = s->dlo[i];
        dhi[i] = s->dhi[i];
        dsec[i] = s->dsec[i];
        for (k = 0; k < NAME; k++) dnm[i][k] = s->dnm[i][k];
    }
    return load_dir();
}

int ifs_mkdir(const char *path) {
    char parent[160], base[NAME];
    int r;
    if (!ready) return -1;
    split_last(path, parent, base);
    snap();
    if (!goto_dir(parent)) {
        restore();
        return -1;
    }
    r = mkdir_here(base);
    restore();
    return r;
}
int ifs_save(const char *path, const u8 *data, u32 n) {
    char parent[160], base[NAME];
    int r;
    if (!ready) return -1;
    split_last(path, parent, base);
    snap();
    if (!goto_dir(parent)) {
        restore();
        return -1;
    }
    r = put_here(base, data, n);
    restore();
    return r;
}
int ifs_put(const char *path, const char *text) {
    u32 n = 0;
    if (text)
        while (text[n]) n++;
    return ifs_save(path, (const u8 *)text, n);
}
int ifs_fill(const char *path, u32 n) {
    char parent[160], base[NAME];
    int r;
    if (!ready) return -1;
    split_last(path, parent, base);
    snap();
    if (!goto_dir(parent)) {
        restore();
        return -1;
    }
    r = put_fill(base, n);
    restore();
    return r;
}
int ifs_stat(const char *path, u32 *n) {
    int slot, k;
    if (n) *n = 0;
    if (!ready) return -1;
    snap();
    k = lookup(path, &slot);
    if (k == 2) {
        restore();
        return -2;
    }
    if (k != 1 || slot < 0) {
        restore();
        return -1;
    }
    if (n) *n = dents[slot].size;
    restore();
    return 0;
}

void ifs_space(void) {
    struct vol *x;
    u32 n = 0, tot;
    int i;
    if (!ready || cur < 0) {
        eko("no disk");
        return;
    }
    x = &vol[cur];
    if (x->total_hi == x->free_hi && x->total_lo >= x->free_lo)
        n = x->total_lo - x->free_lo;
    for (i = 0; i < x->nhole; i++) n += x->hole[i].n;
    tot = x->total_lo;
    prints("free ");
    print_num(n);
    prints(" of ");
    print_num(tot);
    eko(" sec");
}
static int dir_empty_at(u32 lo, u32 hi, u32 secs) {
    u32 s, n;
    if (!secs || secs > 8) secs = 8;
    if (sata_read(vol[cur].port, lo, hi, secs, block)) return 0;
    n = secs * 8;
    for (s = 0; s < n; s++) {
        if (block[s * 64]) return 0;
    }
    return 1;
}
int ifs_del(const char *path) {
    int slot, k, r = -1;
    u32 lo, hi, secs, flags;
    if (!ready) return -1;
    snap();
    k = lookup(path, &slot);
    if (k != 1 && k != 2) {
        restore();
        return -1;
    }
    if (slot < 0) {
        restore();
        return -1;
    }
    flags = dents[slot].flags;
    lo = dents[slot].lba_lo;
    hi = dents[slot].lba_hi;
    secs = dent_secs(&dents[slot]);
    if (flags == 2 && !dir_empty_at(lo, hi, secs)) {
        restore();
        return -2;
    }
    mem_set(&dents[slot], 0, 64);
    r = flush_dir();
    restore();
    if (!r) free_secs(lo, hi, secs);
    return r;
}
int ifs_ren(const char *a, const char *b) {
    int ia, ib;
    if (!ready) return -1;
    if (!good_name(a) || !good_name(b)) return -1;
    ia = find_name(a);
    if (ia < 0) return -1;
    ib = find_name(b);
    if (ib >= 0) return -2;
    copy_name(dents[ia].name, b);
    return flush_dir();
}
int ifs_copy(const char *a, const char *b) {
    int ia, slot, k;
    u32 size, secs, lo, hi, dlo, dhi, left;
    u32 slo0, shi0;
    if (!ready) return -1;
    if (!good_name(a) || !good_name(b)) return -1;
    ia = find_name(a);
    if (ia < 0) return -1;
    if (dents[ia].flags == 2) return -1;
    if (find_name(b) >= 0) return -2;
    size = dents[ia].size;
    lo = dents[ia].lba_lo;
    hi = dents[ia].lba_hi;
    secs = (size + 511) >> 9;
    if (!secs) secs = 1;
    slot = free_slot();
    if (slot < 0) return -1;
    if (alloc_secs(secs, &dlo, &dhi)) return -1;
    slo0 = dlo;
    shi0 = dhi;
    left = secs;
    while (left) {
        u32 chunk = left > CHUNK ? CHUNK : left;
        if (sata_read(vol[cur].port, lo, hi, chunk, block)) return -1;
        if (sata_write(vol[cur].port, dlo, dhi, chunk, block)) return -1;
        lba_add(&lo, &hi, chunk);
        lba_add(&dlo, &dhi, chunk);
        left -= chunk;
    }
    copy_name(dents[slot].name, b);
    dents[slot].lba_lo = slo0;
    dents[slot].lba_hi = shi0;
    dents[slot].size = size;
    set_secs(&dents[slot], secs);
    dents[slot].flags = 1;
    for (k = 0; k < 8; k++) dents[slot].pad[k] = 0;
    set_secs(&dents[slot], secs);
    return flush_dir();
}
int ifs_read(const char *path, u8 *dst, u32 cap, u32 *got) {
    int slot, k;
    u32 size, lo, hi, secs, off, chunk;
    if (got) *got = 0;
    if (!ready) return -1;
    snap();
    k = lookup(path, &slot);
    if (k == 2) {
        restore();
        return -2;
    }
    if (k != 1 || slot < 0) {
        restore();
        return -1;
    }
    size = dents[slot].size;
    lo = dents[slot].lba_lo;
    hi = dents[slot].lba_hi;
    restore();
    if (got) *got = size;
    if (size > cap) return -3;
    off = 0;
    while (off < size) {
        chunk = size - off;
        secs = (chunk + 511) >> 9;
        if (secs > 16) secs = 16;
        if (sata_read(vol[cur].port, lo, hi, secs, block)) return -1;
        mem_copy(dst + off, block, chunk > secs * 512 ? secs * 512 : chunk);
        off += secs * 512;
        if (off > size) off = size;
        lba_add(&lo, &hi, secs);
        if (off >= size) break;
    }
    return 0;
}

/* Read up to cap bytes starting at file offset. *got = bytes copied. */
int ifs_read_range(const char *path, u8 *dst, u32 cap, u32 offset, u32 *got) {
    int slot, k;
    u32 size, lo, hi, left, chunk, secs, skip;
    if (got) *got = 0;
    if (!ready || !dst || !cap) return -1;
    snap();
    k = lookup(path, &slot);
    if (k != 1 || slot < 0) {
        restore();
        return -1;
    }
    size = dents[slot].size;
    lo = dents[slot].lba_lo;
    hi = dents[slot].lba_hi;
    restore();
    if (offset >= size) return 0;
    left = size - offset;
    if (left > cap) left = cap;
    /* Advance LBA by whole sectors in offset */
    skip = offset >> 9;
    lba_add(&lo, &hi, skip);
    {
        u32 in_sec = offset & 511u;
        u32 done = 0;
        while (done < left) {
            u32 take;
            if (sata_read(vol[cur].port, lo, hi, 1, block)) return -1;
            take = 512u - in_sec;
            if (take > left - done) take = left - done;
            mem_copy(dst + done, block + in_sec, take);
            done += take;
            in_sec = 0;
            lba_add(&lo, &hi, 1);
        }
        if (got) *got = done;
    }
    (void)chunk;
    (void)secs;
    return 0;
}

/* Write n bytes at offset into an existing file (created with ifs_fill/ifs_save). */
int ifs_write_range(const char *path, const u8 *src, u32 n, u32 offset) {
    int slot, k;
    u32 size, lo, hi, done, in_sec;
    if (!ready || !src || !n) return -1;
    snap();
    k = lookup(path, &slot);
    if (k != 1 || slot < 0) {
        restore();
        return -1;
    }
    size = dents[slot].size;
    lo = dents[slot].lba_lo;
    hi = dents[slot].lba_hi;
    restore();
    if (offset + n > size) return -1;
    lba_add(&lo, &hi, offset >> 9);
    in_sec = offset & 511u;
    done = 0;
    while (done < n) {
        u32 take = 512u - in_sec;
        if (take > n - done) take = n - done;
        if (in_sec || take < 512) {
            if (sata_read(vol[cur].port, lo, hi, 1, block)) return -1;
        } else mem_set(block, 0, 512);
        mem_copy(block + in_sec, src + done, take);
        if (sata_write(vol[cur].port, lo, hi, 1, block)) return -1;
        done += take;
        in_sec = 0;
        lba_add(&lo, &hi, 1);
    }
    return 0;
}

int ifs_open(const char *path) {
    int slot, k, sawnl;
    u32 size, lo, hi, off, n, i;
    if (!ready) {
        eko("no disk");
        return -1;
    }
    if (!path || !path[0]) {
        list_here();
        return 0;
    }
    snap();
    k = lookup(path, &slot);
    if (k == 2) {
        if (slot >= 0) {
            if (enter_at(slot)) {
                restore();
                eko("no file");
                return -1;
            }
        }
        list_here();
        restore();
        return 0;
    }
    if (k != 1 || slot < 0) {
        restore();
        eko("no file");
        return -1;
    }
    size = dents[slot].size;
    lo = dents[slot].lba_lo;
    hi = dents[slot].lba_hi;
    restore();
    if (size > 100000) {
        eko("File is large");
        return -3;
    }
    off = 0;
    sawnl = 1;
    while (off < size) {
        n = size - off;
        if (n > 512) n = 512;
        if (sata_read(vol[cur].port, lo, hi, 1, block)) {
            eko("read fail");
            return -1;
        }
        for (i = 0; i < n; i++) {
            if (!block[i]) {
                eko("Not a text file");
                return -1;
            }
        }
        for (i = 0; i < n; i++) {
            putc((char)block[i]);
            sawnl = block[i] == '\n';
        }
        off += n;
        lba_add(&lo, &hi, 1);
    }
    if (!sawnl) putc('\n');
    return 0;
}

/* 0 disc, 1 infinit boot, 2 files, 3 empty, 4 windows, 5 linux, 6 bsd, 7 other */
extern const unsigned char mbr_embed[512];
extern char _payload;

static int part_type(u8 t) {
    if (t == 0x01 || t == 0x04 || t == 0x06 || t == 0x07 || t == 0x0b ||
        t == 0x0c || t == 0x0e || t == 0x11 || t == 0x16 || t == 0x17 ||
        t == 0x1b || t == 0x1c)
        return 4;
    if (t == 0x82 || t == 0x83 || t == 0x85 || t == 0x8e || t == 0xfd) return 5;
    if (t == 0xa5 || t == 0xa6 || t == 0xa9 || t == 0xb7) return 6;
    return 7;
}
static int classify(int i) {
    struct vol *x;
    int p, kind = 0, saw = 0;
    if (i < 0 || i >= nvol) return -1;
    x = &vol[i];
    if (x->kind == 2) return 0;
    if (sata_read(x->port, 0, 0, 1, block)) return 7;
    if (is_tpb(block)) return 1;
    if (is_ifs2(block) || is_ifs1(block)) return 2;
    if (blank(block)) return 3;
    if (block[510] != 0x55 || block[511] != 0xaa) return 7;
    for (p = 0; p < 4; p++) {
        u8 *e = block + 0x1be + p * 16;
        u8 t = e[4];
        u32 start = r32(e + 8);
        int k;
        if (!t || !start) continue;
        k = part_type(t);
        saw = 1;
        if (!kind || k < kind) kind = k;
    }
    if (!saw) return 7;
    return kind ? kind : 7;
}
static const char *kind_name(int k) {
    if (k == 0) return "disc";
    if (k == 1) return "infinit boot";
    if (k == 2) return "infinit files";
    if (k == 3) return "empty";
    if (k == 4) return "windows";
    if (k == 5) return "linux";
    if (k == 6) return "bsd";
    return "other";
}
static const char *os_word(int k) {
    if (k == 4) return "windows";
    if (k == 5) return "linux";
    if (k == 6) return "bsd";
    if (k == 7) return "other";
    return 0;
}

static void show_choice(int k) {
    const char *w = os_word(k);
    if (w) {
        prints(w);
        prints("  delete ");
        prints(w);
        prints("  keep");
        return;
    }
    prints(kind_name(k));
    if (k == 1 || k == 3) prints("  install");
    else prints("  keep");
}
static int name_match(const char *name, const char *q) {
    int i, j;
    char a, b;
    if (!name || !q || !q[0]) return 0;
    for (i = 0; name[i]; i++) {
        for (j = 0;; j++) {
            if (!q[j]) return 1;
            a = name[i + j];
            b = q[j];
            if (!a) return 0;
            if (a >= 'A' && a <= 'Z') a = (char)(a - 'A' + 'a');
            if (b >= 'A' && b <= 'Z') b = (char)(b - 'A' + 'a');
            if (a != b) break;
        }
    }
    return 0;
}

static void search_walk(const char *prefix, const char *q, int *left, int maxd) {
    int i, c;
    if (!left || *left <= 0 || maxd < 0) return;
    c = cap_of();
    for (i = 0; i < c && *left > 0; i++) {
        char path[160];
        int n = 0, k = 0, isdir;
        if (!dents[i].name[0]) continue;
        isdir = (dents[i].flags == 2);
        if (prefix && prefix[0]) {
            while (prefix[n] && n < 100) {
                path[n] = prefix[n];
                n++;
            }
            if (n && path[n - 1] != '/' && n < 110) path[n++] = '/';
        }
        while (dents[i].name[k] && n < 150) path[n++] = dents[i].name[k++];
        path[n] = 0;
        if (name_match(dents[i].name, q)) {
            prints(isdir ? "dir   " : "file  ");
            eko(path);
            (*left)--;
        }
        if (isdir && maxd > 0 && *left > 0 && depth + 1 < DMAX) {
            int od = depth;
            if (enter_at(i) == 0) {
                search_walk(path, q, left, maxd - 1);
            }
            depth = od;
            load_dir();
        }
    }
}
int ifs_search(const char *query, int max_hits) {
    int left;
    if (!ready) {
        eko("no disk");
        return -1;
    }
    if (!query || !query[0]) {
        eko("search query");
        return -1;
    }
    if (max_hits < 1) max_hits = 32;
    if (max_hits > 64) max_hits = 64;
    left = max_hits;
    snap();
    search_walk("", query, &left, 5);
    restore();
    if (left == max_hits) eko("no match");
    return 0;
}

int ifs_nvol(void) { return nvol; }
int ifs_kind(int index) { return classify(index); }
void ifs_part(void) {
    int i;
    if (!nvol) {
        eko("sata: none");
        return;
    }
    for (i = 0; i < nvol; i++) {
        int k = classify(i);
        print_num((u64)i);
        putc(' ');
        show_choice(k);
        if (vol[i].model[0]) {
            putc(' ');
            prints(vol[i].model);
        }
        putc('\n');
        if (k >= 4 && !sata_read(vol[i].port, 0, 0, 1, block)) {
            int p;
            for (p = 0; p < 4; p++) {
                u8 *e = block + 0x1be + p * 16;
                u8 t = e[4];
                u32 start = r32(e + 8);
                if (!t || !start) continue;
                prints("  ");
                show_choice(part_type(t));
                putc('\n');
            }
        }
    }
    eko("delete windows   keep leaves it   other");
    eko("any command runs. end leaves");
}
static int write_os(int index) {
    struct vol *x = &vol[index];
    u8 mbr[512];
    const u8 *src;
    u32 n, secs, did, lba;
    int k;
    k = classify(index);
    if (k == 1) {
        u32 old, oldbase;
        if (sata_read(x->port, 0, 0, 1, block)) return -1;
        old = (u32)block[0x1b4] | ((u32)block[0x1b5] << 8);
        oldbase = (old + 1 + 7) & ~7u;
        n = (u32)((u64)&_payload - 0x8000UL);
        secs = (n + 511) >> 9;
        if (secs + 1 > oldbase) {
            eko("kernel overlaps files");
            return -1;
        }
    }
    mem_copy(mbr, mbr_embed, 512);
    n = (u32)((u64)&_payload - 0x8000UL);
    if (n < 4096 || n > 1024u * 512) return -1;
    secs = (n + 511) >> 9;
    mbr[0x1b4] = (u8)secs;
    mbr[0x1b5] = (u8)(secs >> 8);
    if (sata_write(x->port, 0, 0, 1, mbr)) return -1;
    src = (const u8 *)0x8000UL;
    did = 0;
    lba = 1;
    while (did < secs) {
        u32 c = secs - did;
        if (c > 32) c = 32;
        if (sata_write(x->port, lba, 0, c, src + did * 512)) return -1;
        did += c;
        lba += c;
    }
    return 0;
}

/* Shell calls this after every command. Do not touch AHCI here:
 * a wakeup spin (or a bad port pointer) froze the prompt on Enter. */
void ifs_idle(void) {
}

int ifs_install(int index, int wipe) {
    int k;
    if (index < 0 || index >= nvol) {
        eko("install drive N");
        return -1;
    }
    k = classify(index);
    if (k == 0) {
        eko("disc stays");
        return -1;
    }
    if (k == 2) {
        eko("files stay");
        return -1;
    }
    if (wipe) {
        if (wipe != k) {
            eko("not that os");
            return -1;
        }
    } else if (k == 4 || k == 5 || k == 6 || k == 7) {
        eko(kind_name(k));
        return -1;
    } else if (k != 1 && k != 3) {
        eko("kept");
        return -1;
    }
    if (write_os(index)) {
        eko("install fail");
        return -1;
    }
    eko("installed");
    eko("boot without the cd");
    return 0;
}

