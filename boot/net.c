/* infinit OS link. Ethernet, DHCP, and a tty page.
   The phone's closed tether protocol is not in here.
   No libc. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

void eko(const char *s);
void prints(const char *s);
void putc(char c);
void mem_set(void *d, u64 v, u64 n);
void mem_copy(void *d, const void *s, u64 n);
void port_outb(unsigned short p, unsigned char v);
unsigned char port_inb(unsigned short p);
void port_outw(unsigned short p, unsigned short v);
void port_outl(unsigned short p, u32 v);
u32 port_inl(unsigned short p);
int os_wait(unsigned ms);
void os_cell(int x, int y, int ch, int attr);
void os_fill(void);
void os_redraw(void);

#define N_RX 0x03400000UL
#define N_TX 0x03404000UL
#define N_FR 0x0340C000UL
#define N_PG 0x03410000UL
#define PG_N 48000u

static u16 io;
static int link_up, tx_i;
int link_cmd(const char *rest);
static u32 rx_off;
static u32 my_ip, gw_ip, dns_ip;
static u8 my_mac[6], gw_mac[6];
static int gw_known;
static u16 ip_id = 1;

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

static void say_ip(const char *k, u32 ip) {
    int o, n;
    prints(k);
    for (o = 0; o < 4; o++) {
        u32 v = (ip >> (24 - 8 * o)) & 255;
        char b[4];
        int i = 0;
        putc(o ? '.' : ' ');
        if (!v) putc('0');
        while (v && i < 3) {
            b[i++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (i) putc(b[--i]);
        (void)n;
    }
    putc('\n');
}

static u32 sum16(const u8 *p, u32 n, u32 s) {
    while (n > 1) {
        s += ((u32)p[0] << 8) | p[1];
        p += 2;
        n -= 2;
    }
    if (n) s += (u32)p[0] << 8;
    return s;
}
static u16 fold(u32 s) {
    while (s >> 16) s = (s & 0xffffu) + (s >> 16);
    return (u16)~s;
}
static int startswith(const char *s, const char *p) {
    if (!s || !p) return 0;
    while (*p)
        if (*s++ != *p++) return 0;
    return 1;
}
static int streq(const char *a, const char *b) {
    if (!a || !b) return a == b;
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}
static void wr16(u8 *p, u32 v) {
    p[0] = (u8)(v >> 8);
    p[1] = (u8)v;
}
static void wr32(u8 *p, u32 v) {
    p[0] = (u8)(v >> 24);
    p[1] = (u8)(v >> 16);
    p[2] = (u8)(v >> 8);
    p[3] = (u8)v;
}
static u16 rd16(const u8 *p) { return (u16)(((u16)p[0] << 8) | p[1]); }
static u32 rd32(const u8 *p) {
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3];
}

static int nic_open(void) {
    u8 bus, slot, fun;
    u32 id, bar, cmd;
    int i;
    io = 0;
    for (bus = 0; bus < 32 && !io; bus++) {
        for (slot = 0; slot < 32 && !io; slot++) {
            for (fun = 0; fun < 8; fun++) {
                id = pci_r(bus, slot, fun, 0);
                if ((id & 0xffff) != 0x10ec) continue;
                if ((id >> 16) != 0x8139) continue;
                bar = pci_r(bus, slot, fun, 0x10);
                if ((bar & 1) == 0) continue;
                cmd = pci_r(bus, slot, fun, 4);
                pci_w(bus, slot, fun, 4, cmd | 0x05);
                io = (u16)(bar & ~3u);
                break;
            }
        }
    }
    if (!io) return -1;
    port_outb((unsigned short)(io + 0x52), 0);
    port_outb((unsigned short)(io + 0x37), 0x10);
    for (i = 0; i < 100000; i++) {
        if (!(port_inb((unsigned short)(io + 0x37)) & 0x10)) break;
    }
    for (i = 0; i < 6; i++) my_mac[i] = port_inb((unsigned short)(io + i));
    mem_set((void *)N_RX, 0, 16384);
    rx_off = 0;
    tx_i = 0;
    port_outl((unsigned short)(io + 0x30), (u32)N_RX);
    port_outw((unsigned short)(io + 0x3c), 0x0005);
    port_outl((unsigned short)(io + 0x44), 0x8fu);
    port_outl((unsigned short)(io + 0x40), 0x03000700u);
    port_outw((unsigned short)(io + 0x38), 0xfff0);
    port_outb((unsigned short)(io + 0x37), 0x0c);
    return 0;
}
static void nic_close(void) {
    if (!io) return;
    port_outb((unsigned short)(io + 0x37), 0);
    link_up = 0;
}

static int nic_tx(const u8 *frm, u32 len) {
    u8 *tx;
    int i;
    if (!io || len > 1792) return -1;
    tx = (u8 *)(N_TX + (u32)tx_i * 2048);
    mem_set(tx, 0, 60);
    mem_copy(tx, frm, len);
    if (len < 60) len = 60;
    port_outl((unsigned short)(io + 0x20 + tx_i * 4), (u32)(N_TX + (u32)tx_i * 2048));
    port_outl((unsigned short)(io + 0x10 + tx_i * 4), len & 0x1fffu);
    for (i = 0; i < 200000; i++) {
        if (port_inl((unsigned short)(io + 0x10 + tx_i * 4)) & 0x8000u) break;
    }
    tx_i = (tx_i + 1) & 3;
    return 0;
}
static int nic_rx(u8 *dst, u32 cap, u32 *n) {
    u8 *rx = (u8 *)N_RX;
    u16 st, len;
    u32 off;
    if (!io) return 0;
    if (port_inb((unsigned short)(io + 0x37)) & 1) return 0;
    off = rx_off;
    st = (u16)rx[off] | ((u16)rx[off + 1] << 8);
    len = (u16)rx[off + 2] | ((u16)rx[off + 3] << 8);
    if (!(st & 1) || len < 64 || len > 2000) {
        rx_off = 0;
        port_outw((unsigned short)(io + 0x38), 0xfff0);
        return 0;
    }
    if ((u32)len - 4 > cap) {
        rx_off = 0;
        port_outw((unsigned short)(io + 0x38), 0xfff0);
        return 0;
    }
    mem_copy(dst, rx + off + 4, len - 4);
    *n = (u32)len - 4;
    off = (off + len + 4u + 3u) & ~3u;
    if (off >= 8192) off -= 8192;
    rx_off = off;
    port_outw((unsigned short)(io + 0x38), (unsigned short)(off - 16));
    return 1;
}

static int arp_send(u32 tip, const u8 *tmac, int reply) {
    u8 *f = (u8 *)N_FR;
    int i;
    mem_set(f, 0, 64);
    for (i = 0; i < 6; i++) {
        f[i] = tmac ? tmac[i] : 0xff;
        f[6 + i] = my_mac[i];
    }
    wr16(f + 12, 0x0806);
    wr16(f + 14, 1);
    wr16(f + 16, 0x0800);
    f[18] = 6;
    f[19] = 4;
    wr16(f + 20, reply ? 2 : 1);
    for (i = 0; i < 6; i++) f[22 + i] = my_mac[i];
    wr32(f + 28, my_ip);
    for (i = 0; i < 6; i++) f[32 + i] = tmac ? tmac[i] : 0;
    wr32(f + 38, tip);
    return nic_tx(f, 42);
}
static void note_arp(const u8 *f, u32 n) {
    u32 tip, sip;
    int i;
    if (n < 42 || rd16(f + 12) != 0x0806) return;
    sip = rd32(f + 28);
    tip = rd32(f + 38);
    if (rd16(f + 20) == 1 && tip == my_ip && my_ip) arp_send(sip, f + 22, 1);
    if (rd16(f + 20) == 2 && gw_ip && sip == gw_ip) {
        for (i = 0; i < 6; i++) gw_mac[i] = f[22 + i];
        gw_known = 1;
    }
}
int os_key(void);
void os_unget(int c);
void os_pause(unsigned ms);
static int wait_rx(u8 *dst, u32 cap, u32 *n, unsigned ms) {
    unsigned t;
    for (t = 0; t < ms; t++) {
        int c;
        if (nic_rx(dst, cap, n)) {
            note_arp(dst, *n);
            return 1;
        }
        c = os_key();
        if (c == 26) return -2;
        if (c > 0 || c == 3) os_unget(c);
        os_pause(1);
    }
    return 0;
}
static int arp_resolve(u32 ip) {
    int try, i;
    u8 *f = (u8 *)N_FR;
    u32 n = 0;
    if (!ip) return -1;
    if (ip == gw_ip && gw_known) return 0;
    for (try = 0; try < 4; try++) {
        u8 bcast[6];
        for (i = 0; i < 6; i++) bcast[i] = 0xff;
        arp_send(ip, 0, 0);
        (void)bcast;
        {
            int wr = wait_rx(f, 1600, &n, 200);
            if (wr == -2) return -1;
            if (wr != 1) continue;
        }
        if (n >= 42 && rd16(f + 12) == 0x0806 &&
            rd16(f + 20) == 2 && rd32(f + 28) == ip) {
            for (i = 0; i < 6; i++) gw_mac[i] = f[22 + i];
            if (ip == gw_ip) gw_known = 1;
            return 0;
        }
    }
    return -1;
}

static int ip_tx(u32 dip, u8 proto, const u8 *pay, u32 plen, const u8 *dmac) {
    u8 *f = (u8 *)N_FR;
    u32 tot = 20 + plen;
    int i;
    u16 c;
    if (tot > 1500) return -1;
    mem_set(f, 0, 14 + tot);
    for (i = 0; i < 6; i++) {
        f[i] = dmac[i];
        f[6 + i] = my_mac[i];
    }
    wr16(f + 12, 0x0800);
    f[14] = 0x45;
    wr16(f + 16, tot);
    wr16(f + 18, ip_id++);
    wr16(f + 20, 0x4000);
    f[22] = 64;
    f[23] = proto;
    wr32(f + 26, my_ip);
    wr32(f + 30, dip);
    c = fold(sum16(f + 14, 20, 0));
    wr16(f + 24, c);
    if (plen) mem_copy(f + 34, pay, plen);
    return nic_tx(f, 14 + tot);
}

static int udp_tx(u32 dip, u16 sport, u16 dport, const u8 *pay, u32 plen, const u8 *dmac) {
    u8 *u = (u8 *)(N_FR + 4096);
    u32 ulen = 8 + plen;
    mem_set(u, 0, ulen);
    wr16(u, sport);
    wr16(u + 2, dport);
    wr16(u + 4, ulen);
    wr16(u + 6, 0);
    if (plen) mem_copy(u + 8, pay, plen);
    return ip_tx(dip, 17, u, ulen, dmac);
}

static void dhcp_opt(u8 *p, int *n, u8 code, u8 len, const u8 *v) {
    int i;
    p[(*n)++] = code;
    p[(*n)++] = len;
    for (i = 0; i < len; i++) p[(*n)++] = v[i];
}
static int dhcp_go(void) {
    u8 *pay = (u8 *)(N_FR + 1800);
    u8 bcast[6];
    u8 req[4];
    u32 xid = 0x494e4654u, n = 0, offer = 0, server = 0;
    int i, step;
    for (i = 0; i < 6; i++) bcast[i] = 0xff;
    my_ip = 0;
    gw_ip = 0;
    dns_ip = 0;
    gw_known = 0;
    for (step = 0; step < 2; step++) {
        int spins;
        mem_set(pay, 0, 300);
        pay[0] = 1;
        pay[1] = 1;
        pay[2] = 6;
        wr32(pay + 4, xid);
        wr16(pay + 10, 0x8000);
        for (i = 0; i < 6; i++) pay[28 + i] = my_mac[i];
        wr32(pay + 236, 0x63825363u);
        n = 240;
        req[0] = step ? 3 : 1;
        dhcp_opt(pay, (int *)&n, 53, 1, req);
        if (step && offer) dhcp_opt(pay, (int *)&n, 50, 4, (u8 *)&offer);
        /* option 50 wants network order bytes already in offer u32 stored big-endian via pointer.
           offer is host-order. Write bytes explicitly. */
        if (step && offer) {
            n -= 6;
            pay[n++] = 50;
            pay[n++] = 4;
            pay[n++] = (u8)(offer >> 24);
            pay[n++] = (u8)(offer >> 16);
            pay[n++] = (u8)(offer >> 8);
            pay[n++] = (u8)offer;
        }
        if (step && server) {
            pay[n++] = 54;
            pay[n++] = 4;
            pay[n++] = (u8)(server >> 24);
            pay[n++] = (u8)(server >> 16);
            pay[n++] = (u8)(server >> 8);
            pay[n++] = (u8)server;
        }
        req[0] = 1;
        req[1] = 3;
        req[2] = 6;
        dhcp_opt(pay, (int *)&n, 55, 3, req);
        pay[n++] = 255;
        udp_tx(0xffffffffu, 68, 67, pay, n, bcast);
        for (spins = 0; spins < 8; spins++) {
            u8 *f = (u8 *)N_FR;
            u32 ln = 0, op = 0;
            int k;
            const u8 *bp;
            {
                int wr = wait_rx(f, 1600, &ln, 250);
                if (wr == -2) return -1;
                if (wr != 1) continue;
            }
            if (ln < 42 + 240 || rd16(f + 12) != 0x0800) continue;
            if (f[23] != 17) continue;
            if (rd16(f + 34) != 67 || rd16(f + 36) != 68) continue;
            bp = f + 42;
            if (bp[0] != 2 || rd32(bp + 4) != xid) continue;
            offer = rd32(bp + 16);
            k = 240;
            while (k < 300 && bp[k] != 255) {
                u8 code, olen;
                if (bp[k] == 0) {
                    k++;
                    continue;
                }
                code = bp[k++];
                if (k >= 300) break;
                olen = bp[k++];
                if (code == 53 && olen >= 1) op = bp[k];
                if (code == 1 && olen >= 4) {
                }
                if (code == 3 && olen >= 4) gw_ip = rd32(bp + k);
                if (code == 6 && olen >= 4) dns_ip = rd32(bp + k);
                if (code == 54 && olen >= 4) server = rd32(bp + k);
                k += olen;
            }
            if (!step && op == 2 && offer) break;
            if (step && op == 5 && offer) {
                my_ip = offer;
                if (!gw_ip) gw_ip = (my_ip & 0xffffff00u) | 2;
                if (!dns_ip) dns_ip = gw_ip;
                return 0;
            }
        }
    }
    return -1;
}

