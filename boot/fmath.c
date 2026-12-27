/* Infinit OS fmath — freestanding arbitrary-precision decimal math.
   Exact for + - * % and integer **. Division / non-integer ** use
   configurable significant digits. No time cap: work runs until done,
   arena full, or the user cancels (job_cancel / Ctrl+Z when wired). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
typedef long long i64;

#include "fmath.h"

void eko(const char *s);
void prints(const char *s);
void putc(char c);
void mem_set(void *d, u64 v, u64 n);
void mem_copy(void *d, const void *s, u64 n);
void os_set_var(const char *name, const char *text);
/* Kernel provides this (polls Ctrl+Z / Esc). Declared only — no local weak body,
   so the linker always uses the kernel definition. */
int fmath_should_cancel(void);

/* ---- runtime / build memory controls ---- */
static int fm_on = 1;
static int fm_mode; /* 0=runtime (reset each expr)  1=build (fixed reserved pool) */
static u64 fm_bytes; /* active pool size (<= FMATH_BYTES) */
static u64 fm_at; /* bump offset within pool */
static u64 fm_mark; /* build reserve watermark */
static int fm_max_digits;
static int fm_div_sig;
static int fm_depth;
static const char *fm_err;

static u8 *fm_base(void) { return (u8 *)(u64)FMATH_BASE; }

static int fail(const char *m) {
    fm_err = m ? m : "error";
    return -1;
}

static int cancel_armed; /* set 1 after fmath_init proves hook is safe */

static int cancelled(void) {
    if (!cancel_armed) return 0;
    if (fmath_should_cancel()) return fail("cancelled");
    return 0;
}

static void arena_reset(void) {
    /* Each expression gets a fresh bump. build mode locks fm_bytes (pool size);
       runtime mode may still change pool with `fmath pool`. */
    (void)fm_mark;
    fm_at = 0;
}

static u8 *dig_alloc(int n) {
    u64 need, at, align = 8;
    u8 *p;
    if (n < 1) n = 1;
    need = (u64)n;
    at = (fm_at + (align - 1)) & ~(align - 1);
    if (at + need > fm_bytes) return 0;
    p = fm_base() + at;
    fm_at = at + need;
    mem_set(p, 0, need);
    return p;
}

/* ---- decimal ---- */
typedef struct {
    const char *s;
} P;

/* Must be 16-byte aligned: -O2 may copy with movdqa/movaps. */
typedef struct {
    int sgn;
    int exp;
    int n;
    u8 *d;
} __attribute__((aligned(16))) Dec;

static void skip(P *p) {
    while (*p->s == ' ' || *p->s == '\t') p->s++;
}

static void dec_zero(Dec *a) {
    a->sgn = 0;
    a->exp = 0;
    a->n = 0;
    a->d = 0;
}

static void dec_norm(Dec *a) {
    int s = 0, i;
    while (s < a->n && a->d[s] == 0) s++;
    if (s) {
        for (i = 0; i < a->n - s; i++) a->d[i] = a->d[s + i];
        a->n -= s;
        a->exp -= s;
    }
    while (a->n > 0 && a->d[a->n - 1] == 0) a->n--;
    if (a->n <= 0) dec_zero(a);
}

static int dec_clone(Dec *dst, const Dec *src) {
    int i;
    dst->sgn = src->sgn;
    dst->exp = src->exp;
    dst->n = src->n;
    dst->d = 0;
    if (src->n <= 0) {
        dec_zero(dst);
        return 0;
    }
    dst->d = dig_alloc(src->n);
    if (!dst->d) return fail("overflow");
    for (i = 0; i < src->n; i++) dst->d[i] = src->d[i];
    return 0;
}

static int lsd_of(const Dec *a) {
    if (a->n <= 0) return 0;
    return a->exp - (a->n - 1);
}

static int dec_set_small(Dec *a, int v) {
    unsigned char tmp[12];
    int n = 0, neg = 0, i;
    if (v < 0) {
        neg = 1;
        v = -v;
    }
    if (v == 0) {
        dec_zero(a);
        return 0;
    }
    while (v) {
        tmp[n++] = (unsigned char)(v % 10);
        v /= 10;
    }
    a->d = dig_alloc(n);
    if (!a->d) return fail("overflow");
    a->n = n;
    a->sgn = neg ? -1 : 1;
    a->exp = n - 1;
    for (i = 0; i < n; i++) a->d[i] = tmp[n - 1 - i];
    return 0;
}

