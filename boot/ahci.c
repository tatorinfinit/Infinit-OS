/* AHCI SATA, 64-bit physical addresses, 48-bit LBA.
   Every implemented port with a device is claimed.
   ATA disks read and write. ATAPI is identified and listed.
   No libc. Identity-mapped MMIO. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

void port_outl(unsigned short p, u32 v);
u32 port_inl(unsigned short p);
void mem_copy(void *d, const void *s, u64 n);
void mem_set(void *d, u64 v, u64 n);

#define PMAX 16
#define AHCI_CLB 0x320000UL
#define AHCI_FB  0x324000UL
#define AHCI_CT  0x326000UL
#define AHCI_BUF 0x330000UL
#define SECTOR 512
#define MAXSEC 32

struct hba_port {
    u32 clb, clbu, fb, fbu, is, ie, cmd, rsv0;
    u32 tfd, sig, ssts, sctl, serr, sact, ci, sntf, fbs;
    u32 rsv1[11];
    u32 vendor[4];
};
struct hba_mem {
    u32 cap, ghc, is, pi, vs, ccc_ctl, ccc_pts, em_loc, em_ctl, cap2, bohc;
    u8 rsv[0xA0 - 0x2C];
    u8 vendor[0x100 - 0xA0];
    struct hba_port ports[32];
};

static volatile struct hba_mem *hba;
static volatile struct hba_port *aport[PMAX];
static int atapi[PMAX];
static int nports;
static char models[PMAX][41];
static u32 sec_lo[PMAX];
static u32 sec_hi[PMAX];
static u8 *prdt_buf;

static u32 pci_read(u8 bus, u8 slot, u8 fun, u8 off) {
    port_outl(0xcf8, 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                       ((u32)fun << 8) | (off & 0xfc));
    return port_inl(0xcfc);
}
static void pci_write(u8 bus, u8 slot, u8 fun, u8 off, u32 v) {
    port_outl(0xcf8, 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                        ((u32)fun << 8) | (off & 0xfc));
    port_outl(0xcfc, v);
}

static void u64_store(u8 *p, u64 v) {
    int i;
    for (i = 0; i < 8; i++) p[i] = (u8)(v >> (8 * i));
}

int ahci_init(void) {
    u8 bus, slot, fun;
    u32 id, cls, bar, cmd;
    int p, i;
    nports = 0;
    hba = 0;
    prdt_buf = (u8 *)AHCI_BUF;
    for (bus = 0; bus < 32 && !hba; bus++) {
        for (slot = 0; slot < 32 && !hba; slot++) {
            for (fun = 0; fun < 8; fun++) {
                id = pci_read(bus, slot, fun, 0);
                if ((id & 0xffff) == 0xffff) continue;
                cls = pci_read(bus, slot, fun, 8);
                if (((cls >> 24) & 0xff) != 0x01) continue;
                if (((cls >> 16) & 0xff) != 0x06) continue;
                bar = pci_read(bus, slot, fun, 0x24);
                bar &= ~0xfu;
                if (!bar) continue;
                cmd = pci_read(bus, slot, fun, 4);
                pci_write(bus, slot, fun, 4, cmd | 0x6);
                hba = (volatile struct hba_mem *)(u64)bar;
                break;
            }
        }
    }
    if (!hba) return -1;
    hba->ghc |= 0x80000000u;
    mem_set((void *)AHCI_CLB, 0, 16 * 1024);
    mem_set((void *)AHCI_FB, 0, 16 * 256);
    mem_set((void *)AHCI_CT, 0, 512);
    mem_set(prdt_buf, 0, MAXSEC * SECTOR);
    for (p = 0; p < 32 && nports < PMAX; p++) {
        volatile struct hba_port *pt;
        u32 ssts, sig;
        if (!((hba->pi >> p) & 1)) continue;
        pt = &hba->ports[p];
        ssts = pt->ssts;
        if ((ssts & 0xf) != 3) continue;
        pt->cmd &= ~0x11u;
        for (i = 0; i < 100000; i++) {
            if (!(pt->cmd & 0xC000u)) break;
        }
        pt->clb = (u32)(AHCI_CLB + (u32)nports * 1024);
        pt->clbu = 0;
        pt->fb = (u32)(AHCI_FB + (u32)nports * 256);
        pt->fbu = 0;
        pt->serr = 0xffffffffu;
        pt->is = 0xffffffffu;
        pt->ie = 0;
        pt->cmd |= 0x10u;
        pt->cmd |= 1u;
        sig = pt->sig;
        atapi[nports] = (sig == 0xeb140101u);
        models[nports][0] = 0;
        sec_lo[nports] = 0;
        sec_hi[nports] = 0;
        aport[nports] = pt;
        nports++;
    }
    return nports;
}

int ahci_count(void) { return nports; }
int ahci_atapi(int port) {
    if (port < 0 || port >= nports) return 0;
    return atapi[port];
}

static int ahci_issue(volatile struct hba_port *pt, int write, int packet,
                      u8 ata_cmd, u32 lba_lo, u32 lba_hi, u32 count, u32 bytes) {
    u8 *cl, *ct, *fis;
    u32 *prdt;
    int i;
    u64 addr;
    if (!pt || !bytes) return -1;
    i = 0;
    while (pt->tfd & 0x88u) {
        if (++i > 1000000) return -1;
    }
    pt->is = 0xffffffffu;
    cl = (u8 *)(u64)pt->clb;
    mem_set(cl, 0, 32);
    ct = (u8 *)AHCI_CT;
    mem_set(ct, 0, 512);
    cl[0] = 5;
    if (write) cl[0] |= 0x40;
    if (packet) cl[0] |= 0x20;
    cl[2] = 1;
    addr = AHCI_CT;
    u64_store(cl + 8, addr);
    fis = ct;
    fis[0] = 0x27;
    fis[1] = 0x80;
    fis[2] = ata_cmd;
    fis[4] = (u8)lba_lo;
    fis[5] = (u8)(lba_lo >> 8);
    fis[6] = (u8)(lba_lo >> 16);
    fis[7] = 0x40;
    fis[8] = (u8)(lba_lo >> 24);
    fis[9] = (u8)lba_hi;
    fis[10] = (u8)(lba_hi >> 8);
    fis[12] = (u8)count;
    fis[13] = (u8)(count >> 8);
    prdt = (u32 *)(ct + 0x80);
    addr = (u64)prdt_buf;
    prdt[0] = (u32)addr;
    prdt[1] = (u32)(addr >> 32);
    prdt[2] = 0;
    prdt[3] = bytes - 1;
    __asm__ volatile ("" ::: "memory");
    pt->ci = 1;
    for (i = 0; i < 2000000; i++) {
        if (!(pt->ci & 1u)) break;
        if (pt->is & 0x40000000u) return -1;
    }
    if (pt->ci & 1u) return -1;
    if (pt->tfd & 1u) return -1;
    return 0;
}

/* 1 when the task-file is idle (BSY and DRQ clear). Bounded — a stuck port
 * returns 0 instead of freezing the shell. */