static int dns_a(const char *host, u32 *ip) {
    u8 *q = (u8 *)(N_FR + 1800);
    u8 *f;
    u32 n = 0, ln;
    int part = 0, i;
    const char *p = host;
    const u8 *dmac = gw_mac;
    if (!dns_ip || !gw_known) return -1;
    mem_set(q, 0, 64);
    wr16(q, 0x1234);
    wr16(q + 2, 0x0100);
    wr16(q + 4, 1);
    n = 12;
    while (*p && *p != '/') {
        const char *s = p;
        int len = 0;
        while (*p && *p != '.' && *p != '/') {
            p++;
            len++;
        }
        if (!len || n + len + 1 > 200) return -1;
        q[n++] = (u8)len;
        for (i = 0; i < len; i++) q[n++] = (u8)s[i];
        if (*p == '.') p++;
        part++;
    }
    q[n++] = 0;
    wr16(q + n, 1);
    wr16(q + n + 2, 1);
    n += 4;
    (void)part;
    if (udp_tx(dns_ip, 12345, 53, q, n, dmac)) return -1;
    f = (u8 *)N_FR;
    for (i = 0; i < 6; i++) {
        const u8 *u;
        int an, k;
        {
            int wr = wait_rx(f, 1600, &ln, 300);
            if (wr == -2) return -1;
            if (wr != 1) continue;
        }
        if (ln < 14 + 20 + 8 + 12 || rd16(f + 12) != 0x0800 || f[23] != 17) continue;
        if (rd16(f + 36) != 12345) continue;
        u = f + 42;
        if (rd16(u) != 0x1234) continue;
        an = rd16(u + 6);
        k = 12;
        while (u[k] && k < 200) k += u[k] + 1;
        k += 5;
        while (an-- > 0 && k + 12 < (int)ln) {
            if ((u[k] & 0xc0) == 0xc0) k += 2;
            else {
                while (u[k] && k < 400) k += u[k] + 1;
                k++;
            }
            if (rd16(u + k) == 1 && rd16(u + k + 2) == 1 && rd16(u + k + 8) == 4) {
                *ip = rd32(u + k + 10);
                return 0;
            }
            k += 10 + rd16(u + k + 8);
        }
    }
    return -1;
}

