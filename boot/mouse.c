/* PCI UHCI USB HID mouse + boot keyboard. Poll only. No libc. No IRQ.
   Controller: PCI class 0x0c/0x03/0x00 (UHCI). Scans PCI buses 0..31.
   Boot-protocol keyboard reports feed the shell via usb_kbd_pop(). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

void port_outb(unsigned short p, unsigned char v);
unsigned char port_inb(unsigned short p);
void port_outw(unsigned short p, unsigned short v);
unsigned short port_inw(unsigned short p);
void port_outl(unsigned short p, u32 v);
u32 port_inl(unsigned short p);
void mem_set(void *d, u64 v, u64 n);
void mem_copy(void *d, const void *s, u64 n);

#define U_BASE 0x04200000UL
#define U_FR   0x04200000UL
#define U_QH   0x04201000UL
#define U_TD   0x04201100UL
#define U_SET  0x04201200UL
#define U_DAT  0x04201300UL
#define U_PKT  0x04201400UL
#define U_ITD  0x04201500UL
#define U_IQH  0x04201600UL
#define U_KTD  0x04201700UL
#define U_KQH  0x04201800UL
#define U_KPKT 0x04201900UL

#define TD_ACTIVE  (1u << 23)
#define TD_STALL   (1u << 22)
#define TD_CERR    (3u << 27)
#define TD_LS      (1u << 26)
#define PID_SETUP  0x2du
#define PID_IN     0x69u
#define PID_OUT    0xe1u

struct utd {
    u32 link, sts, tok, buf;
};
struct uqh {
    u32 head, el;
};

static u16 io;
static int pci_ok, usb_ok, kbd_ok, ls_dev, mouse_ls, kbd_ls, ps2_ok;
static int mx, my, mbtn, subx, suby, toggle, addr, ep, pkt;
/* Framebuffer pointer (runtime sh_w×sh_h). Cell coords stay for text UIs. */
static int fx, fy;
static int kbd_addr, kbd_ep, kbd_pkt, kbd_tog, next_addr;
static u8 kbd_prev[8];
static int kq[16], kqh, kqt, kqn;
static u8 ps2_pkt[3];
static int ps2_n;

extern int sh_w;
extern int sh_h;

static void sync_cell_from_fb(void) {
    mx = fx / 8;
    my = fy / 19;
    if (mx < 0) mx = 0;
    if (my < 0) my = 0;
    if (mx > 79) mx = 79;
    if (my > 24) my = 24;
}
static int mouse_speed_milli = 2200; /* snappy default; Cursor slider is size, not speed */
static int acc_x, acc_y;             /* fractional remainder for accurate scaling */