static int dec_cmp_abs(const Dec *a, const Dec *b) {
    int i, da, db;
    if (a->n == 0 && b->n == 0) return 0;
    if (a->n == 0) return -1;
    if (b->n == 0) return 1;
    if (a->exp != b->exp) return a->exp > b->exp ? 1 : -1;
    for (i = 0; i < a->n || i < b->n; i++) {
        da = i < a->n ? a->d[i] : 0;
        db = i < b->n ? b->d[i] : 0;
        if (da != db) return da > db ? 1 : -1;
    }
    return 0;
}

static int dec_cmp(const Dec *a, const Dec *b) {
    if (a->n == 0 && b->n == 0) return 0;
    if (a->sgn != b->sgn) {
        if (a->n == 0) return -b->sgn;
        if (b->n == 0) return a->sgn;
        return a->sgn > b->sgn ? 1 : -1;
    }
    if (a->sgn < 0) return -dec_cmp_abs(a, b);
    return dec_cmp_abs(a, b);
}

static int dec_add_abs(Dec *r, const Dec *a, const Dec *b) {
    int hi, lo, i, idx, carry, v;
    i64 width;
    u8 *acc;
    if (a->n == 0) return dec_clone(r, b);
    if (b->n == 0) return dec_clone(r, a);
    hi = a->exp > b->exp ? a->exp : b->exp;
    lo = lsd_of(a);
    if (lsd_of(b) < lo) lo = lsd_of(b);
    width = (i64)hi - (i64)lo + 1;
    if (width < 1 || width > fm_max_digits) return fail("overflow");
    if (cancelled()) return -1;
    acc = dig_alloc((int)width + 1);
    if (!acc) return fail("overflow");
    for (i = 0; i < a->n; i++) {
        idx = hi - (a->exp - i);
        if (idx >= 0 && idx < (int)width) acc[idx] = (u8)(acc[idx] + a->d[i]);
    }
    for (i = 0; i < b->n; i++) {
        idx = hi - (b->exp - i);
        if (idx >= 0 && idx < (int)width) acc[idx] = (u8)(acc[idx] + b->d[i]);
    }
    carry = 0;
    for (i = (int)width - 1; i >= 0; i--) {
        v = acc[i] + carry;
        acc[i] = (u8)(v % 10);
        carry = v / 10;
    }
    if (carry) {
        if (width + 1 > fm_max_digits) return fail("overflow");
        for (i = (int)width; i > 0; i--) acc[i] = acc[i - 1];
        acc[0] = (u8)carry;
        width++;
        hi++;
    }
    r->sgn = 1;
    r->exp = hi;
    r->n = (int)width;
    r->d = acc;
    dec_norm(r);
    if (r->n && (r->exp > 1000000000 || r->exp < -1000000000)) return fail("overflow");
    return 0;
}

static int dec_sub_abs(Dec *r, const Dec *a, const Dec *b) {
    int hi, lo, i, idx, borrow, v;
    i64 width;
    int *acc;
    u8 *d;
    hi = a->exp > b->exp ? a->exp : b->exp;
    lo = lsd_of(a);
    if (b->n && lsd_of(b) < lo) lo = lsd_of(b);
    if (a->n == 0 && b->n == 0) {
        dec_zero(r);
        return 0;
    }
    width = (i64)hi - (i64)lo + 1;
    if (width < 1 || width > fm_max_digits) return fail("overflow");
    if (cancelled()) return -1;
    acc = (int *)dig_alloc((int)width * (int)sizeof(int));
    if (!acc) return fail("overflow");
    for (i = 0; i < a->n; i++) {
        idx = hi - (a->exp - i);
        if (idx >= 0 && idx < (int)width) acc[idx] += a->d[i];
    }
    for (i = 0; i < b->n; i++) {
        idx = hi - (b->exp - i);
        if (idx >= 0 && idx < (int)width) acc[idx] -= b->d[i];
    }
    borrow = 0;
    d = dig_alloc((int)width);
    if (!d) return fail("overflow");
    for (i = (int)width - 1; i >= 0; i--) {
        v = acc[i] - borrow;
        if (v < 0) {
            v += 10;
            borrow = 1;
        } else
            borrow = 0;
        d[i] = (u8)v;
    }
    r->sgn = 1;
    r->exp = hi;
    r->n = (int)width;
    r->d = d;
    dec_norm(r);
    return 0;
}

static int dec_add(Dec *r, const Dec *x, const Dec *y, int neg_y) {
    Dec b = *y;
    Dec xx;
    int c;
    /* Avoid destination/source aliasing (out, out, &rhs). */
    if (r == x) {
        if (dec_clone(&xx, x)) return -1;
        x = &xx;
    }
    if (b.n && neg_y) b.sgn = -b.sgn;
    if (x->n == 0) {
        if (dec_clone(r, &b)) return -1;
        return 0;
    }
    if (b.n == 0) return dec_clone(r, x);
    if (x->sgn == b.sgn) {
        if (dec_add_abs(r, x, &b)) return -1;
        r->sgn = x->sgn;
    } else {
        c = dec_cmp_abs(x, &b);
        if (c == 0) {
            dec_zero(r);
            return 0;
        }
        if (c > 0) {
            if (dec_sub_abs(r, x, &b)) return -1;
            r->sgn = x->sgn;
        } else {
            if (dec_sub_abs(r, &b, x)) return -1;
            r->sgn = b.sgn;
        }
    }
    return 0;
}