static u32 tcp_snd, tcp_rcv, tcp_rip;
static u16 tcp_lp, tcp_rp, tcp_port;
static int tcp_on;

static int tcp_tx(u8 flags, const u8 *data, u32 dlen) {
    u8 *t = (u8 *)(N_FR + 2000);
    u8 pseudo[12];
    u32 tlen = 20 + dlen;
    u16 c;
    mem_set(t, 0, tlen);
    wr16(t, tcp_lp);
    wr16(t + 2, tcp_rp);
    wr32(t + 4, tcp_snd);
    wr32(t + 8, tcp_rcv);
    t[12] = 0x50;
    t[13] = flags;
    wr16(t + 14, 20000);
    if (dlen) mem_copy(t + 20, data, dlen);
    wr32(pseudo, my_ip);
    wr32(pseudo + 4, tcp_rip);
    pseudo[8] = 0;
    pseudo[9] = 6;
    wr16(pseudo + 10, tlen);
    c = fold(sum16(t, tlen, sum16(pseudo, 12, 0)));
    wr16(t + 16, c);
    return ip_tx(tcp_rip, 6, t, tlen, gw_mac);
}
static int tcp_open(u32 ip, u16 port) {
    int try;
    u8 *f = (u8 *)N_FR;
    u32 ln;
    if (arp_resolve(gw_ip)) return -1;
    /* Drop the previous fetch so the next one is a new connection. */
    if (tcp_lp && tcp_rip) tcp_tx(0x14, 0, 0);
    tcp_rip = ip;
    tcp_rp = port;
    if (tcp_port < 41000 || tcp_port >= 60000) tcp_port = 41000;
    tcp_lp = tcp_port++;
    tcp_snd = 0x1000;
    tcp_rcv = 0;
    tcp_on = 0;
    for (try = 0; try < 4; try++) {
        int spins;
        tcp_tx(0x02, 0, 0);
        for (spins = 0; spins < 6; spins++) {
            const u8 *t;
            u8 fl;
            {
                int wr = wait_rx(f, 1600, &ln, 200);
                if (wr == -2) return -1;
                if (wr != 1) continue;
            }
            if (ln < 14 + 20 + 20 || rd16(f + 12) != 0x0800 || f[23] != 6) continue;
            t = f + 34;
            if (rd16(t) != tcp_rp || rd16(t + 2) != tcp_lp) continue;
            fl = t[13];
            if ((fl & 0x12) == 0x12) {
                tcp_rcv = rd32(t + 4) + 1;
                tcp_snd = 0x1001;
                tcp_tx(0x10, 0, 0);
                tcp_on = 1;
                return 0;
            }
        }
    }
    return -1;
}
static int tcp_round(const u8 *req, u32 rn, u8 *body, u32 cap, u32 *got) {
    int try, spins, quiet;
    u32 have = 0;
    *got = 0;
    for (try = 0; try < 2; try++) {
        quiet = 0;
        tcp_tx(0x18, req, rn);
        for (spins = 0; spins < 180; spins++) {
            u8 *f = (u8 *)N_FR;
            u32 ln = 0, seq, iplen, hlen, tlen, pay;
            const u8 *t;
            u8 fl;
            {
                int wr = wait_rx(f, 1600, &ln, 200);
                if (wr == -2) return -1;
                if (wr != 1) {
                    if (have) quiet++;
                    if (have && quiet >= 4) {
                        tcp_tx(0x11, 0, 0);
                        *got = have;
                        tcp_on = 0;
                        return 0;
                    }
                    continue;
                }
                quiet = 0;
            }
            if (ln < 14 + 20 + 20 || rd16(f + 12) != 0x0800 || f[23] != 6) continue;
            t = f + 34;
            if (rd16(t) != tcp_rp || rd16(t + 2) != tcp_lp) continue;
            iplen = rd16(f + 16);
            hlen = (f[14] & 15) * 4;
            tlen = ((t[12] >> 4) & 15) * 4;
            if (14 + hlen + tlen > ln) continue;
            seq = rd32(t + 4);
            fl = t[13];
            pay = 0;
            if (iplen >= hlen + tlen) pay = iplen - hlen - tlen;
            if (pay && seq == tcp_rcv) {
                u32 cpy = pay;
                if (have + cpy > cap) cpy = cap - have;
                mem_copy(body + have, f + 14 + hlen + tlen, cpy);
                have += cpy;
                tcp_rcv += pay;
                tcp_tx(0x10, 0, 0);
            } else if (fl & 0x10) {
                /* ack of our data */
            }
            if (fl & 1) {
                if (seq + pay == tcp_rcv || pay == 0) tcp_rcv = seq + pay + 1;
                tcp_tx(0x10, 0, 0);
                *got = have;
                tcp_on = 0;
                return have ? 0 : -1;
            }
            if (have > 64 && (fl & 0x08)) {
                /* push, keep reading a little */
            }
        }
        if (have) {
            *got = have;
            tcp_tx(0x11, 0, 0);
            tcp_on = 0;
            return 0;
        }
    }
    return -1;
}

