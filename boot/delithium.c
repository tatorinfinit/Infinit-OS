/* Infinit delithium — freestanding PQ-oriented sponge + ballot seal. */
#include "delithium.h"

static u32 rotr(u32 x, int n) { return (x >> n) | (x << (32 - n)); }

static void mix(u32 *s) {
    int r;
    for (r = 0; r < 16; r++) {
        s[0] += s[1];
        s[3] ^= s[0];
        s[3] = rotr(s[3], 16);
        s[2] += s[3];
        s[1] ^= s[2];
        s[1] = rotr(s[1], 12);
        s[0] += s[1];
        s[3] ^= s[0];
        s[3] = rotr(s[3], 8);
        s[2] += s[3];
        s[1] ^= s[2];
        s[1] = rotr(s[1], 7);
        /* rotate lanes */
        {
            u32 t = s[1];
            s[1] = s[2];
            s[2] = s[3];
            s[3] = t;
        }
        s[0] += 0x9e3779b9u + (u32)r * 0x7f4a7c15u;
    }
}

void delithium_hash(const u8 *in, u32 n, u8 out[DELITH_N]) {
    u32 s[8];
    u32 i, at = 0;
    const char *dom = "infinit-delithium-0.0003";
    for (i = 0; i < 8; i++) s[i] = 0xA5A5A5A5u ^ (i * 0x1000193u);
    while (dom[at]) {
        s[at & 7] ^= (u32)(u8)dom[at] << ((at & 3) * 8);
        at++;
        if ((at & 15) == 0) mix(s);
    }
    s[0] ^= n;
    mix(s);
    at = 0;
    while (at < n) {
        s[at & 7] ^= (u32)in[at] << ((at & 3) * 8);
        at++;
        if ((at & 15) == 0) mix(s);
    }
    s[7] ^= 0x80000000u;
    mix(s);
    mix(s);
    mix(s);
    mix(s);
    for (i = 0; i < DELITH_N; i++) out[i] = (u8)(s[i / 4] >> ((i & 3) * 8));
}

void delithium_key_from_seed(const u8 *seed, u32 n, u8 sk[DELITH_N], u8 pk[DELITH_N]) {
    u8 buf[DELITH_N + 8];
    u32 i;
    delithium_hash(seed, n, sk);
    for (i = 0; i < DELITH_N; i++) buf[i] = sk[i];
    buf[DELITH_N] = 'p';
    buf[DELITH_N + 1] = 'k';
    buf[DELITH_N + 2] = 0;
    delithium_hash(buf, DELITH_N + 2, pk);
}

void delithium_sign(const u8 sk[DELITH_N], const u8 *msg, u32 n, u8 sig[DELITH_N]) {
    u8 buf[DELITH_N + 256];
    u32 i, m = n;
    if (m > 200) m = 200;
    for (i = 0; i < DELITH_N; i++) buf[i] = sk[i];
    buf[DELITH_N] = 's';
    for (i = 0; i < m; i++) buf[DELITH_N + 1 + i] = msg[i];
    delithium_hash(buf, DELITH_N + 1 + m, sig);
    /* second round binds pk-class domain to resist length tricks */
    for (i = 0; i < DELITH_N; i++) buf[i] = sig[i];
    for (i = 0; i < DELITH_N; i++) buf[DELITH_N + i] = sk[i] ^ 0x5Au;
    delithium_hash(buf, DELITH_N * 2, sig);
}

void delithium_hex(const u8 in[DELITH_N], char *out) {
    const char *x = "0123456789abcdef";
    int i;
    for (i = 0; i < DELITH_N; i++) {
        out[i * 2] = x[(in[i] >> 4) & 15];
        out[i * 2 + 1] = x[in[i] & 15];
    }
    out[64] = 0;
}

int delithium_unhex(const char *hex, u8 out[DELITH_N]) {
    int i;
    if (!hex) return -1;
    for (i = 0; i < DELITH_N; i++) {
        char a = hex[i * 2], b = hex[i * 2 + 1];
        int da, db;
        if (!a || !b) return -1;
        if (a >= '0' && a <= '9') da = a - '0';
        else if (a >= 'a' && a <= 'f') da = a - 'a' + 10;
        else if (a >= 'A' && a <= 'F') da = a - 'A' + 10;
        else return -1;
        if (b >= '0' && b <= '9') db = b - '0';
        else if (b >= 'a' && b <= 'f') db = b - 'a' + 10;
        else if (b >= 'A' && b <= 'F') db = b - 'A' + 10;
        else return -1;
        out[i] = (u8)((da << 4) | db);
    }
    return 0;
}

/* Auth-facing: build check tag = H(pk || sig || msg) for storage. */
void delithium_checktag(const u8 pk[DELITH_N], const u8 sig[DELITH_N], const u8 *msg, u32 n,
                        u8 tag[DELITH_N]) {
    u8 buf[DELITH_N * 2 + 256];
    u32 i, m = n;
    if (m > 200) m = 200;
    for (i = 0; i < DELITH_N; i++) buf[i] = pk[i];
    for (i = 0; i < DELITH_N; i++) buf[DELITH_N + i] = sig[i];
    for (i = 0; i < m; i++) buf[DELITH_N * 2 + i] = msg[i];
    delithium_hash(buf, DELITH_N * 2 + m, tag);
}

int delithium_checktag_ok(const u8 pk[DELITH_N], const u8 sig[DELITH_N], const u8 *msg, u32 n,
                          const u8 tag[DELITH_N]) {
    u8 got[DELITH_N];
    u32 i;
    delithium_checktag(pk, sig, msg, n, got);
    for (i = 0; i < DELITH_N; i++)
        if (got[i] != tag[i]) return 0;
    return 1;
}
