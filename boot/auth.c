/* Infinit OS — secure multi-user caps + smart democracy (no libc). */
#include "auth.h"
#include "delithium.h"

void eko(const char *s);
void prints(const char *s);
void putc(char c);
int ifs_mkdir(const char *path);
int ifs_put(const char *path, const char *text);
int ifs_del(const char *path);
int ifs_stat(const char *path, u32 *n);
int ifs_read(const char *path, u8 *dst, u32 cap, u32 *got);
int ifs_names(const char *path, char out[][40], unsigned char *isdir, int max);
const char *os_user(void);

static int streq(const char *a, const char *b) {
    if (!a || !b) return a == b;
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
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
    int n = 0;
    if (!s || !s[0]) return 0;
    while (s[n]) {
        char c = s[n];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
              c == '_' || c == '-'))
            return 0;
        if (++n > 24) return 0;
    }
    return 1;
}
static void user_path(char *o, int cap, const char *name, const char *leaf) {
    int n = 0;
    const char *s = "/users/";
    while (*s && n + 1 < cap) o[n++] = *s++;
    if (!name) name = "";
    while (*name && n + 1 < cap) o[n++] = *name++;
    if (leaf && leaf[0] && n + 1 < cap) {
        o[n++] = '/';
        while (*leaf && n + 1 < cap) o[n++] = *leaf++;
    }
    o[n] = 0;
}
static int user_exists(const char *name) {
    char path[80];
    u32 n = 0;
    if (!name || !name[0] || !good_id(name)) return 0;
    user_path(path, 80, name, 0);
    return ifs_stat(path, &n) == -2;
}
static void two_words(const char *s, char *a, int ac, char *b, int bc) {
    int i = 0;
    a[0] = b[0] = 0;
    if (!s) return;
    while (*s == ' ') s++;
    while (*s && *s != ' ' && i + 1 < ac) a[i++] = *s++;
    a[i] = 0;
    while (*s == ' ') s++;
    i = 0;
    while (*s && *s != ' ' && i + 1 < bc) b[i++] = *s++;
    b[i] = 0;
}
static void skipsp(const char **s) {
    while (**s == ' ') (*s)++;
}
static int next_word(const char **s, char *w, int cap) {
    int i = 0;
    skipsp(s);
    if (!**s) {
        w[0] = 0;
        return 0;
    }
    while (**s && **s != ' ' && i + 1 < cap) w[i++] = *(*s)++;
    w[i] = 0;
    return 1;
}
static int atoi_u(const char *s) {
    int v = 0;
    if (!s) return 0;
    while (*s >= '0' && *s <= '9') {
        v = v * 10 + (*s - '0');
        s++;
    }
    return v;
}
static void itoa_u(int v, char *o) {
    char t[12];
    int n = 0, j;
    if (v < 0) v = 0;
    if (v == 0) {
        o[0] = '0';
        o[1] = 0;
        return;
    }
    while (v > 0 && n < 11) {
        t[n++] = (char)('0' + (v % 10));
        v /= 10;
    }
    for (j = 0; j < n; j++) o[j] = t[n - 1 - j];
    o[n] = 0;
}
static void hex8(u32 h, char *o) {
    const char *x = "0123456789abcdef";
    int i;
    for (i = 0; i < 8; i++) o[i] = x[(h >> (28 - 4 * i)) & 15];
    o[8] = 0;
}
static u32 parse_hex8(const char *s) {
    u32 v = 0;
    int i;
    for (i = 0; i < 8 && s[i]; i++) {
        char c = s[i];
        int d;
        if (c >= '0' && c <= '9') d = c - '0';
        else if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
        else break;
        v = (v << 4) | (u32)d;
    }
    return v;
}

/* —— passwords —— */
static u32 pass_hash(const char *s) {
    u32 h = 5381u;
    const char *salt = "infinit-0.0003-auth";
    while (*salt) {
        h = ((h << 5) + h) + (u8)*salt++;
    }
    if (!s) return h;
    while (*s) {
        h = ((h << 5) + h) + (u8)*s++;
    }
    return h ^ 0xa5a5c3c3u;
}
int auth_pass_strong(const char *plain) {
    int n = 0;
    if (!plain) return 0;
    while (plain[n]) n++;
    return n >= 4;
}

/* Cosmic root lock: root password file cannot be written unless unlocked
 * for one shot after proving the current password. Never by democracy. */
static int root_pass_once;

void auth_root_pass_allow_once(void) { root_pass_once = 1; }

int auth_pass_set(const char *user, const char *plain) {
    char path[96], line[24], hx[12];
    u32 h, n = 0;
    if (!user || !plain || !plain[0]) return -1;
    user_path(path, 96, user, "pass");
    if (streq(user, "root")) {
        /* First seed (no pass file yet) OR one-shot after proving old pass */
        if (ifs_stat(path, &n) == 0 && !root_pass_once) return -11;
        root_pass_once = 0;
    }
    h = pass_hash(plain);
    hex8(h, hx);
    line[0] = 'H';
    line[1] = ':';
    copy_z(line + 2, 20, hx);
    {
        int i = 0;
        while (line[i]) i++;
        if (i + 1 < 24) {
            line[i++] = '\n';
            line[i] = 0;
        }
    }
    return ifs_put(path, line) ? -1 : 0;
}
int auth_pass_ok(const char *user, const char *plain) {
    char path[96], have[64];
    u8 b[64];
    u32 got = 0;
    int i = 0;
    if (!user || !plain || !plain[0]) return 0;
    user_path(path, 96, user, "pass");
    if (ifs_read(path, b, 63, &got)) return 0;
    while (i < (int)got && b[i] != '\n' && b[i] != '\r' && i + 1 < 64) {
        have[i] = (char)b[i];
        i++;
    }
    have[i] = 0;
    if (have[0] == 'H' && have[1] == ':') {
        u32 want = parse_hex8(have + 2);
        return pass_hash(plain) == want;
    }
    /* Legacy plaintext — accept once, then upgrade to hash. */
    if (streq(have, plain)) {
        if (streq(user, "root")) root_pass_once = 1;
        auth_pass_set(user, plain);
        return 1;
    }
    return 0;
}

/* Root account is untouchable by votes / non-root managers. */
static int root_sacred_target(const char *target) {
    return target && streq(target, "root");
}
static int forbidden_action(const char *action) {
    if (!action || !action[0]) return 1;
    if (streq(action, "pass") || streq(action, "password") || streq(action, "root") ||
        streq(action, "login") || streq(action, "impersonate") || streq(action, "rename_root"))
        return 1;
    return 0;
}

/* —— roles / caps —— */
int auth_is_root(const char *user) { return user && streq(user, "root"); }

static int has_admin_file(const char *user) {
    char path[96];
    u32 n = 0;
    user_path(path, 96, user, "admin");
    return ifs_stat(path, &n) == 0;
}
static int has_inherit(const char *user) {
    char path[96];
    u8 b[8];
    u32 got = 0;
    user_path(path, 96, user, "inherit");
    if (ifs_read(path, b, 7, &got)) return 0;
    return got > 0 && b[0] == '1';
}
static int line_has_action(const char *line, const char *action) {
    char w[40];
    const char *p = line;
    if (!next_word(&p, w, 40)) return 0;
    return streq(w, action) || streq(w, "*");
}
static int caps_has(const char *user, const char *action) {
    char path[96];
    u8 b[1024];
    u32 got = 0;
    int at = 0;
    user_path(path, 96, user, "caps");
    if (ifs_read(path, b, 1023, &got) || got < 1) return 0;
    b[got < 1023 ? got : 1023] = 0;
    while (at < (int)got) {
        char line[96];
        int k = 0;
        while (at < (int)got && b[at] != '\n' && k < 95) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        if (line[0] == '#' || !line[0]) continue;
        if (line_has_action(line, action)) return 1;
    }
    return 0;
}
int auth_is_admin(const char *user) {
    if (!user || !user[0]) return 0;
    if (auth_is_root(user)) return 1;
    if (has_admin_file(user)) return 1;
    if (caps_has(user, "admin")) return 1;
    return 0;
}
int auth_may(const char *user, const char *action) {
    if (!user || !action) return 0;
    if (auth_is_root(user)) return 1;
    /* Classic (democracy off): only root customizes users/permissions.
       Runtime caps from prior grants still apply (halt, etc.). */
    if (!auth_gov_enabled()) {
        if (streq(action, "user_add") || streq(action, "user_del") || streq(action, "grant") ||
            streq(action, "inherit") || streq(action, "admin") || streq(action, "theme_system"))
            return 0;
    }
    if (streq(action, "admin") || streq(action, "user_add") || streq(action, "user_del") ||
        streq(action, "del_any") || streq(action, "halt") || streq(action, "logout") ||
        streq(action, "theme_system")) {
        if (auth_is_admin(user)) {
            if (has_inherit(user)) return 1; /* root allowed full inherit */
            if (caps_has(user, action) || caps_has(user, "*")) return 1;
            /* Admin marker: core set (not grant/inherit — those are root/vote) */
            if (has_admin_file(user) && !streq(action, "grant") && !streq(action, "inherit") &&
                !streq(action, "user_add") && !streq(action, "user_del") &&
                !streq(action, "theme_system"))
                return 1;
        }
    }
    if (caps_has(user, action) || caps_has(user, "*")) return 1;
    if (streq(action, "vote") || streq(action, "propose")) {
        /* democracy participants listed in users/root/auth/voters */
        char path[80];
        u8 b[512];
        u32 got = 0;
        int at = 0;
        copy_z(path, 80, "/users/root/auth/voters");
        if (ifs_read(path, b, 511, &got)) return 0;
        while (at < (int)got) {
            char line[40];
            int k = 0;
            while (at < (int)got && b[at] != '\n' && k < 39) line[k++] = (char)b[at++];
            if (at < (int)got && b[at] == '\n') at++;
            line[k] = 0;
            if (streq(line, user)) return 1;
        }
        return 0;
    }
    return 0;
}