static int enc_url(const char *s, char *d, int cap) {
    int n = 0;
    while (*s && n + 4 < cap) {
        char c = *s++;
        int ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                 c == '-' || c == '_' || c == '.' || c == '/' || c == ':' || c == '?';
        if (ok) d[n++] = c;
        else if (c == ' ') d[n++] = '+';
        else {
            static const char h[] = "0123456789ABCDEF";
            d[n++] = '%';
            d[n++] = h[((u8)c) >> 4];
            d[n++] = h[((u8)c) & 15];
        }
    }
    d[n] = 0;
    return n;
}
static int is_ipv4(const char *s) {
    int dots = 0, dig = 0;
    if (!*s) return 0;
    while (*s && *s != '/') {
        if (*s == '.') {
            if (!dig) return 0;
            dots++;
            dig = 0;
        } else if (*s >= '0' && *s <= '9') dig++;
        else return 0;
        s++;
    }
    return dots == 3 && dig;
}
static u32 parse_ip(const char *s) {
    u32 ip = 0;
    int o;
    for (o = 0; o < 4; o++) {
        u32 v = 0;
        while (*s >= '0' && *s <= '9') {
            v = v * 10 + (u32)(*s - '0');
            s++;
        }
        ip = (ip << 8) | (v & 255);
        if (o < 3 && *s == '.') s++;
    }
    return ip;
}