static int dec_mul(Dec *r, const Dec *x, const Dec *y) {
    int i, j, n, extra, lead;
    i64 *acc;
    i64 carry, v;
    u8 *d;
    unsigned long long c;
    if (x->n == 0 || y->n == 0) {
        dec_zero(r);
        return 0;
    }
    if (x->n > fm_max_digits || y->n > fm_max_digits) return fail("overflow");
    if (x->n > fm_max_digits - y->n) return fail("overflow");
    if (cancelled()) return -1;
    n = x->n + y->n;
    acc = (i64 *)dig_alloc(n * (int)sizeof(i64));
    if (!acc) return fail("overflow");
    for (i = 0; i < x->n; i++) {
        if ((i & 63) == 0 && cancelled()) return -1;
        for (j = 0; j < y->n; j++) acc[i + j] += (i64)x->d[i] * (i64)y->d[j];
    }
    carry = 0;
    for (i = n - 1; i >= 0; i--) {
        v = acc[i] + carry;
        acc[i] = v % 10;
        carry = v / 10;
    }
    extra = 0;
    c = (unsigned long long)carry;
    while (c) {
        extra++;
        c /= 10ull;
    }
    if (extra > fm_max_digits - n) return fail("overflow");
    d = dig_alloc(n + extra + 1);
    if (!d) return fail("overflow");
    c = (unsigned long long)carry;
    for (i = extra - 1; i >= 0; i--) {
        d[i] = (u8)(c % 10ull);
        c /= 10ull;
    }
    for (i = 0; i < n; i++) d[extra + i] = (u8)acc[i];
    n += extra;
    lead = 0;
    while (lead < n && d[lead] == 0) lead++;
    if (lead == n) {
        dec_zero(r);
        return 0;
    }
    r->d = d + lead;
    r->n = n - lead;
    {
        i64 e = (i64)x->exp + (i64)y->exp + extra - lead;
        if (e > 1000000000ll || e < -1000000000ll) return fail("overflow");
        r->exp = (int)e;
    }
    r->sgn = x->sgn * y->sgn;
    while (r->n > 0 && r->d[r->n - 1] == 0) r->n--;
    if (r->n <= 0) dec_zero(r);
    return 0;
}

static int rem_cmp(const u8 *rem, int rn, const Dec *b) {
    int i;
    if (rn != b->n) return rn > b->n ? 1 : -1;
    for (i = 0; i < rn; i++) {
        if (rem[i] != b->d[i]) return rem[i] > b->d[i] ? 1 : -1;
    }
    return 0;
}

static void rem_strip(u8 *rem, int *rn) {
    int s = 0, i;
    while (s < *rn && rem[s] == 0) s++;
    if (!s) return;
    for (i = 0; i < *rn - s; i++) rem[i] = rem[s + i];
    *rn -= s;
}

static void rem_sub(u8 *rem, int *rn, const Dec *b) {
    int i, borrow = 0, v, shift;
    shift = *rn - b->n;
    for (i = b->n - 1; i >= 0; i--) {
        v = rem[shift + i] - b->d[i] - borrow;
        if (v < 0) {
            v += 10;
            borrow = 1;
        } else
            borrow = 0;
        rem[shift + i] = (u8)v;
    }
    for (i = shift - 1; borrow && i >= 0; i--) {
        v = rem[i] - borrow;
        if (v < 0) {
            v += 10;
            borrow = 1;
        } else
            borrow = 0;
        rem[i] = (u8)v;
    }
    rem_strip(rem, rn);
}

static void dec_round_sig(Dec *a, int keep) {
    int next, i;
    if (a->n <= keep) return;
    next = a->d[keep];
    a->n = keep;
    if (next >= 5 && keep > 0) {
        i = keep - 1;
        a->d[i]++;
        while (i >= 0 && a->d[i] >= 10) {
            a->d[i] = 0;
            if (i == 0) {
                a->exp++;
                a->d[0] = 1;
                a->n = 1;
                return;
            }
            i--;
            a->d[i]++;
        }
    }
    dec_norm(a);
}

