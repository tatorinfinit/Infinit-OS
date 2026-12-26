/* infinit OS picture, infhose, and draw.
   PNG opens itself. infhose is the house container.
   Sound samples are 16 or 64 bit. The codec hears 16.
   No libc. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

void eko(const char *s);
int sound_get(void);
void prints(const char *s);
void putc(char c);
void mem_set(void *d, u64 v, u64 n);
void mem_copy(void *d, const void *s, u64 n);
void mem_fill32(void *d, u32 v, u64 count);
void u64_div(u64 n, u64 d, u64 *q, u64 *r);
void port_outb(unsigned short p, unsigned char v);
unsigned char port_inb(unsigned short p);
void port_outw(unsigned short p, unsigned short v);
unsigned short port_inw(unsigned short p);
void port_outl(unsigned short p, u32 v);
u32 port_inl(unsigned short p);
int os_key(void);
int os_wait(unsigned ms);
void os_redraw(void);
int ifs_read(const char *path, u8 *dst, u32 cap, u32 *got);
int ifs_stat(const char *path, u32 *n);
int ifs_save(const char *path, const u8 *data, u32 n);
int ifs_put(const char *path, const char *text);
int ifs_mkdir(const char *path);
int ifs_del(const char *path);
int net_up(void);
int net_udp_bcast(u16 sport, u16 dport, const u8 *pay, u32 plen);
int net_udp_send(u32 dip, u16 sport, u16 dport, const u8 *pay, u32 plen);
int net_udp_recv(u16 dport, u8 *pay, u32 cap, u32 *got, u32 *sip);
int png_decode(const u8 *src, u32 n, u8 *scratch, u32 scratch_cap,
               u8 *bgra, u32 bgra_cap, u32 *w, u32 *h);

#include "pngblob.h"

#define H_FILE 0x02000000UL
#define H_FILE_N 0x00400000u
#define H_INFL 0x02400000UL
#define H_INFL_N 0x00400000u
#define H_RGB 0x02800000UL
#define H_RGB_N 0x00400000u
#define H_PCM 0x02C00000UL
#define H_PCM_N 0x00100000u
#define H_BDL 0x02D00000UL
#define DRAW_V 0x03200000UL
#define DRAW_F 0x03300000UL

static volatile u32 *fb;
static int fb_w, fb_h;
static u32 fb_phys;
/* After HomeDesk, DISPI stays on (turning it off aborts QEMU 2.11).
 * The shell is then painted into this same framebuffer. */
static int fb_mirror;
static int fb_mirror_stamp;
static unsigned short fb_mirror_cell[80 * 25];
/* Cells captured from the shell log. 0xb8000 reads as 0xFF while the
 * linear framebuffer is on, which painted a solid white page. */
static unsigned short fb_mirror_src[80 * 25];
static u16 ac97_nam, ac97_nabm;
static int fb_store_mode; /* 0=monolith array  1=per-pixel objects */
static int ac97_ok;

static void say_u(const char *k, u32 v) {
    char b[16];
    int i = 0;
    prints(k);
    if (!v) {
        eko(" 0");
        return;
    }
    while (v && i < 16) {
        b[i++] = (char)('0' + (v % 10));
        v /= 10;
    }
    putc(' ');
    while (i) putc(b[--i]);
    putc('\n');
}

static u32 pci_r(u8 bus, u8 slot, u8 fun, u8 off) {
    port_outl(0xcf8, 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                       ((u32)fun << 8) | (off & 0xfc));
    return port_inl(0xcfc);
}
static void pci_w(u8 bus, u8 slot, u8 fun, u8 off, u32 v) {
    port_outl(0xcf8, 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                        ((u32)fun << 8) | (off & 0xfc));
    port_outl(0xcfc, v);
}

static void dispi(unsigned short i, unsigned short v) {
    port_outw(0x01ce, i);
    port_outw(0x01cf, v);
}
static unsigned short dispi_r(unsigned short i) {
    port_outw(0x01ce, i);
    return port_inw(0x01cf);
}

/*
 * Bochs/QEMU std-vga: PCI BAR aperture is often MUCH larger than backed VRAM
 * (16 MiB). Trusting BAR size allowed huge modes → writes past the RAM block →
 * QEMU 2.11 tlb_reset_dirty_range_all abort. Never probe BAR by size-write.
 * Use a fixed safe VRAM budget; same path is fine on bare metal Bochs-VBE.
 */
/*
 * QEMU 2.11 std-vga aborts if dirty ranges cross the real VRAM block.
 * Keep guest LFB tiny; the SDL window can still be scaled by the host.
 */
/*
 * Typical Bochs/QEMU std-vga backs 16 MiB. Stay inside that so larger modes
 * (1280×1024, 1920×1080, …) work on bare metal and QEMU without dirty-RAM abort.
 */
#define FB_VRAM_SAFE (16u * 1024u * 1024u)
#define FB_PHYS_MAX_W 1920
#define FB_PHYS_MAX_H 1200
static u32 fb_vram_bytes = FB_VRAM_SAFE;
static void fb_put(int x, int y, u32 c) {
    u32 idx;
    if (!fb || x < 0 || y < 0 || x >= fb_w || y >= fb_h) return;
    idx = (u32)y * (u32)fb_w + (u32)x;
    if ((u64)(idx + 1) * 4ull > (u64)fb_vram_bytes) return;
    fb[idx] = c;
}
/* One store per pixel. QEMU 2.11 std-vga does not show a block move
 * (rep movs) on the linear framebuffer, so the desk stayed black. */
static void __attribute__((noinline)) fb_store_span(volatile u32 *dst, const u32 *src, u32 n) {
    u32 i;
    if (!dst || !src) return;
    for (i = 0; i < n; i++) {
        u32 v = src[i];
        dst[i] = v;
    }
}
static u32 fb_get(int x, int y) {
    u32 idx;
    if (!fb || x < 0 || y < 0 || x >= fb_w || y >= fb_h) return 0;
    idx = (u32)y * (u32)fb_w + (u32)x;
    if ((u64)(idx + 1) * 4ull > (u64)fb_vram_bytes) return 0;
    return fb[idx];
}

static void fb_clamp_wh(int *w, int *h) {
    u64 need;
    int ww, hh;
    if (!w || !h) return;
    ww = *w;
    hh = *h;
    if (ww < 30) ww = 30;
    if (hh < 30) hh = 30;
    /* Hard ceiling — old QEMU + typical Bochs VRAM. */
    if (ww > FB_PHYS_MAX_W) ww = FB_PHYS_MAX_W;
    if (hh > FB_PHYS_MAX_H) hh = FB_PHYS_MAX_H;
    need = (u64)ww * (u64)hh * 4ull;
    while (need > (u64)fb_vram_bytes && ww > 320 && hh > 240) {
        ww = (ww * 3) / 4;
        hh = (hh * 3) / 4;
        if (ww < 320) ww = 320;
        if (hh < 240) hh = 240;
        if (ww > FB_PHYS_MAX_W) ww = FB_PHYS_MAX_W;
        if (hh > FB_PHYS_MAX_H) hh = FB_PHYS_MAX_H;
        need = (u64)ww * (u64)hh * 4ull;
    }
    if (need > (u64)fb_vram_bytes) {
        ww = 640;
        hh = 480;
    }
    *w = ww;
    *h = hh;
}

static int fb_on(int w, int h) {
    u8 bus, slot, fun;
    u32 bar = 0, cmd, id;
    unsigned short who;
    int found = 0;
    fb = 0;
    fb_mirror = 0;
    fb_vram_bytes = FB_VRAM_SAFE;
    fb_clamp_wh(&w, &h);
    fb_w = w;
    fb_h = h;
    dispi(0, 0xb0c4);
    who = dispi_r(0);
    if (who < 0xb0c0 || who > 0xb0c5) return -1;
    for (bus = 0; bus < 2 && !found; bus++) {
        for (slot = 0; slot < 32 && !found; slot++) {
            for (fun = 0; fun < 8; fun++) {
                id = pci_r(bus, slot, fun, 0);
                if ((id & 0xffff) == 0xffff) continue;
                if ((id & 0xffff) == 0x1234 && (id >> 16) == 0x1111) {
                    bar = pci_r(bus, slot, fun, 0x10) & ~0xfu;
                    cmd = pci_r(bus, slot, fun, 4);
                    pci_w(bus, slot, fun, 4, cmd | 0x02); /* memory space only */
                    found = 1;
                    break;
                }
            }
        }
    }
    if (!bar) bar = 0xe0000000u;
    fb_clamp_wh(&w, &h);
    fb_w = w;
    fb_h = h;
    if ((u64)w * (u64)h * 4ull > (u64)fb_vram_bytes) return -1;
    fb_phys = bar;
    /*
     * Reprogram size while keeping LFB enabled. Clearing enable (index 4 = 0)
     * mid-GUI corrupted the live framebuffer on QEMU 2.11 and bare Bochs.
     */
    dispi(1, (unsigned short)w);
    dispi(2, (unsigned short)h);
    dispi(3, 32);
    dispi(6, (unsigned short)w);
    dispi(7, (unsigned short)h);
    dispi(8, 0);
    dispi(9, 0);
    dispi(4, 0x41); /* enabled + LFB */
    fb = (volatile u32 *)(u64)bar;
    return 0;
}
static void fb_off(void) {
    /*
     * QEMU 2.11: dispi disable (index 4 = 0) after a large LFB dirty range
     * aborts in tlb_reset_dirty_range_all. Stop CPU writers, park at 640×480
     * LFB, and leave it enabled — do not clear the enable bit.
     */
    fb = 0;
    dispi(1, 640);
    dispi(2, 480);
    dispi(3, 32);
    dispi(6, 640);
    dispi(7, 480);
    dispi(8, 0);
    dispi(9, 0);
    dispi(4, 0x41);
}
static void fb_clear(void) {
    u32 n, i;
    if (!fb) return;
    n = (u32)fb_w * (u32)fb_h;
    for (i = 0; i < n; i++) fb[i] = 0;
}
static void blit_bgra(const u8 *px, int w, int h) {
    int scale = 1, ox, oy, y, x, sy, sx;
    if (!fb || w < 1 || h < 1) return;
    while ((scale + 1) * w <= fb_w && (scale + 1) * h <= fb_h && scale < 16) scale++;
    ox = (fb_w - w * scale) / 2;
    oy = (fb_h - h * scale) / 2;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const u8 *p = px + ((u32)y * (u32)w + x) * 4;
            u32 c = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16);
            for (sy = 0; sy < scale; sy++)
                for (sx = 0; sx < scale; sx++)
                    fb[(u32)(oy + y * scale + sy) * (u32)fb_w + (ox + x * scale + sx)] = c;
        }
    }
}
static void blit_rgb(const u8 *px, int w, int h) {
    int scale = 1, ox, oy, y, x, sy, sx;
    if (!fb || w < 1 || h < 1) return;
    while ((scale + 1) * w <= fb_w && (scale + 1) * h <= fb_h && scale < 16) scale++;
    ox = (fb_w - w * scale) / 2;
    oy = (fb_h - h * scale) / 2;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const u8 *p = px + ((u32)y * (u32)w + x) * 3;
            u32 c = (u32)p[2] | ((u32)p[1] << 8) | ((u32)p[0] << 16);
            for (sy = 0; sy < scale; sy++)
                for (sx = 0; sx < scale; sx++)
                    fb[(u32)(oy + y * scale + sy) * (u32)fb_w + (ox + x * scale + sx)] = c;
        }
    }
}

static int wait_key(void) {
    int c;
    for (;;) {
        c = os_wait(40);
        /* any key, Esc, Ctrl+Z, Ctrl+C */
        if (c) return c;
    }
}
static void leave_screen(void) {
    /* Stay in 640×480 LFB. Clearing DISPI enable on QEMU 2.11 aborts the
     * emulator (tlb_reset_dirty_range_all) and takes the whole window down.
     * The shell is drawn into this framebuffer by os_fb_mirror_console. */
    fb_off();
    fb_mirror = 1;
    fb_mirror_stamp++;
    os_redraw();
}

static int ac97_find(void) {
    u8 bus, slot, fun;
    u32 id, cmd, b0, b1;
    ac97_ok = 0;
    ac97_nam = ac97_nabm = 0;
    for (bus = 0; bus < 2; bus++) {
        for (slot = 0; slot < 32; slot++) {
            for (fun = 0; fun < 8; fun++) {
                id = pci_r(bus, slot, fun, 0);
                if ((id & 0xffff) != 0x8086) continue;
                if ((id >> 16) != 0x2415) continue;
                b0 = pci_r(bus, slot, fun, 0x10);
                b1 = pci_r(bus, slot, fun, 0x14);
                if ((b0 & 1) == 0 || (b1 & 1) == 0) continue;
                cmd = pci_r(bus, slot, fun, 4);
                pci_w(bus, slot, fun, 4, cmd | 0x05);
                ac97_nam = (u16)(b0 & ~3u);
                ac97_nabm = (u16)(b1 & ~3u);
                ac97_ok = 1;
                return 0;
            }
        }
    }
    return -1;
}
static void ac97_outw(u16 off, u16 v) { port_outw((unsigned short)(ac97_nam + off), v); }
static void ac97_stop(void) {
    if (!ac97_ok) return;
    port_outb((unsigned short)(ac97_nabm + 0x1b), 0);
    port_outb((unsigned short)(ac97_nabm + 0x1b), 2);
}
static int ac97_play(const u8 *pcm, u32 nbytes) {
    u8 *bdl;
    u32 samples, off, chunk, addr;
    int n, i;
    if (!ac97_ok || nbytes < 4) return -1;
    samples = nbytes / 2;
    if (samples > 32u * 60000u) samples = 32u * 60000u;
    bdl = (u8 *)H_BDL;
    mem_set(bdl, 0, 32 * 8);
    off = 0;
    n = 0;
    while (off < samples && n < 32) {
        chunk = samples - off;
        if (chunk > 60000) chunk = 60000;
        chunk &= ~1u;
        if (!chunk) break;
        addr = (u32)((u64)pcm + off * 2);
        bdl[n * 8] = (u8)addr;
        bdl[n * 8 + 1] = (u8)(addr >> 8);
        bdl[n * 8 + 2] = (u8)(addr >> 16);
        bdl[n * 8 + 3] = (u8)(addr >> 24);
        bdl[n * 8 + 4] = (u8)chunk;
        bdl[n * 8 + 5] = (u8)(chunk >> 8);
        n++;
        off += chunk;
    }
    if (!n) return -1;
    port_outb((unsigned short)(ac97_nabm + 0x1b), 2);
    for (i = 0; i < 1000; i++) {
        if (!(port_inb((unsigned short)(ac97_nabm + 0x1b)) & 2)) break;
    }
    port_outl((unsigned short)(ac97_nabm + 0x10), (u32)H_BDL);
    port_outb((unsigned short)(ac97_nabm + 0x15), (unsigned char)(n - 1));
    port_outw((unsigned short)(ac97_nabm + 0x16), 0x1c);
    ac97_outw(0x02, 0);
    ac97_outw(0x18, 0);
    port_outb((unsigned short)(ac97_nabm + 0x1b), 1);
    return 0;
}
static int ac97_halted(void) {
    if (!ac97_ok) return 1;
    return port_inb((unsigned short)(ac97_nabm + 0x16)) & 1;
}

static u16 r16(const u8 *p) { return (u16)p[0] | ((u16)p[1] << 8); }
static u32 r32(const u8 *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}
static int s16_of(u64 v) {
    long s = (long)v;
    s >>= 48;
    if (s > 32767) s = 32767;
    if (s < -32768) s = -32768;
    return (int)s;
}

static u32 pcm_from(const u8 *audio, u32 abytes, u16 ch, u16 bits, u32 rate) {
    u8 *dst = (u8 *)H_PCM;
    u32 frames, i, src_i, acc, q, r, bps, maxf;
    int s;
    if (ch < 1) ch = 1;
    if (ch > 2) ch = 2;
    if (!rate) rate = 48000;
    bps = (bits == 64) ? 8u : 2u;
    if (bps * ch == 0 || abytes < bps * ch) return 0;
    frames = abytes / (bps * ch);
    q = rate / 48000u;
    r = rate % 48000u;
    acc = 0;
    src_i = 0;
    maxf = H_PCM_N / 4;
    i = 0;
    while (src_i < frames && i < maxf) {
        u32 off = src_i * ch * bps;
        u64 sample = 0;
        if (bits == 64) {
            int k;
            for (k = 0; k < 8; k++) sample |= (u64)audio[off + k] << (8 * k);
            s = s16_of(sample);
        } else {
            s = (int)(short)((u16)audio[off] | ((u16)audio[off + 1] << 8));
        }
        dst[i * 4] = (u8)s;
        dst[i * 4 + 1] = (u8)(s >> 8);
        dst[i * 4 + 2] = (u8)s;
        dst[i * 4 + 3] = (u8)(s >> 8);
        i++;
        src_i += q;
        acc += r;
        if (acc >= 48000u) {
            acc -= 48000u;
            src_i++;
        }
    }
    return i * 4;
}