int net_fetch(const char *url, u8 *body, u32 cap, u32 *got);
static int fetch_url(const char *url, u8 *body, u32 cap, u32 *got) {
    int https = 0;
    const char *p = url;
    char host[80], path[160], req[700], full[240];
    int hn = 0, pn = 0, rn = 0;
    u32 ip = 0;
    u16 port = 80;
    *got = 0;
    if (!link_up) return -1;
    if (p[0] == 'h' && p[1] == 't' && p[2] == 't' && p[3] == 'p') {
        if (p[4] == 's') {
            https = 1;
            p += 8;
        } else p += 7;
    } else https = 1;
    while (*p && *p != '/' && *p != ':' && hn < 78) host[hn++] = *p++;
    host[hn] = 0;
    if (*p == ':') {
        port = 0;
        p++;
        while (*p >= '0' && *p <= '9') {
            port = (u16)(port * 10 + (*p - '0'));
            p++;
        }
    }
    if (*p == '/') {
        while (*p && pn < 158) path[pn++] = *p++;
    } else path[pn++] = '/';
    path[pn] = 0;
    if (https || !is_ipv4(host)) {
        int i;
        const char *scheme = https ? "https://" : "http://";
        rn = 0;
        for (i = 0; scheme[i] && rn < 220; i++) full[rn++] = scheme[i];
        for (i = 0; host[i] && rn < 220; i++) full[rn++] = host[i];
        for (i = 0; path[i] && rn < 230; i++) full[rn++] = path[i];
        full[rn] = 0;
        ip = (10u << 24) | (0u << 16) | (2u << 8) | 100u;
        port = 80;
        rn = 0;
        {
            char enc[300];
            int el = enc_url(full, enc, 300);
            const char *a = "GET /fetch?u=";
            const char *b = " HTTP/1.0\r\nHost: page\r\nConnection: close\r\n\r\n";
            int k;
            for (k = 0; a[k] && rn < 680; k++) req[rn++] = a[k];
            for (k = 0; k < el && rn < 680; k++) req[rn++] = enc[k];
            for (k = 0; b[k] && rn < 690; k++) req[rn++] = b[k];
            req[rn] = 0;
        }
    } else {
        int k;
        const char *a = "GET ";
        const char *b = " HTTP/1.0\r\nHost: ";
        const char *c = "\r\nConnection: close\r\n\r\n";
        ip = parse_ip(host);
        rn = 0;
        for (k = 0; a[k]; k++) req[rn++] = a[k];
        for (k = 0; path[k] && rn < 600; k++) req[rn++] = path[k];
        for (k = 0; b[k] && rn < 640; k++) req[rn++] = b[k];
        for (k = 0; host[k] && rn < 660; k++) req[rn++] = host[k];
        for (k = 0; c[k] && rn < 690; k++) req[rn++] = c[k];
        req[rn] = 0;
    }
    if (tcp_open(ip, port)) return -1;
    if (tcp_round((const u8 *)req, (u32)rn, body, cap, got)) return -1;
    return 0;
}
int net_fetch(const char *url, u8 *body, u32 cap, u32 *got) {
    if (!url || !body || !got) return -1;
    if (!link_up) {
        if (link_cmd("on")) return -1;
    }
    return fetch_url(url, body, cap, got);
}
/* Client TCP exchange for P2P repo get and similar. */
int net_tcp_xact(u32 ip, u16 port, const u8 *req, u32 rn, u8 *body, u32 cap, u32 *got) {
    if (!body || !got) return -1;
    *got = 0;
    if (!link_up || !ip) return -1;
    if (tcp_open(ip, port)) return -1;
    return tcp_round(req, rn, body, cap, got);
}

static u32 page_n;
static int page_top;
#define PAGE_ROWS 48
#define PAGE_COLS 76
static char page_line[PAGE_ROWS][PAGE_COLS + 1];
static int page_rows;
static void cell_s(int x, int y, const char *s, int attr) {
    while (*s && x < 80) os_cell(x++, y, *s++, attr);
}
static void page_clear(void) {
    page_rows = 0;
    page_line[0][0] = 0;
}
static void page_nl(void) {
    int n;
    if (page_rows <= 0) return;
    n = 0;
    while (page_line[page_rows - 1][n]) n++;
    if (!n) return;
    if (page_rows >= PAGE_ROWS) return;
    page_line[page_rows][0] = 0;
    page_rows++;
}
static void page_ch(char c) {
    int n;
    if (c == '\n') {
        page_nl();
        return;
    }
    if (c < 32 || c > 126) return;
    if (page_rows <= 0) {
        page_rows = 1;
        page_line[0][0] = 0;
    }
    n = 0;
    while (page_line[page_rows - 1][n]) n++;
    if (c == ' ' && (n == 0 || page_line[page_rows - 1][n - 1] == ' ')) return;
    if (n >= PAGE_COLS) {
        page_nl();
        if (page_rows <= 0 || page_rows > PAGE_ROWS) return;
        if (page_rows == PAGE_ROWS && page_line[PAGE_ROWS - 1][0]) return;
        n = 0;
        while (page_line[page_rows - 1][n]) n++;
        if (c == ' ') return;
    }
    if (page_rows > PAGE_ROWS) return;
    page_line[page_rows - 1][n] = c;
    page_line[page_rows - 1][n + 1] = 0;
}
static int tag_is(const u8 *p, u32 n, u32 i, const char *s) {
    int k = 0;
    while (s[k]) {
        char c;
        if (i + (u32)k >= n) return 0;
        c = (char)p[i + (u32)k];
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
        if (c != s[k]) return 0;
        k++;
    }
    return 1;
}
static void page_from_html(const u8 *p, u32 n) {
    u32 i = 0;
    page_clear();
    while (i < n && page_rows < PAGE_ROWS) {
        if (p[i] == '<') {
            int skip = tag_is(p, n, i + 1, "script") || tag_is(p, n, i + 1, "style");
            while (i < n && p[i] != '>') i++;
            if (i < n) i++;
            if (skip) {
                while (i + 1 < n && !(p[i] == '<' && p[i + 1] == '/')) i++;
            } else page_ch('\n');
            continue;
        }
        if (p[i] == '&') {
            if (tag_is(p, n, i, "&amp;")) { page_ch('&'); i += 5; continue; }
            if (tag_is(p, n, i, "&lt;")) { page_ch('<'); i += 4; continue; }
            if (tag_is(p, n, i, "&gt;")) { page_ch('>'); i += 4; continue; }
            if (tag_is(p, n, i, "&quot;")) { page_ch('"'); i += 6; continue; }
            if (tag_is(p, n, i, "&nbsp;")) { page_ch(' '); i += 6; continue; }
            page_ch(' ');
            while (i < n && p[i] != ';' && p[i] != ' ' && p[i] != '<') i++;
            if (i < n && p[i] == ';') i++;
            continue;
        }
        {
            char c = (char)p[i++];
            if (c == '\n' || c == '\r' || c == '\t') c = ' ';
            page_ch(c);
        }
    }
    page_nl();
}
static void page_from_text(const u8 *p, u32 n) {
    u32 i;
    page_clear();
    for (i = 0; i < n && page_rows < PAGE_ROWS; i++) {
        char c = (char)p[i];
        if (c == '\r') continue;
        page_ch(c == '\n' ? '\n' : c);
    }
    page_nl();
}
static int looks_html(const u8 *p, u32 n) {
    u32 i;
    for (i = 0; i + 5 < n && i < 500; i++) {
        if (p[i] == '<' && (p[i + 1] == '!' || p[i + 1] == 'h' || p[i + 1] == 'H'))
            return 1;
    }
    return 0;
}
static int grab_tag(const u8 *p, u32 n, u32 *i, const char *a, const char *b, char *o, int cap) {
    u32 k = *i;
    int al = 0, bl = 0, m = 0;
    while (a[al]) al++;
    while (b[bl]) bl++;
    while (k + (u32)al < n) {
        int s = 1, t;
        for (t = 0; t < al; t++) {
            char c = (char)p[k + t];
            if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
            if (c != a[t]) {
                s = 0;
                break;
            }
        }
        if (s) break;
        k++;
    }
    if (k + (u32)al >= n) return 0;
    k += (u32)al;
    while (k < n && m + 1 < cap) {
        int s = 1, t;
        char c;
        if (k + (u32)bl <= n) {
            s = 1;
            for (t = 0; t < bl; t++) {
                c = (char)p[k + t];
                if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
                if (c != b[t]) {
                    s = 0;
                    break;
                }
            }
            if (s) break;
        }
        c = (char)p[k++];
        if (c == '<') break;
        if (c == '\n' || c == '\r' || c == '\t') c = ' ';
        if (c == ' ' && m && o[m - 1] == ' ') continue;
        o[m++] = c;
    }
    while (m && o[m - 1] == ' ') m--;
    o[m] = 0;
    *i = k;
    return m > 0;
}

