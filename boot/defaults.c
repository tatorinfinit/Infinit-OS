/* Defaults / presets for Infinit OS.
   Named presets live in presets/<name>.cfg on IFS.
   defaults.cfg holds: boot <name>|machine  and cmd <command> <args…>
   Machine restores factory knobs. once/run applies a preset for one line. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

#include "defaults.h"
#include "fmath.h"

void eko(const char *s);
void prints(const char *s);
void putc(char c);
void mem_set(void *d, u64 v, u64 n);
void mem_copy(void *d, const void *s, u64 n);
int ifs_put(const char *path, const char *text);
int ifs_read(const char *path, u8 *dst, u32 cap, u32 *got);
int ifs_del(const char *path);
int ifs_mkdir(const char *path);
int ifs_stat(const char *path, u32 *n);

/* Kernel hooks */
void os_param_get(int *on, int *mode);
void os_param_set(int on, int mode);
void os_param_machine(void);
void os_prompt_get(int *user, int *dir, int *last);
void os_prompt_set(int user, int dir, int last);
void os_recall_get(int *on);
void os_recall_set(int on);
void os_rm_get(int *on);
void os_rm_set(int on);
int os_theme_get(char *name, int cap);
int os_theme_set(const char *name);
void os_theme_machine(void);
int os_sound_get(void);
void os_sound_set(int on);
int os_run_line(const char *s);

#define D_NAME 24
#define D_ARGS 96
#define D_CMDS 12
#define D_BODY 1200

static char boot_name[D_NAME]; /* empty = machine */
static char active_name[D_NAME];
static char cmd_name[D_CMDS][D_NAME];
static char cmd_args[D_CMDS][D_ARGS];
static int cmd_n;

/* Snapshot of knobs for once/restore */
typedef struct {
    unsigned long fmath_pool;
    int fmath_digits, fmath_div, fmath_mode, fmath_on;
    int param_on, param_mode;
    int prompt_user, prompt_dir, prompt_last;
    int recall, rm, sound;
    char theme[32];
} KnobSnap;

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

static void copy_z(char *d, int cap, const char *s) {
    int i = 0;
    if (cap < 1) return;
    if (!s) s = "";
    while (s[i] && i < cap - 1) {
        d[i] = s[i];
        i++;
    }
    d[i] = 0;
}

static void skipsp(const char **s) {
    while (**s == ' ' || **s == '\t') (*s)++;
}

static int take_word(const char **s, char *w, int cap) {
    int i = 0;
    skipsp(s);
    while (**s && **s != ' ' && **s != '\t' && i < cap - 1) w[i++] = *(*s)++;
    w[i] = 0;
    return i > 0;
}

