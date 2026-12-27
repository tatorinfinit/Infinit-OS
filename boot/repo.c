/* Infinit P2P repositories — public pools, search, download, stealth, invites.
   UDP 7422 announce/search + chunked file get (no size limit).
   Chunk size fits one UDP datagram. No libc. */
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
int ifs_read_range(const char *path, u8 *dst, u32 cap, u32 offset, u32 *got);
int ifs_write_range(const char *path, const u8 *src, u32 n, u32 offset);
int ifs_fill(const char *path, u32 n);
int ifs_stat(const char *path, u32 *n);
int ifs_del(const char *path);
int ifs_save(const char *path, const u8 *data, u32 n);
void ifs_list(const char *path);
int net_up(void);
u32 net_ip(void);
int net_udp_bcast(u16 sport, u16 dport, const u8 *pay, u32 plen);
int net_udp_send(u32 dip, u16 sport, u16 dport, const u8 *pay, u32 plen);
int net_udp_recv(u16 dport, u8 *pay, u32 cap, u32 *got, u32 *sip);
const char *os_user(void);
const char *os_var(const char *name);

#define REPO_PORT_MAIN 7422
static u16 repo_udp_port = REPO_PORT_MAIN; /* main mart port; repo port NUMBER changes it */
#define SITE_UDP 7424
#define REPO_CHUNK 1024
#define REPO_WHOLE_MAX 1100 /* one UDP datagram after headers — whole by default */
#define SITE_MAX 12000
#define SITE_BUF ((u8 *)0x03700000UL) /* page staging — not on stack */
#define POOL_MAX 24
#define FILE_MAX 32
#define MARTS_MAX 32
#define SITE_PEER_MAX 24

static int repo_host;     /* serving public/ */
static int repo_stealth;  /* no discovery beacons */
static int repo_on;
static char repo_name[40];
static char repo_invite[32];
static char repo_dl[120];
static char repo_pool_name[40]; /* optional named pool */
static int repo_pool_pub;       /* 1=public (marts-visible), 0=private */
static int repo_pool_admin;     /* this host administers the named pool */
static char repo_pool_engine[32]; /* default|off|custom — search engine for pool */
static unsigned repo_tick;

struct pool_peer {
    char name[40];
    u32 ip;
    int stealth;
    unsigned seen;
};
static struct pool_peer pool[POOL_MAX];
static int npool;

/* Marketplace directory of named pools (public ones are listable). */
struct mart_ent {
    char pool[40];
    char host[40];
    u32 ip;
    int pub; /* 1 public */
    unsigned seen;
};
static struct mart_ent marts[MARTS_MAX];
static int nmarts;

static int site_host; /* serve users/<me>/site/ */
struct site_peer {
    char site[40];
    u32 ip;
    unsigned seen;
};
static struct site_peer sites[SITE_PEER_MAX];
static int nsites;

struct pub_file {
    char name[40];
    u32 size;
};
static struct pub_file pubs[FILE_MAX];
static int npubs;