static int png_magic(const u8 *p, u32 n) {
    static const u8 s[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    int i;
    if (n < 8) return 0;
    for (i = 0; i < 8; i++)
        if (p[i] != s[i]) return 0;
    return 1;
}
static int hose_magic(const u8 *p, u32 n) {
    static const char s[7] = {'I', 'N', 'F', 'H', 'O', 'S', 'E'};
    int i;
    if (n < 32) return 0;
    for (i = 0; i < 7; i++)
        if (p[i] != (u8)s[i]) return 0;
    return p[7] == 1;
}

static u32 sum_bytes(const u8 *p, u32 n) {
    u32 s = 0, i;
    for (i = 0; i < n; i++) s += p[i];
    return s;
}

static int show_bgra(const u8 *px, u32 w, u32 h) {
    if (fb_on(640, 480)) {
        eko("no screen");
        return -1;
    }
    fb_clear();
    blit_bgra(px, (int)w, (int)h);
    wait_key();
    leave_screen();
    return 0;
}

static int show_png(const u8 *src, u32 n) {
    u32 w = 0, h = 0, sum;
    int rc;
    u8 *bgra = (u8 *)H_RGB;
    rc = png_decode(src, n, (u8 *)H_INFL, H_INFL_N, bgra, H_RGB_N, &w, &h);
    if (rc == -2) {
        eko("png interlace");
        return -1;
    }
    if (rc == -3) {
        eko("png big");
        return -1;
    }
    if (rc == -4) {
        eko("png depth");
        return -1;
    }
    if (rc || !w || !h) {
        eko("png bad");
        return -1;
    }
    sum = sum_bytes(bgra, w * h * 4);
    prints("png ");
    {
        char b[16];
        int i = 0;
        u32 v = w;
        if (!v) putc('0');
        while (v && i < 16) {
            b[i++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (i) putc(b[--i]);
        putc(' ');
        i = 0;
        v = h;
        if (!v) putc('0');
        while (v && i < 16) {
            b[i++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (i) putc(b[--i]);
        putc(' ');
        i = 0;
        v = sum;
        if (!v) putc('0');
        while (v && i < 16) {
            b[i++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (i) putc(b[--i]);
        putc('\n');
    }
    if (show_bgra(bgra, w, h)) return -1;
    eko("png stop");
    return 0;
}

int house_png(const char *path) {
    u32 n = 0, got = 0;
    if (!path || !path[0]) return show_png(png_builtin, png_builtin_n);
    if (ifs_stat(path, &n)) {
        eko("no file");
        return -1;
    }
    if (n < 8 || n > H_FILE_N) {
        eko("png big");
        return -1;
    }
    if (ifs_read(path, (u8 *)H_FILE, H_FILE_N, &got)) {
        eko("no file");
        return -1;
    }
    return show_png((u8 *)H_FILE, got);
}

static int play_hose(const u8 *src, u32 n) {
    u16 w, h, fps, ch, bits, pix;
    u32 rate, nframes, abytes, off, fi, pcm_n, peak;
    const u8 *audio;
    int key = 0, have;
    u64 step, rem;
    if (!hose_magic(src, n)) {
        eko("not infhose");
        return -1;
    }
    w = r16(src + 8);
    h = r16(src + 10);
    fps = r16(src + 12);
    ch = r16(src + 14);
    bits = r16(src + 16);
    pix = r16(src + 18);
    rate = r32(src + 20);
    nframes = r32(src + 24);
    abytes = r32(src + 28);
    if (!w || !h || w > 1024 || h > 1024) {
        eko("infhose big");
        return -1;
    }
    if (bits != 16 && bits != 64) {
        eko("infhose bits");
        return -1;
    }
    if (!fps || fps > 60) fps = 8;
    prints("infhose ");
    {
        char b[16];
        int i;
        u32 seq[4];
        int k;
        seq[0] = w;
        seq[1] = h;
        seq[2] = nframes;
        seq[3] = bits;
        for (k = 0; k < 4; k++) {
            i = 0;
            if (!seq[k]) putc('0');
            while (seq[k] && i < 16) {
                b[i++] = (char)('0' + seq[k] % 10);
                seq[k] /= 10;
            }
            while (i) putc(b[--i]);
            if (k < 3) putc(' ');
        }
        putc('\n');
    }
    off = 32;
    if (abytes > n || off > n || n - off < abytes) {
        eko("infhose bad");
        return -1;
    }
    {
        u32 mark = off, left = nframes;
        while (left) {
            u32 nb;
            if (mark + 4 > n - abytes) {
                eko("infhose bad");
                return -1;
            }
            nb = r32(src + mark);
            if (nb > n || mark + 4 + nb > n - abytes) {
                eko("infhose bad");
                return -1;
            }
            mark += 4 + nb;
            left--;
        }
        audio = src + mark;
    }
    pcm_n = pcm_from(audio, abytes, ch, bits, rate);
    peak = 0;
    {
        u32 i;
        for (i = 0; i + 1 < pcm_n; i += 2) {
            int s = (int)(short)((u16)((u8 *)H_PCM)[i] | ((u16)((u8 *)H_PCM)[i + 1] << 8));
            if (s < 0) s = -s;
            if ((u32)s > peak) peak = (u32)s;
        }
    }
    say_u("pcm", peak);
    u64_div(((u64)440) << 32, rate ? rate : 48000, &step, &rem);
    say_u("step", (u32)step);
    if (!ac97_find()) {
        prints("sound ac97 ");
        {
            char b[8];
            int i = 0;
            u32 v = 48000;
            while (v) {
                b[i++] = (char)('0' + v % 10);
                v /= 10;
            }
            while (i) putc(b[--i]);
            putc('\n');
        }
        if (pcm_n && sound_get()) ac97_play((u8 *)H_PCM, pcm_n);
        else if (pcm_n && !sound_get()) eko("sound off");
    } else eko("sound none");
    if (fb_on(640, 480)) {
        ac97_stop();
        eko("no screen");
        return -1;
    }
    have = nframes ? 1 : 0;
    fi = 0;
    while (!key) {
        const u8 *frame = 0;
        u32 nb = 0, at = 32, k;
        fb_clear();
        if (have) {
            for (k = 0; k < nframes; k++) {
                nb = r32(src + at);
                if (k == (fi % nframes)) {
                    frame = src + at + 4;
                    break;
                }
                at += 4 + nb;
            }
            if (frame && png_magic(frame, nb)) {
                u32 iw = 0, ih = 0;
                if (!png_decode(frame, nb, (u8 *)H_INFL, H_INFL_N, (u8 *)H_RGB, H_RGB_N, &iw, &ih))
                    blit_bgra((u8 *)H_RGB, (int)iw, (int)ih);
            } else if (frame && pix == 0 && nb >= (u32)w * (u32)h * 3)
                blit_rgb(frame, (int)w, (int)h);
            fi++;
        }
        if (ac97_ok && pcm_n && sound_get() && ac97_halted()) ac97_play((u8 *)H_PCM, pcm_n);
        key = os_wait(1000u / fps);
    }
    ac97_stop();
    leave_screen();
    eko("house stop");
    (void)pix;
    return 0;
}

static void put16(u8 *p, u32 v) {
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
}
static void put32(u8 *p, u32 v) {
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
    p[2] = (u8)(v >> 16);
    p[3] = (u8)(v >> 24);
}

static int house_demo(void) {
    u8 *p = (u8 *)H_FILE;
    u32 at, fi, x, y, audio_at, n;
    u64 phase = 0, step, rem;
    static const u8 cols[8][3] = {
        {255, 255, 255}, {255, 255, 0}, {0, 255, 255}, {0, 255, 0},
        {255, 0, 255}, {255, 0, 0}, {0, 0, 255}, {0, 0, 0}
    };
    const u32 W = 80, H = 60, FR = 4, RATE = 48000, AF = 12000;
    mem_copy(p, "INFHOSE", 7);
    p[7] = 1;
    put16(p + 8, W);
    put16(p + 10, H);
    put16(p + 12, 8);
    put16(p + 14, 2);
    put16(p + 16, 64);
    put16(p + 18, 0);
    put32(p + 20, RATE);
    put32(p + 24, FR);
    put32(p + 28, AF * 2 * 8);
    at = 32;
    for (fi = 0; fi < FR; fi++) {
        put32(p + at, W * H * 3);
        at += 4;
        for (y = 0; y < H; y++) {
            for (x = 0; x < W; x++) {
                u32 band = ((x * 8) / W + fi) & 7;
                u8 r = cols[band][0], g = cols[band][1], b = cols[band][2];
                if (y < 2 || x < 2 || y >= H - 2 || x >= W - 2) {
                    r = g = b = 255;
                }
                p[at++] = r;
                p[at++] = g;
                p[at++] = b;
            }
        }
    }
    audio_at = at;
    u64_div(((u64)440) << 32, RATE, &step, &rem);
    phase = 0x7fff0000ull;
    for (n = 0; n < AF; n++) {
        u32 ang = (u32)phase;
        int s;
        long wide;
        int c;
        if (ang < 0x80000000u) s = (int)(ang >> 16) - 32768;
        else s = 32767 - (int)((ang - 0x80000000u) >> 16);
        wide = (long)s << 48;
        for (c = 0; c < 2; c++) {
            int k;
            u64 bits = (u64)wide;
            for (k = 0; k < 8; k++) p[at++] = (u8)(bits >> (8 * k));
        }
        phase += step;
    }
    (void)audio_at;
    return play_hose(p, at);
}

int house_run(const char *path) {
    u32 n = 0, got = 0;
    if (!path || !path[0]) return house_demo();
    if (ifs_stat(path, &n)) {
        eko("no file");
        return -1;
    }
    if (n < 32 || n > H_FILE_N) {
        eko("infhose big");
        return -1;
    }
    if (ifs_read(path, (u8 *)H_FILE, H_FILE_N, &got)) {
        eko("no file");
        return -1;
    }
    return play_hose((u8 *)H_FILE, got);
}

int house_take(const char *path) {
    u32 n = 0, got = 0;
    u8 *buf;
    if (!path || !path[0]) return 0;
    if (ifs_stat(path, &n)) return 0;
    if (n < 8 || n > H_FILE_N) return 0;
    if (ifs_read(path, (u8 *)H_FILE, H_FILE_N, &got)) return 0;
    buf = (u8 *)H_FILE;
    if (png_magic(buf, got)) return show_png(buf, got) ? -1 : 1;
    if (hose_magic(buf, got)) return play_hose(buf, got) ? -1 : 1;
    return 0;
}

static const int sint64[64] = {
    0, 25, 50, 74, 98, 120, 142, 162, 180, 197, 212, 225, 236, 244, 250, 254,
    255, 254, 250, 244, 236, 225, 212, 197, 180, 162, 142, 120, 98, 74, 50, 25,
    0, -25, -50, -74, -98, -120, -142, -162, -180, -197, -212, -225, -236, -244, -250, -254,
    -255, -254, -250, -244, -236, -225, -212, -197, -180, -162, -142, -120, -98, -74, -50, -25
};

static void pix(int x, int y, u32 c) {
    if (!fb || x < 0 || y < 0 || x >= fb_w || y >= fb_h) return;
    fb[(u32)y * (u32)fb_w + (u32)x] = c;
}
static void line(int x0, int y0, int x1, int y1, u32 c) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    int sx = dx < 0 ? -1 : 1;
    int sy = dy < 0 ? -1 : 1;
    int adx = dx < 0 ? -dx : dx;
    int ady = dy < 0 ? -dy : dy;
    int err = adx - ady, n = 0;
    if (adx < 0) adx = -adx;
    for (;;) {
        int e2;
        pix(x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        if (++n > 2000) break;
        e2 = err * 2;
        if (e2 > -ady) {
            err -= ady;
            x0 += sx;
        }
        if (e2 < adx) {
            err += adx;
            y0 += sy;
        }
    }
}

static int take_num(const char **s, int fl, int *out) {
    int sign = 1, v = 0, saw = 0, fd = 0, frac = 0;
    const char *p = *s;
    while (*p == ' ') p++;
    if (*p == '-') {
        sign = -1;
        p++;
    }
    while (*p >= '0' && *p <= '9') {
        saw = 1;
        v = v * 10 + (*p - '0');
        p++;
    }
    if (fl && *p == '.') {
        p++;
        while (*p >= '0' && *p <= '9') {
            if (fd < 3) frac = frac * 10 + (*p - '0');
            fd++;
            p++;
            saw = 1;
        }
        while (fd < 3) {
            frac *= 10;
            fd++;
        }
        v = v * 1000 + frac;
    } else if (fl) v *= 1000;
    if (!saw) return -1;
    *out = sign < 0 ? -v : v;
    *s = p;
    return 0;
}

static void cube_model(int fl, int *nv, int *nf) {
    int *v = (int *)DRAW_V;
    u16 *f = (u16 *)DRAW_F;
    static const int c[8][3] = {
        {-40, -40, -40}, {40, -40, -40}, {40, 40, -40}, {-40, 40, -40},
        {-40, -40, 40}, {40, -40, 40}, {40, 40, 40}, {-40, 40, 40}
    };
    static const u16 t[12][3] = {
        {0, 1, 2}, {0, 2, 3}, {4, 6, 5}, {4, 7, 6},
        {0, 4, 5}, {0, 5, 1}, {2, 6, 7}, {2, 7, 3},
        {1, 5, 6}, {1, 6, 2}, {0, 3, 7}, {0, 7, 4}
    };
    int i, sc = fl ? 1000 : 1;
    for (i = 0; i < 8; i++) {
        v[i * 3] = c[i][0] * sc;
        v[i * 3 + 1] = c[i][1] * sc;
        v[i * 3 + 2] = c[i][2] * sc;
    }
    for (i = 0; i < 12; i++) {
        f[i * 3] = t[i][0];
        f[i * 3 + 1] = t[i][1];
        f[i * 3 + 2] = t[i][2];
    }
    *nv = 8;
    *nf = 12;
}
/* Square pyramid (apex + 4 base) — also accepts "pryamid" typo in draw. */
static void pyramid_model(int fl, int *nv, int *nf) {
    int *v = (int *)DRAW_V;
    u16 *f = (u16 *)DRAW_F;
    static const int c[5][3] = {
        {0, -50, 0}, {-40, 40, -40}, {40, 40, -40}, {40, 40, 40}, {-40, 40, 40}
    };
    static const u16 t[6][3] = {
        {0, 1, 2}, {0, 2, 3}, {0, 3, 4}, {0, 4, 1},
        {1, 3, 2}, {1, 4, 3}
    };
    int i, sc = fl ? 1000 : 1;
    for (i = 0; i < 5; i++) {
        v[i * 3] = c[i][0] * sc;
        v[i * 3 + 1] = c[i][1] * sc;
        v[i * 3 + 2] = c[i][2] * sc;
    }
    for (i = 0; i < 6; i++) {
        f[i * 3] = t[i][0];
        f[i * 3 + 1] = t[i][1];
        f[i * 3 + 2] = t[i][2];
    }
    *nv = 5;
    *nf = 6;
}
/* Low-poly ball (octahedron) — readable spin, light on CPU. */
static void ball_model(int fl, int *nv, int *nf) {
    int *v = (int *)DRAW_V;
    u16 *f = (u16 *)DRAW_F;
    static const int c[6][3] = {
        {0, -50, 0}, {50, 0, 0}, {0, 0, 50}, {-50, 0, 0}, {0, 0, -50}, {0, 50, 0}
    };
    static const u16 t[8][3] = {
        {0, 1, 2}, {0, 2, 3}, {0, 3, 4}, {0, 4, 1},
        {5, 2, 1}, {5, 3, 2}, {5, 4, 3}, {5, 1, 4}
    };
    int i, sc = fl ? 1000 : 1;
    for (i = 0; i < 6; i++) {
        v[i * 3] = c[i][0] * sc;
        v[i * 3 + 1] = c[i][1] * sc;
        v[i * 3 + 2] = c[i][2] * sc;
    }
    for (i = 0; i < 8; i++) {
        f[i * 3] = t[i][0];
        f[i * 3 + 1] = t[i][1];
        f[i * 3 + 2] = t[i][2];
    }
    *nv = 6;
    *nf = 8;
}
static int streq_h(const char *a, const char *b) {
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}

static int load_model(u8 *txt, u32 n, int fl, int *nv, int *nf) {
    int *v = (int *)DRAW_V;
    u16 *f = (u16 *)DRAW_F;
    u32 i = 0;
    *nv = 0;
    *nf = 0;
    if (n && txt[n - 1]) {
        /* caller leaves a spare zero past the file */
    }
    while (i < n) {
        u32 line = i;
        char kind;
        const char *p;
        int a, b, c;
        while (i < n && txt[i] != '\n') i++;
        if (i < n) txt[i] = 0;
        p = (const char *)txt + line;
        while (*p == ' ') p++;
        kind = *p;
        if (kind == 'v' && p[1] == ' ') {
            p += 2;
            if (*nv < 4096 && !take_num(&p, fl, &a) && !take_num(&p, fl, &b) && !take_num(&p, fl, &c)) {
                v[*nv * 3] = a;
                v[*nv * 3 + 1] = b;
                v[*nv * 3 + 2] = c;
                (*nv)++;
            }
        } else if (kind == 'f' && p[1] == ' ') {
            p += 2;
            if (*nf < 4096 && !take_num(&p, 0, &a) && !take_num(&p, 0, &b) && !take_num(&p, 0, &c)) {
                if (a > 0 && b > 0 && c > 0) {
                    f[*nf * 3] = (u16)(a - 1);
                    f[*nf * 3 + 1] = (u16)(b - 1);
                    f[*nf * 3 + 2] = (u16)(c - 1);
                    (*nf)++;
                }
            }
        }
        if (i < n && txt[i] == 0) i++;
    }
    return (*nv && *nf) ? 0 : -1;
}

static void project(int fl, int ang, int nv, int nf) {
    int *v = (int *)DRAW_V;
    u16 *f = (u16 *)DRAW_F;
    int cs = sint64[(ang + 16) & 63];
    int sn = sint64[ang & 63];
    int i;
    int *xy = (int *)0x03100000UL;
    int sc = fl ? 1000 : 1;
    if (nv > 4096) nv = 4096;
    for (i = 0; i < nv; i++) {
        int x = v[i * 3] / sc;
        int y = v[i * 3 + 1] / sc;
        int z = v[i * 3 + 2] / sc;
        int xr = (x * cs - z * sn) / 256;
        int zr = (x * sn + z * cs) / 256;
        int den = zr + 180;
        if (den < 20) den = 20;
        xy[i * 2] = 320 + xr * 280 / den;
        xy[i * 2 + 1] = 240 - y * 280 / den;
    }
    for (i = 0; i < nf; i++) {
        int a = f[i * 3], b = f[i * 3 + 1], c = f[i * 3 + 2];
        if (a < 0 || b < 0 || c < 0 || a >= nv || b >= nv || c >= nv) continue;
        line(xy[a * 2], xy[a * 2 + 1], xy[b * 2], xy[b * 2 + 1], 0x00ffffffu);
        line(xy[b * 2], xy[b * 2 + 1], xy[c * 2], xy[c * 2 + 1], 0x00ffffffu);
        line(xy[c * 2], xy[c * 2 + 1], xy[a * 2], xy[a * 2 + 1], 0x00ffffffu);
    }
}

/* Infinit land drive — wireframe hills, infinite random terrain.
   Keys: W/Up gas, S/Down brake, A/D or Left/Right steer, Esc/q quit. */
#define DRV_K_UP 0x100
#define DRV_K_DN 0x101
#define DRV_K_LEFT 0x106
#define DRV_K_RIGHT 0x107
#define DRV_CELL 12
#define DRV_HALF 8
#define DRV_DEPTH 22

static u32 drv_hash(int x, int z) {
    u32 n = (u32)(x * 374761393) + (u32)(z * 668265263u);
    n = (n ^ (n >> 13)) * 1274126177u;
    return n;
}
static int drv_noise(int x, int z) {
    return (int)((drv_hash(x, z) >> 16) & 255);
}
/* Road wanders with z; hills rise away from the strip. */
static int drv_height(int gx, int gz) {
    int road, dx, h, h1, h2, h3;
    road = (sint64[(gz * 3) & 63] * 28) / 255;
    dx = gx - road;
    if (dx < 0) dx = -dx;
    h1 = drv_noise(gx, gz) & 31;
    h2 = drv_noise(gx >> 2, gz >> 2) & 63;
    h3 = drv_noise(gx >> 4, gz >> 4) & 90;
    h = h1 + h2 + h3;
    if (dx <= 5) {
        /* paved strip */
        h = (h * dx) / 8;
        if (h > 6) h = 6;
    } else if (dx < 14) {
        h = h / 2 + ((h / 2) * (dx - 5)) / 9;
    }
    return h;
}
static int drv_project(int wx, int wy, int wz, int cam_x, int cam_y, int cam_z, int cs, int sn,
                       int *sx, int *sy) {
    int dx = wx - cam_x;
    int dy = wy - cam_y;
    int dz = wz - cam_z;
    int xr = (dx * cs - dz * sn) / 256;
    int zr = (dx * sn + dz * cs) / 256;
    if (zr < 10) return -1;
    if (zr > 520) return -1;
    *sx = 320 + (xr * 300) / zr;
    *sy = 270 - (dy * 300) / zr;
    return 0;
}
static int drive_run(void) {
    int cam_x = 0, cam_z = 0, cam_y = 40;
    int speed = 4, yaw = 0; /* yaw 0..63 */
    int key = 0, frames = 0;
    int gx0, gz0, ix, iz;
    /* height samples live in DRAW_V scratch (same as model verts) */
    int *ht = (int *)DRAW_V;

    eko("draw drive");
    eko("infinit land  W/S gas  A/D steer  Esc quit");
    if (fb_on(640, 480)) {
        eko("no screen");
        return -1;
    }
    while (!key) {
        int cs = sint64[(yaw + 16) & 63];
        int sn = sint64[yaw & 63];
        int eye;
        int road_x;

        /* sample grid anchored to camera cell */
        gx0 = cam_x / DRV_CELL;
        gz0 = cam_z / DRV_CELL;
        for (iz = 0; iz <= DRV_DEPTH; iz++) {
            for (ix = -DRV_HALF; ix <= DRV_HALF; ix++) {
                int gx = gx0 + ix;
                int gz = gz0 + iz;
                ht[iz * (DRV_HALF * 2 + 1) + (ix + DRV_HALF)] = drv_height(gx, gz);
            }
        }
        road_x = (sint64[(gz0 * 3) & 63] * 28) / 255;
        eye = drv_height(gx0, gz0) + 18;
        cam_y = eye;

        fb_clear();
        /* sky wash (every other pixel — cheap on TCG) */
        {
            int y, x;
            for (y = 0; y < 190; y++)
                for (x = (y & 1); x < 640; x += 2)
                    pix(x, y, 0x00101828u);
        }
        line(0, 190, 639, 190, 0x00305070u);

        /* draw grid: along-x then along-z */
        for (iz = 0; iz < DRV_DEPTH; iz++) {
            for (ix = -DRV_HALF; ix < DRV_HALF; ix++) {
                int i0 = iz * (DRV_HALF * 2 + 1) + (ix + DRV_HALF);
                int i1 = i0 + 1;
                int i2 = (iz + 1) * (DRV_HALF * 2 + 1) + (ix + DRV_HALF);
                int wx0 = (gx0 + ix) * DRV_CELL;
                int wz0 = (gz0 + iz) * DRV_CELL;
                int wx1 = (gx0 + ix + 1) * DRV_CELL;
                int wz1 = (gz0 + iz + 1) * DRV_CELL;
                int sx0, sy0, sx1, sy1, sx2, sy2;
                u32 col = 0x0033aa55u;
                int rdx = (gx0 + ix) - road_x;
                if (rdx < 0) rdx = -rdx;
                if (rdx <= 5) col = 0x00ccbb66u;
                else if (ht[i0] > 80) col = 0x00aaccffu; /* snow tips */

                if (!drv_project(wx0, ht[i0], wz0, cam_x, cam_y, cam_z, cs, sn, &sx0, &sy0) &&
                    !drv_project(wx1, ht[i1], wz0, cam_x, cam_y, cam_z, cs, sn, &sx1, &sy1))
                    line(sx0, sy0, sx1, sy1, col);
                if (!drv_project(wx0, ht[i0], wz0, cam_x, cam_y, cam_z, cs, sn, &sx0, &sy0) &&
                    !drv_project(wx0, ht[i2], wz1, cam_x, cam_y, cam_z, cs, sn, &sx2, &sy2))
                    line(sx0, sy0, sx2, sy2, col);
            }
        }

        /* car overlay */
        line(292, 468, 320, 428, 0x00ffcc44u);
        line(320, 428, 348, 468, 0x00ffcc44u);
        line(292, 468, 348, 468, 0x00dd9911u);
        {
            int bar = speed * 6;
            if (bar > 120) bar = 120;
            if (bar > 0) line(16, 468, 16 + bar, 468, 0x00ff6644u);
        }

        /* move */
        cam_x += (speed * sn) / 64;
        cam_z += (speed * cs) / 64;
        if (speed > 0 && (frames & 7) == 0 && speed > 2)
            ; /* keep rolling */
        frames++;

        key = os_wait(35);
        if (!key) continue;
        if (key == 27 || key == 26 || key == 3 || key == 'q' || key == 'Q')
            break;
        if (key == 'w' || key == 'W' || key == DRV_K_UP) {
            speed += 1;
            if (speed > 18) speed = 18;
            key = 0;
        } else if (key == 's' || key == 'S' || key == DRV_K_DN) {
            speed -= 1;
            if (speed < 0) speed = 0;
            key = 0;
        } else if (key == 'a' || key == 'A' || key == DRV_K_LEFT) {
            yaw = (yaw - 1) & 63;
            key = 0;
        } else if (key == 'd' || key == 'D' || key == DRV_K_RIGHT) {
            yaw = (yaw + 1) & 63;
            key = 0;
        } else {
            /* ignore other keys so play continues */
            key = 0;
        }
    }
    leave_screen();
    eko("drive stop");
    say_u("frames", (u32)frames);
    return 0;
}

/* DVD-style floating "INFINIT OS" box. True corner hits are almost never —
   "once in a lifetime" (~1 in 1e6 wall-pairs). Any key exits. */
static u32 dvd_rnd_state = 0xC0FFEEu;
static u32 dvd_rnd(void) {
    dvd_rnd_state = dvd_rnd_state * 1664525u + 1013904223u;
    return dvd_rnd_state;
}
static void dvd_fill(int x, int y, int w, int h, u32 c) {
    int yy, xx;
    for (yy = 0; yy < h; yy++)
        for (xx = 0; xx < w; xx++) pix(x + xx, y + yy, c);
}
/* 5x7 caps for letters we need: space I N F T O S */
static int dvd_glyph(char ch, int row) {
    /* each value: 5 low bits, bit0 = left */
    static const u8 I[7] = {0x1f, 0x04, 0x04, 0x04, 0x04, 0x04, 0x1f};
    static const u8 N[7] = {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
    static const u8 F[7] = {0x1f, 0x01, 0x01, 0x0f, 0x01, 0x01, 0x01};
    static const u8 T[7] = {0x1f, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    static const u8 O[7] = {0x0e, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0e};
    static const u8 S[7] = {0x1e, 0x01, 0x01, 0x0e, 0x10, 0x10, 0x0f};
    const u8 *g = 0;
    if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 32);
    if (ch == 'I') g = I;
    else if (ch == 'N') g = N;
    else if (ch == 'F') g = F;
    else if (ch == 'T') g = T;
    else if (ch == 'O') g = O;
    else if (ch == 'S') g = S;
    else return 0;
    if (row < 0 || row > 6) return 0;
    return (int)g[row];
}
static void dvd_text(int x, int y, const char *s, u32 fg, int scale) {
    int cx = x;
    if (scale < 1) scale = 1;
    while (s && *s) {
        int row, col, bits;
        if (*s == ' ') {
            cx += 6 * scale;
            s++;
            continue;
        }
        for (row = 0; row < 7; row++) {
            bits = dvd_glyph(*s, row);
            for (col = 0; col < 5; col++) {
                if (bits & (1 << col)) {
                    int px = cx + col * scale;
                    int py = y + row * scale;
                    dvd_fill(px, py, scale, scale, fg);
                }
            }
        }
        cx += 6 * scale;
        s++;
    }
}
static u32 dvd_palette(int i) {
    static const u32 c[8] = {
        0x00ff3355u, 0x00ff9933u, 0x00ffee33u, 0x0033ff66u,
        0x0033ccffu, 0x003366ffu, 0x00cc33ffu, 0x00ff33ccu};
    return c[i & 7];
}
static int dvd_run(void) {
    /* box size: text "INFINIT OS" at scale 3 → ~10*6*3 = 180 wide, 7*3 tall + pad */
    const int bw = 200, bh = 56;
    const int W = 640, H = 480;
    int x = 40, y = 60, dx = 2, dy = 2;
    int key = 0, frames = 0, col_i = 0, flash = 0;
    u32 corners = 0;

    eko("draw dvd");
    eko("infinit OS banner  (corner = once in a lifetime)");
    if (fb_on(640, 480)) {
        eko("no screen");
        return -1;
    }
    dvd_rnd_state ^= (u32)frames + 0xA5A5u;
    while (!key) {
        int hit_x, hit_y;
        u32 boxc, fgc, edge;
        fb_clear();
        /* soft dark field */
        {
            int yy, xx;
            for (yy = 0; yy < H; yy += 2)
                for (xx = (yy & 2); xx < W; xx += 4)
                    pix(xx, yy, 0x00081018u);
        }
        boxc = flash > 0 ? 0x00ffffffu : dvd_palette(col_i);
        fgc = flash > 0 ? 0x00101010u : 0x00101020u;
        edge = flash > 0 ? 0x00ffeebbu : boxc;
        /* floating box */
        dvd_fill(x, y, bw, bh, boxc);
        dvd_fill(x + 3, y + 3, bw - 6, bh - 6, fgc);
        dvd_text(x + 14, y + 16, "INFINIT OS", boxc, 3);
        /* thin rim */
        line(x, y, x + bw - 1, y, edge);
        line(x, y + bh - 1, x + bw - 1, y + bh - 1, edge);
        line(x, y, x, y + bh - 1, edge);
        line(x + bw - 1, y, x + bw - 1, y + bh - 1, edge);

        if (flash > 0) flash--;
        if ((frames & 511) == 0) col_i = (col_i + 1) & 7;

        x += dx;
        y += dy;
        hit_x = (x <= 0 || x + bw >= W);
        hit_y = (y <= 0 || y + bh >= H);
        if (hit_x && hit_y) {
            /* Almost always dodge a true corner — once-in-a-lifetime allow. */
            if ((dvd_rnd() % 1000000u) != 0) {
                if (dvd_rnd() & 1) {
                    x -= dx; /* undo x; only bounce Y this frame */
                    hit_x = 0;
                } else {
                    y -= dy;
                    hit_y = 0;
                }
            } else {
                corners++;
                flash = 120;
                eko("CORNER");
            }
        }
        if (hit_x) {
            dx = -dx;
            if (x < 0) x = 0;
            if (x + bw > W) x = W - bw;
        }
        if (hit_y) {
            dy = -dy;
            if (y < 0) y = 0;
            if (y + bh > H) y = H - bh;
        }
        frames++;
        key = os_wait(32);
        if (key == 27 || key == 26 || key == 3 || key == 'q' || key == 'Q')
            break;
        if (key) {
            /* any other key also exits (screensaver style) */
            break;
        }
    }
    leave_screen();
    eko("dvd stop");
    say_u("frames", (u32)frames);
    say_u("corners", corners);
    return 0;
}

int house_draw(const char *rest) {
    int fl = 0, nv = 0, nf = 0, ang = 0, key = 0;
    const char *p = rest ? rest : "";
    char name[64];
    int k = 0;
    while (*p == ' ') p++;
    if (p[0] == 'f' && p[1] == 'l' && p[2] == 'o' && p[3] == 'a' && p[4] == 't' &&
        (p[5] == 0 || p[5] == ' ')) {
        fl = 1;
        p += 5;
        while (*p == ' ') p++;
    } else if (p[0] == 'i' && p[1] == 'n' && p[2] == 't' && (p[3] == 0 || p[3] == ' ')) {
        fl = 0;
        p += 3;
        while (*p == ' ') p++;
    }
    while (*p && *p != ' ' && k < 63) name[k++] = *p++;
    name[k] = 0;
    if (streq_h(name, "drive") || streq_h(name, "land") || streq_h(name, "car") ||
        streq_h(name, "infinitland"))
        return drive_run();
    if (streq_h(name, "dvd") || streq_h(name, "logo") || streq_h(name, "banner") ||
        streq_h(name, "floatbox") || streq_h(name, "bouncer"))
        return dvd_run();
    if (!name[0] || streq_h(name, "cube") || streq_h(name, "box"))
        cube_model(fl, &nv, &nf);
    else if (streq_h(name, "pyramid") || streq_h(name, "pryamid") ||
             streq_h(name, "tetra") || streq_h(name, "cone"))
        pyramid_model(fl, &nv, &nf);
    else if (streq_h(name, "ball") || streq_h(name, "sphere") || streq_h(name, "orb"))
        ball_model(fl, &nv, &nf);
    else {
        u32 n = 0, got = 0;
        if (ifs_stat(name, &n) || n + 1 > H_FILE_N || ifs_read(name, (u8 *)H_FILE, H_FILE_N, &got)) {
            eko("no file");
            return -1;
        }
        ((u8 *)H_FILE)[got] = 0;
        if (load_model((u8 *)H_FILE, got, fl, &nv, &nf)) {
            eko("draw bad");
            return -1;
        }
    }
    eko(fl ? "draw float" : "draw int");
    say_u("verts", (u32)nv);
    say_u("faces", (u32)nf);
    if (fb_on(640, 480)) {
        eko("no screen");
        return -1;
    }
    while (!key) {
        fb_clear();
        project(fl, ang, nv, nf);
        ang = (ang + 1) & 63;
        key = os_wait(40);
    }
    leave_screen();
    eko("draw stop");
    return 0;
}

/* CPU pixel buffer — runtime WxH (tiny → 8K), 0x00RRGGBB.
   Default 640×480 at SH_LO. Larger modes relocate past fmath into SH_HI.
   Physical DISPI mode may differ; present bilinear-scales with letterbox. */
#define FB_MIN_W 30
#define FB_MIN_H 30
/* HomeDesk usable floor — never leave the user stuck on a postage-stamp LFB. */
#define HD_DESK_MIN_W 640
#define HD_DESK_MIN_H 480
#define FB_MAX_W 7680
#define FB_MAX_H 4320
#define FB_LIST_MAX_W 3840 /* compositor preset list tops out at 4K */
#define FB_LIST_MAX_H 2160
#define SH_LO_BASE 0x04000000UL
#define SH_LO_END 0x04800000UL /* fmath arena starts here */
#define SH_HI_BASE 0x10000000UL
#define WALL_LO_BASE 0x03800000UL
#define WALL_HI_BASE 0x20000000UL
/* Decoded wallpaper source kept for live zoom/stretch (no PNG re-decode). */
#define WALL_SRC_BASE 0x05400000UL
#define WALL_SRC_CAP 0x00800000u /* 8 MiB ≈ 1920×1080 BGRA */

/* Exported for bones.S (fb_fill_span / fb_roundbox) and mouse clamp. */
int sh_w = 640;
int sh_h = 480;
unsigned long sh_buf = SH_LO_BASE;

static int phys_w = 640, phys_h = 480;
static unsigned long wall_buf = WALL_LO_BASE;
static int fb_mode_dirty;
static int hd_wall_ready; /* defined use; wallpaper cleared on mode change */
static int wall_sw, wall_sh; /* source size in WALL_SRC_BASE */
static int wall_src_ok;
static int wall_fit; /* 0 stretch 1 cover 2 contain 3 center */
static int wall_zoom_milli = 1000; /* 1000 = 1× */
static u32 wall_pad_rgb; /* letterbox / pillarbox fill */
void os_fb_wall_apply(void);

static u64 sh_bytes_need(int w, int h) {
    return (u64)w * (u64)h * 4ull;
}
static int fb_dims_ok(int w, int h) {
    if (w < FB_MIN_W || h < FB_MIN_H) return 0;
    if (w > FB_MAX_W || h > FB_MAX_H) return 0;
    /* Bochs DISPI width/height registers are 16-bit. */
    if (w > 65535 || h > 65535) return 0;
    return 1;
}
static void sh_place(int w, int h) {
    u64 need = sh_bytes_need(w, h);
    if (need <= (SH_LO_END - SH_LO_BASE)) {
        sh_buf = SH_LO_BASE;
        wall_buf = WALL_LO_BASE;
    } else {
        sh_buf = SH_HI_BASE;
        wall_buf = WALL_HI_BASE;
    }
}
static u32 sample_bilinear(const u32 *src, int sw, int sh, int fx, int fy) {
    /* fx/fy are 16.16 fixed-point in source pixel space. */
    int x0, y0, x1, y1, tx, ty;
    u32 c00, c10, c01, c11;
    u32 r, g, b;
    if (sw < 1 || sh < 1) return 0;
    if (fx < 0) fx = 0;
    if (fy < 0) fy = 0;
    x0 = fx >> 16;
    y0 = fy >> 16;
    if (x0 >= sw) x0 = sw - 1;
    if (y0 >= sh) y0 = sh - 1;
    x1 = x0 + 1;
    y1 = y0 + 1;
    if (x1 >= sw) x1 = sw - 1;
    if (y1 >= sh) y1 = sh - 1;
    tx = fx & 0xffff;
    ty = fy & 0xffff;
    c00 = src[(u32)y0 * (u32)sw + (u32)x0];
    c10 = src[(u32)y0 * (u32)sw + (u32)x1];
    c01 = src[(u32)y1 * (u32)sw + (u32)x0];
    c11 = src[(u32)y1 * (u32)sw + (u32)x1];
#define LERP(a, b, t) ((u32)(a) + ((((u32)(b) - (u32)(a)) * (u32)(t)) >> 16))
    r = LERP(LERP((c00 >> 16) & 255, (c10 >> 16) & 255, tx),
             LERP((c01 >> 16) & 255, (c11 >> 16) & 255, tx), ty);
    g = LERP(LERP((c00 >> 8) & 255, (c10 >> 8) & 255, tx),
             LERP((c01 >> 8) & 255, (c11 >> 8) & 255, tx), ty);
    b = LERP(LERP(c00 & 255, c10 & 255, tx), LERP(c01 & 255, c11 & 255, tx), ty);
#undef LERP
    return (r << 16) | (g << 8) | b;
}
/* Subpixel layout for sleek present (integer FB + patterned channel filter). */
enum {
    SUBPX_OFF = 0,
    SUBPX_RGB,     /* horizontal RGB stripe (ClearType-like) */
    SUBPX_BGR,     /* horizontal BGR */
    SUBPX_VSTRIPE, /* vertical RGB stripe */
    SUBPX_PENTILE, /* PenTile-ish shared green */
    SUBPX_RGBW,    /* RGB + white boost */
    SUBPX_BAYER,   /* Bayer delta dither */
    SUBPX_DELTA,   /* spatial delta soften */
    SUBPX_ALPHA,   /* global alpha over black */
    SUBPX_QUAD,    /* 2×2 quad-pixel cells */
    SUBPX_SINGLE   /* identity (explicit single-pixel) */
};
static int subpx_mode = SUBPX_OFF;
static int subpx_alpha_milli = 1000; /* for SUBPX_ALPHA */
static u32 *subpx_prev; /* optional previous frame at 0x03E00000 for delta */

static u32 subpx_blend_ch(u32 a, u32 b, int w /*0..256*/) {
    return (u32)(((int)a * (256 - w) + (int)b * w) >> 8);
}
static void subpx_apply(int dw, int dh) {
    int x, y;
    if (!fb || subpx_mode == SUBPX_OFF || subpx_mode == SUBPX_SINGLE) return;
    if (dw > fb_w) dw = fb_w;
    if (dh > fb_h) dh = fb_h;
    if (dw < 1 || dh < 1) return;
    if ((u64)dw * (u64)dh * 4ull > (u64)fb_vram_bytes) return;
    if (subpx_mode == SUBPX_ALPHA) {
        int a = subpx_alpha_milli;
        if (a >= 1000) return;
        if (a <= 0) {
            for (y = 0; y < dh; y++)
                for (x = 0; x < dw; x++) fb_put(x, y, 0);
            return;
        }
        for (y = 0; y < dh; y++)
            for (x = 0; x < dw; x++) {
                u32 c = fb_get(x, y);
                u32 r = ((c >> 16) & 255) * (u32)a / 1000u;
                u32 g = ((c >> 8) & 255) * (u32)a / 1000u;
                u32 b = (c & 255) * (u32)a / 1000u;
                fb_put(x, y, (r << 16) | (g << 8) | b);
            }
        return;
    }
    for (y = 0; y < dh; y++) {
        for (x = 0; x < dw; x++) {
            u32 c = fb_get(x, y);
            u32 r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
            int phase = (subpx_mode == SUBPX_VSTRIPE) ? (y % 3) : (x % 3);
            if (subpx_mode == SUBPX_RGB) {
                if (phase == 0) {
                    g = subpx_blend_ch(g, 0, 96);
                    b = subpx_blend_ch(b, 0, 128);
                } else if (phase == 1) {
                    r = subpx_blend_ch(r, 0, 96);
                    b = subpx_blend_ch(b, 0, 96);
                } else {
                    r = subpx_blend_ch(r, 0, 128);
                    g = subpx_blend_ch(g, 0, 96);
                }
            } else if (subpx_mode == SUBPX_BGR) {
                if (phase == 0) {
                    r = subpx_blend_ch(r, 0, 128);
                    g = subpx_blend_ch(g, 0, 96);
                } else if (phase == 1) {
                    r = subpx_blend_ch(r, 0, 96);
                    b = subpx_blend_ch(b, 0, 96);
                } else {
                    g = subpx_blend_ch(g, 0, 96);
                    b = subpx_blend_ch(b, 0, 128);
                }
            } else if (subpx_mode == SUBPX_VSTRIPE) {
                if (phase == 0) {
                    g = (g * 160) >> 8;
                    b = (b * 128) >> 8;
                } else if (phase == 1) {
                    r = (r * 160) >> 8;
                    b = (b * 160) >> 8;
                } else {
                    r = (r * 128) >> 8;
                    g = (g * 160) >> 8;
                }
            } else if (subpx_mode == SUBPX_PENTILE) {
                /* RG / BG checker — shared green weight */
                if (((x ^ y) & 1) == 0) {
                    b = (b * 96) >> 8;
                    g = (g * 288) >> 8;
                    if (g > 255) g = 255;
                } else {
                    r = (r * 96) >> 8;
                    g = (g * 288) >> 8;
                    if (g > 255) g = 255;
                }
            } else if (subpx_mode == SUBPX_RGBW) {
                u32 w = (r + g + b) / 3;
                r = (r * 200 + w * 56) >> 8;
                g = (g * 200 + w * 56) >> 8;
                b = (b * 200 + w * 56) >> 8;
                if (r > 255) r = 255;
                if (g > 255) g = 255;
                if (b > 255) b = 255;
            } else if (subpx_mode == SUBPX_BAYER) {
                static const int bay[4][4] = {{0, 8, 2, 10},
                                             {12, 4, 14, 6},
                                             {3, 11, 1, 9},
                                             {15, 7, 13, 5}};
                int t = bay[y & 3][x & 3] - 8;
                int rr = (int)r + t, gg = (int)g + t, bb = (int)b + t;
                if (rr < 0) rr = 0;
                if (gg < 0) gg = 0;
                if (bb < 0) bb = 0;
                if (rr > 255) rr = 255;
                if (gg > 255) gg = 255;
                if (bb > 255) bb = 255;
                r = (u32)rr;
                g = (u32)gg;
                b = (u32)bb;
            } else if (subpx_mode == SUBPX_DELTA) {
                u32 pr = r, pg = g, pb = b;
                if (x > 0) {
                    u32 L = fb_get(x - 1, y);
                    pr = subpx_blend_ch((L >> 16) & 255, r, 160);
                    pg = subpx_blend_ch((L >> 8) & 255, g, 160);
                    pb = subpx_blend_ch(L & 255, b, 160);
                }
                r = pr;
                g = pg;
                b = pb;
            } else if (subpx_mode == SUBPX_QUAD) {
                /* 2×2 cell: push chroma to quadrant corners */
                int qx = x & 1, qy = y & 1;
                if (qx == 0 && qy == 0) {
                    g = (g * 180) >> 8;
                    b = (b * 180) >> 8;
                } else if (qx == 1 && qy == 0) {
                    r = (r * 180) >> 8;
                    b = (b * 180) >> 8;
                } else if (qx == 0 && qy == 1) {
                    r = (r * 180) >> 8;
                    g = (g * 180) >> 8;
                } else {
                    /* white-ish average boost */
                    u32 w = (r + g + b) / 3;
                    r = (r + w) >> 1;
                    g = (g + w) >> 1;
                    b = (b + w) >> 1;
                }
            }
            fb_put(x, y, (r << 16) | (g << 8) | b);
        }
    }
    (void)subpx_prev;
}

static void present_scaled(void) {
    const u32 *src = (const u32 *)sh_buf;
    int dw = fb_w, dh = fb_h, sw = sh_w, shh = sh_h;
    int x, y;
    /* Bilinear stretch design → live LFB (VRAM-safe via fb_put). */
    if (!fb || sw < 1 || shh < 1 || dw < 1 || dh < 1) return;
    for (y = 0; y < dh; y++) {
        int y_fp = (int)((((u64)y * (u64)shh) << 16) / (u64)dh);
        for (x = 0; x < dw; x++) {
            int x_fp = (int)((((u64)x * (u64)sw) << 16) / (u64)dw);
            fb_put(x, y, sample_bilinear(src, sw, shh, x_fp, y_fp));
        }
    }
    /* Subpixel filter softens text/icons — only when user enabled it. */
    if (subpx_mode != SUBPX_OFF && subpx_mode != SUBPX_SINGLE) subpx_apply(dw, dh);
}

int os_fb_subpx_mode(void) { return subpx_mode; }
int os_fb_subpx_set(const char *name) {
    if (!name || !name[0] || name[0] == 'o' /* off */) {
        if (!name || !name[0] ||
            (name[0] == 'o' && name[1] == 'f' && name[2] == 'f')) {
            subpx_mode = SUBPX_OFF;
            return 0;
        }
    }
    if (name[0] == 'r' && name[1] == 'g' && name[2] == 'b' && name[3] == 'w') {
        subpx_mode = SUBPX_RGBW;
        return 0;
    }
    if (name[0] == 'r' && name[1] == 'g' && name[2] == 'b' && name[3] == 0) {
        subpx_mode = SUBPX_RGB;
        return 0;
    }
    if (name[0] == 'b' && name[1] == 'g' && name[2] == 'r') {
        subpx_mode = SUBPX_BGR;
        return 0;
    }
    if (name[0] == 'v' || (name[0] == 'v' && name[1] == 'e')) {
        subpx_mode = SUBPX_VSTRIPE;
        return 0;
    }
    if (name[0] == 'p' && name[1] == 'e') {
        subpx_mode = SUBPX_PENTILE;
        return 0;
    }
    if (name[0] == 'b' && name[1] == 'a') {
        subpx_mode = SUBPX_BAYER;
        return 0;
    }
    if (name[0] == 'd' && name[1] == 'e') {
        subpx_mode = SUBPX_DELTA;
        return 0;
    }
    if (name[0] == 'a' && name[1] == 'l') {
        subpx_mode = SUBPX_ALPHA;
        return 0;
    }
    if (name[0] == 'q') {
        subpx_mode = SUBPX_QUAD;
        return 0;
    }
    if (name[0] == 's' && name[1] == 'i') {
        subpx_mode = SUBPX_SINGLE;
        return 0;
    }
    if (name[0] == 'o' && name[1] == 'n') {
        subpx_mode = SUBPX_RGB;
        return 0;
    }
    return -1;
}
void os_fb_subpx_alpha(int milli) {
    if (milli < 0) milli = 0;
    if (milli > 1000) milli = 1000;
    subpx_alpha_milli = milli;
}
void os_fb_subpx_name(char *out, int cap) {
    const char *n = "off";
    if (!out || cap < 4) return;
    switch (subpx_mode) {
    case SUBPX_RGB:
        n = "rgb";
        break;
    case SUBPX_BGR:
        n = "bgr";
        break;
    case SUBPX_VSTRIPE:
        n = "vstripe";
        break;
    case SUBPX_PENTILE:
        n = "pentile";
        break;
    case SUBPX_RGBW:
        n = "rgbw";
        break;
    case SUBPX_BAYER:
        n = "bayer";
        break;
    case SUBPX_DELTA:
        n = "delta";
        break;
    case SUBPX_ALPHA:
        n = "alpha";
        break;
    case SUBPX_QUAD:
        n = "quad";
        break;
    case SUBPX_SINGLE:
        n = "single";
        break;
    default:
        n = "off";
        break;
    }
    {
        int i = 0;
        while (n[i] && i + 1 < cap) {
            out[i] = n[i];
            i++;
        }
        out[i] = 0;
    }
}
static void shade_blend(int x, int y, u32 c, int op_milli);
/* Subpixel (milli-pixel) AA plot for sleek GUI dots. */
void os_fb_pixel_sub(int x_milli, int y_milli, unsigned color, int op_milli) {
    int x0 = x_milli / 1000, y0 = y_milli / 1000;
    int fx = x_milli % 1000, fy = y_milli % 1000;
    int x1 = x0 + 1, y1 = y0 + 1;
    int w00, w10, w01, w11;
    if (fx < 0) fx = 0;
    if (fy < 0) fy = 0;
    if (op_milli < 0) op_milli = 0;
    if (op_milli > 1000) op_milli = 1000;
    w00 = ((1000 - fx) * (1000 - fy)) / 1000;
    w10 = (fx * (1000 - fy)) / 1000;
    w01 = ((1000 - fx) * fy) / 1000;
    w11 = (fx * fy) / 1000;
    w00 = w00 * op_milli / 1000;
    w10 = w10 * op_milli / 1000;
    w01 = w01 * op_milli / 1000;
    w11 = w11 * op_milli / 1000;
    if (w00 > 0) shade_blend(x0, y0, color, w00);
    if (w10 > 0) shade_blend(x1, y0, color, w10);
    if (w01 > 0) shade_blend(x0, y1, color, w01);
    if (w11 > 0) shade_blend(x1, y1, color, w11);
}

int os_fb_mode_ex(int pw, int ph, int vw, int vh);
int os_fb_mode(int w, int h) { return os_fb_mode_ex(w, h, w, h); }
void os_fb_get_size(int *vw, int *vh, int *pw, int *ph) {
    if (vw) *vw = sh_w;
    if (vh) *vh = sh_h;
    if (pw) *pw = phys_w;
    if (ph) *ph = phys_h;
}
/* Probe Bochs/QEMU DISPI for the host monitor (adapter) max size. */
int os_fb_monitor_size(int *ow, int *oh) {
    unsigned short who, mw, mh, prev_en;
    int w, h;
    dispi(0, 0xb0c4);
    who = dispi_r(0);
    if (who < 0xb0c0 || who > 0xb0c5) {
        if (ow) *ow = 640;
        if (oh) *oh = 480;
        return -1;
    }
    /*
     * GETCAPS: bit1 of enable. NEVER leave enable cleared — that blanked /
     * corrupted the live HomeDesk LFB whenever Res opened or Monitor was probed.
     */
    prev_en = dispi_r(4);
    dispi(4, 0x02);
    mw = dispi_r(1);
    mh = dispi_r(2);
    /* Restore prior enable (or LFB-on) so the framebuffer keeps running. */
    if (prev_en & 0x01)
        dispi(4, prev_en);
    else
        dispi(4, 0x41);
    w = (int)mw;
    h = (int)mh;
    if (w < 320 || h < 240 || w > 7680 || h > 4320) {
        w = 1024;
        h = 768;
    }
    fb_clamp_wh(&w, &h); /* enforces FB_PHYS_MAX + VRAM_SAFE */
    if (ow) *ow = w;
    if (oh) *oh = h;
    return 0;
}
#define HD_DESIGN_W 640
#define HD_DESIGN_H 480
/* Physical + custom design canvas (aspect-matched virt size). */
int os_fb_mode_desk_ex(int pw, int ph, int vw, int vh) {
    if (pw < HD_DESK_MIN_W) pw = HD_DESIGN_W;
    if (ph < HD_DESK_MIN_H) ph = HD_DESIGN_H;
    if (vw < HD_DESK_MIN_W) vw = HD_DESIGN_W;
    if (vh < HD_DESK_MIN_H) vh = HD_DESIGN_H;
    /* Guest LFB stays ≤ FB_PHYS_MAX (QEMU 2.11 + bare Bochs-safe). */
    fb_clamp_wh(&pw, &ph);
    fb_clamp_wh(&vw, &vh);
    if (pw < HD_DESK_MIN_W) pw = HD_DESK_MIN_W;
    if (ph < HD_DESK_MIN_H) ph = HD_DESK_MIN_H;
    /*
     * Prefer 1:1 after clamp — mismatched phys/design forced a scaled present
     * that looked blocky and fought the desk-snap buffers.
     */
    vw = pw;
    vh = ph;
    return os_fb_mode_ex(pw, ph, vw, vh);
}
/*
 * HomeDesk Res: always 1:1 phys==design after clamp.
 * Floor 640×480 so a bad Keep / reboot cannot trap the desk at 30×30.
 */
int os_fb_mode_desk(int pw, int ph) {
    if (pw < HD_DESK_MIN_W) pw = HD_DESK_MIN_W;
    if (ph < HD_DESK_MIN_H) ph = HD_DESK_MIN_H;
    fb_clamp_wh(&pw, &ph);
    if (pw < HD_DESK_MIN_W) pw = HD_DESK_MIN_W;
    if (ph < HD_DESK_MIN_H) ph = HD_DESK_MIN_H;
    return os_fb_mode_ex(pw, ph, pw, ph);
}
/* Default = 640×480 1:1 (QEMU-safe). Host SDL scales the window. */
int os_fb_mode_monitor(void) {
    return os_fb_mode_ex(HD_DESIGN_W, HD_DESIGN_H, HD_DESIGN_W, HD_DESIGN_H);
}

static void shade(int x, int y, u32 c) {
    u32 *b = (u32 *)sh_buf;
    if (x < 0 || y < 0 || x >= sh_w || y >= sh_h) return;
    b[(u32)y * (u32)sh_w + (u32)x] = c;
}
/* Compositor blend: op_milli 0=keep dst, 1000=full src (decimal opacity * 1000). */
static u32 blend_u32(u32 dst, u32 src, int op_milli) {
    u32 dr, dg, db, sr, sg, sb;
    if (op_milli >= 1000) return src;
    if (op_milli <= 0) return dst;
    dr = (dst >> 16) & 255u;
    dg = (dst >> 8) & 255u;
    db = dst & 255u;
    sr = (src >> 16) & 255u;
    sg = (src >> 8) & 255u;
    sb = src & 255u;
    dr = (sr * (u32)op_milli + dr * (u32)(1000 - op_milli)) / 1000u;
    dg = (sg * (u32)op_milli + dg * (u32)(1000 - op_milli)) / 1000u;
    db = (sb * (u32)op_milli + db * (u32)(1000 - op_milli)) / 1000u;
    return (dr << 16) | (dg << 8) | db;
}
static void shade_blend(int x, int y, u32 c, int op_milli) {
    u32 *b = (u32 *)sh_buf;
    u32 *p;
    if (x < 0 || y < 0 || x >= sh_w || y >= sh_h) return;
    if (op_milli >= 1000) {
        shade(x, y, c);
        return;
    }
    p = b + (u32)y * (u32)sh_w + (u32)x;
    *p = blend_u32(*p, c, op_milli);
}
void os_fb_clear(unsigned color) {
    mem_fill32((void *)sh_buf, (u32)color, (u64)sh_w * (u64)sh_h);
}
int os_fb_px_set(int x, int y, u32 color); /* defined with pixel-object store */
void os_fb_pixel(int x, int y, unsigned color) {
    if (fb_store_mode) os_fb_px_set(x, y, color);
    else shade(x, y, color);
}
void os_fb_line(int x0, int y0, int x1, int y1, unsigned color) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    int sx = dx < 0 ? -1 : 1;
    int sy = dy < 0 ? -1 : 1;
    int adx = dx < 0 ? -dx : dx;
    int ady = dy < 0 ? -dy : dy;
    int err = adx - ady, n = 0;
    for (;;) {
        int e2;
        shade(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        if (++n > 2000) break;
        e2 = err * 2;
        if (e2 > -ady) {
            err -= ady;
            x0 += sx;
        }
        if (e2 < adx) {
            err += adx;
            y0 += sy;
        }
    }
}
void os_fb_box(int x, int y, int w, int h, unsigned color) {
    int yy;
    u32 *b = (u32 *)sh_buf;
    if (w < 0) {
        x += w;
        w = -w;
    }
    if (h < 0) {
        y += h;
        h = -h;
    }
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (y < 0) {
        h += y;
        y = 0;
    }
    if (x + w > sh_w) w = sh_w - x;
    if (y + h > sh_h) h = sh_h - y;
    if (w < 1 || h < 1) return;
    for (yy = 0; yy < h; yy++)
        mem_fill32(b + (u32)(y + yy) * (u32)sh_w + (u32)x, (u32)color, (u64)w);
}
int os_fb_get(int x, int y) {
    u32 *b = (u32 *)sh_buf;
    if (x < 0 || y < 0 || x >= sh_w || y >= sh_h) return -1;
    return (int)b[(u32)y * (u32)sh_w + (u32)x];
}
/*
 * Live cursor on the LFB only. Light core, offset drop shadow, optional neon rim.
 * Underlay restore avoids full-screen present on pointer moves (high-res safe).
 */
#define CUR_R_MIN 2
#define CUR_R_MAX 18
#define CUR_HALO 6 /* neon bloom outside the disc */
#define CUR_SH 5   /* soft drop-shadow spread */
/* Half-extent: disc + halo + shadow offset/spread. */
#define CUR_PAD (CUR_R_MAX + CUR_HALO + CUR_SH + CUR_R_MAX / 2 + 4)
#define CUR_BOX (CUR_PAD * 2 + 1)
static u32 cur_under[CUR_BOX * CUR_BOX];
static int cur_live, cur_lx, cur_ly, cur_span, cur_logical;
static int cur_size_milli = 1000; /* Compositor Cursor → radius */
static int cur_glow_on = 1;
static u32 cur_glow_col = 0x0000e5ffu;
static int cur_paint_glow;
static u32 cur_paint_col;
static void cur_restore(void);

void os_fb_cursor_set_size(int milli) {
    if (milli < 250) milli = 250;
    if (milli > 4000) milli = 4000;
    cur_size_milli = milli;
}
/* Neon rim. on=0 draws no colored glow (the light core and drop shadow stay). */
void os_fb_cursor_set_glow(int on, unsigned color) {
    int n = on ? 1 : 0;
    u32 c = (u32)color & 0x00ffffffu;
    if (cur_glow_on == n && cur_glow_col == c) return;
    cur_restore();
    cur_glow_on = n;
    cur_glow_col = c;
}
static int cur_radius_from_size(void) {
    /* 250→2px … 1000→7px … 4000→18px */
    int r = CUR_R_MIN + ((cur_size_milli - 250) * (CUR_R_MAX - CUR_R_MIN)) / 3750;
    if (r < CUR_R_MIN) r = CUR_R_MIN;
    if (r > CUR_R_MAX) r = CUR_R_MAX;
    return r;
}

static void cur_restore(void) {
    int dy, dx, i = 0, s;
    if (!fb || !cur_live) {
        cur_live = 0;
        return;
    }
    s = cur_span > 0 ? cur_span : 1;
    if (s > CUR_PAD) s = CUR_PAD;
    for (dy = -s; dy <= s; dy++) {
        for (dx = -s; dx <= s; dx++, i++) {
            int px = cur_lx + dx, py = cur_ly + dy;
            if (px < 0 || py < 0 || px >= fb_w || py >= fb_h) continue;
            /* Direct store — faster than fb_put at large radii / high res. */
            {
                u32 idx = (u32)py * (u32)fb_w + (u32)px;
                if ((u64)(idx + 1) * 4ull <= (u64)fb_vram_bytes) fb[idx] = cur_under[i];
            }
        }
    }
    cur_live = 0;
}
/* 0 at the rim, 1000 at the center. Quadratic so the edge fades instead of stepping. */
static int cur_fall(int d2, int r2) {
    int t;
    if (d2 >= r2 || r2 < 1) return 0;
    t = 1000 - (d2 * 1000) / r2;
    if (t < 0) t = 0;
    if (t > 1000) t = 1000;
    return (t * t) / 1000;
}
/* Map design/shadow coords → physical pixels (scaled desk). */
static void cur_map_xy(int x, int y, int *ox, int *oy) {
    if (phys_w == sh_w && phys_h == sh_h) {
        *ox = x;
        *oy = y;
        return;
    }
    if (sh_w < 1) sh_w = 1;
    if (sh_h < 1) sh_h = 1;
    *ox = (int)(((u64)x * (u64)phys_w) / (u64)sh_w);
    *oy = (int)(((u64)y * (u64)phys_h) / (u64)sh_h);
}

/* ---- Resolution JIT: tasm-style x86-64 present baked for current WxH ---- */
#define FB_JIT_BASE 0x03C00000UL
#define FB_JIT_CAP 2048u
#define FB_JIT_MAGIC 0x334A4642u /* "BFJ3" little-endian tag */
typedef void (*fb_jit_fn)(volatile u32 *dst, const u32 *src);
static u8 *fb_jit_code = (u8 *)FB_JIT_BASE;
static u32 fb_jit_len;
static int fb_jit_on;
static int fb_jit_pw, fb_jit_ph, fb_jit_vw, fb_jit_vh;
static int fb_jit_kind; /* 1=1:1 copy  2=scaled thunk */

static void jemit(u8 b) {
    if (fb_jit_len < FB_JIT_CAP) fb_jit_code[fb_jit_len++] = b;
}
static void jemit32(u32 v) {
    jemit((u8)v);
    jemit((u8)(v >> 8));
    jemit((u8)(v >> 16));
    jemit((u8)(v >> 24));
}
static void jemit64(u64 v) {
    int i;
    for (i = 0; i < 8; i++) jemit((u8)(v >> (8 * i)));
}
/* mov r64, imm64  — reg encoding: 0=rax … 7=rdi (SysV uses rdi=7 rsi=6 rdx=2 rcx=1) */
static void jemit_mov_imm(int reg, u64 v) {
    u8 rex = (u8)(0x48 | ((reg & 8) ? 1 : 0));
    jemit(rex);
    jemit((u8)(0xb8 + (reg & 7)));
    jemit64(v);
}

static void jit_emit_copy_1to1(u64 bytes) {
    /* void f(dst=rdi, src=rsi): rep movsq of bytes (rounded down to 8). */
    u64 q = bytes >> 3;
    u64 rem = bytes & 7;
    /* mov rcx, q */
    jemit_mov_imm(1, q); /* rcx */
    /* rep movsq */
    jemit(0xf3);
    jemit(0x48);
    jemit(0xa5);
    if (rem) {
        jemit_mov_imm(1, rem);
        jemit(0xf3);
        jemit(0xa4); /* rep movsb */
    }
    jemit(0xc3); /* ret */
}

static void jit_emit_call_scaled(void) {
    /* Keep bilinear quality: call present_scaled, then ret.
       Args ignored — present_scaled uses globals. */
    /* push rdi; push rsi — preserve unused */
    jemit(0x57);
    jemit(0x56);
    jemit_mov_imm(0, (u64)(void *)present_scaled); /* rax */
    jemit(0xff);
    jemit(0xd0); /* call *rax */
    jemit(0x5e);
    jemit(0x5f);
    jemit(0xc3);
}

int os_fb_jit_compile(void) {
    u64 bytes;
    fb_jit_len = 0;
    fb_jit_on = 0;
    if (!fb_dims_ok(phys_w, phys_h) || !fb_dims_ok(sh_w, sh_h)) return -1;
    if (phys_w == sh_w && phys_h == sh_h) {
        bytes = (u64)sh_w * (u64)sh_h * 4ull;
        jit_emit_copy_1to1(bytes);
        fb_jit_kind = 1;
    } else {
        jit_emit_call_scaled();
        fb_jit_kind = 2;
    }
    if (fb_jit_len < 2 || fb_jit_len >= FB_JIT_CAP) return -1;
    fb_jit_pw = phys_w;
    fb_jit_ph = phys_h;
    fb_jit_vw = sh_w;
    fb_jit_vh = sh_h;
    fb_jit_on = 1;
    return 0;
}
void os_fb_jit_clear(void) {
    fb_jit_on = 0;
    fb_jit_len = 0;
    fb_jit_kind = 0;
}
int os_fb_jit_active(void) { return fb_jit_on; }
void os_fb_jit_info(char *buf, int cap) {
    int n = 0;
    char t[16];
    int ti, j, v;
    if (!buf || cap < 8) return;
    if (!fb_jit_on) {
        buf[0] = 'o';
        buf[1] = 'f';
        buf[2] = 'f';
        buf[3] = 0;
        return;
    }
    /* "1920x1080" or "1920x1080<-640x480" */
    v = fb_jit_pw;
    ti = 0;
    if (!v) t[ti++] = '0';
    else
        while (v && ti < 12) {
            t[ti++] = (char)('0' + (v % 10));
            v /= 10;
        }
    for (j = ti - 1; j >= 0 && n + 1 < cap; j--) buf[n++] = t[j];
    if (n + 1 < cap) buf[n++] = 'x';
    v = fb_jit_ph;
    ti = 0;
    if (!v) t[ti++] = '0';
    else
        while (v && ti < 12) {
            t[ti++] = (char)('0' + (v % 10));
            v /= 10;
        }
    for (j = ti - 1; j >= 0 && n + 1 < cap; j--) buf[n++] = t[j];
    if (fb_jit_kind == 2 && n + 12 < cap) {
        buf[n++] = '<';
        buf[n++] = '-';
        v = fb_jit_vw;
        ti = 0;
        if (!v) t[ti++] = '0';
        else
            while (v && ti < 12) {
                t[ti++] = (char)('0' + (v % 10));
                v /= 10;
            }
        for (j = ti - 1; j >= 0 && n + 1 < cap; j--) buf[n++] = t[j];
        if (n + 1 < cap) buf[n++] = 'x';
        v = fb_jit_vh;
        ti = 0;
        if (!v) t[ti++] = '0';
        else
            while (v && ti < 12) {
                t[ti++] = (char)('0' + (v % 10));
                v /= 10;
            }
        for (j = ti - 1; j >= 0 && n + 1 < cap; j--) buf[n++] = t[j];
    }
    buf[n] = 0;
}
int os_fb_jit_save(const char *path) {
    u8 *blob;
    u32 n;
    if (!fb_jit_on || !path || !path[0]) return -1;
    blob = (u8 *)0x03C00800UL; /* scratch next to code */
    n = 0;
    /* header: magic, pw ph vw vh, len, kind */
    blob[n++] = 'B';
    blob[n++] = 'F';
    blob[n++] = 'J';
    blob[n++] = '3';
    blob[n++] = (u8)fb_jit_pw;
    blob[n++] = (u8)(fb_jit_pw >> 8);
    blob[n++] = (u8)(fb_jit_pw >> 16);
    blob[n++] = (u8)(fb_jit_pw >> 24);
    blob[n++] = (u8)fb_jit_ph;
    blob[n++] = (u8)(fb_jit_ph >> 8);
    blob[n++] = (u8)(fb_jit_ph >> 16);
    blob[n++] = (u8)(fb_jit_ph >> 24);
    blob[n++] = (u8)fb_jit_vw;
    blob[n++] = (u8)(fb_jit_vw >> 8);
    blob[n++] = (u8)(fb_jit_vw >> 16);
    blob[n++] = (u8)(fb_jit_vw >> 24);
    blob[n++] = (u8)fb_jit_vh;
    blob[n++] = (u8)(fb_jit_vh >> 8);
    blob[n++] = (u8)(fb_jit_vh >> 16);
    blob[n++] = (u8)(fb_jit_vh >> 24);
    blob[n++] = (u8)fb_jit_len;
    blob[n++] = (u8)(fb_jit_len >> 8);
    blob[n++] = (u8)(fb_jit_len >> 16);
    blob[n++] = (u8)(fb_jit_len >> 24);
    blob[n++] = (u8)fb_jit_kind;
    blob[n++] = 0;
    blob[n++] = 0;
    blob[n++] = 0;
    {
        u32 i;
        for (i = 0; i < fb_jit_len && n < 4096; i++) blob[n++] = fb_jit_code[i];
    }
    return ifs_save(path, blob, n);
}
int os_fb_jit_load(const char *path) {
    u8 *blob = (u8 *)0x03C00800UL;
    u32 got = 0, len, i;
    int pw, ph, vw, vh, kind;
    if (!path || !path[0]) return -1;
    if (ifs_read(path, blob, 4096, &got) || got < 32) return -1;
    if (blob[0] != 'B' || blob[1] != 'F' || blob[2] != 'J' || blob[3] != '3') return -1;
    pw = (int)(blob[4] | (blob[5] << 8) | (blob[6] << 16) | (blob[7] << 24));
    ph = (int)(blob[8] | (blob[9] << 8) | (blob[10] << 16) | (blob[11] << 24));
    vw = (int)(blob[12] | (blob[13] << 8) | (blob[14] << 16) | (blob[15] << 24));
    vh = (int)(blob[16] | (blob[17] << 8) | (blob[18] << 16) | (blob[19] << 24));
    len = blob[20] | (blob[21] << 8) | (blob[22] << 16) | (blob[23] << 24);
    kind = blob[24];
    if (len < 2 || len >= FB_JIT_CAP || 28 + len > got) return -1;
    if (os_fb_mode_ex(pw, ph, vw, vh)) return -1;
    fb_jit_len = 0;
    for (i = 0; i < len; i++) fb_jit_code[fb_jit_len++] = blob[28 + i];
    fb_jit_pw = pw;
    fb_jit_ph = ph;
    fb_jit_vw = vw;
    fb_jit_vh = vh;
    fb_jit_kind = kind;
    fb_jit_on = 1;
    return 0;
}

/* Blit shadow → screen and keep framebuffer on (live GUI / HomeDesk). */
int os_fb_present(void) {
    u32 *src = (u32 *)sh_buf;
    u64 bytes;
    if (!fb || fb_mode_dirty || fb_w != phys_w || fb_h != phys_h) {
        fb_mode_dirty = 0;
        if (fb_on(phys_w, phys_h)) {
            eko("no screen");
            return -1;
        }
        /* fb_on may clamp to VRAM — keep phys in sync for present math. */
        phys_w = fb_w;
        phys_h = fb_h;
    }
    /* Never touch more LFB than probed VRAM (QEMU dirty-ram assert). */
    if ((u64)phys_w * (u64)phys_h * 4ull > (u64)fb_vram_bytes) {
        eko("fb vram");
        return -1;
    }
    /* Shadow blit replaces the whole screen; forget the old underlay. */
    cur_live = 0;
    /* Kind-2 JIT calls present_scaled (one fb_put per pixel). Kind-1 is
     * rep movsq and must not run: those writes never reach this display. */
    if (fb_jit_on && fb_jit_kind == 2 && fb_jit_pw == phys_w && fb_jit_ph == phys_h &&
        fb_jit_vw == sh_w && fb_jit_vh == sh_h && phys_w == fb_w && phys_h == fb_h) {
        ((fb_jit_fn)(void *)fb_jit_code)(fb, src);
        return 0;
    }
    if (phys_w == sh_w && phys_h == sh_h && phys_w == fb_w && phys_h == fb_h) {
        u32 n = (u32)fb_w * (u32)fb_h;
        int lim_y = fb_h;
        bytes = (u64)n * 4ull;
        if (bytes <= (u64)fb_vram_bytes) {
            fb_store_span(fb, src, n);
            if (subpx_mode != SUBPX_OFF && subpx_mode != SUBPX_SINGLE)
                subpx_apply(fb_w, fb_h);
            return 0;
        }
        /* Truncated fallback — never walk past VRAM. */
        n = (u32)((u64)fb_vram_bytes / 4ull);
        if (fb_w > 0) lim_y = (int)(n / (u32)fb_w);
        if (lim_y > fb_h) lim_y = fb_h;
        if (lim_y > 0) fb_store_span(fb, src, (u32)lim_y * (u32)fb_w);
        if (subpx_mode != SUBPX_OFF) subpx_apply(fb_w, lim_y);
    } else {
        present_scaled();
    }
    return 0;
}
/* Light present: copy one rectangle from shadow → live FB (compositor sliders). */
int os_fb_present_rect(int x, int y, int w, int h) {
    int yy;
    u32 *src = (u32 *)sh_buf;
    /* Scaled modes need a full bilinear pass — rect copy would look wrong. */
    if (phys_w != sh_w || phys_h != sh_h) return os_fb_present();
    if (!fb || fb_mode_dirty || fb_w != phys_w || fb_h != phys_h) {
        fb_mode_dirty = 0;
        if (fb_on(phys_w, phys_h)) return -1;
        phys_w = fb_w;
        phys_h = fb_h;
    }
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (y < 0) {
        h += y;
        y = 0;
    }
    if (x + w > sh_w) w = sh_w - x;
    if (y + h > sh_h) h = sh_h - y;
    if (w < 1 || h < 1) return 0;
    /* Bound against live FB + VRAM so QEMU never sees an OOB dirty range. */
    if (x + w > fb_w) w = fb_w - x;
    if (y + h > fb_h) h = fb_h - y;
    if (w < 1 || h < 1) return 0;
    if ((u64)(y + h) * (u64)fb_w * 4ull > (u64)fb_vram_bytes) {
        if (fb_w < 1) return 0;
        h = (int)(((u64)fb_vram_bytes / 4ull) / (u64)fb_w) - y;
        if (h < 1) return 0;
    }
    cur_restore();
    for (yy = 0; yy < h; yy++) {
        u64 off = ((u64)(y + yy) * (u64)fb_w + (u64)x) * 4ull;
        if (off + (u64)w * 4ull > (u64)fb_vram_bytes) break;
        fb_store_span(fb + (u32)(y + yy) * (u32)fb_w + (u32)x,
                      src + (u32)(y + yy) * (u32)sh_w + (u32)x, (u32)w);
    }
    return 0;
}
/* Copy a shadow rect to/from an external BGRA buffer (row-major, pitch = w). */
void os_fb_grab_rect(int x, int y, int w, int h, void *dst) {
    int yy;
    u32 *src = (u32 *)sh_buf;
    u32 *d = (u32 *)dst;
    if (!d || w < 1 || h < 1) return;
    if (x < 0 || y < 0 || x + w > sh_w || y + h > sh_h) return;
    for (yy = 0; yy < h; yy++)
        mem_copy(d + (u32)yy * (u32)w, src + (u32)(y + yy) * (u32)sh_w + (u32)x,
                 (u64)w * 4ull);
}
void os_fb_put_rect(int x, int y, int w, int h, const void *src) {
    int yy;
    u32 *dst = (u32 *)sh_buf;
    const u32 *s = (const u32 *)src;
    if (!s || w < 1 || h < 1) return;
    if (x < 0 || y < 0 || x + w > sh_w || y + h > sh_h) return;
    for (yy = 0; yy < h; yy++)
        mem_copy(dst + (u32)(y + yy) * (u32)sh_w + (u32)x, s + (u32)yy * (u32)w,
                 (u64)w * 4ull);
}
/* Present, wait up to ms, return key code (0 if none). Screen stays on. */
int os_fb_pump(unsigned ms) {
    if (os_fb_present()) return -1;
    return os_wait(ms ? ms : 8);
}
/* Hide the live circle pointer (restore underlay). */
void os_fb_cursor_hide(void) { cur_restore(); }
/*
 * Light core plus a soft drop shadow. Neon rim when os_fb_cursor_set_glow is on.
 * outer/mid/tip kept for ABI (ignored). Size from os_fb_cursor_set_size.
 */
void os_fb_cursor(int x, int y, unsigned outer, unsigned mid, unsigned tip) {
    int dy, dx, i = 0, cx, cy, cr, span, sox, soy, sr, halo;
    (void)outer;
    (void)mid;
    (void)tip;
    if (!fb) return;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= sh_w) x = sh_w - 1;
    if (y >= sh_h) y = sh_h - 1;
    cur_map_xy(x, y, &cx, &cy);
    cr = cur_radius_from_size();
    /* Skip redraw when nothing moved — kills high-res flicker/lag. */
    if (cur_live && cur_lx == cx && cur_ly == cy && cur_logical == cr &&
        cur_paint_glow == cur_glow_on && cur_paint_col == cur_glow_col)
        return;
    cur_restore();
    i = 0;
    cur_logical = cr;
    cur_paint_glow = cur_glow_on;
    cur_paint_col = cur_glow_col;
    sox = 2 + cr / 3;
    soy = 3 + cr / 2;
    sr = cr + CUR_SH;
    halo = cr + (cur_glow_on ? CUR_HALO : 2);
    span = halo;
    if (sox + sr > span) span = sox + sr;
    if (soy + sr > span) span = soy + sr;
    if (span > CUR_PAD) span = CUR_PAD;
    if (span < 1) span = 1;
    cur_span = span;
    for (dy = -span; dy <= span; dy++) {
        for (dx = -span; dx <= span; dx++, i++) {
            int px = cx + dx, py = cy + dy;
            int d2, sd2, body, edge2, halo2, sr2;
            u32 under;
            int a;
            if (i >= CUR_BOX * CUR_BOX) break;
            if (px < 0 || py < 0 || px >= fb_w || py >= fb_h) {
                cur_under[i] = 0;
                continue;
            }
            {
                u32 idx = (u32)py * (u32)fb_w + (u32)px;
                if ((u64)(idx + 1) * 4ull > (u64)fb_vram_bytes) {
                    cur_under[i] = 0;
                    continue;
                }
                under = fb[idx];
                cur_under[i] = under;
                d2 = dx * dx + dy * dy;
                body = cr * cr;
                edge2 = (cr > 1) ? (cr - 1) * (cr - 1) : 0;
                halo2 = halo * halo;
                /* Wide soft shadow, then a tighter darker core. Offset down-right. */
                sd2 = (dx - sox) * (dx - sox) + (dy - soy) * (dy - soy);
                a = cur_fall(sd2, sr * sr);
                if (a > 0) under = blend_u32(under, 0x00000000u, a * 50 / 100);
                sr2 = cr + 2;
                if (sr2 < 2) sr2 = 2;
                a = cur_fall(sd2, sr2 * sr2);
                if (a > 0) under = blend_u32(under, 0x00000000u, a * 40 / 100);
                if (cur_glow_on && d2 < halo2 && d2 > edge2) {
                    int span2 = halo2 - edge2;
                    int u = span2 > 0 ? ((d2 - edge2) * 1000) / span2 : 0;
                    int t = 1000 - u;
                    int na;
                    if (t < 0) t = 0;
                    na = (t * t) / 900;
                    if (na > 780) na = 780;
                    if (na > 0) under = blend_u32(under, cur_glow_col, na);
                } else if (!cur_glow_on && d2 < halo2 && d2 > body) {
                    /* Neutral light fringe — still readable on a black wallpaper. */
                    int span2 = halo2 - body;
                    int u = span2 > 0 ? ((d2 - body) * 1000) / span2 : 0;
                    int t = 1000 - u;
                    if (t < 0) t = 0;
                    a = t * 45 / 100;
                    if (a > 0) under = blend_u32(under, 0x00f4f7ffu, a);
                }
                if (d2 <= body) {
                    u32 core = 0x00f7f9ffu;
                    int ca = 920;
                    if (cur_glow_on) core = blend_u32(0x00ffffffu, cur_glow_col, 200);
                    if (d2 > edge2) {
                        core = cur_glow_on ? cur_glow_col : 0x00141418u;
                        ca = cur_glow_on ? 1000 : 800;
                    }
                    under = blend_u32(under, core, ca);
                    /* Small highlight so the disc reads as a lit surface. */
                    if (dx < 0 && dy < 0 && d2 * 3 < edge2)
                        under = blend_u32(under, 0x00ffffffu, 480);
                }
                fb[idx] = under;
            }
        }
    }
    cur_lx = cx;
    cur_ly = cy;
    cur_live = 1;
}
void os_fb_release(void) {
    /* Restore under the pointer before DISPI off — skipping this left cursor
     * pixels on the live FB and looked like corruption when apps re-entered. */
    cur_restore();
    cur_live = 0;
    leave_screen();
}
int os_fb_mode_ex(int pw, int ph, int vw, int vh) {
    /* A 13000-wide mode walked off the LFB and corrupted the screen.
     * Pin both the hardware mode and the shadow to the Bochs-safe ceiling
     * before any fill or DISPI write. Absurd sizes are refused. */
    if (pw > 65535 || ph > 65535 || vw > 65535 || vh > 65535) return -1;
    if (pw < 0 || ph < 0 || vw < 0 || vh < 0) return -1;
    if (pw > FB_PHYS_MAX_W) pw = FB_PHYS_MAX_W;
    if (ph > FB_PHYS_MAX_H) ph = FB_PHYS_MAX_H;
    if (vw > FB_PHYS_MAX_W) vw = FB_PHYS_MAX_W;
    if (vh > FB_PHYS_MAX_H) vh = FB_PHYS_MAX_H;
    if (!fb_dims_ok(vw, vh)) return -1;
    fb_clamp_wh(&pw, &ph);
    fb_clamp_wh(&vw, &vh);
    if (!fb_dims_ok(pw, ph)) return -1;
    cur_restore();
    cur_live = 0;
    if (fb) {
        fb_off();
        fb = 0;
    }
    sh_place(vw, vh);
    sh_w = vw;
    sh_h = vh;
    phys_w = pw;
    phys_h = ph;
    fb_mode_dirty = 1;
    hd_wall_ready = 0;
    os_fb_jit_clear(); /* mode change invalidates baked present */
    mem_fill32((void *)sh_buf, 0, (u64)vw * (u64)vh);
    /* Live wallpaper source survives mode change — resample to new desk size. */
    if (wall_src_ok) os_fb_wall_apply();
    return 0;
}
int os_fb_show(void) {
    int c;
    if (os_fb_present()) return -1;
    for (;;) {
        c = os_wait(40);
        if (c) break;
    }
    os_fb_release();
    eko("fb show");
    return 0;
}
/* Tiny 5×7 text into the shadow buffer (HomeDesk labels). */
static int hd_glyph_row(char ch, int row) {
    /* Minimal readable 5×7 for 0-9 A-Z a-z . _ - / */
    static const u8 dig[10][7] = {
        {0x0e, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0e}, /* 0 */
        {0x04, 0x0c, 0x04, 0x04, 0x04, 0x04, 0x0e},
        {0x0e, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1f},
        {0x0e, 0x11, 0x01, 0x06, 0x01, 0x11, 0x0e},
        {0x02, 0x06, 0x0a, 0x12, 0x1f, 0x02, 0x02},
        {0x1f, 0x10, 0x1e, 0x01, 0x01, 0x11, 0x0e},
        {0x06, 0x08, 0x10, 0x1e, 0x11, 0x11, 0x0e},
        {0x1f, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08},
        {0x0e, 0x11, 0x11, 0x0e, 0x11, 0x11, 0x0e},
        {0x0e, 0x11, 0x11, 0x0f, 0x01, 0x02, 0x0c},
    };
    static const u8 let[26][7] = {
        {0x0e, 0x11, 0x11, 0x1f, 0x11, 0x11, 0x11}, /* A */
        {0x1e, 0x11, 0x11, 0x1e, 0x11, 0x11, 0x1e},
        {0x0e, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0e},
        {0x1c, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1c},
        {0x1f, 0x10, 0x10, 0x1e, 0x10, 0x10, 0x1f},
        {0x1f, 0x10, 0x10, 0x1e, 0x10, 0x10, 0x10},
        {0x0e, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0e},
        {0x11, 0x11, 0x11, 0x1f, 0x11, 0x11, 0x11},
        {0x0e, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0e},
        {0x01, 0x01, 0x01, 0x01, 0x11, 0x11, 0x0e},
        {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11},
        {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1f},
        {0x11, 0x1b, 0x15, 0x15, 0x11, 0x11, 0x11},
        {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11},
        {0x0e, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0e},
        {0x1e, 0x11, 0x11, 0x1e, 0x10, 0x10, 0x10},
        {0x0e, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0d},
        {0x1e, 0x11, 0x11, 0x1e, 0x14, 0x12, 0x11},
        {0x0e, 0x11, 0x10, 0x0e, 0x01, 0x11, 0x0e},
        {0x1f, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04},
        {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0e},
        {0x11, 0x11, 0x11, 0x11, 0x11, 0x0a, 0x04},
        {0x11, 0x11, 0x11, 0x15, 0x15, 0x1b, 0x11},
        {0x11, 0x11, 0x0a, 0x04, 0x0a, 0x11, 0x11},
        {0x11, 0x11, 0x0a, 0x04, 0x04, 0x04, 0x04},
        {0x1f, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1f},
    };
    int r = row;
    if (r < 0 || r > 6) return 0;
    if (ch >= '0' && ch <= '9') return dig[ch - '0'][r];
    if (ch >= 'A' && ch <= 'Z') return let[ch - 'A'][r];
    if (ch >= 'a' && ch <= 'z') return let[ch - 'a'][r];
    if (ch == '.') return r == 5 ? 0x04 : 0;
    if (ch == '_') return r == 6 ? 0x1f : 0;
    if (ch == '-') return r == 3 ? 0x1f : 0;
    if (ch == '/') return (0x01 << r) & 0x1f; /* rough */
    if (ch == '>') {
        static const u8 g[7] = {0x01, 0x02, 0x04, 0x08, 0x04, 0x02, 0x01};
        return g[r];
    }
    if (ch == ':') return (r == 1 || r == 4) ? 0x04 : 0;
    if (ch == '^') {
        static const u8 g[7] = {0x04, 0x0a, 0x11, 0x00, 0x00, 0x00, 0x00};
        return g[r];
    }
    if (ch == '+') return (r >= 1 && r <= 5) ? (r == 3 ? 0x1f : 0x04) : 0;
    if (ch == ' ') return 0;
    return r == 3 ? 0x0a : 0; /* unknown → small mark */
}
/* Shell after HomeDesk. DISPI stays on, so the text console is drawn here. */
static const u32 fb_vga_pal[16] = {
    0x00000000u, 0x000000aau, 0x0000aa00u, 0x0000aaaau,
    0x00aa0000u, 0x00aa00aau, 0x00aa5500u, 0x00aaaaaau,
    0x00555555u, 0x005555ffu, 0x0055ff55u, 0x0055ffffu,
    0x00ff5555u, 0x00ff55ffu, 0x00ffff55u, 0x00ffffffu,
};
static void fb_mirror_paint(volatile u32 *dst, int col, int row, unsigned short cell) {
    int ch = (int)(cell & 0xff);
    int attr = (int)((cell >> 8) & 0xff);
    u32 fg = fb_vga_pal[attr & 15];
    u32 bg = fb_vga_pal[(attr >> 4) & 15];
    int x0 = col * 8;
    int y0 = row * 16;
    int x, y, bits;
    for (y = 0; y < 16; y++) {
        volatile u32 *line = dst + (u32)(y0 + y) * 640u + (u32)x0;
        for (x = 0; x < 8; x++) line[x] = bg;
    }
    if (ch < 32 || ch > 126) return;
    for (y = 0; y < 7; y++) {
        volatile u32 *line;
        bits = hd_glyph_row((char)ch, y);
        line = dst + (u32)(y0 + 4 + y) * 640u + (u32)(x0 + 1);
        for (x = 0; x < 5; x++) {
            if (bits & (1 << (4 - x))) line[x] = fg;
        }
    }
}
/* True only after the desk has parked on the 640x480 framebuffer.
 * The shell copies cells while this is set. A second flag used to gate
 * that copy and was cleared on its own, which froze the console on the
 * Esc frame (fb_mirror stayed 1). */
int os_fb_shell_visible(void) {
    if (!fb_mirror || fb || !fb_phys) return 0;
    return 1;
}
void os_fb_mirror_feed(int x, int y, unsigned short cell) {
    if ((unsigned)x >= 80u || (unsigned)y >= 25u) return;
    fb_mirror_src[y * 80 + x] = cell;
}
void os_fb_mirror_console(void) {
    static int seen = -1;
    volatile u32 *dst;
    int row, col, full, y, x;
    /* A live GUI owns the framebuffer. fb_on clears fb_mirror. */
    if (!fb_mirror || fb || !fb_phys) return;
    dst = (volatile u32 *)(u64)fb_phys;
    full = (seen != fb_mirror_stamp);
    if (full) {
        /* Text cells cover y 0..399. Clear the strip under them once so
         * the desk does not show through below the last row. */
        for (y = 400; y < 480; y++) {
            volatile u32 *line = dst + (u32)y * 640u;
            for (x = 0; x < 640; x++) line[x] = 0;
        }
        seen = fb_mirror_stamp;
    }
    for (row = 0; row < 25; row++) {
        for (col = 0; col < 80; col++) {
            unsigned short cell = fb_mirror_src[row * 80 + col];
            int idx = row * 80 + col;
            if (!full && fb_mirror_cell[idx] == cell) continue;
            fb_mirror_cell[idx] = cell;
            fb_mirror_paint(dst, col, row, cell);
        }
    }
}
/* UTF-8 é (C3 A9) and É (C3 89) are one cell: the e glyph plus an acute above it. */
static void hd_take_glyph(const char **sp, char *ch, int *acute) {
    const unsigned char *u = (const unsigned char *)*sp;
    *acute = 0;
    if (u[0] == 0xc3 && u[1] && (u[1] == 0xa9 || u[1] == 0x89)) {
        *ch = u[1] == 0x89 ? 'E' : 'e';
        *acute = 1;
        *sp += 2;
        return;
    }
    *ch = (char)u[0];
    *sp += 1;
}
/* Acute sits above the 5×7 cell. The e bitmap already uses all seven rows. */
static void hd_draw_acute(int cx, int y, int scale, unsigned color, int blend, int op) {
    static const int ax[4] = {3, 4, 2, 3};
    static const int ay[4] = {-2, -2, -1, -1};
    int i;
    for (i = 0; i < 4; i++) {
        int px = cx + ax[i] * scale;
        int py = y + ay[i] * scale;
        int sy, sx;
        for (sy = 0; sy < scale; sy++)
            for (sx = 0; sx < scale; sx++) {
                if (blend)
                    shade_blend(px + sx, py + sy, color, op);
                else
                    shade(px + sx, py + sy, color);
            }
    }
}
void os_fb_text(int x, int y, const char *s, unsigned color, int scale) {
    int cx = x;
    if (!s || scale < 1) scale = 1;
    while (*s) {
        char ch;
        int acute = 0, row, col, bits;
        hd_take_glyph(&s, &ch, &acute);
        for (row = 0; row < 7; row++) {
            bits = hd_glyph_row(ch, row);
            for (col = 0; col < 5; col++) {
                if (bits & (1 << (4 - col))) {
                    int px = cx + col * scale;
                    int py = y + row * scale;
                    int sy, sx;
                    for (sy = 0; sy < scale; sy++)
                        for (sx = 0; sx < scale; sx++)
                            shade(px + sx, py + sy, color);
                }
            }
        }
        if (acute) hd_draw_acute(cx, y, scale, color, 0, 1000);
        cx += 6 * scale;
    }
}
/* Independent text opacity (HomeDesk compositor HC_TEXT) — op_milli 0..1000. */
void os_fb_text_blend(int x, int y, const char *s, unsigned color, int scale, int op_milli) {
    int cx = x;
    if (!s || scale < 1) scale = 1;
    if (op_milli >= 1000) {
        os_fb_text(x, y, s, color, scale);
        return;
    }
    if (op_milli <= 0) return;
    while (*s) {
        char ch;
        int acute = 0, row, col, bits;
        hd_take_glyph(&s, &ch, &acute);
        for (row = 0; row < 7; row++) {
            bits = hd_glyph_row(ch, row);
            for (col = 0; col < 5; col++) {
                if (bits & (1 << (4 - col))) {
                    int px = cx + col * scale;
                    int py = y + row * scale;
                    int sy, sx;
                    for (sy = 0; sy < scale; sy++)
                        for (sx = 0; sx < scale; sx++)
                            shade_blend(px + sx, py + sy, color, op_milli);
                }
            }
        }
        if (acute) hd_draw_acute(cx, y, scale, color, 1, op_milli);
        cx += 6 * scale;
    }
}

/* HomeDesk geometry / wallpaper (shadow buffer helpers) */
#define HD_LAUNCH 0x03980000UL /* cached launcher PNG, ≤64×64 BGRA */
/* Wallpaper lives at wall_buf (follows shadow into HI for large modes). */
static int hd_icon_w, hd_icon_h;
static int hd_launch_w, hd_launch_h, hd_launch_ok;

/* Machine-code round rect + span fill (bones.S) — HomeDesk curved windows. */
void fb_roundbox(int x, int y, int w, int h, int rad, unsigned color);
void fb_fill_span(int x, int y, int n, unsigned color);

void os_fb_circle(int cx, int cy, int r, unsigned color) {
    int dy, dx, r2, r_out2, r_in2;
    if (r < 1) {
        shade(cx, cy, color);
        return;
    }
    /* Coverage AA on the rim — Mint/Mac-smooth dots, no stair-steps. */
    r2 = r * r;
    r_out2 = (r + 1) * (r + 1);
    r_in2 = (r > 1) ? (r - 1) * (r - 1) : 0;
    for (dy = -r - 1; dy <= r + 1; dy++) {
        for (dx = -r - 1; dx <= r + 1; dx++) {
            int d2 = dx * dx + dy * dy;
            if (d2 <= r_in2)
                shade(cx + dx, cy + dy, color);
            else if (d2 <= r_out2) {
                int op = 1000;
                if (d2 > r2) {
                    /* outside rim → fade out */
                    op = 1000 - ((d2 - r2) * 1000) / (r_out2 - r2 + 1);
                } else if (r_in2 > 0 && d2 > r_in2) {
                    op = ((d2 - r_in2) * 400) / (r2 - r_in2 + 1) + 600;
                }
                if (op < 0) op = 0;
                if (op > 1000) op = 1000;
                if (op >= 1000)
                    shade(cx + dx, cy + dy, color);
                else if (op > 0)
                    shade_blend(cx + dx, cy + dy, color, op);
            }
        }
    }
}
void os_fb_roundbox(int x, int y, int w, int h, int rad, unsigned color) {
    int px, py, rr;
    /* Kernel-resident machine code in bones.S (also callable from tasm). */
    fb_roundbox(x, y, w, h, rad, color);
    /* 1px coverage fringe on corners — kills jagged Mac chrome. */
    if (rad < 2 || w < 4 || h < 4) return;
    rr = rad;
    if (rr * 2 > w) rr = w / 2;
    if (rr * 2 > h) rr = h / 2;
    for (py = y; py < y + h; py++) {
        for (px = x; px < x + w; px++) {
            int lx = px - x, ly = py - y, dx, dy, d2, rout2;
            int on_corner = 0;
            if (lx < rr && ly < rr) {
                dx = rr - 1 - lx;
                dy = rr - 1 - ly;
                on_corner = 1;
            } else if (lx >= w - rr && ly < rr) {
                dx = lx - (w - rr);
                dy = rr - 1 - ly;
                on_corner = 1;
            } else if (lx < rr && ly >= h - rr) {
                dx = rr - 1 - lx;
                dy = ly - (h - rr);
                on_corner = 1;
            } else if (lx >= w - rr && ly >= h - rr) {
                dx = lx - (w - rr);
                dy = ly - (h - rr);
                on_corner = 1;
            }
            if (!on_corner) continue;
            d2 = dx * dx + dy * dy;
            rout2 = rr * rr;
            if (d2 > rout2 && d2 <= (rr + 1) * (rr + 1)) {
                int op = 1000 - ((d2 - rout2) * 1000) / (2 * rr + 1);
                if (op > 0 && op < 1000) shade_blend(px, py, color, op);
            }
        }
    }
}
/* Hit-test rounded rect (for soft shadow skip). */
static int rrect_hit(int px, int py, int x, int y, int w, int h, int rad) {
    int lx, ly, dx, dy;
    if (w < 1 || h < 1) return 0;
    if (px < x || py < y || px >= x + w || py >= y + h) return 0;
    if (rad < 1) return 1;
    if (rad * 2 > w) rad = w / 2;
    if (rad * 2 > h) rad = h / 2;
    lx = px - x;
    ly = py - y;
    if (lx >= rad && lx < w - rad) return 1;
    if (ly >= rad && ly < h - rad) return 1;
    if (lx < rad && ly < rad) {
        dx = rad - 1 - lx;
        dy = rad - 1 - ly;
        return dx * dx + dy * dy <= rad * rad;
    }
    if (lx >= w - rad && ly < rad) {
        dx = lx - (w - rad);
        dy = rad - 1 - ly;
        return dx * dx + dy * dy <= rad * rad;
    }
    if (lx < rad && ly >= h - rad) {
        dx = rad - 1 - lx;
        dy = ly - (h - rad);
        return dx * dx + dy * dy <= rad * rad;
    }
    if (lx >= w - rad && ly >= h - rad) {
        dx = lx - (w - rad);
        dy = ly - (h - rad);
        return dx * dx + dy * dy <= rad * rad;
    }
    return 1;
}
/* Integer sqrt for small distances (0..2048). */
static int isqrt_u(int n) {
    int x, y;
    if (n <= 0) return 0;
    x = n;
    y = (x + 1) / 2;
    while (y < x) {
        x = y;
        y = (x + n / x) / 2;
    }
    return x;
}
/*
 * Soft cascading drop shadow — ~32 bytes of falloff table, no smear buffers.
 * Darkens whatever is already in the shadow (so windows under windows stack
 * like real light). Paint shadows before each window body.
 */
/* Vertical gradient (two colors) — tiny RAM, any rect depth. */
void os_fb_grad_v(int x, int y, int w, int h, unsigned c0, unsigned c1) {
    int yy, xx;
    int r0 = (c0 >> 16) & 255, g0 = (c0 >> 8) & 255, b0 = c0 & 255;
    int r1 = (c1 >> 16) & 255, g1 = (c1 >> 8) & 255, b1 = c1 & 255;
    if (w < 1 || h < 1) return;
    for (yy = 0; yy < h; yy++) {
        int t = h > 1 ? (yy * 1000) / (h - 1) : 0;
        int r = r0 + ((r1 - r0) * t) / 1000;
        int g = g0 + ((g1 - g0) * t) / 1000;
        int b = b0 + ((b1 - b0) * t) / 1000;
        u32 c = ((u32)r << 16) | ((u32)g << 8) | (u32)b;
        for (xx = 0; xx < w; xx++) shade(x + xx, y + yy, c);
    }
}
void os_fb_shadow_soft(int x, int y, int w, int h, int rad, int offx, int offy, int spread,
                       int strength_milli) {
    /* Exponential-ish falloff in a tiny ROM table (byte only). */
    static const u8 fall[33] = {255, 230, 205, 180, 158, 138, 120, 104, 90, 78, 66, 56, 48, 40,
                                34,  28,  24,  20,  16,  13,  11,  9,  7,  6,  5,  4,  3,  2,
                                2,   1,   1,   1,   0};
    int sx = x + offx, sy = y + offy;
    int x0, y0, x1, y1, px, py, d, dx, dy, op, sp;
    if (w < 1 || h < 1 || strength_milli <= 0) return;
    if (spread < 1) spread = 1;
    if (spread > 48) spread = 48;
    if (strength_milli > 1000) strength_milli = 1000;
    sp = spread;
    x0 = sx - sp;
    y0 = sy - sp;
    x1 = sx + w + sp;
    y1 = sy + h + sp;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > sh_w) x1 = sh_w;
    if (y1 > sh_h) y1 = sh_h;
    for (py = y0; py < y1; py++) {
        for (px = x0; px < x1; px++) {
            /* Solid window area casts, does not receive its own umbra. */
            if (rrect_hit(px, py, sx, sy, w, h, rad)) continue;
            dx = 0;
            dy = 0;
            if (px < sx) dx = sx - px;
            else if (px >= sx + w) dx = px - (sx + w - 1);
            if (py < sy) dy = sy - py;
            else if (py >= sy + h) dy = py - (sy + h - 1);
            if (dx > 0 && dy > 0)
                d = isqrt_u(dx * dx + dy * dy);
            else
                d = dx + dy;
            if (d < 1 || d > sp) continue;
            /* Map distance → table index; strength scales opacity (milli). */
            op = (int)fall[(d * 32) / sp] * strength_milli / 255;
            if (op > 0) shade_blend(px, py, 0x00000000u, op);
        }
    }
}
/* Alpha-aware round rect for the HomeDesk compositor (opacity in thousandths). */
void os_fb_roundbox_blend(int x, int y, int w, int h, int rad, unsigned color, int op_milli) {
    int yy, xx, r, maxx;
    if (w < 1 || h < 1) return;
    if (op_milli >= 1000) {
        os_fb_roundbox(x, y, w, h, rad, color); /* includes soft corner fringe */
        return;
    }
    if (op_milli <= 0) return;
    r = rad;
    if (r < 0) r = 0;
    if (r * 2 > w) r = w / 2;
    if (r * 2 > h) r = h / 2;
    if (r < 1) {
        for (yy = 0; yy < h; yy++)
            for (xx = 0; xx < w; xx++) shade_blend(x + xx, y + yy, color, op_milli);
        return;
    }
    /* center slab */
    for (yy = 0; yy < h; yy++)
        for (xx = r; xx < w - r; xx++) shade_blend(x + xx, y + yy, color, op_milli);
    for (yy = r; yy < h - r; yy++) {
        for (xx = 0; xx < r; xx++) shade_blend(x + xx, y + yy, color, op_milli);
        for (xx = w - r; xx < w; xx++) shade_blend(x + xx, y + yy, color, op_milli);
    }
    /* corners */
    for (yy = 0; yy < r; yy++) {
        maxx = 0;
        for (xx = 0; xx < r; xx++)
            if (xx * xx + yy * yy <= r * r) maxx = xx + 1;
        for (xx = 0; xx < maxx; xx++) {
            shade_blend(x + r - maxx + xx, y + r - 1 - yy, color, op_milli);
            shade_blend(x + w - r + xx, y + r - 1 - yy, color, op_milli);
            shade_blend(x + r - maxx + xx, y + h - r + yy, color, op_milli);
            shade_blend(x + w - r + xx, y + h - r + yy, color, op_milli);
        }
    }
}
/* Dim whole shadow buffer toward black (wallpaper dim, milli 1000 = unchanged). */
void os_fb_dim(int dim_milli) {
    u32 *b = (u32 *)sh_buf;
    u64 i, n = (u64)sh_w * (u64)sh_h;
    if (dim_milli >= 1000) return;
    if (dim_milli < 0) dim_milli = 0;
    for (i = 0; i < n; i++) {
        u32 c = b[i];
        u32 r = ((c >> 16) & 255u) * (u32)dim_milli / 1000u;
        u32 g = ((c >> 8) & 255u) * (u32)dim_milli / 1000u;
        u32 bl = (c & 255u) * (u32)dim_milli / 1000u;
        b[i] = (r << 16) | (g << 8) | bl;
    }
}
void os_fb_wall_fill(unsigned color) {
    mem_fill32((void *)wall_buf, (u32)color, (u64)sh_w * (u64)sh_h);
    wall_pad_rgb = (u32)color;
    hd_wall_ready = 1;
    wall_src_ok = 0;
}
void os_fb_wall_blit(void) {
    if (!hd_wall_ready) return;
    mem_copy((void *)sh_buf, (void *)wall_buf, (u64)sh_w * (u64)sh_h * 4ull);
}
int os_fb_wall_ready(void) { return hd_wall_ready; }
/* 1 only when a real PNG was decoded into WALL_SRC (not solid paper fill). */
int os_fb_wall_png_ok(void) { return wall_src_ok; }
void os_fb_wall_set_fit(int mode) {
    if (mode < 0) mode = 0;
    if (mode > 3) mode = 3;
    wall_fit = mode;
}
int os_fb_wall_get_fit(void) { return wall_fit; }
void os_fb_wall_set_zoom(int milli) {
    if (milli < 250) milli = 250;
    if (milli > 4000) milli = 4000;
    wall_zoom_milli = milli;
}
int os_fb_wall_get_zoom(void) { return wall_zoom_milli; }
void os_fb_wall_set_pad(unsigned color) { wall_pad_rgb = (u32)color; }
/*
 * Resample kept source → wall_buf using fit + zoom.
 * stretch: fill screen (non-uniform OK)
 * cover:   fill screen, crop overflow (uniform)
 * contain: fit inside, letterbox (uniform)
 * center:  1:1×zoom centered, pad edges
 */
void os_fb_wall_apply(void) {
    u32 *dst = (u32 *)wall_buf;
    const u8 *src = (const u8 *)WALL_SRC_BASE;
    int dw = sh_w, dh = sh_h, sw = wall_sw, shh = wall_sh;
    int x, y;
    int z = wall_zoom_milli;
    int sx_m, sy_m; /* scale milli: dest_px * 1000 / scale = src delta */
    if (!wall_src_ok || sw < 1 || shh < 1 || dw < 1 || dh < 1) return;
    if (z < 250) z = 250;
    if (z > 4000) z = 4000;
    if (wall_fit == 0) {
        /* stretch — clean full-screen map, zoom crops toward center */
        sx_m = (int)(((long long)sw * 1000) / (long long)dw);
        sy_m = (int)(((long long)shh * 1000) / (long long)dh);
        sx_m = (int)(((long long)sx_m * 1000) / (long long)z);
        sy_m = (int)(((long long)sy_m * 1000) / (long long)z);
        if (sx_m < 1) sx_m = 1;
        if (sy_m < 1) sy_m = 1;
    } else if (wall_fit == 3) {
        /* center — pixel zoom only */
        sx_m = sy_m = (int)((1000LL * 1000LL) / (long long)z);
        if (sx_m < 1) sx_m = 1;
    } else {
        /* cover / contain — uniform scale */
        long long cover = (long long)dw * shh > (long long)dh * sw
                              ? ((long long)dw * 1000) / sw
                              : ((long long)dh * 1000) / shh;
        long long contain = (long long)dw * shh < (long long)dh * sw
                                ? ((long long)dw * 1000) / sw
                                : ((long long)dh * 1000) / shh;
        long long sc = (wall_fit == 1) ? cover : contain;
        sc = (sc * z) / 1000;
        if (sc < 1) sc = 1;
        sx_m = sy_m = (int)((1000LL * 1000LL) / sc);
        if (sx_m < 1) sx_m = 1;
        if (sy_m < 1) sy_m = 1;
    }
    for (y = 0; y < dh; y++) {
        for (x = 0; x < dw; x++) {
            long long sxl = (long long)(x - dw / 2) * sx_m / 1000 + sw / 2;
            long long syl = (long long)(y - dh / 2) * sy_m / 1000 + shh / 2;
            u32 c = wall_pad_rgb;
            if (sxl >= 0 && syl >= 0 && sxl < sw && syl < shh) {
                const u8 *p = src + ((u32)syl * (u32)sw + (u32)sxl) * 4u;
                c = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16);
            } else if (wall_fit == 0 || wall_fit == 1) {
                /* stretch/cover: clamp to edge for a clean fill */
                int csx = (int)sxl, csy = (int)syl;
                if (csx < 0) csx = 0;
                if (csy < 0) csy = 0;
                if (csx >= sw) csx = sw - 1;
                if (csy >= shh) csy = shh - 1;
                {
                    const u8 *p = src + ((u32)csy * (u32)sw + (u32)csx) * 4u;
                    c = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16);
                }
            }
            dst[(u32)y * (u32)dw + (u32)x] = c;
        }
    }
    hd_wall_ready = 1;
}
int os_fb_wall_load(const char *path) {
    u32 n = 0, got = 0, w = 0, h = 0;
    u8 *bgra;
    int rc;
    u64 need;
    if (!path || !path[0]) return -1;
    if (ifs_stat(path, &n) || n < 8 || n > H_FILE_N) return -1;
    if (ifs_read(path, (u8 *)H_FILE, H_FILE_N, &got)) return -1;
    if (got < 8 || !png_magic((u8 *)H_FILE, got)) return -1;
    bgra = (u8 *)H_RGB;
    rc = png_decode((u8 *)H_FILE, got, (u8 *)H_INFL, H_INFL_N, bgra, H_RGB_N, &w, &h);
    if (rc || !w || !h) return -1;
    need = (u64)w * (u64)h * 4ull;
    if (need > (u64)WALL_SRC_CAP || need > (u64)H_RGB_N) {
        /* Downsample into source cap (keep aspect). */
        u32 tw = w, th = h;
        while ((u64)tw * (u64)th * 4ull > (u64)WALL_SRC_CAP && tw > 64 && th > 64) {
            tw = (tw * 3) / 4;
            th = (th * 3) / 4;
        }
        {
            u32 *dst = (u32 *)WALL_SRC_BASE;
            u32 y, x;
            for (y = 0; y < th; y++) {
                u32 sy = y * h / th;
                for (x = 0; x < tw; x++) {
                    u32 sx = x * w / tw;
                    u8 *p = bgra + (sy * w + sx) * 4;
                    dst[y * tw + x] =
                        (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
                }
            }
            wall_sw = (int)tw;
            wall_sh = (int)th;
        }
    } else {
        mem_copy((void *)WALL_SRC_BASE, bgra, need);
        wall_sw = (int)w;
        wall_sh = (int)h;
    }
    wall_src_ok = 1;
    if (!wall_pad_rgb) wall_pad_rgb = 0x00101828u;
    os_fb_wall_apply();
    return 0;
}
/* Load a PNG icon; returns 0 and sets *ow,*oh; pixels left in H_RGB as BGRA. */
int os_fb_png_size(const char *path, int *ow, int *oh) {
    u32 n = 0, got = 0, w = 0, h = 0;
    int rc;
    if (!path || !path[0]) return -1;
    if (ifs_stat(path, &n) || n < 8 || n > H_FILE_N) return -1;
    if (ifs_read(path, (u8 *)H_FILE, H_FILE_N, &got)) return -1;
    rc = png_decode((u8 *)H_FILE, got, (u8 *)H_INFL, H_INFL_N, (u8 *)H_RGB, H_RGB_N, &w,
                    &h);
    if (rc || !w || !h) return -1;
    if (ow) *ow = (int)w;
    if (oh) *oh = (int)h;
    hd_icon_w = (int)w;
    hd_icon_h = (int)h;
    return 0;
}
void os_fb_png_blit(int x, int y, int max_w, int max_h) {
    u8 *bgra = (u8 *)H_RGB;
    int w = hd_icon_w, h = hd_icon_h;
    int yy, xx, dw = w, dh = h;
    if (w < 1 || h < 1) return;
    if (max_w > 0 && dw > max_w) dw = max_w;
    if (max_h > 0 && dh > max_h) dh = max_h;
    for (yy = 0; yy < dh && yy < h; yy++)
        for (xx = 0; xx < dw && xx < w; xx++) {
            u8 *p = bgra + ((u32)yy * (u32)w + (u32)xx) * 4;
            if (p[3] < 8) continue; /* skip mostly transparent */
            shade(x + xx, y + yy, (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16));
        }
}
/* Decode launcher once into HD_LAUNCH so HomeDesk never re-decodes per frame. */
int os_fb_launch_load(const char *path, int *ow, int *oh) {
    u32 n = 0, got = 0, w = 0, h = 0;
    int rc;
    u8 *dst = (u8 *)HD_LAUNCH;
    if (!path || !path[0]) return -1;
    if (ifs_stat(path, &n) || n < 8 || n > H_FILE_N) return -1;
    if (ifs_read(path, (u8 *)H_FILE, H_FILE_N, &got)) return -1;
    rc = png_decode((u8 *)H_FILE, got, (u8 *)H_INFL, H_INFL_N, (u8 *)H_RGB, H_RGB_N, &w, &h);
    if (rc || !w || !h || w > 64 || h > 64) return -1;
    mem_copy(dst, (void *)H_RGB, (u64)w * (u64)h * 4ull);
    hd_launch_w = (int)w;
    hd_launch_h = (int)h;
    hd_launch_ok = 1;
    if (ow) *ow = (int)w;
    if (oh) *oh = (int)h;
    return 0;
}
void os_fb_launch_blit(int x, int y) {
    u8 *bgra = (u8 *)HD_LAUNCH;
    int w = hd_launch_w, h = hd_launch_h;
    int yy, xx;
    if (!hd_launch_ok || w < 1 || h < 1) return;
    for (yy = 0; yy < h; yy++)
        for (xx = 0; xx < w; xx++) {
            u8 *p = bgra + ((u32)yy * (u32)w + (u32)xx) * 4;
            if (p[3] < 8) continue;
            shade(x + xx, y + yy, (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16));
        }
}
/*
 * Alpha hit-test: non-transparent pixels register as input.
 * Returns 1 if BGRA alpha at local (lx,ly) is >= thresh (default 8, same as blit).
 */
int os_fb_alpha_hit(const u8 *bgra, int w, int h, int lx, int ly, int thresh) {
    const u8 *p;
    if (!bgra || w < 1 || h < 1) return 0;
    if (lx < 0 || ly < 0 || lx >= w || ly >= h) return 0;
    if (thresh < 1) thresh = 8;
    p = bgra + ((u32)ly * (u32)w + (u32)lx) * 4;
    return p[3] >= (u8)thresh;
}
static int hd_alpha_thresh = 8;
void os_fb_set_alpha_thresh(int t) {
    if (t < 1) t = 1;
    if (t > 255) t = 255;
    hd_alpha_thresh = t;
}
int os_fb_get_alpha_thresh(void) { return hd_alpha_thresh; }
/* Launcher PNG: screen (mx,my) hits opaque art at top-left (bx,by). */
int os_fb_launch_hit(int bx, int by, int mx, int my) {
    if (!hd_launch_ok) return 0;
    return os_fb_alpha_hit((const u8 *)HD_LAUNCH, hd_launch_w, hd_launch_h, mx - bx,
                           my - by, hd_alpha_thresh);
}
/* Last-loaded icon PNG in H_RGB (after os_fb_png_size). */
int os_fb_png_hit(int bx, int by, int mx, int my) {
    if (hd_icon_w < 1 || hd_icon_h < 1) return 0;
    return os_fb_alpha_hit((const u8 *)H_RGB, hd_icon_w, hd_icon_h, mx - bx, my - by,
                           hd_alpha_thresh);
}

/* ========== Pixel objects: addressable pixels (sparse) + IFS files ==========
   Modes: 0=monolith (array only)  1=objects (each touched pixel is an object)
   Address forms: (x,y)  id=y*w+x  name  path fb/x_y  net UDP 7425
*/
#define FB_PX_BASE 0x03D00000UL
#define FB_PX_MAX 8192
#define FB_PX_PORT 7425
#define FB_PX_FLAG_LIVE 1u
#define FB_PX_FLAG_LOCK 2u
#define FB_PX_FLAG_NET 4u
#define FB_PX_FLAG_IFS 8u
#define FB_PX_FLAG_LINK 16u

typedef struct {
    u16 x, y;
    u32 color;
    u32 flags;
    u32 link; /* index of linked object, or 0xffffffff */
    char name[16];
    char tag[12];
} fb_px;

static fb_px *px_tab = (fb_px *)FB_PX_BASE;
static int px_n;
static int fb_px_listen;
static u32 fb_px_peer; /* 0 = broadcast */
static char fb_px_dir[48] = "fb"; /* IFS folder for pixel files */

static void px_hex6(u32 c, char *o) {
    static const char *h = "0123456789abcdef";
    int i;
    for (i = 5; i >= 0; i--) {
        o[i] = h[c & 15];
        c >>= 4;
    }
    o[6] = 0;
}
static int px_parse_hex6(const char *s, u32 *out) {
    int i, v = 0;
    if (!s || !out) return -1;
    for (i = 0; i < 6; i++) {
        char c = s[i];
        int d;
        if (c >= '0' && c <= '9') d = c - '0';
        else if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
        else return -1;
        v = (v << 4) | d;
    }
    *out = (u32)v;
    return 0;
}
static void px_path(char *out, int cap, int x, int y) {
    /* fb/x_y */
    int n = 0, v, ti, j;
    char t[12];
    const char *d = fb_px_dir;
    while (*d && n + 1 < cap) out[n++] = *d++;
    if (n + 1 < cap) out[n++] = '/';
    v = x;
    ti = 0;
    if (v == 0) t[ti++] = '0';
    else
        while (v && ti < 11) {
            t[ti++] = (char)('0' + (v % 10));
            v /= 10;
        }
    for (j = ti - 1; j >= 0 && n + 1 < cap; j--) out[n++] = t[j];
    if (n + 1 < cap) out[n++] = '_';
    v = y;
    ti = 0;
    if (v == 0) t[ti++] = '0';
    else
        while (v && ti < 11) {
            t[ti++] = (char)('0' + (v % 10));
            v /= 10;
        }
    for (j = ti - 1; j >= 0 && n + 1 < cap; j--) out[n++] = t[j];
    out[n] = 0;
}
static int px_find(int x, int y) {
    int i;
    for (i = 0; i < px_n; i++)
        if ((px_tab[i].flags & FB_PX_FLAG_LIVE) && px_tab[i].x == (u16)x &&
            px_tab[i].y == (u16)y)
            return i;
    return -1;
}
static int px_find_name(const char *name) {
    int i;
    if (!name || !name[0]) return -1;
    for (i = 0; i < px_n; i++)
        if ((px_tab[i].flags & FB_PX_FLAG_LIVE) && px_tab[i].name[0]) {
            int k = 0;
            while (name[k] && px_tab[i].name[k] && name[k] == px_tab[i].name[k]) k++;
            if (!name[k] && !px_tab[i].name[k]) return i;
        }
    return -1;
}
static int px_alloc(int x, int y, u32 color) {
    int i = px_find(x, y);
    if (i >= 0) {
        if (!(px_tab[i].flags & FB_PX_FLAG_LOCK)) px_tab[i].color = color;
        return i;
    }
    if (px_n >= FB_PX_MAX) {
        /* reuse a dead slot */
        for (i = 0; i < FB_PX_MAX; i++)
            if (!(px_tab[i].flags & FB_PX_FLAG_LIVE)) break;
        if (i >= FB_PX_MAX) return -1;
    } else
        i = px_n++;
    mem_set(&px_tab[i], 0, sizeof(fb_px));
    px_tab[i].x = (u16)x;
    px_tab[i].y = (u16)y;
    px_tab[i].color = color;
    px_tab[i].flags = FB_PX_FLAG_LIVE;
    px_tab[i].link = 0xffffffffu;
    return i;
}

int os_fb_store_mode(void) { return fb_store_mode; }
void os_fb_store_set(int mode) {
    fb_store_mode = mode ? 1 : 0;
    if (fb_store_mode && px_n == 0) mem_set(px_tab, 0, (u64)FB_PX_MAX * sizeof(fb_px));
}
int os_fb_px_count(void) {
    int i, n = 0;
    for (i = 0; i < px_n; i++)
        if (px_tab[i].flags & FB_PX_FLAG_LIVE) n++;
    return n;
}
u64 os_fb_px_id(int x, int y) {
    int w = sh_w > 0 ? sh_w : 640;
    return (u64)y * (u64)w + (u64)x;
}
/* Set pixel in shadow + optional object. */
int os_fb_px_set(int x, int y, u32 color) {
    int i;
    shade(x, y, color);
    if (!fb_store_mode) return 0;
    i = px_alloc(x, y, color);
    return i < 0 ? -1 : 0;
}
int os_fb_px_get(int x, int y, u32 *color) {
    int i;
    u32 *b;
    if (x < 0 || y < 0 || x >= sh_w || y >= sh_h) return -1;
    i = px_find(x, y);
    if (i >= 0) {
        if (color) *color = px_tab[i].color;
        return i;
    }
    b = (u32 *)sh_buf;
    if (color) *color = b[(u32)y * (u32)sh_w + (u32)x];
    return -1; /* no object, but color filled */
}
int os_fb_px_name(int x, int y, const char *name) {
    int i, k = 0;
    u32 c = 0;
    os_fb_px_get(x, y, &c);
    i = px_alloc(x, y, c);
    if (i < 0) return -1;
    if (!name) name = "";
    while (name[k] && k < 15) {
        px_tab[i].name[k] = name[k];
        k++;
    }
    px_tab[i].name[k] = 0;
    return 0;
}
int os_fb_px_tag(int x, int y, const char *tag) {
    int i, k = 0;
    u32 c = 0;
    os_fb_px_get(x, y, &c);
    i = px_alloc(x, y, c);
    if (i < 0) return -1;
    if (!tag) tag = "";
    while (tag[k] && k < 11) {
        px_tab[i].tag[k] = tag[k];
        k++;
    }
    px_tab[i].tag[k] = 0;
    return 0;
}
int os_fb_px_lock(int x, int y, int on) {
    int i;
    u32 c = 0;
    os_fb_px_get(x, y, &c);
    i = px_alloc(x, y, c);
    if (i < 0) return -1;
    if (on) px_tab[i].flags |= FB_PX_FLAG_LOCK;
    else px_tab[i].flags &= ~FB_PX_FLAG_LOCK;
    return 0;
}
int os_fb_px_link(int x0, int y0, int x1, int y1) {
    int a, b;
    u32 c0 = 0, c1 = 0;
    os_fb_px_get(x0, y0, &c0);
    os_fb_px_get(x1, y1, &c1);
    a = px_alloc(x0, y0, c0);
    b = px_alloc(x1, y1, c1);
    if (a < 0 || b < 0) return -1;
    px_tab[a].link = (u32)b;
    px_tab[b].link = (u32)a;
    px_tab[a].flags |= FB_PX_FLAG_LINK;
    px_tab[b].flags |= FB_PX_FLAG_LINK;
    return 0;
}
/* Write one pixel as an IFS file: <dir>/x_y containing RRGGBB\n */
int os_fb_px_to_ifs(int x, int y) {
    char path[64], body[16];
    u32 c = 0;
    int i;
    os_fb_px_get(x, y, &c);
    i = px_alloc(x, y, c);
    if (i < 0) return -1;
    ifs_mkdir(fb_px_dir);
    px_path(path, 64, x, y);
    px_hex6(c, body);
    body[6] = '\n';
    body[7] = 0;
    if (ifs_put(path, body)) return -1;
    px_tab[i].flags |= FB_PX_FLAG_IFS;
    return 0;
}
int os_fb_px_from_ifs(int x, int y) {
    char path[64];
    u8 buf[32];
    u32 got = 0, c = 0;
    int i;
    px_path(path, 64, x, y);
    if (ifs_read(path, buf, 31, &got) || got < 6) return -1;
    buf[got < 31 ? got : 31] = 0;
    if (px_parse_hex6((char *)buf, &c)) return -1;
    shade(x, y, c);
    i = px_alloc(x, y, c);
    if (i >= 0) px_tab[i].flags |= FB_PX_FLAG_IFS;
    return 0;
}
/* Save all live objects into IFS folder (and optional index). */
int os_fb_px_save_all(void) {
    int i, n = 0;
    char idx[96], line[80];
    int ln;
    ifs_mkdir(fb_px_dir);
    for (i = 0; i < px_n; i++) {
        if (!(px_tab[i].flags & FB_PX_FLAG_LIVE)) continue;
        if (os_fb_px_to_ifs(px_tab[i].x, px_tab[i].y)) continue;
        n++;
    }
    /* index file */
    {
        const char *d = fb_px_dir;
        int k = 0;
        while (*d && k < 40) {
            idx[k++] = *d++;
        }
        idx[k++] = '/';
        idx[k++] = '_';
        idx[k++] = 'i';
        idx[k++] = 'n';
        idx[k++] = 'd';
        idx[k++] = 'e';
        idx[k++] = 'x';
        idx[k] = 0;
    }
    ln = 0;
    line[ln++] = 'n';
    line[ln++] = '=';
    {
        int v = n, ti = 0, j;
        char t[12];
        if (!v) t[ti++] = '0';
        else
            while (v && ti < 11) {
                t[ti++] = (char)('0' + (v % 10));
                v /= 10;
            }
        for (j = ti - 1; j >= 0 && ln < 70; j--) line[ln++] = t[j];
    }
    line[ln++] = '\n';
    line[ln] = 0;
    ifs_put(idx, line);
    return n;
}
int os_fb_px_dir_set(const char *dir) {
    int k = 0;
    if (!dir || !dir[0]) return -1;
    while (dir[k] && k < 47) {
        fb_px_dir[k] = dir[k];
        k++;
    }
    fb_px_dir[k] = 0;
    return 0;
}
void os_fb_px_dir_get(char *out, int cap) {
    int k = 0;
    if (!out || cap < 2) return;
    while (fb_px_dir[k] && k + 1 < cap) {
        out[k] = fb_px_dir[k];
        k++;
    }
    out[k] = 0;
}
/* Print address forms for a pixel into dst. */
void os_fb_px_addr(int x, int y, char *out, int cap) {
    /* "fb://x/y id=N name=… path=fb/x_y" */
    int n = 0, v, ti, j;
    char t[12];
    u64 id;
    int i;
    if (!out || cap < 8) return;
    out[n++] = 'f';
    out[n++] = 'b';
    out[n++] = ':';
    out[n++] = '/';
    out[n++] = '/';
    v = x;
    ti = 0;
    if (!v) t[ti++] = '0';
    else
        while (v && ti < 11) {
            t[ti++] = (char)('0' + (v % 10));
            v /= 10;
        }
    for (j = ti - 1; j >= 0 && n + 1 < cap; j--) out[n++] = t[j];
    if (n + 1 < cap) out[n++] = '/';
    v = y;
    ti = 0;
    if (!v) t[ti++] = '0';
    else
        while (v && ti < 11) {
            t[ti++] = (char)('0' + (v % 10));
            v /= 10;
        }
    for (j = ti - 1; j >= 0 && n + 1 < cap; j--) out[n++] = t[j];
    if (n + 4 < cap) {
        out[n++] = ' ';
        out[n++] = 'i';
        out[n++] = 'd';
        out[n++] = '=';
    }
    id = os_fb_px_id(x, y);
    {
        u64 vv = id;
        ti = 0;
        if (!vv) t[ti++] = '0';
        else
            while (vv && ti < 11) {
                t[ti++] = (char)('0' + (int)(vv % 10));
                vv /= 10;
            }
        for (j = ti - 1; j >= 0 && n + 1 < cap; j--) out[n++] = t[j];
    }
    i = px_find(x, y);
    if (i >= 0 && px_tab[i].name[0] && n + 8 < cap) {
        const char *p = px_tab[i].name;
        out[n++] = ' ';
        out[n++] = 'n';
        out[n++] = '=';
        while (*p && n + 1 < cap) out[n++] = *p++;
    }
    out[n] = 0;
}
int os_fb_px_by_name(const char *name, int *ox, int *oy, u32 *ocol) {
    int i = px_find_name(name);
    if (i < 0) return -1;
    if (ox) *ox = px_tab[i].x;
    if (oy) *oy = px_tab[i].y;
    if (ocol) *ocol = px_tab[i].color;
    return i;
}
int os_fb_px_list(int max, void (*fn)(int i, int x, int y, u32 c, const char *name,
                                      const char *tag)) {
    int i, n = 0;
    if (!fn) return os_fb_px_count();
    for (i = 0; i < px_n && (max <= 0 || n < max); i++) {
        if (!(px_tab[i].flags & FB_PX_FLAG_LIVE)) continue;
        fn(i, px_tab[i].x, px_tab[i].y, px_tab[i].color, px_tab[i].name, px_tab[i].tag);
        n++;
    }
    return n;
}
/* Clone color/object from (x,y) to (dx,dy). */
int os_fb_px_clone(int x, int y, int dx, int dy) {
    u32 c = 0;
    int src, dst;
    os_fb_px_get(x, y, &c);
    shade(dx, dy, c);
    if (!fb_store_mode && px_find(x, y) < 0) return 0;
    src = px_find(x, y);
    dst = px_alloc(dx, dy, c);
    if (dst < 0) return -1;
    if (src >= 0) {
        int k = 0;
        while (px_tab[src].name[k] && k < 15) {
            px_tab[dst].name[k] = px_tab[src].name[k];
            k++;
        }
        px_tab[dst].name[k] = 0;
        k = 0;
        while (px_tab[src].tag[k] && k < 11) {
            px_tab[dst].tag[k] = px_tab[src].tag[k];
            k++;
        }
        px_tab[dst].tag[k] = 0;
    }
    return 0;
}
/* Scatter: paint N random-ish object pixels (LCG). */
int os_fb_px_scatter(int n, u32 color, u32 seed) {
    int i, x, y, w = sh_w, h = sh_h;
    if (w < 1 || h < 1) return -1;
    if (n < 1) n = 1;
    if (n > FB_PX_MAX) n = FB_PX_MAX;
    if (!seed) seed = 1;
    for (i = 0; i < n; i++) {
        seed = seed * 1103515245u + 12345u;
        x = (int)((seed >> 16) % (u32)w);
        seed = seed * 1103515245u + 12345u;
        y = (int)((seed >> 16) % (u32)h);
        os_fb_px_set(x, y, color);
    }
    return n;
}
/* Mirror object pixels across vertical midline. */
int os_fb_px_mirror(void) {
    int i, n = 0, w = sh_w;
    for (i = 0; i < px_n; i++) {
        int x, y;
        if (!(px_tab[i].flags & FB_PX_FLAG_LIVE)) continue;
        x = (int)px_tab[i].x;
        y = (int)px_tab[i].y;
        os_fb_px_clone(x, y, w - 1 - x, y);
        n++;
    }
    return n;
}
void os_fb_px_listen(int on) { fb_px_listen = on ? 1 : 0; }
void os_fb_px_peer(u32 ip) { fb_px_peer = ip; }
static u32 px_parse_ip(const char *s) {
    u32 a = 0, b = 0, c = 0, d = 0, *p = &a;
    int n = 0;
    if (!s) return 0;
    while (*s) {
        if (*s >= '0' && *s <= '9') {
            *p = *p * 10 + (u32)(*s - '0');
            if (*p > 255) return 0;
        } else if (*s == '.') {
            n++;
            if (n == 1) p = &b;
            else if (n == 2) p = &c;
            else if (n == 3) p = &d;
            else return 0;
        } else
            break;
        s++;
    }
    if (n != 3) return 0;
    return (a << 24) | (b << 16) | (c << 8) | d;
}
int os_fb_px_net_send(int x, int y, const char *ip) {
    /* Payload: "FBPX x y RRGGBB\n" */
    char pay[40], hx[8];
    u32 c = 0, dip;
    int n = 0, v, ti, j;
    char t[12];
    os_fb_px_get(x, y, &c);
    px_hex6(c, hx);
    pay[n++] = 'F';
    pay[n++] = 'B';
    pay[n++] = 'P';
    pay[n++] = 'X';
    pay[n++] = ' ';
    v = x;
    ti = 0;
    if (!v) t[ti++] = '0';
    else
        while (v && ti < 11) {
            t[ti++] = (char)('0' + (v % 10));
            v /= 10;
        }
    for (j = ti - 1; j >= 0 && n < 36; j--) pay[n++] = t[j];
    pay[n++] = ' ';
    v = y;
    ti = 0;
    if (!v) t[ti++] = '0';
    else
        while (v && ti < 11) {
            t[ti++] = (char)('0' + (v % 10));
            v /= 10;
        }
    for (j = ti - 1; j >= 0 && n < 36; j--) pay[n++] = t[j];
    pay[n++] = ' ';
    for (j = 0; j < 6 && n < 38; j++) pay[n++] = hx[j];
    pay[n++] = '\n';
    pay[n] = 0;
    if (!net_up()) return -1;
    dip = ip && ip[0] ? px_parse_ip(ip) : fb_px_peer;
    if (dip) return net_udp_send(dip, FB_PX_PORT, FB_PX_PORT, (u8 *)pay, (u32)n) < 0 ? -1 : 0;
    return net_udp_bcast(FB_PX_PORT, FB_PX_PORT, (u8 *)pay, (u32)n) < 0 ? -1 : 0;
}
int os_fb_px_net_recv(void) {
    u8 buf[64];
    u32 got = 0, sip = 0, c = 0;
    int x = 0, y = 0;
    char *s;
    if (!fb_px_listen || !net_up()) return 0;
    if (!net_udp_recv(FB_PX_PORT, buf, 63, &got, &sip) || got < 10) return 0;
    buf[got < 63 ? got : 63] = 0;
    if (buf[0] != 'F' || buf[1] != 'B' || buf[2] != 'P' || buf[3] != 'X') return 0;
    s = (char *)buf + 4;
    while (*s == ' ') s++;
    while (*s >= '0' && *s <= '9') {
        x = x * 10 + (*s - '0');
        s++;
    }
    while (*s == ' ') s++;
    while (*s >= '0' && *s <= '9') {
        y = y * 10 + (*s - '0');
        s++;
    }
    while (*s == ' ') s++;
    if (px_parse_hex6(s, &c)) return 0;
    os_fb_px_set(x, y, c);
    {
        int i = px_find(x, y);
        if (i >= 0) px_tab[i].flags |= FB_PX_FLAG_NET;
    }
    (void)sip;
    return 1;
}
/* eko-net style text blast on FB_PX_PORT (and reusable for messages). */
int os_fb_eko_net(const char *msg, const char *ip) {
    char pay[200];
    int n = 0;
    u32 dip;
    const char *p = msg ? msg : "";
    pay[n++] = 'E';
    pay[n++] = 'K';
    pay[n++] = 'O';
    pay[n++] = ' ';
    while (*p && n < 198) pay[n++] = *p++;
    pay[n++] = '\n';
    pay[n] = 0;
    if (!net_up()) return -1;
    dip = ip && ip[0] ? px_parse_ip(ip) : fb_px_peer;
    if (dip) return net_udp_send(dip, FB_PX_PORT, FB_PX_PORT, (u8 *)pay, (u32)n) < 0 ? -1 : 0;
    return net_udp_bcast(FB_PX_PORT, FB_PX_PORT, (u8 *)pay, (u32)n) < 0 ? -1 : 0;
}
int os_fb_eko_net_recv(char *out, int cap) {
    u8 buf[200];
    u32 got = 0, sip = 0;
    int i;
    if (!out || cap < 2) return 0;
    if (!net_up()) return 0;
    if (!net_udp_recv(FB_PX_PORT, buf, 199, &got, &sip) || got < 4) return 0;
    buf[got < 199 ? got : 199] = 0;
    if (buf[0] != 'E' || buf[1] != 'K' || buf[2] != 'O' || buf[3] != ' ') {
        /* maybe FBPX — ignore for eko recv */
        return 0;
    }
    i = 0;
    while (buf[4 + i] && buf[4 + i] != '\n' && i + 1 < cap) {
        out[i] = (char)buf[4 + i];
        i++;
    }
    out[i] = 0;
    (void)sip;
    return 1;
}
void os_fb_px_clear_objects(void) {
    mem_set(px_tab, 0, (u64)FB_PX_MAX * sizeof(fb_px));
    px_n = 0;
}
