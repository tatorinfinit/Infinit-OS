/* InfinitMail — email + chat + contacts + LAN presence for infinit OS.
   Domains: infinit | eko | mail | ekomail | infinitmail.net
   Local mailboxes under users/<user>/mail/. P2P UDP port 7421.
   Optional rendezvous: introduces peers and may forward opaque blobs only —
   it never parses chat/mail bodies. Messages prefer direct P2P.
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
int ifs_mkdir(const char *path);
int ifs_put(const char *path, const char *text);
int ifs_read(const char *path, u8 *dst, u32 cap, u32 *got);
int ifs_stat(const char *path, u32 *n);
int ifs_del(const char *path);
void ifs_list(const char *path);
int ifs_open(const char *path);
int ifs_save(const char *path, const u8 *data, u32 n);
int net_up(void);
u32 net_ip(void);
int net_udp_bcast(u16 sport, u16 dport, const u8 *pay, u32 plen);
int net_udp_send(u32 dip, u16 sport, u16 dport, const u8 *pay, u32 plen);
int net_udp_recv(u16 dport, u8 *pay, u32 cap, u32 *got, u32 *sip);
const char *os_user(void);
int os_input(const char *prompt, char *buf, int max);
void os_cell(int x, int y, int ch, int attr);
void os_fill(void);
void os_redraw(void);
int os_key(void);
int os_wait(unsigned ms);

#define MAIL_PORT 7421
#define MAIL_MAGIC "IM01"
#define PEER_MAX 32
#define PEER_TTL 30

static int mail_on;
static int mail_rv_host;   /* this machine is a rendezvous */
static u32 mail_rv_ip;     /* remote rendezvous to use (0 = LAN broadcast only) */
static int mail_seal;      /* default 1: seal until receiver opens */
static int mail_mirror;    /* mirror rendezvous directory locally */
static char mail_local[32];
static char mail_domain[32];
static char mail_nick[48];
static char mail_addr[80];
static char mail_dl[120];  /* default download folder */
static unsigned mail_tick;
#define SHARE_MAX 256

struct peer {
    char addr[80];
    char nick[48];
    u32 ip;
    unsigned seen;
};
static struct peer peers[PEER_MAX];
static int npeers;
static u32 rv_peers[16]; /* other rendezvous IPs for masterless converge */
static int n_rv_peers;