static int ahci_port_ready(volatile struct hba_port *pt, int timeout_ms) {
    int i, j;
    if (!pt) return 0;
    if (timeout_ms < 1) timeout_ms = 1;
    if (timeout_ms > 50) timeout_ms = 50;
    for (i = 0; i < timeout_ms; i++) {
        if (!(pt->tfd & 0x88u)) return 1;
        for (j = 0; j < 1000; j++) __asm__ volatile("pause");
    }
    return 0;
}

int sata_read(int port, u32 lba_lo, u32 lba_hi, u32 count, void *buf) {
	if (port < 0 || port >= nports || atapi[port]) return -1;
	if (!count || count > MAXSEC || !buf) return -1;
	if (!ahci_port_ready(aport[port], 100)) return -1;
	if (ahci_issue(aport[port], 0, 0, 0x25, lba_lo, lba_hi, count, count * SECTOR))
		return -1;
	mem_copy(buf, prdt_buf, (u64)count * SECTOR);
	return 0;
}

int sata_write(int port, u32 lba_lo, u32 lba_hi, u32 count, const void *buf) {
	if (port < 0 || port >= nports || atapi[port]) return -1;
	if (!count || count > MAXSEC || !buf) return -1;
	mem_copy(prdt_buf, buf, (u64)count * SECTOR);
	if (!ahci_port_ready(aport[port], 100)) return -1;
	return ahci_issue(aport[port], 1, 0, 0x35, lba_lo, lba_hi, count, count * SECTOR);
}
static void trim_model(char *s) {
    int n = 0;
    while (s[n]) n++;
    while (n > 0 && s[n - 1] == ' ') s[--n] = 0;
}

int sata_ident(int port) {
    u16 *id;
    int i, k;
    u32 lo, hi;
    if (port < 0 || port >= nports) return -1;
    if (atapi[port]) {
        if (ahci_issue(aport[port], 0, 0, 0xa1, 0, 0, 1, 512)) {
            models[port][0] = 'd';
            models[port][1] = 'i';
            models[port][2] = 's';
            models[port][3] = 'c';
            models[port][4] = 0;
            return 0;
        }
    } else if (ahci_issue(aport[port], 0, 0, 0xec, 0, 0, 1, 512)) {
        return -1;
    }
    id = (u16 *)prdt_buf;
    k = 0;
    for (i = 27; i <= 46 && k < 40; i++) {
        models[port][k++] = (char)(id[i] >> 8);
        models[port][k++] = (char)(id[i] & 0xff);
    }
    models[port][k] = 0;
    trim_model(models[port]);
    if (!models[port][0]) {
        models[port][0] = atapi[port] ? 'd' : 's';
        models[port][1] = atapi[port] ? 'i' : 'a';
        models[port][2] = atapi[port] ? 's' : 't';
        models[port][3] = atapi[port] ? 'c' : 'a';
        models[port][4] = 0;
    }
    lo = 0;
    hi = 0;
    if (!atapi[port]) {
        if (id[83] & (1u << 10)) {
            lo = (u32)id[100] | ((u32)id[101] << 16);
            hi = (u32)id[102] | ((u32)id[103] << 16);
        }
        if (!lo && !hi) lo = (u32)id[60] | ((u32)id[61] << 16);
    }
    sec_lo[port] = lo;
    sec_hi[port] = hi;
    return 0;
}

void ahci_model(int port, char *dst) {
    int i = 0;
    if (!dst) return;
    dst[0] = 0;
    if (port < 0 || port >= nports) return;
    while (models[port][i] && i < 40) {
        dst[i] = models[port][i];
        i++;
    }
    dst[i] = 0;
}

void ahci_sectors(int port, u32 *lo, u32 *hi) {
    if (lo) *lo = (port >= 0 && port < nports) ? sec_lo[port] : 0;
    if (hi) *hi = (port >= 0 && port < nports) ? sec_hi[port] : 0;
}