/* Collapse // and drop trailing / (except root). Leading / always. */
static void path_norm(char *out, int cap, const char *in) {
    int i = 0, n = 0;
    if (cap < 2) return;
    if (!in) in = "";
    out[n++] = '/';
    while (in[i] == '/') i++;
    while (in[i] && n + 1 < cap) {
        if (in[i] == '/') {
            if (out[n - 1] != '/') out[n++] = '/';
            i++;
            continue;
        }
        out[n++] = in[i++];
    }
    if (n > 1 && out[n - 1] == '/') n--;
    out[n] = 0;
}
static int path_is_under(const char *path, const char *base) {
    int i = 0;
    if (!path || !base) return 0;
    if (streq(base, "/")) return 1; /* everything is under root */
    while (base[i] && path[i] && base[i] == path[i]) i++;
    if (base[i]) return 0;
    return path[i] == 0 || path[i] == '/';
}
static int caps_see_allows(const char *user, const char *norm) {
    char path[96];
    u8 b[1024];
    u32 got = 0;
    int at = 0;
    user_path(path, 96, user, "caps");
    if (ifs_read(path, b, 1023, &got) || got < 1) return 0;
    b[got < 1023 ? got : 1023] = 0;
    while (at < (int)got) {
        char line[96], act[40], par[80], grant[96];
        const char *p;
        int k = 0;
        while (at < (int)got && b[at] != '\n' && k < 95) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        if (line[0] == '#' || !line[0]) continue;
        p = line;
        if (!next_word(&p, act, 40)) continue;
        if (streq(act, "*")) return 1;
        if (!streq(act, "see") && !streq(act, "see_any")) continue;
        if (!next_word(&p, par, 80) || !par[0] || streq(par, "*")) return 1;
        path_norm(grant, 96, par);
        if (path_is_under(norm, grant)) return 1;
    }
    return 0;
}
int auth_may_see(const char *user, const char *path) {
    char home[80], norm[160];
    if (!user || !user[0]) return 0;
    if (auth_is_root(user)) return 1;
    /* Higher-up with root inherit may browse the tree root allows them. */
    if (auth_is_admin(user) && has_inherit(user)) return 1;
    path_norm(norm, 160, path && path[0] ? path : "/");
    user_path(home, 80, user, 0);
    if (path_is_under(norm, home)) return 1;
    if (caps_has(user, "*")) return 1;
    if (caps_see_allows(user, norm)) return 1;
    return 0;
}

static int caps_rewrite(const char *user, const char *drop_action, const char *add_line) {
    char path[96], out[1200];
    u8 b[1024];
    u32 got = 0;
    int at = 0, n = 0, found = 0;
    user_path(path, 96, user, "caps");
    if (!ifs_read(path, b, 1023, &got)) {
        b[got < 1023 ? got : 1023] = 0;
        while (at < (int)got && n + 80 < 1200) {
            char line[96];
            int k = 0;
            while (at < (int)got && b[at] != '\n' && k < 95) line[k++] = (char)b[at++];
            if (at < (int)got && b[at] == '\n') at++;
            line[k] = 0;
            if (!line[0]) continue;
            if (drop_action && line_has_action(line, drop_action)) {
                found = 1;
                continue;
            }
            {
                const char *p = line;
                while (*p && n + 1 < 1200) out[n++] = *p++;
                out[n++] = '\n';
            }
        }
    }
    if (add_line && add_line[0]) {
        const char *p = add_line;
        while (*p && n + 1 < 1200) out[n++] = *p++;
        if (n + 1 < 1200) out[n++] = '\n';
        found = 1;
    }
    out[n] = 0;
    if (!out[0]) {
        ifs_del(path);
        return 0;
    }
    return ifs_put(path, out) ? -1 : 0;
}

/* Rank: root=3, admin=2, user=1 — classic revoke only downward.
 * Democracy tally uses force=1 and may strip upward. */
static int rank_of(const char *user) {
    if (auth_is_root(user)) return 3;
    if (auth_is_admin(user)) return 2;
    return 1;
}

/* Shields only bind while democracy is ON. When democracy is off, classic
 * user management steps forward and shields step aside (files may remain). */
static int shields_bind(void) { return auth_gov_enabled(); }

static void shield_path(char *path, int cap, const char *target, const char *action) {
    int n = 0;
    const char *a = action && action[0] ? action : "any";
    const char *t = target ? target : "";
    copy_z(path, cap, "/users/root/auth/shield/");
    while (path[n]) n++;
    while (*t && n + 1 < cap) path[n++] = *t++;
    if (n + 1 < cap) path[n++] = '_';
    while (*a && n + 1 < cap) path[n++] = *a++;
    path[n] = 0;
}
static void shield_set(const char *target, const char *action, int on) {
    char path[96];
    if (!target || !target[0]) return;
    auth_init();
    shield_path(path, 96, target, action);
    if (!on) ifs_del(path);
    else ifs_put(path, "1\n");
}
static int shield_on(const char *target, const char *action) {
    char path[96];
    u8 b[8];
    u32 got = 0;
    if (!target || !target[0]) return 0;
    shield_path(path, 96, target, action);
    if (ifs_read(path, b, 7, &got) == 0 && got > 0) return 1;
    /* also honor a blanket "any" shield for this user */
    if (action && action[0] && !streq(action, "any")) {
        shield_path(path, 96, target, "any");
        if (ifs_read(path, b, 7, &got) == 0 && got > 0) return 1;
    }
    return 0;
}
int auth_revoke_blocked(const char *target, const char *action) {
    if (!shields_bind()) return 0; /* democracy aside → classic always free */
    return shield_on(target, action);
}

/*
 * Shared apply language for permit + gov.
 * force=1: democracy tally (may go upward; ignores shields for the apply itself).
 * Returns 0 ok, -1 bad args, -2 need grant, -3 downward only, -4 democracy blocks.
 */
static int apply_cap(const char *actor, const char *target, const char *action, const char *param,
                     int do_grant, int force) {
    char line[96];
    int n = 0;
    if (!actor || !actor[0] || !target || !target[0] || !action || !action[0]) return -1;
    if (!user_exists(target)) return -1;
    /* Cosmic: nobody alters root's identity/caps/admin via manage or vote */
    if (root_sacred_target(target)) return -11;
    if (forbidden_action(action)) return -11;
    if (!force && !do_grant && auth_revoke_blocked(target, action)) return -4;
    if (!force && !auth_is_root(actor)) {
        /* Democracy on → customize only by vote. Off → only root manages. */
        if (auth_gov_enabled()) return -12;
        return -2;
    }
    if (streq(action, "inherit")) {
        char path[96];
        if (streq(target, "root")) return -3;
        if (do_grant) {
            if (!force && !auth_is_root(actor)) return -2;
            if (!auth_is_admin(target)) {
                user_path(path, 96, target, "admin");
                ifs_put(path, "1\n");
            }
            user_path(path, 96, target, "inherit");
            return ifs_put(path, "1\n") ? -1 : 0;
        }
        user_path(path, 96, target, "inherit");
        ifs_del(path);
        return 0;
    }
    if (streq(action, "admin")) {
        char path[96];
        user_path(path, 96, target, "admin");
        if (do_grant) ifs_put(path, "1\n");
        else ifs_del(path);
    }
    if (do_grant) {
        while (action[n] && n + 1 < 40) {
            line[n] = action[n];
            n++;
        }
        if (param && param[0] && n + 2 < 96) {
            line[n++] = ' ';
            while (*param && n + 1 < 96) line[n++] = *param++;
        }
        line[n] = 0;
        return caps_rewrite(target, action, line);
    }
    return caps_rewrite(target, action, 0);
}