static int streq(const char *a, const char *b) {
    if (!a || !b) return 0;
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}
static int startswith(const char *s, const char *p) {
    if (!s || !p) return 0;
    while (*p) {
        if (*s++ != *p++) return 0;
    }
    return 1;
}
static void copy_z(char *d, int cap, const char *s) {
    int i = 0;
    if (cap < 1) return;
    if (!s) s = "";
    while (s[i] && i + 1 < cap) {
        d[i] = s[i];
        i++;
    }
    d[i] = 0;
}
static int good_id(const char *s) {
    int i = 0;
    if (!s || !s[0]) return 0;
    if (!((s[0] >= 'a' && s[0] <= 'z') || (s[0] >= 'A' && s[0] <= 'Z') || s[0] == '_'))
        return 0;
    for (i = 1; s[i]; i++) {
        char c = s[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
              c == '_' || c == '.' || c == '-'))
            return 0;
        if (i > 30) return 0;
    }
    return 1;
}
static int domain_ok(const char *d) {
    return streq(d, "infinit") || streq(d, "eko") || streq(d, "mail") || streq(d, "ekomail") ||
           streq(d, "infinitmail.net");
}
static void itoa_u(u32 v, char *b) {
    char t[12];
    int i = 0, j = 0;
    if (!v) {
        b[0] = '0';
        b[1] = 0;
        return;
    }
    while (v && i < 11) {
        t[i++] = (char)('0' + v % 10);
        v /= 10;
    }
    while (i) b[j++] = t[--i];
    b[j] = 0;
}
static void ip_dots(u32 ip, char *o) {
    char p[4];
    int n = 0, k;
    for (k = 0; k < 4; k++) {
        u32 v = (ip >> (24 - 8 * k)) & 255;
        int i = 0;
        if (k) o[n++] = '.';
        if (!v) o[n++] = '0';
        else {
            while (v && i < 3) {
                p[i++] = (char)('0' + v % 10);
                v /= 10;
            }
            while (i) o[n++] = p[--i];
        }
    }
    o[n] = 0;
}
static u32 parse_ip(const char *s) {
    u32 a = 0, b = 0, c = 0, d = 0, cur = 0, part = 0;
    if (!s) return 0;
    while (*s) {
        if (*s >= '0' && *s <= '9') {
            cur = cur * 10 + (u32)(*s - '0');
            if (cur > 255) return 0;
        } else if (*s == '.') {
            if (part == 0) a = cur;
            else if (part == 1) b = cur;
            else if (part == 2) c = cur;
            else return 0;
            part++;
            cur = 0;
        } else break;
        s++;
    }
    if (part != 3) return 0;
    d = cur;
    return (a << 24) | (b << 16) | (c << 8) | d;
}
static void mail_home(char *o, int cap, const char *leaf) {
    const char *u = os_user();
    int n = 0;
    const char *s = "users/";
    while (*s && n + 1 < cap) o[n++] = *s++;
    if (!u || !u[0]) u = "root";
    while (*u && n + 1 < cap) o[n++] = *u++;
    s = "/mail";
    while (*s && n + 1 < cap) o[n++] = *s++;
    if (leaf && leaf[0]) {
        if (n + 1 < cap) o[n++] = '/';
        while (*leaf && n + 1 < cap) o[n++] = *leaf++;
    }
    o[n] = 0;
}
static int mail_domain_ok_set(const char *d) {
    if (!domain_ok(d)) return 0;
    copy_z(mail_domain, 32, d);
    return 1;
}
static void mail_rebuild_addr(void) {
    int n = 0;
    const char *s = mail_local[0] ? mail_local : "anon";
    while (*s && n < 40) mail_addr[n++] = *s++;
    mail_addr[n++] = '@';
    s = mail_domain[0] ? mail_domain : "infinit";
    while (*s && n < 78) mail_addr[n++] = *s++;
    mail_addr[n] = 0;
}
static void mail_dl_default(void) {
    if (mail_dl[0]) return;
    mail_home(mail_dl, 120, "download");
}
static void mail_ensure_dirs(void) {
    char p[120];
    mail_home(p, 120, 0);
    ifs_mkdir(p);
    mail_home(p, 120, "inbox");
    ifs_mkdir(p);
    mail_home(p, 120, "sent");
    ifs_mkdir(p);
    mail_dl_default();
    ifs_mkdir(mail_dl);
}
static void mail_basename(const char *path, char *out, int cap) {
    int i = 0, last = 0;
    if (!path) path = "";
    while (path[i]) {
        if (path[i] == '/') last = i + 1;
        i++;
    }
    copy_z(out, cap, path + last);
    if (!out[0]) copy_z(out, cap, "file");
}
static void mail_safe_name(const char *title, char *out, int cap) {
    int i = 0, j = 0;
    if (!title) title = "mail";
    while (title[i] && j + 1 < cap) {
        char c = title[i++];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
            c == '_' || c == '-' || c == '.')
            out[j++] = c;
        else if (c == ' ' && j && out[j - 1] != '_') out[j++] = '_';
    }
    if (!j) {
        out[0] = 'm';
        out[1] = 'a';
        out[2] = 'i';
        out[3] = 'l';
        j = 4;
    }
    out[j] = 0;
}
static int mail_join_dl(char *out, int cap, const char *name) {
    int n = 0;
    mail_dl_default();
    while (mail_dl[n] && n + 1 < cap) {
        out[n] = mail_dl[n];
        n++;
    }
    if (n && out[n - 1] != '/' && n + 1 < cap) out[n++] = '/';
    while (name && *name && n + 1 < cap) out[n++] = *name++;
    out[n] = 0;
    return n;
}
static void mail_save_profile(void) {
    char path[120], body[200];
    int n = 0;
    const char *s;
    mail_ensure_dirs();
    mail_rebuild_addr();
    s = "local ";
    while (*s) body[n++] = *s++;
    s = mail_local;
    while (*s) body[n++] = *s++;
    body[n++] = '\n';
    s = "domain ";
    while (*s) body[n++] = *s++;
    s = mail_domain;
    while (*s) body[n++] = *s++;
    body[n++] = '\n';
    s = "nick ";
    while (*s) body[n++] = *s++;
    s = mail_nick[0] ? mail_nick : mail_local;
    while (*s) body[n++] = *s++;
    body[n++] = '\n';
    mail_dl_default();
    s = "download ";
    while (*s) body[n++] = *s++;
    s = mail_dl;
    while (*s && n < 190) body[n++] = *s++;
    body[n++] = '\n';
    body[n] = 0;
    mail_home(path, 120, "profile");
    ifs_put(path, body);
}
static void mail_load_profile(void) {
    char path[120];
    u8 b[256];
    u32 got = 0;
    int at = 0;
    mail_local[0] = 0;
    copy_z(mail_domain, 32, "infinit");
    mail_nick[0] = 0;
    mail_home(path, 120, "profile");
    if (ifs_read(path, b, 255, &got)) {
        const char *u = os_user();
        if (u && u[0]) copy_z(mail_local, 32, u);
        else copy_z(mail_local, 32, "anon");
        copy_z(mail_nick, 48, mail_local);
        mail_rebuild_addr();
        return;
    }
    while (at < (int)got) {
        char line[96], key[16], val[64];
        int k = 0, i = 0;
        while (at < (int)got && b[at] != '\n' && k < 95) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        key[0] = val[0] = 0;
        while (line[i] && line[i] != ' ' && i < 15) {
            key[i] = line[i];
            i++;
        }
        key[i] = 0;
        while (line[i] == ' ') i++;
        k = 0;
        while (line[i] && k < 63) val[k++] = line[i++];
        val[k] = 0;
        if (streq(key, "local") && val[0]) copy_z(mail_local, 32, val);
        else if (streq(key, "domain") && domain_ok(val)) copy_z(mail_domain, 32, val);
        else if (streq(key, "nick") && val[0]) copy_z(mail_nick, 48, val);
        else if (streq(key, "download") && val[0]) copy_z(mail_dl, 120, val);
    }
    if (!mail_local[0]) {
        const char *u = os_user();
        copy_z(mail_local, 32, u && u[0] ? u : "anon");
    }
    if (!mail_nick[0]) copy_z(mail_nick, 48, mail_local);
    mail_dl_default();
    mail_rebuild_addr();
}
static int field_get(const char *msg, const char *key, char *out, int cap) {
    const char *p = msg;
    int kn;
    if (!msg || !key || cap < 1) return 0;
    out[0] = 0;
    kn = 0;
    while (key[kn]) kn++;
    while (*p) {
        if (startswith(p, key) && p[kn] == '=') {
            int i = 0;
            p += kn + 1;
            while (*p && *p != '\n' && i + 1 < cap) out[i++] = *p++;
            out[i] = 0;
            return 1;
        }
        while (*p && *p != '\n') p++;
        if (*p == '\n') p++;
    }
    return 0;
}
static void seal_key(const char *from, const char *to, u8 *key, int klen) {
    int i, n = 0;
    for (i = 0; i < klen; i++) key[i] = (u8)(0x5a ^ (i * 17));
    if (from)
        while (*from) {
            key[n % klen] ^= (u8)*from++;
            n++;
        }
    n = 3;
    if (to)
        while (*to) {
            key[n % klen] ^= (u8)*to++;
            n++;
        }
}
static void seal_xor(u8 *buf, int n, const char *from, const char *to) {
    u8 key[16];
    int i;
    seal_key(from, to, key, 16);
    for (i = 0; i < n; i++) buf[i] ^= key[i & 15];
}
static int to_hex(const u8 *in, int n, char *out, int cap) {
    static const char *hx = "0123456789abcdef";
    int i, o = 0;
    for (i = 0; i < n && o + 2 < cap; i++) {
        out[o++] = hx[(in[i] >> 4) & 15];
        out[o++] = hx[in[i] & 15];
    }
    out[o] = 0;
    return o;
}
static int from_hex(const char *in, u8 *out, int cap) {
    int n = 0;
    if (!in) return 0;
    while (in[0] && in[1] && n < cap) {
        int a, b;
        char c0 = in[0], c1 = in[1];
        a = (c0 >= '0' && c0 <= '9') ? c0 - '0' : (c0 >= 'a' && c0 <= 'f') ? c0 - 'a' + 10
                                            : (c0 >= 'A' && c0 <= 'F')   ? c0 - 'A' + 10
                                                                        : -1;
        b = (c1 >= '0' && c1 <= '9') ? c1 - '0' : (c1 >= 'a' && c1 <= 'f') ? c1 - 'a' + 10
                                            : (c1 >= 'A' && c1 <= 'F')   ? c1 - 'A' + 10
                                                                        : -1;
        if (a < 0 || b < 0) break;
        out[n++] = (u8)((a << 4) | b);
        in += 2;
    }
    return n;
}
static void peer_touch(const char *addr, const char *nick, u32 ip) {
    int i, free_i = -1;
    if (!addr || !addr[0]) return;
    for (i = 0; i < PEER_MAX; i++) {
        if (!peers[i].addr[0]) {
            if (free_i < 0) free_i = i;
            continue;
        }
        if (streq(peers[i].addr, addr) || (ip && peers[i].ip == ip)) {
            if (nick && nick[0]) copy_z(peers[i].nick, 48, nick);
            if (ip) peers[i].ip = ip;
            peers[i].seen = mail_tick;
            return;
        }
    }
    if (free_i < 0) free_i = 0;
    copy_z(peers[free_i].addr, 80, addr);
    copy_z(peers[free_i].nick, 48, nick && nick[0] ? nick : addr);
    peers[free_i].ip = ip;
    peers[free_i].seen = mail_tick;
    if (free_i >= npeers) npeers = free_i + 1;
}
static void rv_peer_add(u32 ip) {
    int i;
    if (!ip) return;
    for (i = 0; i < n_rv_peers; i++)
        if (rv_peers[i] == ip) return;
    if (n_rv_peers < 16) rv_peers[n_rv_peers++] = ip;
}
static void mail_mirror_write(void) {
    char path[120], body[900];
    int n = 0, i;
    const char *s;
    if (!mail_mirror) return;
    mail_home(path, 120, "mirror");
    ifs_mkdir(path);
    mail_home(path, 120, "mirror/peers");
    for (i = 0; i < PEER_MAX && n < 850; i++) {
        char ipb[24];
        if (!peers[i].addr[0] || !peers[i].ip) continue;
        s = peers[i].addr;
        while (*s && n < 850) body[n++] = *s++;
        body[n++] = '|';
        s = peers[i].nick[0] ? peers[i].nick : "-";
        while (*s && n < 850) body[n++] = *s++;
        body[n++] = '|';
        ip_dots(peers[i].ip, ipb);
        s = ipb;
        while (*s && n < 850) body[n++] = *s++;
        body[n++] = '\n';
    }
    body[n] = 0;
    ifs_put(path, body);
}
static void mail_merge_entry(const char *entry) {
    /* addr|nick|ip */
    char addr[80], nick[48], ips[24];
    int i = 0, j = 0;
    u32 tip;
    if (!entry) return;
    addr[0] = nick[0] = ips[0] = 0;
    while (entry[i] && entry[i] != '|' && j < 79) addr[j++] = entry[i++];
    addr[j] = 0;
    if (entry[i] == '|') i++;
    j = 0;
    while (entry[i] && entry[i] != '|' && j < 47) nick[j++] = entry[i++];
    nick[j] = 0;
    if (entry[i] == '|') i++;
    j = 0;
    while (entry[i] && entry[i] != '\n' && j < 23) ips[j++] = entry[i++];
    ips[j] = 0;
    tip = parse_ip(ips);
    if (addr[0] && tip) {
        peer_touch(addr, nick, tip);
        mail_mirror_write();
    }
}
static void mail_gossip_send(u32 dip) {
    char out[700];
    int m = 0, i, nent = 0;
    const char *s;
    if (!net_up()) return;
    s = "IM01S\nfrom=";
    while (*s) out[m++] = *s++;
    s = mail_addr[0] ? mail_addr : "rv@infinit";
    while (*s) out[m++] = *s++;
    out[m++] = '\n';
    for (i = 0; i < PEER_MAX && m < 650 && nent < 12; i++) {
        char ipb[24];
        if (!peers[i].addr[0] || !peers[i].ip) continue;
        if (mail_tick > peers[i].seen + PEER_TTL * 8) continue;
        s = "entry=";
        while (*s) out[m++] = *s++;
        s = peers[i].addr;
        while (*s && m < 650) out[m++] = *s++;
        out[m++] = '|';
        s = peers[i].nick[0] ? peers[i].nick : "-";
        while (*s && m < 650) out[m++] = *s++;
        out[m++] = '|';
        ip_dots(peers[i].ip, ipb);
        s = ipb;
        while (*s && m < 650) out[m++] = *s++;
        out[m++] = '\n';
        nent++;
    }
    out[m] = 0;
    if (nent == 0) return;
    if (dip) net_udp_send(dip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
    else net_udp_bcast(MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
}
static void mail_seal_payload(char *plain, int plen, const char *from, const char *to, char *hex, int hcap) {
    u8 tmp[400];
    int n = plen;
    if (n > 390) n = 390;
    mem_copy(tmp, plain, (u64)n);
    seal_xor(tmp, n, from, to);
    to_hex(tmp, n, hex, hcap);
}
static int mail_unseal_hex(const char *hex, const char *from, const char *to, char *out, int cap) {
    u8 tmp[400];
    int n = from_hex(hex, tmp, 399);
    if (n <= 0 || n >= cap) return 0;
    seal_xor(tmp, n, from, to);
    if (n >= cap) n = cap - 1;
    mem_copy(out, tmp, (u64)n);
    out[n] = 0;
    return n;
}
static u32 peer_ip(const char *addr) {
    int i;
    char path[120], line[120];
    u8 b[512];
    u32 got = 0, at = 0;
    for (i = 0; i < PEER_MAX; i++)
        if (peers[i].addr[0] && streq(peers[i].addr, addr) && peers[i].ip) return peers[i].ip;
    mail_home(path, 120, "contacts");
    if (!ifs_read(path, b, 511, &got)) {
        while (at < got) {
            int k = 0;
            char a[80], nick[48], ips[24];
            while (at < got && b[at] != '\n' && k < 119) line[k++] = (char)b[at++];
            if (at < got && b[at] == '\n') at++;
            line[k] = 0;
            a[0] = nick[0] = ips[0] = 0;
            {
                int i2 = 0, j = 0;
                while (line[i2] && line[i2] != ' ' && j < 79) a[j++] = line[i2++];
                a[j] = 0;
                while (line[i2] == ' ') i2++;
                j = 0;
                while (line[i2] && line[i2] != ' ' && j < 47) nick[j++] = line[i2++];
                nick[j] = 0;
                while (line[i2] == ' ') i2++;
                j = 0;
                while (line[i2] && line[i2] != ' ' && j < 23) ips[j++] = line[i2++];
                ips[j] = 0;
            }
            if (streq(a, addr) && ips[0]) return parse_ip(ips);
        }
    }
    return 0;
}
static void mail_deliver_local(const char *to, const char *from, const char *subj, const char *body) {
    char user[32], inbox[120], path[140], file[220], num[12];
    const char *s;
    int j = 0, m, seq;
    u32 dummy;
    if (!to || !to[0]) return;
    while (to[j] && to[j] != '@' && j < 31) {
        user[j] = to[j];
        j++;
    }
    user[j] = 0;
    if (!user[0]) return;
    /* users/<user>/mail/inbox */
    copy_z(inbox, 120, "users/");
    m = 6;
    s = user;
    while (*s && m < 40) inbox[m++] = *s++;
    inbox[m] = 0;
    ifs_mkdir(inbox);
    s = "/mail";
    while (*s && m < 50) inbox[m++] = *s++;
    inbox[m] = 0;
    ifs_mkdir(inbox);
    s = "/inbox";
    while (*s && m < 60) inbox[m++] = *s++;
    inbox[m] = 0;
    ifs_mkdir(inbox);
    for (seq = 1; seq < 1000; seq++) {
        int k = 0;
        itoa_u((u32)seq, num);
        while (inbox[k]) {
            path[k] = inbox[k];
            k++;
        }
        path[k++] = '/';
        s = num;
        while (*s) path[k++] = *s++;
        s = ".msg";
        while (*s) path[k++] = *s++;
        path[k] = 0;
        if (ifs_stat(path, &dummy)) break;
    }
    m = 0;
    s = "from ";
    while (*s) file[m++] = *s++;
    s = from ? from : "?";
    while (*s && m < 80) file[m++] = *s++;
    file[m++] = '\n';
    if (mail_seal) {
        char plain[200], hex[420];
        int pn = 0;
        s = "subj ";
        while (*s) plain[pn++] = *s++;
        s = subj && subj[0] ? subj : "(chat)";
        while (*s && pn < 80) plain[pn++] = *s++;
        plain[pn++] = '\n';
        s = "body ";
        while (*s) plain[pn++] = *s++;
        s = body ? body : "";
        while (*s && pn < 190) plain[pn++] = *s++;
        plain[pn] = 0;
        mail_seal_payload(plain, pn, from ? from : "?", to, hex, 420);
        s = "sealed 1\n";
        while (*s) file[m++] = *s++;
        s = "data ";
        while (*s) file[m++] = *s++;
        s = hex;
        while (*s && m < 210) file[m++] = *s++;
        file[m++] = '\n';
    } else {
        s = "subj ";
        while (*s) file[m++] = *s++;
        s = subj && subj[0] ? subj : "(chat)";
        while (*s && m < 150) file[m++] = *s++;
        file[m++] = '\n';
        s = "body ";
        while (*s) file[m++] = *s++;
        s = body ? body : "";
        while (*s && m < 210) file[m++] = *s++;
        file[m++] = '\n';
    }
    file[m] = 0;
    ifs_put(path, file);
}
static void mail_append_presence(char *out, int *m, int cap) {
    char ipb[24];
    const char *s;
    s = "from=";
    while (*s && *m + 1 < cap) out[(*m)++] = *s++;
    s = mail_addr;
    while (*s && *m + 1 < cap) out[(*m)++] = *s++;
    s = "\nnick=";
    while (*s && *m + 1 < cap) out[(*m)++] = *s++;
    s = mail_nick[0] ? mail_nick : mail_local;
    while (*s && *m + 1 < cap) out[(*m)++] = *s++;
    s = "\nip=";
    while (*s && *m + 1 < cap) out[(*m)++] = *s++;
    ip_dots(net_ip(), ipb);
    s = ipb;
    while (*s && *m + 1 < cap) out[(*m)++] = *s++;
    if (*m + 1 < cap) out[(*m)++] = '\n';
}
static void mail_send_presence_to(u32 dip, char kind) {
    char out[240];
    int m = 0;
    out[m++] = 'I';
    out[m++] = 'M';
    out[m++] = '0';
    out[m++] = '1';
    out[m++] = kind;
    out[m++] = '\n';
    mail_append_presence(out, &m, 240);
    out[m] = 0;
    if (!dip) net_udp_bcast(MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
    else net_udp_send(dip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
}
/* Rendezvous may only forward opaque blobs — never parse text/subj/body. */
static void mail_rv_forward_opaque(const char *to, const char *blob, u32 blen, const char *from) {
    u32 tip;
    char out[620];
    int m = 0;
    const char *s;
    if (!mail_rv_host || !to || !blob || !blen) return;
    tip = peer_ip(to);
    if (!tip) return;
    s = "IM01Y\nfrom=";
    while (*s) out[m++] = *s++;
    s = from ? from : "?";
    while (*s && m < 100) out[m++] = *s++;
    s = "\nto=";
    while (*s) out[m++] = *s++;
    s = to;
    while (*s && m < 180) out[m++] = *s++;
    s = "\nblob=";
    while (*s) out[m++] = *s++;
    if (m + (int)blen + 2 < 620) {
        mem_copy(out + m, blob, blen);
        m += (int)blen;
    }
    out[m++] = '\n';
    out[m] = 0;
    net_udp_send(tip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
}
static void mail_rv_reply_find(u32 sip, const char *want) {
    char out[280], ipb[24];
    int m = 0, i;
    const char *s;
    u32 tip = 0;
    char nick[48];
    nick[0] = 0;
    if (!want || !want[0] || !sip) return;
    tip = peer_ip(want);
    for (i = 0; i < PEER_MAX; i++) {
        if (peers[i].addr[0] && streq(peers[i].addr, want)) {
            tip = peers[i].ip;
            copy_z(nick, 48, peers[i].nick);
            break;
        }
    }
    if (!tip) return;
    s = "IM01R\nfrom=";
    while (*s) out[m++] = *s++;
    s = want;
    while (*s) out[m++] = *s++;
    s = "\nnick=";
    while (*s) out[m++] = *s++;
    s = nick[0] ? nick : want;
    while (*s) out[m++] = *s++;
    s = "\nip=";
    while (*s) out[m++] = *s++;
    ip_dots(tip, ipb);
    s = ipb;
    while (*s) out[m++] = *s++;
    out[m++] = '\n';
    out[m] = 0;
    net_udp_send(sip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
}
static void mail_rv_roster(u32 sip) {
    int i;
    if (!sip) return;
    for (i = 0; i < PEER_MAX; i++) {
        char out[280], ipb[24];
        int m = 0;
        const char *s;
        if (!peers[i].addr[0] || !peers[i].ip) continue;
        if (mail_tick > peers[i].seen + PEER_TTL * 8) continue;
        s = "IM01R\nfrom=";
        while (*s) out[m++] = *s++;
        s = peers[i].addr;
        while (*s) out[m++] = *s++;
        s = "\nnick=";
        while (*s) out[m++] = *s++;
        s = peers[i].nick[0] ? peers[i].nick : peers[i].addr;
        while (*s) out[m++] = *s++;
        s = "\nip=";
        while (*s) out[m++] = *s++;
        ip_dots(peers[i].ip, ipb);
        s = ipb;
        while (*s) out[m++] = *s++;
        out[m++] = '\n';
        out[m] = 0;
        net_udp_send(sip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
    }
}
static void mail_handle(const u8 *pay, u32 n, u32 sip);
static void mail_take_share(const char *from, const char *kind, const char *path, const char *hex);
static u32 mail_resolve(const char *addr) {
    char out[160];
    int m = 0, wait;
    u32 ip;
    const char *s;
    ip = peer_ip(addr);
    if (ip) return ip;
    if (!mail_rv_ip || !net_up()) return 0;
    /* Ask rendezvous to introduce — no message content */
    s = "IM01F\nfrom=";
    while (*s) out[m++] = *s++;
    s = mail_addr;
    while (*s) out[m++] = *s++;
    s = "\nwant=";
    while (*s) out[m++] = *s++;
    s = addr;
    while (*s) out[m++] = *s++;
    out[m++] = '\n';
    out[m] = 0;
    net_udp_send(mail_rv_ip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
    for (wait = 0; wait < 40; wait++) {
        u8 buf[600];
        u32 got = 0, sip = 0;
        if (net_udp_recv(MAIL_PORT, buf, 599, &got, &sip) && got) {
            char msg[600], from[80], nick[48], ips[24];
            mem_copy(msg, buf, got);
            msg[got] = 0;
            if (startswith(msg, "IM01R")) {
                field_get(msg, "from", from, 80);
                field_get(msg, "nick", nick, 48);
                field_get(msg, "ip", ips, 24);
                if (from[0] && ips[0]) {
                    u32 tip = parse_ip(ips);
                    peer_touch(from, nick, tip ? tip : sip);
                    if (streq(from, addr) && tip) return tip;
                }
            } else mail_handle(buf, got, sip);
        }
    }
    return peer_ip(addr);
}
static void mail_handle(const u8 *pay, u32 n, u32 sip) {
    char msg[600], from[80], to[80], nick[48], text[200], subj[80], want[80], ips[24];
    if (n < 5 || n >= 600) return;
    mem_copy(msg, pay, n);
    msg[n] = 0;
    if (!startswith(msg, "IM01")) return;
    field_get(msg, "from", from, 80);
    field_get(msg, "nick", nick, 48);
    field_get(msg, "ip", ips, 24);
    if (from[0]) {
        u32 tip = ips[0] ? parse_ip(ips) : sip;
        peer_touch(from, nick, tip ? tip : sip);
    }
    /* Presence / roster — fine for anyone including rendezvous */
    if (msg[4] == 'P' || msg[4] == 'R' || msg[4] == 'J') return;
    if (msg[4] == 'Q' || msg[4] == 'W') {
        if (mail_rv_host) {
            mail_rv_roster(sip);
            return;
        }
        if (!mail_on || !mail_addr[0]) return;
        mail_send_presence_to(sip, 'R');
        return;
    }
    if (msg[4] == 'F') {
        /* find/intro request — rendezvous answers with IP only */
        if (!mail_rv_host) return;
        field_get(msg, "want", want, 80);
        mail_rv_reply_find(sip, want);
        return;
    }
    if (msg[4] == 'X') {
        /* Opaque relay request: rendezvous forwards blob, never reads it */
        char bl[520];
        if (!mail_rv_host) return;
        field_get(msg, "to", to, 80);
        field_get(msg, "blob", bl, 520);
        {
            u32 blen = 0;
            while (bl[blen]) blen++;
            mail_rv_forward_opaque(to, bl, blen, from);
        }
        return;
    }
    if (msg[4] == 'Y') {
        char bl[520];
        u32 blen = 0;
        field_get(msg, "blob", bl, 520);
        while (bl[blen]) blen++;
        if (blen) mail_handle((u8 *)bl, blen, sip);
        return;
    }
    if (msg[4] == 'S') {
        /* Masterless directory converge — merge entries, no master copy */
        const char *p = msg;
        while (*p) {
            if (startswith(p, "entry=")) {
                char ent[120];
                int k = 0;
                p += 6;
                while (*p && *p != '\n' && k < 119) ent[k++] = *p++;
                ent[k] = 0;
                mail_merge_entry(ent);
            }
            while (*p && *p != '\n') p++;
            if (*p == '\n') p++;
        }
        if (sip) rv_peer_add(sip);
        return;
    }
    if (msg[4] == 'G') {
        /* Directory pull request — any RV or mirror may answer */
        if (mail_rv_host || mail_mirror) mail_gossip_send(sip);
        return;
    }
    /* Chat/mail: sealed by default; rendezvous never sees plaintext fields */
    field_get(msg, "to", to, 80);
    if (to[0] && mail_addr[0] && !streq(to, mail_addr)) {
        char loc[32];
        int j = 0;
        while (to[j] && to[j] != '@' && j < 31) {
            loc[j] = to[j];
            j++;
        }
        loc[j] = 0;
        if (!streq(loc, mail_local)) return;
    }
    if (msg[4] == 'C' || msg[4] == 'M') {
        char sealed[8], data[420], plain[220];
        field_get(msg, "sealed", sealed, 8);
        if (sealed[0] == '1' && field_get(msg, "data", data, 420)) {
            if (!mail_unseal_hex(data, from, to[0] ? to : mail_addr, plain, 220)) return;
            if (msg[4] == 'C') {
                char *tp = plain;
                if (startswith(tp, "text=")) tp += 5;
                prints("chat ");
                prints(nick[0] ? nick : from);
                prints(": ");
                eko(tp);
                mail_deliver_local(to[0] ? to : mail_addr, from, "chat", tp);
            } else {
                char sub[80], bod[160], sh[48], sk[12], spath[120], sdata[SHARE_MAX * 2 + 4];
                const char *p = plain;
                sub[0] = bod[0] = sh[0] = sk[0] = spath[0] = sdata[0] = 0;
                while (*p) {
                    char line[200];
                    int k = 0;
                    while (*p && *p != '\n' && k < 199) line[k++] = *p++;
                    line[k] = 0;
                    if (*p == '\n') p++;
                    if (startswith(line, "subj=")) copy_z(sub, 80, line + 5);
                    else if (startswith(line, "body=")) copy_z(bod, 160, line + 5);
                    else if (startswith(line, "share=")) copy_z(sh, 48, line + 6);
                    else if (startswith(line, "sharekind=")) copy_z(sk, 12, line + 10);
                    else if (startswith(line, "sharepath=")) copy_z(spath, 120, line + 10);
                    else if (startswith(line, "sharedata=")) copy_z(sdata, SHARE_MAX * 2 + 2, line + 10);
                }
                mail_deliver_local(to[0] ? to : mail_addr, from, sub[0] ? sub : "mail", bod);
                if (sh[0] || spath[0] || sdata[0])
                    mail_take_share(from, sk, spath[0] ? spath : sh, sdata);
                prints("mail from ");
                eko(from);
                eko("(sealed — mail open N to read)");
            }
            return;
        }
        /* Unsealed (override) path */
        if (msg[4] == 'C') {
            field_get(msg, "text", text, 200);
            prints("chat ");
            prints(nick[0] ? nick : from);
            prints(": ");
            eko(text);
            return;
        }
        field_get(msg, "subj", subj, 80);
        field_get(msg, "body", text, 200);
        mail_deliver_local(to[0] ? to : mail_addr, from, subj, text);
        prints("mail from ");
        eko(from);
        return;
    }
}
static void mail_beacon(void) {
    int i;
    if ((!mail_on && !mail_rv_host && !mail_mirror) || !net_up()) return;
    if (mail_on && mail_addr[0]) {
        mail_send_presence_to(0, 'P');
        if (mail_rv_ip) mail_send_presence_to(mail_rv_ip, 'J');
    }
    /* Masterless converge: gossip peer directory among rendezvous + mirrors */
    if (mail_rv_host || mail_mirror) {
        mail_gossip_send(0);
        for (i = 0; i < n_rv_peers; i++) mail_gossip_send(rv_peers[i]);
        if (mail_rv_ip) {
            char g[80];
            int m = 0;
            const char *s = "IM01G\nfrom=";
            while (*s) g[m++] = *s++;
            s = mail_addr[0] ? mail_addr : "mirror@infinit";
            while (*s) g[m++] = *s++;
            g[m++] = '\n';
            g[m] = 0;
            net_udp_send(mail_rv_ip, MAIL_PORT, MAIL_PORT, (u8 *)g, (u32)m);
            rv_peer_add(mail_rv_ip);
        }
        mail_mirror_write();
    }
}
void mail_poll(void) {
    u8 buf[600];
    u32 got = 0, sip = 0;
    int spins;
    if (!mail_on && !mail_rv_host && !mail_mirror) return;
    mail_tick++;
    if ((mail_tick & 63) == 0) mail_beacon();
    for (spins = 0; spins < 8; spins++) {
        if (!net_udp_recv(MAIL_PORT, buf, 599, &got, &sip)) break;
        if (got) mail_handle(buf, got, sip);
    }
}
static void mail_who(void) {
    int i;
    char q[80];
    int m = 0;
    const char *s = "IM01W\nfrom=";
    mail_poll();
    mail_beacon();
    while (*s) q[m++] = *s++;
    s = mail_addr;
    while (*s) q[m++] = *s++;
    q[m++] = '\n';
    q[m] = 0;
    if (net_up()) {
        if (mail_rv_ip) net_udp_send(mail_rv_ip, MAIL_PORT, MAIL_PORT, (u8 *)q, (u32)m);
        net_udp_bcast(MAIL_PORT, MAIL_PORT, (u8 *)q, (u32)m);
    }
    eko("online");
    prints("me ");
    prints(mail_nick[0] ? mail_nick : mail_local);
    prints(" <");
    prints(mail_addr);
    eko(">");
    if (mail_rv_host) eko("rendezvous host");
    if (mail_rv_ip) {
        char ipb[24];
        prints("rendezvous ");
        ip_dots(mail_rv_ip, ipb);
        eko(ipb);
    }
    for (i = 0; i < PEER_MAX; i++) {
        if (!peers[i].addr[0]) continue;
        if (mail_tick > peers[i].seen + PEER_TTL * 4) continue;
        if (streq(peers[i].addr, mail_addr)) continue;
        prints("  ");
        prints(peers[i].nick[0] ? peers[i].nick : peers[i].addr);
        prints(" <");
        prints(peers[i].addr);
        eko(">");
    }
}
static void mail_relay_opaque(const char *addr, const char *inner, u32 ilen) {
    char out[620];
    int m = 0;
    const char *s;
    if (!mail_rv_ip || !addr || !inner || !ilen) return;
    s = "IM01X\nfrom=";
    while (*s) out[m++] = *s++;
    s = mail_addr;
    while (*s) out[m++] = *s++;
    s = "\nto=";
    while (*s) out[m++] = *s++;
    s = addr;
    while (*s) out[m++] = *s++;
    s = "\nblob=";
    while (*s) out[m++] = *s++;
    if (m + (int)ilen + 2 < 620) {
        mem_copy(out + m, inner, ilen);
        m += (int)ilen;
    }
    out[m++] = '\n';
    out[m] = 0;
    net_udp_send(mail_rv_ip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
}
static void mail_add_contact(const char *addr, const char *nick, const char *ip) {
    char path[120], line[160], body[600];
    u8 old[512];
    u32 got = 0;
    int n = 0;
    const char *s;
    if (!addr || !addr[0]) {
        eko("mail add addr [nick] [ip]");
        return;
    }
    mail_home(path, 120, "contacts");
    if (!ifs_read(path, old, 511, &got)) {
        mem_copy(body, old, got);
        n = (int)got;
    }
    s = addr;
    while (*s && n < 500) body[n++] = *s++;
    body[n++] = ' ';
    s = nick && nick[0] ? nick : addr;
    while (*s && n < 520) body[n++] = *s++;
    if (ip && ip[0]) {
        body[n++] = ' ';
        s = ip;
        while (*s && n < 540) body[n++] = *s++;
        peer_touch(addr, nick, parse_ip(ip));
    }
    body[n++] = '\n';
    body[n] = 0;
    ifs_put(path, body);
    eko("ok");
    (void)line;
}
static void mail_save_share_file(const char *name, const u8 *data, u32 n) {
    char dest[160];
    mail_ensure_dirs();
    mail_join_dl(dest, 160, name && name[0] ? name : "share.bin");
    if (ifs_save(dest, data, n)) eko("share save fail");
    else {
        prints("saved ");
        eko(dest);
    }
}
static void mail_take_share(const char *from, const char *kind, const char *path, const char *hex) {
    char base[48];
    u8 raw[SHARE_MAX];
    int n;
    mail_basename(path && path[0] ? path : "share.bin", base, 48);
    if (hex && hex[0]) {
        n = from_hex(hex, raw, SHARE_MAX);
        if (n > 0) {
            mail_save_share_file(base, raw, (u32)n);
            return;
        }
    }
    if (path && path[0]) {
        u32 got = 0;
        int st = ifs_stat(path, &got);
        if (st == 0 && got && got <= SHARE_MAX) {
            if (!ifs_read(path, raw, SHARE_MAX, &got) && got) {
                mail_save_share_file(base, raw, got);
                return;
            }
        }
        if (st == -2) {
            prints("shared dir ");
            eko(path);
            eko("(path reference — open on this machine)");
            return;
        }
        prints("share from ");
        prints(from ? from : "?");
        prints(": ");
        eko(path);
        eko("put a copy in download if available");
    }
    (void)kind;
}
static void mail_share(const char *addr, const char *spath, const char *note) {
    char out[700], base[48], hex[SHARE_MAX * 2 + 4];
    u8 raw[SHARE_MAX];
    u32 got = 0, ip;
    int m = 0, st, kind_dir = 0;
    const char *s;
    if (!addr || !spath || !spath[0]) {
        eko("mail share addr path [note]");
        return;
    }
    if (!mail_addr[0]) mail_load_profile();
    mail_basename(spath, base, 48);
    st = ifs_stat(spath, &got);
    if (st == -2) kind_dir = 1;
    else if (st != 0) {
        eko("no file");
        return;
    }
    hex[0] = 0;
    if (!kind_dir && got && got <= SHARE_MAX) {
        if (!ifs_read(spath, raw, SHARE_MAX, &got) && got)
            to_hex(raw, (int)got, hex, SHARE_MAX * 2 + 2);
    }
    s = "IM01M\nfrom=";
    while (*s) out[m++] = *s++;
    s = mail_addr;
    while (*s) out[m++] = *s++;
    s = "\nnick=";
    while (*s) out[m++] = *s++;
    s = mail_nick;
    while (*s) out[m++] = *s++;
    s = "\nto=";
    while (*s) out[m++] = *s++;
    s = addr;
    while (*s) out[m++] = *s++;
    {
        char plain[600], phex[620];
        int pn = 0;
        s = "subj=share ";
        while (*s) plain[pn++] = *s++;
        s = base;
        while (*s && pn < 80) plain[pn++] = *s++;
        plain[pn++] = '\n';
        s = "body=";
        while (*s) plain[pn++] = *s++;
        s = note && note[0] ? note : (kind_dir ? "shared directory" : "shared file");
        while (*s && pn < 160) plain[pn++] = *s++;
        plain[pn++] = '\n';
        s = "share=";
        while (*s) plain[pn++] = *s++;
        s = base;
        while (*s && pn < 200) plain[pn++] = *s++;
        plain[pn++] = '\n';
        s = "sharekind=";
        while (*s) plain[pn++] = *s++;
        s = kind_dir ? "dir" : "file";
        while (*s) plain[pn++] = *s++;
        plain[pn++] = '\n';
        s = "sharepath=";
        while (*s) plain[pn++] = *s++;
        s = spath;
        while (*s && pn < 280) plain[pn++] = *s++;
        plain[pn++] = '\n';
        if (hex[0]) {
            s = "sharedata=";
            while (*s) plain[pn++] = *s++;
            s = hex;
            while (*s && pn < 580) plain[pn++] = *s++;
            plain[pn++] = '\n';
        }
        plain[pn] = 0;
        if (mail_seal) {
            mail_seal_payload(plain, pn, mail_addr, addr, phex, 620);
            s = "\nsealed=1\ndata=";
            while (*s) out[m++] = *s++;
            s = phex;
            while (*s && m < 690) out[m++] = *s++;
        } else {
            s = "\n";
            while (*s) out[m++] = *s++;
            s = plain;
            while (*s && m < 690) out[m++] = *s++;
        }
    }
    out[m++] = '\n';
    out[m] = 0;
    mail_deliver_local(addr, mail_addr, base, note && note[0] ? note : "share");
    /* same-machine: also copy into their download if possible */
    if (!kind_dir && got && got <= SHARE_MAX) {
        char dest[160];
        u8 again[SHARE_MAX];
        u32 g2 = 0;
        if (!ifs_read(spath, again, SHARE_MAX, &g2) && g2) {
            /* leave for recipient open/share take */
            (void)dest;
        }
    }
    ip = mail_resolve(addr);
    if (ip && net_up()) {
        if (net_udp_send(ip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m) && mail_rv_ip)
            mail_relay_opaque(addr, out, (u32)m);
    } else if (mail_rv_ip && net_up()) {
        mail_relay_opaque(addr, out, (u32)m);
    } else if (net_up()) {
        net_udp_bcast(MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
    }
    prints("shared ");
    eko(base);
}
#define VIEW_ROWS 23
#define VIEW_COLS 80
#define VIEW_MAXL 120
#define VIEW_LINE 80
static void mail_view_draw(char lines[][VIEW_LINE], int nlines, int top, const char *title) {
    int y, x, i;
    char bar[81];
    int bn = 0;
    const char *s;
    os_fill();
    s = "InfinitMail  ";
    while (*s && bn < 40) bar[bn++] = *s++;
    s = title ? title : "mail";
    while (*s && bn < 60) bar[bn++] = *s++;
    while (bn < 80) bar[bn++] = ' ';
    bar[80] = 0;
    for (x = 0; x < 80; x++) os_cell(x, 0, bar[x], 0x1f);
    for (y = 0; y < VIEW_ROWS; y++) {
        i = top + y;
        for (x = 0; x < VIEW_COLS; x++) {
            char ch = (i < nlines && x < VIEW_LINE - 1) ? lines[i][x] : ' ';
            if (!ch) ch = ' ';
            os_cell(x, y + 1, ch, 0x0f);
        }
    }
    s = " PgUp/PgDn scroll   Esc/q quit ";
    bn = 0;
    while (*s && bn < 80) bar[bn++] = *s++;
    while (bn < 80) bar[bn++] = ' ';
    for (x = 0; x < 80; x++) os_cell(x, 24, bar[x], 0x1f);
}
static int mail_load_view_text(const char *id, char lines[][VIEW_LINE], int maxl, char *title, int tcap) {
    char path[140], from[80], data[420], plain[400];
    u8 buf[512];
    u32 got = 0;
    int at = 0, sealed = 0, k = 0, nlines = 0;
    const char *s;
    if (!id || !id[0]) return -1;
    if (!mail_addr[0]) mail_load_profile();
    mail_home(path, 140, "inbox/");
    while (path[k]) k++;
    s = id;
    while (*s) path[k++] = *s++;
    s = id;
    while (*s) s++;
    if (!(s >= id + 4 && s[-4] == '.')) {
        s = ".msg";
        while (*s) path[k++] = *s++;
    }
    path[k] = 0;
    if (ifs_read(path, buf, 511, &got)) return -1;
    from[0] = data[0] = plain[0] = 0;
    if (title && tcap) copy_z(title, tcap, "mail");
    /* Parse stored message */
    {
        char sub[80], bod[200], rest[400];
        int rn = 0;
        sub[0] = bod[0] = 0;
        while (at < (int)got) {
            char line[200];
            k = 0;
            while (at < (int)got && buf[at] != '\n' && k < 199) line[k++] = (char)buf[at++];
            if (at < (int)got && buf[at] == '\n') at++;
            line[k] = 0;
            if (startswith(line, "from ")) copy_z(from, 80, line + 5);
            else if (startswith(line, "sealed ")) sealed = 1;
            else if (startswith(line, "data ")) copy_z(data, 420, line + 5);
            else if (startswith(line, "subj ")) copy_z(sub, 80, line + 5);
            else if (startswith(line, "body ")) copy_z(bod, 200, line + 5);
            else if (line[0] && rn < 390) {
                s = line;
                while (*s && rn < 390) rest[rn++] = *s++;
                rest[rn++] = '\n';
            }
        }
        rest[rn] = 0;
        if (sealed && data[0]) {
            if (!mail_unseal_hex(data, from, mail_addr, plain, 400)) return -2;
            {
                const char *p = plain;
                sub[0] = bod[0] = 0;
                rn = 0;
                while (*p) {
                    char line[180];
                    k = 0;
                    while (*p && *p != '\n' && k < 179) line[k++] = *p++;
                    line[k] = 0;
                    if (*p == '\n') p++;
                    if (startswith(line, "subj=")) copy_z(sub, 80, line + 5);
                    else if (startswith(line, "body=")) copy_z(bod, 200, line + 5);
                    else if (startswith(line, "text=")) copy_z(bod, 200, line + 5);
                    else if (line[0] && rn < 390) {
                        s = line;
                        while (*s && rn < 390) rest[rn++] = *s++;
                        rest[rn++] = '\n';
                    }
                }
                rest[rn] = 0;
            }
        }
        if (title && tcap && sub[0]) copy_z(title, tcap, sub);
        /* Build clean view lines */
        if (nlines < maxl) {
            copy_z(lines[nlines], VIEW_LINE, "From:");
            {
                int i = 5;
                s = from[0] ? from : "-";
                while (*s && i < VIEW_LINE - 1) lines[nlines][i++] = *s++;
                lines[nlines][i] = 0;
            }
            nlines++;
        }
        if (nlines < maxl) {
            copy_z(lines[nlines], VIEW_LINE, "Subject:");
            {
                int i = 8;
                s = sub[0] ? sub : "(no subject)";
                while (*s && i < VIEW_LINE - 1) lines[nlines][i++] = *s++;
                lines[nlines][i] = 0;
            }
            nlines++;
        }
        if (nlines < maxl) {
            copy_z(lines[nlines], VIEW_LINE, "--------");
            nlines++;
        }
        if (bod[0]) {
            s = bod;
            while (*s && nlines < maxl) {
                int i = 0;
                while (*s && *s != '\n' && i < VIEW_LINE - 1) lines[nlines][i++] = *s++;
                lines[nlines][i] = 0;
                if (*s == '\n') s++;
                nlines++;
            }
        }
        s = rest;
        while (*s && nlines < maxl) {
            int i = 0;
            while (*s && *s != '\n' && i < VIEW_LINE - 1) lines[nlines][i++] = *s++;
            lines[nlines][i] = 0;
            if (*s == '\n') s++;
            if (lines[nlines][0] || (*s)) nlines++;
            else if (*s == 0) break;
        }
        if (nlines == 3 && nlines < maxl) {
            copy_z(lines[nlines], VIEW_LINE, "(empty body)");
            nlines++;
        }
    }
    return nlines;
}
static void mail_view_msg(const char *id) {
    static char lines[VIEW_MAXL][VIEW_LINE];
    char title[80];
    int nlines, top = 0, c;
    nlines = mail_load_view_text(id, lines, VIEW_MAXL, title, 80);
    if (nlines == -1) {
        eko("no message");
        return;
    }
    if (nlines == -2) {
        eko("unseal fail");
        return;
    }
    for (;;) {
        int max_top = nlines - VIEW_ROWS;
        if (max_top < 0) max_top = 0;
        if (top < 0) top = 0;
        if (top > max_top) top = max_top;
        mail_view_draw(lines, nlines, top, title);
        c = os_wait(50);
        if (c <= 0) continue;
        if (c == 27 || c == 'q' || c == 'Q') break;
        if (c == 0x102 || c == 'b' || c == 'B') { /* PgUp */
            top -= VIEW_ROWS;
            continue;
        }
        if (c == 0x103 || c == ' ' || c == 'f' || c == 'F') { /* PgDn */
            top += VIEW_ROWS;
            continue;
        }
        if (c == 0x100 || c == 'k') { /* Up */
            top--;
            continue;
        }
        if (c == 0x101 || c == 'j') { /* Down */
            top++;
            continue;
        }
        if (c == 0x104 || c == 'g') { /* Home */
            top = 0;
            continue;
        }
        if (c == 0x105 || c == 'G') { /* End */
            top = max_top;
            continue;
        }
    }
    os_redraw();
}
static void mail_save_msg(const char *id, const char *dir) {
    char path[140], dest[160], title[80], from[80], data[420], plain[220];
    char where[120];
    u8 buf[512];
    u32 got = 0;
    int at = 0, sealed = 0, k = 0;
    const char *s;
    if (!id || !id[0]) {
        eko("mail save N [dir]");
        return;
    }
    if (!mail_addr[0]) mail_load_profile();
    mail_home(path, 140, "inbox/");
    while (path[k]) k++;
    s = id;
    while (*s) path[k++] = *s++;
    s = id;
    while (*s) s++;
    if (!(s >= id + 4 && s[-4] == '.')) {
        s = ".msg";
        while (*s) path[k++] = *s++;
    }
    path[k] = 0;
    if (ifs_read(path, buf, 511, &got)) {
        eko("no message");
        return;
    }
    title[0] = from[0] = data[0] = plain[0] = 0;
    copy_z(title, 80, "mail");
    while (at < (int)got) {
        char line[200];
        k = 0;
        while (at < (int)got && buf[at] != '\n' && k < 199) line[k++] = (char)buf[at++];
        if (at < (int)got && buf[at] == '\n') at++;
        line[k] = 0;
        if (startswith(line, "from ")) copy_z(from, 80, line + 5);
        else if (startswith(line, "sealed ")) sealed = 1;
        else if (startswith(line, "data ")) copy_z(data, 420, line + 5);
        else if (startswith(line, "subj ")) copy_z(title, 80, line + 5);
    }
    if (sealed && data[0]) {
        if (mail_unseal_hex(data, from, mail_addr, plain, 220)) {
            const char *p = plain;
            while (*p) {
                char line[180];
                k = 0;
                while (*p && *p != '\n' && k < 179) line[k++] = *p++;
                line[k] = 0;
                if (*p == '\n') p++;
                if (startswith(line, "subj=")) copy_z(title, 80, line + 5);
            }
        }
    }
    mail_safe_name(title, where, 80);
    {
        char name[90];
        int n = 0;
        s = where;
        while (*s && n < 80) name[n++] = *s++;
        s = ".txt";
        while (*s && n < 88) name[n++] = *s++;
        name[n] = 0;
        if (dir && dir[0]) {
            int d = 0;
            while (dir[d] && d + 1 < 120) {
                dest[d] = dir[d];
                d++;
            }
            if (d && dest[d - 1] != '/' && d + 1 < 120) dest[d++] = '/';
            s = name;
            while (*s && d + 1 < 160) dest[d++] = *s++;
            dest[d] = 0;
        } else {
            char ask[120];
            mail_dl_default();
            prints("default ");
            eko(mail_dl);
            if (os_input("save dir (empty=download): ", ask, 120) < 0) ask[0] = 0;
            if (!ask[0]) mail_join_dl(dest, 160, name);
            else {
                int d = 0;
                while (ask[d] && d + 1 < 120) {
                    dest[d] = ask[d];
                    d++;
                }
                if (d && dest[d - 1] != '/' && d + 1 < 120) dest[d++] = '/';
                s = name;
                while (*s && d + 1 < 160) dest[d++] = *s++;
                dest[d] = 0;
            }
        }
    }
    {
        char body[400];
        int n = 0;
        s = "from ";
        while (*s) body[n++] = *s++;
        s = from;
        while (*s && n < 100) body[n++] = *s++;
        body[n++] = '\n';
        s = "subj ";
        while (*s) body[n++] = *s++;
        s = title;
        while (*s && n < 180) body[n++] = *s++;
        body[n++] = '\n';
        if (sealed && plain[0]) {
            s = plain;
            while (*s && n < 390) body[n++] = *s++;
        } else {
            /* dump raw message text */
            at = 0;
            while (at < (int)got && n < 390) body[n++] = (char)buf[at++];
        }
        body[n++] = '\n';
        body[n] = 0;
        if (ifs_put(dest, body)) eko("save fail");
        else {
            prints("saved ");
            eko(dest);
        }
    }
}
static void mail_chat(const char *addr, const char *text) {
    char out[400];
    int m = 0;
    u32 ip;
    const char *s;
    if (!addr || !text || !text[0]) {
        eko("mail chat addr text");
        return;
    }
    if (!mail_addr[0]) mail_load_profile();
    s = "IM01C\nfrom=";
    while (*s) out[m++] = *s++;
    s = mail_addr;
    while (*s) out[m++] = *s++;
    s = "\nnick=";
    while (*s) out[m++] = *s++;
    s = mail_nick;
    while (*s) out[m++] = *s++;
    s = "\nto=";
    while (*s) out[m++] = *s++;
    s = addr;
    while (*s) out[m++] = *s++;
    if (mail_seal) {
        char plain[220], hex[440];
        int pn = 0;
        s = "text=";
        while (*s) plain[pn++] = *s++;
        s = text;
        while (*s && pn < 210) plain[pn++] = *s++;
        plain[pn] = 0;
        mail_seal_payload(plain, pn, mail_addr, addr, hex, 440);
        s = "\nsealed=1\ndata=";
        while (*s) out[m++] = *s++;
        s = hex;
        while (*s && m < 390) out[m++] = *s++;
    } else {
        s = "\ntext=";
        while (*s) out[m++] = *s++;
        s = text;
        while (*s && m < 390) out[m++] = *s++;
    }
    out[m++] = '\n';
    out[m] = 0;
    mail_deliver_local(addr, mail_addr, "chat", text);
    ip = mail_resolve(addr);
    if (ip && net_up()) {
        if (net_udp_send(ip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m)) {
            if (mail_rv_ip) {
                mail_relay_opaque(addr, out, (u32)m);
                eko(mail_seal ? "chat sealed via rendezvous" : "chat via rendezvous");
            } else eko("chat send fail");
        } else eko(mail_seal ? "chat sealed" : "chat sent");
    } else if (mail_rv_ip && net_up()) {
        mail_relay_opaque(addr, out, (u32)m);
        eko(mail_seal ? "chat sealed via rendezvous" : "chat via rendezvous");
    } else {
        if (net_up()) net_udp_bcast(MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
        eko("chat local");
    }
}
static void mail_send(const char *addr, const char *subj, const char *body) {
    char out[500], path[120], file[240];
    int m = 0;
    u32 ip;
    const char *s;
    if (!addr || !addr[0]) {
        eko("mail send addr subj body");
        return;
    }
    if (!mail_addr[0]) mail_load_profile();
    if (!subj) subj = "";
    if (!body) body = "";
    s = "IM01M\nfrom=";
    while (*s) out[m++] = *s++;
    s = mail_addr;
    while (*s) out[m++] = *s++;
    s = "\nnick=";
    while (*s) out[m++] = *s++;
    s = mail_nick;
    while (*s) out[m++] = *s++;
    s = "\nto=";
    while (*s) out[m++] = *s++;
    s = addr;
    while (*s) out[m++] = *s++;
    if (mail_seal) {
        char plain[280], hex[560];
        int pn = 0;
        s = "subj=";
        while (*s) plain[pn++] = *s++;
        s = subj;
        while (*s && pn < 100) plain[pn++] = *s++;
        plain[pn++] = '\n';
        s = "body=";
        while (*s) plain[pn++] = *s++;
        s = body;
        while (*s && pn < 270) plain[pn++] = *s++;
        plain[pn] = 0;
        mail_seal_payload(plain, pn, mail_addr, addr, hex, 560);
        s = "\nsealed=1\ndata=";
        while (*s) out[m++] = *s++;
        s = hex;
        while (*s && m < 490) out[m++] = *s++;
    } else {
        s = "\nsubj=";
        while (*s) out[m++] = *s++;
        s = subj;
        while (*s && m < 350) out[m++] = *s++;
        s = "\nbody=";
        while (*s) out[m++] = *s++;
        s = body;
        while (*s && m < 480) out[m++] = *s++;
    }
    out[m++] = '\n';
    out[m] = 0;
    mail_deliver_local(addr, mail_addr, subj, body);
    ip = mail_resolve(addr);
    if (ip && net_up()) {
        if (net_udp_send(ip, MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m) && mail_rv_ip)
            mail_relay_opaque(addr, out, (u32)m);
    } else if (mail_rv_ip && net_up()) {
        mail_relay_opaque(addr, out, (u32)m);
    } else if (net_up()) {
        net_udp_bcast(MAIL_PORT, MAIL_PORT, (u8 *)out, (u32)m);
    }
    /* save sent */
    mail_home(path, 120, "sent");
    ifs_mkdir(path);
    {
        int n = 0;
        s = "to ";
        while (*s) file[n++] = *s++;
        s = addr;
        while (*s) file[n++] = *s++;
        file[n++] = '\n';
        s = "subj ";
        while (*s) file[n++] = *s++;
        s = subj;
        while (*s && n < 160) file[n++] = *s++;
        file[n++] = '\n';
        s = "body ";
        while (*s) file[n++] = *s++;
        s = body;
        while (*s && n < 230) file[n++] = *s++;
        file[n++] = '\n';
        file[n] = 0;
        {
            char sp[140];
            char num[12];
            u32 seq;
            for (seq = 1; seq < 500; seq++) {
                u32 d = 0;
                int k = 0;
                mail_home(sp, 140, "sent/");
                while (sp[k]) k++;
                itoa_u(seq, num);
                s = num;
                while (*s) sp[k++] = *s++;
                s = ".msg";
                while (*s) sp[k++] = *s++;
                sp[k] = 0;
                if (ifs_stat(sp, &d)) {
                    ifs_put(sp, file);
                    break;
                }
            }
        }
    }
    eko("mail sent");
}
int mail_cmd(const char *rest) {
    char a[24], b[80], c[80], d[200];
    const char *p = rest ? rest : "";
    int i;
    a[0] = b[0] = c[0] = d[0] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && *p != ' ' && i < 23) a[i++] = *p++;
    a[i] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && *p != ' ' && i < 79) b[i++] = *p++;
    b[i] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && *p != ' ' && i < 79) c[i++] = *p++;
    c[i] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && i < 199) d[i++] = *p++;
    d[i] = 0;

    if (!a[0] || streq(a, "help") || streq(a, "status")) {
        eko("infinitmail");
        if (mail_addr[0]) {
            prints("addr ");
            eko(mail_addr);
            prints("nick ");
            eko(mail_nick[0] ? mail_nick : "-");
        } else eko("not set up");
        prints("mail ");
        eko(mail_on ? "on" : "off");
        eko("mail setup name domain [nick]");
        eko("domains  infinit eko mail ekomail infinitmail.net");
        eko("mail on|off|who|contacts|inbox");
        eko("mail rendezvous on|off|IP");
        eko("mail seal on|off   (default on — rendezvous cannot read)");
        eko("mail mirror on|off (mirror rendezvous directory)");
        eko("mail view N   PgUp/PgDn scroll  Esc quit");
        eko("mail open N");
        eko("mail save N [dir]   title=subject");
        eko("mail share addr path [note]");
        eko("mail downloads [set path]");
        eko("mail add addr [nick] [ip]");
        eko("mail chat addr text");
        eko("mail send addr subj body");
        prints("seal ");
        eko(mail_seal ? "on" : "off");
        prints("mirror ");
        eko(mail_mirror ? "on" : "off");
        if (mail_rv_host) eko("rendezvous host (intro + opaque relay only)");
        if (mail_rv_ip) {
            char ipb[24];
            prints("using rendezvous ");
            ip_dots(mail_rv_ip, ipb);
            eko(ipb);
        }
        return 0;
    }
    if (streq(a, "seal")) {
        if (streq(b, "off")) {
            mail_seal = 0;
            eko("seal off");
        } else {
            mail_seal = 1;
            eko("seal on");
        }
        return 0;
    }
    if (streq(a, "mirror")) {
        if (streq(b, "off")) {
            mail_mirror = 0;
            eko("mirror off");
        } else {
            char path[120];
            mail_mirror = 1;
            if (!mail_local[0]) mail_load_profile();
            mail_home(path, 120, "mirror");
            ifs_mkdir(path);
            mail_on = 1;
            mail_beacon();
            eko("mirror on");
            eko("rendezvous directory converges — no master copy");
        }
        return 0;
    }
    if (streq(a, "view") || streq(a, "read") || streq(a, "show")) {
        if (!b[0]) {
            eko("mail view N");
            return -1;
        }
        mail_view_msg(b);
        return 0;
    }
    if (streq(a, "open")) {
        char path[140], plain[220], from[80], data[420];
        u8 buf[512];
        u32 got = 0;
        int at = 0, sealed = 0, k = 0;
        const char *s;
        if (!b[0]) {
            eko("mail open N");
            return -1;
        }
        if (!mail_addr[0]) mail_load_profile();
        mail_home(path, 140, "inbox/");
        while (path[k]) k++;
        s = b;
        while (*s) path[k++] = *s++;
        s = b;
        while (*s) s++;
        if (!(s >= b + 4 && s[-4] == '.')) {
            s = ".msg";
            while (*s) path[k++] = *s++;
        }
        path[k] = 0;
        if (ifs_read(path, buf, 511, &got)) {
            eko("no message");
            return -1;
        }
        from[0] = data[0] = 0;
        while (at < (int)got) {
            char line[200];
            k = 0;
            while (at < (int)got && buf[at] != '\n' && k < 199) line[k++] = (char)buf[at++];
            if (at < (int)got && buf[at] == '\n') at++;
            line[k] = 0;
            if (startswith(line, "from ")) copy_z(from, 80, line + 5);
            else if (startswith(line, "sealed ")) sealed = 1;
            else if (startswith(line, "data ")) copy_z(data, 420, line + 5);
            else if (!sealed && startswith(line, "subj ")) {
                prints("subj ");
                eko(line + 5);
            } else if (!sealed && startswith(line, "body ")) {
                prints("body ");
                eko(line + 5);
            }
        }
        if (sealed && data[0]) {
            const char *p;
            if (!mail_unseal_hex(data, from, mail_addr, plain, 220)) {
                eko("unseal fail");
                return -1;
            }
            eko("opened");
            p = plain;
            while (*p) {
                char line[180];
                k = 0;
                while (*p && *p != '\n' && k < 179) line[k++] = *p++;
                line[k] = 0;
                if (*p == '\n') p++;
                if (startswith(line, "subj=") || startswith(line, "subj ")) {
                    prints("subj ");
                    eko(line + 5);
                } else if (startswith(line, "body=") || startswith(line, "body ")) {
                    prints("body ");
                    eko(line + 5);
                } else if (line[0]) eko(line);
            }
        }
        return 0;
    }
    if (streq(a, "rendezvous") || streq(a, "rv") || streq(a, "use")) {
        if (streq(b, "on") || streq(b, "host")) {
            mail_rv_host = 1;
            mail_on = 1;
            if (!mail_local[0]) mail_load_profile();
            eko("rendezvous on");
            eko("introduces peers; does not read messages");
            return 0;
        }
        if (streq(b, "off") || streq(b, "none")) {
            mail_rv_host = 0;
            mail_rv_ip = 0;
            eko("rendezvous off");
            return 0;
        }
        if (b[0]) {
            u32 ip = parse_ip(b);
            if (!ip) {
                eko("mail rendezvous on|off|IP");
                return -1;
            }
            mail_rv_ip = ip;
            mail_rv_host = 0;
            if (!mail_on) {
                mail_load_profile();
                mail_on = 1;
            }
            mail_beacon();
            prints("rendezvous ");
            eko(b);
            eko("join only — chat stays p2p");
            return 0;
        }
        eko("mail rendezvous on|off|IP");
        return -1;
    }
    if (streq(a, "setup")) {
        if (!good_id(b) || !domain_ok(c)) {
            eko("mail setup name domain [nick]");
            eko("domain: infinit|eko|mail|ekomail|infinitmail.net");
            return -1;
        }
        copy_z(mail_local, 32, b);
        mail_domain_ok_set(c);
        if (d[0]) copy_z(mail_nick, 48, d);
        else copy_z(mail_nick, 48, b);
        mail_save_profile();
        prints("mail ");
        eko(mail_addr);
        return 0;
    }
    if (streq(a, "nick")) {
        if (!b[0]) {
            eko("mail nick name");
            return -1;
        }
        if (!mail_local[0]) mail_load_profile();
        copy_z(mail_nick, 48, b);
        mail_save_profile();
        eko("ok");
        return 0;
    }
    if (streq(a, "domain")) {
        if (!mail_domain_ok_set(b)) {
            eko("mail domain infinit|eko|mail|ekomail|infinitmail.net");
            return -1;
        }
        if (!mail_local[0]) mail_load_profile();
        mail_save_profile();
        prints("mail ");
        eko(mail_addr);
        return 0;
    }
    if (streq(a, "on")) {
        mail_load_profile();
        mail_ensure_dirs();
        mail_on = 1;
        mail_beacon();
        eko("mail on");
        return 0;
    }
    if (streq(a, "off")) {
        mail_on = 0;
        eko("mail off");
        return 0;
    }
    if (streq(a, "who") || streq(a, "online") || streq(a, "people")) {
        if (!mail_local[0]) mail_load_profile();
        mail_who();
        return 0;
    }
    if (streq(a, "contacts")) {
        char path[120];
        mail_home(path, 120, "contacts");
        if (ifs_open(path)) eko("no contacts");
        return 0;
    }
    if (streq(a, "add")) {
        mail_add_contact(b, c[0] ? c : 0, d[0] ? d : 0);
        return 0;
    }
    if (streq(a, "chat") || streq(a, "msg") || streq(a, "say")) {
        /* mail chat addr rest-of-line */
        char text[200];
        int n = 0;
        const char *t = rest ? rest : "";
        while (*t == ' ') t++;
        while (*t && *t != ' ') t++;
        while (*t == ' ') t++;
        while (*t && *t != ' ') t++; /* skip addr */
        while (*t == ' ') t++;
        while (*t && n < 199) text[n++] = *t++;
        text[n] = 0;
        mail_chat(b, text[0] ? text : c);
        return 0;
    }
    if (streq(a, "send")) {
        mail_send(b, c, d);
        return 0;
    }
    if (streq(a, "share") || streq(a, "attach") || streq(a, "file")) {
        mail_share(b, c, d);
        return 0;
    }
    if (streq(a, "save")) {
        mail_save_msg(b, c[0] ? c : 0);
        return 0;
    }
    if (streq(a, "downloads") || streq(a, "download")) {
        if (streq(b, "set") && c[0]) {
            copy_z(mail_dl, 120, c);
            ifs_mkdir(mail_dl);
            mail_save_profile();
            prints("downloads ");
            eko(mail_dl);
        } else {
            mail_dl_default();
            prints("downloads ");
            eko(mail_dl);
            eko("mail downloads set path");
        }
        return 0;
    }
    if (streq(a, "inbox")) {
        char path[120];
        mail_home(path, 120, "inbox");
        ifs_list(path);
        return 0;
    }
    if (streq(a, "poll")) {
        mail_poll();
        eko("ok");
        return 0;
    }
    eko("mail help");
    return -1;
}
void mail_init(void) {
    mail_on = 0;
    mail_rv_host = 0;
    mail_rv_ip = 0;
    mail_seal = 1; /* sealed by default — rendezvous cannot read */
    mail_mirror = 0;
    npeers = 0;
    n_rv_peers = 0;
    mail_tick = 0;
    mem_set(peers, 0, sizeof peers);
    mem_set(rv_peers, 0, sizeof rv_peers);
    mail_local[0] = mail_domain[0] = mail_nick[0] = mail_addr[0] = 0;
    mail_dl[0] = 0;
}