static void clamp_fb(void) {
    int bw = sh_w > 0 ? sh_w : 640;
    int bh = sh_h > 0 ? sh_h : 480;
    if (fx < 0) fx = 0;
    if (fy < 0) fy = 0;
    if (fx > bw - 1) fx = bw - 1;
    if (fy > bh - 1) fy = bh - 1;
    sync_cell_from_fb();
}
static void apply_delta(int dx, int dy, int btn) {
    long long ax, ay;
    mbtn = btn & 7;
    /* Cap per-report motion — stops teleports when polls stall (high-res present). */
    if (dx > 40) dx = 40;
    if (dx < -40) dx = -40;
    if (dy > 40) dy = 40;
    if (dy < -40) dy = -40;
    /* Exact fixed-point: accumulate milli-pixels so slow speeds stay accurate. */
    ax = (long long)dx * (long long)mouse_speed_milli + (long long)acc_x;
    ay = (long long)dy * (long long)mouse_speed_milli + (long long)acc_y;
    fx += (int)(ax / 1000);
    fy += (int)(ay / 1000);
    acc_x = (int)(ax % 1000);
    acc_y = (int)(ay % 1000);
    clamp_fb();
}
void mouse_set_speed(int milli) {
    if (milli < 100) milli = 100;
    if (milli > 8000) milli = 8000;
    mouse_speed_milli = milli;
}
int mouse_get_speed(void) { return mouse_speed_milli; }
void mouse_set_fb(int x, int y) {
    fx = x;
    fy = y;
    acc_x = acc_y = 0;
    clamp_fb();
}
static int ps2_wait_write(void) {
    int i;
    for (i = 0; i < 100000; i++) {
        if (!(port_inb(0x64) & 2)) return 0;
        __asm__ volatile ("pause");
    }
    return -1;
}
static int ps2_wait_read(void) {
    int i;
    for (i = 0; i < 100000; i++) {
        if (port_inb(0x64) & 1) return 0;
        __asm__ volatile ("pause");
    }
    return -1;
}
static int ps2_cmd_aux(u8 cmd) {
    if (ps2_wait_write()) return -1;
    port_outb(0x64, 0xd4);
    if (ps2_wait_write()) return -1;
    port_outb(0x60, cmd);
    if (ps2_wait_read()) return -1;
    if (port_inb(0x60) != 0xfa) return -1;
    return 0;
}
static void ps2_mouse_init(void) {
    u8 cfg;
    int i;
    ps2_ok = 0;
    ps2_n = 0;
    if (ps2_wait_write()) return;
    port_outb(0x64, 0xa8); /* enable aux port */
    if (ps2_wait_write()) return;
    port_outb(0x64, 0x20);
    if (ps2_wait_read()) return;
    cfg = port_inb(0x60);
    cfg &= (u8)~0x20; /* aux clock on */
    cfg &= (u8)~0x10; /* keyboard clock on */
    cfg &= (u8)~0x02; /* no IRQ12; poll */
    /* Keep IRQ1 + scancode translation — clearing 0x40 made QEMU login keys dead. */
    cfg |= 0x41;
    if (ps2_wait_write()) return;
    port_outb(0x64, 0x60);
    if (ps2_wait_write()) return;
    port_outb(0x60, cfg);
    /* Drain leftovers. */
    for (i = 0; i < 64; i++) {
        if (!(port_inb(0x64) & 1)) break;
        (void)port_inb(0x60);
    }
    if (ps2_cmd_aux(0xff)) return; /* reset */
    if (ps2_wait_read()) return;
    (void)port_inb(0x60); /* BAT */
    if (ps2_wait_read()) return;
    (void)port_inb(0x60); /* device id */
    if (ps2_cmd_aux(0xf6)) return; /* defaults */
    if (ps2_cmd_aux(0xf4)) return; /* enable streaming */
    /* Re-enable first port + scanning after aux setup (bare metal + QEMU). */
    if (!ps2_wait_write()) port_outb(0x64, 0xae);
    if (!ps2_wait_write()) port_outb(0x60, 0xf4);
    if (!ps2_wait_read()) (void)port_inb(0x60);
    ps2_ok = 1;
}
/* Feed one aux byte (from getc drain or mouse_poll). */
void mouse_ps2_byte(unsigned char b) {
    int dx, dy;
    if (!ps2_ok) return;
    if (ps2_n == 0) {
        if (!(b & 0x08)) return; /* bit3 must be 1 in first byte */
        ps2_pkt[0] = b;
        ps2_n = 1;
        return;
    }
    ps2_pkt[ps2_n++] = b;
    if (ps2_n < 3) return;
    ps2_n = 0;
    dx = (int)(signed char)ps2_pkt[1];
    dy = (int)(signed char)ps2_pkt[2];
    /* PS/2 Y is opposite screen Y. */
    apply_delta(dx, -dy, (int)(ps2_pkt[0] & 7));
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
static void spin(int n) {
    int i;
    for (i = 0; i < n; i++) __asm__ volatile ("pause");
}
static u32 tok(u32 pid, u32 a, u32 e, u32 tg, u32 len) {
    u32 n = len ? (len - 1) : 0x7ffu;
    return pid | (a << 8) | (e << 15) | (tg << 19) | (n << 21);
}
static int run_td(struct utd *first, struct utd *last) {
    struct uqh *qh = (struct uqh *)U_QH;
    u32 *fr = (u32 *)U_FR;
    int i;
    /* Do not treat short-packet (bit 17 cleared length) as fatal; stall/babble/CRC only. */
    u32 err = TD_STALL | (1u << 21) | (1u << 20) | (1u << 18);
    qh->head = 1;
    qh->el = (u32)(u64)first;
    for (i = 0; i < 1024; i++) fr[i] = (u32)U_QH | 2u;
    port_outw(io + 6, 0);
    port_outw(io + 0, 0x00c1);
    for (i = 0; i < 800000; i++) {
        if (!(last->sts & TD_ACTIVE)) break;
        __asm__ volatile ("pause");
    }
    qh->el = 1;
    if (last->sts & TD_ACTIVE) return -1;
    if (first->sts & err) return -1;
    if (last->sts & err) return -1;
    return 0;
}
/* Low-speed control max packet is 8; full-speed allows 64. Chunk the data stage. */
static int ctrl(u8 *setup, u8 *data, int len, int din) {
    struct utd *t = (struct utd *)U_TD;
    u32 flags = TD_ACTIVE | TD_CERR | (ls_dev ? TD_LS : 0);
    int mps = ls_dev ? 8 : 64;
    int ndata, i, off, chunk, dt;
    if (len < 0) return -1;
    if (len > 128) len = 128;
    ndata = 0;
    if (len > 0 && data) {
        ndata = (len + mps - 1) / mps;
        if (ndata > 12) ndata = 12;
    }
    mem_set(t, 0, sizeof *t * (ndata + 2));
    if (!din && len > 0 && data) mem_copy((void *)U_DAT, data, (u64)len);
    /* SETUP */
    t[0].sts = flags;
    t[0].tok = tok(PID_SETUP, (u32)addr, 0, 0, 8);
    t[0].buf = (u32)U_SET;
    mem_copy((void *)U_SET, setup, 8);
    dt = 1;
    off = 0;
    for (i = 0; i < ndata; i++) {
        chunk = len - off;
        if (chunk > mps) chunk = mps;
        t[i].link = (u32)(u64)&t[i + 1];
        t[i + 1].sts = flags;
        t[i + 1].tok = tok(din ? PID_IN : PID_OUT, (u32)addr, 0, (u32)dt, (u32)chunk);
        t[i + 1].buf = (u32)U_DAT + (u32)off;
        off += chunk;
        dt ^= 1;
    }
    /* STATUS (DATA1 opposite of last data toggle, or DATA1 if no data) */
    if (ndata)
        t[ndata].link = (u32)(u64)&t[ndata + 1];
    else
        t[0].link = (u32)(u64)&t[1];
    {
        int si = ndata ? (ndata + 1) : 1;
        t[si].link = 1;
        t[si].sts = flags;
        t[si].tok = tok(din ? PID_OUT : PID_IN, (u32)addr, 0, 1, 0);
        t[si].buf = 0;
        if (run_td(&t[0], &t[si])) return -1;
    }
    if (len > 0 && din && data) mem_copy(data, (void *)U_DAT, (u64)len);
    return 0;
}
static void setup8(u8 *s, u8 typ, u8 req, u16 val, u16 idx, u16 len) {
    s[0] = typ;
    s[1] = req;
    s[2] = (u8)val;
    s[3] = (u8)(val >> 8);
    s[4] = (u8)idx;
    s[5] = (u8)(idx >> 8);
    s[6] = (u8)len;
    s[7] = (u8)(len >> 8);
}
static void link_intr(void) {
    struct uqh *mqh = (struct uqh *)U_IQH;
    struct uqh *kqh = (struct uqh *)U_KQH;
    u32 *fr = (u32 *)U_FR;
    int i;
    u32 first = 1;
    if (usb_ok && kbd_ok) {
        kqh->head = (u32)U_IQH | 2u;
        mqh->head = 1;
        first = (u32)U_KQH | 2u;
    } else if (kbd_ok) {
        kqh->head = 1;
        first = (u32)U_KQH | 2u;
    } else if (usb_ok) {
        mqh->head = 1;
        first = (u32)U_IQH | 2u;
    }
    for (i = 0; i < 1024; i++) fr[i] = first;
    if (first != 1) port_outw(io + 0, 0x00c1);
}
static void arm_mouse(void) {
    struct utd *td = (struct utd *)U_ITD;
    struct uqh *qh = (struct uqh *)U_IQH;
    u32 flags = TD_ACTIVE | TD_CERR | (mouse_ls ? TD_LS : 0);
    u32 n = pkt ? (u32)pkt : 3u;
    if (n > 8) n = 8;
    mem_set(td, 0, sizeof *td);
    td->link = 1;
    td->sts = flags;
    td->tok = tok(PID_IN, (u32)addr, (u32)ep, (u32)toggle, n);
    td->buf = (u32)U_PKT;
    qh->el = (u32)U_ITD;
    link_intr();
}
static void arm_kbd(void) {
    struct utd *td = (struct utd *)U_KTD;
    struct uqh *qh = (struct uqh *)U_KQH;
    u32 flags = TD_ACTIVE | TD_CERR | (kbd_ls ? TD_LS : 0);
    u32 n = kbd_pkt ? (u32)kbd_pkt : 8u;
    if (n > 8) n = 8;
    mem_set(td, 0, sizeof *td);
    td->link = 1;
    td->sts = flags;
    td->tok = tok(PID_IN, (u32)kbd_addr, (u32)kbd_ep, (u32)kbd_tog, n);
    td->buf = (u32)U_KPKT;
    qh->el = (u32)U_KTD;
    link_intr();
}
static int port_up(int p) {
    u16 sc;
    int i;
    sc = port_inw(io + p);
    if (!(sc & 1)) return 0;
    /* Port reset ≥50 ms, then enable. */
    port_outw(io + p, 0x0200);
    spin(2000000);
    port_outw(io + p, 0);
    spin(200000);
    sc = port_inw(io + p);
    ls_dev = (sc & 0x0100) ? 1 : 0;
    port_outw(io + p, (u16)(0x0004 | (sc & 0x0100)));
    spin(200000);
    for (i = 0; i < 40; i++) {
        sc = port_inw(io + p);
        if (sc & 4) return 1;
        spin(50000);
    }
    return (port_inw(io + p) & 1) ? 1 : 0;
}
static int parse_hid(u8 *desc, int want_proto, int *oep, int *opkt, int *oif) {
    int i, n, best_ep = 1, best_pkt = want_proto == 1 ? 8 : 3, ifn = 0, hit = 0;
    n = desc[0];
    if (n < 9) n = 9;
    for (i = 0; i + 2 < 64; ) {
        n = desc[i];
        if (n < 2) break;
        if (desc[i + 1] == 4 && i + 8 < 64) {
            ifn = desc[i + 2];
            if (desc[i + 5] == 3 && desc[i + 6] == 1 && desc[i + 7] == (u8)want_proto)
                hit = 1;
            else if (desc[i + 5] == 3 && want_proto == 2 && desc[i + 7] == 2)
                hit = 1;
            else if (desc[i + 5] == 3 && want_proto == 1 && desc[i + 7] == 1)
                hit = 1;
            else hit = 0;
        } else if (hit && desc[i + 1] == 5 && i + 6 < 64 && (desc[i + 2] & 0x80)) {
            best_ep = desc[i + 2] & 15;
            best_pkt = desc[i + 4];
            if (!best_pkt) best_pkt = want_proto == 1 ? 8 : 3;
            if (oep) *oep = best_ep;
            if (opkt) *opkt = best_pkt;
            if (oif) *oif = ifn;
            return 1;
        }
        i += n;
    }
    return 0;
}
static int cfg_hid(int want_proto, int *oaddr, int *oep, int *opkt) {
    u8 set[8], desc[64];
    int a, epn = 1, pk = want_proto == 1 ? 8 : 3, ifn = 0;
    int total, got;
    addr = 0;
    setup8(set, 0x80, 6, 0x0100, 0, 8);
    if (ctrl(set, desc, 8, 1)) {
        ls_dev = ls_dev ? 0 : 1;
        if (ctrl(set, desc, 8, 1)) return 0;
    }
    a = next_addr++;
    if (a < 1) a = 1;
    if (a > 127) return 0;
    setup8(set, 0x00, 5, (u16)a, 0, 0);
    if (ctrl(set, 0, 0, 0)) return 0;
    addr = a;
    spin(100000);
    /* Config descriptor: first 8 bytes for wTotalLength, then the rest. */
    mem_set(desc, 0, 64);
    setup8(set, 0x80, 6, 0x0200, 0, 8);
    if (ctrl(set, desc, 8, 1)) return 0;
    total = desc[2] | (desc[3] << 8);
    if (total < 9) total = 9;
    if (total > 64) total = 64;
    if (total > 8) {
        setup8(set, 0x80, 6, 0x0200, 0, (u16)total);
        if (ctrl(set, desc, total, 1)) {
            /* Keep the 8-byte header we already have and parse that. */
            got = 8;
        } else
            got = total;
        (void)got;
    }
    if (!parse_hid(desc, want_proto, &epn, &pk, &ifn)) {
        /* Fall back: any IN interrupt endpoint (legacy mouse path). */
        if (want_proto != 2) return 0;
        {
            int i, n = desc[0];
            if (n < 9) n = 9;
            for (i = 0; i + 6 < 64; i += n) {
                n = desc[i];
                if (n < 2) break;
                if (desc[i + 1] == 5 && (desc[i + 2] & 0x80)) {
                    epn = desc[i + 2] & 15;
                    pk = desc[i + 4];
                    if (!pk) pk = 3;
                    break;
                }
            }
        }
    }
    setup8(set, 0x00, 9, 1, 0, 0);
    if (ctrl(set, 0, 0, 0)) return 0;
    /* SET_PROTOCOL boot (0) on interface */
    setup8(set, 0x21, 0x0b, 0, (u16)ifn, 0);
    ctrl(set, 0, 0, 0);
    setup8(set, 0x21, 0x0a, 0, (u16)ifn, 0);
    ctrl(set, 0, 0, 0);
    if (oaddr) *oaddr = a;
    if (oep) *oep = epn;
    if (opkt) *opkt = pk;
    return 1;
}
static int try_port(int p) {
    int a, e, pk;
    int saved_ls = ls_dev;
    if (!port_up(p)) return 0;
    /* Prefer mouse first (QEMU attaches usb-mouse; keyboard is usually PS/2). */
    if (!usb_ok && cfg_hid(2, &a, &e, &pk)) {
        addr = a;
        ep = e;
        pkt = pk;
        toggle = 0;
        mouse_ls = ls_dev;
        usb_ok = 1;
        return 1;
    }
    ls_dev = saved_ls;
    if (!port_up(p)) return 0;
    if (!kbd_ok && cfg_hid(1, &a, &e, &pk)) {
        kbd_addr = a;
        kbd_ep = e;
        kbd_pkt = pk;
        kbd_tog = 0;
        kbd_ls = ls_dev;
        kbd_ok = 1;
        mem_set(kbd_prev, 0, 8);
        return 1;
    }
    return 0;
}
static void kq_push(int c) {
    if (c <= 0 || kqn >= 16) return;
    kq[kqt] = c;
    kqt = (kqt + 1) & 15;
    kqn++;
}
static int hid_key(u8 code, u8 mods) {
    /* USB HID boot-protocol usage IDs 0x04..0x38 → ASCII. */
    static const char un[] = {
        0, 0, 0, 0,
        'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
        'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
        '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
        '\n', 27, '\b', '\t', ' ',
        '-', '=', '[', ']', '\\', '#', ';', '\'', '`', ',', '.', '/'
    };
    static const char sh[] = {
        0, 0, 0, 0,
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
        'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
        '!', '@', '#', '$', '%', '^', '&', '*', '(', ')',
        '\n', 27, '\b', '\t', ' ',
        '_', '+', '{', '}', '|', '~', ':', '"', '~', '<', '>', '?'
    };
    int shift = (mods & 0x22) != 0;
    int ctrl = (mods & 0x11) != 0;
    int ch;
    if (code >= 0x04 && code <= 0x38) {
        ch = (int)(shift ? sh : un)[code];
        if (!ch) return -1;
        if (ctrl && ch >= 'a' && ch <= 'z') return ch - 'a' + 1;
        if (ctrl && ch >= 'A' && ch <= 'Z') return ch - 'A' + 1;
        return ch;
    }
    if (code == 0x4f) return 0x107; /* K_RIGHT */
    if (code == 0x50) return 0x106; /* K_LEFT */
    if (code == 0x51) return 0x101; /* K_DN */
    if (code == 0x52) return 0x100; /* K_UP */
    if (code == 0x4a) return 0x104; /* K_HOME */
    if (code == 0x4d) return 0x105; /* K_END */
    if (code == 0x4b) return 0x102; /* K_PGUP */
    if (code == 0x4e) return 0x103; /* K_PGDN */
    if (code == 0x4c) return 0x108; /* K_DEL */
    /* F9 / Ctrl+F9 — HomeDesk monitor restore (USB never updates PS/2 ctrl_on). */
    if (code == 0x42) return ctrl ? 0x10c : 0x10b; /* K_CTRL_F9 / K_F9 */
    return -1;
}
static int key_was(u8 code, const u8 *prev) {
    int i;
    if (!code) return 1;
    for (i = 2; i < 8; i++)
        if (prev[i] == code) return 1;
    return 0;
}
static void poll_kbd(void) {
    struct utd *td = (struct utd *)U_KTD;
    u8 *b;
    int i, c;
    if (!kbd_ok) return;
    if (td->sts & TD_ACTIVE) return;
    if (td->sts & TD_STALL) {
        kbd_tog ^= 1;
        arm_kbd();
        return;
    }
    b = (u8 *)U_KPKT;
    for (i = 2; i < 8; i++) {
        if (!b[i]) continue;
        if (key_was(b[i], kbd_prev)) continue;
        c = hid_key(b[i], b[0]);
        if (c > 0) kq_push(c);
    }
    mem_copy(kbd_prev, b, 8);
    kbd_tog ^= 1;
    arm_kbd();
}

void mouse_init(void) {
    u8 bus, slot, fun;
    int i;
    pci_ok = 0;
    usb_ok = 0;
    kbd_ok = 0;
    ps2_ok = 0;
    io = 0;
    next_addr = 1;
    kqh = kqt = kqn = 0;
    fx = (sh_w > 0 ? sh_w : 640) / 2;
    fy = (sh_h > 0 ? sh_h : 480) / 2;
    mbtn = 0;
    subx = suby = 0;
    sync_cell_from_fb();
    for (bus = 0; bus < 32 && !io; bus++) {
        for (slot = 0; slot < 32 && !io; slot++) {
            for (fun = 0; fun < 8; fun++) {
                u32 id = pci_r(bus, slot, fun, 0);
                u32 cls, bar, cmd, leg;
                if ((id & 0xffff) == 0xffff) continue;
                cls = pci_r(bus, slot, fun, 8);
                if (((cls >> 24) & 255) != 0x0c) continue;
                if (((cls >> 16) & 255) != 0x03) continue;
                pci_ok = 1;
                if (((cls >> 8) & 255) != 0x00) continue; /* UHCI only */
                bar = pci_r(bus, slot, fun, 0x20);
                if (!(bar & 1)) continue;
                cmd = pci_r(bus, slot, fun, 4);
                pci_w(bus, slot, fun, 4, cmd | 0x05);
                /* Take UHCI legacy from BIOS; clear SMI enables. */
                leg = pci_r(bus, slot, fun, 0xc0);
                pci_w(bus, slot, fun, 0xc0, (leg & 0xffff0000u) | 0x8f00u);
                io = (u16)(bar & ~3u);
                break;
            }
        }
    }
    if (io) {
        port_outw(io + 0, 0x0002);
        for (i = 0; i < 100000; i++) {
            if (!(port_inw(io + 0) & 2)) break;
            __asm__ volatile ("pause");
        }
        mem_set((void *)U_FR, 0, 4096);
        for (i = 0; i < 1024; i++) ((u32 *)U_FR)[i] = 1;
        port_outl(io + 8, (u32)U_FR);
        port_outw(io + 0x0c, 0x40);
        port_outw(io + 0, 0x0040);
        try_port(0x10);
        try_port(0x12);
        /* Retry once — some controllers need a second reset cycle. */
        if (!usb_ok && !kbd_ok) {
            next_addr = 1;
            try_port(0x10);
            try_port(0x12);
        }
        if (usb_ok) arm_mouse();
        if (kbd_ok) arm_kbd();
    }
    /* Always enable PS/2 aux too (bare metal + QEMU when USB path is quiet). */
    ps2_mouse_init();
}
void mouse_poll(void) {
    struct utd *td = (struct utd *)U_ITD;
    u8 *b;
    int dx, dy, n;
    u8 st;
    poll_kbd();
    /* Drain PS/2 aux bytes even when USB mouse is also present. */
    if (ps2_ok) {
        for (n = 0; n < 16; n++) {
            st = port_inb(0x64);
            if (!(st & 1) || !(st & 0x20)) break;
            mouse_ps2_byte(port_inb(0x60));
        }
    }
    if (!usb_ok) return;
    if (td->sts & TD_ACTIVE) return;
    if (td->sts & TD_STALL) {
        toggle ^= 1;
        arm_mouse();
        return;
    }
    b = (u8 *)U_PKT;
    n = pkt > 0 ? pkt : 3;
    if (n > 8) n = 8;
    dx = n > 1 ? (int)(signed char)b[1] : 0;
    dy = n > 2 ? (int)(signed char)b[2] : 0;
    /* QEMU/USB relative reports are small — scale for a usable desktop pointer. */
    /* Raw HID deltas — speed comes only from mouse_set_speed (accurate physics). */
    apply_delta(dx, dy, (int)(b[0] & 7));
    (void)subx;
    (void)suby;
    toggle ^= 1;
    arm_mouse();
}
/*
 * Drop queued relative motion without moving the pointer.
 * Call after a long framebuffer present so piled USB/PS2 packets do not
 * teleport the HomeDesk cursor.
 */
void mouse_flush(void) {
    struct utd *td = (struct utd *)U_ITD;
    int n;
    u8 st;
    acc_x = acc_y = 0;
    ps2_n = 0;
    if (ps2_ok) {
        for (n = 0; n < 64; n++) {
            st = port_inb(0x64);
            if (!(st & 1) || !(st & 0x20)) break;
            (void)port_inb(0x60);
        }
    }
    if (!usb_ok) return;
    if (td->sts & TD_ACTIVE) return;
    /* Keep button bits from the discarded report; ignore dx/dy. */
    {
        u8 *b = (u8 *)U_PKT;
        mbtn = (int)(b[0] & 7);
    }
    toggle ^= 1;
    arm_mouse();
}
void mouse_cell(int *x, int *y, int *btn) {
    if (x) *x = mx;
    if (y) *y = my;
    if (btn) *btn = mbtn;
}
void mouse_fb(int *x, int *y, int *btn) {
    if (x) *x = fx;
    if (y) *y = fy;
    if (btn) *btn = mbtn;
}
void mouse_nudge(int dx, int dy) {
    fx += dx;
    fy += dy;
    clamp_fb();
}
int mouse_pci(void) { return pci_ok; }
int mouse_usb(void) { return usb_ok; }
int mouse_ps2(void) { return ps2_ok; }
int usb_kbd(void) { return kbd_ok; }
int usb_kbd_pop(void) {
    int c;
    poll_kbd();
    if (!kqn) return -1;
    c = kq[kqh];
    kqh = (kqh + 1) & 15;
    kqn--;
    return c;
}