int auth_grant(const char *actor, const char *target, const char *action, const char *param) {
    return apply_cap(actor, target, action, param, 1, 0);
}
int auth_revoke(const char *actor, const char *target, const char *action) {
    return apply_cap(actor, target, action, 0, 0, 0);
}
int auth_inherit_set(const char *actor, const char *target, int on) {
    return apply_cap(actor, target, "inherit", 0, on ? 1 : 0, 0);
}

static int democracy_force_on(const char *by); /* defined with gov toggle log */
static int is_restore_motion(const char *action, const char *target);

/* Normalize permit/gov verbs into op + action (+ optional param).
 * Same words both modes: grant revoke admin unadmin inherit shield unshield. */
static int norm_motion(const char *verb, const char *arg, const char *note, char *op, int oc,
                       char *act, int ac, char *par, int pc) {
    op[0] = act[0] = par[0] = 0;
    if (!verb || !verb[0]) return -1;
    if (streq(verb, "restore") || streq(verb, "challenge") || streq(verb, "gov_on") ||
        streq(verb, "democracy_on")) {
        copy_z(op, oc, "restore");
        copy_z(act, ac, "restore");
        return 0;
    }
    if (streq(verb, "grant")) {
        copy_z(op, oc, "grant");
        copy_z(act, ac, arg && arg[0] ? arg : (note && note[0] ? note : ""));
        if (note && note[0] && arg && arg[0]) copy_z(par, pc, note);
        return act[0] ? 0 : -1;
    }
    if (streq(verb, "revoke")) {
        copy_z(op, oc, "revoke");
        copy_z(act, ac, arg && arg[0] ? arg : (note && note[0] ? note : ""));
        return act[0] ? 0 : -1;
    }
    if (streq(verb, "admin")) {
        copy_z(op, oc, "grant");
        copy_z(act, ac, "admin");
        return 0;
    }
    if (streq(verb, "unadmin") || streq(verb, "revoke_admin")) {
        copy_z(op, oc, "revoke");
        copy_z(act, ac, "admin");
        return 0;
    }
    if (streq(verb, "inherit")) {
        copy_z(op, oc, "inherit");
        copy_z(act, ac, "inherit");
        copy_z(par, pc, (arg && (streq(arg, "on") || streq(arg, "1") || streq(arg, "off") ||
                                 streq(arg, "0")))
                            ? arg
                            : (note && note[0] ? note : "on"));
        return 0;
    }
    if (streq(verb, "shield") || streq(verb, "unshield")) {
        copy_z(op, oc, verb);
        copy_z(act, ac, arg && arg[0] ? arg : (note && note[0] ? note : "any"));
        return 0;
    }
    /* Bare capability word → grant that cap (gov propose halt bob  OR permit-style) */
    copy_z(op, oc, "grant");
    copy_z(act, ac, verb);
    if (arg && arg[0]) copy_z(par, pc, arg);
    return 0;
}

/* Democracy force-apply of a normalized motion. Never leaves half-state.
 * Still cannot touch sacred root or passwords. */
static int apply_motion_force(const char *target, const char *op, const char *act, const char *par) {
    int r = 0;
    if (!target || !op || !act) return -1;
    /* Public restore: turn democracy back on (challenge passed). */
    if (streq(op, "restore") || (streq(op, "grant") && streq(act, "restore"))) {
        return democracy_force_on("public");
    }
    if (is_restore_motion(op, target) || is_restore_motion(act, target)) {
        return democracy_force_on("public");
    }
    if (root_sacred_target(target)) return -11;
    if (forbidden_action(act)) return -11;
    if (!user_exists(target) && !streq(op, "unshield") && !streq(op, "shield")) return -1;
    if (streq(op, "grant")) {
        /* "*" ok for non-root: full customize via vote under root as top */
        r = apply_cap("root", target, act, par, 1, 1);
    } else if (streq(op, "revoke")) {
        shield_set(target, act, 0);
        r = apply_cap("root", target, act, 0, 0, 1);
    } else if (streq(op, "inherit")) {
        int on = !(streq(par, "off") || streq(par, "0"));
        if (on) shield_set(target, "inherit", 0);
        r = apply_cap("root", target, "inherit", 0, on, 1);
    } else if (streq(op, "shield")) {
        if (root_sacred_target(target)) return -11;
        shield_set(target, act, 1);
        r = 0;
    } else if (streq(op, "unshield")) {
        shield_set(target, act, 0);
        r = 0;
    } else {
        r = -1;
    }
    return r < 0 ? r : 0;
}
void auth_caps_list(const char *user) {
    char path[96];
    u8 b[1024];
    u32 got = 0;
    int at = 0;
    if (!user) return;
    prints("user ");
    eko(user);
    if (auth_is_root(user)) eko("role root");
    else if (auth_is_admin(user)) eko(has_inherit(user) ? "role admin inherit" : "role admin");
    else eko("role user");
    user_path(path, 96, user, "caps");
    if (ifs_read(path, b, 1023, &got) || got < 1) {
        eko("caps none");
        return;
    }
    eko("caps:");
    while (at < (int)got) {
        char line[96];
        int k = 0;
        while (at < (int)got && b[at] != '\n' && k < 95) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        if (line[0]) eko(line);
    }
}

/* —— democracy —— */
void auth_init(void) {
    /* Account/permission state lives under root's user tree — no top-level /gov. */
    ifs_mkdir("/users");
    ifs_mkdir("/users/root");
    ifs_mkdir("/users/root/auth");
    ifs_mkdir("/users/root/auth/votes");
    ifs_mkdir("/users/root/auth/shield");
    ifs_mkdir("/users/root/auth/ballots");
    /* Drop empty legacy top-level /gov if a prior build left one. */
    ifs_del("/gov");
}
/* Forward decls used by toggle log + restore challenge (defined below). */
static int load_vote(int id, char *body, int cap, u32 *got);
static int field_get(const char *body, const char *key, char *out, int cap);
static void vote_path(int id, char *path, int cap);
static int open_motion_exists(const char *store_act, const char *target, const char *store_note);
static int next_vote_id(void);
static int is_voter(const char *user);
int auth_gov_enabled(void) {
    u8 b[8];
    u32 got = 0;
    if (ifs_read("/users/root/auth/democracy.on", b, 7, &got)) return 0;
    return got > 0 && b[0] == '1';
}
int auth_gov_delithium(void) {
    u8 b[8];
    u32 got = 0;
    if (ifs_read("/users/root/auth/delithium.on", b, 7, &got)) return 0;
    return got > 0 && b[0] == '1';
}
int auth_gov_delithium_set(const char *actor, int on) {
    if (!actor || !auth_is_root(actor)) return -2;
    auth_init();
    return ifs_put("/users/root/auth/delithium.on", on ? "1\n" : "0\n") ? -1 : 0;
}