static int dec_div(Dec *r, const Dec *x, const Dec *y) {
    Dec a = *x;
    Dec b = *y;
    u8 *rem, *qd;
    int rn = 0, remcap, k, est, produced = 0;
    int target, limit, int_est, exact = 0;
    i64 steps;
    if (b.n == 0 || b.sgn == 0) return fail("division by zero");
    if (a.n == 0 || a.sgn == 0) {
        dec_zero(r);
        return 0;
    }
    int_est = a.exp - b.exp + 1;
    if (int_est < 0) int_est = 0;
    if (int_est > fm_max_digits) return fail("overflow");
    target = fm_div_sig;
    if (a.n > target) target = a.n;
    if (b.n > target) target = b.n;
    if (int_est > target) target = int_est;
    if (int_est > fm_div_sig) target = int_est + fm_div_sig;
    if (target < fm_div_sig) target = fm_div_sig;
    if (target > fm_max_digits - 2) target = fm_max_digits - 2;
    limit = target + 1;
    qd = dig_alloc(limit + 2);
    remcap = b.n + 8;
    if (remcap < 16) remcap = 16;
    rem = dig_alloc(remcap);
    if (!qd || !rem) return fail("overflow");
    dec_zero(r);
    r->sgn = a.sgn * b.sgn;
    r->exp = a.exp - b.exp;
    steps = (i64)a.n + (i64)limit + 8;
    for (k = 0; produced < limit && (i64)k < steps; k++) {
        int next = k < a.n ? a.d[k] : 0;
        if ((k & 255) == 0 && cancelled()) return -1;
        if (rn + 1 >= remcap) return fail("overflow");
        rem[rn++] = (u8)next;
        rem_strip(rem, &rn);
        est = 0;
        while (est < 9 && rn >= b.n && rem_cmp(rem, rn, &b) >= 0) {
            rem_sub(rem, &rn, &b);
            est++;
        }
        if (produced == 0 && est == 0) {
            r->exp--;
            if (rn == 0 && k >= a.n - 1) {
                dec_zero(r);
                return 0;
            }
            continue;
        }
        qd[produced++] = (u8)est;
        if (rn == 0 && k >= a.n - 1) {
            exact = 1;
            break;
        }
    }
    if (produced <= 0) {
        dec_zero(r);
        return 0;
    }
    r->d = qd;
    r->n = produced;
    if (!exact) dec_round_sig(r, produced - 1);
    else
        dec_norm(r);
    if (r->n && (r->exp > 1000000000 || r->exp < -1000000000)) return fail("overflow");
    return 0;
}

static void dec_trunc(Dec *a) {
    int keep;
    if (a->n == 0) return;
    if (a->exp < 0) {
        dec_zero(a);
        return;
    }
    keep = a->exp + 1;
    if (keep < a->n) a->n = keep;
    dec_norm(a);
}

/* Exponent as unsigned long long when it fits; else digit-by-digit bit scan. */
static int exp_is_int(const Dec *e) {
    int lsd;
    if (e->n == 0) return 1;
    lsd = e->exp - (e->n - 1);
    return lsd >= 0;
}

static int exp_fits_u64(const Dec *e, unsigned long long *out) {
    unsigned long long v = 0;
    int i, z, lsd;
    if (e->n == 0) {
        *out = 0;
        return 0;
    }
    lsd = e->exp - (e->n - 1);
    if (lsd < 0) return -1;
    if (e->exp > 18) return -1;
    for (i = 0; i < e->n; i++) {
        if (v > 1844674407370955161ull) return -1;
        v = v * 10ull + e->d[i];
    }
    for (z = 0; z < lsd; z++) {
        if (v > 1844674407370955161ull) return -1;
        v *= 10ull;
    }
    *out = v;
    return 0;
}

/* Binary exponentiation for any non-negative integer exponent that fits u64.
   Larger exponents: walk bits of the decimal exponent (still exact, just slow). */
static int dec_pow_u(Dec *r, const Dec *base, unsigned long long e) {
    Dec b, acc, t;
    if (e == 0) return dec_set_small(r, 1);
    if (dec_clone(&b, base)) return -1;
    if (dec_set_small(&acc, 1)) return -1;
    while (e) {
        if (cancelled()) return -1;
        if (e & 1ull) {
            if (dec_mul(&t, &acc, &b)) return -1;
            acc = t;
        }
        e >>= 1;
        if (e) {
            if (dec_mul(&t, &b, &b)) return -1;
            b = t;
        }
    }
    *r = acc;
    return 0;
}

