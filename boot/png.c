/* PNG decoder for infinit OS. Inflate is stored, fixed, and dynamic.
   Output is BGRA, one byte each, bottom byte first. No libc. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
void mem_set(void *d, u64 v, u64 n);
void mem_copy(void *d, const void *s, u64 n);

static u32 be32(const u8 *p) {
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | (u32)p[3];
}

struct zsrc {
    const u8 *p;
    u32 n, i, left;
    int crc_left;
};

static int znext(struct zsrc *z) {
    for (;;) {
        if (z->left) {
            if (z->i >= z->n) return -1;
            z->left--;
            if (!z->left) z->crc_left = 4;
            return z->p[z->i++];
        }
        if (z->crc_left) {
            if (z->i + (u32)z->crc_left > z->n) return -1;
            z->i += (u32)z->crc_left;
            z->crc_left = 0;
        }
        if (z->i + 8 > z->n) return -1;
        {
            u32 len = be32(z->p + z->i);
            const u8 *t = z->p + z->i + 4;
            if (t[0] == 'I' && t[1] == 'E' && t[2] == 'N' && t[3] == 'D') return -1;
            if (len > z->n || z->i + 12 < z->i || z->i + 12 + len > z->n) return -1;
            if (!(t[0] == 'I' && t[1] == 'D' && t[2] == 'A' && t[3] == 'T')) {
                z->i += 12 + len;
                continue;
            }
            z->i += 8;
            z->left = len;
            if (!z->left) z->crc_left = 4;
        }
    }
}

struct bits {
    struct zsrc *z;
    u32 acc;
    int nb;
};

static int getbit(struct bits *b) {
    int bit;
    if (!b->nb) {
        int c = znext(b->z);
        if (c < 0) return -1;
        b->acc = (u32)c;
        b->nb = 8;
    }
    bit = (int)(b->acc & 1);
    b->acc >>= 1;
    b->nb--;
    return bit;
}

static int getbits(struct bits *b, int n) {
    int v = 0, i;
    for (i = 0; i < n; i++) {
        int bit = getbit(b);
        if (bit < 0) return -1;
        v |= bit << i;
    }
    return v;
}

struct huff {
    u16 count[16];
    u16 first[16];
    u16 index[16];
    u16 sym[288];
};

static int huff_build(struct huff *h, const u8 *lens, int n) {
    int i, len, code, idx;
    u16 next[16];
    mem_set(h, 0, sizeof *h);
    if (n > 288) return -1;
    for (i = 0; i < n; i++) {
        if (lens[i] > 15) return -1;
        h->count[lens[i]]++;
    }
    h->count[0] = 0;
    code = 0;
    idx = 0;
    for (len = 1; len <= 15; len++) {
        code = (code + h->count[len - 1]) << 1;
        if (code > 65535) return -1;
        h->first[len] = (u16)code;
        h->index[len] = (u16)idx;
        idx += h->count[len];
    }
    for (len = 0; len <= 15; len++) next[len] = h->index[len];
    for (i = 0; i < n; i++) {
        len = lens[i];
        if (!len) continue;
        if (next[len] >= 288) return -1;
        h->sym[next[len]++] = (u16)i;
    }
    return 0;
}

static int huff_dec(struct bits *b, const struct huff *h) {
    int len, code = 0;
    for (len = 1; len <= 15; len++) {
        int bit = getbit(b);
        if (bit < 0) return -1;
        code = (code << 1) | bit;
        if (h->count[len] && code >= h->first[len] &&
            code < h->first[len] + h->count[len])
            return h->sym[h->index[len] + (code - h->first[len])];
    }
    return -1;
}

static const u16 len_base[29] = {
    3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
    35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258
};
static const u8 len_extra[29] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
    3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0
};
static const u16 dist_base[30] = {
    1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
    257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577
};
static const u8 dist_extra[30] = {
    0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6,
    7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13
};
static const u8 clen_order[19] = {
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15
};

static int inflate(struct zsrc *z, u8 *out, u32 cap, u32 *got) {
    struct bits b;
    struct huff lit, dist, cl;
    u8 ll[288], dd[32], cc[19];
    u32 nout = 0;
    int fin = 0;
    b.z = z;
    b.acc = 0;
    b.nb = 0;
    *got = 0;
    {
        int cmf = znext(z);
        int flg = znext(z);
        int cm;
        if (cmf < 0 || flg < 0) return -1;
        cm = cmf & 15;
        if (cm != 8 || (cmf >> 4) > 7) return -1;
        if ((((u32)cmf << 8) | (u32)flg) % 31u) return -1;
        if (flg & 32) {
            int k;
            for (k = 0; k < 4; k++)
                if (znext(z) < 0) return -1;
        }
    }
    while (!fin) {
        int type, sym;
        fin = getbits(&b, 1);
        type = getbits(&b, 2);
        if (fin < 0 || type < 0) return -1;
        if (type == 3) return -1;
        if (type == 0) {
            u32 len, nlen, i;
            int c0, c1, c2, c3;
            b.nb = 0;
            c0 = znext(z);
            c1 = znext(z);
            c2 = znext(z);
            c3 = znext(z);
            if (c0 < 0 || c1 < 0 || c2 < 0 || c3 < 0) return -1;
            len = (u32)c0 | ((u32)c1 << 8);
            nlen = (u32)c2 | ((u32)c3 << 8);
            if ((len ^ 0xffffu) != nlen) return -1;
            for (i = 0; i < len; i++) {
                int c = znext(z);
                if (c < 0 || nout >= cap) return -1;
                out[nout++] = (u8)c;
            }
            continue;
        }
        if (type == 1) {
            int i;
            for (i = 0; i < 144; i++) ll[i] = 8;
            for (; i < 256; i++) ll[i] = 9;
            for (; i < 280; i++) ll[i] = 7;
            for (; i < 288; i++) ll[i] = 8;
            for (i = 0; i < 32; i++) dd[i] = 5;
            if (huff_build(&lit, ll, 288) || huff_build(&dist, dd, 32)) return -1;
        } else {
            int hlit, hdist, hclen, i, nsym, prev;
            hlit = getbits(&b, 5);
            hdist = getbits(&b, 5);
            hclen = getbits(&b, 4);
            if (hlit < 0 || hdist < 0 || hclen < 0) return -1;
            hlit += 257;
            hdist += 1;
            hclen += 4;
            if (hlit > 288 || hdist > 32 || hclen > 19) return -1;
            mem_set(cc, 0, 19);
            for (i = 0; i < hclen; i++) {
                int L = getbits(&b, 3);
                if (L < 0) return -1;
                cc[clen_order[i]] = (u8)L;
            }
            if (huff_build(&cl, cc, 19)) return -1;
            nsym = hlit + hdist;
            mem_set(ll, 0, 288);
            mem_set(dd, 0, 32);
            i = 0;
            prev = 0;
            while (i < nsym) {
                int rep, k;
                sym = huff_dec(&b, &cl);
                if (sym < 0) return -1;
                if (sym < 16) {
                    if (i < hlit) ll[i] = (u8)sym;
                    else dd[i - hlit] = (u8)sym;
                    prev = sym;
                    i++;
                    continue;
                }
                if (sym == 16) {
                    rep = getbits(&b, 2);
                    if (rep < 0) return -1;
                    rep += 3;
                    if (!i) return -1;
                } else if (sym == 17) {
                    rep = getbits(&b, 3);
                    if (rep < 0) return -1;
                    rep += 3;
                    prev = 0;
                } else if (sym == 18) {
                    rep = getbits(&b, 7);
                    if (rep < 0) return -1;
                    rep += 11;
                    prev = 0;
                } else return -1;
                if (i + rep > nsym) return -1;
                for (k = 0; k < rep; k++) {
                    if (i < hlit) ll[i] = (u8)prev;
                    else dd[i - hlit] = (u8)prev;
                    i++;
                }
            }
            if (huff_build(&lit, ll, hlit) || huff_build(&dist, dd, hdist)) return -1;
        }
        for (;;) {
            int length, extra, distv, di;
            u32 from;
            sym = huff_dec(&b, &lit);
            if (sym < 0) return -1;
            if (sym < 256) {
                if (nout >= cap) return -1;
                out[nout++] = (u8)sym;
                continue;
            }
            if (sym == 256) break;
            if (sym > 285) return -1;
            extra = len_extra[sym - 257];
            length = len_base[sym - 257];
            if (extra) {
                int e = getbits(&b, extra);
                if (e < 0) return -1;
                length += e;
            }
            di = huff_dec(&b, &dist);
            if (di < 0 || di > 29) return -1;
            extra = dist_extra[di];
            distv = dist_base[di];
            if (extra) {
                int e = getbits(&b, extra);
                if (e < 0) return -1;
                distv += e;
            }
            if (!distv || (u32)distv > nout) return -1;
            from = nout - (u32)distv;
            while (length--) {
                if (nout >= cap) return -1;
                out[nout++] = out[from++];
            }
        }
    }
    *got = nout;
    return 0;
}

static int paeth(int a, int b, int c) {
    int p = a + b - c;
    int pa = p - a;
    int pb = p - b;
    int pc = p - c;
    if (pa < 0) pa = -pa;
    if (pb < 0) pb = -pb;
    if (pc < 0) pc = -pc;
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
}

/* Row scratch for filter reconstruction — 3840×4 RGBA + margin. */
#define PNG_ROW_MAX 16384
#define PNG_MAX_W 3840
#define PNG_MAX_H 2160
static u8 rowa[PNG_ROW_MAX], rowb[PNG_ROW_MAX];