/* Append-only democracy toggle ledger. Shell rewrite blocked below root. */
static void gov_log_append(const char *kind, const char *who) {
    u8 old[1536];
    u32 got = 0;
    char out[1600];
    int n = 0;
    const char *k = kind ? kind : "?";
    const char *w = who && who[0] ? who : "?";
    auth_init();
    if (!ifs_read("/users/root/auth/toggle.log", old, 1535, &got) && got > 0) {
        u32 i;
        if (got > 1400) {
            /* Keep the tail so the ledger never dies; oldest lines drop. */
            u32 start = got - 1400;
            while (start < got && old[start] != '\n') start++;
            if (start < got) start++;
            for (i = start; i < got && n + 1 < 1500; i++) out[n++] = (char)old[i];
        } else {
            for (i = 0; i < got && n + 1 < 1500; i++) out[n++] = (char)old[i];
        }
    }
    while (*k && n + 1 < 1580) out[n++] = *k++;
    out[n++] = ' ';
    while (*w && n + 1 < 1590) out[n++] = *w++;
    out[n++] = '\n';
    out[n] = 0;
    ifs_put("/users/root/auth/toggle.log", out);
}
void auth_gov_log_show(void) {
    u8 b[1600];
    u32 got = 0;
    int at = 0;
    eko("toggle log:");
    if (ifs_read("/users/root/auth/toggle.log", b, 1599, &got) || got < 1) {
        eko("(empty)");
        return;
    }
    while (at < (int)got) {
        char line[96];
        int k = 0;
        while (at < (int)got && b[at] != '\n' && k < 95) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        if (line[0]) eko(line);
    }
}
static int is_restore_motion(const char *action, const char *target) {
    if (!action || !target) return 0;
    if ((streq(action, "restore") || streq(action, "challenge") || streq(action, "gov_on") ||
         streq(action, "democracy_on")) &&
        (streq(target, "democracy") || streq(target, "gov") || streq(target, "on")))
        return 1;
    return 0;
}
static int vote_is_challenge(int id) {
    char body[512], action[40], target[40], st[16];
    u32 got = 0;
    if (load_vote(id, body, 512, &got)) return 0;
    body[got < 511 ? got : 511] = 0;
    field_get(body, "status", st, 16);
    if (!streq(st, "open")) return 0;
    field_get(body, "action", action, 40);
    field_get(body, "target", target, 40);
    return is_restore_motion(action, target);
}
static int open_challenge_id(void) {
    char names[32][40];
    unsigned char isdir[32];
    int n, i;
    n = ifs_names("/users/root/auth/votes", names, isdir, 32);
    if (n < 1) return 0;
    for (i = 0; i < n; i++) {
        char body[512], st[16], a[48], t[40];
        u32 got = 0;
        int id = 0;
        const char *p = names[i];
        while (*p >= '0' && *p <= '9') {
            id = id * 10 + (*p - '0');
            p++;
        }
        if (id < 1 || load_vote(id, body, 512, &got)) continue;
        body[got < 511 ? got : 511] = 0;
        field_get(body, "status", st, 16);
        if (!streq(st, "open")) continue;
        field_get(body, "action", a, 48);
        field_get(body, "target", t, 40);
        if (is_restore_motion(a, t)) return id;
    }
    return 0;
}
static void close_challenge_votes(const char *status) {
    char names[32][40];
    unsigned char isdir[32];
    int n, i;
    const char *st = status && status[0] ? status : "closed";
    n = ifs_names("/users/root/auth/votes", names, isdir, 32);
    for (i = 0; i < n; i++) {
        char body[512], action[40], target[40], ost[16], out[600];
        char idb[12], by[40], ylist[200], nlist[200], note[80];
        u32 got = 0;
        int id = 0, nn = 0, pi;
        const char *p = names[i];
        while (*p >= '0' && *p <= '9') {
            id = id * 10 + (*p - '0');
            p++;
        }
        if (id < 1 || load_vote(id, body, 512, &got)) continue;
        body[got < 511 ? got : 511] = 0;
        field_get(body, "status", ost, 16);
        if (!streq(ost, "open")) continue;
        field_get(body, "action", action, 40);
        field_get(body, "target", target, 40);
        if (!is_restore_motion(action, target)) continue;
        field_get(body, "id", idb, 12);
        field_get(body, "by", by, 40);
        field_get(body, "yes", ylist, 200);
        field_get(body, "no", nlist, 200);
        field_get(body, "note", note, 80);
        {
            const char *parts[] = {"id ", idb, "\nby ", by, "\naction ", action, "\ntarget ",
                                   target, "\nstatus ", st, "\nyes ", ylist, "\nno ", nlist,
                                   "\nnote ", note, "\n"};
            for (pi = 0; pi < (int)(sizeof parts / sizeof parts[0]); pi++) {
                const char *q = parts[pi];
                if (!q) continue;
                while (*q && nn + 1 < 600) out[nn++] = *q++;
            }
            out[nn] = 0;
        }
        {
            char path[96];
            vote_path(id, path, 96);
            ifs_put(path, out);
        }
    }
}
/* Public restore challenge — runs while democracy is off; root cannot cancel via shell. */
int auth_gov_challenge_open(const char *actor, const char *note) {
    char path[96], body[400], num[12], store_note[80];
    int id, n = 0, dup;
    if (!actor || (!is_voter(actor) && !auth_is_root(actor) && !auth_may(actor, "propose")))
        return -2;
    auth_init();
    dup = open_challenge_id();
    if (dup) {
        prints("challenge open ");
        {
            char d[12];
            itoa_u(dup, d);
            eko(d);
        }
        return -9;
    }
    copy_z(store_note, 80, note && note[0] ? note : "off unjustified");
    id = next_vote_id();
    itoa_u(id, num);
    copy_z(path, 96, "/users/root/auth/votes/");
    {
        int i = 0, p = 0;
        while (path[p]) p++;
        while (num[i] && p + 1 < 90) path[p++] = num[i++];
        path[p++] = '.';
        path[p++] = 'v';
        path[p++] = 0;
    }
    {
        const char *parts[] = {"id ", num, "\nby ", actor, "\naction restore\ntarget democracy\n"
                               "status open\nyes \nno \nnote ",
                               store_note, "\n"};
        int pi;
        for (pi = 0; pi < (int)(sizeof parts / sizeof parts[0]); pi++) {
            const char *p = parts[pi];
            if (!p) continue;
            while (*p && n + 1 < 400) body[n++] = *p++;
        }
        body[n] = 0;
    }
    if (ifs_put(path, body)) return -1;
    prints("challenge ");
    eko(num);
    return id;
}
static int democracy_force_on(const char *by) {
    auth_init();
    if (ifs_put("/users/root/auth/democracy.on", "1\n")) return -1;
    gov_log_append("on", by && by[0] ? by : "public");
    return 0;
}
int auth_gov_set(const char *actor, int on) {
    if (!actor || !auth_is_root(actor)) return -2;
    auth_init();
    /* Off: democracy steps aside. Shield files may remain but do not bind.
       Classic permit/admin/user management works with no backfire.
       Public may open a restore challenge separate from root. */
    if (!on) {
        ifs_put("/users/root/auth/democracy.on", "0\n");
        gov_log_append("off", actor);
        /* Auto-open public challenge so the people can reverse an unjust off. */
        if (!open_challenge_id()) {
            char note[80];
            int n = 0;
            const char *p = "off by ";
            while (*p && n + 1 < 80) note[n++] = *p++;
            p = actor;
            while (*p && n + 1 < 80) note[n++] = *p++;
            note[n] = 0;
            auth_gov_challenge_open(actor, note);
        }
        return 0;
    }
    close_challenge_votes("superseded");
    gov_log_append("on", actor);
    return ifs_put("/users/root/auth/democracy.on", "1\n") ? -1 : 0;
}
/* Path lock for shell put/del/ren. Challenge vote files: locked for all (auth-only).
 * toggle.log: locked for everyone below root. */