/* Divide decimal integer exponent by 2 (floor). Returns 1 if was odd. */
static int exp_halve(Dec *e) {
    int i, carry = 0, v, odd;
    if (e->n == 0) return 0;
    odd = 0;
    {
        int lsd = e->exp - (e->n - 1);
        if (lsd > 0) {
            /* trailing zeros from scale — even unless we track; expand not needed:
               number ends with lsd zeros → even. */
            odd = 0;
        } else {
            odd = e->d[e->n - 1] & 1;
        }
    }
    for (i = 0; i < e->n; i++) {
        v = carry * 10 + e->d[i];
        e->d[i] = (u8)(v / 2);
        carry = v % 2;
    }
    dec_norm(e);
    return odd;
}

static int dec_pow_big(Dec *r, const Dec *base, Dec exp) {
    Dec b, acc, t;
    int any = 0;
    if (exp.n == 0) return dec_set_small(r, 1);
    if (dec_clone(&b, base)) return -1;
    if (dec_set_small(&acc, 1)) return -1;
    /* exponent must be non-negative integer */
    while (exp.n > 0) {
        if (cancelled()) return -1;
        if (exp_halve(&exp)) {
            if (dec_mul(&t, &acc, &b)) return -1;
            acc = t;
            any = 1;
        }
        if (exp.n == 0) break;
        if (dec_mul(&t, &b, &b)) return -1;
        b = t;
        any = 1;
        (void)any;
    }
    *r = acc;
    return 0;
}

static int apply_pow(Dec *out, const Dec *e) {
    Dec exp = *e;
    Dec one, inv;
    unsigned long long ue;
    int neg = 0;
    if (exp.n && exp.sgn < 0) {
        neg = 1;
        exp.sgn = 1;
    }
    if (!exp_is_int(&exp))
        return fail("power needs an integer exponent (use more digits / exact int)");
    if (exp_fits_u64(&exp, &ue) == 0) {
        if (dec_pow_u(out, out, ue)) return -1;
    } else {
        /* Arbitrary-size integer exponent — exact, may run for a very long time. */
        if (dec_pow_big(out, out, exp)) return -1;
    }
    if (!neg) return 0;
    if (out->n == 0) return fail("division by zero");
    if (dec_set_small(&one, 1)) return -1;
    if (dec_div(&inv, &one, out)) return -1;
    *out = inv;
    return 0;
}

static int parse_cmp(P *p, Dec *out);

static int parse_number(P *p, Dec *out) {
    const char *s, *t;
    int n = 0, frac = -1, saw = 0, i, exp = 0;
    i64 ev;
    skip(p);
    s = p->s;
    if (*s != '.' && (*s < '0' || *s > '9')) return fail("bad number");
    while (*s == '.' || (*s >= '0' && *s <= '9')) {
        if (*s == '.') {
            if (frac >= 0) break;
            frac = 0;
            s++;
            continue;
        }
        saw = 1;
        n++;
        if (frac >= 0) frac++;
        if (n > fm_max_digits) return fail("overflow");
        s++;
    }
    if (!saw) return fail("bad number");
    if (*s == 'e' || *s == 'E') {
        int esign = 1, ed = 0;
        s++;
        if (*s == '+')
            s++;
        else if (*s == '-') {
            esign = -1;
            s++;
        }
        ev = 0;
        while (*s >= '0' && *s <= '9') {
            ev = ev * 10 + (*s - '0');
            if (ev > 1000000000ll) return fail("overflow");
            s++;
            ed = 1;
        }
        if (!ed) return fail("bad number");
        exp = esign < 0 ? (int)(-ev) : (int)ev;
    }
    if (frac < 0) frac = 0;
    out->d = dig_alloc(n > 0 ? n : 1);
    if (!out->d) return fail("overflow");
    i = 0;
    t = p->s;
    while (i < n) {
        if (*t == '.') {
            t++;
            continue;
        }
        out->d[i++] = (u8)(*t - '0');
        t++;
    }
    out->n = i;
    out->sgn = 1;
    {
        i64 e = (i64)(i - 1) - frac + exp;
        if (e > 1000000000ll || e < -1000000000ll) return fail("overflow");
        out->exp = (int)e;
    }
    dec_norm(out);
    p->s = s;
    return 0;
}

static int parse_unary(P *p, Dec *out);

static int parse_primary(P *p, Dec *out) {
    skip(p);
    if (*p->s == '(') {
        if (++fm_depth > 100000) return fail("expression too deep");
        p->s++;
        if (parse_cmp(p, out)) {
            fm_depth--;
            return -1;
        }
        skip(p);
        if (*p->s != ')') {
            fm_depth--;
            return fail("missing )");
        }
        p->s++;
        fm_depth--;
        return 0;
    }
    return parse_number(p, out);
}

static int parse_unary(P *p, Dec *out) {
    skip(p);
    if (*p->s == '+') {
        p->s++;
        return parse_unary(p, out);
    }
    if (*p->s == '-') {
        p->s++;
        if (parse_unary(p, out)) return -1;
        if (out->n) out->sgn = -out->sgn;
        return 0;
    }
    return parse_primary(p, out);
}