static void show_page(const char *url, const u8 *body, u32 n, char *query) {
    char head[60];
    int y, x, i, google = 0, room, y0;
    const u8 *raw = body;
    u32 rn = n;
    for (i = 0; url[i]; i++) {
        char c = url[i];
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
        if (c == 'g' && url[i + 1] == 'o' && url[i + 2] == 'o') google = 1;
    }
    {
        u32 k = 0;
        while (k + 4 < rn) {
            if (raw[k] == '\r' && raw[k + 1] == '\n' && raw[k + 2] == '\r' && raw[k + 3] == '\n') {
                raw += k + 4;
                rn -= k + 4;
                break;
            }
            k++;
        }
    }
    if (looks_html(raw, rn)) page_from_html(raw, rn);
    else page_from_text(raw, rn);
    while (page_rows > 0 && !page_line[page_rows - 1][0]) page_rows--;
    if (page_top < 0) page_top = 0;
    if (page_top > 0 && page_top >= page_rows) page_top = page_rows ? page_rows - 1 : 0;
    os_fill();
    for (x = 0; x < 80; x++) os_cell(x, 0, ' ', 0x1f);
    cell_s(1, 0, "clank", 0x1f);
    i = 0;
    while (url[i] && i < 56) {
        head[i] = url[i];
        i++;
    }
    head[i] = 0;
    cell_s(8, 0, head, 0x1f);
    cell_s(74, 0, "esc", 0x1e);
    y0 = 1;
    room = google ? 19 : 21;
    if (google && page_top == 0 && page_rows && page_line[0][0] == 'G' && !page_line[0][6]) {
        int gl = 0;
        while (page_line[0][gl]) gl++;
        cell_s((80 - gl) / 2, 2, page_line[0], 0x0f);
        y0 = 4;
        room = 15;
    }
    for (y = 0; y < room; y++) {
        int src = page_top + y + (y0 == 4 ? 1 : 0);
        if (src >= 0 && src < page_rows) cell_s(2, y0 + y, page_line[src], 0x0f);
    }
    if (google) {
        for (x = 2; x < 78; x++) os_cell(x, 21, ' ', 0x70);
        os_cell(2, 21, '[', 0x70);
        os_cell(77, 21, ']', 0x70);
        cell_s(4, 21, (query && query[0]) ? query : "search", 0x70);
        cell_s(2, 23, "up down    enter searches    esc shell", 0x07);
    } else cell_s(2, 23, "up down    esc shell", 0x07);
}

int site_fetch(const char *url, u8 *buf, u32 cap, u32 *got);
int site_search(const char *query);

static int clank_once(const char *url, char *query) {
    u8 *body = (u8 *)N_PG;
    u32 got = 0;
    char title[80];
    u32 at = 0;
    int p2p = 0;
    eko("clank fetching");
    if (startswith(url, "p2p://") || startswith(url, "pool://") || startswith(url, "site://") ||
        startswith(url, "site/") || startswith(url, "site ")) {
        char full[200];
        int n = 0;
        const char *u = url;
        p2p = 1;
        if (startswith(u, "site ") || (u[0] == 's' && u[1] == 'i' && u[2] == 't' && u[3] == 'e' &&
                                        (u[4] == '/' || u[4] == ' '))) {
            const char *s = "p2p://";
            while (*s) full[n++] = *s++;
            if (startswith(u, "site ")) u += 5;
            else if (startswith(u, "site/")) u += 5;
            while (*u == ' ') u++;
            while (*u && n < 190) full[n++] = *u++;
            full[n] = 0;
            u = full;
        } else u = url;
        if (site_fetch(u, body, PG_N, &got) || !got) {
            eko("clank no p2p page");
            return -1;
        }
    } else if (fetch_url(url, body, PG_N, &got)) {
        eko("clank no page");
        return -1;
    }
    title[0] = 0;
    if (!p2p) grab_tag(body, got, &at, "<title>", "</title>", title, 78);
    else {
        /* use last path segment as title */
        int i = 0, last = 0;
        while (url[i]) {
            if (url[i] == '/') last = i + 1;
            i++;
        }
        i = 0;
        while (url[last] && url[last] != '/' && i < 78) title[i++] = url[last++];
        title[i] = 0;
        if (!title[0]) {
            title[0] = 'p';
            title[1] = '2';
            title[2] = 'p';
            title[3] = 0;
        }
    }
    prints("clank ");
    eko(title[0] ? title : "page");
    page_n = got;
    page_top = 0;
    show_page(url, body, got, query);
    return 0;
}