/* 0 ok, -1 bad, -2 interlace, -3 too big, -4 depth or color */
int png_decode(const u8 *src, u32 n, u8 *scratch, u32 scratch_cap,
               u8 *bgra, u32 bgra_cap, u32 *w, u32 *h) {
    u32 off, width, height, stride, need, got, y, x;
    int depth, color, inter, bpp, i;
    const u8 *plte = 0;
    u32 plte_n = 0;
    const u8 *trns = 0;
    u32 trns_n = 0;
    struct zsrc z;
    u8 *prev, *cur;
    static const u8 sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    if (w) *w = 0;
    if (h) *h = 0;
    if (!src || n < 8) return -1;
    for (i = 0; i < 8; i++)
        if (src[i] != sig[i]) return -1;
    width = height = 0;
    depth = color = inter = -1;
    off = 8;
    while (off + 8 <= n) {
        u32 len = be32(src + off);
        const u8 *t = src + off + 4;
        const u8 *data;
        if (len > n || off + 12 < off || off + 12 + len > n) return -1;
        data = src + off + 8;
        if (t[0] == 'I' && t[1] == 'H' && t[2] == 'D' && t[3] == 'R') {
            if (len < 13) return -1;
            width = be32(data);
            height = be32(data + 4);
            depth = data[8];
            color = data[9];
            if (data[10] != 0 || data[11] != 0) return -1;
            inter = data[12];
        } else if (t[0] == 'P' && t[1] == 'L' && t[2] == 'T' && t[3] == 'E') {
            plte = data;
            plte_n = len;
        } else if (t[0] == 't' && t[1] == 'R' && t[2] == 'N' && t[3] == 'S') {
            trns = data;
            trns_n = len;
        } else if (t[0] == 'I' && t[1] == 'E' && t[2] == 'N' && t[3] == 'D')
            break;
        off += 12 + len;
    }
    if (!width || !height || depth < 0) return -1;
    if (inter) return -2;
    if (depth != 8) return -4;
    if (color == 0) bpp = 1;
    else if (color == 2) bpp = 3;
    else if (color == 3) bpp = 1;
    else if (color == 4) bpp = 2;
    else if (color == 6) bpp = 4;
    else return -4;
    if (color == 3 && (plte_n < 3 || (plte_n % 3))) return -1;
    /* HomeDesk wallpapers include 1280×720 (infinit-vast) and up to 1080p. */
    if (width > PNG_MAX_W || height > PNG_MAX_H) return -3;
    stride = width * (u32)bpp;
    if (stride > PNG_ROW_MAX) return -3;
    if (height && (stride + 1) > scratch_cap / height) return -3;
    need = (stride + 1) * height;
    if (width * height > bgra_cap / 4) return -3;
    z.p = src;
    z.n = n;
    z.i = 8;
    z.left = 0;
    z.crc_left = 0;
    if (inflate(&z, scratch, scratch_cap, &got)) return -1;
    if (got != need) return -1;
    {
        int c0 = znext(&z), c1 = znext(&z), c2 = znext(&z), c3 = znext(&z);
        u32 a = 1, b = 0, i2;
        u32 ad;
        if (c0 < 0 || c1 < 0 || c2 < 0 || c3 < 0) return -1;
        for (i2 = 0; i2 < got; i2++) {
            a = (a + scratch[i2]) % 65521u;
            b = (b + a) % 65521u;
        }
        ad = ((u32)c0 << 24) | ((u32)c1 << 16) | ((u32)c2 << 8) | (u32)c3;
        if (ad != ((b << 16) | a)) return -1;
    }
    prev = rowa;
    cur = rowb;
    mem_set(prev, 0, stride);
    for (y = 0; y < height; y++) {
        const u8 *srcrow = scratch + y * (stride + 1);
        int filter = srcrow[0];
        const u8 *f = srcrow + 1;
        u8 *pix = bgra + y * width * 4;
        if (filter > 4) return -1;
        for (x = 0; x < stride; x++) {
            int a = x >= (u32)bpp ? cur[x - (u32)bpp] : 0;
            int bv = prev[x];
            int c = x >= (u32)bpp ? prev[x - (u32)bpp] : 0;
            int pred = 0;
            if (filter == 1) pred = a;
            else if (filter == 2) pred = bv;
            else if (filter == 3) pred = (a + bv) / 2;
            else if (filter == 4) pred = paeth(a, bv, c);
            cur[x] = (u8)((f[x] + pred) & 255);
        }
        for (x = 0; x < width; x++) {
            const u8 *s = cur + x * (u32)bpp;
            u8 R = 0, G = 0, B = 0, A = 255;
            if (color == 0) {
                R = G = B = s[0];
            } else if (color == 2) {
                R = s[0];
                G = s[1];
                B = s[2];
            } else if (color == 4) {
                R = G = B = s[0];
                A = s[1];
            } else if (color == 6) {
                R = s[0];
                G = s[1];
                B = s[2];
                A = s[3];
            } else {
                u32 ix = s[0];
                if (ix >= plte_n / 3) return -1;
                R = plte[ix * 3];
                G = plte[ix * 3 + 1];
                B = plte[ix * 3 + 2];
                if (trns && ix < trns_n) A = trns[ix];
            }
            pix[x * 4] = B;
            pix[x * 4 + 1] = G;
            pix[x * 4 + 2] = R;
            pix[x * 4 + 3] = A;
        }
        mem_copy(prev, cur, stride);
    }
    if (w) *w = width;
    if (h) *h = height;
    return 0;
}