static int parse_power(P *p, Dec *out) {
    Dec e;
    int star;
    if (++fm_depth > 100000) return fail("expression too deep");
    if (parse_unary(p, out)) {
        fm_depth--;
        return -1;
    }
    skip(p);
    star = p->s[0] == '*' && p->s[1] == '*';
    if (star || *p->s == '^') {
        /* ^ is power in fmath (xor stays on integer math). */
        p->s += star ? 2 : 1;
        if (parse_power(p, &e)) {
            fm_depth--;
            return -1;
        }
        if (apply_pow(out, &e)) {
            fm_depth--;
            return -1;
        }
    }
    fm_depth--;
    return 0;
}

static int parse_term(P *p, Dec *out) {
    if (parse_power(p, out)) return -1;
    for (;;) {
        char op;
        Dec r, t;
        skip(p);
        op = *p->s;
        if (op == '*' && p->s[1] == '*') break;
        if (op != '*' && op != '/' && op != '%') break;
        p->s++;
        if (parse_power(p, &r)) return -1;
        if (op == '*') {
            if (dec_mul(out, out, &r)) return -1;
        } else if (r.n == 0 || r.sgn == 0) {
            return fail("division by zero");
        } else if (op == '/') {
            if (dec_div(out, out, &r)) return -1;
        } else {
            if (dec_div(&t, out, &r)) return -1;
            dec_trunc(&t);
            if (dec_mul(&t, &t, &r)) return -1;
            if (dec_add(out, out, &t, 1)) return -1;
        }
    }
    return 0;
}

static int parse_add(P *p, Dec *out) {
    if (parse_term(p, out)) return -1;
    for (;;) {
        char op;
        Dec r;
        skip(p);
        op = *p->s;
        if (op != '+' && op != '-') break;
        p->s++;
        if (parse_term(p, &r)) return -1;
        if (dec_add(out, out, &r, op == '-')) return -1;
    }
    return 0;
}

static int take_cmp(P *p, int *op) {
    skip(p);
    if (p->s[0] == '=' && p->s[1] == '=') {
        *op = 1;
        p->s += 2;
        return 1;
    }
    if (p->s[0] == '!' && p->s[1] == '=') {
        *op = 2;
        p->s += 2;
        return 1;
    }
    if (p->s[0] == '<' && p->s[1] == '=') {
        *op = 3;
        p->s += 2;
        return 1;
    }
    if (p->s[0] == '>' && p->s[1] == '=') {
        *op = 4;
        p->s += 2;
        return 1;
    }
    if (p->s[0] == '<') {
        *op = 5;
        p->s += 1;
        return 1;
    }
    if (p->s[0] == '>') {
        *op = 6;
        p->s += 1;
        return 1;
    }
    return 0;
}

static int parse_cmp(P *p, Dec *out) {
    int op, ok = 1, any = 0;
    Dec cur, nxt;
    if (parse_add(p, out)) return -1;
    if (!take_cmp(p, &op)) return 0;
    cur = *out;
    for (;;) {
        int c;
        if (parse_add(p, &nxt)) return -1;
        any = 1;
        c = dec_cmp(&cur, &nxt);
        if (op == 1 && c != 0) ok = 0;
        if (op == 2 && c == 0) ok = 0;
        if (op == 3 && c > 0) ok = 0;
        if (op == 4 && c < 0) ok = 0;
        if (op == 5 && c >= 0) ok = 0;
        if (op == 6 && c <= 0) ok = 0;
        cur = nxt;
        if (!take_cmp(p, &op)) break;
    }
    if (any) {
        if (dec_set_small(out, ok ? 1 : 0)) return -1;
    }
    return 0;
}

static void print_u64(u64 v) {
    char b[24];
    int n = 0;
    if (v == 0) {
        putc('0');
        return;
    }
    while (v) {
        b[n++] = (char)('0' + (v % 10));
        v /= 10;
    }
    while (n--) putc(b[n]);
}

static void print_i(int v) {
    if (v < 0) {
        putc('-');
        v = -v;
    }
    print_u64((u64)v);
}