/* Non-interactive web search for ruby (prints hits, no full UI). */
int clank_search(const char *query) {
    char url[200];
    u8 *body = (u8 *)N_PG;
    u32 got = 0, i, line = 0, col = 0;
    int k = 0, shown = 0;
    const char *pre = "https://www.google.com/search?q=";
    if (!query || !query[0]) {
        eko("search query");
        return -1;
    }
    if (!link_up) {
        if (link_cmd("on")) {
            eko("link down");
            return -1;
        }
    }
    while (pre[k] && k < 160) {
        url[k] = pre[k];
        k++;
    }
    for (i = 0; query[i] && k < 190; i++) {
        char ch = query[i];
        if (ch == ' ') ch = '+';
        url[k++] = ch;
    }
    url[k] = 0;
    eko("net search");
    if (fetch_url(url, body, PG_N, &got)) {
        eko("net no page");
        return -1;
    }
    /* Print a plain-text skim of the page (tags stripped). */
    for (i = 0; i < got && shown < 16; i++) {
        u8 ch = body[i];
        if (ch == '<') {
            while (i < got && body[i] != '>') i++;
            continue;
        }
        if (ch == '\r') continue;
        if (ch == '\n' || col >= 70) {
            if (col > 0) {
                putc('\n');
                shown++;
                line++;
                col = 0;
            }
            continue;
        }
        if (ch < 32 || ch > 126) ch = ' ';
        if (ch == ' ' && col == 0) continue;
        putc((char)ch);
        col++;
    }
    if (col) putc('\n');
    if (!shown) eko("net no text");
    return 0;
}

void download_cmd(const char *rest);

int clank_cmd(const char *rest) {
    char url[200], query[48];
    int qn = 0, i, p2p = 0;
    const char *p = rest ? rest : "";
    while (*p == ' ') p++;
    if (!*p) {
        eko("clank www.google.com");
        eko("clank download|save|get URL [to DIR] [as NAME]");
        eko("clank p2p://user/page   pool://pool/user/page");
        eko("clank site user   clank alice   (lazy)");
        eko("clank search query   poolnet site engine");
        return -1;
    }
    /* Easy file save: clank download|save|get|dl|fetch URL [to DIR] [as NAME]
     * Default directory is the one you are in; `to DIR` overrides. */
    if (startswith(p, "download ") || startswith(p, "save ") || startswith(p, "get ") ||
        startswith(p, "dl ") || startswith(p, "fetch ") || streq(p, "download") ||
        streq(p, "save") || streq(p, "get") || streq(p, "dl") || streq(p, "fetch")) {
        while (*p && *p != ' ') p++;
        while (*p == ' ') p++;
        download_cmd(p);
        return 0;
    }
    /* Poolnet search engine (all public pools by default) */
    if (startswith(p, "search ") || startswith(p, "find ")) {
        while (*p && *p != ' ') p++;
        while (*p == ' ') p++;
        if (!*p) {
            eko("clank search query");
            return -1;
        }
        return site_search(p) ? -1 : 0;
    }
    /* site shortcut → p2p:// */
    if (startswith(p, "site ") || startswith(p, "site/")) {
        const char *s = "p2p://";
        i = 0;
        while (*s) url[i++] = *s++;
        if (startswith(p, "site ")) p += 5;
        else p += 5;
        while (*p == ' ') p++;
        while (*p && i < 190) url[i++] = *p++;
        url[i] = 0;
        p2p = 1;
    } else {
        i = 0;
        while (*p && i < 190) url[i++] = *p++;
        url[i] = 0;
        /* strip trailing spaces */
        while (i > 0 && url[i - 1] == ' ') url[--i] = 0;
        if (startswith(url, "p2p://") || startswith(url, "pool://") || startswith(url, "site://"))
            p2p = 1;
        else if (!startswith(url, "http://") && !startswith(url, "https://") &&
                 !(url[0] >= '0' && url[0] <= '9')) {
            /* Lazy typing: bare name or pool/site → p2p resolve */
            char lazy[200];
            int n = 0;
            const char *s = "p2p://";
            while (*s) lazy[n++] = *s++;
            s = url;
            while (*s && n < 190) lazy[n++] = *s++;
            lazy[n] = 0;
            i = 0;
            while (lazy[i]) {
                url[i] = lazy[i];
                i++;
            }
            url[i] = 0;
            p2p = 1;
        }
    }
    if (!p2p && !link_up) {
        if (link_cmd("on")) {
            eko("link down");
            return -1;
        }
    }
    query[0] = 0;
    if (clank_once(url, query)) return -1;
    for (;;) {
        int c = os_wait(40);
        int google = 0;
        if (!c) continue;
        for (i = 0; url[i]; i++) {
            char ch = url[i];
            if (ch >= 'A' && ch <= 'Z') ch = (char)(ch - 'A' + 'a');
            if (ch == 'g' && url[i + 1] == 'o') google = 1;
        }
        if (c == 27 || c == 26 || c == 'q' || c == 3) break;
        if (c == 0x100) {
            if (page_top > 0) page_top--;
            show_page(url, (u8 *)N_PG, page_n, query);
            continue;
        }
        if (c == 0x101) {
            if (page_top + 1 < page_rows) page_top++;
            show_page(url, (u8 *)N_PG, page_n, query);
            continue;
        }
        if (!google) continue;
        if (c == '\b' || c == 8) {
            if (qn) query[--qn] = 0;
        } else if (c == '\n' || c == '\r') {
            int k = 0;
            const char *pre = "https://www.google.com/search?q=";
            os_redraw();
            while (pre[k] && k < 180) {
                url[k] = pre[k];
                k++;
            }
            for (i = 0; query[i] && k < 190; i++) {
                char ch = query[i];
                if (ch == ' ') ch = '+';
                url[k++] = ch;
            }
            url[k] = 0;
            if (clank_once(url, query)) return -1;
            continue;
        } else if (c >= 32 && c < 127 && qn < 40) {
            query[qn++] = (char)c;
            query[qn] = 0;
        } else continue;
        show_page(url, (u8 *)N_PG, page_n, query);
    }
    os_redraw();
    eko("clank stop");
    return 0;
}