static void print_u(unsigned long v) {
    char b[24];
    int n = 0;
    if (!v) {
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
    print_u((unsigned long)v);
}

static void snap_take(KnobSnap *k) {
    fmath_get(&k->fmath_pool, &k->fmath_digits, &k->fmath_div, &k->fmath_mode, &k->fmath_on);
    os_param_get(&k->param_on, &k->param_mode);
    os_prompt_get(&k->prompt_user, &k->prompt_dir, &k->prompt_last);
    os_recall_get(&k->recall);
    os_rm_get(&k->rm);
    k->sound = os_sound_get();
    os_theme_get(k->theme, 32);
}

static void snap_apply(const KnobSnap *k) {
    fmath_set(k->fmath_pool, k->fmath_digits, k->fmath_div, k->fmath_mode, k->fmath_on);
    os_param_set(k->param_on, k->param_mode);
    os_prompt_set(k->prompt_user, k->prompt_dir, k->prompt_last);
    os_recall_set(k->recall);
    os_rm_set(k->rm);
    os_sound_set(k->sound);
    if (k->theme[0]) os_theme_set(k->theme);
}

static void machine_apply(void) {
    fmath_machine();
    os_param_machine();
    os_prompt_set(0, 0, 1);
    os_recall_set(1);
    os_rm_set(0);
    os_sound_set(1);
    os_theme_machine();
    active_name[0] = 0;
    copy_z(active_name, D_NAME, "machine");
}

static int cmd_find(const char *name) {
    int i;
    for (i = 0; i < cmd_n; i++)
        if (streq(cmd_name[i], name)) return i;
    return -1;
}

static int cmd_set(const char *name, const char *args) {
    int id = cmd_find(name);
    if (!name || !name[0]) return -1;
    if (!args || !args[0] || (args[0] == '-' && !args[1])) {
        /* clear */
        if (id < 0) return 0;
        if (id < cmd_n - 1) {
            mem_copy(cmd_name[id], cmd_name[cmd_n - 1], D_NAME);
            mem_copy(cmd_args[id], cmd_args[cmd_n - 1], D_ARGS);
        }
        cmd_n--;
        return 0;
    }
    if (id < 0) {
        if (cmd_n >= D_CMDS) return -1;
        id = cmd_n++;
        copy_z(cmd_name[id], D_NAME, name);
    }
    copy_z(cmd_args[id], D_ARGS, args);
    return 0;
}

const char *defaults_args_for(const char *cmd) {
    int id;
    if (!cmd || !cmd[0]) return 0;
    id = cmd_find(cmd);
    if (id < 0) return 0;
    return cmd_args[id];
}

static void path_preset(char *out, int cap, const char *name) {
    int n = 0;
    const char *p = "presets/";
    while (*p && n < cap - 1) out[n++] = *p++;
    while (*name && n < cap - 5) out[n++] = *name++;
    if (n + 4 < cap) {
        out[n++] = '.';
        out[n++] = 'c';
        out[n++] = 'f';
        out[n++] = 'g';
    }
    out[n] = 0;
}

static int preset_write_body(char *b, int cap, const KnobSnap *k) {
    int n = 0;
#define APP(s)                                 \
    do {                                       \
        const char *_t = (s);                  \
        while (*_t && n < cap - 1) b[n++] = *_t++; \
    } while (0)
#define APPNL()           \
    do {                  \
        if (n < cap - 1) b[n++] = '\n'; \
    } while (0)
    APP("fmath.on ");
    APP(k->fmath_on ? "1" : "0");
    APPNL();
    APP("fmath.mode ");
    APP(k->fmath_mode ? "build" : "runtime");
    APPNL();
    APP("fmath.pool ");
    {
        unsigned long v = k->fmath_pool;
        char tmp[24];
        int t = 0;
        if (!v) {
            APP("0");
        } else {
            while (v) {
                tmp[t++] = (char)('0' + (v % 10));
                v /= 10;
            }
            while (t && n < cap - 1) b[n++] = tmp[--t];
        }
    }
    APPNL();
    APP("fmath.digits ");
    {
        int v = k->fmath_digits;
        char tmp[16];
        int t = 0;
        if (v <= 0) {
            APP("0");
        } else {
            while (v) {
                tmp[t++] = (char)('0' + (v % 10));
                v /= 10;
            }
            while (t && n < cap - 1) b[n++] = tmp[--t];
        }
    }
    APPNL();
    APP("fmath.div ");
    {
        int v = k->fmath_div;
        char tmp[16];
        int t = 0;
        if (v <= 0) v = 1;
        while (v) {
            tmp[t++] = (char)('0' + (v % 10));
            v /= 10;
        }
        while (t && n < cap - 1) b[n++] = tmp[--t];
    }
    APPNL();
    APP("param.on ");
    APP(k->param_on ? "1" : "0");
    APPNL();
    APP("param.mode ");
    APP(k->param_mode ? "build" : "runtime");
    APPNL();
    APP("prompt.user ");
    APP(k->prompt_user ? "1" : "0");
    APPNL();
    APP("prompt.dir ");
    APP(k->prompt_dir ? "1" : "0");
    APPNL();
    APP("prompt.last ");
    APP(k->prompt_last ? "1" : "0");
    APPNL();
    APP("recall ");
    APP(k->recall ? "1" : "0");
    APPNL();
    APP("rm ");
    APP(k->rm ? "1" : "0");
    APPNL();
    APP("sound ");
    APP(k->sound ? "1" : "0");
    APPNL();
    APP("theme ");
    APP(k->theme[0] ? k->theme : "infinit");
    APPNL();
#undef APP
#undef APPNL
    b[n] = 0;
    return n;
}

static unsigned long parse_ul(const char *s) {
    unsigned long v = 0;
    while (*s >= '0' && *s <= '9') {
        v = v * 10ul + (unsigned long)(*s - '0');
        s++;
    }
    return v;
}

static int parse_preset_body(const char *body, KnobSnap *k) {
    const char *p = body;
    snap_take(k); /* start from current, overlay keys */
    while (*p) {
        char key[32], val[64];
        int i = 0;
        while (*p == '\n' || *p == '\r' || *p == ' ') p++;
        if (!*p) break;
        if (*p == '#' || *p == ';') {
            while (*p && *p != '\n') p++;
            continue;
        }
        i = 0;
        while (*p && *p != ' ' && *p != '\t' && *p != '\n' && i < 31) key[i++] = *p++;
        key[i] = 0;
        while (*p == ' ' || *p == '\t') p++;
        i = 0;
        while (*p && *p != '\n' && *p != '\r' && i < 63) val[i++] = *p++;
        val[i] = 0;
        while (*p == '\n' || *p == '\r') p++;
        if (streq(key, "fmath.on")) k->fmath_on = val[0] != '0';
        else if (streq(key, "fmath.mode")) k->fmath_mode = streq(val, "build");
        else if (streq(key, "fmath.pool")) k->fmath_pool = parse_ul(val);
        else if (streq(key, "fmath.digits")) k->fmath_digits = (int)parse_ul(val);
        else if (streq(key, "fmath.div")) k->fmath_div = (int)parse_ul(val);
        else if (streq(key, "param.on")) k->param_on = val[0] != '0';
        else if (streq(key, "param.mode")) k->param_mode = streq(val, "build");
        else if (streq(key, "prompt.user")) k->prompt_user = val[0] != '0';
        else if (streq(key, "prompt.dir")) k->prompt_dir = val[0] != '0';
        else if (streq(key, "prompt.last")) k->prompt_last = val[0] != '0';
        else if (streq(key, "recall")) k->recall = val[0] != '0';
        else if (streq(key, "rm")) k->rm = val[0] != '0';
        else if (streq(key, "sound")) k->sound = val[0] != '0';
        else if (streq(key, "theme")) copy_z(k->theme, 32, val);
    }
    return 0;
}

static int load_preset(const char *name, KnobSnap *k) {
    char path[48];
    u8 buf[D_BODY];
    u32 got = 0;
    if (!name || !name[0] || streq(name, "machine")) {
        machine_apply();
        snap_take(k);
        return 0;
    }
    path_preset(path, 48, name);
    if (ifs_read(path, buf, D_BODY - 1, &got)) return -1;
    buf[got] = 0;
    return parse_preset_body((char *)buf, k);
}

static int save_preset(const char *name, const KnobSnap *k) {
    char path[48], body[D_BODY];
    if (!name || !name[0] || streq(name, "machine")) return -1;
    ifs_mkdir("presets");
    path_preset(path, 48, name);
    preset_write_body(body, D_BODY, k);
    if (ifs_put(path, body)) return -1;
    return 0;
}

static void save_index(void) {
    char body[D_BODY];
    int n = 0, i;
    const char *s;
#define PUT(ch)           \
    do {                  \
        if (n < D_BODY - 1) body[n++] = (ch); \
    } while (0)
    s = "boot ";
    while (*s) PUT(*s++);
    if (boot_name[0]) {
        s = boot_name;
        while (*s) PUT(*s++);
    } else {
        s = "machine";
        while (*s) PUT(*s++);
    }
    PUT('\n');
    for (i = 0; i < cmd_n; i++) {
        s = "cmd ";
        while (*s) PUT(*s++);
        s = cmd_name[i];
        while (*s) PUT(*s++);
        PUT(' ');
        s = cmd_args[i];
        while (*s) PUT(*s++);
        PUT('\n');
    }
    body[n] = 0;
    ifs_put("defaults.cfg", body);
#undef PUT
}

static void load_index(void) {
    u8 buf[D_BODY];
    u32 got = 0;
    const char *p;
    boot_name[0] = 0;
    cmd_n = 0;
    if (ifs_read("defaults.cfg", buf, D_BODY - 1, &got)) return;
    buf[got] = 0;
    p = (char *)buf;
    while (*p) {
        char a[24], b[D_ARGS];
        int i;
        while (*p == '\n' || *p == '\r' || *p == ' ') p++;
        if (!*p) break;
        if (*p == '#' || *p == ';') {
            while (*p && *p != '\n') p++;
            continue;
        }
        i = 0;
        while (*p && *p != ' ' && *p != '\t' && *p != '\n' && i < 23) a[i++] = *p++;
        a[i] = 0;
        while (*p == ' ' || *p == '\t') p++;
        i = 0;
        while (*p && *p != '\n' && *p != '\r' && i < D_ARGS - 1) b[i++] = *p++;
        b[i] = 0;
        while (*p == '\n' || *p == '\r') p++;
        if (streq(a, "boot")) {
            if (streq(b, "machine") || streq(b, "-") || streq(b, "off")) boot_name[0] = 0;
            else copy_z(boot_name, D_NAME, b);
        } else if (streq(a, "cmd")) {
            char cn[D_NAME];
            const char *q = b;
            if (!take_word(&q, cn, D_NAME)) continue;
            skipsp(&q);
            cmd_set(cn, q);
        }
    }
}

static void usage(void) {
    eko("defaults|preset  status|list|show|save|use|boot|machine|reset|once|cmd|del");
    eko("  save NAME          snapshot knobs to presets/NAME.cfg");
    eko("  use NAME           apply preset now");
    eko("  boot NAME|machine  persistent default across boots");
    eko("  machine|reset      factory knobs (reset also clears boot preset)");
    eko("  once NAME CMD…     apply preset, run CMD, restore");
    eko("  cmd COMMAND ARGS   bare COMMAND uses ARGS; cmd COMMAND - clears");
}

void defaults_status(void) {
    prints("defaults active ");
    eko(active_name[0] ? active_name : "machine");
    prints("defaults boot ");
    eko(boot_name[0] ? boot_name : "machine");
    if (cmd_n) {
        int i;
        for (i = 0; i < cmd_n; i++) {
            prints("cmd ");
            prints(cmd_name[i]);
            prints(" ");
            eko(cmd_args[i]);
        }
    }
}

void defaults_init(void) {
    boot_name[0] = 0;
    active_name[0] = 0;
    cmd_n = 0;
    copy_z(active_name, D_NAME, "machine");
}

void defaults_boot_load(void) {
    KnobSnap k;
    load_index();
    if (!boot_name[0] || streq(boot_name, "machine")) {
        machine_apply();
        return;
    }
    if (load_preset(boot_name, &k)) {
        eko("defaults boot missing");
        machine_apply();
        return;
    }
    snap_apply(&k);
    copy_z(active_name, D_NAME, boot_name);
}

int defaults_cmd(const char *rest) {
    const char *p = rest ? rest : "";
    char w[32], name[D_NAME];
    KnobSnap cur, tmp;
    skipsp(&p);
    if (!*p || streq(p, "status") || streq(p, "show")) {
        if (startswith(p, "show")) {
            skipsp(&p);
            while (*p && *p != ' ') p++;
            skipsp(&p);
            if (*p) {
                if (load_preset(p, &tmp)) {
                    eko("no preset");
                    return -1;
                }
                prints("preset ");
                eko(p);
                prints("fmath pool ");
                print_u(tmp.fmath_pool);
                prints(" digits ");
                print_i(tmp.fmath_digits);
                prints(" div ");
                print_i(tmp.fmath_div);
                putc('\n');
                prints("param ");
                prints(tmp.param_on ? "on " : "off ");
                eko(tmp.param_mode ? "build" : "runtime");
                prints("theme ");
                eko(tmp.theme);
                return 0;
            }
        }
        defaults_status();
        fmath_status();
        return 0;
    }
    if (!take_word(&p, w, 32)) {
        usage();
        return -1;
    }
    if (streq(w, "help") || streq(w, "?")) {
        usage();
        return 0;
    }
    if (streq(w, "show")) {
        if (!take_word(&p, name, D_NAME)) {
            defaults_status();
            fmath_status();
            return 0;
        }
        if (load_preset(name, &tmp)) {
            eko("no preset");
            return -1;
        }
        prints("preset ");
        eko(name);
        prints("fmath pool ");
        print_u(tmp.fmath_pool);
        prints(" digits ");
        print_i(tmp.fmath_digits);
        prints(" div ");
        print_i(tmp.fmath_div);
        prints(" ");
        eko(tmp.fmath_mode ? "build" : "runtime");
        prints("param ");
        prints(tmp.param_on ? "on " : "off ");
        eko(tmp.param_mode ? "build" : "runtime");
        prints("theme ");
        eko(tmp.theme);
        return 0;
    }
    if (streq(w, "list")) {
        /* Best-effort: re-read is heavy; show boot + known cmds + hint */
        eko("presets live in presets/*.cfg");
        defaults_status();
        return 0;
    }
    if (streq(w, "machine")) {
        machine_apply();
        eko("defaults machine");
        return 0;
    }
    if (streq(w, "reset")) {
        machine_apply();
        boot_name[0] = 0;
        save_index();
        eko("defaults reset");
        return 0;
    }
    if (streq(w, "save")) {
        if (!take_word(&p, name, D_NAME)) {
            eko("defaults save NAME");
            return -1;
        }
        snap_take(&cur);
        if (save_preset(name, &cur)) {
            eko("defaults save fail");
            return -1;
        }
        copy_z(active_name, D_NAME, name);
        prints("defaults saved ");
        eko(name);
        return 0;
    }
    if (streq(w, "use") || streq(w, "apply") || streq(w, "load")) {
        if (!take_word(&p, name, D_NAME)) {
            eko("defaults use NAME");
            return -1;
        }
        if (load_preset(name, &tmp)) {
            eko("no preset");
            return -1;
        }
        snap_apply(&tmp);
        copy_z(active_name, D_NAME, streq(name, "machine") ? "machine" : name);
        prints("defaults ");
        eko(active_name);
        return 0;
    }
    if (streq(w, "boot")) {
        if (!take_word(&p, name, D_NAME)) {
            prints("defaults boot ");
            eko(boot_name[0] ? boot_name : "machine");
            return 0;
        }
        if (streq(name, "off") || streq(name, "machine") || streq(name, "-") || streq(name, "none")) {
            boot_name[0] = 0;
            save_index();
            eko("defaults boot machine");
            return 0;
        }
        /* verify exists unless machine */
        if (load_preset(name, &tmp)) {
            eko("no preset — save NAME first");
            return -1;
        }
        copy_z(boot_name, D_NAME, name);
        save_index();
        prints("defaults boot ");
        eko(boot_name);
        return 0;
    }
    if (streq(w, "del") || streq(w, "rm") || streq(w, "delete")) {
        char path[48];
        if (!take_word(&p, name, D_NAME)) {
            eko("defaults del NAME");
            return -1;
        }
        path_preset(path, 48, name);
        if (ifs_del(path)) {
            eko("defaults del fail");
            return -1;
        }
        if (streq(boot_name, name)) {
            boot_name[0] = 0;
            save_index();
        }
        prints("defaults del ");
        eko(name);
        return 0;
    }
    if (streq(w, "cmd")) {
        char cn[D_NAME];
        if (!take_word(&p, cn, D_NAME)) {
            eko("defaults cmd COMMAND [ARGS|-]");
            return -1;
        }
        skipsp(&p);
        if (cmd_set(cn, p)) {
            eko("defaults cmd full");
            return -1;
        }
        save_index();
        if (!p[0] || (p[0] == '-' && !p[1])) {
            prints("cmd ");
            prints(cn);
            eko(" cleared");
        } else {
            prints("cmd ");
            prints(cn);
            prints(" ");
            eko(p);
        }
        return 0;
    }
    if (streq(w, "once") || streq(w, "run") || streq(w, "with")) {
        KnobSnap before;
        if (!take_word(&p, name, D_NAME)) {
            eko("defaults once NAME COMMAND…");
            return -1;
        }
        skipsp(&p);
        if (!*p) {
            eko("defaults once NAME COMMAND…");
            return -1;
        }
        snap_take(&before);
        if (load_preset(name, &tmp)) {
            eko("no preset");
            return -1;
        }
        snap_apply(&tmp);
        if (os_run_line(p)) {
            /* keep failure visible; still restore */
        }
        snap_apply(&before);
        return 0;
    }
    usage();
    return -1;
}