static int dec_text_len(const Dec *src) {
    int n = 0, int_digits;
    if (!src || src->n == 0 || src->sgn == 0) return 1;
    if (src->n < 0 || src->n > 0x40000000) return -1;
    if (src->sgn < 0) n++;
    int_digits = src->exp + 1;
    if (int_digits < -0x40000000 || int_digits > 0x40000000) return -1;
    if (int_digits <= 0) {
        if (-int_digits > 0x40000000 - n - 2 - src->n) return -1;
        n += 2 + (-int_digits) + src->n;
    } else if (int_digits >= src->n) {
        if (int_digits > 0x40000000 - n) return -1;
        n += int_digits;
    } else {
        if (src->n + 1 > 0x40000000 - n) return -1;
        n += src->n + 1;
    }
    return n;
}
static void emit_dec(const Dec *src) {
    int i, int_digits, k = 0, len;
    char *ans;
    if (src->n == 0 || src->sgn == 0) {
        putc('0');
        putc('\n');
        os_set_var("ans", "0");
        return;
    }
    len = dec_text_len(src);
    ans = (len > 0) ? (char *)dig_alloc(len + 1) : 0;
    if (src->sgn < 0) {
        putc('-');
        if (ans) ans[k++] = '-';
    }
    int_digits = src->exp + 1;
    if (int_digits <= 0) {
        putc('0');
        putc('.');
        if (ans) ans[k++] = '0';
        if (ans) ans[k++] = '.';
        for (i = 0; i < -int_digits; i++) {
            putc('0');
            if (ans) ans[k++] = '0';
        }
        for (i = 0; i < src->n; i++) {
            char c = (char)('0' + src->d[i]);
            putc(c);
            if (ans) ans[k++] = c;
        }
    } else {
        for (i = 0; i < src->n; i++) {
            if (i == int_digits) {
                putc('.');
                if (ans) ans[k++] = '.';
            }
            {
                char c = (char)('0' + src->d[i]);
                putc(c);
                if (ans) ans[k++] = c;
            }
        }
        for (; i < int_digits; i++) {
            putc('0');
            if (ans) ans[k++] = '0';
        }
    }
    putc('\n');
    if (ans) {
        ans[k] = 0;
        os_set_var("ans", ans);
    } else os_set_var("ans", "?");
}

static int streq(const char *a, const char *b) {
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}

static int startswith(const char *s, const char *p) {
    while (*p) {
        if (*s++ != *p++) return 0;
    }
    return 1;
}

static int parse_u64_word(const char **ps, u64 *out) {
    const char *s = *ps;
    u64 v = 0;
    int any = 0;
    while (*s == ' ') s++;
    while (*s >= '0' && *s <= '9') {
        v = v * 10ull + (u64)(*s - '0');
        s++;
        any = 1;
    }
    if (!any) return -1;
    *out = v;
    *ps = s;
    return 0;
}

void fmath_init(void) {
    fm_on = 1;
    fm_mode = 0;
    fm_bytes = FMATH_BYTES;
    fm_at = 0;
    fm_mark = 0;
    fm_max_digits = FMATH_MAX_DIGITS;
    fm_div_sig = FMATH_DIV_SIG;
    fm_depth = 0;
    fm_err = 0;
    cancel_armed = 1;
    mem_set(fm_base(), 0, fm_bytes > 4096 ? 4096 : fm_bytes);
}

void fmath_status(void) {
    prints("fmath ");
    prints(fm_on ? "on" : "off");
    prints(" ");
    prints(fm_mode ? "build" : "runtime");
    prints(" pool ");
    print_u64(fm_bytes);
    prints("/");
    print_u64(FMATH_BYTES);
    prints(" used ");
    print_u64(fm_at);
    prints(" digits ");
    print_i(fm_max_digits);
    prints(" div ");
    print_i(fm_div_sig);
    putc('\n');
}

void fmath_get(unsigned long *pool, int *digits, int *divsig, int *mode, int *on) {
    if (pool) *pool = (unsigned long)fm_bytes;
    if (digits) *digits = fm_max_digits;
    if (divsig) *divsig = fm_div_sig;
    if (mode) *mode = fm_mode;
    if (on) *on = fm_on;
}

void fmath_set(unsigned long pool, int digits, int divsig, int mode, int on) {
    if (pool < 4096) pool = 4096;
    if (pool > FMATH_BYTES) pool = FMATH_BYTES;
    pool = (pool / FMATH_CHUNK) * FMATH_CHUNK;
    if (pool < FMATH_CHUNK) pool = FMATH_CHUNK;
    fm_bytes = pool;
    if (digits < 16) digits = 16;
    if (digits > FMATH_MAX_DIGITS) digits = FMATH_MAX_DIGITS;
    fm_max_digits = digits;
    if (divsig < 1) divsig = 1;
    if (divsig > fm_max_digits) divsig = fm_max_digits;
    fm_div_sig = divsig;
    fm_mode = mode ? 1 : 0;
    fm_on = on ? 1 : 0;
    fm_at = 0;
}