static int streq(const char *a, const char *b) {
    if (!a || !b) return 0;
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return !*a && !*b;
}
static int startswith(const char *s, const char *p) {
    if (!s || !p) return 0;
    while (*p)
        if (*s++ != *p++) return 0;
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
static int parse_port(const char *s, u16 *out) {
    u32 v = 0;
    if (!s || !s[0] || !out) return -1;
    if (streq(s, "main")) {
        *out = REPO_PORT_MAIN;
        return 0;
    }
    while (*s) {
        if (*s < '0' || *s > '9') return -1;
        v = v * 10u + (u32)(*s - '0');
        if (v > 65535u) return -1;
        s++;
    }
    if (!v) return -1;
    *out = (u16)v;
    return 0;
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
static int field_get(const char *msg, const char *key, char *out, int cap) {
    const char *p = msg;
    int kn = 0;
    if (!msg || !key || cap < 1) return 0;
    out[0] = 0;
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
static void repo_path(char *o, int cap, const char *leaf) {
    const char *u = os_user();
    int n = 0;
    const char *s = "users/";
    while (*s && n + 1 < cap) o[n++] = *s++;
    if (!u || !u[0]) u = "root";
    while (*u && n + 1 < cap) o[n++] = *u++;
    s = "/repo";
    while (*s && n + 1 < cap) o[n++] = *s++;
    if (leaf && leaf[0]) {
        if (n + 1 < cap) o[n++] = '/';
        while (*leaf && n + 1 < cap) o[n++] = *leaf++;
    }
    o[n] = 0;
}
static void repo_dl_default(void) {
    if (repo_dl[0]) return;
    repo_path(repo_dl, 120, "download");
}
static void repo_ensure(void) {
    char p[140];
    repo_path(p, 140, 0);
    ifs_mkdir(p);
    repo_path(p, 140, "public");
    ifs_mkdir(p);
    repo_dl_default();
    ifs_mkdir(repo_dl);
}
static void repo_save_cfg(void) {
    char path[140], body[400];
    int n = 0, i;
    const char *s;
    char ipb[24];
    repo_ensure();
    s = "name ";
    while (*s) body[n++] = *s++;
    s = repo_name[0] ? repo_name : "repo";
    while (*s) body[n++] = *s++;
    body[n++] = '\n';
    s = "stealth ";
    while (*s) body[n++] = *s++;
    body[n++] = repo_stealth ? '1' : '0';
    body[n++] = '\n';
    s = "host ";
    while (*s) body[n++] = *s++;
    body[n++] = repo_host ? '1' : '0';
    body[n++] = '\n';
    s = "port ";
    while (*s && n < 390) body[n++] = *s++;
    {
        char pb[8];
        itoa_u(repo_udp_port ? repo_udp_port : REPO_PORT_MAIN, pb);
        s = pb;
        while (*s && n < 390) body[n++] = *s++;
    }
    body[n++] = '\n';
    if (repo_invite[0]) {
        s = "invite ";
        while (*s) body[n++] = *s++;
        s = repo_invite;
        while (*s) body[n++] = *s++;
        body[n++] = '\n';
    }
    s = "download ";
    while (*s) body[n++] = *s++;
    s = repo_dl;
    while (*s && n < 250) body[n++] = *s++;
    body[n++] = '\n';
    if (repo_pool_name[0]) {
        s = "pool ";
        while (*s) body[n++] = *s++;
        s = repo_pool_name;
        while (*s && n < 280) body[n++] = *s++;
        body[n++] = '\n';
        s = "poolvis ";
        while (*s) body[n++] = *s++;
        body[n++] = repo_pool_pub ? '1' : '0';
        body[n++] = '\n';
        s = "pooladmin ";
        while (*s) body[n++] = *s++;
        body[n++] = repo_pool_admin ? '1' : '0';
        body[n++] = '\n';
        s = "engine ";
        while (*s) body[n++] = *s++;
        s = repo_pool_engine[0] ? repo_pool_engine : "default";
        while (*s && n < 300) body[n++] = *s++;
        body[n++] = '\n';
    }
    for (i = 0; i < npool && n < 360; i++) {
        if (!pool[i].ip) continue;
        s = "peer ";
        while (*s) body[n++] = *s++;
        ip_dots(pool[i].ip, ipb);
        s = ipb;
        while (*s) body[n++] = *s++;
        body[n++] = ' ';
        s = pool[i].name[0] ? pool[i].name : "-";
        while (*s && n < 380) body[n++] = *s++;
        body[n++] = '\n';
    }
    body[n] = 0;
    repo_path(path, 140, "config");
    ifs_put(path, body);
}
static void repo_load_cfg(void) {
    char path[140];
    u8 b[512];
    u32 got = 0;
    int at = 0;
    repo_ensure();
    if (!repo_name[0]) copy_z(repo_name, 40, "repo");
    repo_path(path, 140, "config");
    if (ifs_read(path, b, 511, &got)) return;
    while (at < (int)got) {
        char line[120], key[24], val[96];
        int k = 0, i = 0;
        while (at < (int)got && b[at] != '\n' && k < 119) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        key[0] = val[0] = 0;
        while (line[i] && line[i] != ' ' && i < 23) {
            key[i] = line[i];
            i++;
        }
        key[i] = 0;
        while (line[i] == ' ') i++;
        k = 0;
        while (line[i] && k < 95) val[k++] = line[i++];
        val[k] = 0;
        if (streq(key, "name") && val[0]) copy_z(repo_name, 40, val);
        else if (streq(key, "stealth")) repo_stealth = (val[0] == '1');
        else if (streq(key, "host")) repo_host = (val[0] == '1');
        else if (streq(key, "port")) {
            u16 p;
            if (!parse_port(val, &p)) repo_udp_port = p;
        }
        else if (streq(key, "invite")) copy_z(repo_invite, 32, val);
        else if (streq(key, "download") && val[0]) copy_z(repo_dl, 120, val);
        else if (streq(key, "pool") && val[0]) copy_z(repo_pool_name, 40, val);
        else if (streq(key, "poolvis")) repo_pool_pub = (val[0] == '1');
        else if (streq(key, "pooladmin")) repo_pool_admin = (val[0] == '1');
        else if (streq(key, "engine") && val[0]) copy_z(repo_pool_engine, 32, val);
        else if (streq(key, "peer") && val[0]) {
            char ip[24], nm[40];
            int j = 0;
            u32 tip;
            ip[0] = nm[0] = 0;
            while (val[j] && val[j] != ' ' && j < 23) {
                ip[j] = val[j];
                j++;
            }
            ip[j] = 0;
            while (val[j] == ' ') j++;
            k = 0;
            while (val[j] && k < 39) nm[k++] = val[j++];
            nm[k] = 0;
            tip = parse_ip(ip);
            if (tip && npool < POOL_MAX) {
                pool[npool].ip = tip;
                copy_z(pool[npool].name, 40, nm[0] ? nm : "peer");
                pool[npool].stealth = 0;
                pool[npool].seen = repo_tick;
                npool++;
            }
        }
    }
}
static void repo_load_port(void) {
    char path[140];
    u8 b[512];
    u32 got = 0;
    int at = 0;
    repo_path(path, 140, "config");
    if (ifs_read(path, b, 511, &got)) return;
    while (at < (int)got) {
        char line[120], key[24], val[32];
        int k = 0, i = 0;
        u16 p;
        while (at < (int)got && b[at] != '\n' && k < 119) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        while (line[i] && line[i] != ' ' && i < 23) {
            key[i] = line[i];
            i++;
        }
        key[i] = 0;
        if (!streq(key, "port")) continue;
        while (line[i] == ' ') i++;
        k = 0;
        while (line[i] && k < 31) val[k++] = line[i++];
        val[k] = 0;
        if (!parse_port(val, &p)) repo_udp_port = p;
    }
}
/* Rewrite only the port line so a port change does not drop the saved pool. */
static void repo_store_port(void) {
    char path[140], body[512], pb[8];
    u8 b[512];
    u32 got = 0;
    int n = 0, at = 0, saw = 0;
    const char *s;
    repo_ensure();
    repo_path(path, 140, "config");
    itoa_u(repo_udp_port ? repo_udp_port : REPO_PORT_MAIN, pb);
    if (ifs_read(path, b, 511, &got) || got > 450) {
        repo_save_cfg();
        return;
    }
    while (at < (int)got && n < 480) {
        char line[120];
        int k = 0, i = 0, is_port = 0;
        while (at < (int)got && b[at] != '\n' && k < 119) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        while (line[i] == ' ') i++;
        if (line[i] == 'p' && line[i + 1] == 'o' && line[i + 2] == 'r' && line[i + 3] == 't' &&
            (line[i + 4] == ' ' || line[i + 4] == 0))
            is_port = 1;
        if (is_port) {
            saw = 1;
            s = "port ";
            while (*s && n < 500) body[n++] = *s++;
            s = pb;
            while (*s && n < 500) body[n++] = *s++;
            if (n < 511) body[n++] = '\n';
            continue;
        }
        i = 0;
        while (line[i] && n < 500) body[n++] = line[i++];
        if (n < 511) body[n++] = '\n';
    }
    if (!saw && n < 490) {
        s = "port ";
        while (*s && n < 500) body[n++] = *s++;
        s = pb;
        while (*s && n < 500) body[n++] = *s++;
        if (n < 511) body[n++] = '\n';
    }
    body[n] = 0;
    ifs_put(path, body);
}
static void pool_touch(const char *name, u32 ip, int stealth) {
    int i, free_i = -1;
    if (!ip) return;
    for (i = 0; i < POOL_MAX; i++) {
        if (!pool[i].ip) {
            if (free_i < 0) free_i = i;
            continue;
        }
        if (pool[i].ip == ip) {
            if (name && name[0]) copy_z(pool[i].name, 40, name);
            pool[i].stealth = stealth;
            pool[i].seen = repo_tick;
            return;
        }
    }
    if (free_i < 0) free_i = 0;
    pool[free_i].ip = ip;
    copy_z(pool[free_i].name, 40, name && name[0] ? name : "peer");
    pool[free_i].stealth = stealth;
    pool[free_i].seen = repo_tick;
    if (free_i >= npool) npool = free_i + 1;
}
static void mart_touch(const char *poolnm, const char *host, u32 ip, int pub) {
    int i, free_i = -1;
    if (!poolnm || !poolnm[0] || !ip) return;
    /* Private pools are not listed in marts */
    if (!pub) return;
    for (i = 0; i < MARTS_MAX; i++) {
        if (!marts[i].pool[0]) {
            if (free_i < 0) free_i = i;
            continue;
        }
        if (streq(marts[i].pool, poolnm)) {
            if (host && host[0]) copy_z(marts[i].host, 40, host);
            marts[i].ip = ip;
            marts[i].pub = 1;
            marts[i].seen = repo_tick;
            return;
        }
    }
    if (free_i < 0) free_i = 0;
    copy_z(marts[free_i].pool, 40, poolnm);
    copy_z(marts[free_i].host, 40, host && host[0] ? host : "-");
    marts[free_i].ip = ip;
    marts[free_i].pub = 1;
    marts[free_i].seen = repo_tick;
    if (free_i >= nmarts) nmarts = free_i + 1;
}
static int mart_find(const char *poolnm) {
    int i;
    for (i = 0; i < MARTS_MAX; i++)
        if (marts[i].pool[0] && streq(marts[i].pool, poolnm)) return i;
    return -1;
}
static void marts_announce(void) {
    char out[200], ipb[24];
    int m = 0;
    const char *s;
    if (!repo_pool_name[0] || !repo_pool_pub || repo_stealth || !net_up()) return;
    s = "IR01M\npool=";
    while (*s) out[m++] = *s++;
    s = repo_pool_name;
    while (*s) out[m++] = *s++;
    s = "\nvis=public\nname=";
    while (*s) out[m++] = *s++;
    s = repo_name[0] ? repo_name : "repo";
    while (*s) out[m++] = *s++;
    s = "\nip=";
    while (*s) out[m++] = *s++;
    ip_dots(net_ip(), ipb);
    s = ipb;
    while (*s) out[m++] = *s++;
    out[m++] = '\n';
    out[m] = 0;
    net_udp_bcast(repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
}
static void marts_query(void) {
    char out[40];
    int m = 0;
    const char *s = "IR01N\n\n";
    while (*s) out[m++] = *s++;
    out[m] = 0;
    if (net_up()) net_udp_bcast(repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
}
static int invite_ok(const char *msg) {
    char code[32];
    if (!repo_invite[0]) return 1;
    field_get(msg, "invite", code, 32);
    return streq(code, repo_invite);
}
static void repo_scan_public(void) {
    char path[140], fpath[160];
    u8 b[400];
    u32 got = 0;
    int at = 0;
    npubs = 0;
    repo_path(path, 140, "public/manifest");
    if (ifs_read(path, b, 399, &got)) return;
    while (at < (int)got && npubs < FILE_MAX) {
        char line[64], nm[40];
        int k = 0, j = 0;
        u32 sz = 0;
        while (at < (int)got && b[at] != '\n' && k < 63) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        if (!line[0]) continue;
        while (line[j] && line[j] != ' ' && j < 39) {
            nm[j] = line[j];
            j++;
        }
        nm[j] = 0;
        while (line[j] == ' ') j++;
        while (line[j] >= '0' && line[j] <= '9') sz = sz * 10 + (u32)(line[j++] - '0');
        if (!sz) {
            int n = 0;
            const char *s;
            repo_path(fpath, 160, "public/");
            while (fpath[n]) n++;
            s = nm;
            while (*s) fpath[n++] = *s++;
            fpath[n] = 0;
            ifs_stat(fpath, &sz);
        }
        copy_z(pubs[npubs].name, 40, nm);
        pubs[npubs].size = sz;
        npubs++;
    }
}
static void repo_manifest_add(const char *name, u32 size) {
    char path[140], body[400];
    u8 old[400];
    u32 got = 0;
    int n = 0, i;
    const char *s;
    if (!name || !name[0]) return;
    for (i = 0; i < npubs; i++)
        if (streq(pubs[i].name, name)) {
            pubs[i].size = size;
            goto write_man;
        }
    if (npubs < FILE_MAX) {
        copy_z(pubs[npubs].name, 40, name);
        pubs[npubs].size = size;
        npubs++;
    }
write_man:
    repo_path(path, 140, "public/manifest");
    if (!ifs_read(path, old, 399, &got)) {
        mem_copy(body, old, got);
        n = (int)got;
    }
    s = name;
    while (*s && n < 360) body[n++] = *s++;
    body[n++] = ' ';
    {
        char nb[16];
        itoa_u(size, nb);
        s = nb;
        while (*s && n < 380) body[n++] = *s++;
    }
    body[n++] = '\n';
    body[n] = 0;
    ifs_put(path, body);
}
static void repo_announce(void) {
    char out[280], ipb[24];
    int m = 0;
    const char *s;
    if (!repo_host || repo_stealth || !net_up()) return;
    s = "IR01A\nname=";
    while (*s) out[m++] = *s++;
    s = repo_name;
    while (*s) out[m++] = *s++;
    if (repo_pool_name[0]) {
        s = "\npool=";
        while (*s) out[m++] = *s++;
        s = repo_pool_name;
        while (*s) out[m++] = *s++;
        s = "\nvis=";
        while (*s) out[m++] = *s++;
        s = repo_pool_pub ? "public" : "private";
        while (*s) out[m++] = *s++;
    }
    s = "\nip=";
    while (*s) out[m++] = *s++;
    ip_dots(net_ip(), ipb);
    s = ipb;
    while (*s) out[m++] = *s++;
    s = "\nfiles=";
    while (*s) out[m++] = *s++;
    {
        char nb[12];
        itoa_u((u32)npubs, nb);
        s = nb;
        while (*s) out[m++] = *s++;
    }
    out[m++] = '\n';
    out[m] = 0;
    net_udp_bcast(repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
    {
        int i;
        for (i = 0; i < npool; i++)
            if (pool[i].ip) net_udp_send(pool[i].ip, repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
    }
    if (repo_pool_pub && repo_pool_name[0]) marts_announce();
}
static void repo_send_hit(u32 dip, const char *fname, u32 fsize) {
    char out[240], ipb[24], nb[16];
    int m = 0;
    const char *s;
    s = "IR01R\nname=";
    while (*s) out[m++] = *s++;
    s = repo_name;
    while (*s) out[m++] = *s++;
    s = "\nfile=";
    while (*s) out[m++] = *s++;
    s = fname;
    while (*s) out[m++] = *s++;
    s = "\nsize=";
    while (*s) out[m++] = *s++;
    itoa_u(fsize, nb);
    s = nb;
    while (*s) out[m++] = *s++;
    s = "\nmode=";
    while (*s) out[m++] = *s++;
    s = (fsize <= REPO_WHOLE_MAX) ? "whole" : "chunk";
    while (*s) out[m++] = *s++;
    s = "\nip=";
    while (*s) out[m++] = *s++;
    ip_dots(net_ip(), ipb);
    s = ipb;
    while (*s) out[m++] = *s++;
    out[m++] = '\n';
    out[m] = 0;
    if (dip) net_udp_send(dip, repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
}
static int name_has(const char *name, const char *q) {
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
static void repo_handle(const u8 *pay, u32 n, u32 sip) {
    char msg[600], name[40], file[48], q[80], inv[32], ipb[24];
    int i;
    if (n < 5 || n >= 600) return;
    mem_copy(msg, pay, n);
    msg[n] = 0;
    if (!startswith(msg, "IR01")) return;
    field_get(msg, "name", name, 40);
    field_get(msg, "ip", ipb, 24);
    if (msg[4] == 'A') {
        char poolnm[40], vis[16];
        u32 tip = ipb[0] ? parse_ip(ipb) : sip;
        field_get(msg, "pool", poolnm, 40);
        field_get(msg, "vis", vis, 16);
        if (tip && tip != net_ip()) pool_touch(name, tip, 0);
        if (poolnm[0] && tip && (streq(vis, "public") || !vis[0]))
            mart_touch(poolnm, name, tip, 1);
        return;
    }
    if (msg[4] == 'M') {
        /* Public pool listing for marts */
        char poolnm[40], vis[16];
        u32 tip = ipb[0] ? parse_ip(ipb) : sip;
        field_get(msg, "pool", poolnm, 40);
        field_get(msg, "vis", vis, 16);
        if (poolnm[0] && tip && !streq(vis, "private"))
            mart_touch(poolnm, name, tip, 1);
        return;
    }
    if (msg[4] == 'N') {
        /* Someone asked for public marts — reply if we host a public named pool */
        if (repo_pool_name[0] && repo_pool_pub && !repo_stealth && sip)
            marts_announce();
        return;
    }
    if (msg[4] == 'Q') {
        if (!repo_host) return;
        if (!invite_ok(msg)) return;
        field_get(msg, "q", q, 80);
        repo_scan_public();
        for (i = 0; i < npubs; i++) {
            if (!q[0] || name_has(pubs[i].name, q) || name_has(repo_name, q))
                repo_send_hit(sip, pubs[i].name, pubs[i].size);
        }
        return;
    }
    if (msg[4] == 'L') {
        if (!repo_host) return;
        if (!invite_ok(msg)) return;
        repo_scan_public();
        for (i = 0; i < npubs; i++) repo_send_hit(sip, pubs[i].name, pubs[i].size);
        return;
    }
    if (msg[4] == 'G') {
        /* Whole by default when file fits one packet; else chunked off/len. */
        char path[160], off_s[16], len_s[16];
        u8 raw[REPO_WHOLE_MAX + 8];
        u32 fsize = 0, off = 0, want = 0, got = 0;
        int whole_req = 0;
        char out[1400];
        int m = 0;
        const char *s;
        if (!repo_host) return;
        if (!invite_ok(msg)) return;
        field_get(msg, "file", file, 48);
        if (!file[0]) return;
        field_get(msg, "off", off_s, 16);
        field_get(msg, "len", len_s, 16);
        whole_req = (!off_s[0] && !len_s[0]);
        if (off_s[0]) {
            const char *t = off_s;
            off = 0;
            while (*t >= '0' && *t <= '9') off = off * 10 + (u32)(*t++ - '0');
        }
        if (len_s[0]) {
            const char *t = len_s;
            want = 0;
            while (*t >= '0' && *t <= '9') want = want * 10 + (u32)(*t++ - '0');
        }
        repo_path(path, 160, "public/");
        {
            int k = 0;
            while (path[k]) k++;
            s = file;
            while (*s && k < 150) path[k++] = *s++;
            path[k] = 0;
        }
        if (ifs_stat(path, &fsize) || !fsize) {
            s = "IR01E\nfile=";
            while (*s) out[m++] = *s++;
            s = file;
            while (*s) out[m++] = *s++;
            s = "\nerr=missing\n";
            while (*s) out[m++] = *s++;
            out[m] = 0;
            if (sip) net_udp_send(sip, repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
            return;
        }
        if (whole_req) {
            if (fsize <= REPO_WHOLE_MAX) {
                off = 0;
                want = fsize;
            } else {
                /* Peer asked for whole but file is large — first chunk + mode=chunk */
                off = 0;
                want = REPO_CHUNK;
            }
        } else {
            if (!want || want > REPO_CHUNK) want = REPO_CHUNK;
        }
        if (off >= fsize) got = 0;
        else if (ifs_read_range(path, raw, want, off, &got)) {
            s = "IR01E\nfile=";
            while (*s) out[m++] = *s++;
            s = file;
            while (*s) out[m++] = *s++;
            s = "\nerr=read\n";
            while (*s) out[m++] = *s++;
            out[m] = 0;
            if (sip) net_udp_send(sip, repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
            return;
        }
        s = "IR01D\nfile=";
        while (*s) out[m++] = *s++;
        s = file;
        while (*s) out[m++] = *s++;
        s = "\nsize=";
        while (*s) out[m++] = *s++;
        {
            char nb[12];
            itoa_u(fsize, nb);
            s = nb;
            while (*s) out[m++] = *s++;
        }
        s = "\noff=";
        while (*s) out[m++] = *s++;
        {
            char nb[12];
            itoa_u(off, nb);
            s = nb;
            while (*s) out[m++] = *s++;
        }
        s = "\nlen=";
        while (*s) out[m++] = *s++;
        {
            char nb[12];
            itoa_u(got, nb);
            s = nb;
            while (*s) out[m++] = *s++;
        }
        s = "\nmode=";
        while (*s) out[m++] = *s++;
        s = (whole_req && fsize <= REPO_WHOLE_MAX && got == fsize) ? "whole" : "chunk";
        while (*s) out[m++] = *s++;
        s = "\n\n";
        while (*s) out[m++] = *s++;
        if (got && m + (int)got < 1390) {
            mem_copy(out + m, raw, got);
            m += (int)got;
        }
        if (sip) net_udp_send(sip, repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
        return;
    }
    if (msg[4] == 'R') {
        char sz[16], mode[12];
        field_get(msg, "file", file, 48);
        field_get(msg, "size", sz, 16);
        field_get(msg, "mode", mode, 12);
        {
            u32 tip = ipb[0] ? parse_ip(ipb) : sip;
            if (tip) pool_touch(name, tip, 0);
            prints("repo ");
            prints(name[0] ? name : "peer");
            prints(" ");
            prints(file[0] ? file : "?");
            if (sz[0]) {
                prints(" ");
                prints(sz);
                prints("b");
            }
            if (mode[0]) {
                prints(" ");
                prints(mode);
            }
            putc('\n');
        }
        return;
    }
    if (msg[4] == 'J') {
        /* invite join announce from stealth peer */
        field_get(msg, "invite", inv, 32);
        if (repo_invite[0] && !streq(inv, repo_invite)) return;
        pool_touch(name, sip, 1);
        return;
    }
    (void)i;
}
static void site_handle(const u8 *pay, u32 n, u32 sip);
static void site_announce(void);
static int site_cmd(const char *a, const char *b, const char *c);
void repo_poll(void) {
    u8 buf[1400];
    u32 got = 0, sip = 0;
    int spins;
    if (!repo_on && !repo_host && !site_host) return;
    repo_tick++;
    if (repo_host && !repo_stealth && (repo_tick & 127) == 0) repo_announce();
    else if (repo_pool_name[0] && repo_pool_pub && !repo_stealth && (repo_tick & 255) == 0)
        marts_announce();
    if (site_host && (repo_tick & 127) == 0) site_announce();
    for (spins = 0; spins < 6; spins++) {
        if (!net_udp_recv(repo_udp_port, buf, 1399, &got, &sip)) break;
        if (got) repo_handle(buf, got, sip);
    }
    for (spins = 0; spins < 6; spins++) {
        got = 0;
        sip = 0;
        if (!net_udp_recv(SITE_UDP, buf, 1399, &got, &sip)) break;
        if (got) site_handle(buf, got, sip);
    }
}
static void repo_query_pool(const char *q) {
    char out[160];
    int m = 0, i;
    const char *s;
    s = "IR01Q\nq=";
    while (*s) out[m++] = *s++;
    s = q ? q : "";
    while (*s && m < 100) out[m++] = *s++;
    if (repo_invite[0]) {
        s = "\ninvite=";
        while (*s) out[m++] = *s++;
        s = repo_invite;
        while (*s) out[m++] = *s++;
    }
    out[m++] = '\n';
    out[m] = 0;
    if (!repo_stealth) net_udp_bcast(repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
    for (i = 0; i < npool; i++)
        if (pool[i].ip) net_udp_send(pool[i].ip, repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
}
static int repo_parse_u32(const char *s, u32 *out) {
    u32 v = 0;
    if (!s || !s[0] || !out) return -1;
    while (*s >= '0' && *s <= '9') v = v * 10 + (u32)(*s++ - '0');
    *out = v;
    return 0;
}
/* whole=1: omit off/len so peer may send whole file; whole=0: explicit chunk. */
static int repo_recv_piece(u32 ip, const char *file, u32 off, u32 want, int whole,
                           u8 *data, u32 *dlen, u32 *fsize, int *mode_chunk) {
    char req[160];
    u8 buf[1400];
    u32 got = 0;
    int m = 0, i, tries;
    const char *s;
    char nb[12];
    *dlen = 0;
    if (fsize) *fsize = 0;
    if (mode_chunk) *mode_chunk = 0;
    s = "IR01G\nfile=";
    while (*s) req[m++] = *s++;
    s = file;
    while (*s) req[m++] = *s++;
    if (!whole) {
        s = "\noff=";
        while (*s) req[m++] = *s++;
        itoa_u(off, nb);
        s = nb;
        while (*s) req[m++] = *s++;
        s = "\nlen=";
        while (*s) req[m++] = *s++;
        itoa_u(want ? want : REPO_CHUNK, nb);
        s = nb;
        while (*s) req[m++] = *s++;
    }
    if (repo_invite[0]) {
        s = "\ninvite=";
        while (*s) req[m++] = *s++;
        s = repo_invite;
        while (*s) req[m++] = *s++;
    }
    req[m++] = '\n';
    req[m] = 0;
    for (tries = 0; tries < 4; tries++) {
        net_udp_send(ip, repo_udp_port, repo_udp_port, (u8 *)req, (u32)m);
        for (i = 0; i < 40; i++) {
            u32 sip = 0;
            if (!net_udp_recv(repo_udp_port, buf, 1399, &got, &sip) || !got) continue;
            if (sip != ip) {
                repo_handle(buf, got, sip);
                continue;
            }
            if (got >= 5 && buf[0] == 'I' && buf[4] == 'E') return -1;
            if (got >= 5 && buf[0] == 'I' && buf[4] == 'D') {
                char msg[200], sz[16], of[16], ln[16], md[12];
                u32 hdr = 0, psz = 0, poff = 0, plen = 0;
                while (hdr + 1 < got && !(buf[hdr] == '\n' && buf[hdr + 1] == '\n')) hdr++;
                if (hdr + 1 >= got) return -1;
                mem_copy(msg, buf, hdr < 199 ? hdr : 199);
                msg[hdr < 199 ? hdr : 199] = 0;
                field_get(msg, "size", sz, 16);
                field_get(msg, "off", of, 16);
                field_get(msg, "len", ln, 16);
                field_get(msg, "mode", md, 12);
                repo_parse_u32(sz, &psz);
                repo_parse_u32(of, &poff);
                repo_parse_u32(ln, &plen);
                if (fsize) *fsize = psz;
                if (!whole && poff != off) continue;
                if (mode_chunk) *mode_chunk = streq(md, "chunk") || (psz && plen < psz);
                hdr += 2;
                if (want && plen > want) plen = want;
                if (hdr + plen > got) plen = got - hdr;
                mem_copy(data, buf + hdr, plen);
                *dlen = plen;
                return 0;
            }
            repo_handle(buf, got, sip);
        }
    }
    return -1;
}
static int repo_get_file(u32 ip, const char *file, const char *dest_dir, const char *as_name) {
    char path[160], name[48];
    u8 chunk[REPO_WHOLE_MAX + 4];
    u32 fsize = 0, off = 0, got = 0;
    int n, need_chunk = 0;
    const char *s;
    if (!ip || !file || !file[0]) return -1;
    repo_dl_default();
    copy_z(name, 48, as_name && as_name[0] ? as_name : file);
    {
        const char *d = dest_dir && dest_dir[0] ? dest_dir : repo_dl;
        n = 0;
        while (d[n] && n < 100) {
            path[n] = d[n];
            n++;
        }
        if (n && path[n - 1] != '/' && n + 1 < 160) path[n++] = '/';
        s = name;
        while (*s && n < 150) path[n++] = *s++;
        path[n] = 0;
    }
    ifs_mkdir(dest_dir && dest_dir[0] ? dest_dir : repo_dl);
    /* Default: ask for whole file. Peer chunks automatically if too large. */
    if (repo_recv_piece(ip, file, 0, REPO_WHOLE_MAX, 1, chunk, &got, &fsize, &need_chunk)) {
        eko("repo get fail");
        return -1;
    }
    if (!fsize) {
        eko("empty");
        return -1;
    }
    if (!need_chunk && got >= fsize) {
        if (ifs_save(path, chunk, fsize)) {
            eko("save fail");
            return -1;
        }
        prints("saved ");
        prints(path);
        prints(" ");
        {
            char nb[16];
            itoa_u(fsize, nb);
            prints(nb);
            eko(" bytes whole");
        }
        return 0;
    }
    /* Chunked path — peer (or file size) requires pieces */
    if (ifs_fill(path, fsize)) {
        ifs_del(path);
        if (ifs_fill(path, fsize)) {
            eko("save fail");
            return -1;
        }
    }
    if (got) {
        if (ifs_write_range(path, chunk, got, 0)) {
            eko("write fail");
            return -1;
        }
        off = got;
    }
    while (off < fsize) {
        u32 need = fsize - off;
        if (need > REPO_CHUNK) need = REPO_CHUNK;
        if (repo_recv_piece(ip, file, off, need, 0, chunk, &got, 0, 0) || !got) {
            eko("repo get fail");
            return -1;
        }
        if (ifs_write_range(path, chunk, got, off)) {
            eko("write fail");
            return -1;
        }
        off += got;
        if (!got) break;
    }
    prints("saved ");
    prints(path);
    prints(" ");
    {
        char nb[16];
        itoa_u(fsize, nb);
        prints(nb);
        eko(" bytes chunked");
    }
    return 0;
}
static int repo_copy_file(const char *src, const char *dest, u32 total) {
    u8 buf[REPO_CHUNK + 4];
    u32 off = 0, got = 0;
    if (ifs_fill(dest, total)) {
        /* if fill fails, try single-shot for smaller files */
        if (total <= REPO_CHUNK) {
            if (ifs_read(src, buf, REPO_CHUNK, &got)) return -1;
            return ifs_save(dest, buf, got);
        }
        return -1;
    }
    while (off < total) {
        u32 need = total - off;
        if (need > REPO_CHUNK) need = REPO_CHUNK;
        if (ifs_read_range(src, buf, need, off, &got) || !got) return -1;
        if (ifs_write_range(dest, buf, got, off)) return -1;
        off += got;
    }
    return 0;
}
int repo_cmd(const char *rest) {
    char a[24], b[80], c[80], d[80];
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
    while (*p && i < 79) d[i++] = *p++;
    d[i] = 0;
    repo_load_port();

    if (!a[0] || streq(a, "status") || streq(a, "help")) {
        eko("infinit repo p2p");
        prints("name ");
        eko(repo_name[0] ? repo_name : "repo");
        prints("host ");
        eko(repo_host ? "on" : "off");
        prints("stealth ");
        eko(repo_stealth ? "on" : "off");
        prints("dir ");
        repo_dl_default();
        eko(repo_dl);
        if (repo_pool_name[0]) {
            prints("pool ");
            prints(repo_pool_name);
            prints(" ");
            eko(repo_pool_pub ? "public" : "private");
        }
        {
            char pb[8];
            prints("port ");
            itoa_u(repo_udp_port, pb);
            eko(pb);
        }
        eko("repo name|publish|host|stealth|invite|join|pool|search|get|to|port");
        eko("repo port NUMBER   main port is 7422. both machines use one number");
        eko("repo port main   returns to 7422");
        eko("repo site host|put|list");
        eko("marts list|add  (optional public pool marketplace)");
        eko("clank p2p://user/page  pool://pool/user/page  site user");
        return 0;
    }
    if (streq(a, "site")) {
        return site_cmd(b, c, d);
    }
    if (streq(a, "name")) {
        if (!b[0]) {
            eko("repo name NAME");
            return -1;
        }
        copy_z(repo_name, 40, b);
        repo_save_cfg();
        eko("ok");
        return 0;
    }
    if (streq(a, "port")) {
        u16 p;
        char pb[8];
        if (!b[0]) {
            prints("port ");
            itoa_u(repo_udp_port, pb);
            eko(pb);
            return 0;
        }
        if (parse_port(b, &p)) {
            eko("repo port NUMBER");
            eko("main port is 7422");
            return -1;
        }
        repo_udp_port = p;
        repo_store_port();
        prints("port ");
        itoa_u(repo_udp_port, pb);
        eko(pb);
        return 0;
    }
    if (streq(a, "to") || streq(a, "dir") || streq(a, "download")) {
        if (!b[0]) {
            repo_dl_default();
            prints("dir ");
            eko(repo_dl);
            return 0;
        }
        if (streq(b, "set") && c[0]) copy_z(repo_dl, 120, c);
        else copy_z(repo_dl, 120, b);
        ifs_mkdir(repo_dl);
        repo_save_cfg();
        prints("dir ");
        eko(repo_dl);
        return 0;
    }
    if (streq(a, "publish") || streq(a, "put") || streq(a, "add")) {
        char src[120], dest[160], base[48];
        u32 fsize = 0;
        int k = 0, last = 0;
        if (!b[0]) {
            eko("repo publish path");
            return -1;
        }
        copy_z(src, 120, b);
        while (src[k]) {
            if (src[k] == '/') last = k + 1;
            k++;
        }
        copy_z(base, 48, src + last);
        if (!base[0]) {
            eko("bad name");
            return -1;
        }
        if (ifs_stat(src, &fsize) || !fsize) {
            eko("no file");
            return -1;
        }
        repo_ensure();
        repo_path(dest, 160, "public/");
        {
            int n = 0;
            const char *s;
            while (dest[n]) n++;
            s = base;
            while (*s) dest[n++] = *s++;
            dest[n] = 0;
        }
        if (repo_copy_file(src, dest, fsize)) {
            eko("publish fail");
            return -1;
        }
        repo_manifest_add(base, fsize);
        repo_host = 1;
        repo_on = 1;
        repo_save_cfg();
        if (!repo_stealth) repo_announce();
        prints("published ");
        prints(base);
        prints(" ");
        {
            char nb[16];
            itoa_u(fsize, nb);
            prints(nb);
            eko(fsize <= REPO_WHOLE_MAX ? " bytes (whole)" : " bytes (chunk)");
        }
        return 0;
    }
    if (streq(a, "unpublish") || streq(a, "rm")) {
        char dest[160];
        int n = 0;
        const char *s;
        if (!b[0]) {
            eko("repo unpublish name");
            return -1;
        }
        repo_path(dest, 160, "public/");
        while (dest[n]) n++;
        s = b;
        while (*s) dest[n++] = *s++;
        dest[n] = 0;
        ifs_del(dest);
        eko("ok");
        return 0;
    }
    if (streq(a, "host")) {
        if (streq(b, "off")) {
            repo_host = 0;
            repo_save_cfg();
            eko("host off");
        } else {
            repo_host = 1;
            repo_on = 1;
            repo_load_cfg();
            repo_scan_public();
            repo_save_cfg();
            if (!repo_stealth) repo_announce();
            eko("host on");
        }
        return 0;
    }
    if (streq(a, "stealth") || streq(a, "hide") || streq(a, "private") ||
        streq(a, "undiscoverable")) {
        if (streq(b, "off") || streq(b, "public") || streq(b, "discoverable")) {
            repo_stealth = 0;
            eko("stealth off");
            if (repo_host) repo_announce();
        } else {
            repo_stealth = 1;
            eko("stealth on");
            eko("not discoverable — join/invite or known IP only");
        }
        repo_save_cfg();
        return 0;
    }
    if (streq(a, "invite")) {
        if (!b[0]) {
            if (repo_invite[0]) {
                prints("invite ");
                eko(repo_invite);
            } else eko("invite none");
            return 0;
        }
        if (streq(b, "off") || streq(b, "clear") || streq(b, "none")) {
            repo_invite[0] = 0;
            eko("invite off");
        } else {
            copy_z(repo_invite, 32, b);
            prints("invite ");
            eko(repo_invite);
        }
        repo_save_cfg();
        return 0;
    }
    if (streq(a, "join")) {
        u32 ip;
        char out[120];
        int m = 0;
        const char *s;
        if (!b[0]) {
            eko("repo join IP [invite]");
            return -1;
        }
        ip = parse_ip(b);
        if (!ip) {
            eko("bad ip");
            return -1;
        }
        pool_touch("peer", ip, 1);
        if (c[0]) copy_z(repo_invite, 32, c);
        s = "IR01J\nname=";
        while (*s) out[m++] = *s++;
        s = repo_name[0] ? repo_name : "peer";
        while (*s) out[m++] = *s++;
        if (repo_invite[0] || c[0]) {
            s = "\ninvite=";
            while (*s) out[m++] = *s++;
            s = c[0] ? c : repo_invite;
            while (*s) out[m++] = *s++;
        }
        out[m++] = '\n';
        out[m] = 0;
        net_udp_send(ip, repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
        repo_on = 1;
        repo_save_cfg();
        eko("joined");
        return 0;
    }
    if (streq(a, "pool")) {
        int i;
        if (!b[0] || streq(b, "status") || streq(b, "peers")) {
            if (repo_pool_name[0]) {
                prints("pool ");
                prints(repo_pool_name);
                prints(" ");
                eko(repo_pool_pub ? "public" : "private");
            } else eko("pool none (optional)");
            for (i = 0; i < npool; i++) {
                char ipb[24];
                if (!pool[i].ip) continue;
                prints("  ");
                prints(pool[i].name);
                prints(" ");
                ip_dots(pool[i].ip, ipb);
                if (pool[i].stealth) prints(" stealth");
                eko(ipb);
            }
            return 0;
        }
        if (streq(b, "name")) {
            if (!c[0]) {
                eko("repo pool name NAME");
                return -1;
            }
            copy_z(repo_pool_name, 40, c);
            repo_pool_admin = 1; /* creator administers the pool */
            if (!repo_pool_engine[0]) copy_z(repo_pool_engine, 32, "default");
            repo_save_cfg();
            if (repo_pool_pub) marts_announce();
            prints("pool ");
            eko(repo_pool_name);
            return 0;
        }
        if (streq(b, "public")) {
            repo_pool_pub = 1;
            repo_pool_admin = 1;
            if (!repo_pool_engine[0]) copy_z(repo_pool_engine, 32, "default");
            repo_save_cfg();
            marts_announce();
            eko("pool public");
            return 0;
        }
        if (streq(b, "private")) {
            repo_pool_pub = 0;
            repo_save_cfg();
            eko("pool private");
            return 0;
        }
        if (streq(b, "admin")) {
            if (streq(c, "off")) {
                repo_pool_admin = 0;
                eko("pool admin off");
            } else {
                repo_pool_admin = 1;
                if (!repo_pool_name[0]) copy_z(repo_pool_name, 40, "pool");
                eko("pool admin on");
            }
            repo_save_cfg();
            return 0;
        }
        if (streq(b, "engine")) {
            if (!repo_pool_admin && c[0] && !streq(c, "status")) {
                eko("need pool admin");
                return -1;
            }
            if (!c[0] || streq(c, "status")) {
                prints("engine ");
                eko(repo_pool_engine[0] ? repo_pool_engine : "default");
                return 0;
            }
            if (streq(c, "default") || streq(c, "on")) copy_z(repo_pool_engine, 32, "default");
            else if (streq(c, "off") || streq(c, "none")) copy_z(repo_pool_engine, 32, "off");
            else copy_z(repo_pool_engine, 32, c);
            repo_save_cfg();
            prints("engine ");
            eko(repo_pool_engine);
            return 0;
        }
        if (streq(b, "clear") || streq(b, "none") || streq(b, "off")) {
            repo_pool_name[0] = 0;
            repo_pool_pub = 0;
            repo_pool_admin = 0;
            repo_save_cfg();
            eko("pool none");
            return 0;
        }
        if (streq(b, "add") && c[0]) {
            u32 ip = parse_ip(c);
            if (!ip) {
                eko("bad ip");
                return -1;
            }
            pool_touch(d[0] ? d : "peer", ip, 0);
            repo_save_cfg();
            eko("ok");
            return 0;
        }
        eko("repo pool [name|public|private|admin|engine|add IP|clear]");
        return -1;
    }
    if (streq(a, "search") || streq(a, "find")) {
        repo_on = 1;
        repo_load_cfg();
        eko("search");
        repo_query_pool(b[0] ? b : "");
        {
            int w;
            for (w = 0; w < 30; w++) repo_poll();
        }
        return 0;
    }
    if (streq(a, "get") || streq(a, "download") || streq(a, "dl")) {
        /* repo get file [from IP] [to dir] [as name] */
        char file[48], ip[24], dir[80], as[48];
        u32 tip = 0;
        int j;
        file[0] = ip[0] = dir[0] = as[0] = 0;
        copy_z(file, 48, b);
        if (streq(c, "from") || streq(c, "at") || streq(c, "@")) {
            copy_z(ip, 24, d);
        } else if (c[0] && (c[0] >= '0' && c[0] <= '9')) {
            copy_z(ip, 24, c);
            if (streq(d, "to") || startswith(d, "to")) {
                /* d is "to" only — need more parse; simplify: get FILE IP */
            } else if (d[0]) copy_z(dir, 80, d);
        } else if (streq(c, "to")) {
            copy_z(dir, 80, d);
        } else if (c[0]) copy_z(dir, 80, c);
        if (ip[0]) tip = parse_ip(ip);
        if (!tip) {
            /* pick first pool peer that recently answered / any pool */
            for (j = 0; j < npool; j++)
                if (pool[j].ip) {
                    tip = pool[j].ip;
                    break;
                }
        }
        if (!file[0]) {
            eko("repo get FILE [IP] [to DIR]");
            return -1;
        }
        if (!tip) {
            eko("no peer — repo search or repo join IP");
            return -1;
        }
        repo_on = 1;
        if (repo_get_file(tip, file, dir[0] ? dir : 0, as[0] ? as : 0)) return -1;
        return 0;
    }
    if (streq(a, "list") || streq(a, "ls")) {
        char path[140];
        repo_path(path, 140, "public");
        ifs_list(path);
        return 0;
    }
    if (streq(a, "on")) {
        repo_on = 1;
        repo_load_cfg();
        eko("repo on");
        return 0;
    }
    if (streq(a, "off")) {
        repo_on = 0;
        repo_host = 0;
        eko("repo off");
        return 0;
    }
    eko("repo help");
    return -1;
}
/* ── P2P sites (HTML / TPL) on LAN + poolnet ── */
static void site_home(char *o, int cap, const char *leaf) {
    const char *u = os_user();
    int n = 0;
    const char *s = "users/";
    while (*s && n + 1 < cap) o[n++] = *s++;
    if (!u || !u[0]) u = "root";
    while (*u && n + 1 < cap) o[n++] = *u++;
    s = "/site";
    while (*s && n + 1 < cap) o[n++] = *s++;
    if (leaf && leaf[0]) {
        if (n + 1 < cap) o[n++] = '/';
        while (*leaf && n + 1 < cap) o[n++] = *leaf++;
    }
    o[n] = 0;
}
static void site_touch(const char *site, u32 ip) {
    int i, free_i = -1;
    if (!site || !site[0] || !ip) return;
    for (i = 0; i < SITE_PEER_MAX; i++) {
        if (!sites[i].site[0]) {
            if (free_i < 0) free_i = i;
            continue;
        }
        if (streq(sites[i].site, site) || sites[i].ip == ip) {
            copy_z(sites[i].site, 40, site);
            sites[i].ip = ip;
            sites[i].seen = repo_tick;
            return;
        }
    }
    if (free_i < 0) free_i = 0;
    copy_z(sites[free_i].site, 40, site);
    sites[free_i].ip = ip;
    sites[free_i].seen = repo_tick;
    if (free_i >= nsites) nsites = free_i + 1;
}
static int site_find_ip(const char *site, u32 *ip) {
    int i;
    for (i = 0; i < SITE_PEER_MAX; i++)
        if (sites[i].site[0] && streq(sites[i].site, site) && sites[i].ip) {
            if (ip) *ip = sites[i].ip;
            return 0;
        }
    return -1;
}
/* Smarter than DNS: exact → prefix → substring; optional pool hint. */
static int site_fuzzy(const char *want, char *out_site, int scap, u32 *ip, const char *pool_hint) {
    int i, best = -1, best_score = 0;
    if (!want || !want[0]) return -1;
    for (i = 0; i < SITE_PEER_MAX; i++) {
        int score = 0;
        if (!sites[i].site[0] || !sites[i].ip) continue;
        if (streq(sites[i].site, want)) score = 100;
        else if (startswith(sites[i].site, want)) score = 80;
        else if (name_has(sites[i].site, want)) score = 50;
        else continue;
        if (pool_hint && pool_hint[0]) {
            int mi = mart_find(pool_hint);
            if (mi >= 0 && marts[mi].ip == sites[i].ip) score += 20;
        }
        if (score > best_score) {
            best_score = score;
            best = i;
        }
    }
    /* Also match mart host names as sites */
    for (i = 0; i < MARTS_MAX; i++) {
        int score = 0;
        if (!marts[i].pool[0] || !marts[i].ip || !marts[i].pub) continue;
        if (streq(marts[i].host, want)) score = 70;
        else if (startswith(marts[i].host, want)) score = 55;
        else if (name_has(marts[i].host, want)) score = 40;
        else if (streq(marts[i].pool, want)) score = 60;
        else if (name_has(marts[i].pool, want)) score = 35;
        else continue;
        if (pool_hint && pool_hint[0] && streq(marts[i].pool, pool_hint)) score += 25;
        if (score > best_score) {
            best_score = score;
            if (ip) *ip = marts[i].ip;
            if (out_site) copy_z(out_site, scap, marts[i].host[0] ? marts[i].host : want);
            best = -2; /* mart hit already filled */
        }
    }
    if (best >= 0) {
        if (ip) *ip = sites[best].ip;
        if (out_site) copy_z(out_site, scap, sites[best].site);
        return 0;
    }
    if (best == -2) return 0;
    return -1;
}
static int engine_on(void) {
    if (!repo_pool_engine[0] || streq(repo_pool_engine, "default")) return 1;
    if (streq(repo_pool_engine, "off") || streq(repo_pool_engine, "none")) return 0;
    return 1; /* custom still answers default index search */
}
static void site_search_reply(u32 sip, const char *q) {
    char out[200];
    int m = 0;
    const char *s, *u = os_user();
    char path[140];
    u32 dummy = 0;
    if (!site_host || !engine_on() || !sip) return;
    /* Hit if query matches our username or any file in site/ */
    if (q && q[0] && u && u[0] && !name_has(u, q) && !streq(u, q)) {
        /* check index exists at least */
        site_home(path, 140, "index.html");
        if (ifs_stat(path, &dummy)) {
            site_home(path, 140, "index.tpl");
            if (ifs_stat(path, &dummy)) return;
        }
        /* still announce if query empty or matches loosely */
        if (q[0] && !name_has(u, q) && !startswith(u, q)) return;
    }
    s = "IS01H\nsite=";
    while (*s) out[m++] = *s++;
    s = u && u[0] ? u : "site";
    while (*s) out[m++] = *s++;
    if (repo_pool_name[0]) {
        s = "\npool=";
        while (*s) out[m++] = *s++;
        s = repo_pool_name;
        while (*s) out[m++] = *s++;
    }
    s = "\npath=index.html\ntitle=";
    while (*s) out[m++] = *s++;
    s = u && u[0] ? u : "site";
    while (*s) out[m++] = *s++;
    s = "\nip=";
    while (*s) out[m++] = *s++;
    {
        char ipb[24];
        ip_dots(net_ip(), ipb);
        s = ipb;
        while (*s) out[m++] = *s++;
    }
    out[m++] = '\n';
    out[m] = 0;
    net_udp_send(sip, SITE_UDP, SITE_UDP, (u8 *)out, (u32)m);
}
static void site_expand_tpl(const char *in, char *out, int cap) {
    int n = 0;
    if (!in) in = "";
    while (*in && n + 1 < cap) {
        if (*in == '$') {
            char nm[32];
            int k = 0;
            const char *v;
            in++;
            while (((*in >= 'A' && *in <= 'Z') || (*in >= 'a' && *in <= 'z') ||
                    (*in >= '0' && *in <= '9') || *in == '_') &&
                   k < 31)
                nm[k++] = *in++;
            nm[k] = 0;
            v = os_var(nm);
            while (*v && n + 1 < cap) out[n++] = *v++;
            continue;
        }
        out[n++] = *in++;
    }
    out[n] = 0;
}
static void site_announce(void) {
    char out[120], ipb[24];
    int m = 0;
    const char *s, *u = os_user();
    if (!site_host || !net_up()) return;
    s = "IS01A\nsite=";
    while (*s) out[m++] = *s++;
    s = u && u[0] ? u : "site";
    while (*s) out[m++] = *s++;
    s = "\nip=";
    while (*s) out[m++] = *s++;
    ip_dots(net_ip(), ipb);
    s = ipb;
    while (*s) out[m++] = *s++;
    out[m++] = '\n';
    out[m] = 0;
    net_udp_bcast(SITE_UDP, SITE_UDP, (u8 *)out, (u32)m);
    {
        int i;
        for (i = 0; i < npool; i++)
            if (pool[i].ip) net_udp_send(pool[i].ip, SITE_UDP, SITE_UDP, (u8 *)out, (u32)m);
        for (i = 0; i < MARTS_MAX; i++)
            if (marts[i].ip && marts[i].pub)
                net_udp_send(marts[i].ip, SITE_UDP, SITE_UDP, (u8 *)out, (u32)m);
    }
}
static int site_load_page(const char *rel, u8 *out, u32 cap, u32 *got, char *ctype, int ctcap) {
    char path[160], alt[160];
    u8 *raw = SITE_BUF;
    u32 n = 0;
    int is_tpl = 0, k = 0;
    const char *s = rel && rel[0] ? rel : "index.html";
    if (got) *got = 0;
    if (ctype && ctcap) copy_z(ctype, ctcap, "html");
    site_home(path, 160, s);
    if (ifs_read(path, raw, SITE_MAX - 1, &n)) {
        if (!rel || !rel[0] || streq(rel, "/") || streq(rel, "index") || streq(rel, "index.html")) {
            site_home(alt, 160, "index.tpl");
            if (!ifs_read(alt, raw, SITE_MAX - 1, &n)) is_tpl = 1;
            else {
                site_home(alt, 160, "index.html");
                if (ifs_read(alt, raw, SITE_MAX - 1, &n)) return -1;
            }
        } else {
            site_home(alt, 160, s);
            while (alt[k]) k++;
            if (k > 5 && alt[k - 5] == '.') {
                alt[k - 4] = 't';
                alt[k - 3] = 'p';
                alt[k - 2] = 'l';
                alt[k - 1] = 0;
                if (ifs_read(alt, raw, SITE_MAX - 1, &n)) return -1;
                is_tpl = 1;
            } else return -1;
        }
    } else {
        while (s[k]) k++;
        if (k > 4 && s[k - 4] == '.' && s[k - 3] == 't' && s[k - 2] == 'p' && s[k - 1] == 'l')
            is_tpl = 1;
    }
    raw[n] = 0;
    if (is_tpl) {
        if (ctype) copy_z(ctype, ctcap, "tpl");
        site_expand_tpl((char *)raw, (char *)out, (int)cap);
        {
            u32 i = 0;
            while (out[i]) i++;
            if (got) *got = i;
        }
    } else {
        if (n >= cap) n = cap - 1;
        mem_copy(out, raw, n);
        out[n] = 0;
        if (got) *got = n;
    }
    return 0;
}
static void site_handle(const u8 *pay, u32 n, u32 sip) {
    char msg[400], site[40], path[80], ipb[24];
    if (n < 5 || n >= 400) return;
    mem_copy(msg, pay, n);
    msg[n] = 0;
    if (!startswith(msg, "IS01")) return;
    field_get(msg, "site", site, 40);
    field_get(msg, "ip", ipb, 24);
    if (msg[4] == 'A') {
        u32 tip = ipb[0] ? parse_ip(ipb) : sip;
        if (site[0] && tip) site_touch(site, tip);
        return;
    }
    if (msg[4] == 'Q') {
        if (site_host && sip) site_announce();
        return;
    }
    if (msg[4] == 'S') {
        /* Poolnet search engine query */
        char q[80];
        field_get(msg, "q", q, 80);
        site_search_reply(sip, q);
        return;
    }
    if (msg[4] == 'H') {
        char title[48], poolnm[40], spath[80];
        field_get(msg, "title", title, 48);
        field_get(msg, "pool", poolnm, 40);
        field_get(msg, "path", spath, 80);
        {
            u32 tip = ipb[0] ? parse_ip(ipb) : sip;
            if (site[0] && tip) site_touch(site, tip);
            prints("hit ");
            if (poolnm[0]) {
                prints(poolnm);
                prints("/");
            }
            prints(site[0] ? site : "?");
            if (spath[0]) {
                prints("/");
                prints(spath);
            }
            if (title[0]) {
                prints("  ");
                prints(title);
            }
            putc('\n');
        }
        return;
    }
    if (msg[4] == 'G') {
        char out[1400], ctype[12];
        u8 *body = SITE_BUF + SITE_MAX; /* second staging area */
        u32 got = 0;
        int m = 0;
        const char *s, *u = os_user();
        if (!site_host) return;
        field_get(msg, "path", path, 80);
        /* only serve our own site name */
        if (site[0] && u && u[0] && !streq(site, u)) return;
        if (site_load_page(path, body, SITE_MAX, &got, ctype, 12)) {
            s = "IS01E\nerr=missing\n";
            while (*s) out[m++] = *s++;
            out[m] = 0;
            if (sip) net_udp_send(sip, SITE_UDP, SITE_UDP, (u8 *)out, (u32)m);
            return;
        }
        /* chunk if needed */
        {
            u32 off = 0, send;
            char off_s[16], len_s[16];
            field_get(msg, "off", off_s, 16);
            field_get(msg, "len", len_s, 16);
            if (off_s[0]) {
                const char *t = off_s;
                off = 0;
                while (*t >= '0' && *t <= '9') off = off * 10 + (u32)(*t++ - '0');
            }
            send = got > off ? got - off : 0;
            if (len_s[0]) {
                u32 want = 0;
                const char *t = len_s;
                while (*t >= '0' && *t <= '9') want = want * 10 + (u32)(*t++ - '0');
                if (want && send > want) send = want;
            }
            if (send > 1100) send = 1100;
            s = "IS01D\nsite=";
            while (*s) out[m++] = *s++;
            s = u && u[0] ? u : "site";
            while (*s) out[m++] = *s++;
            s = "\npath=";
            while (*s) out[m++] = *s++;
            s = path[0] ? path : "index.html";
            while (*s) out[m++] = *s++;
            s = "\nctype=";
            while (*s) out[m++] = *s++;
            s = ctype;
            while (*s) out[m++] = *s++;
            s = "\nsize=";
            while (*s) out[m++] = *s++;
            {
                char nb[12];
                itoa_u(got, nb);
                s = nb;
                while (*s) out[m++] = *s++;
            }
            s = "\noff=";
            while (*s) out[m++] = *s++;
            {
                char nb[12];
                itoa_u(off, nb);
                s = nb;
                while (*s) out[m++] = *s++;
            }
            s = "\nlen=";
            while (*s) out[m++] = *s++;
            {
                char nb[12];
                itoa_u(send, nb);
                s = nb;
                while (*s) out[m++] = *s++;
            }
            s = "\n\n";
            while (*s) out[m++] = *s++;
            if (send && m + (int)send < 1390) {
                mem_copy(out + m, body + off, send);
                m += (int)send;
            }
            if (sip) net_udp_send(sip, SITE_UDP, SITE_UDP, (u8 *)out, (u32)m);
        }
        return;
    }
}
static int site_fetch_from(u32 ip, const char *site, const char *rel, u8 *out, u32 cap, u32 *got) {
    char req[120];
    u8 buf[1400];
    u32 total = 0, off = 0, g = 0;
    int m = 0, i, tries;
    const char *s;
    char path[80];
    copy_z(path, 80, rel && rel[0] ? rel : "index.html");
    *got = 0;
    /* first request whole / first chunk */
    for (;;) {
        m = 0;
        s = "IS01G\nsite=";
        while (*s) req[m++] = *s++;
        s = site;
        while (*s) req[m++] = *s++;
        s = "\npath=";
        while (*s) req[m++] = *s++;
        s = path;
        while (*s) req[m++] = *s++;
        if (off) {
            char nb[12];
            s = "\noff=";
            while (*s) req[m++] = *s++;
            itoa_u(off, nb);
            s = nb;
            while (*s) req[m++] = *s++;
            s = "\nlen=1100";
            while (*s) req[m++] = *s++;
        }
        req[m++] = '\n';
        req[m] = 0;
        g = 0;
        for (tries = 0; tries < 4; tries++) {
            net_udp_send(ip, SITE_UDP, SITE_UDP, (u8 *)req, (u32)m);
            for (i = 0; i < 40; i++) {
                u32 sip = 0;
                if (!net_udp_recv(SITE_UDP, buf, 1399, &g, &sip) || !g) continue;
                if (sip != ip) {
                    site_handle(buf, g, sip);
                    continue;
                }
                if (g >= 5 && buf[4] == 'E') return -1;
                if (g >= 5 && buf[4] == 'D') {
                    char hdr[200], sz[16], of[16], ln[16];
                    u32 h = 0, psz = 0, poff = 0, plen = 0;
                    while (h + 1 < g && !(buf[h] == '\n' && buf[h + 1] == '\n')) h++;
                    if (h + 1 >= g) return -1;
                    mem_copy(hdr, buf, h < 199 ? h : 199);
                    hdr[h < 199 ? h : 199] = 0;
                    field_get(hdr, "size", sz, 16);
                    field_get(hdr, "off", of, 16);
                    field_get(hdr, "len", ln, 16);
                    {
                        const char *t;
                        t = sz;
                        while (*t >= '0' && *t <= '9') psz = psz * 10 + (u32)(*t++ - '0');
                        t = of;
                        while (*t >= '0' && *t <= '9') poff = poff * 10 + (u32)(*t++ - '0');
                        t = ln;
                        while (*t >= '0' && *t <= '9') plen = plen * 10 + (u32)(*t++ - '0');
                    }
                    h += 2;
                    if (poff != off) continue;
                    if (h + plen > g) plen = g - h;
                    if (off + plen > cap) plen = cap - off;
                    mem_copy(out + off, buf + h, plen);
                    if (!total) total = psz ? psz : plen;
                    off += plen;
                    if (off >= total || off >= cap || !plen) {
                        *got = off;
                        if (off < cap) out[off] = 0;
                        return 0;
                    }
                    break;
                }
            }
            if (off && off < total) break; /* next chunk */
        }
        if (!off) return -1;
        if (off >= total) {
            *got = off;
            return 0;
        }
    }
}
/* Lazy / smarter-than-DNS resolve into canonical p2p URL pieces. */
static void site_discover(void) {
    char q[40];
    int m = 0, i, w;
    const char *s = "IS01Q\n\n";
    while (*s) q[m++] = *s++;
    if (!net_up()) return;
    net_udp_bcast(SITE_UDP, SITE_UDP, (u8 *)q, (u32)m);
    for (i = 0; i < npool; i++)
        if (pool[i].ip) net_udp_send(pool[i].ip, SITE_UDP, SITE_UDP, (u8 *)q, (u32)m);
    for (i = 0; i < MARTS_MAX; i++)
        if (marts[i].ip && marts[i].pub)
            net_udp_send(marts[i].ip, SITE_UDP, SITE_UDP, (u8 *)q, (u32)m);
    for (w = 0; w < 25; w++) {
        u8 b[400];
        u32 g = 0, sip = 0;
        if (net_udp_recv(SITE_UDP, b, 399, &g, &sip) && g) site_handle(b, g, sip);
    }
}
int site_search(const char *query) {
    char out[120];
    int m = 0, i, w;
    const char *s;
    if (!query) query = "";
    eko("poolnet search");
    s = "IS01S\nq=";
    while (*s) out[m++] = *s++;
    s = query;
    while (*s && m < 100) out[m++] = *s++;
    out[m++] = '\n';
    out[m] = 0;
    if (!net_up()) {
        eko("link down");
        return -1;
    }
    net_udp_bcast(SITE_UDP, SITE_UDP, (u8 *)out, (u32)m);
    for (i = 0; i < npool; i++)
        if (pool[i].ip) net_udp_send(pool[i].ip, SITE_UDP, SITE_UDP, (u8 *)out, (u32)m);
    for (i = 0; i < MARTS_MAX; i++)
        if (marts[i].ip && marts[i].pub)
            net_udp_send(marts[i].ip, SITE_UDP, SITE_UDP, (u8 *)out, (u32)m);
    /* also answer locally if we host */
    site_search_reply(net_ip(), query);
    for (w = 0; w < 35; w++) {
        u8 b[400];
        u32 g = 0, sip = 0;
        if (net_udp_recv(SITE_UDP, b, 399, &g, &sip) && g) site_handle(b, g, sip);
    }
    return 0;
}
int site_fetch(const char *url, u8 *buf, u32 cap, u32 *got) {
    char site[40], path[80], poolnm[40], resolved[40];
    u32 ip = 0;
    int i;
    const char *p;
    if (got) *got = 0;
    if (!url || !buf) return -1;
    site[0] = path[0] = poolnm[0] = resolved[0] = 0;
    p = url;
    if (startswith(p, "p2p://")) p += 6;
    else if (startswith(p, "site://")) p += 7;
    else if (startswith(p, "pool://")) {
        p += 7;
        i = 0;
        while (*p && *p != '/' && *p != ' ' && i < 39) poolnm[i++] = *p++;
        poolnm[i] = 0;
        if (*p == '/' || *p == ' ') p++;
    } else if (startswith(p, "site ")) {
        p += 5;
        while (*p == ' ') p++;
    }
    /* Lazy: pool/site or site@pool */
    {
        const char *slash = p, *at = p;
        while (*slash && *slash != '/' && *slash != ' ' && *slash != '@') slash++;
        while (*at && *at != '@') at++;
        if (*at == '@' && !poolnm[0]) {
            i = 0;
            while (p < at && i < 39) site[i++] = *p++;
            site[i] = 0;
            p = at + 1;
            i = 0;
            while (*p && *p != '/' && *p != ' ' && i < 39) poolnm[i++] = *p++;
            poolnm[i] = 0;
            if (*p == '/') p++;
        } else if (*slash == '/' && !poolnm[0]) {
            /* could be pool/site or site/path — prefer site/path if known site */
            char first[40];
            i = 0;
            while (p < slash && i < 39) first[i++] = *p++;
            first[i] = 0;
            p = slash + 1;
            if (site_find_ip(first, 0) == 0) {
                copy_z(site, 40, first);
            } else if (mart_find(first) >= 0) {
                copy_z(poolnm, 40, first);
                i = 0;
                while (*p && *p != '/' && *p != ' ' && i < 39) site[i++] = *p++;
                site[i] = 0;
                if (*p == '/') p++;
            } else {
                /* lazy: prefer site/path */
                copy_z(site, 40, first);
            }
        } else {
            i = 0;
            while (*p && *p != '/' && *p != ' ' && i < 39) site[i++] = *p++;
            site[i] = 0;
            if (*p == '/') p++;
        }
    }
    i = 0;
    while (*p && *p != ' ' && i < 79) path[i++] = *p++;
    path[i] = 0;
    if (!site[0]) return -1;
    if (!path[0]) copy_z(path, 80, "index.html");
    /* Discover then fuzzy-resolve (smarter than DNS) */
    site_discover();
    if (site_find_ip(site, &ip)) {
        if (site_fuzzy(site, resolved, 40, &ip, poolnm[0] ? poolnm : 0) == 0) {
            if (resolved[0]) copy_z(site, 40, resolved);
        }
    }
    if (!ip && poolnm[0]) {
        int mi = mart_find(poolnm);
        if (mi >= 0) ip = marts[mi].ip;
    }
    if (!ip) {
        for (i = 0; i < npool; i++)
            if (pool[i].ip) {
                ip = pool[i].ip;
                break;
            }
    }
    if (!ip) return -1;
    return site_fetch_from(ip, site, path, buf, cap, got);
}
static int site_cmd(const char *a, const char *b, const char *c) {
    if (streq(a, "host")) {
        if (streq(b, "off")) {
            site_host = 0;
            eko("site host off");
        } else {
            char p[140];
            site_home(p, 140, 0);
            ifs_mkdir(p);
            site_host = 1;
            repo_on = 1;
            site_announce();
            eko("site host on");
            eko("put html/tpl in users/<you>/site/");
        }
        return 0;
    }
    if (streq(a, "put") || streq(a, "publish") || streq(a, "add")) {
        char dest[160], base[48];
        u8 *raw = SITE_BUF;
        u32 got = 0, fsize = 0;
        int k = 0, last = 0;
        const char *src = b;
        if (!src || !src[0]) {
            eko("site put path");
            return -1;
        }
        while (src[k]) {
            if (src[k] == '/') last = k + 1;
            k++;
        }
        copy_z(base, 48, src + last);
        if (ifs_stat(src, &fsize) || !fsize || fsize >= SITE_MAX) {
            eko("no file or too large");
            return -1;
        }
        if (ifs_read(src, raw, SITE_MAX - 1, &got)) {
            eko("read fail");
            return -1;
        }
        site_home(dest, 160, 0);
        ifs_mkdir(dest);
        site_home(dest, 160, base);
        if (ifs_save(dest, raw, got)) {
            eko("site put fail");
            return -1;
        }
        site_host = 1;
        repo_on = 1;
        site_announce();
        prints("site ");
        eko(base);
        return 0;
    }
    if (streq(a, "list") || streq(a, "ls")) {
        char p[140];
        int i;
        site_home(p, 140, 0);
        eko("local site");
        ifs_list(p);
        eko("lan/pool sites");
        {
            char q[40];
            int m = 0, w;
            const char *s = "IS01Q\n\n";
            while (*s) q[m++] = *s++;
            if (net_up()) {
                net_udp_bcast(SITE_UDP, SITE_UDP, (u8 *)q, (u32)m);
                for (i = 0; i < npool; i++)
                    if (pool[i].ip) net_udp_send(pool[i].ip, SITE_UDP, SITE_UDP, (u8 *)q, (u32)m);
                for (w = 0; w < 20; w++) {
                    u8 b2[400];
                    u32 g = 0, sip = 0;
                    if (net_udp_recv(SITE_UDP, b2, 399, &g, &sip) && g) site_handle(b2, g, sip);
                }
            }
        }
        for (i = 0; i < SITE_PEER_MAX; i++) {
            char ipb[24];
            if (!sites[i].site[0]) continue;
            prints("  ");
            prints(sites[i].site);
            prints(" ");
            ip_dots(sites[i].ip, ipb);
            eko(ipb);
        }
        return 0;
    }
    eko("site host|put|list");
    return -1;
}
int marts_cmd(const char *rest) {
    char a[24], b[80], c[80];
    const char *p = rest ? rest : "";
    int i, w;
    a[0] = b[0] = c[0] = 0;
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
    while (*p && i < 79) c[i++] = *p++;
    c[i] = 0;
    repo_load_port();

    if (!a[0] || streq(a, "help") || streq(a, "status")) {
        eko("marts  (optional marketplace of named pools)");
        eko("marts list          public pools anyone can see");
        eko("marts add NAME      join a public pool by name");
        eko("marts add NAME IP   join with a known host");
        eko("marts search QUERY  poolnet site search engine");
        if (repo_pool_name[0]) {
            prints("your pool ");
            prints(repo_pool_name);
            prints(" ");
            eko(repo_pool_pub ? "public" : "private");
        }
        return 0;
    }
    if (streq(a, "list") || streq(a, "ls")) {
        repo_on = 1;
        eko("marts public");
        marts_query();
        for (w = 0; w < 25; w++) repo_poll();
        {
            int any = 0;
            for (i = 0; i < MARTS_MAX; i++) {
                char ipb[24];
                if (!marts[i].pool[0] || !marts[i].pub) continue;
                any = 1;
                prints("  ");
                prints(marts[i].pool);
                prints(" ");
                prints(marts[i].host);
                prints(" ");
                ip_dots(marts[i].ip, ipb);
                eko(ipb);
            }
            if (!any) eko("none yet — hosts: repo pool name X / repo pool public");
        }
        return 0;
    }
    if (streq(a, "search") || streq(a, "find")) {
        char q[120];
        int n = 0;
        repo_on = 1;
        if (!b[0]) {
            eko("marts search query");
            return -1;
        }
        while (b[n] && n < 80) {
            q[n] = b[n];
            n++;
        }
        if (c[0] && n < 118) {
            q[n++] = ' ';
            i = 0;
            while (c[i] && n < 119) q[n++] = c[i++];
        }
        q[n] = 0;
        return site_search(q);
    }
    if (streq(a, "add") || streq(a, "join") || streq(a, "use")) {
        int mi;
        u32 tip = 0;
        if (!b[0]) {
            eko("marts add NAME [IP]");
            return -1;
        }
        repo_on = 1;
        if (c[0]) tip = parse_ip(c);
        if (!tip) {
            marts_query();
            for (w = 0; w < 25; w++) repo_poll();
            mi = mart_find(b);
            if (mi < 0) {
                eko("pool not found — try marts list or marts add NAME IP");
                return -1;
            }
            tip = marts[mi].ip;
        } else {
            mart_touch(b, "host", tip, 1);
        }
        copy_z(repo_pool_name, 40, b);
        repo_pool_pub = 1;
        pool_touch(b, tip, 0);
        repo_save_cfg();
        {
            char out[80];
            int m = 0;
            const char *s = "IR01J\nname=";
            while (*s) out[m++] = *s++;
            s = repo_name[0] ? repo_name : "peer";
            while (*s) out[m++] = *s++;
            s = "\npool=";
            while (*s) out[m++] = *s++;
            s = b;
            while (*s) out[m++] = *s++;
            out[m++] = '\n';
            out[m] = 0;
            net_udp_send(tip, repo_udp_port, repo_udp_port, (u8 *)out, (u32)m);
        }
        prints("marts add ");
        eko(b);
        return 0;
    }
    eko("marts list|add");
    return -1;
}
void repo_init(void) {
    repo_host = 0;
    repo_stealth = 0;
    repo_on = 0;
    site_host = 0;
    repo_tick = 0;
    repo_pool_pub = 0;
    repo_pool_admin = 0;
    npool = 0;
    npubs = 0;
    nmarts = 0;
    nsites = 0;
    repo_name[0] = repo_invite[0] = repo_dl[0] = repo_pool_name[0] = 0;
    repo_udp_port = REPO_PORT_MAIN;
    copy_z(repo_pool_engine, 32, "default");
    mem_set(pool, 0, sizeof pool);
    mem_set(pubs, 0, sizeof pubs);
    mem_set(marts, 0, sizeof marts);
    mem_set(sites, 0, sizeof sites);
    copy_z(repo_name, 40, "repo");
}