static void say_usb(void) {
    u8 bus, slot, fun;
    int usb = 0, eth = 0, uhci = 0, ohci = 0, ehci = 0, xhci = 0;
    for (bus = 0; bus < 32; bus++) {
        for (slot = 0; slot < 32; slot++) {
            for (fun = 0; fun < 8; fun++) {
                u32 id = pci_r(bus, slot, fun, 0);
                u32 cls, prog;
                if ((id & 0xffff) == 0xffff) continue;
                cls = pci_r(bus, slot, fun, 8);
                if (((cls >> 24) & 255) == 0x02) eth = 1;
                if (((cls >> 24) & 255) != 0x0c || ((cls >> 16) & 255) != 0x03) continue;
                usb = 1;
                prog = (cls >> 8) & 255;
                if (prog == 0x00) uhci = 1;
                else if (prog == 0x10) ohci = 1;
                else if (prog == 0x20) ehci = 1;
                else if (prog == 0x30) xhci = 1;
            }
        }
    }
    if (usb) eko("usb controller");
    else eko("usb none");
    if (uhci) eko("usb uhci");
    if (ohci) eko("usb ohci");
    if (ehci) eko("usb ehci");
    if (xhci) eko("usb xhci");
    if (eth) eko("ethernet is the internet");
    eko("phone protocol stays in the phone app");
}

int link_cmd(const char *rest) {
    const char *p = rest ? rest : "";
    while (*p == ' ') p++;
    if (!p[0]) {
        if (!link_up) {
            eko("link down");
            return -1;
        }
        say_ip("link", my_ip);
        say_ip("gate", gw_ip);
        eko("phone app stays on the phone");
        return 0;
    }
    if (p[0] == 'o' && p[1] == 'f') {
        nic_close();
        eko("link off");
        return 0;
    }
    if (p[0] == 'u') {
        say_usb();
        return 0;
    }
    if (p[0] == 't') {
        u8 *f = (u8 *)N_FR;
        u8 pay[16];
        u32 ln;
        int i;
        if (!link_up) {
            eko("link down");
            return -1;
        }
        if (arp_resolve(gw_ip)) {
            eko("link no ping");
            return -1;
        }
        mem_set(pay, 0, 16);
        pay[0] = 8;
        wr16(pay + 4, 0x1234);
        for (i = 0; i < 3; i++) {
            int wr;
            wr16(pay + 6, (u16)i);
            wr16(pay + 2, 0);
            wr16(pay + 2, fold(sum16(pay, 16, 0)));
            ip_tx(gw_ip, 1, pay, 16, gw_mac);
            wr = wait_rx(f, 1600, &ln, 300);
            if (wr == -2) return -1;
            if (wr == 1 && ln > 34 && f[23] == 1 && f[34] == 0) {
                eko("link ping");
                return 0;
            }
        }
        eko("link no ping");
        return -1;
    }
    if (nic_open()) {
        eko("link no ethernet");
        return -1;
    }
    eko("link ethernet");
    if (dhcp_go()) {
        my_ip = (10u << 24) | (2u << 8) | 15u;
        gw_ip = (10u << 24) | (2u << 8) | 2u;
        dns_ip = (10u << 24) | (2u << 8) | 3u;
        eko("link slirp");
    }
    link_up = 1;
    if (!arp_resolve(gw_ip)) {
        /* gateway mac is kept */
    }
    say_ip("link", my_ip);
    return 0;
}

/* ── InfinitMail / general UDP helpers ── */
int net_up(void) { return link_up && my_ip; }
u32 net_ip(void) { return my_ip; }
int net_udp_bcast(u16 sport, u16 dport, const u8 *pay, u32 plen) {
    u8 bcast[6];
    int i;
    if (!link_up || !my_ip) return -1;
    for (i = 0; i < 6; i++) bcast[i] = 0xff;
    return udp_tx(0xffffffffu, sport, dport, pay, plen, bcast);
}
int net_udp_send(u32 dip, u16 sport, u16 dport, const u8 *pay, u32 plen) {
    u8 mac[6];
    int i;
    u32 tip = dip;
    if (!link_up || !my_ip || !dip) return -1;
    if (gw_ip && ((dip & 0xffffff00u) != (my_ip & 0xffffff00u))) tip = gw_ip;
    if (arp_resolve(tip)) return -1;
    for (i = 0; i < 6; i++) mac[i] = gw_mac[i];
    return udp_tx(dip, sport, dport, pay, plen, mac);
}
/* Non-blocking: pull one UDP datagram destined to dport. Returns 1 if got. */
int net_udp_recv(u16 dport, u8 *pay, u32 cap, u32 *got, u32 *sip) {
    u8 *f = (u8 *)N_FR;
    u32 n = 0;
    u16 frag, tot, ihl, ulen, dp;
    u8 *ip, *u;
    if (got) *got = 0;
    if (sip) *sip = 0;
    if (!link_up || !nic_rx(f, 1600, &n)) return 0;
    note_arp(f, n);
    if (n < 34 || rd16(f + 12) != 0x0800) return 0;
    ip = f + 14;
    if ((ip[0] >> 4) != 4) return 0;
    ihl = (u16)((ip[0] & 15) * 4);
    if (ihl < 20 || n < 14u + ihl + 8u) return 0;
    if (ip[9] != 17) return 0;
    frag = rd16(ip + 6);
    if (frag & 0x1fffu) return 0;
    tot = rd16(ip + 2);
    if (tot < ihl + 8) return 0;
    u = ip + ihl;
    dp = rd16(u + 2);
    if (dp != dport) return 0;
    ulen = rd16(u + 4);
    if (ulen < 8) return 0;
    ulen -= 8;
    if (ulen > cap) ulen = (u16)cap;
    if (14u + ihl + 8u + ulen > n) {
        if (n > 14u + ihl + 8u) ulen = (u16)(n - 14u - ihl - 8u);
        else return 0;
    }
    if (pay && ulen) mem_copy(pay, u + 8, ulen);
    if (got) *got = ulen;
    if (sip) *sip = rd32(ip + 12);
    return 1;
}