int auth_gov_shell_locked(const char *path) {
    const char *p, *file;
    int dig;
    if (!path || !path[0]) return 0;
    p = path;
    if (streq(p, "/users/root/auth/toggle.log") || streq(p, "users/root/auth/toggle.log") ||
        streq(p, "/gov/toggle.log") || streq(p, "gov/toggle.log") || streq(p, "toggle.log")) {
        if (auth_is_root(os_user())) return 0; /* root may rewrite ledger if they insist */
        return 1;
    }
    file = 0;
    if (startswith(p, "/users/root/auth/votes/"))
        file = p + 22; /* after /users/root/auth/votes/ */
    else if (startswith(p, "users/root/auth/votes/"))
        file = p + 21; /* after users/root/auth/votes/ */
    else if (startswith(p, "/gov/votes/"))
        file = p + 11; /* legacy */
    else if (startswith(p, "gov/votes/"))
        file = p + 10;
    else {
        /* bare 12.v while cwd may be votes dir — lock any open challenge id.v */
        const char *q = p;
        dig = 0;
        while (*q >= '0' && *q <= '9') {
            dig = dig * 10 + (*q - '0');
            q++;
        }
        if (dig > 0 && q[0] == '.' && q[1] == 'v' && q[2] == 0) {
            if (vote_is_challenge(dig)) return 1;
        }
        return 0;
    }
    dig = 0;
    while (*file >= '0' && *file <= '9') {
        dig = dig * 10 + (*file - '0');
        file++;
    }
    if (dig > 0 && ((file[0] == '.' && file[1] == 'v' && file[2] == 0) || file[0] == 0)) {
        if (vote_is_challenge(dig)) return 1; /* even root: challenge is public-only */
    }
    return 0;
}
static int is_voter(const char *user) {
    u8 b[512];
    u32 got = 0;
    int at = 0;
    if (auth_is_root(user)) return 1;
    if (ifs_read("/users/root/auth/voters", b, 511, &got)) return 0;
    while (at < (int)got) {
        char line[40];
        int k = 0;
        while (at < (int)got && b[at] != '\n' && k < 39) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        if (streq(line, user)) return 1;
    }
    return 0;
}
int auth_gov_voter(const char *actor, const char *user, int add) {
    u8 b[512];
    u32 got = 0;
    char out[560];
    int at = 0, n = 0, have = 0;
    if (!auth_is_root(actor)) return -2;
    if (!user_exists(user)) return -1;
    auth_init();
    if (!ifs_read("/users/root/auth/voters", b, 511, &got)) {
        while (at < (int)got && n + 40 < 560) {
            char line[40];
            int k = 0;
            while (at < (int)got && b[at] != '\n' && k < 39) line[k++] = (char)b[at++];
            if (at < (int)got && b[at] == '\n') at++;
            line[k] = 0;
            if (!line[0]) continue;
            if (streq(line, user)) {
                have = 1;
                if (!add) continue;
            }
            {
                const char *p = line;
                while (*p && n + 1 < 560) out[n++] = *p++;
                out[n++] = '\n';
            }
        }
    }
    if (add && !have) {
        const char *p = user;
        while (*p && n + 1 < 560) out[n++] = *p++;
        out[n++] = '\n';
    }
    out[n] = 0;
    if (!out[0]) {
        ifs_del("/users/root/auth/voters");
        return 0;
    }
    return ifs_put("/users/root/auth/voters", out) ? -1 : 0;
}
void auth_gov_voters_list(void) {
    u8 b[512];
    u32 got = 0;
    int at = 0;
    eko(auth_gov_enabled() ? "democracy on" : "democracy off");
    eko("voters:");
    if (ifs_read("/users/root/auth/voters", b, 511, &got) || got < 1) {
        eko("(none — root always votes)");
        return;
    }
    while (at < (int)got) {
        char line[40];
        int k = 0;
        while (at < (int)got && b[at] != '\n' && k < 39) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        if (line[0]) eko(line);
    }
}
static int next_vote_id(void) {
    u8 b[16];
    u32 got = 0;
    int id = 1;
    char num[12], line[20];
    if (!ifs_read("/users/root/auth/next_id", b, 15, &got) && got > 0) {
        b[got < 15 ? got : 15] = 0;
        id = atoi_u((char *)b);
        if (id < 1) id = 1;
    }
    itoa_u(id + 1, num);
    {
        int i = 0;
        while (num[i] && i < 18) {
            line[i] = num[i];
            i++;
        }
        line[i++] = '\n';
        line[i] = 0;
    }
    ifs_put("/users/root/auth/next_id", line);
    return id;
}
static int open_motion_exists(const char *store_act, const char *target, const char *store_note) {
    char names[32][40];
    unsigned char isdir[32];
    int n, i;
    n = ifs_names("/users/root/auth/votes", names, isdir, 32);
    if (n < 1) return 0;
    for (i = 0; i < n; i++) {
        char body[512], st[16], a[48], t[40], note[80];
        u32 got = 0;
        int id = 0;
        const char *p = names[i];
        /* name like 3.v */
        while (*p >= '0' && *p <= '9') {
            id = id * 10 + (*p - '0');
            p++;
        }
        if (id < 1 || load_vote(id, body, 512, &got)) continue;
        body[got < 511 ? got : 511] = 0;
        field_get(body, "status", st, 16);
        if (!streq(st, "open")) continue;
        field_get(body, "action", a, 48);
        field_get(body, "target", t, 40);
        field_get(body, "note", note, 80);
        if (streq(a, store_act) && streq(t, target) && streq(note, store_note ? store_note : ""))
            return id;
    }
    return 0;
}
int auth_gov_propose(const char *actor, const char *action, const char *target, const char *note) {
    char path[96], body[400], num[12], op[16], act[40], par[40], store_act[48], store_note[80];
    int id, n = 0, dup;
    store_act[0] = store_note[0] = 0;
    if (!action || !action[0] || !target || !target[0]) return -1;
    /* Public restore challenge: allowed while democracy is off (separate from root). */
    if (is_restore_motion(action, target)) {
        if (auth_gov_enabled()) {
            /* Already on — no need to challenge */
            eko("democracy already on");
            return -1;
        }
        return auth_gov_challenge_open(actor, note);
    }
    if (!auth_gov_enabled()) return -5;
    if (!actor || (!is_voter(actor) && !auth_may(actor, "propose"))) return -2;
    if (!user_exists(target) && !streq(action, "unshield") && !streq(action, "shield")) return -1;
    if (root_sacred_target(target)) return -11; /* never vote about root account */
    if (forbidden_action(action) || (note && forbidden_action(note))) return -11;
    /* Same language as permit — normalize before store */
    if (norm_motion(action, note && note[0] ? note : 0, 0, op, 16, act, 40, par, 40)) return -1;
    if (root_sacred_target(target) || forbidden_action(act)) return -11;
    if (streq(op, "grant") && streq(act, "admin")) copy_z(store_act, 48, "admin");
    else if (streq(op, "revoke") && streq(act, "admin")) copy_z(store_act, 48, "unadmin");
    else if (streq(op, "inherit")) {
        copy_z(store_act, 48, "inherit");
        copy_z(store_note, 80, par[0] ? par : "on");
    } else if (streq(op, "shield") || streq(op, "unshield")) {
        copy_z(store_act, 48, op);
        copy_z(store_note, 80, act);
    } else if (streq(op, "grant")) {
        copy_z(store_act, 48, "grant");
        copy_z(store_note, 80, act);
    } else if (streq(op, "revoke")) {
        copy_z(store_act, 48, "revoke");
        copy_z(store_note, 80, act);
    } else {
        copy_z(store_act, 48, action);
        copy_z(store_note, 80, note ? note : "");
    }
    auth_init();
    /* Anti multi-election fraud: one open motion per action+target+note */
    dup = open_motion_exists(store_act, target, store_note);
    if (dup) {
        prints("open already ");
        {
            char d[12];
            itoa_u(dup, d);
            eko(d);
        }
        return -9;
    }
    id = next_vote_id();
    itoa_u(id, num);
    copy_z(path, 96, "/users/root/auth/votes/");
    {
        int i = 0, p = 0;
        while (path[p]) p++;
        while (num[i] && p + 1 < 90) path[p++] = num[i++];
        path[p++] = '.';
        path[p++] = 'v';
        path[p++] = 0;
    }
    {
        const char *parts[] = {"id ", num, "\nby ", actor, "\naction ", store_act, "\ntarget ",
                               target, "\nstatus open\nyes \nno \nnote ", store_note, "\n"};
        int pi;
        for (pi = 0; pi < (int)(sizeof parts / sizeof parts[0]); pi++) {
            const char *p = parts[pi];
            if (!p) continue;
            while (*p && n + 1 < 400) body[n++] = *p++;
        }
        body[n] = 0;
    }
    if (ifs_put(path, body)) return -1;
    prints("vote ");
    eko(num);
    return id;
}
static int load_vote(int id, char *body, int cap, u32 *got) {
    char path[96], num[12];
    int p = 0, i = 0;
    itoa_u(id, num);
    copy_z(path, 96, "/users/root/auth/votes/");
    while (path[p]) p++;
    while (num[i] && p + 1 < 90) path[p++] = num[i++];
    path[p++] = '.';
    path[p++] = 'v';
    path[p] = 0;
    return ifs_read(path, (u8 *)body, (u32)(cap - 1), got);
}
static void vote_path(int id, char *path, int cap) {
    char num[12];
    int p = 0, i = 0;
    itoa_u(id, num);
    copy_z(path, cap, "/users/root/auth/votes/");
    while (path[p]) p++;
    while (num[i] && p + 1 < cap - 3) path[p++] = num[i++];
    path[p++] = '.';
    path[p++] = 'v';
    path[p] = 0;
}
static int field_get(const char *body, const char *key, char *out, int cap) {
    const char *p = body;
    int kl = 0;
    while (key[kl]) kl++;
    out[0] = 0;
    while (*p) {
        if (startswith(p, key) && p[kl] == ' ') {
            p += kl + 1;
            {
                int i = 0;
                while (*p && *p != '\n' && i + 1 < cap) out[i++] = *p++;
                out[i] = 0;
            }
            return 1;
        }
        while (*p && *p != '\n') p++;
        if (*p == '\n') p++;
    }
    return 0;
}
static int name_in_list(const char *list, const char *name) {
    const char *p = list;
    char w[40];
    while (*p) {
        int i = 0;
        while (*p == ' ' || *p == ',') p++;
        while (*p && *p != ' ' && *p != ',' && i + 1 < 40) w[i++] = *p++;
        w[i] = 0;
        if (w[0] && streq(w, name)) return 1;
    }
    return 0;
}
static void list_add(char *list, int cap, const char *name) {
    int n = 0;
    if (name_in_list(list, name)) return;
    while (list[n]) n++;
    if (n && n + 1 < cap) list[n++] = ' ';
    while (*name && n + 1 < cap) list[n++] = *name++;
    list[n] = 0;
}
static int count_names(const char *list) {
    int c = 0;
    const char *p = list;
    while (*p) {
        while (*p == ' ' || *p == ',') p++;
        if (!*p) break;
        c++;
        while (*p && *p != ' ' && *p != ',') p++;
    }
    return c;
}
static int count_voters(void) {
    u8 b[512];
    u32 got = 0;
    int at = 0, c = 1; /* root always */
    if (ifs_read("/users/root/auth/voters", b, 511, &got)) return 1;
    while (at < (int)got) {
        char line[40];
        int k = 0;
        while (at < (int)got && b[at] != '\n' && k < 39) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        /* Skip gone accounts so stale voter lines cannot backfire quorum */
        if (line[0] && !streq(line, "root") && user_exists(line)) c++;
    }
    return c;
}
/* Restore challenge is separate from root: majority of enrolled public voters only. */
static int count_public_voters(void) {
    u8 b[512];
    u32 got = 0;
    int at = 0, c = 0;
    if (ifs_read("/users/root/auth/voters", b, 511, &got)) return 0;
    while (at < (int)got) {
        char line[40];
        int k = 0;
        while (at < (int)got && b[at] != '\n' && k < 39) line[k++] = (char)b[at++];
        if (at < (int)got && b[at] == '\n') at++;
        line[k] = 0;
        if (line[0] && !streq(line, "root") && user_exists(line)) c++;
    }
    return c;
}
/* Strict majority: yes/total > 50.0000000001%  ≈  yes*2 > total  for integers,
   and for even totals require yes > total/2 (same as yes*2 > total). */