void fmath_machine(void) {
    fm_on = 1;
    fm_mode = 0;
    fm_bytes = FMATH_BYTES;
    fm_at = 0;
    fm_mark = 0;
    fm_max_digits = FMATH_MAX_DIGITS;
    fm_div_sig = FMATH_DIV_SIG;
    fm_depth = 0;
    fm_err = 0;
}

int fmath_eval(const char *expr) {
    P p;
    Dec v;
    if (!fm_on) {
        eko("fmath off");
        return -1;
    }
    arena_reset();
    fm_err = 0;
    fm_depth = 0;
    p.s = expr ? expr : "";
    if (parse_cmp(&p, &v)) {
        eko(fm_err ? fm_err : "bad expression");
        return -1;
    }
    skip(&p);
    if (*p.s) {
        eko("bad expression");
        return -1;
    }
    emit_dec(&v);
    return 0;
}

static void usage(void) {
    eko("fmath EXPR   any-size decimal  + - * / % ** ^  ( )  == < >");
    eko("fmath status|on|off|runtime|build|clear|toggle");
    eko("fmath pool BYTES   fmath digits N   fmath div N");
    eko("exact + - * % **(int); / uses div digits; no time limit");
}

int fmath_cmd(const char *rest) {
    const char *p = rest ? rest : "";
    char w[24];
    int k = 0;
    u64 n;
    while (*p == ' ' || *p == '\t') p++;
    if (!*p) {
        usage();
        fmath_status();
        return 0;
    }
    /* Config words (must be first token). */
    while (p[k] && p[k] != ' ' && p[k] != '\t' && k < 23) {
        w[k] = p[k];
        k++;
    }
    w[k] = 0;
    if (streq(w, "status") || streq(w, "show")) {
        fmath_status();
        return 0;
    }
    if (streq(w, "help") || streq(w, "?")) {
        usage();
        return 0;
    }
    if (streq(w, "on")) {
        fm_on = 1;
        eko("fmath on");
        return 0;
    }
    if (streq(w, "off")) {
        fm_on = 0;
        eko("fmath off");
        return 0;
    }
    if (streq(w, "toggle")) {
        fm_on = !fm_on;
        eko(fm_on ? "fmath on" : "fmath off");
        return 0;
    }
    if (streq(w, "runtime") || streq(w, "run")) {
        fm_on = 1;
        fm_mode = 0;
        eko("fmath runtime");
        return 0;
    }
    if (streq(w, "build")) {
        fm_on = 1;
        fm_mode = 1;
        fm_mark = fm_at;
        eko("fmath build");
        return 0;
    }
    if (streq(w, "clear") || streq(w, "reset")) {
        arena_reset();
        mem_set(fm_base(), 0, fm_bytes > 4096 ? 4096 : fm_bytes);
        eko("fmath clear");
        return 0;
    }
    if (streq(w, "pool") || streq(w, "mem") || streq(w, "bytes")) {
        const char *q = p + k;
        while (*q == ' ') q++;
        if (parse_u64_word(&q, &n)) {
            eko("fmath pool BYTES");
            return -1;
        }
        if (n < 4096) n = 4096;
        if (n > FMATH_BYTES) n = FMATH_BYTES;
        /* round down to chunk */
        n = (n / FMATH_CHUNK) * FMATH_CHUNK;
        if (n < FMATH_CHUNK) n = FMATH_CHUNK;
        fm_bytes = n;
        arena_reset();
        prints("fmath pool ");
        print_u64(fm_bytes);
        putc('\n');
        return 0;
    }
    if (streq(w, "digits") || streq(w, "digit") || streq(w, "max")) {
        const char *q = p + k;
        while (*q == ' ') q++;
        if (parse_u64_word(&q, &n)) {
            eko("fmath digits N");
            return -1;
        }
        if (n < 16) n = 16;
        if (n > (u64)FMATH_MAX_DIGITS) n = (u64)FMATH_MAX_DIGITS;
        fm_max_digits = (int)n;
        prints("fmath digits ");
        print_i(fm_max_digits);
        putc('\n');
        return 0;
    }
    if (streq(w, "div") || streq(w, "divsig") || streq(w, "precision") || streq(w, "prec")) {
        const char *q = p + k;
        while (*q == ' ') q++;
        if (parse_u64_word(&q, &n)) {
            eko("fmath div N");
            return -1;
        }
        if (n < 1) n = 1;
        if (n > 1000000) n = 1000000;
        if ((int)n > fm_max_digits) n = (u64)fm_max_digits;
        fm_div_sig = (int)n;
        prints("fmath div ");
        print_i(fm_div_sig);
        putc('\n');
        return 0;
    }
    /* Otherwise full expression (may start with digit, paren, or unary). */
    if (startswith(w, "status")) {
        fmath_status();
        return 0;
    }
    return fmath_eval(p);
}