static int majority_yes(int yes, int total) {
    if (total < 1) return 0;
    /* yes/total > 500000000001/1000000000000 */
    /* use yes * 1000000000000 > total * 500000000001 — too big for 32-bit.
       Equivalent for small N: yes * 2 > total. */
    return yes * 2 > total;
}
static void ballot_path(int id, const char *user, char *path, int cap) {
    char num[12];
    int n = 0;
    itoa_u(id, num);
    copy_z(path, cap, "/users/root/auth/ballots/");
    while (path[n]) n++;
    {
        int i = 0;
        while (num[i] && n + 1 < cap) path[n++] = num[i++];
    }
    if (n + 1 < cap) path[n++] = '_';
    while (user && *user && n + 1 < cap) path[n++] = *user++;
    path[n] = 0;
}
static int ballot_locked(int id, const char *user) {
    char path[96];
    u32 n = 0;
    ballot_path(id, user, path, 96);
    return ifs_stat(path, &n) == 0;
}
static int delith_keys_for(const char *user, u8 sk[DELITH_N], u8 pk[DELITH_N]) {
    char path[96];
    u8 seed[128], pass[64];
    u32 got = 0, i, sn = 0;
    user_path(path, 96, user, "pass");
    if (ifs_read(path, pass, 63, &got)) return -1;
    pass[got < 63 ? got : 63] = 0;
    while (user[sn] && sn + 1 < 40) {
        seed[sn] = (u8)user[sn];
        sn++;
    }
    seed[sn++] = '|';
    for (i = 0; i < got && sn + 1 < 128; i++) seed[sn++] = pass[i];
    delithium_key_from_seed(seed, sn, sk, pk);
    /* publish pk for verify */
    {
        char hx[68], line[80];
        delithium_hex(pk, hx);
        line[0] = 'P';
        line[1] = ':';
        copy_z(line + 2, 70, hx);
        {
            int k = 0;
            while (line[k]) k++;
            if (k + 1 < 80) {
                line[k++] = '\n';
                line[k] = 0;
            }
        }
        user_path(path, 96, user, "delith.pk");
        ifs_put(path, line);
    }
    return 0;
}
static int lock_ballot(int id, const char *user, int yes) {
    char path[96], msg[80], body[200];
    u8 sk[DELITH_N], pk[DELITH_N], sig[DELITH_N], tag[DELITH_N];
    char sigx[68], tagx[68];
    int n = 0;
    if (ballot_locked(id, user)) return -8;
    ballot_path(id, user, path, 96);
    /* msg = id|user|yes */
    {
        char num[12];
        int i = 0;
        itoa_u(id, num);
        while (num[i] && n + 1 < 80) msg[n++] = num[i++];
        msg[n++] = '|';
        i = 0;
        while (user[i] && n + 1 < 80) msg[n++] = user[i++];
        msg[n++] = '|';
        msg[n++] = yes ? '1' : '0';
        msg[n] = 0;
    }
    if (auth_gov_delithium()) {
        if (delith_keys_for(user, sk, pk)) return -1;
        delithium_sign(sk, (const u8 *)msg, (u32)n, sig);
        delithium_checktag(pk, sig, (const u8 *)msg, (u32)n, tag);
        delithium_hex(sig, sigx);
        delithium_hex(tag, tagx);
        {
            const char *parts[] = {"yes ", yes ? "1" : "0", "\nsig ", sigx, "\ntag ", tagx, "\n"};
            int pi, b = 0;
            for (pi = 0; pi < 7; pi++) {
                const char *p = parts[pi];
                while (*p && b + 1 < 200) body[b++] = *p++;
            }
            body[b] = 0;
        }
    } else {
        body[0] = 'y';
        body[1] = 'e';
        body[2] = 's';
        body[3] = ' ';
        body[4] = yes ? '1' : '0';
        body[5] = '\n';
        body[6] = 0;
    }
    return ifs_put(path, body) ? -1 : 0;
}
static int verify_ballot(int id, const char *user, int expect_yes) {
    char path[96], msg[80];
    u8 b[256], pk[DELITH_N], sig[DELITH_N], tag[DELITH_N];
    u32 got = 0;
    char sigx[68], tagx[68], y[8];
    int n = 0;
    if (!auth_gov_delithium()) return ballot_locked(id, user);
    ballot_path(id, user, path, 96);
    if (ifs_read(path, b, 255, &got)) return 0;
    b[got < 255 ? got : 255] = 0;
    field_get((char *)b, "yes", y, 8);
    field_get((char *)b, "sig", sigx, 68);
    field_get((char *)b, "tag", tagx, 68);
    if ((expect_yes && y[0] != '1') || (!expect_yes && y[0] != '0')) return 0;
    if (delithium_unhex(sigx, sig) || delithium_unhex(tagx, tag)) return 0;
    {
        char ppath[96], line[80];
        u8 pb[80];
        u32 pg = 0;
        user_path(ppath, 96, user, "delith.pk");
        if (ifs_read(ppath, pb, 79, &pg)) return 0;
        pb[pg < 79 ? pg : 79] = 0;
        if (pb[0] == 'P' && pb[1] == ':') {
            if (delithium_unhex((char *)pb + 2, pk)) return 0;
        } else return 0;
        (void)line;
    }
    {
        char num[12];
        int i = 0;
        itoa_u(id, num);
        while (num[i] && n + 1 < 80) msg[n++] = num[i++];
        msg[n++] = '|';
        i = 0;
        while (user[i] && n + 1 < 80) msg[n++] = user[i++];
        msg[n++] = '|';
        msg[n++] = expect_yes ? '1' : '0';
        msg[n] = 0;
    }
    return delithium_checktag_ok(pk, sig, (const u8 *)msg, (u32)n, tag);
}
static int should_autotally(int yes, int no, int nv) {
    int total = yes + no;
    if (total < 1) return 0;
    /* Absolute majority of electorate already decided either way */
    if (yes * 2 > nv) return 1;
    if (no * 2 >= nv) return 1; /* yes can no longer win */
    /* Everyone who can vote has voted */
    if (total >= nv) return 1;
    return 0;
}
int auth_gov_vote(const char *actor, int id, int yes) {
    char body[512], status[16], ylist[200], nlist[200], out[600];
    u32 got = 0;
    int lr;
    int challenge = vote_is_challenge(id);
    /* Normal votes need democracy on; restore challenge is separate and works while off. */
    if (!auth_gov_enabled() && !challenge) return -5;
    if (!actor || (!is_voter(actor) && !auth_may(actor, "vote"))) return -2;
    if (load_vote(id, body, 512, &got)) return -1;
    body[got < 511 ? got : 511] = 0;
    field_get(body, "status", status, 16);
    if (!streq(status, "open")) return -6;
    field_get(body, "yes", ylist, 200);
    field_get(body, "no", nlist, 200);
    /* Anti double-vote: first ballot locks forever for this id */
    if (name_in_list(ylist, actor) || name_in_list(nlist, actor) || ballot_locked(id, actor))
        return -8;
    lr = lock_ballot(id, actor, yes);
    if (lr) return lr;
    if (yes) list_add(ylist, 200, actor);
    else list_add(nlist, 200, actor);
    {
        char idb[12], by[40], action[40], target[40], note[80];
        field_get(body, "id", idb, 12);
        field_get(body, "by", by, 40);
        field_get(body, "action", action, 40);
        field_get(body, "target", target, 40);
        field_get(body, "note", note, 80);
        {
            const char *parts[] = {"id ", idb, "\nby ", by, "\naction ", action, "\ntarget ",
                                   target, "\nstatus open\nyes ", ylist, "\nno ", nlist,
                                   "\nnote ", note, "\n"};
            int pi, n = 0;
            for (pi = 0; pi < (int)(sizeof parts / sizeof parts[0]); pi++) {
                const char *p = parts[pi];
                if (!p) continue;
                while (*p && n + 1 < 600) out[n++] = *p++;
            }
            out[n] = 0;
        }
    }
    {
        char path[96];
        vote_path(id, path, 96);
        if (ifs_put(path, out)) return -1;
    }
    /* Self-running: auto-tally when the election is decided — no babysitter */
    {
        int y = count_names(ylist), n = count_names(nlist), nv;
        char action[40], target[40];
        field_get(body, "action", action, 40);
        field_get(body, "target", target, 40);
        nv = is_restore_motion(action, target) ? count_public_voters() : count_voters();
        if (nv < 1) nv = count_voters();
        if (should_autotally(y, n, nv)) {
            eko("auto tally");
            auth_gov_tally("auto", id);
        }
    }
    return 0;
}
int auth_gov_tally(const char *actor, int id) {
    char body[512], status[16], ylist[200], nlist[200], action[40], target[40], note[80];
    char op[16], act[40], par[40];
    u32 got = 0;
    int yes, no, total, nv, ar;
    int sys = actor && streq(actor, "auto");
    int challenge;
    if (!actor || (!sys && !auth_is_root(actor) && !is_voter(actor))) return -2;
    if (load_vote(id, body, 512, &got)) return -1;
    body[got < 511 ? got : 511] = 0;
    field_get(body, "status", status, 16);
    if (!streq(status, "open")) return -6;
    field_get(body, "yes", ylist, 200);
    field_get(body, "no", nlist, 200);
    field_get(body, "action", action, 40);
    field_get(body, "target", target, 40);
    field_get(body, "note", note, 80);
    challenge = is_restore_motion(action, target);
    yes = count_names(ylist);
    no = count_names(nlist);
    nv = challenge ? count_public_voters() : count_voters();
    if (challenge && nv < 1) nv = count_voters(); /* no public roll → fall back */
    /* Challenge is separate from root: root ballots do not weigh the outcome. */
    if (challenge && nv == count_public_voters() && nv > 0) {
        if (name_in_list(ylist, "root")) yes--;
        if (name_in_list(nlist, "root")) no--;
        if (yes < 0) yes = 0;
        if (no < 0) no = 0;
    }
    total = yes + no;
    /* Need at least one ballot. Prefer absolute majority of electorate when
       auto-closing; else strict majority of cast ballots. */
    if (total < 1) {
        eko("no ballots");
        return -7;
    }
    /* Delithium: every counted ballot must carry a valid seal (anti-fraud) */
    if (auth_gov_delithium()) {
        const char *p;
        for (p = ylist; *p;) {
            char w[40];
            int k = 0;
            while (*p == ' ' || *p == ',') p++;
            while (*p && *p != ' ' && *p != ',' && k + 1 < 40) w[k++] = *p++;
            w[k] = 0;
            if (w[0] && !verify_ballot(id, w, 1)) {
                eko("seal bad");
                eko(w);
                return -10;
            }
        }
        for (p = nlist; *p;) {
            char w[40];
            int k = 0;
            while (*p == ' ' || *p == ',') p++;
            while (*p && *p != ' ' && *p != ',' && k + 1 < 40) w[k++] = *p++;
            w[k] = 0;
            if (w[0] && !verify_ballot(id, w, 0)) {
                eko("seal bad");
                eko(w);
                return -10;
            }
        }
    }
    {
        int pass = 0;
        if (yes * 2 > nv) pass = 1; /* absolute majority of electorate */
        else if (no * 2 >= nv) pass = 0; /* yes cannot catch up */
        else if (majority_yes(yes, total)) pass = 1; /* majority of ballots cast */
        if (!pass) {
            char path[96], out[600];
            char idb[12], by[40];
            int n = 0, pi;
            field_get(body, "id", idb, 12);
            field_get(body, "by", by, 40);
            {
                const char *parts[] = {"id ", idb, "\nby ", by, "\naction ", action, "\ntarget ",
                                       target, "\nstatus failed\nyes ", ylist, "\nno ", nlist,
                                       "\nnote ", note, "\n"};
                for (pi = 0; pi < (int)(sizeof parts / sizeof parts[0]); pi++) {
                    const char *p = parts[pi];
                    if (!p) continue;
                    while (*p && n + 1 < 600) out[n++] = *p++;
                }
                out[n] = 0;
            }
            vote_path(id, path, 96);
            ifs_put(path, out);
            eko("vote failed");
            return 0;
        }
    }
    (void)sys;
    /* Apply with shared language + force (democracy may strip upward; no shield bounce) */
    if (challenge) {
        copy_z(op, 16, "restore");
        copy_z(act, 40, "restore");
        par[0] = 0;
    } else if (norm_motion(action, note[0] ? note : 0, 0, op, 16, act, 40, par, 40)) {
        eko("bad motion");
        return -1;
    }
    ar = apply_motion_force(target, op, act, par);
    if (ar) {
        eko("apply fail");
        /* still mark passed attempt so vote does not stick open forever */
    }
    if (streq(op, "shield")) eko("shield on");
    else if (streq(op, "unshield")) eko("shield off");
    else if (challenge && !ar) eko("democracy restored");
    {
        char path[96], out[600], idb[12], by[40];
        int n = 0, pi;
        field_get(body, "id", idb, 12);
        field_get(body, "by", by, 40);
        {
            const char *parts[] = {"id ", idb, "\nby ", by, "\naction ", action, "\ntarget ",
                                   target, "\nstatus passed\nyes ", ylist, "\nno ", nlist,
                                   "\nnote ", note, "\n"};
            for (pi = 0; pi < (int)(sizeof parts / sizeof parts[0]); pi++) {
                const char *p = parts[pi];
                if (!p) continue;
                while (*p && n + 1 < 600) out[n++] = *p++;
            }
            out[n] = 0;
        }
        vote_path(id, path, 96);
        ifs_put(path, out);
    }
    eko(ar ? "vote passed apply fail" : "vote passed");
    return ar ? -1 : 1;
}
void auth_gov_poll(void) {
    char names[32][40];
    unsigned char isdir[32];
    int n, i;
    int demo;
    /* Kernel gates this on storage_up; still no-op if votes dir missing. */
    demo = auth_gov_enabled();
    n = ifs_names("/users/root/auth/votes", names, isdir, 32);
    if (n < 1) return;
    for (i = 0; i < n; i++) {
        char body[512], st[16], ylist[200], nlist[200], action[40], target[40];
        u32 got = 0;
        int id = 0, yes, no, nv;
        const char *p = names[i];
        while (*p >= '0' && *p <= '9') {
            id = id * 10 + (*p - '0');
            p++;
        }
        if (id < 1 || load_vote(id, body, 512, &got)) continue;
        body[got < 511 ? got : 511] = 0;
        field_get(body, "status", st, 16);
        if (!streq(st, "open")) continue;
        field_get(body, "action", action, 40);
        field_get(body, "target", target, 40);
        /* While democracy is off, only auto-tally restore challenges. */
        if (!demo && !is_restore_motion(action, target)) continue;
        field_get(body, "yes", ylist, 200);
        field_get(body, "no", nlist, 200);
        yes = count_names(ylist);
        no = count_names(nlist);
        if (is_restore_motion(action, target)) {
            nv = count_public_voters();
            if (nv < 1) nv = count_voters();
            else {
                if (name_in_list(ylist, "root")) yes--;
                if (name_in_list(nlist, "root")) no--;
                if (yes < 0) yes = 0;
                if (no < 0) no = 0;
            }
        } else nv = count_voters();
        if (should_autotally(yes, no, nv)) auth_gov_tally("auto", id);
    }
}
void auth_gov_status(int id) {
    if (id < 0) {
        char names[32][40];
        unsigned char isdir[32];
        int n, i;
        n = ifs_names("/users/root/auth/votes", names, isdir, 32);
        eko(auth_gov_enabled() ? "democracy on" : "democracy off");
        if (!auth_gov_enabled()) {
            eko("classic mode (shields aside)");
            eko("public may gov challenge|restore if off unjustified");
        }
        eko(auth_gov_delithium() ? "delithium on" : "delithium off");
        eko("auto tally on");
        {
            int cid = open_challenge_id();
            if (cid > 0) {
                prints("challenge open ");
                {
                    char d[12];
                    itoa_u(cid, d);
                    eko(d);
                }
            }
        }
        if (n < 1) {
            eko("no votes");
            return;
        }
        for (i = 0; i < n; i++) eko(names[i]);
        return;
    }
    {
        char body[512];
        u32 got = 0;
        if (load_vote(id, body, 512, &got)) {
            eko("no vote");
            return;
        }
        body[got < 511 ? got : 511] = 0;
        prints(body);
        putc('\n');
    }
}

/* —— shell —— */
void cmd_permit(const char *rest) {
    char a[16], b[32], c[40], d[40];
    const char *p = rest ? rest : "";
    const char *me = os_user();
    if (!me) me = "";
    a[0] = b[0] = c[0] = d[0] = 0;
    next_word(&p, a, 16);
    next_word(&p, b, 32);
    next_word(&p, c, 40);
    next_word(&p, d, 40);
    if (!a[0] || streq(a, "help")) {
        eko("permit who|list [user]");
        eko("permit grant|revoke|inherit  (root when classic; vote when democracy)");
        eko("permit grant USER see PATH|*   (what they may browse)");
        eko("democracy on: gov propose grant USER ACTION|*");
        eko("root account is password-locked forever (not votable)");
        return;
    }
    if (streq(a, "who") || streq(a, "me")) {
        auth_caps_list(me);
        eko(auth_gov_enabled() ? "mode democracy" : "mode classic");
        return;
    }
    if (streq(a, "list")) {
        auth_caps_list(b[0] ? b : me);
        return;
    }
    if (streq(a, "grant")) {
        int r = auth_grant(me, b, c, d[0] ? d : 0);
        if (r == -12) {
            eko("vote required");
            eko("gov propose grant USER ACTION");
        } else if (r == -11) eko("root locked");
        else if (r == -2) eko("need root");
        else if (r == -3) eko("downward only");
        else if (r == -1) eko("no user");
        else if (r) eko("fail");
        else eko("granted");
        return;
    }
    if (streq(a, "revoke")) {
        int r = auth_revoke(me, b, c);
        if (r == -12) {
            eko("vote required");
            eko("gov propose revoke USER ACTION");
        } else if (r == -11) eko("root locked");
        else if (r == -4) {
            eko("democracy blocks");
            eko("gov propose unshield USER ACTION");
            eko("or gov propose revoke USER ACTION");
        } else if (r == -3) eko("downward only");
        else if (r == -2) eko("need root");
        else if (r == -1) eko("no user");
        else if (r) eko("fail");
        else eko("revoked");
        return;
    }
    if (streq(a, "inherit")) {
        int on = streq(c, "on") || streq(c, "1");
        int r = auth_inherit_set(me, b, on);
        if (r == -12) {
            eko("vote required");
            eko("gov propose inherit USER on|off");
        } else if (r == -11) eko("root locked");
        else if (r == -4) {
            eko("democracy blocks");
            eko("gov propose unshield USER inherit");
        } else if (r == -2) eko("need root");
        else if (r) eko("fail");
        else eko(on ? "inherit on" : "inherit off");
        return;
    }
    eko("permit help");
}
void cmd_gov(const char *rest) {
    char a[16], b[32], c[40], d[80];
    const char *p = rest ? rest : "";
    const char *me = os_user();
    if (!me) me = "";
    a[0] = b[0] = c[0] = d[0] = 0;
    next_word(&p, a, 16);
    next_word(&p, b, 32);
    next_word(&p, c, 40);
    skipsp(&p);
    copy_z(d, 80, p);
    if (!a[0] || streq(a, "help") || (streq(a, "status") && !b[0])) {
        auth_gov_status(-1);
        eko("gov on|off   voter add|del|list USER");
        eko("gov log   (who turned democracy on/off — locked below root)");
        eko("gov challenge|restore   (public vote to bring democracy back)");
        eko("gov delithium on|off   (PQ ballot seals)");
        eko("gov propose grant|revoke|admin|unadmin|inherit|shield|* TARGET [note]");
        eko("democracy on: anyone may vote-customize (except sacred root)");
        eko("democracy off: only root customizes; public may challenge the off");
        eko("gov vote ID yes|no   (one ballot; auto tally)");
        eko("anti-fraud: no double vote, no duplicate open elections");
        eko("root pass: never accessible without the password");
        return;
    }
    if (streq(a, "log") || streq(a, "history") || streq(a, "toggles")) {
        auth_gov_log_show();
        return;
    }
    if (streq(a, "challenge") || streq(a, "restore")) {
        int id;
        if (auth_gov_enabled()) {
            eko("democracy already on");
            return;
        }
        id = auth_gov_challenge_open(me, b[0] ? b : "off unjustified");
        if (id == -9) eko("challenge already open");
        else if (id == -2) eko("not a voter");
        else if (id < 0) eko("fail");
        else {
            eko("vote yes if off was unjustified");
            eko("gov vote ID yes|no");
        }
        return;
    }
    if (streq(a, "on")) {
        if (auth_gov_set(me, 1)) eko("need root");
        else eko("democracy on");
        return;
    }
    if (streq(a, "off")) {
        if (auth_gov_set(me, 0)) eko("need root");
        else eko("democracy off");
        return;
    }
    if (streq(a, "delithium") || streq(a, "dilithium") || streq(a, "pq")) {
        if (streq(b, "on") || streq(b, "1")) {
            if (auth_gov_delithium_set(me, 1)) eko("need root");
            else eko("delithium on");
            return;
        }
        if (streq(b, "off") || streq(b, "0")) {
            if (auth_gov_delithium_set(me, 0)) eko("need root");
            else eko("delithium off");
            return;
        }
        eko(auth_gov_delithium() ? "delithium on" : "delithium off");
        return;
    }
    if (streq(a, "voter") || streq(a, "voters")) {
        if (streq(b, "list") || !b[0]) {
            auth_gov_voters_list();
            return;
        }
        if (streq(b, "add")) {
            if (auth_gov_voter(me, c, 1)) eko("fail");
            else eko("voter added");
            return;
        }
        if (streq(b, "del") || streq(b, "rm")) {
            if (auth_gov_voter(me, c, 0)) eko("fail");
            else eko("voter removed");
            return;
        }
        eko("gov voter add|del|list");
        return;
    }
    if (streq(a, "propose")) {
        int id = auth_gov_propose(me, b, c, d);
        if (id == -5) eko("democracy off");
        else if (id == -2) eko("not a voter");
        else if (id == -9) eko("duplicate election");
        else if (id == -11) eko("root locked");
        else if (id < 0) eko("fail");
        return;
    }
    if (streq(a, "vote")) {
        int id = atoi_u(b);
        int yes = streq(c, "yes") || streq(c, "y") || streq(c, "1");
        int r;
        if (!(streq(c, "yes") || streq(c, "y") || streq(c, "1") || streq(c, "no") ||
              streq(c, "n") || streq(c, "0"))) {
            eko("gov vote ID yes|no");
            return;
        }
        r = auth_gov_vote(me, id, yes);
        if (r == -5) eko("democracy off");
        else if (r == -2) eko("not a voter");
        else if (r == -6) eko("vote closed");
        else if (r == -8) eko("already voted");
        else if (r == -10) eko("seal bad");
        else if (r) eko("fail");
        else eko(yes ? "voted yes" : "voted no");
        return;
    }
    if (streq(a, "tally") || streq(a, "close")) {
        int r = auth_gov_tally(me, atoi_u(b));
        if (r == -10) eko("seal bad");
        else if (r < 0 && r != -7) eko("fail");
        return;
    }
    if (streq(a, "show") || streq(a, "status")) {
        auth_gov_status(b[0] ? atoi_u(b) : -1);
        return;
    }
    eko("gov help");
}
