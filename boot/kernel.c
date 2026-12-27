/* infinit OS 0.0003 — 64-bit long mode. TPL + tasm. No libc. No Linux.
   Screen, ports, and disk blocks go through boot/bones.S. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

void kmain(u64 drive);
void port_outb(unsigned short p, unsigned char v);
unsigned char port_inb(unsigned short p);
void mem_set(void *d, u64 v, u64 n);
void mem_move(void *d, const void *s, u64 n);
void mem_copy(void *d, const void *s, u64 n);
void vga_fill(void *d, unsigned short word, u64 n);

int storage_bringup(void);
void ifs_drives(void);
int ifs_use(int index);
int ifs_format_cur(void);
void ifs_format_files(int on);
int ifs_cd(const char *path);
void ifs_ls(void);
void ifs_list(const char *path);
int ifs_mkdir(const char *path);
int ifs_open(const char *path);
int ifs_put(const char *path, const char *text);
int ifs_save(const char *path, const u8 *data, u32 n);
int ifs_fill(const char *path, u32 n);
int ifs_stat(const char *path, u32 *n);
void ifs_space(void);
int ifs_del(const char *path);
int ifs_ren(const char *a, const char *b);
int ifs_copy(const char *a, const char *b);
int ifs_read(const char *path, u8 *dst, u32 cap, u32 *got);
int ifs_read_range(const char *path, u8 *dst, u32 cap, u32 offset, u32 *got);
int ifs_write_range(const char *path, const u8 *src, u32 n, u32 offset);
void ifs_path(char *d, int n);
void ifs_place(char *d, int n);
int ifs_up(void);
int ifs_back(void);
struct ifs_cwd {
    int cur, depth, mark, ready;
    unsigned dlo[16], dhi[16], dsec[16];
    char dnm[16][40];
};
void ifs_cwd_save(struct ifs_cwd *s);
int ifs_cwd_load(const struct ifs_cwd *s);
int house_png(const char *path);
int house_run(const char *path);
int house_take(const char *path);
int house_draw(const char *rest);
int link_cmd(const char *rest);
int clank_cmd(const char *rest);
int clank_search(const char *query);
int ifs_search(const char *query, int max_hits);
int net_fetch(const char *url, u8 *body, u32 cap, u32 *got);
int net_up(void);
void ifs_part(void);
void ifs_idle(void);
int ifs_install(int index, int wipe);
int ifs_nvol(void);
int ifs_kind(int index);
void os_fb_clear(unsigned color);
void os_fb_pixel(int x, int y, unsigned color);
void os_fb_line(int x0, int y0, int x1, int y1, unsigned color);
void os_fb_box(int x, int y, int w, int h, unsigned color);
int os_fb_get(int x, int y);
int os_fb_show(void);
int os_fb_present(void);
int os_fb_pump(unsigned ms);
void os_fb_release(void);
void os_fb_mirror_console(void);
void os_fb_mirror_feed(int x, int y, unsigned short cell);
int os_fb_shell_visible(void);
void os_fb_text(int x, int y, const char *s, unsigned color, int scale);
void os_fb_text_blend(int x, int y, const char *s, unsigned color, int scale, int op_milli);
void os_fb_circle(int cx, int cy, int r, unsigned color);
void os_fb_roundbox(int x, int y, int w, int h, int rad, unsigned color);
void os_fb_roundbox_blend(int x, int y, int w, int h, int rad, unsigned color, int op_milli);
void os_fb_shadow_soft(int x, int y, int w, int h, int rad, int offx, int offy, int spread,
                       int strength_milli);
void os_fb_grad_v(int x, int y, int w, int h, unsigned c0, unsigned c1);
void os_fb_dim(int dim_milli);
void os_fb_set_alpha_thresh(int t);
int os_fb_get_alpha_thresh(void);
int os_fb_present_rect(int x, int y, int w, int h);
void os_fb_grab_rect(int x, int y, int w, int h, void *dst);
void os_fb_put_rect(int x, int y, int w, int h, const void *src);
void fb_roundbox(int x, int y, int w, int h, int rad, unsigned color);
void os_fb_wall_fill(unsigned color);
void os_fb_wall_blit(void);
int os_fb_wall_ready(void);
int os_fb_wall_png_ok(void); /* 1 = real PNG source, not solid paper */
int os_fb_wall_load(const char *path);
void os_fb_wall_set_fit(int mode);
int os_fb_wall_get_fit(void);
void os_fb_wall_set_zoom(int milli);
int os_fb_wall_get_zoom(void);
void os_fb_wall_set_pad(unsigned color);
void os_fb_wall_apply(void);
int os_fb_png_size(const char *path, int *ow, int *oh);
void os_fb_png_blit(int x, int y, int max_w, int max_h);
int os_fb_launch_load(const char *path, int *ow, int *oh);
void os_fb_launch_blit(int x, int y);
int os_fb_launch_hit(int bx, int by, int mx, int my);
int os_fb_png_hit(int bx, int by, int mx, int my);
int os_fb_alpha_hit(const unsigned char *bgra, int w, int h, int lx, int ly, int thresh);
void os_fb_cursor(int x, int y, unsigned outer, unsigned mid, unsigned tip);
void os_fb_cursor_hide(void);
void os_fb_cursor_set_size(int milli);
void os_fb_cursor_set_glow(int on, unsigned color);
int os_fb_mode(int w, int h);
int os_fb_mode_ex(int pw, int ph, int vw, int vh);
void os_fb_get_size(int *vw, int *vh, int *pw, int *ph);
int os_fb_monitor_size(int *ow, int *oh);
int os_fb_mode_monitor(void);
int os_fb_mode_desk(int pw, int ph);
int os_fb_mode_desk_ex(int pw, int ph, int vw, int vh);
int os_fb_subpx_mode(void);
int os_fb_subpx_set(const char *name);
void os_fb_subpx_alpha(int milli);
void os_fb_subpx_name(char *out, int cap);
void os_fb_pixel_sub(int x_milli, int y_milli, unsigned color, int op_milli);
int os_fb_store_mode(void);
void os_fb_store_set(int mode);
int os_fb_px_count(void);
u64 os_fb_px_id(int x, int y);
int os_fb_px_set(int x, int y, unsigned color);
int os_fb_px_get(int x, int y, unsigned *color);
int os_fb_px_name(int x, int y, const char *name);
int os_fb_px_tag(int x, int y, const char *tag);
int os_fb_px_lock(int x, int y, int on);
int os_fb_px_link(int x0, int y0, int x1, int y1);
int os_fb_px_to_ifs(int x, int y);
int os_fb_px_from_ifs(int x, int y);
int os_fb_px_save_all(void);
int os_fb_px_dir_set(const char *dir);
void os_fb_px_dir_get(char *out, int cap);
void os_fb_px_addr(int x, int y, char *out, int cap);
int os_fb_px_by_name(const char *name, int *ox, int *oy, unsigned *ocol);
int os_fb_px_clone(int x, int y, int dx, int dy);
int os_fb_px_scatter(int n, unsigned color, unsigned seed);
int os_fb_px_mirror(void);
void os_fb_px_listen(int on);
void os_fb_px_peer(unsigned ip);
int os_fb_px_net_send(int x, int y, const char *ip);
int os_fb_px_net_recv(void);
int os_fb_eko_net(const char *msg, const char *ip);
int os_fb_eko_net_recv(char *out, int cap);
void os_fb_px_clear_objects(void);
int os_fb_jit_compile(void);
extern int sh_w;
extern int sh_h;
void os_fb_jit_clear(void);
int os_fb_jit_active(void);
void os_fb_jit_info(char *buf, int cap);
int os_fb_jit_save(const char *path);
int os_fb_jit_load(const char *path);
int ifs_names(const char *path, char out[][40], unsigned char *isdir, int max);
void ifs_path(char *d, int n);
int ifs_up(void);
int ifs_cd(const char *path);
void mouse_init(void);
void mouse_poll(void);
void mouse_flush(void);
void mouse_cell(int *x, int *y, int *btn);
void mouse_fb(int *x, int *y, int *btn);
void mouse_nudge(int dx, int dy);
void mouse_set_fb(int x, int y);
void mouse_set_speed(int milli);
int mouse_get_speed(void);
void mouse_ps2_byte(unsigned char b);
int mouse_pci(void);
int mouse_usb(void);
int mouse_ps2(void);
int usb_kbd(void);
int usb_kbd_pop(void);
int mail_cmd(const char *rest);
void mail_poll(void);
void mail_init(void);
int repo_cmd(const char *rest);
int marts_cmd(const char *rest);
void repo_poll(void);
void repo_init(void);
int cable_cmd(const char *rest);
void cable_poll(void);
void cable_init(void);
int sound_cmd(const char *rest);
void sound_init(void);
void sound_beep(unsigned hz, unsigned ms);
void sound_set(int on);
int sound_get(void);
void sound_stop(void);

#include "fmath.h"
#include "defaults.h"
#include "auth.h"
void os_set_var(const char *name, const char *text);

static u8 color = 0x0f;
/* Persistent color scheme: personal users/<you>/theme.cfg + system /theme.cfg.
   Everyone may customize personal theme; admin sets system default only.
   Personal theme cannot be disabled by admin. */
static u8 theme_fg = 0x0f;
static u8 theme_bg = 0x00;
static u8 theme_banner = 0x0b;
static char theme_name[32] = "infinit";
/* Precise blink: exact decimal Hz string kept; period via bigint (no float round). */
#define BLINK_MD_CURSOR 1
#define BLINK_MD_SCREEN 2
#define BLINK_MD_BANNER 4
#define BLINK_MD_TEXT   8
#define BLINK_MD_STATUS 16
#define BLINK_MD_ALL    31
#define BLINK_DIG 64
static int blink_on;
static int blink_phase;
static int blink_persist;     /* 1 = stays until off; 0 = temp (next cmd clears) */
static int blink_temp_grace;  /* skip one autoclear right after enabling temp */
static unsigned blink_mode = BLINK_MD_ALL;
static char blink_freq_s[96];
static char blink_text[64];
static u8 blink_num[BLINK_DIG]; /* decimal digits of integer significand */
static int blink_nd;            /* digit count */
static int blink_frac;          /* frequency = significand / 10^blink_frac */
static u64 blink_period;        /* floor half-period in TSC ticks */
static u64 blink_rem;           /* remainder for error diffusion (exact cadence) */
static u64 blink_err;
static u64 blink_next;
static u8 blink_saved_color;
static void blink_poll(void);
static void blink_draw_overlays(void);
static u8 blink_attr_map(u8 attr);

/* Screen saver: ascii | tpl | png | blank — idle and/or manual */
#define SAVER_ASCII 0
#define SAVER_TPL 1
#define SAVER_PNG 2
#define SAVER_BLANK 3
static int saver_idle_on = 1;
static int saver_after_sec = 60;
static int saver_mode = SAVER_ASCII;
static int saver_ascii = 0; /* 0 stars 1 matrix 2 clock 3 bounce 4 banner */
static int saver_speed = 1; /* 1..10 */
static int saver_busy;
static char saver_file[96];
static u64 saver_last_tsc;
#define SAVER_PATHS 8
static char saver_paths[SAVER_PATHS][96];
static int saver_npaths;
static void saver_note_input(void);
static void saver_run(void);
static int saver_path_safe(const char *path);
static void saver_paths_init(void);

void outb(unsigned short p, unsigned char v) { port_outb(p, v); }
unsigned char inb(unsigned short p) { return port_inb(p); }

static void serial_out(char c) {
    int i;
    for (i = 0; i < 10000; i++) {
        if (inb(0x3f8 + 5) & 0x20) break;
    }
    outb(0x3f8, (unsigned char)c);
}

#define COLS 80
#define VROWS 23
#define LOGN 512
#define K_UP 0x100
#define K_DN 0x101
#define K_PGUP 0x102
#define K_PGDN 0x103
#define K_HOME 0x104
#define K_END 0x105
#define K_LEFT 0x106
#define K_RIGHT 0x107
#define K_DEL 0x108
#define K_SUPER 0x109 /* Left GUI / Windows / Super (E0 5B) */
#define K_CTRL_SLASH 0x10a /* Ctrl+/ — HomeDesk path bar toggle */
#define K_F9 0x10b /* F9 — resize desk to monitor (recovery) */
#define K_CTRL_F9 0x10c /* Ctrl+F9 from USB HID (PS/2 uses ctrl_on + K_F9) */

static u8 *logch;
static u8 *logat;
static int nlog, lcol, yscroll;
static int editing, inlen, inpos, ihide;
/* Set for one view_draw from os_fb_shell_visible (fb_mirror). */
static int mirror_on;
static const char *iprompt;
static const char *ibuf;

static void hwcursor(int x, int y) {
    unsigned pos;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= COLS) x = COLS - 1;
    if (y >= 25) y = 24;
    pos = (unsigned)(y * COLS + x);
    outb(0x3d4, 14);
    outb(0x3d5, (unsigned char)(pos >> 8));
    outb(0x3d4, 15);
    outb(0x3d5, (unsigned char)pos);
}

static void vga_cell(int x, int y, char ch, u8 attr) {
    volatile u16 *vga = (volatile u16 *)0xb8000;
    unsigned short w = (unsigned short)(((u16)attr << 8) | (u8)ch);
    vga[y * COLS + x] = w;
    /* 0xb8000 is not readable once the desk framebuffer stays on. */
    if (mirror_on && x >= 0 && y >= 0 && x < COLS && y < 25)
        os_fb_mirror_feed(x, y, w);
}
static void row_clear(int y, unsigned short word) {
    int x;
    volatile u16 *vga = (volatile u16 *)0xb8000;
    if (y < 0 || y >= 25) return;
    for (x = 0; x < COLS; x++) {
        vga[y * COLS + x] = word;
        if (mirror_on) os_fb_mirror_feed(x, y, word);
    }
}

static void app_s(char *o, int *n, int cap, const char *s) {
    while (*s && *n < cap) o[(*n)++] = *s++;
    o[*n] = 0;
}

static void app_u(char *o, int *n, int cap, unsigned v) {
    char b[12];
    int k = 0;
    if (!v) {
        app_s(o, n, cap, "0");
        return;
    }
    while (v && k < 12) {
        b[k++] = (char)('0' + (v % 10));
        v /= 10;
    }
    while (k) o[(*n)++] = b[--k];
    if (*n > cap) *n = cap;
    o[*n] = 0;
}

static int desk_on = 1;
static void desk_paint(int row, const char *left) {
    int x;
    if (row < 0 || row > 24) return;
    row_clear(row, (unsigned short)((0x0f << 8) | ' '));
    if (!left) return;
    for (x = 0; left[x] && x < COLS; x++) vga_cell(x, row, left[x], 0x0f);
}

static int storage_up;
static int polls_armed; /* 0 until after login — USB/IFS polls starve QEMU login keys */
static void status_text(char *o, int cap) {
    char path[48], place[16];
    int n = 0;
    o[0] = 0;
    /* ifs_* before storage_bringup can hang if BSS was not zeroed. */
    if (storage_up) {
        ifs_path(path, 48);
        ifs_place(place, 16);
    } else {
        path[0] = 0;
        place[0] = 'n';
        place[1] = 'o';
        place[2] = 'n';
        place[3] = 'e';
        place[4] = 0;
    }
    if (yscroll <= 0) app_s(o, &n, cap, desk_on ? "home desk" : "live");
    else {
        int last = nlog - 1 - yscroll;
        int first = last - (VROWS - 1);
        if (last < 0) last = 0;
        if (first < 0) first = 0;
        app_s(o, &n, cap, "scroll ");
        app_u(o, &n, cap, (unsigned)(first + 1));
        app_s(o, &n, cap, "-");
        app_u(o, &n, cap, (unsigned)(last + 1));
        app_s(o, &n, cap, " of ");
        app_u(o, &n, cap, (unsigned)nlog);
    }
    app_s(o, &n, cap, "  ");
    app_s(o, &n, cap, place);
    app_s(o, &n, cap, "  ");
    app_s(o, &n, cap, path);
}

static int prompt_last = 1;
static char last_cmd[160];
static int view_ok = 1; /* clear during earliest boot if needed */
/* Desk shell capture: copy putc into the window, and skip the VGA redraw. */
static int log_quiet;
static int sh_cap;
static int sh_proc_sep;
static int sh_sep_exit;
static int sh_leave_desk;
static int sh_hist_quiet;
static void (*sh_wait_paint)(void);
static u64 sh_wait_tsc;
static void sh_screen_putc(char c);
static void sh_screen_clear(void);
static void view_draw(void) {
    int last, first, r, x, src;
    char st[81];
    if (log_quiet) return;
    if (!view_ok || !logch) return;
    mirror_on = os_fb_shell_visible();
    if (nlog < 1) nlog = 1;
    if (yscroll < 0) yscroll = 0;
    if (yscroll > nlog - 1) yscroll = nlog - 1;
    last = nlog - 1 - yscroll;
    if (last < 0) last = 0;
    {
        int row0 = 0, rows = VROWS;
        first = last - (rows - 1);
        if (first < 0) first = 0;
        if (blink_on) blink_poll();
        for (r = 0; r < rows; r++) {
            src = first + r;
            for (x = 0; x < COLS; x++) {
                char ch = ' ';
                u8 attr = 0x0f;
                if (src >= 0 && src < nlog && src <= last) {
                    ch = (char)logch[(u64)src * COLS + x];
                    attr = logat[(u64)src * COLS + x];
                    if (!attr) attr = 0x0f;
                }
                if (blink_on && (blink_mode & BLINK_MD_SCREEN))
                    attr = blink_attr_map(attr);
                vga_cell(x, row0 + r, ch, attr);
            }
        }
    }
    if (desk_on) {
        status_text(st, 34);
        desk_paint(23, st);
    } else {
        status_text(st, 78);
        row_clear(23, (unsigned short)((0x0f << 8) | ' '));
        for (x = 0; st[x] && x < COLS; x++) vga_cell(x, 23, st[x], 0x0f);
    }
    row_clear(24, (unsigned short)((0x0f << 8) | ' '));
    if (editing && iprompt) {
        int plen = 0, caret, off, logical, screen, cx;
        const char *p = iprompt;
        while (p[plen]) plen++;
        if (inpos < 0) inpos = 0;
        if (inpos > inlen) inpos = inlen;
        caret = plen + inpos;
        off = caret >= COLS ? caret - (COLS - 1) : 0;
        logical = 0;
        screen = 0;
        while (*p) {
            if (logical >= off && screen < COLS)
                vga_cell(screen++, 24, *p, 0x0f);
            p++;
            logical++;
        }
        for (x = 0; x < inlen; x++) {
            char ch = ihide ? '*' : (ibuf ? ibuf[x] : ' ');
            if (logical >= off && screen < COLS)
                vga_cell(screen++, 24, ch, 0x0f);
            logical++;
        }
        cx = caret - off;
        if (cx < 0) cx = 0;
        if (cx >= COLS) cx = COLS - 1;
        {
            char ch = ' ';
            u8 ca = 0xf0;
            if (inpos < inlen && ibuf)
                ch = ihide ? '*' : ibuf[inpos];
            if (blink_on && (blink_mode & BLINK_MD_CURSOR))
                ca = blink_phase ? 0xf0 : color;
            vga_cell(cx, 24, ch, ca);
        }
        hwcursor(cx, 24);
    } else {
        const char *h = "^C copy  ^X cut  ^V paste   left right";
        int c = 0;
        while (h[c]) {
            vga_cell(c, 24, h[c], 0x0f);
            c++;
        }
        r = last - first;
        if (r < 0) r = 0;
        if (r >= VROWS) r = VROWS - 1;
        x = lcol;
        if (x >= COLS) x = COLS - 1;
        hwcursor(x, r);
    }
    if (blink_on) blink_draw_overlays();
    os_fb_mirror_console();
}

static void log_init(void) {
    logch = (u8 *)0x400000UL;
    logat = (u8 *)0x40A000UL;
    mem_set(logch, ' ', (u64)LOGN * COLS);
    mem_set(logat, 0x0f, (u64)LOGN * COLS);
    nlog = 1;
    lcol = 0;
    yscroll = 0;
    editing = 0;
}

static void log_nl(void) {
    if (nlog < 1) nlog = 1;
    if (nlog >= LOGN) {
        mem_move(logch, logch + COLS, (u64)(LOGN - 1) * COLS);
        mem_move(logat, logat + COLS, (u64)(LOGN - 1) * COLS);
        nlog = LOGN - 1;
        if (yscroll > 0) yscroll--;
    }
    mem_set(logch + (u64)nlog * COLS, ' ', COLS);
    mem_set(logat + (u64)nlog * COLS, color, COLS);
    nlog++;
    lcol = 0;
}

static void log_ch(char c) {
    if (!logch) return;
    if (c == '\r') {
        lcol = 0;
        return;
    }
    if (c == '\b') {
        if (lcol > 0) {
            lcol--;
            logch[(u64)(nlog - 1) * COLS + lcol] = ' ';
        }
        view_draw();
        return;
    }
    if (c == '\n') {
        log_nl();
        yscroll = 0;
        view_draw();
        return;
    }
    if (lcol >= COLS) log_nl();
    logch[(u64)(nlog - 1) * COLS + lcol] = (u8)c;
    logat[(u64)(nlog - 1) * COLS + lcol] = color;
    lcol++;
    yscroll = 0;
    view_draw();
}

#define PIPE_CAP 2048
static char pipe_capb[PIPE_CAP];
static char pipe_hold[PIPE_CAP];
static int pipe_cap_n, pipe_hold_n, pipe_on, pipe_has, pipe_busy;
void putc(char c) {
    if (pipe_on) {
        if (pipe_cap_n + 1 < PIPE_CAP) pipe_capb[pipe_cap_n++] = c;
        return;
    }
    serial_out(c);
    if (sh_cap) sh_screen_putc(c);
    /* Separate desk process does not write the kernel scrollback. */
    if (sh_proc_sep) return;
    if (view_ok) log_ch(c);
}

static void log_text(const char *s) {
    if (!s) return;
    while (*s) log_ch(*s++);
}

void cls(void) {
    u8 fill;
    if (sh_cap) sh_screen_clear();
    if (sh_proc_sep) return;
    if (!logch) return;
    fill = color ? color : (u8)((theme_bg << 4) | (theme_fg & 0x0f));
    mem_set(logch, ' ', (u64)LOGN * COLS);
    mem_set(logat, fill, (u64)LOGN * COLS);
    nlog = 1;
    lcol = 0;
    yscroll = 0;
    view_draw();
}

void eko(const char *s) {
    if (!s) return;
    while (*s) putc(*s++);
    putc('\n');
}

void prints(const char *s) {
    if (!s) return;
    while (*s) putc(*s++);
}

static void tpl_banner(void) {
    u8 saved = color;
    color = theme_banner ? theme_banner : (u8)((theme_bg << 4) | (theme_fg & 0x0f));
    eko("infinit OS 0.0003 Longview");
    color = saved ? saved : (u8)((theme_bg << 4) | (theme_fg & 0x0f));
}

static int job_detach_req, job_cancel_req, pause_arm, job_zapped;
static int key_push = -1;
static int fg_id = -1, last_job = -1;
static int sched_hit(void);
static int getc_nb(void);
static int sleep_ms(unsigned ms) {
    unsigned i, j;
    for (i = 0; i < ms; i++) {
        int c;
        for (j = 0; j < 800; j++)
            __asm__ volatile ("pause");
        c = getc_nb();
        if (c == 26) {
            job_cancel_req = 1;
            return -3;
        }
        if (c == 3) {
            job_detach_req = 1;
            return -4;
        }
        if (c > 0) key_push = c;
        if (job_cancel_req) return -3;
        if (job_detach_req) return -4;
        if (sched_hit()) return -2;
    }
    return 0;
}

/* High-resolution command timer: RDTSC → seconds with 27 fractional digits. */
static u64 tsc_hz;
static int speed_depth;
static int run_line(const char *s);
static void cmd_speed(const char *rest);
static int is_tasm_line(const char *s);
static int find_tasm_end(int from);
static void tasm_run_lines(int a, int b);
static int run_script(const char *name);
static void exec_mixed(const char *src);
static u64 rdtsc64(void) {
    u32 lo, hi;
    __asm__ volatile ("lfence; rdtsc; lfence" : "=a"(lo), "=d"(hi));
    return ((u64)hi << 32) | lo;
}
static void tsc_calibrate(void) {
    u64 t0, t1, d;
    unsigned i, j;
    t0 = rdtsc64();
    for (i = 0; i < 100; i++)
        for (j = 0; j < 800; j++)
            __asm__ volatile ("pause");
    t1 = rdtsc64();
    d = t1 - t0;
    /* 100× the sleep_ms inner loop ≈ 100 ms → ×10 for Hz. */
    tsc_hz = d * 10ULL;
    if (tsc_hz < 1000000ULL) tsc_hz = 2000000000ULL;
}
static void put_u64(char *o, int *n, int cap, u64 v) {
    char tmp[24];
    int k = 0, i;
    if (v == 0) {
        if (*n + 1 < cap) o[(*n)++] = '0';
        return;
    }
    while (v && k < 24) {
        tmp[k++] = (char)('0' + (v % 10ULL));
        v /= 10ULL;
    }
    for (i = k - 1; i >= 0 && *n + 1 < cap; i--) o[(*n)++] = tmp[i];
}
/* unit: 0=s 1=ms 2=us 3=ns. digits: 0..27 fractional places. */
static void fmt_ticks(u64 ticks, int digits, int unit, char *o, int cap) {
    static const u64 scale_tab[4] = {1ULL, 1000ULL, 1000000ULL, 1000000000ULL};
    u64 scale, whole, rem, hi, lo;
    int n = 0, d;
    if (!tsc_hz) tsc_calibrate();
    if (cap < 4) {
        if (cap > 0) o[0] = 0;
        return;
    }
    if (digits < 0) digits = 0;
    if (digits > 27) digits = 27;
    if (unit < 0 || unit > 3) unit = 0;
    scale = scale_tab[unit];
    /* value = ticks * scale / tsc_hz  (split to limit overflow) */
    hi = ticks / tsc_hz;
    lo = ticks % tsc_hz;
    whole = hi * scale + (lo * scale) / tsc_hz;
    rem = (lo * scale) % tsc_hz;
    put_u64(o, &n, cap, whole);
    if (digits > 0 && n + 1 < cap) {
        o[n++] = '.';
        for (d = 0; d < digits && n + 1 < cap; d++) {
            rem *= 10ULL;
            o[n++] = (char)('0' + (int)(rem / tsc_hz));
            rem %= tsc_hz;
        }
    }
    o[n] = 0;
}
static void fmt_secs_27(u64 ticks, char *o, int cap) {
    fmt_ticks(ticks, 27, 0, o, cap);
}

static void serial_init(void) {
    outb(0x3f8 + 1, 0);
    outb(0x3f8 + 3, 0x80);
    outb(0x3f8 + 0, 3);
    outb(0x3f8 + 1, 0);
    outb(0x3f8 + 3, 3);
    outb(0x3f8 + 2, 0xc7);
    outb(0x3f8 + 4, 0x0b);
}
/* 8042 PS/2 controller: enable keyboard port for baremetal and USB-legacy. */
static int ps2_wait_write(void) {
    int i;
    for (i = 0; i < 100000; i++) {
        if (!(inb(0x64) & 2)) return 0;
        __asm__ volatile ("pause");
    }
    return -1;
}
static int ps2_wait_read(void) {
    int i;
    for (i = 0; i < 100000; i++) {
        if (inb(0x64) & 1) return 0;
        __asm__ volatile ("pause");
    }
    return -1;
}
static void ps2_init(void) {
    u8 cfg;
    int i;
    if (ps2_wait_write()) return;
    outb(0x64, 0xad); /* disable first port */
    if (!ps2_wait_write()) outb(0x64, 0xa7); /* disable aux */
    for (i = 0; i < 256; i++) {
        if (!(inb(0x64) & 1)) break;
        (void)inb(0x60);
    }
    if (ps2_wait_write()) return;
    outb(0x64, 0x20);
    if (ps2_wait_read()) return;
    cfg = inb(0x60);
    cfg |= 0x41;  /* IRQ1 + scancode translation */
    cfg &= (u8)~0x30; /* clocks on */
    cfg &= (u8)~0x02; /* no IRQ12 needed; we poll */
    if (ps2_wait_write()) return;
    outb(0x64, 0x60);
    if (ps2_wait_write()) return;
    outb(0x60, cfg);
    if (ps2_wait_write()) return;
    outb(0x64, 0xae); /* enable keyboard port */
    if (ps2_wait_write()) return;
    outb(0x60, 0xf4); /* enable scanning */
    if (!ps2_wait_read()) (void)inb(0x60); /* ACK or timeout */
}

/* ── keyboard + serial ── */
static const char kmap[128] = {
    0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*',
    0, ' '
};
static const char kmap_s[128] = {
    0, 27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0, '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*',
    0, ' '
};

static int shift_on, ctrl_on, key_e0, ansi_st, ansi_n;
static void job_on_cancel(void);
static void job_on_detach(void);
static void job_on_pause(void);
static int job_running(void);
static int job_in_task(void);

static int ansi_key(int b) {
    if (ansi_st == 1) {
        ansi_st = 0;
        if (b == '[') {
            ansi_st = 2;
            ansi_n = 0;
            return -1;
        }
        return 27;
    }
    if (ansi_st == 2) {
        if (b >= '0' && b <= '9') {
            ansi_n = b - '0';
            ansi_st = 3;
            return -1;
        }
        ansi_st = 0;
        if (b == 'A') return K_UP;
        if (b == 'B') return K_DN;
        if (b == 'C') return K_RIGHT;
        if (b == 'D') return K_LEFT;
        if (b == 'H') return K_HOME;
        if (b == 'F') return K_END;
        return -1;
    }
    if (ansi_st == 3) {
        if (b >= '0' && b <= '9') {
            ansi_n = ansi_n * 10 + (b - '0');
            return -1;
        }
        ansi_st = 0;
        if (b == '~') {
            if (ansi_n == 5) return K_PGUP;
            if (ansi_n == 6) return K_PGDN;
            if (ansi_n == 1) return K_HOME;
            if (ansi_n == 3) return K_DEL;
            if (ansi_n == 4) return K_END;
        }
        return -1;
    }
    return b;
}

/* Set when getc_nb consumed a controller byte, even if it was a break
 * or an Esc prefix and the return is -1. Shell burst drain uses this
 * so a release code does not look like an empty queue. */
static int key_pulled;
static int getc_nb(void) {
    u8 st, sc;
    int c;
    static u64 side_poll_tsc;
    key_pulled = 0;
    /* Read keys/serial first. mouse_poll (UHCI) before that starved login under TCG. */
    if (key_push >= 0) {
        c = key_push;
        key_push = -1;
        return c;
    }
    c = usb_kbd_pop();
    if (c > 0) {
        key_pulled = 1;
        return c;
    }
    if (inb(0x3f8 + 5) & 1) {
        key_pulled = 1;
        c = (int)inb(0x3f8);
        if (ansi_st == 0 && c == 27) {
            ansi_st = 1;
            return -1;
        }
        if (ansi_st) return ansi_key(c);
        return c;
    }
    st = inb(0x64);
    if (st & 1) {
        key_pulled = 1;
        /* Aux/mouse byte on PS/2: feed the mouse driver. */
        if (st & 0x20) {
            mouse_ps2_byte(inb(0x60));
            return -1;
        }
        sc = inb(0x60);
        if (sc == 0xe0) {
            key_e0 = 1;
            return -1;
        }
        if (key_e0) {
            key_e0 = 0;
            if (sc == 0x1d) {
                ctrl_on = 1;
                return -1;
            }
            if (sc == 0x9d) {
                ctrl_on = 0;
                return -1;
            }
            if (sc & 0x80) return -1;
            if (sc == 0x48) return K_UP;
            if (sc == 0x50) return K_DN;
            if (sc == 0x4b) return K_LEFT;
            if (sc == 0x4d) return K_RIGHT;
            if (sc == 0x49) return K_PGUP;
            if (sc == 0x51) return K_PGDN;
            if (sc == 0x47) return K_HOME;
            if (sc == 0x4f) return K_END;
            if (sc == 0x53) return K_DEL;
            if (sc == 0x1c) return '\n';
            if (sc == 0x5b || sc == 0x5c) return K_SUPER; /* Left/Right GUI */
            return -1;
        }
        if (sc == 0x1d) {
            ctrl_on = 1;
            return -1;
        }
        if (sc == 0x9d) {
            ctrl_on = 0;
            return -1;
        }
        if (sc == 0x2a || sc == 0x36) {
            shift_on = 1;
            return -1;
        }
        if (sc == 0xaa || sc == 0xb6) {
            shift_on = 0;
            return -1;
        }
        if (sc & 0x80) return -1;
        if (sc == 0x43) return K_F9; /* F9 (Ctrl+F9 handled in HomeDesk) */
        if (sc >= 128) return -1;
        if (ctrl_on) {
            int ch = (int)kmap[sc];
            if (ch >= 'a' && ch <= 'z') return ch - 'a' + 1;
            if (ch == '/') return K_CTRL_SLASH;
            return -1;
        }
        return (int)(shift_on ? kmap_s[sc] : kmap[sc]);
    }
    /* After login: light USB mouse drain only. IFS/mail/repo in getc_nb
       starved the shell prompt the same way UHCI starved login. */
    if (polls_armed) {
        u64 now = rdtsc64();
        u64 gap = tsc_hz ? (tsc_hz / 30ULL) : 50000000ULL;
        if (!side_poll_tsc || now - side_poll_tsc >= gap) {
            side_poll_tsc = now;
            mouse_poll();
            blink_poll();
            if (blink_on) blink_draw_overlays();
        }
    }
    return -1;
}

/* Next key already sitting in the controller. Skips break/prefix bytes.
 * A lone Esc (no '[' after it) comes back as 27. Empty queue is -1.
 * HomeDesk applies the whole burst before the window repaint, or a slow
 * frame overflows the keyboard queue and drops the rest of the line. */
static int shell_pull_key(void) {
    int spins = 0;
    while (spins++ < 160) {
        int c = getc_nb();
        if (c > 0) return c;
        if (ansi_st == 1 && !key_pulled) {
            ansi_st = 0;
            return 27;
        }
        if (!key_pulled) return -1;
    }
    return -1;
}

/* Net / cable between commands. Skip auth_gov_poll here — IFS from the
   prompt path hung QEMU before run_line (no ruby output). Democracy still
   tallies via explicit `gov tally` / later idle hook. */
static void shell_side_poll(void) {
    if (!polls_armed) return;
    mail_poll();
    repo_poll();
    cable_poll();
    /* Idle IFS2 so a command can return to the prompt if IFS has pending I/O. */
    ifs_idle();
}

static void sched_once(void);
static int sched_pump, sched_lock;
static int getc(void) {
    int c, spin;
    for (;;) {
        if (job_cancel_req) {
            job_cancel_req = 0;
            return 26;
        }
        if (job_detach_req) {
            job_detach_req = 0;
            return 3;
        }
        c = getc_nb();
        if (c == 26 || c == 3 || c > 0) {
            saver_note_input();
            return c;
        }
        if (ansi_st == 1) {
            for (spin = 0; spin < 100000 && ansi_st == 1; spin++) {
                c = getc_nb();
                if (c > 0 || ansi_st != 1) break;
                __asm__ volatile ("pause");
            }
            if (ansi_st == 1) {
                ansi_st = 0;
                saver_note_input();
                return 27;
            }
            if (c > 0) {
                saver_note_input();
                return c;
            }
        }
        /* idle screen saver while blocked on input */
        if (saver_idle_on && !saver_busy && editing && saver_after_sec > 0) {
            u64 now, lim;
            if (!tsc_hz) tsc_calibrate();
            if (!saver_last_tsc) saver_last_tsc = rdtsc64();
            now = rdtsc64();
            lim = (u64)saver_after_sec * tsc_hz;
            if (lim && now - saver_last_tsc >= lim) {
                saver_run();
                saver_note_input();
                view_draw();
            }
        }
        if (sched_pump && !sched_lock && !ansi_st) sched_once();
        if (sh_wait_paint) {
            u64 now = rdtsc64();
            u64 gap = tsc_hz ? (tsc_hz / 12ULL) : 100000000ULL;
            if (!sh_wait_tsc || now - sh_wait_tsc >= gap) {
                sh_wait_tsc = now;
                sh_wait_paint();
            }
        }
        __asm__ volatile ("pause");
    }
}

void os_cell(int x, int y, int ch, int attr) {
    if (x < 0 || y < 0 || x >= COLS || y >= 25) return;
    vga_cell(x, y, (char)ch, (u8)attr);
}
void os_fill(void) {
    int y, x;
    for (y = 0; y < 25; y++)
        for (x = 0; x < COLS; x++)
            vga_cell(x, y, ' ', 0x0f);
}
void os_redraw(void) { view_draw(); }
int os_key(void) { return getc_nb(); }
void os_unget(int c) { if (c >= 0) key_push = c; }
void os_pause(unsigned ms) {
    unsigned i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 800; j++)
            __asm__ volatile ("pause");
}
int os_wait(unsigned ms) {
    unsigned i, j, cspin;
    int c;
    for (i = 0; i < ms; i++) {
        for (j = 0; j < 800; j++)
            __asm__ volatile ("pause");
        c = getc_nb();
        /* any key / Esc(27) / Ctrl+Z(26) / Ctrl+C(3) exits waiters (draw, png, saver) */
        if (c == 26 || c == 3 || c == 27 || c > 0) return c;
        if (ansi_st == 1) {
            for (cspin = 0; cspin < 20000 && ansi_st == 1; cspin++) {
                c = getc_nb();
                if (c > 0 || c == 27 || ansi_st != 1) break;
                __asm__ volatile ("pause");
            }
            if (ansi_st == 1) {
                ansi_st = 0;
                return 27;
            }
            if (c == 26 || c == 3 || c == 27 || c > 0) return c;
        }
    }
    return 0;
}

static int recall_on;
#define HISTN 32
#define HISTC 160
static char *histb;
static int hist_n, hist_at;
static char hist_cur[HISTC];

static void hist_init(void) {
    histb = (char *)0x580000UL;
    mem_set(histb, 0, (u64)HISTN * HISTC);
    hist_n = 0;
    hist_at = 0;
    hist_cur[0] = 0;
}
static char *hist_slot(int i) { return histb + (u64)i * HISTC; }
static int hist_same(const char *a, const char *b) {
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}
static void hist_load(char *buf, int max, int *n, const char *s) {
    int i = 0;
    if (!s) s = "";
    while (s[i] && i + 1 < max) {
        buf[i] = s[i];
        i++;
    }
    buf[i] = 0;
    *n = i;
    inlen = i;
    inpos = i;
    if (!sh_hist_quiet) view_draw();
}
static void hist_up(char *buf, int max, int *n) {
    int i = 0;
    if (hist_n <= 0 || hist_at <= 0) return;
    if (hist_at == hist_n) {
        while (buf[i] && i < HISTC - 1) {
            hist_cur[i] = buf[i];
            i++;
        }
        hist_cur[i] = 0;
    }
    hist_at--;
    hist_load(buf, max, n, hist_slot(hist_at));
}
static void hist_down(char *buf, int max, int *n) {
    if (hist_at >= hist_n) return;
    hist_at++;
    if (hist_at >= hist_n) hist_load(buf, max, n, hist_cur);
    else hist_load(buf, max, n, hist_slot(hist_at));
}
static void hist_save(const char *s) {
    int i = 0;
    if (!s || !s[0]) return;
    if (hist_n > 0 && hist_same(hist_slot(hist_n - 1), s)) {
        hist_at = hist_n;
        return;
    }
    if (hist_n >= HISTN) {
        mem_move(histb, histb + HISTC, (u64)(HISTN - 1) * HISTC);
        hist_n = HISTN - 1;
    }
    while (s[i] && i < HISTC - 1) {
        hist_slot(hist_n)[i] = s[i];
        i++;
    }
    hist_slot(hist_n)[i] = 0;
    hist_n++;
    hist_at = hist_n;
}

static void scroll_by(int d) {
    char st[81];
    int i;
    yscroll += d;
    if (yscroll < 0) yscroll = 0;
    if (nlog > 0 && yscroll > nlog - 1) yscroll = nlog - 1;
    view_draw();
    status_text(st, 78);
    for (i = 0; st[i]; i++) serial_out(st[i]);
    serial_out('\n');
}

#define CLIPN 4096
static char *clipb;
static int clip_n;

static void clip_init(void) {
    clipb = (char *)0x590000UL;
    mem_set(clipb, 0, CLIPN);
    clip_n = 0;
}
static void clip_copy(const char *s, int n) {
    if (!s || n <= 0) {
        clip_n = 0;
        return;
    }
    if (n > CLIPN) n = CLIPN;
    mem_copy(clipb, s, (u64)n);
    clip_n = n;
}
struct tpl_pool;
static struct tpl_pool *tpl_pool;
static void *tpl_alloc_p(struct tpl_pool *p, u32 n);
static char *rl_buf;
static int rl_cap;
static char *hd_term;
static int hd_term_cap;
static char *in_buf;
static int in_cap;
static int rl_fit(char **buf, int *max, int need);
static int pool_fit(char **slot, int *cap, int need);

static void line_insert(char *buf, int max, int *n, int ch) {
    if (*n + 1 >= max) return;
    if (inpos < *n) mem_move(buf + inpos + 1, buf + inpos, (u64)(*n - inpos));
    buf[inpos] = (char)ch;
    (*n)++;
    inpos++;
    buf[*n] = 0;
    inlen = *n;
}
static void line_back(char *buf, int *n) {
    if (inpos <= 0) return;
    mem_move(buf + inpos - 1, buf + inpos, (u64)(*n - inpos));
    inpos--;
    (*n)--;
    buf[*n] = 0;
    inlen = *n;
}
static void line_del(char *buf, int *n) {
    if (inpos >= *n) return;
    mem_move(buf + inpos, buf + inpos + 1, (u64)(*n - inpos - 1));
    (*n)--;
    buf[*n] = 0;
    inlen = *n;
}

static int readline(char *buf, int max, int hide, const char *prompt) {
    int n = 0, c, i;
    ibuf = buf;
    inlen = 0;
    inpos = 0;
    ihide = hide;
    iprompt = prompt ? prompt : "";
    editing = 1;
    buf[0] = 0;
    if (prompt) {
        for (i = 0; prompt[i]; i++) serial_out(prompt[i]);
    }
    view_draw();
    for (;;) {
        c = getc();
        if (c == 26) {
            job_on_cancel();
            buf[0] = 0;
            n = 0;
            inlen = 0;
            inpos = 0;
            serial_out('\n');
            editing = 0;
            view_draw();
            return -1;
        }
        if (c == 3) {
            if (job_running()) {
                job_on_detach();
                view_draw();
            } else if (!hide) clip_copy(buf, n);
            continue;
        }
        if (pause_arm && n == 0 && (c == 'p' || c == 'P')) {
            job_on_pause();
            view_draw();
            continue;
        }
        if (pause_arm) pause_arm = 0;
        if (c == K_UP) {
            yscroll = 0;
            hist_up(buf, max, &n);
            continue;
        }
        if (c == K_DN) {
            yscroll = 0;
            hist_down(buf, max, &n);
            continue;
        }
        if (c == K_PGUP) {
            scroll_by(VROWS - 1);
            continue;
        }
        if (c == K_PGDN) {
            scroll_by(1 - VROWS);
            continue;
        }
        if (c == K_LEFT) {
            yscroll = 0;
            if (inpos > 0) inpos--;
            view_draw();
            continue;
        }
        if (c == K_RIGHT) {
            yscroll = 0;
            if (inpos < n) inpos++;
            view_draw();
            continue;
        }
        if (c == K_HOME || c == 1) {
            if (c == K_HOME && yscroll > 0) {
                scroll_by(LOGN);
                continue;
            }
            yscroll = 0;
            inpos = 0;
            view_draw();
            continue;
        }
        if (c == K_END || c == 5) {
            if (c == K_END && yscroll > 0) {
                yscroll = 0;
                scroll_by(0);
                inpos = n;
                view_draw();
                continue;
            }
            inpos = n;
            view_draw();
            continue;
        }
        if (c == 3) {
            if (!hide) clip_copy(buf, n);
            continue;
        }
        if (c == 24) {
            if (!hide) {
                clip_copy(buf, n);
                buf[0] = 0;
                n = 0;
                inlen = 0;
                inpos = 0;
                view_draw();
            }
            continue;
        }
        if (c == 22) {
            int k;
            yscroll = 0;
            for (k = 0; k < clip_n; k++) {
                if (clipb[k] == '\n' || clipb[k] == '\r') break;
                if (n + 1 >= max && !rl_fit(&buf, &max, n + 2)) break;
                line_insert(buf, max, &n, (unsigned char)clipb[k]);
            }
            view_draw();
            continue;
        }
        if (yscroll && c >= 32 && c < 256) yscroll = 0;
        if (c == '\r' || c == '\n') {
            buf[n] = 0;
            if (!hide) {
                int k = 0;
                hist_save(buf);
                while (buf[k] && k < 159) {
                    last_cmd[k] = buf[k];
                    k++;
                }
                last_cmd[k] = 0;
            }
            serial_out('\n');
            editing = 0;
            inlen = 0;
            inpos = 0;
            view_draw();
            return n;
        }
        if (c == '\b' || c == 127) {
            line_back(buf, &n);
            view_draw();
            continue;
        }
        if (c == K_DEL || c == 4) {
            line_del(buf, &n);
            view_draw();
            continue;
        }
        if (c < 32 || c >= 256) continue;
        if (n + 1 >= max && !rl_fit(&buf, &max, n + 2)) continue;
        line_insert(buf, max, &n, c);
        if (inpos == n) serial_out(hide ? '*' : (char)c);
        view_draw();
    }
}

/* ted — text editor. 256 KiB covers the seeded manuals.
   Direct screen. Does not write the scroll log.
   After HomeDesk the visible console is the framebuffer mirror, so every
   cell must go through vga_cell/row_clear and os_fb_mirror_console. */
#define TEDN (256 * 1024)
static u8 *tedb;
static int ted_n, ted_pos, ted_top, ted_dirty, ted_arm, ted_goal;
static int ted_nums, ted_trim;
static char ted_path[160];
static void tasm_run(const char *src);

static void ser_line(const char *s) {
    while (*s) serial_out(*s++);
    serial_out('\n');
}

static int ted_ls(int pos) {
    if (pos > ted_n) pos = ted_n;
    while (pos > 0 && tedb[pos - 1] != '\n') pos--;
    return pos;
}
static int ted_le(int pos) {
    if (pos < 0) pos = 0;
    while (pos < ted_n && tedb[pos] != '\n') pos++;
    return pos;
}
static int ted_ln(int pos) {
    int i, n = 0;
    if (pos > ted_n) pos = ted_n;
    for (i = 0; i < pos; i++)
        if (tedb[i] == '\n') n++;
    return n;
}
static int ted_off(int line) {
    int i = 0, n = 0;
    if (line <= 0) return 0;
    while (i < ted_n) {
        if (tedb[i++] == '\n') {
            n++;
            if (n == line) return i;
        }
    }
    return ted_n;
}
static void ted_see_n(int rows) {
    int gap;
    if (rows < 3) rows = 3;
    if (ted_ln(ted_pos) < ted_ln(ted_top)) ted_top = ted_ls(ted_pos);
    for (gap = 0; gap < LOGN; gap++) {
        int n;
        if (ted_ln(ted_pos) - ted_ln(ted_top) < rows) break;
        n = ted_le(ted_top);
        if (n >= ted_n) break;
        ted_top = n + 1;
    }
}
static void ted_see(void) { ted_see_n(VROWS); }
/* Basename only — HomeDesk Save writes into the live desk folder. */
static char ted_name[40];
static void ted_set_name(const char *name) {
    int i = 0;
    if (!name || !name[0]) name = "untitled.txt";
    while (name[i] && i + 1 < 40) {
        if (name[i] == '/') {
            name += i + 1;
            i = 0;
            continue;
        }
        i++;
    }
    i = 0;
    while (name[i] && i + 1 < 40) {
        ted_name[i] = name[i];
        i++;
    }
    ted_name[i] = 0;
    if (!ted_name[0]) {
        ted_name[0] = 'u';
        ted_name[1] = 0;
    }
}
static void ted_join_dir(char *out, int cap, const char *dir, const char *name) {
    int k = 0;
    const char *a;
    if (!out || cap < 4) return;
    a = dir && dir[0] ? dir : "/";
    while (*a && k + 1 < cap) out[k++] = *a++;
    if (k > 0 && out[k - 1] != '/' && k + 1 < cap) out[k++] = '/';
    a = name && name[0] ? name : "untitled.txt";
    while (*a && k + 1 < cap) out[k++] = *a++;
    out[k] = 0;
}
/* Load text into the shared ted buffer for in-desk or fullscreen use. */
static int ted_load_buf(const char *path) {
    u32 got = 0;
    int i, rr;
    tedb = (u8 *)0x600000UL;
    mem_set(tedb, 0, TEDN);
    rr = ifs_read(path, tedb, TEDN, &got);
    if (rr == -2) return -2;
    if (rr == -3) return -3;
    if (rr == -1) got = 0;
    else if (rr) return -1;
    for (i = 0; i < (int)got; i++)
        if (!tedb[i]) return -4;
    ted_n = (int)got;
    ted_pos = 0;
    ted_top = 0;
    ted_dirty = 0;
    ted_arm = 0;
    ted_goal = 0;
    {
        int n = 0;
        while (path[n] && n + 1 < 160) {
            ted_path[n] = path[n];
            n++;
        }
        ted_path[n] = 0;
    }
    ted_set_name(path);
    return 0;
}
static void ted_new_buf(const char *name) {
    tedb = (u8 *)0x600000UL;
    mem_set(tedb, 0, TEDN);
    ted_n = 0;
    ted_pos = 0;
    ted_top = 0;
    ted_dirty = 0;
    ted_arm = 0;
    ted_goal = 0;
    ted_path[0] = 0;
    ted_set_name(name && name[0] ? name : "untitled.txt");
}
static void ted_mark(void) { ted_goal = ted_pos - ted_ls(ted_pos); }
static int ted_ins(int ch) {
    if (ted_n >= TEDN || ch == 0) return 0;
    if (ted_pos < ted_n)
        mem_move(tedb + ted_pos + 1, tedb + ted_pos, (u64)(ted_n - ted_pos));
    tedb[ted_pos++] = (u8)ch;
    ted_n++;
    ted_dirty = 1;
    ted_arm = 0;
    ted_mark();
    return 1;
}
static void ted_bs(void) {
    if (ted_pos <= 0) return;
    mem_move(tedb + ted_pos - 1, tedb + ted_pos, (u64)(ted_n - ted_pos));
    ted_pos--;
    ted_n--;
    ted_dirty = 1;
    ted_arm = 0;
    ted_mark();
}
static void ted_delc(void) {
    if (ted_pos >= ted_n) return;
    if (ted_pos + 1 < ted_n)
        mem_move(tedb + ted_pos, tedb + ted_pos + 1, (u64)(ted_n - ted_pos - 1));
    ted_n--;
    ted_dirty = 1;
    ted_arm = 0;
    ted_mark();
}
static void ted_vert(int dir) {
    int col, line, ns, ne, maxl;
    col = ted_goal;
    line = ted_ln(ted_pos) + dir;
    maxl = ted_ln(ted_n);
    if (line < 0) line = 0;
    if (line > maxl) line = maxl;
    ns = ted_off(line);
    ne = ted_le(ns);
    if (col > ne - ns) col = ne - ns;
    if (col < 0) col = 0;
    ted_pos = ns + col;
}
static void ted_copy_line(void) {
    int a = ted_ls(ted_pos);
    int b = ted_le(ted_pos);
    clip_copy((const char *)tedb + a, b - a);
}
static void ted_cut_line(void) {
    int a = ted_ls(ted_pos);
    int b = ted_le(ted_pos);
    int end = b;
    if (b < ted_n && tedb[b] == '\n') end = b + 1;
    clip_copy((const char *)tedb + a, end - a);
    if (end < ted_n) mem_move(tedb + a, tedb + end, (u64)(ted_n - end));
    ted_n -= end - a;
    if (ted_n < 0) ted_n = 0;
    ted_pos = a;
    if (ted_pos > ted_n) ted_pos = ted_n;
    ted_dirty = 1;
    ted_arm = 0;
    ted_mark();
}
static void ted_paste(void) {
    int k;
    for (k = 0; k < clip_n; k++) {
        if (clipb[k] == '\r') continue;
        if (!ted_ins((unsigned char)clipb[k])) break;
    }
}
static void ted_kill_trail(void) {
    int r = 0, w = 0;
    if (!ted_trim || ted_n <= 0) return;
    while (r < ted_n) {
        int line = r, end, k;
        while (r < ted_n && tedb[r] != '\n') r++;
        end = r;
        while (end > line && (tedb[end - 1] == ' ' || tedb[end - 1] == '\t')) end--;
        for (k = 0; k < end - line; k++) tedb[w + k] = tedb[line + k];
        w += end - line;
        if (r < ted_n && tedb[r] == '\n') {
            tedb[w++] = '\n';
            r++;
        }
    }
    ted_n = w;
    if (ted_pos > ted_n) ted_pos = ted_n;
    ted_mark();
}
static void ted_save(const char *path) {
    ted_kill_trail();
    int r = ifs_save(path, tedb, (u32)ted_n);
    if (!r) {
        ted_dirty = 0;
        ted_arm = 0;
        ser_line("saved");
        return;
    }
    if (r == -3) ser_line("File is large");
    else ser_line("save fail");
}
static void ted_draw(const char *path) {
    int row, src, x, cx, cy;
    char st[81];
    const char *h;
    int n = 0, line, col, a, pl, keep;
    ted_see();
    /* vga_fill writes 0xb8000 only. After a GUI that memory is not the
       screen the user sees, so the editor looked frozen. */
    mirror_on = os_fb_shell_visible();
    for (row = 0; row < 25; row++)
        row_clear(row, (unsigned short)((0x0f << 8) | ' '));
    src = ted_top;
    cx = 0;
    cy = 0;
    for (row = 0; row < VROWS; row++) {
        int lend, hoff, bi;
        if (src > ted_n) break;
        if (src == ted_n) {
            if (ted_pos != ted_n) break;
            if (ted_n > 0 && tedb[ted_n - 1] != '\n') break;
        }
        lend = ted_le(src);
        hoff = 0;
        if (ted_pos >= src && ted_pos <= lend) {
            col = ted_pos - src;
            if (col >= COLS) hoff = col - (COLS - 1);
        }
        for (x = 0; x < COLS; x++) {
            char ch = ' ';
            u8 attr = 0x0f;
            bi = src + hoff + x;
            if (bi < lend && bi < ted_n) ch = (char)tedb[bi];
            /* A later line can share this byte index. The cursor is only on this line. */
            if (bi == ted_pos && bi <= lend) {
                attr = 0xf0;
                cx = x;
                cy = row;
            }
            vga_cell(x, row, ch, attr);
        }
        if (lend >= ted_n) break;
        src = lend + 1;
    }
    row_clear(23, (unsigned short)((0x0f << 8) | ' '));
    st[0] = 0;
    if (ted_arm) app_s(st, &n, 78, "unsaved  ctrl-q quits");
    else {
        line = ted_ln(ted_pos) + 1;
        a = ted_ls(ted_pos);
        col = ted_pos - a + 1;
        app_s(st, &n, 78, "ted ");
        pl = 0;
        while (path[pl]) pl++;
        keep = 78 - 18 - n;
        if (keep < 8) keep = 8;
        if (pl > keep) app_s(st, &n, 78, path + (pl - keep));
        else app_s(st, &n, 78, path);
        app_s(st, &n, 78, "  L");
        app_u(st, &n, 78, (unsigned)line);
        app_s(st, &n, 78, " C");
        app_u(st, &n, 78, (unsigned)col);
        if (ted_dirty) app_s(st, &n, 78, " *");
    }
    for (x = 0; st[x] && x < COLS; x++) vga_cell(x, 23, st[x], 0x0f);
    row_clear(24, (unsigned short)((0x0f << 8) | ' '));
    h = "^S save  ^Q quit  ^C copy  ^X cut  ^V paste";
    for (x = 0; h[x] && x < COLS; x++) vga_cell(x, 24, h[x], 0x0f);
    hwcursor(cx, cy);
    os_fb_mirror_console();
}
static void ted_run(const char *spec) {
    char path[160];
    int i = 0, rr, c;
    if (!spec) spec = "";
    while (*spec == ' ') spec++;
    while (*spec && i < 159) path[i++] = *spec++;
    while (i > 0 && path[i - 1] == ' ') i--;
    path[i] = 0;
    if (!path[0]) {
        eko("ted name");
        return;
    }
    rr = ted_load_buf(path);
    if (rr == -2) {
        eko("is a directory");
        return;
    }
    if (rr == -3) {
        eko("File is large");
        return;
    }
    if (rr == -4) {
        eko("Not a text file");
        return;
    }
    if (rr) {
        eko("ted fail");
        return;
    }
    editing = 0;
    ser_line("ted ready");
    ted_draw(path);
    for (;;) {
        c = getc();
        if (c == 26) {
            job_on_cancel();
            break;
        }
        if (c == 17) {
            if (ted_dirty && !ted_arm) {
                ted_arm = 1;
                ser_line("unsaved");
                ted_draw(path);
                continue;
            }
            break;
        }
        if (c == 19) {
            ted_save(path);
            ted_draw(path);
            continue;
        }
        if (c == 3) {
            ted_copy_line();
            continue;
        }
        if (c == 24) {
            ted_cut_line();
            ted_draw(path);
            continue;
        }
        if (c == 22) {
            ted_paste();
            ted_draw(path);
            continue;
        }
        if (c == K_LEFT) {
            if (ted_pos > 0) ted_pos--;
            ted_mark();
            ted_draw(path);
            continue;
        }
        if (c == K_RIGHT) {
            if (ted_pos < ted_n) ted_pos++;
            ted_mark();
            ted_draw(path);
            continue;
        }
        if (c == K_UP) {
            ted_vert(-1);
            ted_draw(path);
            continue;
        }
        if (c == K_DN) {
            ted_vert(1);
            ted_draw(path);
            continue;
        }
        if (c == K_HOME || c == 1) {
            ted_pos = ted_ls(ted_pos);
            ted_mark();
            ted_draw(path);
            continue;
        }
        if (c == K_END || c == 5) {
            ted_pos = ted_le(ted_pos);
            ted_mark();
            ted_draw(path);
            continue;
        }
        if (c == K_PGUP) {
            for (i = 0; i < VROWS - 1; i++) ted_vert(-1);
            ted_draw(path);
            continue;
        }
        if (c == K_PGDN) {
            for (i = 0; i < VROWS - 1; i++) ted_vert(1);
            ted_draw(path);
            continue;
        }
        if (c == '\b' || c == 127) {
            ted_bs();
            ted_draw(path);
            continue;
        }
        if (c == K_DEL || c == 4) {
            ted_delc();
            ted_draw(path);
            continue;
        }
        if (c == '\r' || c == '\n') {
            ted_ins('\n');
            ted_draw(path);
            continue;
        }
        if (c >= 32 && c < 256) {
            ted_ins(c);
            ted_draw(path);
            continue;
        }
    }
    ser_line("ted closed");
    view_draw();
}

/* ── TPL ──
   Variables, variable text, and script lines have no fixed count or length.
   Each shell owns a bump pool. Work stops only when that pool is full.
   Kernel shell  0x09000000  48 MiB
   HomeDesk shell 0x0C000000  48 MiB   (ends at 0x0F000000)
   Task scripts   0x0F000000  4 × 2 MiB (ends at 0x0F800000, before SH_HI)
   MAXC is only a scratch width for short fields (paths, prompts). */
#define MAXC 160
#define MAXLIST 16
#define MAXDEF 12
#define TPL_POOL_BYTES (48UL * 1024UL * 1024UL)
#define TPL_KERN_BASE 0x09000000UL
#define TPL_DESK_BASE 0x0C000000UL
#define TPL_TASK_BASE 0x0F000000UL
#define TPL_TASK_BYTES (2UL * 1024UL * 1024UL)

struct tpl_pool {
    u8 *base;
    u32 cap;
    u32 at;
};
struct tpl_ctx {
    struct tpl_pool pool;
    char **lines;
    int nlines, lines_cap;
    char **vname;
    char **vtext;
    int *vcap;
    int nvars, vars_cap;
};

static struct tpl_ctx ctx_kern, ctx_desk, *ctx;
static struct tpl_pool *line_pool;
static char **lines;
static int nlines, lines_cap;
static char **vname;
static char **vtext;
static int *vcap;
static int nvars, vars_cap;
static int nlists, halted, brk, cont, tasm_rec;
static char listn[MAXLIST][32];
static int lista[MAXLIST], listb[MAXLIST];
static char tasm_buf[4096];
static int tasm_len, tasm_depth;
static char defn[MAXDEF][32];
static char *defb[MAXDEF];
static int ndef;
static int list_rec, list_depth, list_from, direct_rec, tasm_left, last_ok, stop_run;
static int if_open, if_yes, loop_rec, loop_depth, loop_from, loop_while, install_rec;
static int def_rec, def_depth, def_from;
static char def_hold[32];
static char *def_acc;
static int def_acc_len, def_acc_cap;
static char *def_exp;
static int def_exp_n, def_exp_cap;
static int script_busy;
static int pipes_n = 1;
static int time_h12 = 1, time_sec = 1, time_ms = 1;
static int time_date, time_day, time_mon, time_year, time_zone, time_iso;
static int prompt_user, prompt_dir;
static char user_name[32];
static char acct_user[32];
static char acct_pass[32];
const char *os_user(void) { return user_name; }
int os_input(const char *prompt, char *buf, int max) {
    if (!buf || max < 2) return -1;
    return readline(buf, max - 1, 0, prompt ? prompt : "> ");
}
static int ruby_nvol;
static char *loop_cond;
static char list_hold[32];
static char stage[40];
static int sched_rm;
static void task_clear(void);
static int task_spawn(const char *path, const char *arg, int back);
static void task_show(void);
static void task_hault(const char *rest);
static void task_slice_all(void);
static void cmd_recall(const char *rest);
static void cmd_settings(const char *rest);
static void cmd_schedule(const char *rest);
static void cmd_prompt(const char *rest);
static void cmd_theme(const char *rest);
static void cmd_blink(const char *rest);
static void cmd_monitor(const char *rest);
static void cmd_screen(const char *rest);
static void cmd_saver(const char *rest);
static void cmd_calc(const char *rest);
static void cmd_kill(const char *rest);
static void theme_apply(void);
static void theme_load_session(void);
static int theme_set_scheme(const char *name);
static int theme_save(int system_scope);
static int parse_u8_col(const char *s, u8 *out);
static int blink_set_freq_str(const char *s);
static int blink_cmp_zero(void);
static int blink_word_persist(const char *w);
static int blink_rest_has_persist(const char *s);
static void blink_freq_without_persist(char *dst, int cap, const char *s);
static void blink_set_persist_mode(int persist);
static void blink_autoclear(void);
static void cmd_account(const char *rest);
static void cmd_user(const char *rest);
void download_cmd(const char *rest);
static void cmd_download(const char *rest);
static void account_load(void);
static int login(void);
static int def_find(const char *n);
static void def_run(int id, const char *arg);
static void copy_z(char *d, int cap, const char *s);
static void user_path(char *o, int cap, const char *name, const char *leaf);
static int i_am_admin(void);
static int i_am_root(void);
static int need_admin(void);
static int need_cap(const char *action);
static int may_del_path(const char *path);
static int may_see_path(const char *path);
static int need_see(const char *path);
static void list_visible(const char *path);
static int hd_names(const char *view, char names[][40], unsigned char *isdir, int max);
static int is_foreign_personal_theme(const char *path);
static void cmd_cont(const char *rest);
static void two_words(const char *s, char *a, int na, char *b, int nb);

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
static void skipsp(const char **s) {
    while (**s == ' ' || **s == '\t') (*s)++;
}
static int isnum(const char *s) {
    if (*s == '-') s++;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        s += 2;
        if (!*s) return 0;
        while ((*s >= '0' && *s <= '9') || (*s >= 'a' && *s <= 'f') || (*s >= 'A' && *s <= 'F'))
            s++;
        return *s == 0 || *s == ' ';
    }
    if (*s < '0' || *s > '9') return 0;
    while (*s >= '0' && *s <= '9') s++;
    return *s == 0 || *s == ' ';
}
static int atoi_s(const char *s) {
    int v = 0, neg = 0;
    if (*s == '-') {
        neg = 1;
        s++;
    }
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        s += 2;
        while (*s) {
            int d;
            if (*s >= '0' && *s <= '9') d = *s - '0';
            else if (*s >= 'a' && *s <= 'f') d = *s - 'a' + 10;
            else if (*s >= 'A' && *s <= 'F') d = *s - 'A' + 10;
            else break;
            v = (v << 4) + d;
            s++;
        }
        return neg ? -v : v;
    }
    while (*s >= '0' && *s <= '9') {
        v = v * 10 + (*s - '0');
        s++;
    }
    return neg ? -v : v;
}
static void itoa_s(int v, char *o) {
    char b[16];
    int n = 0, neg = 0;
    if (v < 0) {
        neg = 1;
        v = -v;
    }
    if (v == 0) {
        o[0] = '0';
        o[1] = 0;
        return;
    }
    while (v) {
        b[n++] = (char)('0' + (v % 10));
        v /= 10;
    }
    if (neg) *o++ = '-';
    while (n--) *o++ = b[n];
    *o = 0;
}
static void *tpl_alloc_p(struct tpl_pool *p, u32 n) {
    u32 at;
    if (!p || !p->base || !n) return 0;
    at = (p->at + 7u) & ~7u;
    if (at > p->cap || n > p->cap - at) return 0;
    p->at = at + n;
    return p->base + at;
}
static char *tpl_strdup_p(struct tpl_pool *p, const char *s) {
    int n = 0, i;
    char *d;
    if (!s) s = "";
    while (s[n]) n++;
    d = tpl_alloc_p(p, (u32)n + 1);
    if (!d) return 0;
    for (i = 0; i < n; i++) d[i] = s[i];
    d[n] = 0;
    return d;
}
static char *tpl_strndup_p(struct tpl_pool *p, const char *s, int n) {
    int i;
    char *d;
    if (n < 0) n = 0;
    if (!s) s = "";
    d = tpl_alloc_p(p, (u32)n + 1);
    if (!d) return 0;
    for (i = 0; i < n; i++) d[i] = s[i];
    d[n] = 0;
    return d;
}
static int pool_fit(char **slot, int *cap, int need) {
    char *nb;
    int nc, i, n = 0;
    if (need < 2) need = 2;
    if (slot && *slot && cap && *cap >= need) return 1;
    nc = (cap && *cap > 0) ? *cap * 2 : 256;
    while (nc < need) {
        if (nc > 0x40000000) return 0;
        nc *= 2;
    }
    nb = tpl_alloc_p(tpl_pool, (u32)nc);
    if (!nb) return 0;
    if (slot && *slot)
        while ((*slot)[n]) n++;
    for (i = 0; i < n && i + 1 < nc; i++) nb[i] = (*slot)[i];
    nb[i] = 0;
    if (slot) *slot = nb;
    if (cap) *cap = nc;
    return 1;
}
static int rl_fit(char **buf, int *max, int need) {
    if (buf && *buf && max && *max >= need) return 1;
    if (!rl_buf || !buf || *buf != rl_buf) return 0;
    if (!pool_fit(&rl_buf, &rl_cap, need)) return 0;
    *buf = rl_buf;
    if (max) *max = rl_cap;
    ibuf = rl_buf;
    return 1;
}
static void tpl_pool_init(struct tpl_pool *p, u64 base, u64 bytes) {
    p->base = (u8 *)base;
    p->cap = (u32)bytes;
    p->at = 0;
}
static void ctx_flush(void) {
    if (!ctx) return;
    ctx->lines = lines;
    ctx->nlines = nlines;
    ctx->lines_cap = lines_cap;
    ctx->vname = vname;
    ctx->vtext = vtext;
    ctx->vcap = vcap;
    ctx->nvars = nvars;
    ctx->vars_cap = vars_cap;
}
static void ctx_bind(struct tpl_ctx *n) {
    ctx_flush();
    ctx = n;
    if (!n) return;
    lines = n->lines;
    nlines = n->nlines;
    lines_cap = n->lines_cap;
    vname = n->vname;
    vtext = n->vtext;
    vcap = n->vcap;
    nvars = n->nvars;
    vars_cap = n->vars_cap;
    tpl_pool = &n->pool;
    line_pool = tpl_pool;
}
static void tpl_init(void) {
    tpl_pool_init(&ctx_kern.pool, TPL_KERN_BASE, TPL_POOL_BYTES);
    tpl_pool_init(&ctx_desk.pool, TPL_DESK_BASE, TPL_POOL_BYTES);
    ctx = 0;
    lines = 0;
    nlines = 0;
    lines_cap = 0;
    vname = 0;
    vtext = 0;
    vcap = 0;
    nvars = 0;
    vars_cap = 0;
    ctx_bind(&ctx_kern);
}
static void tpl_text_reset(void) {
    nvars = 0;
    nlines = 0;
    lines = 0;
    lines_cap = 0;
    vname = 0;
    vtext = 0;
    vcap = 0;
    vars_cap = 0;
    def_acc = 0;
    def_acc_len = 0;
    def_acc_cap = 0;
    def_exp = 0;
    def_exp_n = 0;
    def_exp_cap = 0;
    if (tpl_pool) tpl_pool->at = 0;
    ctx_flush();
}
static int vfind_span(const char *n, int nlen) {
    int i, k;
    if (!n || nlen <= 0) return -1;
    for (i = 0; i < nvars; i++) {
        if (!vname[i]) continue;
        k = 0;
        while (k < nlen && vname[i][k] && vname[i][k] == n[k]) k++;
        if (k == nlen && !vname[i][k]) return i;
    }
    return -1;
}
static int vars_ensure(int need) {
    char **nn, **nt;
    int *nc;
    int i, cap;
    if (need <= vars_cap && vname && vtext && vcap) return 1;
    cap = vars_cap ? vars_cap * 2 : 16;
    while (cap < need) {
        if (cap > 100000000) return 0;
        cap *= 2;
    }
    nn = tpl_alloc_p(tpl_pool, (u32)cap * (u32)sizeof(char *));
    nt = tpl_alloc_p(tpl_pool, (u32)cap * (u32)sizeof(char *));
    nc = tpl_alloc_p(tpl_pool, (u32)cap * (u32)sizeof(int));
    if (!nn || !nt || !nc) return 0;
    for (i = 0; i < nvars; i++) {
        nn[i] = vname[i];
        nt[i] = vtext[i];
        nc[i] = vcap[i];
    }
    for (; i < cap; i++) {
        nn[i] = 0;
        nt[i] = 0;
        nc[i] = 0;
    }
    vname = nn;
    vtext = nt;
    vcap = nc;
    vars_cap = cap;
    return 1;
}
static int vfind(const char *n, int make) {
    int i, nlen = 0;
    char *nm, *tx;
    if (!n || !n[0]) return -1;
    while (n[nlen]) nlen++;
    i = vfind_span(n, nlen);
    if (i >= 0) return i;
    if (!make) return -1;
    if (!vars_ensure(nvars + 1)) return -1;
    nm = tpl_strdup_p(tpl_pool, n);
    tx = tpl_alloc_p(tpl_pool, 16);
    if (!nm || !tx) return -1;
    tx[0] = '0';
    tx[1] = 0;
    vname[nvars] = nm;
    vtext[nvars] = tx;
    vcap[nvars] = 16;
    return nvars++;
}
const char *os_var(const char *name) {
    int id;
    if (!name || !name[0] || !vtext) return "";
    id = vfind(name, 0);
    if (id < 0 || !vtext[id]) return "";
    return vtext[id];
}
static int vfit(int id, int need) {
    char *d;
    int cap, i, n = 0;
    if (id < 0 || id >= nvars) return 0;
    if (need < 2) need = 2;
    if (vtext[id] && vcap[id] >= need) return 1;
    cap = vcap[id] >= 16 ? vcap[id] : 16;
    while (cap < need) {
        if (cap > 0x40000000) return 0;
        cap *= 2;
    }
    d = tpl_alloc_p(tpl_pool, (u32)cap);
    if (!d) return 0;
    if (vtext[id])
        while (vtext[id][n]) n++;
    for (i = 0; i < n && i + 1 < cap; i++) d[i] = vtext[id][i];
    d[i] = 0;
    vtext[id] = d;
    vcap[id] = cap;
    return 1;
}
static void set_text(const char *name, const char *text) {
    int id, n = 0, i;
    if (!text) text = "";
    while (text[n]) n++;
    id = vfind(name, 1);
    if (id < 0 || !vfit(id, n + 1)) {
        last_ok = 0;
        eko("memory full");
        return;
    }
    for (i = 0; i < n; i++) vtext[id][i] = text[i];
    vtext[id][n] = 0;
}
void os_set_var(const char *name, const char *text) { set_text(name, text); }
static int lines_ensure(int need) {
    char **nl;
    int i, cap;
    if (need <= lines_cap && lines) return 1;
    cap = lines_cap ? lines_cap * 2 : 32;
    while (cap < need) {
        if (cap > 100000000) return 0;
        cap *= 2;
    }
    nl = tpl_alloc_p(line_pool ? line_pool : tpl_pool, (u32)cap * (u32)sizeof(char *));
    if (!nl) return 0;
    for (i = 0; i < nlines; i++) nl[i] = lines[i];
    for (; i < cap; i++) nl[i] = 0;
    lines = nl;
    lines_cap = cap;
    return 1;
}
static int line_add(char *s) {
    if (!lines_ensure(nlines + 1)) return 0;
    lines[nlines++] = s ? s : (char *)"";
    return 1;
}
static int line_push_copy(const char *s) {
    char *d = tpl_strdup_p(line_pool ? line_pool : tpl_pool, s ? s : "");
    if (!d) return 0;
    return line_add(d);
}
static int adopt_text(char *text, u32 n) {
    u32 i = 0;
    lines = 0;
    lines_cap = 0;
    nlines = 0;
    if (!text) return 1;
    while (i < n) {
        u32 start = i, end;
        char br = 0;
        while (i < n && text[i] != '\n' && text[i] != '\r') i++;
        end = i;
        while (end > start && text[end - 1] == ' ') end--;
        if (i < n) br = text[i];
        text[end] = 0;
        if (!line_add(text + start)) return 0;
        if (br == '\r') {
            i++;
            if (i < n && text[i] == '\n') i++;
        } else if (br == '\n') i++;
    }
    return 1;
}
static int def_acc_fit(int need) {
    char *nb;
    int nc, i;
    if (need < 2) need = 2;
    if (def_acc && def_acc_cap >= need) return 1;
    nc = def_acc_cap ? def_acc_cap * 2 : 256;
    while (nc < need) {
        if (nc > 0x40000000) return 0;
        nc *= 2;
    }
    nb = tpl_alloc_p(tpl_pool, (u32)nc);
    if (!nb) return 0;
    for (i = 0; i < def_acc_len; i++) nb[i] = def_acc[i];
    nb[def_acc_len] = 0;
    def_acc = nb;
    def_acc_cap = nc;
    return 1;
}
static void tpl_ctx_clone(struct tpl_ctx *d, struct tpl_ctx *s) {
    int i, k, n;
    char *p;
    const char *t;
    if (!d || !s) return;
    if (s == ctx) ctx_flush();
    d->pool.at = 0;
    d->lines = 0;
    d->nlines = 0;
    d->lines_cap = 0;
    d->vname = 0;
    d->vtext = 0;
    d->vcap = 0;
    d->nvars = 0;
    d->vars_cap = 0;
    if (s->nvars > 0) {
        d->vname = tpl_alloc_p(&d->pool, (u32)s->nvars * (u32)sizeof(char *));
        d->vtext = tpl_alloc_p(&d->pool, (u32)s->nvars * (u32)sizeof(char *));
        d->vcap = tpl_alloc_p(&d->pool, (u32)s->nvars * (u32)sizeof(int));
        if (!d->vname || !d->vtext || !d->vcap) {
            d->pool.at = 0;
            d->vname = 0;
            d->vtext = 0;
            d->vcap = 0;
            eko("memory full");
            return;
        }
        for (i = 0; i < s->nvars; i++) {
            n = s->vcap && s->vcap[i] > 1 ? s->vcap[i] : 16;
            d->vname[i] = tpl_strdup_p(&d->pool, s->vname && s->vname[i] ? s->vname[i] : "");
            p = tpl_alloc_p(&d->pool, (u32)n);
            if (!d->vname[i] || !p) {
                eko("memory full");
                return;
            }
            t = s->vtext && s->vtext[i] ? s->vtext[i] : "";
            k = 0;
            while (t[k] && k + 1 < n) {
                p[k] = t[k];
                k++;
            }
            p[k] = 0;
            d->vtext[i] = p;
            d->vcap[i] = n;
        }
        d->nvars = s->nvars;
        d->vars_cap = s->nvars;
    }
    if (s->nlines > 0 && s->lines) {
        d->lines = tpl_alloc_p(&d->pool, (u32)s->nlines * (u32)sizeof(char *));
        if (!d->lines) {
            eko("memory full");
            return;
        }
        for (i = 0; i < s->nlines; i++) {
            d->lines[i] = tpl_strdup_p(&d->pool, s->lines[i] ? s->lines[i] : "");
            if (!d->lines[i]) {
                eko("memory full");
                return;
            }
        }
        d->nlines = s->nlines;
        d->lines_cap = s->nlines;
    }
}
static int good_id(const char *s) {
    int i;
    if (!s || !s[0]) return 0;
    if (!((s[0] >= 'A' && s[0] <= 'Z') || (s[0] >= 'a' && s[0] <= 'z') || s[0] == '_'))
        return 0;
    for (i = 1; s[i]; i++) {
        char c = s[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_'))
            return 0;
    }
    return 1;
}
static int cut_kw(const char *s, const char *w, char *left, char *right);
static int word_is(const char *s, const char *w) {
    skipsp(&s);
    while (*w) {
        if (*s++ != *w++) return 0;
    }
    return *s == 0 || *s == ' ';
}
static int eval_val(const char *s) {
    char tok[64];
    int i = 0, id;
    skipsp(&s);
    while (*s && *s != ' ' && i < 63) tok[i++] = *s++;
    tok[i] = 0;
    if (tok[0] == '$') {
        int j = 0;
        while (tok[j + 1]) {
            tok[j] = tok[j + 1];
            j++;
        }
        tok[j] = 0;
    }
    if (isnum(tok)) return atoi_s(tok);
    id = vfind(tok, 0);
    if (id < 0) return 0;
    return atoi_s(vtext[id]);
}
static const char *mp;
static void mp_skip(void) {
    while (*mp == ' ') mp++;
}
static int mp_cmp(void);
/* Assemble-time constants (equ) — resolved in expressions before emit. */
static char equ_nm[32][16];
static int equ_val[32];
static int equ_n;
static int equ_get(const char *name, int *found) {
    int i;
    if (found) *found = 0;
    if (!name || !name[0]) return 0;
    for (i = 0; i < equ_n; i++) {
        if (streq(equ_nm[i], name)) {
            if (found) *found = 1;
            return equ_val[i];
        }
    }
    return 0;
}
static void equ_set(const char *name, int v) {
    int i, k = 0;
    if (!name || !name[0]) return;
    for (i = 0; i < equ_n; i++) {
        if (streq(equ_nm[i], name)) {
            equ_val[i] = v;
            return;
        }
    }
    if (equ_n >= 32) return;
    while (name[k] && k < 15) {
        equ_nm[equ_n][k] = name[k];
        k++;
    }
    equ_nm[equ_n][k] = 0;
    equ_val[equ_n] = v;
    equ_n++;
}
static int mp_pow(int a, int b) {
    int r = 1, k;
    if (b < 0) return 0;
    if (b > 16) b = 16;
    for (k = 0; k < b; k++) r *= a;
    return r;
}
static int mp_factor(void) {
    int neg = 0, v = 0, i = 0;
    char tok[64];
    mp_skip();
    if (*mp == '-' && (mp[1] == '(' || mp[1] == '$' ||
                       (mp[1] >= '0' && mp[1] <= '9') ||
                       (mp[1] >= 'A' && mp[1] <= 'Z') ||
                       (mp[1] >= 'a' && mp[1] <= 'z') || mp[1] == '_')) {
        neg = 1;
        mp++;
        mp_skip();
    }
    if (*mp == '(') {
        mp++;
        v = mp_cmp();
        mp_skip();
        if (*mp == ')') mp++;
        return neg ? -v : v;
    }
    if (*mp == '$') mp++;
    while (*mp && *mp != ' ' && *mp != '+' && *mp != '-' && *mp != '*' && *mp != '/' &&
           *mp != '%' && *mp != '^' && *mp != '(' && *mp != ')' && *mp != '=' &&
           *mp != '!' && *mp != '<' && *mp != '>' && i < 63)
        tok[i++] = *mp++;
    tok[i] = 0;
    if (isnum(tok)) v = atoi_s(tok);
    else {
        int found = 0, ev, id;
        ev = equ_get(tok, &found);
        if (found) v = ev;
        else {
            id = vfind(tok, 0);
            v = id < 0 ? 0 : atoi_s(vtext[id]);
        }
    }
    return neg ? -v : v;
}
static int mp_term(void) {
    int v = mp_factor();
    for (;;) {
        int r;
        mp_skip();
        if (mp[0] == '*' && mp[1] == '*') {
            mp += 2;
            r = mp_factor();
            v = mp_pow(v, r);
        } else if (*mp == '*') {
            mp++;
            v *= mp_factor();
        } else if (*mp == '/') {
            mp++;
            r = mp_factor();
            v = r ? v / r : 0;
        } else if (*mp == '%') {
            mp++;
            r = mp_factor();
            v = r ? v % r : 0;
        } else break;
    }
    return v;
}
static int mp_add(void) {
    int v = mp_term();
    for (;;) {
        mp_skip();
        if (*mp == '+') {
            mp++;
            v += mp_term();
        } else if (*mp == '-') {
            mp++;
            v -= mp_term();
        } else break;
    }
    return v;
}
static int mp_xor(void) {
    int v = mp_add();
    mp_skip();
    if (*mp == '^') {
        mp++;
        v ^= mp_add();
    }
    return v;
}
static int mp_cmp(void) {
    int v = mp_xor();
    mp_skip();
    if (mp[0] == '=' && mp[1] == '=') {
        mp += 2;
        return v == mp_xor();
    }
    if (mp[0] == '!' && mp[1] == '=') {
        mp += 2;
        return v != mp_xor();
    }
    if (mp[0] == '<' && mp[1] == '=') {
        mp += 2;
        return v <= mp_xor();
    }
    if (mp[0] == '>' && mp[1] == '=') {
        mp += 2;
        return v >= mp_xor();
    }
    if (*mp == '<') {
        mp++;
        return v < mp_xor();
    }
    if (*mp == '>') {
        mp++;
        return v > mp_xor();
    }
    return v;
}
static int eval_expr(const char *s) {
    mp = s ? s : "";
    return mp_cmp();
}
/* Split on and/or without copying. The space before the word is zeroed for
   the recursive call, then restored, so a line can be any length. */
static int split_at(char *s, const char *w, char **hole, char **right) {
    int wn = 0, depth = 0, q = 0;
    char *p, *org = s;
    if (!s) return 0;
    while (w[wn]) wn++;
    for (p = s; *p; p++) {
        if (q) {
            if (*p == q) q = 0;
            continue;
        }
        if (*p == '"' || *p == '\'') {
            q = *p;
            continue;
        }
        if (*p == '(') {
            depth++;
            continue;
        }
        if (*p == ')') {
            if (depth) depth--;
            continue;
        }
        if (depth) continue;
        if ((p == org || p[-1] == ' ') && startswith(p, w)) {
            char nch = p[wn];
            if (nch == 0 || nch == ' ') {
                char *e = p;
                char *r;
                while (e > org && e[-1] == ' ') e--;
                if (e <= org) return 0;
                r = p + wn;
                while (*r == ' ') r++;
                *hole = e;
                *right = r;
                return 1;
            }
        }
    }
    return 0;
}
static int cut_span(const char *s, const char *w, const char **left, int *ln, const char **right) {
    int wn = 0;
    const char *p, *org;
    if (!s) return 0;
    org = s;
    while (w[wn]) wn++;
    for (p = s; *p; p++) {
        if ((p == org || p[-1] == ' ') && startswith(p, w)) {
            char nch = p[wn];
            if (nch == 0 || nch == ' ') {
                const char *e = p;
                while (e > org && e[-1] == ' ') e--;
                *left = org;
                *ln = (int)(e - org);
                p += wn;
                while (*p == ' ') p++;
                *right = p;
                return 1;
            }
        }
    }
    return 0;
}
static int span_eq(const char *a, int na, const char *b, int nb) {
    int i;
    if (na != nb) return 0;
    for (i = 0; i < na; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}
static int span_cmp(const char *a, int na, const char *b, int nb) {
    int n = na < nb ? na : nb, i;
    for (i = 0; i < n; i++)
        if (a[i] != b[i]) return (unsigned char)a[i] - (unsigned char)b[i];
    return na - nb;
}
static void side_span(const char *s, int n, const char **o, int *on) {
    int i = 0, id;
    while (i < n && s[i] == ' ') i++;
    s += i;
    n -= i;
    if (n && s[0] == '$') {
        s++;
        n--;
    }
    if (n && (s[0] == '"' || s[0] == '\'')) {
        char q = s[0];
        int k = 1;
        while (k < n && s[k] != q) k++;
        *o = s + 1;
        *on = k - 1;
        return;
    }
    i = 0;
    while (i < n && s[i] != ' ') i++;
    id = vfind_span(s, i);
    if (id >= 0 && vtext[id]) {
        int k = 0;
        *o = vtext[id];
        while (vtext[id][k]) k++;
        *on = k;
        return;
    }
    *o = s;
    *on = i;
}
static int span_isnum(const char *s, int n) {
    char b[64];
    int i;
    if (n <= 0 || n >= 63) return 0;
    for (i = 0; i < n; i++) b[i] = s[i];
    b[n] = 0;
    return isnum(b);
}
static int span_atoi(const char *s, int n) {
    char b[64];
    int i;
    if (n > 63) n = 63;
    if (n < 0) n = 0;
    for (i = 0; i < n; i++) b[i] = s[i];
    b[n] = 0;
    return atoi_s(b);
}
static int cond_atom(const char *s);
static int cond_and(const char *s);
static int cond_true(const char *s);
static int cond_not(const char *s) {
    int i, n, last, depth;
    skipsp(&s);
    if (!s) return 0;
    if (word_is(s, "not")) {
        const char *p = s;
        skipsp(&p);
        while (*p && *p != ' ') p++;
        skipsp(&p);
        return !cond_not(p);
    }
    if (*s == '(') {
        depth = 0;
        last = -1;
        for (i = 0; s[i]; i++) {
            if (s[i] == '(') depth++;
            else if (s[i] == ')') {
                depth--;
                if (depth == 0) last = i;
            }
        }
        n = 0;
        while (s[n]) n++;
        while (n > 0 && s[n - 1] == ' ') n--;
        if (last == n - 1 && last > 0) {
            char *m = (char *)s;
            char save = m[last];
            int r;
            m[last] = 0;
            r = cond_true(m + 1);
            m[last] = save;
            return r;
        }
    }
    return cond_atom(s);
}
static int cond_and(const char *s) {
    char *hole, *right, save;
    int ok;
    if (!s || !split_at((char *)s, "and", &hole, &right)) return cond_not(s);
    if (!right[0]) return 0;
    save = *hole;
    *hole = 0;
    if (!s[0] || !cond_not(s)) {
        *hole = save;
        return 0;
    }
    ok = cond_and(right);
    *hole = save;
    return ok;
}
static int cond_true(const char *s) {
    char *hole, *right, save;
    int ok;
    if (!s || !split_at((char *)s, "or", &hole, &right)) return cond_and(s);
    if (!right[0]) return 0;
    save = *hole;
    *hole = 0;
    if (!s[0]) {
        *hole = save;
        return 0;
    }
    if (cond_and(s)) {
        *hole = save;
        return 1;
    }
    ok = cond_true(right);
    *hole = save;
    return ok;
}
static int cond_atom(const char *s) {
    static const char *ops[] = {
        "-ge", "-le", "-gt", "-lt", "-eq", "-ne", "==", "!=", "<=", ">=", "<", ">", 0
    };
    const char *left, *right, *ls, *rs;
    int i, ln, rn, lsn, rsn, a, b, lq, rq, numeric;
    skipsp(&s);
    if (!s || !s[0]) return 0;
    for (i = 0; ops[i]; i++) {
        int k;
        if (!cut_span(s, ops[i], &left, &ln, &right)) continue;
        rn = 0;
        while (right[rn]) rn++;
        lq = 0;
        rq = 0;
        for (k = 0; k < ln && left[k] == ' '; k++) ;
        if (k < ln && (left[k] == '"' || left[k] == '\'' || left[k] == '$')) lq = 1;
        for (k = 0; k < rn && right[k] == ' '; k++) ;
        if (k < rn && (right[k] == '"' || right[k] == '\'' || right[k] == '$')) rq = 1;
        side_span(left, ln, &ls, &lsn);
        side_span(right, rn, &rs, &rsn);
        numeric = !lq && !rq && span_isnum(ls, lsn) && span_isnum(rs, rsn);
        if (!numeric) {
            int cmp = span_cmp(ls, lsn, rs, rsn);
            int same = cmp == 0;
            if (streq(ops[i], "==") || streq(ops[i], "-eq")) return same;
            if (streq(ops[i], "!=") || streq(ops[i], "-ne")) return !same;
            if (streq(ops[i], "<") || streq(ops[i], "-lt")) return cmp < 0;
            if (streq(ops[i], ">") || streq(ops[i], "-gt")) return cmp > 0;
            if (streq(ops[i], "<=") || streq(ops[i], "-le")) return cmp <= 0;
            if (streq(ops[i], ">=") || streq(ops[i], "-ge")) return cmp >= 0;
            return 0;
        }
        a = span_atoi(ls, lsn);
        b = span_atoi(rs, rsn);
        if (streq(ops[i], "==") || streq(ops[i], "-eq")) return a == b;
        if (streq(ops[i], "!=") || streq(ops[i], "-ne")) return a != b;
        if (streq(ops[i], "<") || streq(ops[i], "-lt")) return a < b;
        if (streq(ops[i], ">") || streq(ops[i], "-gt")) return a > b;
        if (streq(ops[i], "<=") || streq(ops[i], "-le")) return a <= b;
        if (streq(ops[i], ">=") || streq(ops[i], "-ge")) return a >= b;
        return 0;
    }
    return eval_expr(s) != 0;
}

static int parse_fix(const char *s) {
    int neg = 0, w = 0, f = 0, fd = 0;
    skipsp(&s);
    if (*s == '-') {
        neg = 1;
        s++;
    }
    if (*s < '0' || *s > '9') return eval_val(s) * 1000;
    while (*s >= '0' && *s <= '9') {
        w = w * 10 + (*s - '0');
        s++;
    }
    if (*s == '.') {
        s++;
        while (*s >= '0' && *s <= '9' && fd < 3) {
            f = f * 10 + (*s - '0');
            fd++;
            s++;
        }
    }
    while (fd < 3) {
        f *= 10;
        fd++;
    }
    w = w * 1000 + f;
    return neg ? -w : w;
}
static void print_fix(int v) {
    char b[16];
    int f;
    if (v < 0) {
        putc('-');
        v = -v;
    }
    itoa_s(v / 1000, b);
    prints(b);
    f = v % 1000;
    if (f) {
        putc('.');
        putc((char)('0' + f / 100));
        f %= 100;
        if (f) {
            putc((char)('0' + f / 10));
            if (f % 10) putc((char)('0' + (f % 10)));
        }
    }
    putc('\n');
}
static void cmd_fmath(const char *s) {
    /* Arbitrary-precision decimal engine (boot/fmath.c). No time limit. */
    if (fmath_cmd(s)) last_ok = 0;
}
static int cmos_read(int reg) {
    outb(0x70, (unsigned char)reg);
    return inb(0x71);
}
static int bcd_u(int v) { return (v & 15) + ((v >> 4) & 15) * 10; }
static void put2(char *o, int *n, int cap, int v) {
    if (*n + 2 >= cap) return;
    o[(*n)++] = (char)('0' + (v / 10) % 10);
    o[(*n)++] = (char)('0' + v % 10);
}
static void puti(char *o, int *n, int cap, int v) {
    char b[16];
    int k = 0;
    itoa_s(v, b);
    while (b[k] && *n + 1 < cap) o[(*n)++] = b[k++];
}
static void puts_c(char *o, int *n, int cap, const char *s) {
    while (*s && *n + 1 < cap) o[(*n)++] = *s++;
}
static void cmos_now(int *sec, int *min, int *hour, int *day, int *mon, int *year, int *wday) {
    int mode, s, mi, h, d, mo, y, wd, guard = 0;
    do {
        mode = cmos_read(0x0a);
        guard++;
    } while ((mode & 0x80) && guard < 1000);
    mode = cmos_read(0x0b);
    s = cmos_read(0);
    mi = cmos_read(2);
    h = cmos_read(4);
    wd = cmos_read(6);
    d = cmos_read(7);
    mo = cmos_read(8);
    y = cmos_read(9);
    if (!(mode & 4)) {
        s = bcd_u(s);
        mi = bcd_u(mi);
        d = bcd_u(d);
        mo = bcd_u(mo);
        y = bcd_u(y);
        wd = bcd_u(wd);
        if (!(mode & 2)) {
            int pm = h & 0x80;
            h = bcd_u(h & 0x7f);
            if (pm && h < 12) h += 12;
            if (!pm && h == 12) h = 0;
        } else h = bcd_u(h & 0x7f);
    } else if (!(mode & 2)) {
        int pm = h & 0x80;
        h &= 0x7f;
        if (pm && h < 12) h += 12;
        if (!pm && h == 12) h = 0;
    }
    if (y < 100) y += 2000;
    if (mo < 1) mo = 1;
    if (mo > 12) mo = 12;
    if (d < 1) d = 1;
    if (wd < 1 || wd > 7) wd = 1;
    *sec = s % 60;
    *min = mi % 60;
    *hour = h % 24;
    *day = d;
    *mon = mo;
    *year = y;
    *wday = wd;
}
static const char *time_wday(int wd) {
    static const char *nm[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
    };
    if (wd < 1 || wd > 7) wd = 1;
    return nm[wd - 1];
}
static const char *month_name(int mo) {
    static const char *nm[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    if (mo < 1 || mo > 12) mo = 1;
    return nm[mo - 1];
}
static int time_apply(const char *w) {
    if (streq(w, "12") || streq(w, "h12") || streq(w, "hour12")) {
        time_h12 = 1;
        return 1;
    }
    if (streq(w, "24") || streq(w, "h24") || streq(w, "hour24")) {
        time_h12 = 0;
        return 1;
    }
    if (streq(w, "sec") || streq(w, "secs") || streq(w, "second") || streq(w, "seconds")) {
        time_sec = 1;
        return 1;
    }
    if (streq(w, "nosec") || streq(w, "nosecs") || streq(w, "nosecond") || streq(w, "noseconds")) {
        time_sec = 0;
        return 1;
    }
    if (streq(w, "ms") || streq(w, "msec") || streq(w, "millis")) {
        time_ms = 1;
        return 1;
    }
    if (streq(w, "noms") || streq(w, "nomsec") || streq(w, "nomillis")) {
        time_ms = 0;
        return 1;
    }
    if (streq(w, "date")) {
        time_date = 1;
        time_iso = 0;
        return 1;
    }
    if (streq(w, "nodate")) {
        time_date = 0;
        time_iso = 0;
        return 1;
    }
    if (streq(w, "iso")) {
        time_date = 1;
        time_iso = 1;
        return 1;
    }
    if (streq(w, "noiso")) {
        time_iso = 0;
        return 1;
    }
    if (streq(w, "day") || streq(w, "weekday")) {
        time_day = 1;
        return 1;
    }
    if (streq(w, "noday") || streq(w, "noweekday")) {
        time_day = 0;
        return 1;
    }
    if (streq(w, "month")) {
        time_mon = 1;
        return 1;
    }
    if (streq(w, "nomonth")) {
        time_mon = 0;
        return 1;
    }
    if (streq(w, "year")) {
        time_year = 1;
        return 1;
    }
    if (streq(w, "noyear")) {
        time_year = 0;
        return 1;
    }
    if (streq(w, "zone") || streq(w, "tz") || streq(w, "offset")) {
        time_zone = 1;
        return 1;
    }
    if (streq(w, "nozone") || streq(w, "notz") || streq(w, "nooffset")) {
        time_zone = 0;
        return 1;
    }
    if (streq(w, "short")) {
        time_sec = 0;
        time_ms = 0;
        time_date = 0;
        time_day = 0;
        time_mon = 0;
        time_year = 0;
        time_zone = 0;
        time_iso = 0;
        return 1;
    }
    if (streq(w, "clock")) {
        time_sec = 1;
        time_ms = 1;
        time_date = 0;
        time_day = 0;
        time_mon = 0;
        time_year = 0;
        time_zone = 0;
        time_iso = 0;
        return 1;
    }
    if (streq(w, "long")) {
        time_sec = 1;
        time_ms = 1;
        time_date = 1;
        time_iso = 0;
        time_day = 1;
        time_mon = 0;
        time_year = 0;
        time_zone = 1;
        return 1;
    }
    if (streq(w, "full")) {
        time_sec = 1;
        time_ms = 1;
        time_date = 1;
        time_iso = 1;
        time_day = 1;
        time_mon = 1;
        time_year = 1;
        time_zone = 1;
        return 1;
    }
    return 0;
}
static void time_face(char *o, int cap) {
    int n = 0;
    puts_c(o, &n, cap, time_h12 ? "12" : "24");
    puts_c(o, &n, cap, time_sec ? " sec" : " nosec");
    puts_c(o, &n, cap, time_ms ? " ms" : " noms");
    if (time_date && time_iso) puts_c(o, &n, cap, " iso");
    else if (time_date) puts_c(o, &n, cap, " date");
    if (time_day) puts_c(o, &n, cap, " day");
    if (time_mon) puts_c(o, &n, cap, " month");
    if (time_year) puts_c(o, &n, cap, " year");
    if (time_zone) puts_c(o, &n, cap, " zone");
    o[n] = 0;
}
static void time_clock(char *o, int cap) {
    int sec, mi, hour, day, mon, year, wd, n = 0, hh, ap_pm;
    cmos_now(&sec, &mi, &hour, &day, &mon, &year, &wd);
    if (time_day) puts_c(o, &n, cap, time_wday(wd));
    if (time_date && !time_iso) {
        if (n) o[n++] = ' ';
        puts_c(o, &n, cap, month_name(mon));
        if (n + 1 < cap) o[n++] = ' ';
        puti(o, &n, cap, day);
        if (n + 1 < cap) o[n++] = ' ';
        puti(o, &n, cap, year);
    } else {
        if (time_mon) {
            if (n) o[n++] = ' ';
            puts_c(o, &n, cap, month_name(mon));
        }
        if (time_year && !time_date) {
            if (n) o[n++] = ' ';
            puti(o, &n, cap, year);
        }
        if (time_date && time_iso) {
            if (n) o[n++] = ' ';
            puti(o, &n, cap, year);
            if (n + 1 < cap) o[n++] = '-';
            put2(o, &n, cap, mon);
            if (n + 1 < cap) o[n++] = '-';
            put2(o, &n, cap, day);
        }
    }
    if (n && n + 1 < cap) o[n++] = ' ';
    ap_pm = hour >= 12;
    hh = hour;
    if (time_h12) {
        hh = hour % 12;
        if (hh == 0) hh = 12;
    }
    put2(o, &n, cap, hh);
    if (n + 1 < cap) o[n++] = ':';
    put2(o, &n, cap, mi);
    if (time_sec) {
        if (n + 1 < cap) o[n++] = ':';
        put2(o, &n, cap, sec);
    }
    if (time_ms) puts_c(o, &n, cap, ".000");
    if (time_h12) puts_c(o, &n, cap, ap_pm ? " PM" : " AM");
    if (time_zone) puts_c(o, &n, cap, " +0000");
    o[n] = 0;
}
static void cmos_write(int reg, int v) {
    outb(0x70, (unsigned char)reg);
    outb(0x71, (unsigned char)v);
}
static int to_bcd(int v) { return ((v / 10) << 4) | (v % 10); }
static int grab_num(const char **s, int digs) {
    int v = 0, n = 0;
    while (**s >= '0' && **s <= '9' && n < digs) {
        v = v * 10 + (**s - '0');
        (*s)++;
        n++;
    }
    return n ? v : -1;
}
static int weekday_of(int y, int m, int d) {
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    int w;
    if (m < 3) y--;
    w = (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
    if (w < 0) w += 7;
    return w + 1;
}
static int time_set(const char *rest) {
    int y = -1, mo = -1, d = -1, h = -1, mi = -1, s = -1;
    int cy, cm, cd, ch, cmi, cs, cwd, mode, pm = 0, saw = 0;
    const char *p = rest ? rest : "";
    char w[16];
    skipsp(&p);
    cmos_now(&cs, &cmi, &ch, &cd, &cm, &cy, &cwd);
    while (*p) {
        int k = 0;
        const char *q;
        while (*p == ' ') p++;
        if (!*p) break;
        q = p;
        while (*p && *p != ' ' && k < 15) {
            w[k++] = *p++;
        }
        w[k] = 0;
        if (streq(w, "PM") || streq(w, "pm")) {
            pm = 1;
            continue;
        }
        if (streq(w, "AM") || streq(w, "am")) {
            pm = -1;
            continue;
        }
        if (w[4] == '-' && w[7] == '-') {
            const char *t = w;
            y = grab_num(&t, 4);
            if (*t != '-') continue;
            t++;
            mo = grab_num(&t, 2);
            if (*t != '-') continue;
            t++;
            d = grab_num(&t, 2);
            saw = 1;
            continue;
        }
        if (w[2] == ':' || (w[1] == ':' )) {
            const char *t = w;
            h = grab_num(&t, 2);
            if (*t != ':') continue;
            t++;
            mi = grab_num(&t, 2);
            s = 0;
            if (*t == ':') {
                t++;
                s = grab_num(&t, 2);
            }
            saw = 1;
            (void)q;
        }
    }
    if (!saw || (y >= 0 && (y < 2000 || y > 2099 || mo < 1 || mo > 12 || d < 1 || d > 31))) {
        last_ok = 0;
        eko("time set YYYY-MM-DD HH:MM:SS");
        return 0;
    }
    if (h >= 0 && (h > 23 || mi < 0 || mi > 59 || s < 0 || s > 59)) {
        last_ok = 0;
        eko("time set YYYY-MM-DD HH:MM:SS");
        return 0;
    }
    if (y < 0) {
        y = cy;
        mo = cm;
        d = cd;
    }
    if (h < 0) {
        h = ch;
        mi = cmi;
        s = cs;
    } else if (pm == 1 && h < 12) h += 12;
    else if (pm < 0 && h == 12) h = 0;
    mode = cmos_read(0x0b);
    cmos_write(0x0b, mode | 0x80);
    {
        int hh = h, wb = weekday_of(y, mo, d);
        int ys = y % 100;
        if (!(mode & 2)) {
            int bit = 0;
            if (hh >= 12) bit = 0x80;
            hh = hh % 12;
            if (hh == 0) hh = 12;
            hh |= bit;
        }
        if (!(mode & 4)) {
            cmos_write(0, to_bcd(s));
            cmos_write(2, to_bcd(mi));
            cmos_write(4, to_bcd(hh));
            cmos_write(6, to_bcd(wb));
            cmos_write(7, to_bcd(d));
            cmos_write(8, to_bcd(mo));
            cmos_write(9, to_bcd(ys));
        } else {
            cmos_write(0, s);
            cmos_write(2, mi);
            cmos_write(4, hh);
            cmos_write(6, wb);
            cmos_write(7, d);
            cmos_write(8, mo);
            cmos_write(9, ys);
        }
    }
    cmos_write(0x0b, mode & ~0x80);
    return 1;
}
static void cmd_time(const char *rest) {
    int oh = time_h12, os = time_sec, om = time_ms, od = time_date;
    int oy = time_day, on = time_mon, ory = time_year, oz = time_zone, oi = time_iso;
    char word[24], face[80], clock[96];
    const char *p = rest ? rest : "";
    int any = 0;
    skipsp(&p);
    if (word_is(p, "set") || word_is(p, "input")) {
        while (*p && *p != ' ') p++;
        skipsp(&p);
        if (!time_set(p)) return;
        time_clock(clock, 96);
        eko(clock);
        return;
    }
    if (word_is(p, "run") || word_is(p, "speed") || word_is(p, "bench")) {
        while (*p && *p != ' ') p++;
        skipsp(&p);
        cmd_speed(p);
        return;
    }
    if (!*p) {
        time_face(face, 80);
        eko(face);
        time_clock(clock, 96);
        eko(clock);
        return;
    }
    while (*p) {
        int k = 0;
        while (*p && *p != ' ' && k < 23) word[k++] = *p++;
        word[k] = 0;
        while (*p == ' ') p++;
        if (!word[0]) break;
        any = 1;
        if (!time_apply(word)) {
            time_h12 = oh;
            time_sec = os;
            time_ms = om;
            time_date = od;
            time_day = oy;
            time_mon = on;
            time_year = ory;
            time_zone = oz;
            time_iso = oi;
            last_ok = 0;
            eko("time 12 24 sec nosec ms noms date nodate iso day noday month nomonth year noyear zone nozone short clock long full");
            return;
        }
    }
    if (!any) return;
    time_clock(clock, 96);
    eko(clock);
}

static void cpu_brand(char *o, int cap) {
    unsigned a, b, c, d, leaf, maxe;
    int n = 0, i;
    __asm__ volatile ("cpuid" : "=a"(maxe), "=b"(b), "=c"(c), "=d"(d) : "a"(0x80000000u));
    if (maxe < 0x80000004u) {
        puts_c(o, &n, cap, "x86-64");
        o[n] = 0;
        return;
    }
    for (leaf = 0x80000002u; leaf <= 0x80000004u; leaf++) {
        __asm__ volatile ("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "a"(leaf));
        {
            unsigned part[4];
            part[0] = a;
            part[1] = b;
            part[2] = c;
            part[3] = d;
            for (i = 0; i < 4; i++) {
                int k;
                for (k = 0; k < 4 && n + 1 < cap; k++) {
                    char ch = (char)((part[i] >> (8 * k)) & 255);
                    if (!ch) {
                        o[n] = 0;
                        return;
                    }
                    o[n++] = ch;
                }
            }
        }
    }
    while (n > 0 && o[n - 1] == ' ') n--;
    o[n] = 0;
}
static void screen_wh(int *cols, int *rows) {
    unsigned char h, v, ov, msl;
    int vend, scan;
    outb(0x3d4, 1);
    h = inb(0x3d5);
    outb(0x3d4, 0x12);
    v = inb(0x3d5);
    outb(0x3d4, 7);
    ov = inb(0x3d5);
    outb(0x3d4, 9);
    msl = inb(0x3d5);
    *cols = (int)h + 1;
    if (*cols < 40 || *cols > 160) *cols = COLS;
    vend = (int)v;
    if (ov & 2) vend |= 256;
    if (ov & 64) vend |= 512;
    scan = (msl & 31) + 1;
    if (scan < 1) scan = 16;
    *rows = (vend + 1) / scan;
    if (*rows < 20 || *rows > 60) *rows = 25;
}
static unsigned mem_kb(void) {
    unsigned lo, hi;
    lo = (unsigned)cmos_read(0x30) | ((unsigned)cmos_read(0x31) << 8);
    hi = (unsigned)cmos_read(0x34) | ((unsigned)cmos_read(0x35) << 8);
    if (hi) return 16u * 1024u + hi * 64u;
    if (lo) return 1024u + lo;
    return 0;
}
static void ruby_pair(const char *k, const char *v) {
    prints(k);
    prints("  ");
    eko(v);
}
static void cmd_ruby(const char *rest) {
    char cpu[64], scr[24], mem[24], usr[32], sh[48], b[16];
    int cols, rows, n = 0;
    const char *p = rest ? rest : "";
    unsigned kb;
    skipsp(&p);
    screen_wh(&cols, &rows);
    n = 0;
    puti(scr, &n, 24, cols);
    puts_c(scr, &n, 24, "x");
    puti(scr, &n, 24, rows);
    scr[n] = 0;
    cpu_brand(cpu, 64);
    kb = mem_kb();
    if (!kb) {
        mem[0] = '0';
        mem[1] = 0;
    } else if (kb >= 1024) {
        n = 0;
        puti(mem, &n, 24, (int)(kb / 1024));
        puts_c(mem, &n, 24, " MiB");
        mem[n] = 0;
    } else {
        n = 0;
        puti(mem, &n, 24, (int)kb);
        puts_c(mem, &n, 24, " KiB");
        mem[n] = 0;
    }
    if (user_name[0]) {
        n = 0;
        puts_c(usr, &n, 32, user_name);
        usr[n] = 0;
    } else {
        usr[0] = '-';
        usr[1] = 0;
    }
    n = 0;
    if (prompt_user && user_name[0]) puts_c(sh, &n, 48, user_name);
    if (prompt_dir) {
        if (n) sh[n++] = ' ';
        puts_c(sh, &n, 48, "dir");
    }
    if (!n) puts_c(sh, &n, 48, ">");
    else puts_c(sh, &n, 48, ">");
    sh[n] = 0;
    n = 0;
    puti(b, &n, 16, ruby_nvol);
    b[n] = 0;
    if (!p[0] || streq(p, "all")) {
        ruby_pair("os", "infinit OS 0.0003 Longview");
        ruby_pair("fs", "IFS2");
        ruby_pair("screen", scr);
        ruby_pair("shell", "tpl");
        ruby_pair("tasm", "tatorsasm");
        ruby_pair("user", usr);
        ruby_pair("prompt", sh);
        ruby_pair("cpu", cpu);
        ruby_pair("memory", mem);
        ruby_pair("drives", b);
        ruby_pair("video", "infhose");
        ruby_pair("sound", "64");
        ruby_pair("net", "ethernet");
        ruby_pair("bits", "64");
        return;
    }
    if (streq(p, "os")) ruby_pair("os", "infinit OS 0.0003 Longview");
    else if (streq(p, "fs")) ruby_pair("fs", "IFS2");
    else if (streq(p, "screen")) ruby_pair("screen", scr);
    else if (streq(p, "shell") || streq(p, "shells")) ruby_pair("shell", "tpl");
    else if (streq(p, "user")) ruby_pair("user", usr);
    else if (streq(p, "prompt")) ruby_pair("prompt", sh);
    else if (streq(p, "cpu")) ruby_pair("cpu", cpu);
    else if (streq(p, "memory")) ruby_pair("memory", mem);
    else if (streq(p, "drives")) ruby_pair("drives", b);
    else if (streq(p, "video")) ruby_pair("video", "infhose");
    else if (streq(p, "sound")) ruby_pair("sound", "64");
    else if (streq(p, "net")) ruby_pair("net", "ethernet");
    else if (word_is(p, "search") || word_is(p, "find")) {
        /* ruby search [local|net|both|system|online|all] query… */
        char mode[16], q[120];
        int do_local = 1, do_net = 1, qi = 0;
        const char *t = p;
        while (*t && *t != ' ') t++;
        skipsp(&t);
        mode[0] = 0;
        {
            int mi = 0;
            const char *m = t;
            while (*m && *m != ' ' && mi < 15) mode[mi++] = *m++;
            mode[mi] = 0;
        }
        if (streq(mode, "local") || streq(mode, "system") || streq(mode, "disk") ||
            streq(mode, "fs") || streq(mode, "on-system") || streq(mode, "onsystem")) {
            do_net = 0;
            while (*t && *t != ' ') t++;
            skipsp(&t);
        } else if (streq(mode, "net") || streq(mode, "online") || streq(mode, "internet") ||
                   streq(mode, "web") || streq(mode, "clank")) {
            do_local = 0;
            while (*t && *t != ' ') t++;
            skipsp(&t);
        } else if (streq(mode, "both") || streq(mode, "all")) {
            while (*t && *t != ' ') t++;
            skipsp(&t);
        } else {
            /* first word is part of the query — default both */
            mode[0] = 0;
        }
        while (*t && qi < 119) q[qi++] = *t++;
        while (qi > 0 && q[qi - 1] == ' ') qi--;
        q[qi] = 0;
        if (!q[0]) {
            last_ok = 0;
            eko("ruby search [local|net|both] query");
            return;
        }
        if (do_local) {
            eko("local");
            if (ifs_search(q, 40)) last_ok = 0;
        }
        if (do_net) {
            eko("net");
            if (clank_search(q)) last_ok = 0;
        }
    } else {
        last_ok = 0;
        eko("ruby");
        eko("ruby search [local|net|both] query");
    }
}

/* ── download: URL / IP / host / custom via def → directory ──
 * Default target is the directory you are in (cwd).  Use `to DIR`
 * for another folder.  `here` / `.` / `cwd` always mean the live cwd.
 * `home` / `downloads` mean users/<you>/download.  Sticky only after
 * an explicit `download to DIR` that is not here/cwd.
 */
static char dl_dir[120];
static int dl_sticky;
static int dl_is_here(const char *s) {
    return !s || !s[0] || streq(s, "here") || streq(s, ".") || streq(s, "cwd") ||
           streq(s, "pwd") || streq(s, "this") || streq(s, "cur") || streq(s, "current");
}
static int dl_is_home(const char *s) {
    return s && (streq(s, "home") || streq(s, "downloads") || streq(s, "download") ||
                 streq(s, "~"));
}
static void dl_home_path(char *out, int cap) {
    int n = 0;
    const char *s;
    if (!out || cap < 8) return;
    if (user_name[0]) {
        s = "users/";
        while (*s && n + 1 < cap) out[n++] = *s++;
        s = user_name;
        while (*s && n + 1 < cap) out[n++] = *s++;
        s = "/download";
        while (*s && n + 1 < cap) out[n++] = *s++;
        out[n] = 0;
    } else
        copy_z(out, cap, "download");
}
static void dl_resolve_dir(char *out, int cap, const char *want) {
    if (!out || cap < 2) return;
    if (dl_is_here(want)) {
        ifs_path(out, cap);
        if (!out[0] || (out[0] == 'n' && out[1] == 'o')) copy_z(out, cap, "/");
        return;
    }
    if (dl_is_home(want)) {
        dl_home_path(out, cap);
        return;
    }
    copy_z(out, cap, want);
}
static void dl_pick_dest(char *out, int cap) {
    if (dl_sticky && dl_dir[0])
        copy_z(out, cap, dl_dir);
    else
        dl_resolve_dir(out, cap, 0);
}
static void dl_basename(const char *src, char *out, int cap) {
    int i = 0, last = 0, j = 0;
    const char *p = src ? src : "file";
    /* skip scheme */
    if (startswith(p, "http://")) p += 7;
    else if (startswith(p, "https://")) p += 8;
    else if (startswith(p, "tcp://")) p += 6;
    while (p[i]) {
        if (p[i] == '/' || p[i] == '\\') last = i + 1;
        i++;
    }
    p += last;
    if (!p[0] || p[0] == '?' || p[0] == '#') {
        copy_z(out, cap, "download.bin");
        return;
    }
    while (p[j] && p[j] != '?' && p[j] != '#' && j + 1 < cap) {
        char c = p[j];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
            c == '.' || c == '_' || c == '-')
            out[j] = c;
        else out[j] = '_';
        j++;
    }
    out[j] = 0;
    if (!out[0]) copy_z(out, cap, "download.bin");
}
static void dl_join(char *out, int cap, const char *dir, const char *name) {
    int n = 0;
    if (!dir) dir = "";
    if (!name) name = "file";
    while (dir[n] && n + 1 < cap) {
        out[n] = dir[n];
        n++;
    }
    if (n && out[n - 1] != '/' && n + 1 < cap) out[n++] = '/';
    while (*name && n + 1 < cap) out[n++] = *name++;
    out[n] = 0;
}
static u8 *dl_strip_http(u8 *body, u32 *got) {
    u32 i, n;
    if (!body || !got || !*got) return body;
    n = *got;
    for (i = 0; i + 3 < n; i++) {
        if (body[i] == '\r' && body[i + 1] == '\n' && body[i + 2] == '\r' && body[i + 3] == '\n') {
            i += 4;
            *got = n - i;
            return body + i;
        }
    }
    return body;
}
static int dl_build_url(const char *src, char *url, int cap) {
    int n = 0;
    if (!src || !src[0] || cap < 16) return -1;
    if (startswith(src, "http://") || startswith(src, "https://") || startswith(src, "tcp://")) {
        while (src[n] && n + 1 < cap) {
            url[n] = src[n];
            n++;
        }
        url[n] = 0;
        return 0;
    }
    /* bare IP or host → http://… */
    {
        const char *s = "http://";
        while (*s && n < cap - 1) url[n++] = *s++;
        while (*src && n + 1 < cap) url[n++] = *src++;
        url[n] = 0;
    }
    return 0;
}
void download_cmd(const char *rest) {
    char src[200], dest_dir[120], as_name[64], via[32], url[220], path[160];
    char tok[64], cur[120];
    const char *p = rest ? rest : "";
    u8 *body = (u8 *)0x03410000UL; /* clank page buffer */
    u32 got = 0, cap = 48000u;
    u8 *payload;
    int i, have_src = 0;
    src[0] = dest_dir[0] = as_name[0] = via[0] = 0;
    skipsp(&p);
    if (!*p) {
        eko("download SOURCE [to DIR] [as NAME] [via METHOD]");
        eko("clank download|save|get SOURCE [to DIR] [as NAME]");
        eko("default: save into the directory you are in");
        eko("to here|.|cwd   current dir");
        eko("to home|downloads   users/<you>/download");
        eko("download to DIR   set sticky default");
        eko("SOURCE  url  ip  host  path");
        eko("via METHOD  runs def download_METHOD  $1=src $2=dest");
        dl_pick_dest(cur, 120);
        prints("dir ");
        eko(cur);
        if (dl_sticky) eko("(sticky)");
        else eko("(cwd)");
        return;
    }
    /* download to DIR  (set default only) */
    if (word_is(p, "to") || word_is(p, "dir")) {
        while (*p && *p != ' ') p++;
        skipsp(&p);
        if (!*p) {
            dl_pick_dest(cur, 120);
            prints("dir ");
            eko(cur);
            if (dl_sticky) eko("(sticky)");
            else eko("(cwd)");
            return;
        }
        i = 0;
        while (*p && *p != ' ' && i < 119) dest_dir[i++] = *p++;
        dest_dir[i] = 0;
        if (dl_is_here(dest_dir)) {
            dl_sticky = 0;
            dl_dir[0] = 0;
            dl_resolve_dir(cur, 120, 0);
            prints("download dir ");
            eko(cur);
            eko("(cwd)");
            return;
        }
        dl_resolve_dir(dl_dir, 120, dest_dir);
        dl_sticky = 1;
        ifs_mkdir(dl_dir);
        prints("download dir ");
        eko(dl_dir);
        return;
    }
    /* Parse tokens: collect src and optional to/as/via/using */
    while (*p) {
        i = 0;
        while (*p && *p != ' ' && i < 63) tok[i++] = *p++;
        tok[i] = 0;
        /* A URL has no spaces. The 63 cap used to split it and glue a space
           back, so a GitHub address never arrived whole. src holds 199. */
        if (!have_src && tok[0] &&
            !streq(tok, "to") && !streq(tok, "into") && !streq(tok, "dir") &&
            !streq(tok, "as") && !streq(tok, "name") &&
            !streq(tok, "via") && !streq(tok, "using") && !streq(tok, "with") &&
            !streq(tok, "method") && !streq(tok, "connect")) {
            int n = 0;
            while (tok[n] && n < 199) src[n++] = tok[n];
            while (*p && *p != ' ' && n < 199) src[n++] = *p++;
            while (*p && *p != ' ') p++;
            src[n] = 0;
            have_src = 1;
            skipsp(&p);
            continue;
        }
        skipsp(&p);
        if (streq(tok, "to") || streq(tok, "into") || streq(tok, "dir")) {
            i = 0;
            while (*p && *p != ' ' && i < 119) dest_dir[i++] = *p++;
            dest_dir[i] = 0;
            skipsp(&p);
            continue;
        }
        if (streq(tok, "as") || streq(tok, "name")) {
            i = 0;
            while (*p && *p != ' ' && i < 63) as_name[i++] = *p++;
            as_name[i] = 0;
            skipsp(&p);
            continue;
        }
        if (streq(tok, "via") || streq(tok, "using") || streq(tok, "with") ||
            streq(tok, "method") || streq(tok, "connect")) {
            i = 0;
            while (*p && *p != ' ' && i < 31) via[i++] = *p++;
            via[i] = 0;
            skipsp(&p);
            continue;
        }
        if (!have_src) {
            i = 0;
            while (tok[i] && i < 199) {
                src[i] = tok[i];
                i++;
            }
            /* rest of source may continue until keyword — already one token;
               allow multi-token URL-free sources by appending until keyword */
            src[i] = 0;
            have_src = 1;
            continue;
        }
        /* extra tokens append to src if no scheme spaces expected */
        {
            int n = 0;
            while (src[n]) n++;
            if (n + 1 < 199) src[n++] = ' ';
            i = 0;
            while (tok[i] && n < 199) src[n++] = tok[i++];
            src[n] = 0;
        }
    }
    if (!have_src || !src[0]) {
        last_ok = 0;
        eko("download SOURCE");
        return;
    }
    if (dest_dir[0])
        dl_resolve_dir(dest_dir, 120, dest_dir);
    else
        dl_pick_dest(dest_dir, 120);
    ifs_mkdir(dest_dir);
    if (!as_name[0]) dl_basename(src, as_name, 64);
    dl_join(path, 160, dest_dir, as_name);

    /* Custom connect: def download_<via>  or bare via name */
    if (via[0]) {
        char defn[48], args[280];
        int id, n = 0;
        const char *s = "download_";
        while (*s && n < 40) defn[n++] = *s++;
        s = via;
        while (*s && n < 46) defn[n++] = *s++;
        defn[n] = 0;
        id = def_find(defn);
        if (id < 0) id = def_find(via);
        if (id < 0) {
            last_ok = 0;
            prints("no def ");
            eko(defn);
            eko("def download_METHOD src dest");
            return;
        }
        n = 0;
        s = src;
        while (*s && n < 140) args[n++] = *s++;
        args[n++] = ' ';
        s = path;
        while (*s && n < 270) args[n++] = *s++;
        args[n] = 0;
        set_text("src", src);
        set_text("dest", path);
        set_text("dir", dest_dir);
        def_run(id, args);
        return;
    }

    /* Built-in HTTP/HTTPS/IP/host fetch */
    if (dl_build_url(src, url, 220)) {
        last_ok = 0;
        eko("bad source");
        return;
    }
    prints("download ");
    eko(url);
    if (net_fetch(url, body, cap, &got)) {
        last_ok = 0;
        eko("download fail");
        return;
    }
    payload = dl_strip_http(body, &got);
    if (!got) {
        last_ok = 0;
        eko("empty");
        return;
    }
    if (ifs_save(path, payload, got)) {
        last_ok = 0;
        eko("save fail");
        return;
    }
    prints("saved ");
    prints(path);
    prints(" ");
    {
        char nb[16];
        itoa_s((int)got, nb);
        prints(nb);
        eko(" bytes");
    }
}
static void cmd_download(const char *rest) { download_cmd(rest); }

static int cut_kw(const char *s, const char *w, char *left, char *right) {
    int wn = 0, i, k;
    const char *p, *org = s;
    while (w[wn]) wn++;
    p = s;
    while (*p) {
        if ((p == org || p[-1] == ' ') && startswith(p, w)) {
            char n = p[wn];
            if (n == 0 || n == ' ') {
                i = 0;
                while (org < p && i < MAXC - 1) left[i++] = *org++;
                while (i > 0 && left[i - 1] == ' ') i--;
                left[i] = 0;
                p += wn;
                while (*p == ' ') p++;
                k = 0;
                while (*p && k < MAXC - 1) right[k++] = *p++;
                right[k] = 0;
                return 1;
            }
        }
        p++;
    }
    return 0;
}

static int match_word(const char *p, const char *w) {
    int n = 0;
    while (w[n]) {
        if (p[n] != w[n]) return 0;
        n++;
    }
    if (p[n] && p[n] != ' ') return 0;
    return n;
}
static int lead_block(const char *s) {
    skipsp(&s);
    return startswith(s, "if ") || startswith(s, "if\t") || streq(s, "if") ||
           startswith(s, "when ") || startswith(s, "unless ") ||
           startswith(s, "until ") || startswith(s, "while ");
}
static int conn_base(const char *w) {
    if (streq(w, "and") || streq(w, "also") || streq(w, "plus") || streq(w, "but") ||
        streq(w, "yet") || streq(w, "however") || streq(w, "although") ||
        streq(w, "after") || streq(w, "before"))
        return 0;
    if (streq(w, "then") || streq(w, "so") || streq(w, "therefore") || streq(w, "thus") ||
        streq(w, "because") || streq(w, "do"))
        return 1;
    if (streq(w, "or") || streq(w, "else") || streq(w, "otherwise") || streq(w, "nor"))
        return 2;
    return -1;
}
static int glue_pair(const char *w1, const char *w2, int *kind) {
    int ok = streq(w2, "then") || streq(w2, "so") || streq(w2, "therefore") ||
             streq(w2, "thus") || streq(w2, "do");
    int seq = streq(w2, "also") || streq(w2, "plus") || streq(w2, "yet");
    if (streq(w1, "and") && ok) {
        *kind = 1;
        return 1;
    }
    if (streq(w1, "and") && seq) {
        *kind = 0;
        return 1;
    }
    if (streq(w1, "or") && (streq(w2, "else") || streq(w2, "otherwise"))) {
        *kind = 2;
        return 1;
    }
    if (streq(w1, "but") && streq(w2, "then")) {
        *kind = 1;
        return 1;
    }
    if (streq(w1, "but") && (streq(w2, "also") || streq(w2, "yet"))) {
        *kind = 0;
        return 1;
    }
    return 0;
}
static int conn_cut(const char *s, char *left, char *right, int *kind) {
    const char *p = s;
    int q = 0;
    if (!s) return 0;
    while (*p) {
        int n, base, kn, extra = 0;
        char w1[16], w2[16];
        const char *r;
        int i;
        if (q) {
            if (*p == q) q = 0;
            p++;
            continue;
        }
        if (*p == '"' || *p == '\'') {
            q = *p++;
            continue;
        }
        if (*p == ';') {
            r = p + 1;
            while (*r == ' ') r++;
            if (*r && (p == s || p[-1] == ' ' || p[1] == 0 || p[1] == ' ')) {
                i = 0;
                while (s < p && i < MAXC - 1) left[i++] = *s++;
                while (i > 0 && left[i - 1] == ' ') i--;
                left[i] = 0;
                i = 0;
                while (*r && i < MAXC - 1) right[i++] = *r++;
                right[i] = 0;
                *kind = 0;
                return right[0] ? 1 : 0;
            }
            p++;
            continue;
        }
        if (p != s && p[-1] != ' ') {
            p++;
            continue;
        }
        n = 0;
        while (p[n] && p[n] != ' ' && n < 15) {
            w1[n] = p[n];
            n++;
        }
        w1[n] = 0;
        if (p[n] && p[n] != ' ') {
            p++;
            continue;
        }
        base = conn_base(w1);
        if (base < 0) {
            p++;
            continue;
        }
        r = p + n;
        while (*r == ' ') r++;
        i = 0;
        while (r[i] && r[i] != ' ' && i < 15) {
            w2[i] = r[i];
            i++;
        }
        w2[i] = 0;
        kn = base;
        if (w2[0] && (r[i] == 0 || r[i] == ' ') && glue_pair(w1, w2, &kn)) {
            extra = i;
            while (r[extra] == ' ') extra++;
            r += extra;
        }
        if (!*r) {
            p++;
            continue;
        }
        i = 0;
        while (s < p && i < MAXC - 1) left[i++] = *s++;
        while (i > 0 && left[i - 1] == ' ') i--;
        left[i] = 0;
        i = 0;
        while (*r && i < MAXC - 1) right[i++] = *r++;
        right[i] = 0;
        *kind = kn;
        return left[0] ? 1 : 0;
    }
    return 0;
}
static int run_one(const char *s);
static int run_chain(const char *s) {
    char left[MAXC], right[MAXC];
    int kind = 0, r;
    if (if_open) {
        const char *p = s;
        int take = 0, yes = if_yes;
        skipsp(&p);
        if (word_is(p, "then") || word_is(p, "do")) {
            take = 1;
            while (*p && *p != ' ') p++;
            skipsp(&p);
        } else if (word_is(p, "else")) {
            take = 1;
            yes = !if_yes;
            while (*p && *p != ' ') p++;
            skipsp(&p);
        }
        if_open = 0;
        if (take) {
            if (yes && p[0]) return run_chain(p);
            return 0;
        }
    }
    if (lead_block(s)) return run_one(s);
    while (conn_cut(s, left, right, &kind)) {
        if (left[0]) {
            r = run_one(left);
            if (r > 0 || r == -2 || r == -3 || r == -4 || halted || brk || cont) return r;
        }
        if (kind == 1 && !last_ok) return 0;
        if (kind == 2 && last_ok) return 0;
        s = right;
        kind = 0;
        if (lead_block(s)) break;
    }
    return run_one(s);
}
static int pipe_stages(const char *s) {
    int n = 1, q = 0;
    if (!s) return 0;
    while (*s) {
        if (q) {
            if (*s == q) q = 0;
            s++;
            continue;
        }
        if (*s == '"' || *s == '\'') {
            q = *s++;
            continue;
        }
        if (*s == '|' && s[1] == '|') {
            s += 2;
            continue;
        }
        if (*s == '|') {
            n++;
            s++;
            continue;
        }
        s++;
    }
    return n;
}
static int stage_one_word(const char *s) {
    skipsp(&s);
    if (!*s) return 0;
    while (*s && *s != ' ') s++;
    skipsp(&s);
    return *s == 0;
}
static int stage_is(const char *s, const char *w) {
    skipsp(&s);
    while (*w) {
        if (*s++ != *w++) return 0;
    }
    return *s == 0 || *s == ' ';
}
static void pipe_first_line(char *dst, int cap) {
    int i = 0, o = 0;
    if (!dst || cap < 1) return;
    while (i < pipe_hold_n &&
           (pipe_hold[i] == ' ' || pipe_hold[i] == '\n' || pipe_hold[i] == '\r'))
        i++;
    while (i < pipe_hold_n && o + 1 < cap) {
        char c = pipe_hold[i++];
        if (c == '\n' || c == '\r') break;
        dst[o++] = c;
    }
    while (o > 0 && dst[o - 1] == ' ') o--;
    dst[o] = 0;
}
static int run_pipes(const char *s) {
    char stage[MAXC], runbuf[MAXC];
    int count, q, n, r, nested;
    const char *p = s;
    count = pipe_stages(s);
    if (pipes_n > 0 && count - 1 > pipes_n) {
        char b[12];
        prints("pipes is ");
        itoa_s(pipes_n, b);
        eko(b);
        last_ok = 0;
        return 0;
    }
    nested = pipe_busy;
    if (!nested) {
        pipe_busy = 1;
        pipe_has = 0;
        pipe_hold_n = 0;
    }
    while (*p) {
        int more;
        q = 0;
        n = 0;
        while (*p && n < MAXC - 1) {
            if (q) {
                stage[n++] = *p;
                if (*p == q) q = 0;
                p++;
                continue;
            }
            if (*p == '"' || *p == '\'') {
                q = *p;
                stage[n++] = *p++;
                continue;
            }
            if (*p == '|' && p[1] == '|') {
                stage[n++] = *p++;
                if (n < MAXC - 1) stage[n++] = *p++;
                continue;
            }
            if (*p == '|') break;
            stage[n++] = *p++;
        }
        while (n > 0 && (stage[n - 1] == ' ' || stage[n - 1] == '&')) n--;
        stage[n] = 0;
        more = (*p == '|');
        if (more) {
            p++;
            while (*p == ' ') p++;
        }
        if (!stage[0]) continue;
        n = 0;
        while (stage[n] && n < MAXC - 1) {
            runbuf[n] = stage[n];
            n++;
        }
        runbuf[n] = 0;
        if (!nested && pipe_has && stage_one_word(stage) && !stage_is(stage, "input")) {
            char line[MAXC];
            int k = 0;
            pipe_first_line(line, MAXC);
            if (line[0] && n + 1 < MAXC) {
                runbuf[n++] = ' ';
                while (line[k] && n < MAXC - 1) runbuf[n++] = line[k++];
                runbuf[n] = 0;
            }
        }
        if (!nested && more) {
            pipe_cap_n = 0;
            pipe_on = 1;
        } else pipe_on = 0;
        r = run_chain(runbuf);
        pipe_on = 0;
        if (!nested && more) {
            int i, got = pipe_cap_n;
            if (got > PIPE_CAP) got = PIPE_CAP;
            for (i = 0; i < got; i++) pipe_hold[i] = pipe_capb[i];
            pipe_hold_n = got;
            pipe_has = 1;
        } else if (!nested && !more) {
            pipe_has = 0;
            pipe_hold_n = 0;
        }
        if (r > 0 || r == -2 || r == -3 || r == -4 || halted || brk || cont) {
            if (!nested) pipe_busy = 0;
            return r;
        }
    }
    if (!nested) {
        pipe_on = 0;
        pipe_busy = 0;
        pipe_has = 0;
    }
    return 0;
}
static int run_line(const char *s) {
    int q = 0;
    const char *p = s;
    if (!s) return 0;
    while (*p) {
        if (q) {
            if (*p == q) q = 0;
            p++;
            continue;
        }
        if (*p == '"' || *p == '\'') {
            q = *p++;
            continue;
        }
        if (*p == '|') return run_pipes(s);
        p++;
    }
    return run_chain(s);
}

static int speed_unit_of(const char *w) {
    if (streq(w, "s") || streq(w, "sec") || streq(w, "secs")) return 0;
    if (streq(w, "ms") || streq(w, "msec")) return 1;
    if (streq(w, "us") || streq(w, "usec") || streq(w, "µs")) return 2;
    if (streq(w, "ns") || streq(w, "nsec")) return 3;
    return -1;
}
static void cmd_speed(const char *rest) {
    u64 t0, t1, total = 0, show;
    char buf[64], word[24];
    const char *p = rest ? rest : "";
    const char *unit_s;
    int r = 0, i, k;
    int digits = 27, times = 1, unit = 0, avg = 0;
    skipsp(&p);
    /* Parameters: digits N | times N | unit s|ms|us|ns | avg | total */
    for (;;) {
        const char *save = p;
        k = 0;
        while (*p && *p != ' ' && k < 23) word[k++] = *p++;
        word[k] = 0;
        skipsp(&p);
        if (streq(word, "digits") || streq(word, "digit") || streq(word, "places")) {
            k = 0;
            while (*p && *p != ' ' && k < 23) word[k++] = *p++;
            word[k] = 0;
            skipsp(&p);
            if (!isnum(word)) {
                last_ok = 0;
                eko("speed digits N");
                return;
            }
            digits = atoi_s(word);
            if (digits < 0) digits = 0;
            if (digits > 27) digits = 27;
            continue;
        }
        if (streq(word, "times") || streq(word, "repeat") || streq(word, "repeats") ||
            streq(word, "n") || streq(word, "count")) {
            k = 0;
            while (*p && *p != ' ' && k < 23) word[k++] = *p++;
            word[k] = 0;
            skipsp(&p);
            if (!isnum(word)) {
                last_ok = 0;
                eko("speed times N");
                return;
            }
            times = atoi_s(word);
            if (times < 1) times = 1;
            if (times > 1000000) times = 1000000;
            continue;
        }
        if (streq(word, "unit") || streq(word, "units")) {
            k = 0;
            while (*p && *p != ' ' && k < 23) word[k++] = *p++;
            word[k] = 0;
            skipsp(&p);
            unit = speed_unit_of(word);
            if (unit < 0) {
                last_ok = 0;
                eko("speed unit s|ms|us|ns");
                return;
            }
            continue;
        }
        if (streq(word, "avg") || streq(word, "average") || streq(word, "mean")) {
            avg = 1;
            continue;
        }
        if (streq(word, "total") || streq(word, "sum")) {
            avg = 0;
            continue;
        }
        /* Not a parameter — rewind and treat as the command. */
        p = save;
        break;
    }
    skipsp(&p);
    if (!*p) {
        last_ok = 0;
        eko("speed [digits N] [times N] [unit s|ms|us|ns] [avg|total] command");
        eko("bench ...    time run ...");
        return;
    }
    if (speed_depth > 8) {
        last_ok = 0;
        eko("speed nest");
        return;
    }
    if (!tsc_hz) tsc_calibrate();
    speed_depth++;
    for (i = 0; i < times; i++) {
        t0 = rdtsc64();
        r = run_line(p);
        t1 = rdtsc64();
        total += t1 - t0;
        if (r == -2 || r == -3 || r == -4 || halted) break;
    }
    speed_depth--;
    show = total;
    if (avg && times > 0) show = total / (u64)times;
    fmt_ticks(show, digits, unit, buf, 64);
    set_text("speed", buf);
    set_text("bench", buf);
    unit_s = unit == 1 ? "ms" : unit == 2 ? "us" : unit == 3 ? "ns" : "s";
    prints("speed ");
    prints(buf);
    prints(" ");
    prints(unit_s);
    if (times > 1) {
        char nb[16];
        prints(avg ? " avg x" : " total x");
        itoa_s(times, nb);
        prints(nb);
    }
    putc('\n');
    (void)r;
}

static int find_end(int from) {
    int d = 1, i;
    for (i = from + 1; i < nlines; i++) {
        if (startswith(lines[i], "until") || startswith(lines[i], "while") ||
            startswith(lines[i], "list") || startswith(lines[i], "tasm"))
            d++;
        if (streq(lines[i], "end")) {
            d--;
            if (d == 0) return i;
        }
    }
    return nlines;
}
static int find_label(const char *name) {
    char buf[32];
    int i, n = 0;
    while (*name == ' ') name++;
    while (*name && *name != ' ' && n < 31) buf[n++] = *name++;
    buf[n] = 0;
    for (i = 0; i < nlines; i++) {
        if (lines[i][0] == ':' && streq(lines[i] + 1, buf)) return i + 1;
    }
    return -1;
}
static void index_lists(void) {
    int i = 0;
    nlists = 0;
    while (i < nlines && nlists < MAXLIST) {
        if (word_is(lines[i], "list")) {
            int e = find_end(i);
            char nm[32];
            const char *p = lines[i];
            int k = 0;
            skipsp(&p);
            while (*p && *p != ' ') p++;
            skipsp(&p);
            if (*p == ':') p++;
            while (*p && *p != ' ' && k < 31) nm[k++] = *p++;
            nm[k] = 0;
            if (nm[0] && e > i) {
                k = 0;
                while (nm[k] && k < 31) {
                    listn[nlists][k] = nm[k];
                    k++;
                }
                listn[nlists][k] = 0;
                lista[nlists] = i + 1;
                listb[nlists] = e;
                nlists++;
            }
            i = (e < nlines) ? e + 1 : nlines;
            continue;
        }
        i++;
    }
}
static int def_find(const char *n) {
    int i;
    for (i = 0; i < ndef; i++)
        if (streq(defn[i], n)) return i;
    return -1;
}
/* Optional named params stored beside each def body. */
static char defp[MAXDEF][9][32];
static int defpc[MAXDEF];
/* Parameter memory manager — not a general heap.
   off: classic stack args. build: slots reserved at def bind.
   runtime: slots allocated per call frame. */
#define PMEM_BYTES 32768
#define PMEM_SLEN 64
#define PMEM_DEPTH 16
static u8 pmem_arena[PMEM_BYTES];
static int pmem_on;   /* 0=off 1=on */
static int pmem_mode; /* 0=runtime 1=build when on */
static int pmem_at;
static int pmem_mark[PMEM_DEPTH];
static int pmem_sp;
static int def_poff[MAXDEF][9]; /* build-mode arena offsets; -1 = none */
static char *pmem_ptr(int off) {
    if (off < 0 || off + PMEM_SLEN > PMEM_BYTES) return 0;
    return (char *)(pmem_arena + off);
}
static void pmem_reset(void) {
    int i, j;
    pmem_at = 0;
    pmem_sp = 0;
    mem_set(pmem_arena, 0, PMEM_BYTES);
    for (i = 0; i < MAXDEF; i++)
        for (j = 0; j < 9; j++) def_poff[i][j] = -1;
}
static int pmem_alloc_slot(void) {
    int off;
    if (pmem_at + PMEM_SLEN > PMEM_BYTES) return -1;
    off = pmem_at;
    pmem_at += PMEM_SLEN;
    mem_set(pmem_arena + off, 0, PMEM_SLEN);
    return off;
}
static void pmem_push(void) {
    if (pmem_sp < PMEM_DEPTH) pmem_mark[pmem_sp++] = pmem_at;
}
static void pmem_pop(void) {
    if (pmem_sp > 0) {
        pmem_sp--;
        pmem_at = pmem_mark[pmem_sp];
    }
}
static void pmem_put(int off, const char *s) {
    char *d = pmem_ptr(off);
    int i = 0;
    if (!d) return;
    if (!s) s = "";
    while (s[i] && i < PMEM_SLEN - 1) {
        d[i] = s[i];
        i++;
    }
    d[i] = 0;
}
static void cmd_param(const char *rest) {
    const char *p = rest ? rest : "";
    char w[24], b[16];
    int k = 0;
    skipsp(&p);
    if (!*p || streq(p, "status")) {
        prints("param ");
        prints(pmem_on ? "on" : "off");
        prints(" ");
        prints(pmem_mode ? "build" : "runtime");
        prints(" used ");
        itoa_s(pmem_at, b);
        prints(b);
        prints("/");
        itoa_s(PMEM_BYTES, b);
        eko(b);
        return;
    }
    while (*p && *p != ' ' && k < 23) w[k++] = *p++;
    w[k] = 0;
    skipsp(&p);
    if (streq(w, "on")) {
        pmem_on = 1;
        if (!pmem_at && !pmem_sp) pmem_reset();
        eko("param on");
        return;
    }
    if (streq(w, "off")) {
        pmem_on = 0;
        eko("param off");
        return;
    }
    if (streq(w, "build")) {
        pmem_on = 1;
        pmem_mode = 1;
        eko("param build");
        return;
    }
    if (streq(w, "runtime") || streq(w, "run")) {
        pmem_on = 1;
        pmem_mode = 0;
        eko("param runtime");
        return;
    }
    if (streq(w, "clear") || streq(w, "reset")) {
        pmem_reset();
        eko("param clear");
        return;
    }
    if (streq(w, "toggle")) {
        pmem_on = !pmem_on;
        eko(pmem_on ? "param on" : "param off");
        return;
    }
    last_ok = 0;
    eko("param on|off|build|runtime|clear|status|toggle");
}
static void def_set(const char *name, const char *body) {
    int id, k = 0, pc = 0;
    const char *t = body;
    char pnames[9][32];
    if (!good_id(name) || !body || !body[0]) {
        last_ok = 0;
        eko("def name [p1 p2] body");
        eko("def name(p1, p2) body");
        return;
    }
    /* def name(p1, p2) body  OR  def name p1 p2 : body */
    skipsp(&t);
    if (*t == '(') {
        t++;
        while (*t && *t != ')' && pc < 9) {
            k = 0;
            while (*t == ' ' || *t == ',') t++;
            while (*t && *t != ',' && *t != ')' && *t != ' ' && k < 31)
                pnames[pc][k++] = *t++;
            pnames[pc][k] = 0;
            while (*t == ' ') t++;
            if (*t == ',') t++;
            if (pnames[pc][0] && good_id(pnames[pc])) pc++;
        }
        if (*t == ')') t++;
        skipsp(&t);
    } else {
        /* name p1 p2 : body — stop at ':' */
        const char *probe = t;
        int saw_colon = 0;
        while (*probe) {
            if (*probe == ':') {
                saw_colon = 1;
                break;
            }
            probe++;
        }
        if (saw_colon) {
            while (*t && *t != ':' && pc < 9) {
                k = 0;
                while (*t == ' ') t++;
                if (*t == ':' || !*t) break;
                while (*t && *t != ' ' && *t != ':' && k < 31) pnames[pc][k++] = *t++;
                pnames[pc][k] = 0;
                if (pnames[pc][0] && good_id(pnames[pc])) pc++;
                else break;
            }
            if (*t == ':') t++;
            skipsp(&t);
        }
    }
    if (!t[0]) {
        last_ok = 0;
        eko("def name body");
        return;
    }
    id = def_find(name);
    if (id < 0) {
        if (ndef >= MAXDEF) {
            last_ok = 0;
            eko("def full");
            return;
        }
        id = ndef++;
        k = 0;
        while (name[k] && k < 31) {
            defn[id][k] = name[k];
            k++;
        }
        defn[id][k] = 0;
    }
    defpc[id] = pc;
    for (k = 0; k < pc; k++) {
        int j = 0;
        while (pnames[k][j] && j < 31) {
            defp[id][k][j] = pnames[k][j];
            j++;
        }
        defp[id][k][j] = 0;
    }
    for (; k < 9; k++) defp[id][k][0] = 0;
    /* Build-time param manager: reserve permanent slots when def is bound */
    if (pmem_on && pmem_mode) {
        for (k = 0; k < 9; k++) {
            if (k < pc) {
                if (def_poff[id][k] < 0) def_poff[id][k] = pmem_alloc_slot();
                if (def_poff[id][k] < 0) {
                    last_ok = 0;
                    eko("param full");
                    return;
                }
                pmem_put(def_poff[id][k], "");
            } else def_poff[id][k] = -1;
        }
    } else {
        for (k = 0; k < 9; k++) def_poff[id][k] = -1;
    }
    defb[id] = tpl_strdup_p(tpl_pool, t);
    if (!defb[id]) {
        last_ok = 0;
        eko("memory full");
        return;
    }
    eko("ok");
}
static int def_exp_add(const char *a) {
    int m = 0, i, need, nc;
    char *nb;
    if (!a) return 1;
    while (a[m]) m++;
    need = def_exp_n + m + 1;
    if (need > def_exp_cap) {
        nc = def_exp_cap ? def_exp_cap * 2 : 256;
        while (nc < need) {
            if (nc > 0x40000000) return 0;
            nc *= 2;
        }
        nb = tpl_alloc_p(tpl_pool, (u32)nc);
        if (!nb) return 0;
        for (i = 0; i < def_exp_n; i++) nb[i] = def_exp[i];
        def_exp = nb;
        def_exp_cap = nc;
    }
    for (i = 0; i < m; i++) def_exp[def_exp_n++] = a[i];
    def_exp[def_exp_n] = 0;
    return 1;
}
static void def_run(int id, const char *arg) {
    char args_local[9][64];
    char *args[9];
    char argc_s[8];
    const char *b = defb[id];
    const char *ap;
    int n = 0, ac = 0, i, k;
    int use_pmem = pmem_on;
    int rt_off[9];
    if (!arg) arg = "";
    set_text("arg", arg);
    for (i = 0; i < 9; i++) {
        args[i] = args_local[i];
        args_local[i][0] = 0;
        rt_off[i] = -1;
    }
    /* Runtime mode: push frame and allocate slots for this call */
    if (use_pmem && !pmem_mode) {
        pmem_push();
        for (i = 0; i < 9; i++) {
            rt_off[i] = pmem_alloc_slot();
            if (rt_off[i] < 0) {
                pmem_pop();
                last_ok = 0;
                eko("param full");
                return;
            }
            args[i] = pmem_ptr(rt_off[i]);
            if (args[i]) args[i][0] = 0;
        }
    } else if (use_pmem && pmem_mode) {
        /* Build mode: reuse slots reserved at def_set */
        for (i = 0; i < 9; i++) {
            if (def_poff[id][i] >= 0) {
                args[i] = pmem_ptr(def_poff[id][i]);
                if (!args[i]) args[i] = args_local[i];
            }
        }
    }
    /* Split parameters on spaces (quotes keep a parameter together). */
    ap = arg;
    while (*ap && ac < 9) {
        while (*ap == ' ') ap++;
        if (!*ap) break;
        k = 0;
        if (*ap == '"' || *ap == '\'') {
            char q = *ap++;
            while (*ap && *ap != q && k < PMEM_SLEN - 1) {
                if (args[ac]) args[ac][k++] = *ap;
                ap++;
            }
            if (*ap == q) ap++;
        } else {
            while (*ap && *ap != ' ' && k < PMEM_SLEN - 1) {
                if (args[ac]) args[ac][k++] = *ap;
                ap++;
            }
        }
        if (args[ac]) args[ac][k] = 0;
        ac++;
    }
    for (i = ac; i < 9; i++)
        if (args[i]) args[i][0] = 0;
    itoa_s(ac, argc_s);
    set_text("#", argc_s);
    for (i = 0; i < 9; i++) {
        char nm[4];
        const char *val = args[i] ? args[i] : "";
        nm[0] = (char)('1' + i);
        nm[1] = 0;
        set_text(nm, val);
        if (i < defpc[id] && defp[id][i][0]) set_text(defp[id][i], val);
    }
    def_exp_n = 0;
    if (def_exp && def_exp_cap > 0) def_exp[0] = 0;
    if (!b) b = "";
    while (*b) {
        if (b[0] == '$' && b[1] >= '1' && b[1] <= '9' &&
            (b[2] < '0' || b[2] > '9')) {
            if (!def_exp_add(args[b[1] - '1'] ? args[b[1] - '1'] : "")) {
                last_ok = 0;
                eko("memory full");
                if (use_pmem && !pmem_mode) pmem_pop();
                return;
            }
            b += 2;
        } else if (b[0] == '$' && b[1] == '*') {
            if (!def_exp_add(arg)) {
                last_ok = 0;
                eko("memory full");
                if (use_pmem && !pmem_mode) pmem_pop();
                return;
            }
            b += 2;
        } else if (b[0] == '$' && b[1] == '#') {
            if (!def_exp_add(argc_s)) {
                last_ok = 0;
                eko("memory full");
                if (use_pmem && !pmem_mode) pmem_pop();
                return;
            }
            b += 2;
        } else if (b[0] == '$' && startswith(b + 1, "arg") &&
                   !(b[4] == '_' || (b[4] >= 'A' && b[4] <= 'Z') ||
                     (b[4] >= 'a' && b[4] <= 'z') || (b[4] >= '0' && b[4] <= '9'))) {
            if (!def_exp_add(arg)) {
                last_ok = 0;
                eko("memory full");
                if (use_pmem && !pmem_mode) pmem_pop();
                return;
            }
            b += 4;
        } else if (b[0] == '$') {
            const char *ns;
            int nl = 0, id2;
            b++;
            ns = b;
            while ((*b >= 'A' && *b <= 'Z') || (*b >= 'a' && *b <= 'z') ||
                   (*b >= '0' && *b <= '9') || *b == '_') {
                b++;
                nl++;
            }
            id2 = vfind_span(ns, nl);
            if (id2 >= 0 && vtext[id2] && !def_exp_add(vtext[id2])) {
                last_ok = 0;
                eko("memory full");
                if (use_pmem && !pmem_mode) pmem_pop();
                return;
            }
        } else {
            char one[2];
            one[0] = *b++;
            one[1] = 0;
            if (!def_exp_add(one)) {
                last_ok = 0;
                eko("memory full");
                if (use_pmem && !pmem_mode) pmem_pop();
                return;
            }
        }
    }
    if (!def_exp) {
        def_exp = tpl_alloc_p(tpl_pool, 4);
        if (!def_exp) {
            last_ok = 0;
            eko("memory full");
            if (use_pmem && !pmem_mode) pmem_pop();
            return;
        }
        def_exp_cap = 4;
        def_exp[0] = 0;
    }
    exec_mixed(def_exp);
    if (use_pmem && !pmem_mode) pmem_pop();
}
static void list_finish(void) {
    int k = 0, id;
    for (id = 0; id < nlists; id++)
        if (streq(listn[id], list_hold)) break;
    if (id >= MAXLIST) {
        list_rec = 0;
        eko("list full");
        return;
    }
    if (id == nlists) nlists++;
    while (list_hold[k] && k < 31) {
        listn[id][k] = list_hold[k];
        k++;
    }
    listn[id][k] = 0;
    lista[id] = list_from;
    listb[id] = nlines;
    list_rec = 0;
    eko("ok");
}
static void tpl_reset(void) {
    int di;
    tpl_text_reset();
    for (di = 0; di < MAXDEF; di++) defb[di] = 0;
    nlists = 0;
    ndef = 0;
    list_rec = 0;
    direct_rec = 0;
    tasm_rec = 0;
    loop_rec = 0;
    install_rec = 0;
    def_rec = 0;
    def_acc_len = 0;
    if_open = 0;
    tasm_len = 0;
    tasm_left = 0;
    brk = 0;
    cont = 0;
    stop_run = 0;
    theme_apply();
    stage[0] = 0;
    pmem_reset();
    task_clear();
    cls();
    tpl_banner();
    eko("reset");
}
static int run_range(int a, int b) {
    int i = a, r;
    while (i < b) {
        if (halted) return 0;
        brk = 0;
        cont = 0;
        if (lines[i][0] == ':') {
            i++;
            continue;
        }
        if (stop_run) {
            stop_run = 0;
            return 0;
        }
        if (word_is(lines[i], "list")) {
            int e = find_end(i);
            i = (e < nlines) ? e + 1 : nlines;
            continue;
        }
        if (word_is(lines[i], "until") || word_is(lines[i], "while")) {
            const char *p = lines[i];
            const char *cond_l, *cond_r;
            int cond_n, isw, e;
            skipsp(&p);
            isw = word_is(p, "while");
            while (*p && *p != ' ') p++;
            skipsp(&p);
            if (cut_span(p, "then", &cond_l, &cond_n, &cond_r) ||
                cut_span(p, "do", &cond_l, &cond_n, &cond_r)) {
                /* one-line form runs below */
            } else {
                e = find_end(i);
                for (;;) {
                    int ok, c;
                    c = getc_nb();
                    if (c == 26) job_cancel_req = 1;
                    else if (c == 3) job_detach_req = 1;
                    else if (c > 0) key_push = c;
                    if (job_cancel_req) {
                        if (job_in_task()) return -3;
                        job_on_cancel();
                        return 0;
                    }
                    if (job_detach_req) {
                        if (job_in_task()) return -4;
                        job_detach_req = 0;
                        return 0;
                    }
                    ok = cond_true(p);
                    if (isw) {
                        if (!ok) break;
                    } else if (ok) break;
                    r = run_range(i + 1, e);
                    if (r == -2 || r == -3 || r == -4) return r;
                    if (brk) {
                        brk = 0;
                        break;
                    }
                    if (cont) {
                        cont = 0;
                        continue;
                    }
                    if (halted || stop_run) return 0;
                    if (sched_hit()) return -2;
                }
                i = (e < nlines) ? e + 1 : nlines;
                continue;
            }
        }
        /* Mixed script: tasm … end block without entering tasm> mode */
        if (word_is(lines[i], "tasm")) {
            const char *p = lines[i];
            char arg[80];
            int e, k = 0;
            skipsp(&p);
            while (*p && *p != ' ') p++;
            skipsp(&p);
            while (p[k] && p[k] != ' ' && k < 79) {
                arg[k] = p[k];
                k++;
            }
            arg[k] = 0;
            if (!arg[0]) {
                e = find_tasm_end(i);
                tasm_run_lines(i + 1, e);
                i = (e < nlines) ? e + 1 : nlines;
                continue;
            }
            /* tasm file.tasm — unified script runner */
            if (!run_script(arg)) {
                i++;
                continue;
            }
        }
        /* Auto-batch consecutive tasm ops (mov/add/…) */
        if (is_tasm_line(lines[i])) {
            int j = i;
            while (j < b && is_tasm_line(lines[j])) j++;
            tasm_run_lines(i, j);
            i = j;
            continue;
        }
        r = run_line(lines[i]);
        if (r == -3 || r == -4) return r;
        if (r == -2) return -2;
        if (brk) return 1;
        if (cont) {
            i = a;
            continue;
        }
        if (r > 0) {
            i = r;
            continue;
        }
        i++;
    }
    return 0;
}

/* ── tatorsasm on metal: emit x86-64, call eko via absolute address ── */
#define TASM_NSTREAM 4
#define TASM_STREAM_CAP 0x2000
static u8 *acode;
static int alen;
static u64 strbase;
static u8 *tasm_stream_base[TASM_NSTREAM];
static int tasm_stream_len[TASM_NSTREAM];
static int tasm_stream_width[TASM_NSTREAM]; /* 8,16,32,64 */
static int tasm_stream_cur;
static int tasm_width; /* active operand width for compatibility layer */
static int tasm_mix;   /* 1 = allow multi-stream run */
/* fn parameter names → SysV regs: rdi rsi rdx rcx r8 r9 */
static char fn_param[6][16];
static int fn_param_n;
static const int fn_arg_reg[6] = {7, 6, 2, 1, 8, 9};

static void tasm_streams_init(void) {
    int i;
    for (i = 0; i < TASM_NSTREAM; i++) {
        tasm_stream_base[i] = (u8 *)(0x310000UL + (u64)i * TASM_STREAM_CAP);
        tasm_stream_len[i] = 0;
        tasm_stream_width[i] = 64;
    }
    tasm_stream_cur = 0;
    tasm_width = 64;
    tasm_mix = 1;
}
static void tasm_select_stream(int id) {
    if (id < 0 || id >= TASM_NSTREAM) id = 0;
    if (!tasm_stream_base[0]) tasm_streams_init();
    tasm_stream_cur = id;
    acode = tasm_stream_base[id];
    alen = tasm_stream_len[id];
    tasm_width = tasm_stream_width[id];
}
static void tasm_commit_stream(void) {
    if (tasm_stream_cur >= 0 && tasm_stream_cur < TASM_NSTREAM)
        tasm_stream_len[tasm_stream_cur] = alen;
}
static u64 tasm_width_mask(void) {
    if (tasm_width <= 8) return 0xffull;
    if (tasm_width <= 16) return 0xffffull;
    if (tasm_width <= 32) return 0xffffffffull;
    return ~0ull;
}
static void emit(u8 b) { acode[alen++] = b; }
static void emit32(u32 v) {
    emit((u8)v);
    emit((u8)(v >> 8));
    emit((u8)(v >> 16));
    emit((u8)(v >> 24));
}
static void emit64(u64 v) {
    int i;
    for (i = 0; i < 8; i++) emit((u8)(v >> (8 * i)));
}
static void emit_mov_imm(int reg, u64 v) {
    /* mov r64, imm64  48+rex b8+rd */
    u8 rex = 0x48;
    if (reg >= 8) rex |= 1;
    emit(rex);
    emit((u8)(0xb8 + (reg & 7)));
    emit64(v);
}
static void emit_inc(int reg) {
    u8 rex = 0x49;
    if (reg < 8) rex = 0x48;
    emit(rex);
    emit(0xff);
    emit((u8)(0xc0 + (reg & 7)));
}
static void emit_add_imm(int reg, int v) {
    u8 rex = 0x48;
    if (reg >= 8) rex |= 1;
    emit(rex);
    emit(0x83);
    emit((u8)(0xc0 + (reg & 7)));
    emit((u8)v);
}
static void emit_add_imm32(int reg, int v) {
    u8 rex = 0x48;
    if (reg >= 8) rex |= 1;
    emit(rex);
    emit(0x81);
    emit((u8)(0xc0 + (reg & 7)));
    emit32((u32)v);
}
static void emit_rr(u8 op, int src, int dst) {
    u8 rex = 0x48;
    if (src >= 8) rex |= 4;
    if (dst >= 8) rex |= 1;
    emit(rex);
    emit(op);
    emit((u8)(0xc0 | ((src & 7) << 3) | (dst & 7)));
}
static void emit_cmp_imm(int reg, int v) {
    u8 rex = 0x48;
    if (reg >= 8) rex |= 1;
    emit(rex);
    if (v >= -128 && v <= 127) {
        emit(0x83);
        emit((u8)(0xf8 + (reg & 7)));
        emit((u8)v);
    } else {
        emit(0x81);
        emit((u8)(0xf8 + (reg & 7)));
        emit32((u32)v);
    }
}
static void emit_arith_imm32(int reg, int v, u8 modrm_base) {
    /* 81 /r imm32: add=0xc0 sub=0xe8 and=0xe0 or=0xc8 xor=0xf0 */
    u8 rex = 0x48;
    if (reg >= 8) rex |= 1;
    emit(rex);
    if (v >= -128 && v <= 127) {
        emit(0x83);
        emit((u8)(modrm_base + (reg & 7)));
        emit((u8)v);
    } else {
        emit(0x81);
        emit((u8)(modrm_base + (reg & 7)));
        emit32((u32)v);
    }
}
static void emit_sub_imm32(int reg, int v) { emit_arith_imm32(reg, v, 0xe8); }
static void emit_and_imm32(int reg, int v) { emit_arith_imm32(reg, v, 0xe0); }
static void emit_or_imm32(int reg, int v) { emit_arith_imm32(reg, v, 0xc8); }
static void emit_xor_imm32(int reg, int v) { emit_arith_imm32(reg, v, 0xf0); }
static void emit_imul_rr(int dst, int src) {
    u8 rex = 0x48;
    if (dst >= 8) rex |= 4;
    if (src >= 8) rex |= 1;
    emit(rex);
    emit(0x0f);
    emit(0xaf);
    emit((u8)(0xc0 | ((dst & 7) << 3) | (src & 7)));
}
static void emit_xor_rdx(void) {
    emit(0x48);
    emit(0x31);
    emit(0xd2);
}
static void emit_idiv(int reg) {
    u8 rex = 0x48;
    if (reg >= 8) rex |= 1;
    emit(rex);
    emit(0xf7);
    emit((u8)(0xf8 + (reg & 7)));
}
static void emit_unary(int reg, u8 modrm_base) {
    /* f7 /2=not /3=neg */
    u8 rex = 0x48;
    if (reg >= 8) rex |= 1;
    emit(rex);
    emit(0xf7);
    emit((u8)(modrm_base + (reg & 7)));
}
static void emit_not(int reg) { emit_unary(reg, 0xd0); }
static void emit_neg(int reg) { emit_unary(reg, 0xd8); }
static void emit_shift_imm(int reg, int count, int right) {
    /* c1 /4=shl /5=shr  imm8 */
    u8 rex = 0x48;
    if (reg >= 8) rex |= 1;
    emit(rex);
    emit(0xc1);
    emit((u8)((right ? 0xe8 : 0xe0) + (reg & 7)));
    emit((u8)(count & 63));
}
static void emit_ret(void) { emit(0xc3); }

static char lbl_nm[32][16];
static int lbl_at[32], lbl_n;
static int fix_at[32], fix_n;
static char fix_nm[32][16];

static void patch_rel(int at, int target) {
    int rel = target - (at + 4);
    acode[at] = (u8)rel;
    acode[at + 1] = (u8)(rel >> 8);
    acode[at + 2] = (u8)(rel >> 16);
    acode[at + 3] = (u8)(rel >> 24);
}
static void tasm_bind(const char *name) {
    int i, k = 0;
    if (!name || !name[0] || lbl_n >= 32) return;
    while (name[k] && k < 15) {
        lbl_nm[lbl_n][k] = name[k];
        k++;
    }
    lbl_nm[lbl_n][k] = 0;
    lbl_at[lbl_n] = alen;
    for (i = 0; i < fix_n; i++) {
        if (streq(fix_nm[i], lbl_nm[lbl_n])) patch_rel(fix_at[i], alen);
    }
    lbl_n++;
}
static int lbl_lookup(const char *name) {
    int i;
    for (i = 0; i < lbl_n; i++)
        if (streq(lbl_nm[i], name)) return lbl_at[i];
    return -1;
}
static void tasm_fixup(int at, const char *name) {
    int dst, k = 0;
    dst = lbl_lookup(name);
    if (dst >= 0) patch_rel(at, dst);
    else if (fix_n < 32) {
        while (name[k] && k < 15) {
            fix_nm[fix_n][k] = name[k];
            k++;
        }
        fix_nm[fix_n][k] = 0;
        fix_at[fix_n] = at;
        fix_n++;
    }
}
static void tasm_jcc(int kind, const char *name) {
    int at;
    /* kind: 0=je 1=jne 2=jmp 3=jl 4=jge 5=jle 6=jg 7=ja 8=jbe */
    if (kind == 2) emit(0xe9);
    else {
        static const u8 cc[] = {0x84, 0x85, 0, 0x8c, 0x8d, 0x8e, 0x8f, 0x87, 0x86};
        emit(0x0f);
        emit(cc[kind]);
    }
    at = alen;
    emit32(0);
    tasm_fixup(at, name);
}
static void tasm_call_lbl(const char *name) {
    int at;
    emit(0xe8);
    at = alen;
    emit32(0);
    tasm_fixup(at, name);
}
static void tasm_call_args(const char *rest);
static int tasm_parse2(const char *rest, char *da, char *sb) {
    int sp = 0, sk = 0;
    const char *tp = rest;
    while (*tp == ' ') tp++;
    while (*tp && *tp != ',' && *tp != ' ' && sp < 31) da[sp++] = *tp++;
    da[sp] = 0;
    while (*tp == ' ' || *tp == ',') tp++;
    while (*tp && sk < 63) sb[sk++] = *tp++;
    while (sk && sb[sk - 1] == ' ') sk--;
    sb[sk] = 0;
    return da[0] && sb[0];
}
static int tasm_name_is_reg(const char *n) {
    if (!n || !n[0]) return 0;
    if (streq(n, "rax") || streq(n, "rcx") || streq(n, "rdx") || streq(n, "rbx") ||
        streq(n, "rsp") || streq(n, "rbp") || streq(n, "rsi") || streq(n, "rdi") ||
        streq(n, "r8") || streq(n, "r9") || streq(n, "r10") || streq(n, "r11") ||
        streq(n, "r12") || streq(n, "r13") || streq(n, "r14") || streq(n, "r15"))
        return 1;
    return 0;
}
/* Assemble-time immediate: number, equ, TPL var, or expression — not a register. */
static int tasm_is_imm(const char *s) {
    const char *p = s;
    char w[64];
    int i = 0, found = 0;
    if (!s || !s[0]) return 0;
    skipsp(&p);
    for (i = 0; p[i]; i++) {
        char c = p[i];
        if (c == '+' || c == '*' || c == '/' || c == '%' || c == '^' || c == '(' ||
            c == ')' || c == '$')
            return 1;
        if (c == '-' && i > 0) return 1;
    }
    i = 0;
    while (p[i] && p[i] != ' ' && i < 63) {
        w[i] = p[i];
        i++;
    }
    w[i] = 0;
    if (tasm_name_is_reg(w)) return 0;
    {
        int fi;
        for (fi = 0; fi < fn_param_n; fi++)
            if (streq(w, fn_param[fi])) return 0;
    }
    (void)equ_get(w, &found);
    if (found) return 1;
    if (isnum(w) || w[0] == '$') return 1;
    if (vfind(w, 0) >= 0) return 1;
    /* Unknown bare word: treat as imm expression (may be 0) if it looks numeric-ish */
    if (w[0] >= '0' && w[0] <= '9') return 1;
    if (w[0] == '-') return 1;
    return 0;
}
static int tasm_imm(const char *s) {
    /* Full expression fold at assemble time: 2+3*4, SIZE+1, $count */
    return eval_expr(s);
}
static void tasm_prn(u64 v) {
    char b[16];
    itoa_s((int)v, b);
    eko(b);
}
static void tpl_bind2(u64 v, const char *name) {
    char b[16];
    if (!name || !name[0]) return;
    itoa_s((int)v, b);
    set_text(name, b);
}
/* Helper calls are normal C calls. They may change any register.
   Push every general register except rsp, set the arguments from those
   saved values, call, then pop them back. keep_rax leaves a return value. */
static const int save_regs[15] = {0, 1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
static void emit_push_r(int reg) {
    if (reg >= 8) emit(0x41);
    emit((u8)(0x50 + (reg & 7)));
}
static void emit_pop_r(int reg) {
    if (reg >= 8) emit(0x41);
    emit((u8)(0x58 + (reg & 7)));
}
static void emit_save_gprs(void) {
    int i;
    for (i = 0; i < 15; i++) emit_push_r(save_regs[i]);
}
static void emit_restore_gprs(int keep_rax) {
    int i;
    for (i = 14; i >= 0; i--) {
        if (keep_rax && save_regs[i] == 0) {
            emit(0x48);
            emit(0x83);
            emit(0xc4);
            emit(8); /* drop saved rax; the call's result stays */
        } else emit_pop_r(save_regs[i]);
    }
}
static int saved_disp(int reg) {
    int i;
    for (i = 0; i < 15; i++)
        if (save_regs[i] == reg) return (14 - i) * 8;
    return -1;
}
/* After emit_save_gprs, copy a saved register (or the old rsp) into dst. */
static void emit_mov_from_saved(int dst, int src) {
    int disp;
    u8 rex = 0x48;
    if (dst >= 8) rex |= 4;
    if (src == 4) {
        emit(rex);
        emit(0x8d); /* lea dst, [rsp+120] */
        emit((u8)(0x44 | ((dst & 7) << 3)));
        emit(0x24);
        emit(120);
        return;
    }
    disp = saved_disp(src);
    if (disp < 0) disp = 0;
    emit(rex);
    emit(0x8b);
    emit((u8)(0x44 | ((dst & 7) << 3)));
    emit(0x24);
    emit((u8)disp);
}
static void emit_call_saved(u64 fn, int keep_rax) {
    emit_mov_imm(0, fn);
    emit(0xff);
    emit(0xd0); /* call rax */
    emit_restore_gprs(keep_rax);
}
static void tasm_call2(void (*fn)(u64, const char *), int reg, const char *s) {
    u8 *dst;
    int n = 0;
    dst = (u8 *)strbase;
    while (s[n] && n < 60) {
        dst[n] = (u8)s[n];
        n++;
    }
    dst[n] = 0;
    strbase += (u64)(n + 8) & ~(u64)7;
    emit_save_gprs();
    emit_mov_from_saved(7, reg);
    emit_mov_imm(6, (u64)dst);
    emit_call_saved((u64)fn, 0);
}
static void tasm_call1(void (*fn)(u64), int reg) {
    emit_save_gprs();
    emit_mov_from_saved(7, reg);
    emit_call_saved((u64)fn, 0);
}
static void tasm_call0(void (*fn)(void)) {
    emit_save_gprs();
    emit_call_saved((u64)(void *)fn, 0);
}
static void tasm_call2abs(void (*fn)(u64, u64), u64 a, u64 b) {
    emit_save_gprs();
    emit_mov_imm(7, a);
    emit_mov_imm(6, b);
    emit_call_saved((u64)(void *)fn, 0);
}
/* Emit call fb_roundbox(x,y,w,h,rad,color) — HomeDesk curved blit from tasm. */
static void tasm_emit_roundbox(u64 x, u64 y, u64 w, u64 h, u64 rad, u64 color) {
    emit_save_gprs();
    emit_mov_imm(7, x);   /* rdi */
    emit_mov_imm(6, y);   /* rsi */
    emit_mov_imm(2, w);   /* rdx */
    emit_mov_imm(1, h);   /* rcx */
    emit_mov_imm(8, rad); /* r8 */
    emit_mov_imm(9, color); /* r9 */
    emit_call_saved((u64)(void *)fb_roundbox, 0);
}
/* Emit call os_fb_mode_ex(pw,ph,vw,vh) — any aspect, tiny→8K. */
static void tasm_emit_fbmode(u64 pw, u64 ph, u64 vw, u64 vh) {
    emit_save_gprs();
    emit_mov_imm(7, pw);
    emit_mov_imm(6, ph);
    emit_mov_imm(2, vw);
    emit_mov_imm(1, vh);
    emit_call_saved((u64)(void *)os_fb_mode_ex, 0);
}
/* Emit call os_fb_jit_compile — bake present binary for current mode. */
static void tasm_emit_fbjit(void) {
    emit_save_gprs();
    emit_call_saved((u64)(void *)os_fb_jit_compile, 0);
}
/* Runtime helpers for tasm clock / CMOS */
static void tasm_clock_set_s(u64 p) {
    if (!p) return;
    if (!time_set((const char *)p)) last_ok = 0;
    else {
        char face[80], clock[96];
        time_face(face, 80);
        eko(face);
        time_clock(clock, 96);
        eko(clock);
    }
}
static void tasm_cmos_w2(u64 reg, u64 val) {
    cmos_write((int)reg, (int)val);
}
static u64 tasm_cmos_r1(u64 reg) {
    return (u64)(unsigned)cmos_read((int)reg);
}
static void tasm_time_show(void) {
    char face[80], clock[96];
    time_face(face, 80);
    eko(face);
    time_clock(clock, 96);
    eko(clock);
}
static void tasm_emit_str_call1(void (*fn)(u64), const char *s) {
    u64 p;
    int n = 0;
    u8 *dst;
    skipsp(&s);
    dst = (u8 *)strbase;
    while (s[n] && n < 120) {
        dst[n] = (u8)s[n];
        n++;
    }
    dst[n] = 0;
    strbase += (u64)(n + 8) & ~(u64)7;
    p = (u64)dst;
    emit_save_gprs();
    emit_mov_imm(7, p);
    emit_call_saved((u64)(void *)fn, 0);
}

static int reg_of(const char *n) {
    int i;
    if (streq(n, "rax")) return 0;
    if (streq(n, "rcx")) return 1;
    if (streq(n, "rdx")) return 2;
    if (streq(n, "rbx")) return 3;
    if (streq(n, "rsp")) return 4;
    if (streq(n, "rbp")) return 5;
    if (streq(n, "rsi")) return 6;
    if (streq(n, "rdi")) return 7;
    if (streq(n, "r8")) return 8;
    if (streq(n, "r9")) return 9;
    if (streq(n, "r10")) return 10;
    if (streq(n, "r11")) return 11;
    if (streq(n, "r12")) return 12;
    if (streq(n, "r13")) return 13;
    if (streq(n, "r14")) return 14;
    if (streq(n, "r15")) return 15;
    for (i = 0; i < fn_param_n; i++)
        if (streq(n, fn_param[i])) return fn_arg_reg[i];
    return 8 + (vfind(n, 1) & 7);
}
/* call name [a, b, c] — load args into rdi,rsi,rdx,rcx,r8,r9 then call. */
static void tasm_call_args(const char *rest) {
    char nm[32], arg[64];
    const char *t = rest;
    int k = 0, ai = 0, at;
    while (*t && *t != ' ' && *t != ',' && k < 31) nm[k++] = *t++;
    nm[k] = 0;
    while (*t == ' ') t++;
    while (*t && ai < 6) {
        while (*t == ' ' || *t == ',') t++;
        if (!*t) break;
        k = 0;
        while (*t && *t != ',' && k < 63) arg[k++] = *t++;
        while (k > 0 && arg[k - 1] == ' ') k--;
        arg[k] = 0;
        if (!arg[0]) break;
        if (tasm_is_imm(arg)) emit_mov_imm(fn_arg_reg[ai], (u64)tasm_imm(arg));
        else emit_rr(0x89, reg_of(arg), fn_arg_reg[ai]);
        ai++;
        if (*t == ',') t++;
    }
    emit(0xe8);
    at = alen;
    emit32(0);
    tasm_fixup(at, nm);
}

static void tasm_eko(const char *s) {
    u64 p;
    int n = 0;
    u8 *dst;
    skipsp(&s);
    dst = (u8 *)(strbase);
    while (s[n] && n < 120) {
        dst[n] = (u8)s[n];
        n++;
    }
    dst[n] = 0;
    strbase += (u64)(n + 8) & ~(u64)7;
    emit_save_gprs();
    emit_mov_imm(7, (u64)dst); /* rdi = str */
    emit_call_saved((u64)(void *)eko, 0);
}
/* Expand $vars / known TPL values into the assembler text before emit. */
static void tasm_expand_src(const char *in, char *out, int cap) {
    int n = 0;
    if (!in) in = "";
    while (*in && n + 1 < cap) {
        if (*in == '$') {
            char nm[32];
            int k = 0, id;
            const char *t;
            in++;
            while (((*in >= 'A' && *in <= 'Z') || (*in >= 'a' && *in <= 'z') ||
                    (*in >= '0' && *in <= '9') || *in == '_' || *in == '#' || *in == '*') &&
                   k < 31) {
                nm[k++] = *in++;
            }
            nm[k] = 0;
            if (nm[0] == '#' || nm[0] == '*') {
                id = vfind(nm, 0);
            } else id = vfind(nm, 0);
            if (id >= 0) {
                t = vtext[id];
                while (*t && n + 1 < cap) out[n++] = *t++;
            } else {
                /* unresolved $name → 0 at assemble time */
                if (n + 1 < cap) out[n++] = '0';
            }
            continue;
        }
        out[n++] = *in++;
    }
    out[n] = 0;
}

static void tasm_emit_width_mask(int reg) {
    /* AND reg with width mask for 8/16/32 compatibility layer.
       The mask lives in a scratch register that is pushed and popped. */
    u64 m = tasm_width_mask();
    int tmp = (reg == 2) ? 1 : 2;
    if (m == ~0ull) return;
    emit_push_r(tmp);
    emit_mov_imm(tmp, m);
    emit_rr(0x21, tmp, reg);
    emit_pop_r(tmp);
}
static void tasm_emit_beep(u64 hz, u64 ms) {
    emit_save_gprs();
    emit_mov_imm(7, hz);
    emit_mov_imm(6, ms);
    emit_call_saved((u64)(void *)sound_beep, 0);
}
static void tasm_emit_subpx(const char *name) {
    /* call os_fb_subpx_set(name) — copy name to strbase */
    u8 *dst = (u8 *)strbase;
    int n = 0;
    if (!name) name = "rgb";
    while (name[n] && n < 31) {
        dst[n] = (u8)name[n];
        n++;
    }
    dst[n] = 0;
    strbase += (u64)(n + 8) & ~(u64)7;
    emit_save_gprs();
    emit_mov_imm(7, (u64)dst);
    emit_call_saved((u64)(void *)os_fb_subpx_set, 0);
}

static void tasm_run(const char *src) {
    char *exp = (char *)0x31a000UL;
    const char *p;
    char line[MAXC], cmd[32], rest[MAXC];
    /* kind: 0=until 1=loop 2=for 3=fn */
    int i, r, loop_at[8], loop_patch[8], loop_kind[8], loop_reg[8], nloop = 0;
    int bad = 0;
    tasm_expand_src(src, exp, 4096);
    p = exp;
    if (!tasm_stream_base[0]) tasm_streams_init();
    tasm_select_stream(tasm_stream_cur);
    alen = 0; /* fresh assemble into current stream */
    strbase = 0x318000UL;
    lbl_n = 0;
    fix_n = 0;
    fn_param_n = 0;
    equ_n = 0;
    while (*p) {
        i = 0;
        while (*p && *p != '\n' && i < MAXC - 1) line[i++] = *p++;
        if (*p == '\n') p++;
        line[i] = 0;
        i = 0;
        while (line[i] == ' ') i++;
        if (!line[i] || line[i] == '#' || startswith(line + i, "rem")) continue;
        cmd[0] = 0;
        r = 0;
        while (line[i] && line[i] != ' ' && r < 31) cmd[r++] = line[i++];
        cmd[r] = 0;
        while (line[i] == ' ') i++;
        r = 0;
        while (line[i] && r < MAXC - 1) rest[r++] = line[i++];
        rest[r] = 0;
        if (cmd[0] == ':') tasm_bind(cmd + 1);
        else if (streq(cmd, "equ") || streq(cmd, "define")) {
            /* Assemble-time constant: equ SIZE 8  or  equ SIZE = 2*4 */
            char nm[32];
            const char *t = rest;
            int k = 0;
            while (*t && *t != ' ' && *t != '=' && k < 31) nm[k++] = *t++;
            nm[k] = 0;
            while (*t == ' ' || *t == '=') t++;
            if (nm[0] && *t) equ_set(nm, tasm_imm(t));
            else {
                last_ok = 0;
                eko("equ name expr");
            }
        } else if (streq(cmd, "eko") || streq(cmd, "echo") || streq(cmd, "say")) tasm_eko(rest);
        else if (streq(cmd, "prn")) tasm_call1(tasm_prn, reg_of(rest[0] ? rest : "rax"));
        else if (streq(cmd, "bind")) tasm_call2(tpl_bind2, 0, rest);
        else if (streq(cmd, "cmp")) {
            char da[32], sb[64];
            int rd, rs;
            if (tasm_parse2(rest, da, sb)) {
                rd = reg_of(da);
                if (tasm_is_imm(sb)) emit_cmp_imm(rd, tasm_imm(sb));
                else {
                    rs = reg_of(sb);
                    emit_rr(0x39, rs, rd);
                }
            }
        } else if (streq(cmd, "je")) tasm_jcc(0, rest);
        else if (streq(cmd, "jne")) tasm_jcc(1, rest);
        else if (streq(cmd, "jmp")) tasm_jcc(2, rest);
        else if (streq(cmd, "jl")) tasm_jcc(3, rest);
        else if (streq(cmd, "jge")) tasm_jcc(4, rest);
        else if (streq(cmd, "jle")) tasm_jcc(5, rest);
        else if (streq(cmd, "jg")) tasm_jcc(6, rest);
        else if (streq(cmd, "ja")) tasm_jcc(7, rest);
        else if (streq(cmd, "jbe")) tasm_jcc(8, rest);
        else if (streq(cmd, "inc")) emit_inc(reg_of(rest[0] ? rest : "rax"));
        else if (streq(cmd, "dec")) {
            r = reg_of(rest[0] ? rest : "rax");
            emit_add_imm(r, -1);
        } else if (streq(cmd, "not")) emit_not(reg_of(rest[0] ? rest : "rax"));
        else if (streq(cmd, "neg")) emit_neg(reg_of(rest[0] ? rest : "rax"));
        else if (streq(cmd, "sleep")) sleep_ms((unsigned)tasm_imm(rest) * 1000);
        else if (streq(cmd, "sound") || streq(cmd, "headphone") || streq(cmd, "phones")) {
            /* Emit runtime toggle so JIT code can enable/disable headphone output */
            if (word_is(rest, "on") || streq(rest, "on")) {
                emit_save_gprs();
                emit_mov_imm(7, 1);
                emit_call_saved((u64)(void *)sound_set, 0);
            } else if (word_is(rest, "off") || streq(rest, "off")) {
                emit_save_gprs();
                emit_mov_imm(7, 0);
                emit_call_saved((u64)(void *)sound_set, 0);
            } else if (word_is(rest, "toggle") || streq(rest, "toggle")) {
                sound_set(!sound_get());
            } else {
                last_ok = 0;
                eko("sound on|off|toggle");
            }
        } else if (streq(cmd, "beep") || streq(cmd, "spk")) {
            char ha[32], ma[32];
            unsigned hz = 880, ms = 120;
            const char *t = rest;
            int k = 0;
            while (*t && *t != ' ' && k < 31) ha[k++] = *t++;
            ha[k] = 0;
            while (*t == ' ') t++;
            k = 0;
            while (*t && *t != ' ' && k < 31) ma[k++] = *t++;
            ma[k] = 0;
            if (ha[0]) hz = (unsigned)tasm_imm(ha);
            if (ma[0]) ms = (unsigned)tasm_imm(ma);
            emit_save_gprs();
            emit_mov_imm(7, (u64)hz);
            emit_mov_imm(6, (u64)ms);
            emit_call_saved((u64)(void *)sound_beep, 0);
        } else if (streq(cmd, "tone") || streq(cmd, "note")) {
            /* alias: tone hz ms — same as beep, sound-capable JIT */
            char ha[32], ma[32];
            unsigned hz = 440, ms = 200;
            const char *t = rest;
            int k = 0;
            while (*t && *t != ' ' && k < 31) ha[k++] = *t++;
            ha[k] = 0;
            while (*t == ' ') t++;
            k = 0;
            while (*t && *t != ' ' && k < 31) ma[k++] = *t++;
            ma[k] = 0;
            if (ha[0]) hz = (unsigned)tasm_imm(ha);
            if (ma[0]) ms = (unsigned)tasm_imm(ma);
            tasm_emit_beep(hz, ms);
        } else if (streq(cmd, "stream")) {
            /* stream N [8|16|32|64] | stream use N | stream mix on|off | stream run [N|all] */
            char a[24], b[24];
            const char *t = rest;
            int k = 0, id, w;
            while (*t && *t != ' ' && k < 23) a[k++] = *t++;
            a[k] = 0;
            while (*t == ' ') t++;
            k = 0;
            while (*t && *t != ' ' && k < 23) b[k++] = *t++;
            b[k] = 0;
            if (streq(a, "mix")) {
                tasm_mix = (b[0] == '0' || streq(b, "off")) ? 0 : 1;
            } else if (streq(a, "use") || streq(a, "sel") || streq(a, "select")) {
                tasm_commit_stream();
                id = b[0] ? tasm_imm(b) : 0;
                tasm_select_stream(id);
                alen = tasm_stream_len[tasm_stream_cur];
            } else if (streq(a, "run")) {
                /* assemble-time: remember to run after; handled at end via flag in rest */
                /* For simplicity run immediately other streams' existing code */
                int s;
                tasm_commit_stream();
                emit_ret();
                tasm_commit_stream();
                if (streq(b, "all") || !b[0]) {
                    for (s = 0; s < TASM_NSTREAM; s++) {
                        if (tasm_stream_len[s] > 1)
                            __asm__ volatile("call *%0"
                                             :
                                             : "r"(tasm_stream_base[s])
                                             : "rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9",
                                               "r10", "r11", "memory");
                    }
                } else {
                    s = tasm_imm(b);
                    if (s >= 0 && s < TASM_NSTREAM && tasm_stream_len[s] > 1)
                        __asm__ volatile("call *%0"
                                         :
                                         : "r"(tasm_stream_base[s])
                                         : "rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10",
                                           "r11", "memory");
                }
                /* continue assembling current stream after a fresh entry */
                tasm_select_stream(tasm_stream_cur);
                alen = 0;
            } else {
                /* stream N [width] */
                tasm_commit_stream();
                id = a[0] ? tasm_imm(a) : 0;
                tasm_select_stream(id);
                alen = 0;
                if (b[0]) {
                    w = tasm_imm(b);
                    if (w == 8 || w == 16 || w == 32 || w == 64) {
                        tasm_width = w;
                        tasm_stream_width[tasm_stream_cur] = w;
                    }
                }
            }
        } else if (streq(cmd, "width") || streq(cmd, "bits")) {
            int w = tasm_imm(rest[0] ? rest : "64");
            if (w == 8 || w == 16 || w == 32 || w == 64) {
                tasm_width = w;
                tasm_stream_width[tasm_stream_cur] = w;
            } else {
                last_ok = 0;
                eko("width 8|16|32|64");
            }
        } else if (streq(cmd, "mov8") || streq(cmd, "mov16") || streq(cmd, "mov32") ||
                   streq(cmd, "mov64")) {
            char da[32], sb[64];
            int save = tasm_width, rg;
            if (cmd[3] == '8') tasm_width = 8;
            else if (cmd[3] == '1') tasm_width = 16;
            else if (cmd[3] == '3') tasm_width = 32;
            else tasm_width = 64;
            if (!tasm_parse2(rest, da, sb)) {
                last_ok = 0;
                eko("movN dst, src");
            } else {
                rg = reg_of(da);
                if (tasm_is_imm(sb)) emit_mov_imm(rg, (u64)tasm_imm(sb));
                else emit_rr(0x89, reg_of(sb), rg);
                tasm_emit_width_mask(rg);
            }
            tasm_width = save;
        } else if (streq(cmd, "subpx") || streq(cmd, "subpixel") || streq(cmd, "display") ||
                   streq(cmd, "gui")) {
            /* High-level subpixel / display module */
            char a[32], b[32];
            const char *t = rest;
            int k = 0;
            while (*t && *t != ' ' && k < 31) a[k++] = *t++;
            a[k] = 0;
            while (*t == ' ') t++;
            k = 0;
            while (*t && *t != ' ' && k < 31) b[k++] = *t++;
            b[k] = 0;
            if (!a[0] || streq(a, "mode")) {
                tasm_emit_subpx(b[0] ? b : "rgb");
            } else if (streq(a, "alpha")) {
                emit_save_gprs();
                emit_mov_imm(7, (u64)tasm_imm(b[0] ? b : "1000"));
                emit_call_saved((u64)(void *)os_fb_subpx_alpha, 0);
            } else if (streq(a, "off") || streq(a, "rgb") || streq(a, "bgr") || streq(a, "rgbw") ||
                       streq(a, "pentile") || streq(a, "vstripe") || streq(a, "bayer") ||
                       streq(a, "delta") || streq(a, "quad") || streq(a, "single") ||
                       streq(a, "on")) {
                tasm_emit_subpx(a);
            } else {
                tasm_emit_subpx(a);
            }
        } else if (streq(cmd, "pixsub") || streq(cmd, "pixelsub") || streq(cmd, "dot")) {
            /* pixsub x_milli y_milli color [op_milli] — subpixel AA plot */
            char a[24], b[24], c[24], d[24];
            const char *p = rest;
            int i = 0;
            while (*p == ' ') p++;
            while (*p && *p != ' ' && i + 1 < 24) a[i++] = *p++;
            a[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) b[i++] = *p++;
            b[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) c[i++] = *p++;
            c[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) d[i++] = *p++;
            d[i] = 0;
            if (!a[0] || !b[0]) eko("pixsub x_m y_m color [op]");
            else {
                emit_mov_imm(7, (u64)tasm_imm(a));
                emit_mov_imm(6, (u64)tasm_imm(b));
                emit_mov_imm(2, c[0] ? (u64)tasm_imm(c) : 0xffffffull);
                emit_save_gprs();
                emit_mov_imm(1, d[0] ? (u64)tasm_imm(d) : 1000ull);
                emit_call_saved((u64)(void *)os_fb_pixel_sub, 0);
            }
        } else if (streq(cmd, "time") || streq(cmd, "date") || streq(cmd, "clock")) {
            /* High-level CMOS clock from tasm (same parser as shell time set) */
            const char *t = rest;
            skipsp(&t);
            if (!*t || word_is(t, "show") || word_is(t, "now") || word_is(t, "get")) {
                tasm_call0(tasm_time_show);
            } else if (word_is(t, "set") || word_is(t, "input")) {
                while (*t && *t != ' ') t++;
                skipsp(&t);
                if (!*t) {
                    last_ok = 0;
                    eko("time set YYYY-MM-DD HH:MM:SS");
                } else tasm_emit_str_call1(tasm_clock_set_s, t);
            } else {
                /* bare: time 2026-12-10 15:01:00  or  clock 15:01:00 */
                tasm_emit_str_call1(tasm_clock_set_s, t);
            }
        } else if (streq(cmd, "cmos_w") || streq(cmd, "cmosw")) {
            char da[32], sb[64];
            if (!tasm_parse2(rest, da, sb)) {
                last_ok = 0;
                eko("cmos_w reg, val");
            } else tasm_call2abs(tasm_cmos_w2, (u64)tasm_imm(da), (u64)tasm_imm(sb));
        } else if (streq(cmd, "cmos_r") || streq(cmd, "cmosr")) {
            /* cmos_r reg → rax. Restore every register except that result. */
            emit_save_gprs();
            emit_mov_imm(7, (u64)tasm_imm(rest[0] ? rest : "0"));
            emit_call_saved((u64)(void *)tasm_cmos_r1, 1);
        } else if (streq(cmd, "halt") || streq(cmd, "ret")) emit_ret();
        else if (streq(cmd, "roundbox") || streq(cmd, "rbox")) {
            /* roundbox x y w h rad color — curved window blit (bones.S machine code) */
            char a[24], b[24], c[24], d[24], e[24], f[24];
            const char *p = rest;
            int i = 0;
            while (*p == ' ') p++;
            while (*p && *p != ' ' && i + 1 < 24) a[i++] = *p++;
            a[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) b[i++] = *p++;
            b[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) c[i++] = *p++;
            c[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) d[i++] = *p++;
            d[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) e[i++] = *p++;
            e[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) f[i++] = *p++;
            f[i] = 0;
            if (!a[0] || !b[0] || !c[0] || !d[0]) {
                eko("roundbox x y w h [rad] [color]");
            } else {
                u64 rad = e[0] ? (u64)tasm_imm(e) : 8;
                u64 col = f[0] ? (u64)tasm_imm(f) : 0x00283040ull;
                tasm_emit_roundbox((u64)tasm_imm(a), (u64)tasm_imm(b), (u64)tasm_imm(c),
                                   (u64)tasm_imm(d), rad, col);
            }
        } else if (streq(cmd, "fbpx") || streq(cmd, "fbpixel")) {
            /* fbpx x y color — set addressable pixel (objects mode) */
            char a[24], b[24], c[24];
            const char *p = rest;
            int i = 0;
            while (*p == ' ') p++;
            while (*p && *p != ' ' && i + 1 < 24) a[i++] = *p++;
            a[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) b[i++] = *p++;
            b[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) c[i++] = *p++;
            c[i] = 0;
            if (!a[0] || !b[0]) eko("fbpx x y [color]");
            else {
                emit_save_gprs();
                emit_mov_imm(7, 1); /* rdi = enable objects */
                emit_call_saved((u64)(void *)os_fb_store_set, 0);
                emit_save_gprs();
                emit_mov_imm(7, (u64)tasm_imm(a));
                emit_mov_imm(6, (u64)tasm_imm(b));
                emit_mov_imm(2, c[0] ? (u64)tasm_imm(c) : 0x00ffffffull);
                emit_call_saved((u64)(void *)os_fb_px_set, 0);
            }
        } else if (streq(cmd, "fbmode") || streq(cmd, "fb_mode")) {
            /* fbmode W H [VW VH] — physical + optional virtual canvas */
            char a[24], b[24], c[24], d[24];
            const char *p = rest;
            int i = 0;
            while (*p == ' ') p++;
            while (*p && *p != ' ' && i + 1 < 24) a[i++] = *p++;
            a[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) b[i++] = *p++;
            b[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) c[i++] = *p++;
            c[i] = 0;
            while (*p == ' ') p++;
            i = 0;
            while (*p && *p != ' ' && i + 1 < 24) d[i++] = *p++;
            d[i] = 0;
            if (!a[0] || !b[0]) {
                eko("fbmode W H [VW VH]");
            } else {
                u64 pw = (u64)tasm_imm(a), ph = (u64)tasm_imm(b);
                u64 vw = c[0] ? (u64)tasm_imm(c) : pw;
                u64 vh = d[0] ? (u64)tasm_imm(d) : ph;
                tasm_emit_fbmode(pw, ph, vw, vh);
                /* auto-bake present after mode for speed */
                tasm_emit_fbjit();
            }
        } else if (streq(cmd, "fbjit") || streq(cmd, "fb_compile") || streq(cmd, "fbcompile")) {
            tasm_emit_fbjit();
        }
        else if (streq(cmd, "call")) tasm_call_args(rest);
        else if ((streq(cmd, "fn") || streq(cmd, "function")) && nloop < 8) {
            char nm[32];
            int k = 0;
            const char *t = rest;
            fn_param_n = 0;
            while (*t && *t != ' ' && *t != '(' && k < 31) nm[k++] = *t++;
            nm[k] = 0;
            while (*t == ' ') t++;
            if (*t == '(') t++;
            while (*t && *t != ')' && fn_param_n < 6) {
                k = 0;
                while (*t == ' ' || *t == ',') t++;
                if (*t == ')' || !*t) break;
                while (*t && *t != ',' && *t != ')' && *t != ' ' && k < 15)
                    fn_param[fn_param_n][k++] = *t++;
                fn_param[fn_param_n][k] = 0;
                while (*t == ' ') t++;
                if (*t == ',') t++;
                if (fn_param[fn_param_n][0]) fn_param_n++;
            }
            if (*t == ')') t++;
            while (*t == ' ') t++;
            /* also: fn add a b  (space-separated, no parens) */
            while (*t && fn_param_n < 6) {
                k = 0;
                while (*t && *t != ' ' && k < 15) fn_param[fn_param_n][k++] = *t++;
                fn_param[fn_param_n][k] = 0;
                while (*t == ' ') t++;
                if (fn_param[fn_param_n][0]) fn_param_n++;
                else break;
            }
            emit(0xe9);
            loop_patch[nloop] = alen;
            emit32(0);
            if (nm[0]) tasm_bind(nm);
            loop_kind[nloop] = 3;
            loop_at[nloop] = 0;
            loop_reg[nloop] = 0;
            nloop++;
        } else if (streq(cmd, "end") && nloop) {
            int kind;
            nloop--;
            kind = loop_kind[nloop];
            if (kind == 3) {
                emit_ret();
                patch_rel(loop_patch[nloop], alen);
                fn_param_n = 0;
            } else if (kind == 2) {
                emit_inc(loop_reg[nloop]);
                emit(0xe9);
                emit32((u32)(loop_at[nloop] - (alen + 4)));
                patch_rel(loop_patch[nloop], alen);
            } else if (kind == 1) {
                emit_add_imm(1, -1); /* dec rcx */
                emit(0xe9);
                emit32((u32)(loop_at[nloop] - (alen + 4)));
                patch_rel(loop_patch[nloop], alen);
            } else {
                emit(0xe9);
                emit32((u32)(loop_at[nloop] - (alen + 4)));
                patch_rel(loop_patch[nloop], alen);
            }
        } else if (streq(cmd, "for") && nloop < 8) {
            /* for reg = start to end   OR   for n  (rcx countdown) */
            char da[32], mid[32], sb[64];
            int a = 0, start_v, end_v, rg;
            const char *t = rest;
            while (*t && *t != ' ' && *t != '=' && a < 31) da[a++] = *t++;
            da[a] = 0;
            skipsp(&t);
            if (*t == '=') {
                t++;
                skipsp(&t);
                a = 0;
                while (*t && *t != ' ' && a < 31) mid[a++] = *t++;
                mid[a] = 0;
                skipsp(&t);
                if (word_is(t, "to") || word_is(t, "..")) {
                    while (*t && *t != ' ') t++;
                    skipsp(&t);
                }
                a = 0;
                while (*t && a < 63) sb[a++] = *t++;
                sb[a] = 0;
                rg = reg_of(da);
                start_v = tasm_imm(mid);
                end_v = tasm_imm(sb);
                emit_mov_imm(rg, (u64)start_v);
                loop_at[nloop] = alen;
                emit_cmp_imm(rg, end_v);
                emit(0x0f);
                emit(0x8f); /* jg exit when reg > end */
                loop_patch[nloop] = alen;
                emit32(0);
                loop_kind[nloop] = 2;
                loop_reg[nloop] = rg;
                nloop++;
            } else {
                /* for n  — same as loop n with auto-dec */
                emit_mov_imm(1, (u64)tasm_imm(rest));
                loop_at[nloop] = alen;
                emit_cmp_imm(1, 0);
                emit(0x0f);
                emit(0x8e); /* jle */
                loop_patch[nloop] = alen;
                emit32(0);
                loop_kind[nloop] = 1;
                loop_reg[nloop] = 1;
                nloop++;
            }
        } else if (streq(cmd, "until") || streq(cmd, "loop")) {
            char left[64], op[8], right[64];
            int a = 0, b = 0, rg;
            const char *t = rest;
            if (nloop >= 8) continue;
            if (streq(cmd, "loop")) {
                emit_mov_imm(1, (u64)tasm_imm(rest)); /* rcx = n */
                loop_at[nloop] = alen;
                emit_cmp_imm(1, 0);
                emit(0x0f);
                emit(0x8e); /* jle */
                loop_patch[nloop] = alen;
                emit32(0);
                loop_kind[nloop] = 1;
                loop_reg[nloop] = 1;
                nloop++;
                continue;
            }
            while (*t && *t != ' ' && a < 63) left[a++] = *t++;
            left[a] = 0;
            skipsp(&t);
            a = 0;
            while (*t && *t != ' ' && a < 7) op[a++] = *t++;
            op[a] = 0;
            skipsp(&t);
            a = 0;
            while (*t && a < 63) right[a++] = *t++;
            right[a] = 0;
            rg = reg_of(left);
            b = tasm_imm(right);
            loop_at[nloop] = alen;
            emit_cmp_imm(rg, b);
            emit(0x0f);
            emit(0x84); /* je end for until == */
            loop_patch[nloop] = alen;
            emit32(0);
            loop_kind[nloop] = 0;
            loop_reg[nloop] = rg;
            nloop++;
        } else if (rest[0] == '=' || (rest[0] == ' ' && rest[1] == '=')) {
            /* rax = 3  or  n = 2+3*4 — folded at assemble time */
            const char *t = rest;
            while (*t && *t != '=') t++;
            if (*t == '=') t++;
            skipsp(&t);
            emit_mov_imm(reg_of(cmd), (u64)tasm_imm(t));
        } else if (streq(cmd, "set")) {
            char nm[32], num[32];
            const char *t = rest;
            int k = 0, v;
            while (*t && *t != '=' && *t != ' ' && k < 31) nm[k++] = *t++;
            nm[k] = 0;
            while (*t && *t != '=') t++;
            if (*t == '=') t++;
            skipsp(&t);
            v = tasm_imm(t);
            itoa_s(v, num);
            if (nm[0]) set_text(nm, num);
            emit_mov_imm(reg_of(nm), (u64)v);
        } else if (streq(cmd, "math")) {
            /* assemble-time fold: math 2 + 3 → mov rax, 5 */
            emit_mov_imm(0, (u64)tasm_imm(rest));
        } else if (streq(cmd, "mov") || streq(cmd, "add") || streq(cmd, "sub") ||
                   streq(cmd, "mul") || streq(cmd, "imul") || streq(cmd, "div") ||
                   streq(cmd, "idiv") || streq(cmd, "mod") || streq(cmd, "and") ||
                   streq(cmd, "or") || streq(cmd, "xor") || streq(cmd, "shl") ||
                   streq(cmd, "shr")) {
            char da[32], sb[64];
            int rd, rs;
            if (tasm_parse2(rest, da, sb)) {
                rd = reg_of(da);
                if (streq(cmd, "mov")) {
                    if (tasm_is_imm(sb)) emit_mov_imm(rd, (u64)tasm_imm(sb));
                    else emit_rr(0x89, reg_of(sb), rd);
                } else if (streq(cmd, "add")) {
                    if (tasm_is_imm(sb)) emit_add_imm32(rd, tasm_imm(sb));
                    else emit_rr(0x01, reg_of(sb), rd);
                } else if (streq(cmd, "sub")) {
                    if (tasm_is_imm(sb)) emit_sub_imm32(rd, tasm_imm(sb));
                    else emit_rr(0x29, reg_of(sb), rd);
                } else if (streq(cmd, "and")) {
                    if (tasm_is_imm(sb)) emit_and_imm32(rd, tasm_imm(sb));
                    else emit_rr(0x21, reg_of(sb), rd);
                } else if (streq(cmd, "or")) {
                    if (tasm_is_imm(sb)) emit_or_imm32(rd, tasm_imm(sb));
                    else emit_rr(0x09, reg_of(sb), rd);
                } else if (streq(cmd, "xor")) {
                    if (tasm_is_imm(sb)) emit_xor_imm32(rd, tasm_imm(sb));
                    else emit_rr(0x31, reg_of(sb), rd);
                } else if (streq(cmd, "mul") || streq(cmd, "imul")) {
                    if (tasm_is_imm(sb)) {
                        emit_mov_imm(2, (u64)tasm_imm(sb)); /* rdx = imm */
                        emit_imul_rr(rd, 2);
                    } else {
                        rs = reg_of(sb);
                        emit_imul_rr(rd, rs);
                    }
                } else if (streq(cmd, "div") || streq(cmd, "idiv") || streq(cmd, "mod")) {
                    if (rd != 0) emit_rr(0x89, rd, 0); /* mov rax, rd */
                    emit_xor_rdx();
                    if (tasm_is_imm(sb)) {
                        emit_mov_imm(1, (u64)tasm_imm(sb)); /* rcx = imm */
                        emit_idiv(1);
                    } else emit_idiv(reg_of(sb));
                    if (streq(cmd, "mod")) emit_rr(0x89, 2, 0); /* mov rax, rdx */
                    if (rd != 0) emit_rr(0x89, 0, rd); /* mov rd, rax */
                } else if (streq(cmd, "shl") || streq(cmd, "shr")) {
                    emit_shift_imm(rd, tasm_imm(sb), streq(cmd, "shr"));
                }
                /* 8/16/32 compatibility mask after ALU/mov */
                tasm_emit_width_mask(rd);
            }
        }
    }
    /* Resolve labels at assemble time — refuse to run with dangling refs */
    for (i = 0; i < fix_n; i++) {
        if (lbl_lookup(fix_nm[i]) < 0) {
            prints("tasm unresolved ");
            eko(fix_nm[i]);
            bad = 1;
        }
    }
    if (nloop) {
        eko("tasm open block");
        bad = 1;
    }
    if (bad) {
        last_ok = 0;
        return;
    }
    emit_ret();
    tasm_commit_stream();
    __asm__ volatile ("call *%0" :: "r"(acode) : "rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "rbx", "r12", "r13", "r14", "r15", "memory");
    /* Optional: also run other streams when mix is on and they have code */
    if (tasm_mix) {
        int s;
        for (s = 0; s < TASM_NSTREAM; s++) {
            if (s == tasm_stream_cur) continue;
            if (tasm_stream_len[s] > 1)
                __asm__ volatile("call *%0"
                                 :
                                 : "r"(tasm_stream_base[s])
                                 : "rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11",
                                   "memory");
        }
    }
}

static int jit_lab;
static int tapp(char *o, int n, int cap, const char *s) {
    if (!s) return n;
    while (*s && n < cap - 1) o[n++] = *s++;
    if (n < cap) o[n] = 0;
    return n;
}
static int has_dollar(const char *s) {
    if (!s) return 0;
    while (*s) {
        if (*s == '$') return 1;
        s++;
    }
    return 0;
}
static int tok_num(const char *s) {
    if (!s || !s[0]) return 0;
    if (*s == '-') s++;
    if (!*s) return 0;
    while (*s) {
        if (*s < '0' || *s > '9') return 0;
        s++;
    }
    return 1;
}
/* 2**3 and 2+3 are the same expressions as 2 ** 3 and 2 + 3. */
static int glue_op(char *left, char *op, char *right) {
    int i = 0, n, k, two;
    if (left[0] == '-') i = 1;
    while (left[i]) {
        char c = left[i];
        two = 0;
        if (c == '*' && left[i + 1] == '*') two = 1;
        else if ((c == '=' || c == '!' || c == '<' || c == '>') && left[i + 1] == '=') two = 1;
        else if (!(c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^' ||
                   c == '<' || c == '>')) {
            i++;
            continue;
        }
        n = two ? 2 : 1;
        if (!left[i + n]) return 0;
        op[0] = left[i];
        op[1] = two ? left[i + 1] : 0;
        op[2] = 0;
        k = 0;
        while (left[i + n + k] && k < 63) {
            right[k] = left[i + n + k];
            k++;
        }
        right[k] = 0;
        left[i] = 0;
        return 1;
    }
    return 0;
}
static int split_expr(const char *s, char *left, char *op, char *right) {
    int i = 0;
    left[0] = 0;
    op[0] = 0;
    right[0] = 0;
    skipsp(&s);
    while (*s && *s != ' ' && i < 63) left[i++] = *s++;
    left[i] = 0;
    skipsp(&s);
    if (!*s) return glue_op(left, op, right);
    i = 0;
    while (*s && *s != ' ' && i < 7) op[i++] = *s++;
    op[i] = 0;
    skipsp(&s);
    i = 0;
    while (*s && i < 63) right[i++] = *s++;
    right[i] = 0;
    return 1;
}
static int tpl_lower_line(const char *line, char *o, int *np, int cap);
static int word_here(const char *s, const char *w) {
    int n = 0;
    while (w[n]) {
        if (s[n] != w[n]) return 0;
        n++;
    }
    return s[n] == 0 || s[n] == ' ';
}
/* Connectors and else stay on the interpreter so one line still chains. */
static int stay_interp(const char *s) {
    static const char *ws[] = {
        "and", "also", "plus", "but", "yet", "otherwise", "nor", "or", "else", 0
    };
    const char *p = s;
    int i;
    if (!s) return 0;
    while (*p) {
        if (p == s || p[-1] == ' ') {
            for (i = 0; ws[i]; i++)
                if (word_here(p, ws[i])) return 1;
        }
        p++;
    }
    return 0;
}
static int lower_arith(char *o, int n, int cap, const char *left, const char *op, const char *right, int store, const char *sname, int print) {
    char folded[16];
    int plus, minus;
    /* A name is a TPL variable. Leave it on the interpreter. */
    if (!tok_num(left) || (op[0] && !tok_num(right))) return -1;
    plus = op[0] == '+' && !op[1];
    minus = op[0] == '-' && !op[1] && right[0] != '-';
    if (plus || minus) {
        n = tapp(o, n, cap, "mov rax, ");
        n = tapp(o, n, cap, left);
        n = tapp(o, n, cap, "\nadd rax, ");
        if (minus) n = tapp(o, n, cap, "-");
        n = tapp(o, n, cap, right);
        n = tapp(o, n, cap, "\n");
    } else if (op[0]) {
        char expr[160];
        int e = 0;
        e = tapp(expr, 0, 160, left);
        e = tapp(expr, e, 160, " ");
        e = tapp(expr, e, 160, op);
        e = tapp(expr, e, 160, " ");
        e = tapp(expr, e, 160, right);
        itoa_s(eval_expr(expr), folded);
        n = tapp(o, n, cap, "mov rax, ");
        n = tapp(o, n, cap, folded);
        n = tapp(o, n, cap, "\n");
    }
    if (store && sname && sname[0]) {
        n = tapp(o, n, cap, "bind ");
        n = tapp(o, n, cap, sname);
        n = tapp(o, n, cap, "\n");
    }
    if (print) n = tapp(o, n, cap, "prn rax\n");
    return n;
}
static int tpl_lower_line(const char *line, char *o, int *np, int cap) {
    char cmd[32], rest[MAXC], left[64], op[8], right[64];
    const char *s = line;
    int i = 0, n;
    skipsp(&s);
    if (!*s || *s == '#') return 1;
    while (*s && *s != ' ' && i < 31) cmd[i++] = *s++;
    cmd[i] = 0;
    skipsp(&s);
    i = 0;
    while (*s && i < MAXC - 1) rest[i++] = *s++;
    rest[i] = 0;
    n = *np;
    if (streq(cmd, "rem")) {
        *np = tapp(o, n, cap, "rem\n");
        return 1;
    }
    if (streq(cmd, "eko") || streq(cmd, "echo") || streq(cmd, "say")) {
        if (has_dollar(rest)) return 0;
        n = tapp(o, n, cap, "eko ");
        n = tapp(o, n, cap, rest);
        *np = tapp(o, n, cap, "\n");
        return 1;
    }
    if (streq(cmd, "set")) {
        char nm[32];
        const char *t = rest;
        int k = 0;
        while (*t && *t != '=' && *t != ' ' && k < 31) nm[k++] = *t++;
        nm[k] = 0;
        while (*t && *t != '=') t++;
        if (*t == '=') t++;
        skipsp(&t);
        if (!nm[0]) return 0;
        if (split_expr(t, left, op, right)) {
            int nn = lower_arith(o, n, cap, left, op, right, 1, nm, 0);
            if (nn < 0) return 0;
            *np = nn;
            return 1;
        }
        n = tapp(o, n, cap, "set ");
        n = tapp(o, n, cap, nm);
        n = tapp(o, n, cap, " = ");
        n = tapp(o, n, cap, t);
        *np = tapp(o, n, cap, "\n");
        return 1;
    }
    if (streq(cmd, "math")) {
        int nn;
        if (!split_expr(rest, left, op, right)) {
            if (!tok_num(rest)) return 0;
            n = tapp(o, n, cap, "mov rax, ");
            n = tapp(o, n, cap, rest);
            n = tapp(o, n, cap, "\nprn rax\n");
            *np = n;
            return 1;
        }
        nn = lower_arith(o, n, cap, left, op, right, 0, 0, 1);
        if (nn < 0) return 0;
        *np = nn;
        return 1;
    }
    if (streq(cmd, "if") || streq(cmd, "when") || streq(cmd, "unless")) {
        char cond[MAXC], body[MAXC], lab[16], num[16];
        int unless = streq(cmd, "unless");
        int ne, use_je, k = 0, base, rv, rl = 0;
        const char *rp = rest ? rest : "";
        while (rp[rl]) rl++;
        /* A long line stays with the interpreter. cut_kw would clip it. */
        if (rl >= MAXC - 1) return 0;
        if (!cut_kw(rest, "then", cond, body) && !cut_kw(rest, "do", cond, body)) return 0;
        if (!split_expr(cond, left, op, right)) return 0;
        ne = op[0] == '!' && op[1] == '=';
        if (!(op[0] == '=' && op[1] == '=') && !ne) return 0;
        if (!tok_num(left) || !tok_num(right)) return 0;
        if (stay_interp(body) || has_dollar(body)) return 0;
        rv = atoi_s(right);
        if (rv < -128 || rv > 127) return 0;
        base = n;
        lab[0] = '_';
        lab[1] = 'i';
        itoa_s(jit_lab++, num);
        while (num[k] && k < 12) {
            lab[2 + k] = num[k];
            k++;
        }
        lab[2 + k] = 0;
        n = tapp(o, n, cap, "mov rax, ");
        n = tapp(o, n, cap, left);
        n = tapp(o, n, cap, "\ncmp rax, ");
        n = tapp(o, n, cap, right);
        n = tapp(o, n, cap, "\n");
        use_je = (ne && !unless) || (!ne && unless);
        n = tapp(o, n, cap, use_je ? "je " : "jne ");
        n = tapp(o, n, cap, lab);
        n = tapp(o, n, cap, "\n");
        *np = n;
        if (body[0] && !tpl_lower_line(body, o, np, cap)) {
            *np = base;
            return 0;
        }
        n = *np;
        n = tapp(o, n, cap, ":");
        n = tapp(o, n, cap, lab);
        *np = tapp(o, n, cap, "\n");
        return 1;
    }
    return 0;
}
static int tpl_try_jit(const char *cmd, const char *rest) {
    char line[MAXC], out[700];
    int n = 0, i = 0, k = 0;
    if (!(streq(cmd, "eko") || streq(cmd, "echo") || streq(cmd, "say") ||
          streq(cmd, "set") || streq(cmd, "math") || streq(cmd, "if") ||
          streq(cmd, "when") || streq(cmd, "unless")))
        return 0;
    while (cmd[i]) {
        if (k >= MAXC - 2) return 0;
        line[k++] = cmd[i++];
    }
    if (rest && rest[0]) {
        int rl = 0;
        while (rest[rl]) rl++;
        if (k + 1 + rl >= MAXC) return 0;
        line[k++] = ' ';
        i = 0;
        while (rest[i]) line[k++] = rest[i++];
    }
    line[k] = 0;
    if (!tpl_lower_line(line, out, &n, 680)) return 0;
    out[n] = 0;
    tasm_run(out);
    return 1;
}
static void make_tasm_name(const char *in, char *out) {
    int i = 0, dot = -1;
    while (in[i] && i < 70) {
        out[i] = in[i];
        if (in[i] == '.') dot = i;
        i++;
    }
    out[i] = 0;
    if (dot >= 0 && out[dot + 1] == 't' && out[dot + 2] == 'p' &&
        out[dot + 3] == 'l' && out[dot + 4] == 0) {
        out[dot + 1] = 't';
        out[dot + 2] = 'a';
        out[dot + 3] = 's';
        out[dot + 4] = 'm';
        out[dot + 5] = 0;
    } else if (i < 70) {
        out[i++] = '.';
        out[i++] = 't';
        out[i++] = 'a';
        out[i++] = 's';
        out[i++] = 'm';
        out[i] = 0;
    }
}
static char jit_list[2048];
static void cmd_compile(const char *rest) {
    u8 *buf = (u8 *)0x500000UL;
    u32 got = 0;
    char spec[80], outn[80];
    int i = 0, n = 0, at = 0, rr;
    while (rest[i] == ' ') i++;
    rest += i;
    i = 0;
    while (rest[i] && rest[i] != ' ' && i < 79) {
        spec[i] = rest[i];
        i++;
    }
    spec[i] = 0;
    if (!spec[0]) {
        last_ok = 0;
        eko("compile file.tpl");
        return;
    }
    rr = ifs_read(spec, buf, 4000, &got);
    if (rr == -2) {
        eko("is a directory");
        last_ok = 0;
        return;
    }
    if (rr) {
        eko("no file");
        last_ok = 0;
        return;
    }
    n = tapp(jit_list, 0, 2048, "rem tpl\n");
    while (at < (int)got && n < 1900) {
        char line[MAXC];
        int k = 0, before = n;
        while (at < (int)got && buf[at] != '\n' && k < MAXC - 1) line[k++] = (char)buf[at++];
        if (at < (int)got && buf[at] == '\n') at++;
        line[k] = 0;
        if (!line[0]) continue;
        if (!tpl_lower_line(line, jit_list, &n, 2048)) {
            n = before;
            n = tapp(jit_list, n, 2048, "rem ");
            n = tapp(jit_list, n, 2048, line);
            n = tapp(jit_list, n, 2048, "\n");
        }
    }
    jit_list[n] = 0;
    make_tasm_name(spec, outn);
    if (ifs_put(outn, jit_list)) {
        last_ok = 0;
        eko("compile fail");
        return;
    }
    eko("ok");
}

static int solo_on;
static int tmpl_run, tmpl_off, tmpl_solo, tmpl_n;
static char tmpl_name[24];
static char tmpl_allow[24][16];

static int tmpl_has(const char *c) {
    int i;
    for (i = 0; i < tmpl_n; i++)
        if (streq(tmpl_allow[i], c)) return 1;
    return 0;
}
static void tmpl_add(const char *c) {
    int i = 0;
    if (!c || !c[0] || tmpl_has(c) || tmpl_n >= 24) return;
    while (c[i] && c[i] != ' ' && i < 15) {
        tmpl_allow[tmpl_n][i] = c[i];
        i++;
    }
    tmpl_allow[tmpl_n][i] = 0;
    if (i && i < 16) tmpl_n++;
}
static void tmpl_defaults(void) {
    tmpl_n = 0;
    tmpl_add("link");
    tmpl_add("tether");
    tmpl_add("clank");
    tmpl_add("png");
    tmpl_add("infhose");
    tmpl_add("house");
    tmpl_add("draw");
    tmpl_add("eko");
    tmpl_add("help");
}
static int tmpl_ok(const char *cmd) {
    if (streq(cmd, "template") || streq(cmd, "solo") || streq(cmd, "help") ||
        streq(cmd, "halt") || streq(cmd, "quit") || streq(cmd, "bye") ||
        streq(cmd, "logout") || streq(cmd, "exit") || streq(cmd, "off") ||
        streq(cmd, "cont") || streq(cmd, "hault") || streq(cmd, "rem") ||
        streq(cmd, "install") || streq(cmd, "part"))
        return 1;
    return tmpl_has(cmd);
}
static void tmpl_save(void) {
    char b[700];
    int n = 0, i, k;
    const char *s;
    s = "name ";
    while (*s && n < 640) b[n++] = *s++;
    s = tmpl_name[0] ? tmpl_name : "-";
    while (*s && n < 660) b[n++] = *s++;
    b[n++] = '\n';
    s = tmpl_off ? "off 1\n" : "off 0\n";
    while (*s && n < 680) b[n++] = *s++;
    s = tmpl_solo ? "solo 1\n" : "solo 0\n";
    while (*s && n < 690) b[n++] = *s++;
    for (i = 0; i < tmpl_n && n < 640; i++) {
        s = "allow ";
        while (*s && n < 660) b[n++] = *s++;
        for (k = 0; tmpl_allow[i][k] && n < 680; k++) b[n++] = tmpl_allow[i][k];
        b[n++] = '\n';
    }
    b[n] = 0;
    if (ifs_put("template.cfg", b)) {
        last_ok = 0;
        eko("template save fail");
    }
}
static void tmpl_load(void) {
    u8 *buf = (u8 *)0x500000UL;
    u32 got = 0, at = 0;
    tmpl_n = 0;
    tmpl_name[0] = 0;
    tmpl_off = 0;
    tmpl_solo = 0;
    tmpl_run = 0;
    solo_on = 0;
    if (ifs_read("template.cfg", buf, 2000, &got)) return;
    if (got < 2000) buf[got] = 0;
    while (at < got) {
        char line[48], a[16], b[24];
        int k = 0, i = 0, j = 0;
        const char *s;
        while (at < got && buf[at] != '\n' && k < 47) line[k++] = (char)buf[at++];
        if (at < got && buf[at] == '\n') at++;
        line[k] = 0;
        s = line;
        while (*s == ' ') s++;
        while (*s && *s != ' ' && i < 15) a[i++] = *s++;
        a[i] = 0;
        while (*s == ' ') s++;
        while (*s && *s != ' ' && j < 23) b[j++] = *s++;
        b[j] = 0;
        if (streq(a, "name")) {
            i = 0;
            while (b[i] && i < 23) {
                tmpl_name[i] = b[i];
                i++;
            }
            tmpl_name[i] = 0;
            if (streq(tmpl_name, "-")) tmpl_name[0] = 0;
        } else if (streq(a, "off")) tmpl_off = b[0] == '1';
        else if (streq(a, "solo")) tmpl_solo = b[0] == '1';
        else if (streq(a, "allow")) tmpl_add(b);
    }
}
static void seed_os_files(void) {
    u32 n = 0;
    ifs_mkdir("scripts");
    ifs_mkdir("/users");
    if (ifs_stat("tether.tpl", &n))
        ifs_put("tether.tpl",
            "rem tether.tpl\n"
            "rem pure tpl. the phone protocol stays on the phone.\n"
            "eko tether\n"
            "link on then link\n");
    n = 0;
    if (ifs_stat("template.cfg", &n))
        ifs_put("template.cfg",
            "name work\n"
            "off 0\n"
            "solo 0\n"
            "allow link\n"
            "allow tether\n"
            "allow clank\n"
            "allow png\n"
            "allow infhose\n"
            "allow house\n"
            "allow draw\n"
            "allow eko\n"
            "allow help\n");
    n = 0;
    if (ifs_stat("scripts/mix.tpl", &n))
        ifs_put("scripts/mix.tpl",
            "rem mixed TPL + tasm — run mix   or   run scripts/mix.tpl\n"
            "eko hello from tpl\n"
            "mov rax, 6\n"
            "mul rax, 7\n"
            "prn rax\n"
            "tasm\n"
            "mov rbx, 1\n"
            "add rax, rbx\n"
            "prn rax\n"
            "end\n"
            "eko done\n");
}
static void cmd_solo(const char *rest) {
    if (rest && streq(rest, "off")) {
        solo_on = 0;
        eko("solo off");
        return;
    }
    solo_on = 1;
    eko("solo on");
}
static void cmd_template(const char *rest) {
    char w[32];
    const char *p = rest ? rest : "";
    int i = 0, k;
    while (*p == ' ') p++;
    while (*p && *p != ' ' && i < 31) w[i++] = *p++;
    w[i] = 0;
    while (*p == ' ') p++;
    /* Mind-effect color templates (also: theme / scheme / mood / feel) */
    if (w[0] && (streq(w, "colors") || streq(w, "moods") || streq(w, "palette") ||
                 streq(w, "feel") || streq(w, "mood"))) {
        cmd_theme(streq(w, "colors") || streq(w, "moods") || streq(w, "palette") ? "list" : p);
        return;
    }
    if (w[0] && theme_set_scheme(w)) {
        eko(theme_name);
        return;
    }
    if (!w[0]) {
        if (tmpl_name[0]) {
            prints("template ");
            eko(tmpl_name);
        } else eko("template none");
        eko(tmpl_off ? "template off" : "template on");
        eko(tmpl_run ? "template run" : "template idle");
        eko(solo_on ? "solo on" : "solo off");
        for (k = 0; k < tmpl_n; k++) {
            prints("allow ");
            eko(tmpl_allow[k]);
        }
        return;
    }
    if (streq(w, "run")) {
        if (tmpl_off || !tmpl_name[0]) {
            last_ok = 0;
            eko(tmpl_off ? "template off" : "template none");
            return;
        }
        tmpl_run = 1;
        eko("template run");
        if (tmpl_solo) {
            solo_on = 1;
            eko("solo on");
        }
        return;
    }
    if (streq(w, "exit")) {
        tmpl_run = 0;
        eko("template exit");
        return;
    }
    if (streq(w, "off")) {
        tmpl_off = 1;
        tmpl_run = 0;
        solo_on = 0;
        tmpl_save();
        eko("template off");
        return;
    }
    if (streq(w, "on")) {
        tmpl_off = 0;
        tmpl_save();
        eko("template on");
        return;
    }
    if (streq(w, "new")) {
        if (!*p) {
            last_ok = 0;
            eko("template new name");
            return;
        }
        i = 0;
        while (*p && *p != ' ' && i < 23) tmpl_name[i++] = *p++;
        tmpl_name[i] = 0;
        tmpl_off = 0;
        tmpl_run = 0;
        tmpl_defaults();
        prints("template ");
        eko(tmpl_name);
        return;
    }
    if (streq(w, "allow")) {
        if (!*p) {
            last_ok = 0;
            eko("template allow command");
            return;
        }
        tmpl_add(p);
        prints("allow ");
        eko(p);
        return;
    }
    if (streq(w, "save")) {
        tmpl_solo = solo_on ? 1 : 0;
        tmpl_save();
        if (last_ok) eko("template save");
        return;
    }
    last_ok = 0;
    eko("template new allow save run exit off on");
}
/* Unambiguous tasm ops (safe to auto-run without entering tasm> mode). */
static int is_tasm_op(const char *cmd) {
    if (!cmd || !cmd[0]) return 0;
    if (cmd[0] == ':') return 1;
    if (streq(cmd, "mov") || streq(cmd, "add") || streq(cmd, "sub") ||
        streq(cmd, "mul") || streq(cmd, "imul") || streq(cmd, "div") ||
        streq(cmd, "idiv") || streq(cmd, "mod") || streq(cmd, "and") ||
        streq(cmd, "or") || streq(cmd, "xor") || streq(cmd, "shl") ||
        streq(cmd, "shr") || streq(cmd, "not") || streq(cmd, "neg") ||
        streq(cmd, "cmp") || streq(cmd, "je") || streq(cmd, "jne") ||
        streq(cmd, "jmp") || streq(cmd, "jl") || streq(cmd, "jge") ||
        streq(cmd, "jle") || streq(cmd, "jg") || streq(cmd, "ja") ||
        streq(cmd, "jbe") || streq(cmd, "inc") || streq(cmd, "dec") ||
        streq(cmd, "ret") || streq(cmd, "prn") || streq(cmd, "bind") ||
        streq(cmd, "equ") || streq(cmd, "define") || streq(cmd, "sound") ||
        streq(cmd, "headphone") || streq(cmd, "beep") || streq(cmd, "spk") ||
        streq(cmd, "time") || streq(cmd, "date") || streq(cmd, "clock") ||
        streq(cmd, "cmos_w") || streq(cmd, "cmosw") || streq(cmd, "cmos_r") ||
        streq(cmd, "cmosr") || streq(cmd, "roundbox") || streq(cmd, "rbox") ||
        streq(cmd, "fbmode") || streq(cmd, "fb_mode") || streq(cmd, "fbjit") ||
        streq(cmd, "fb_compile") || streq(cmd, "fbcompile") || streq(cmd, "fbpx") ||
        streq(cmd, "fbpixel") || streq(cmd, "stream") || streq(cmd, "width") ||
        streq(cmd, "bits") || streq(cmd, "mov8") || streq(cmd, "mov16") ||
        streq(cmd, "mov32") || streq(cmd, "mov64") || streq(cmd, "subpx") ||
        streq(cmd, "subpixel") || streq(cmd, "display") || streq(cmd, "gui") ||
        streq(cmd, "pixsub") || streq(cmd, "pixelsub") || streq(cmd, "dot") ||
        streq(cmd, "tone") || streq(cmd, "note"))
        return 1;
    return 0;
}
static int line_first(const char *s, char *cmd, int cap) {
    int i = 0;
    skipsp(&s);
    if (!*s) {
        cmd[0] = 0;
        return 0;
    }
    if (*s == ':') {
        if (cap > 1) {
            cmd[0] = ':';
            cmd[1] = 0;
        }
        return 1;
    }
    while (*s && *s != ' ' && i + 1 < cap) cmd[i++] = *s++;
    cmd[i] = 0;
    return i > 0;
}
static int is_tasm_line(const char *s) {
    char cmd[32];
    const char *p = s;
    skipsp(&p);
    if (!*p || *p == '#' || startswith(p, "rem")) return 0;
    /* rax = 3  style assignment */
    {
        const char *q = p;
        char w[32];
        int k = 0;
        while (*q && *q != ' ' && *q != '=' && k < 31) w[k++] = *q++;
        w[k] = 0;
        skipsp(&q);
        if (*q == '=' && w[0] && !streq(w, "set")) return 1;
    }
    if (!line_first(p, cmd, 32)) return 0;
    if (streq(cmd, "call")) {
        /* call name 1, 2 → tasm; call name args → TPL */
        while (*p && *p != ' ') p++;
        while (*p) {
            if (*p == ',') return 1;
            p++;
        }
        return 0;
    }
    return is_tasm_op(cmd);
}
static void path_join3(char *o, int cap, const char *a, const char *b, const char *c) {
    int n = 0;
    if (!a) a = "";
    if (!b) b = "";
    if (!c) c = "";
    while (*a && n + 1 < cap) o[n++] = *a++;
    while (*b && n + 1 < cap) o[n++] = *b++;
    while (*c && n + 1 < cap) o[n++] = *c++;
    o[n] = 0;
}
static int try_read(const char *path, u8 *buf, u32 cap, u32 *got) {
    int rr;
    if (!path || !path[0]) return -1;
    rr = ifs_read(path, buf, cap, got);
    return rr;
}
static void copy_path(char *d, int cap, const char *s) {
    int i = 0;
    if (!s) s = "";
    while (s[i] && s[i] != ' ' && i + 1 < cap) {
        d[i] = s[i];
        i++;
    }
    d[i] = 0;
}
static int has_script_ext(const char *s) {
    int n = 0;
    while (s[n]) n++;
    if (n >= 4 && s[n - 4] == '.' && s[n - 3] == 't' && s[n - 2] == 'p' && s[n - 1] == 'l')
        return 1;
    if (n >= 5 && s[n - 5] == '.' && s[n - 4] == 't' && s[n - 3] == 'a' &&
        s[n - 2] == 's' && s[n - 1] == 'm')
        return 1;
    return 0;
}
static int try_one_script(const char *path, u8 *buf, u32 cap, u32 *got, char *used, int ucap) {
    if (try_read(path, buf, cap, got)) return -1;
    if (used && ucap) copy_path(used, ucap, path);
    return 0;
}
/* Resolve script with no mode switch: name, .tpl, .tasm, scripts/… */
static int resolve_script(const char *name, u8 *buf, u32 cap, u32 *got, char *used, int ucap) {
    char base[80], path[96];
    if (!name || !name[0]) return -1;
    copy_path(base, 80, name);
    if (!base[0]) return -1;
    if (!try_one_script(base, buf, cap, got, used, ucap)) return 0;
    if (!has_script_ext(base)) {
        path_join3(path, 96, base, ".tpl", "");
        if (!try_one_script(path, buf, cap, got, used, ucap)) return 0;
        path_join3(path, 96, base, ".tasm", "");
        if (!try_one_script(path, buf, cap, got, used, ucap)) return 0;
    }
    path_join3(path, 96, "scripts/", base, "");
    if (!try_one_script(path, buf, cap, got, used, ucap)) return 0;
    if (!has_script_ext(base)) {
        path_join3(path, 96, "scripts/", base, ".tpl");
        if (!try_one_script(path, buf, cap, got, used, ucap)) return 0;
        path_join3(path, 96, "scripts/", base, ".tasm");
        if (!try_one_script(path, buf, cap, got, used, ucap)) return 0;
    }
    return -1;
}
static int script_find(const char *name, char *used, int ucap) {
    char base[80], path[96];
    u32 sz = 0;
    if (!name || !name[0]) return -1;
    copy_path(base, 80, name);
    if (!base[0]) return -1;
    if (!ifs_stat(base, &sz)) {
        copy_path(used, ucap, base);
        return 0;
    }
    if (!has_script_ext(base)) {
        path_join3(path, 96, base, ".tpl", "");
        if (!ifs_stat(path, &sz)) {
            copy_path(used, ucap, path);
            return 0;
        }
        path_join3(path, 96, base, ".tasm", "");
        if (!ifs_stat(path, &sz)) {
            copy_path(used, ucap, path);
            return 0;
        }
    }
    path_join3(path, 96, "scripts/", base, "");
    if (!ifs_stat(path, &sz)) {
        copy_path(used, ucap, path);
        return 0;
    }
    if (!has_script_ext(base)) {
        path_join3(path, 96, "scripts/", base, ".tpl");
        if (!ifs_stat(path, &sz)) {
            copy_path(used, ucap, path);
            return 0;
        }
        path_join3(path, 96, "scripts/", base, ".tasm");
        if (!ifs_stat(path, &sz)) {
            copy_path(used, ucap, path);
            return 0;
        }
    }
    return -1;
}
static char *script_load(const char *path, u32 *got, struct tpl_pool *pool) {
    u32 sz = 0;
    char *text;
    u32 i;
    int rr;
    if (got) *got = 0;
    if (ifs_stat(path, &sz)) return 0;
    text = tpl_alloc_p(pool, sz + 1);
    if (!text) {
        if (got) *got = 0xffffffffu;
        return 0;
    }
    if (sz) {
        rr = ifs_read(path, (u8 *)text, sz, &sz);
        if (rr) return 0;
    }
    text[sz] = 0;
    for (i = 0; i < sz; i++) {
        if (!text[i]) return 0;
    }
    if (got) *got = sz;
    return text;
}
static int find_tasm_end(int from) {
    int d = 1, i;
    for (i = from + 1; i < nlines; i++) {
        if (word_is(lines[i], "for") || word_is(lines[i], "loop") ||
            word_is(lines[i], "until") || word_is(lines[i], "fn") ||
            word_is(lines[i], "function") || word_is(lines[i], "tasm"))
            d++;
        if (word_is(lines[i], "end")) {
            d--;
            if (d == 0) return i;
        }
    }
    return nlines;
}
static char *tasm_block;
static int tasm_block_cap;
static void tasm_run_lines(int a, int b) {
    int n = 0, i, k, need;
    for (i = a; i < b; i++) {
        k = 0;
        if (!lines[i]) continue;
        while (lines[i][k]) k++;
        need = n + k + 2;
        if (!tasm_block || tasm_block_cap < need) {
            if (tasm_block) tasm_block[n] = 0;
            if (!pool_fit(&tasm_block, &tasm_block_cap, need)) {
                last_ok = 0;
                eko("memory full");
                return;
            }
        }
        k = 0;
        while (lines[i][k]) tasm_block[n++] = lines[i][k++];
        tasm_block[n++] = '\n';
    }
    if (!n || !tasm_block) return;
    tasm_block[n] = 0;
    tasm_run(tasm_block);
}
/* Run TPL and tasm together from a text buffer (defs / one-shot). */
static int mix_add(char **block, int *cap, int *bi, const char *line) {
    int n = 0, need, nc, i;
    char *nb;
    if (!line) line = "";
    while (line[n]) n++;
    need = *bi + n + 2;
    if (need > *cap) {
        nc = *cap ? *cap * 2 : 256;
        while (nc < need) {
            if (nc > 0x40000000) return 0;
            nc *= 2;
        }
        nb = tpl_alloc_p(tpl_pool, (u32)nc);
        if (!nb) return 0;
        for (i = 0; i < *bi; i++) nb[i] = (*block)[i];
        *block = nb;
        *cap = nc;
    }
    for (i = 0; i < n; i++) (*block)[(*bi)++] = line[i];
    (*block)[(*bi)++] = '\n';
    (*block)[*bi] = 0;
    return 1;
}
static void exec_mixed(const char *src) {
    char *p = (char *)(src ? src : "");
    char *block = 0;
    int in_tasm = 0, depth = 0, bi = 0, bcap = 0;
    while (*p || in_tasm) {
        char *nl, *line, save = 0;
        int had = 0, k;
        if (!*p) {
            if (block) {
                block[bi] = 0;
                tasm_run(block);
            }
            break;
        }
        nl = p;
        while (*nl && *nl != '\n') nl++;
        if (*nl == '\n') {
            save = *nl;
            *nl = 0;
            had = 1;
        }
        line = p;
        k = 0;
        while (line[k] == ' ') k++;
        if (in_tasm) {
            if (word_is(line + k, "for") || word_is(line + k, "loop") ||
                word_is(line + k, "until") || word_is(line + k, "fn") ||
                word_is(line + k, "function") || word_is(line + k, "tasm"))
                depth++;
            if (word_is(line + k, "end")) {
                depth--;
                if (depth <= 0) {
                    if (block) {
                        block[bi] = 0;
                        tasm_run(block);
                    }
                    in_tasm = 0;
                    bi = 0;
                    if (had) *nl = save;
                    if (!had) break;
                    p = nl + 1;
                    continue;
                }
            }
            if (!mix_add(&block, &bcap, &bi, line)) {
                if (had) *nl = save;
                last_ok = 0;
                eko("memory full");
                return;
            }
            if (had) *nl = save;
            if (!had) {
                block[bi] = 0;
                tasm_run(block);
                break;
            }
            p = nl + 1;
            continue;
        }
        if (!line[k] || line[k] == '#' || startswith(line + k, "rem")) {
            if (had) *nl = save;
            if (!had) break;
            p = nl + 1;
            continue;
        }
        if (word_is(line + k, "tasm")) {
            const char *r = line + k;
            while (*r && *r != ' ') r++;
            skipsp(&r);
            if (!*r) {
                in_tasm = 1;
                depth = 1;
                bi = 0;
                if (had) *nl = save;
                if (!had) break;
                p = nl + 1;
                continue;
            }
        }
        if (is_tasm_line(line + k)) {
            bi = 0;
            if (!mix_add(&block, &bcap, &bi, line)) {
                if (had) *nl = save;
                last_ok = 0;
                eko("memory full");
                return;
            }
            if (had) *nl = save;
            p = had ? nl + 1 : nl;
            while (*p) {
                char *nl2 = p, save2 = 0;
                int had2 = 0, k2 = 0;
                while (*nl2 && *nl2 != '\n') nl2++;
                if (*nl2 == '\n') {
                    save2 = *nl2;
                    *nl2 = 0;
                    had2 = 1;
                }
                while (p[k2] == ' ') k2++;
                if (!is_tasm_line(p + k2)) {
                    if (had2) *nl2 = save2;
                    block[bi] = 0;
                    tasm_run(block);
                    if (had2) {
                        *nl2 = 0;
                        had = 1;
                        nl = nl2;
                        save = save2;
                    } else had = 0;
                    line = p;
                    goto handle_tpl;
                }
                if (!mix_add(&block, &bcap, &bi, p)) {
                    if (had2) *nl2 = save2;
                    last_ok = 0;
                    eko("memory full");
                    return;
                }
                if (had2) *nl2 = save2;
                if (!had2) {
                    p = nl2;
                    break;
                }
                p = nl2 + 1;
            }
            block[bi] = 0;
            tasm_run(block);
            break;
        }
    handle_tpl:
        run_line(line);
        if (had) *nl = save;
        if (halted || stop_run) break;
        if (!had) break;
        p = nl + 1;
    }
}
static int run_script(const char *name) {
    u32 got = 0;
    char used[96];
    char *text;
    int was;
    if (!name || !name[0]) {
        eko("run name");
        return -1;
    }
    if (script_find(name, used, 96)) {
        eko("no file");
        return -1;
    }
    text = script_load(used, &got, line_pool ? line_pool : tpl_pool);
    if (!text) {
        eko(got == 0xffffffffu ? "memory full" : "Not a text file");
        return -1;
    }
    was = script_busy;
    script_busy = 1;
    if (!adopt_text(text, got)) {
        script_busy = was;
        last_ok = 0;
        eko("memory full");
        return -1;
    }
    index_lists();
    run_range(0, nlines);
    script_busy = was;
    return 0;
}
static int run_tpl_file(const char *path) {
    return run_script(path);
}

static u32 fb_ink = 0x00ffffffu;
static int hexdig(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
static int parse_color(const char *s, u32 *c) {
    int i, v;
    if (!s || !s[0]) {
        *c = fb_ink;
        return 1;
    }
    if (streq(s, "red")) { *c = 0x00ff0000u; return 1; }
    if (streq(s, "green")) { *c = 0x0000ff00u; return 1; }
    if (streq(s, "blue")) { *c = 0x000000ffu; return 1; }
    if (streq(s, "white")) { *c = 0x00ffffffu; return 1; }
    if (streq(s, "black")) { *c = 0; return 1; }
    if (streq(s, "yellow")) { *c = 0x00ffff00u; return 1; }
    if (streq(s, "cyan")) { *c = 0x0000ffffu; return 1; }
    if (streq(s, "magenta")) { *c = 0x00ff00ffu; return 1; }
    v = 0;
    for (i = 0; s[i]; i++) {
        int d = hexdig(s[i]);
        if (d < 0 || i >= 6) return 0;
        v = (v << 4) | d;
    }
    if (i != 6) return 0;
    *c = (u32)v;
    return 1;
}
static int ident_char(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') || c == '_';
}
#define EXP_NEST 8
static char *exp_slot[EXP_NEST];
static int exp_slot_cap[EXP_NEST];
static int exp_live;
static char *fb_line;
static int fb_cap;
static char *go_line;
static int go_cap;
static char *open_line;
static int open_cap;
static char *put_line;
static int put_cap;

static int expand_measure(const char *in) {
    int need = 1;
    const char *p = in ? in : "";
    while (*p) {
        if (*p == '$') {
            const char *ns;
            int nl = 0, id, k;
            p++;
            ns = p;
            while (ident_char(*p)) {
                p++;
                nl++;
            }
            id = vfind_span(ns, nl);
            if (id >= 0 && vtext && vtext[id]) {
                k = 0;
                while (vtext[id][k]) k++;
                need += k;
            }
            continue;
        }
        need++;
        p++;
    }
    return need;
}
static void expand_release(void) {
    if (exp_live > 0) exp_live--;
}
static char *expand_full(const char *in) {
    int d, need, n = 0;
    const char *p;
    char *out;
    if (exp_live >= EXP_NEST) {
        last_ok = 0;
        eko("memory full");
        return 0;
    }
    d = exp_live;
    need = expand_measure(in);
    if (!pool_fit(&exp_slot[d], &exp_slot_cap[d], need)) {
        last_ok = 0;
        eko("memory full");
        return 0;
    }
    out = exp_slot[d];
    p = in ? in : "";
    while (*p) {
        if (*p == '$') {
            const char *ns, *t;
            int nl = 0, id;
            p++;
            ns = p;
            while (ident_char(*p)) {
                p++;
                nl++;
            }
            id = vfind_span(ns, nl);
            t = (id >= 0 && vtext && vtext[id]) ? vtext[id] : "";
            while (*t) out[n++] = *t++;
            continue;
        }
        out[n++] = *p++;
    }
    out[n] = 0;
    exp_live++;
    return out;
}
/* Copy the expansion into a reused slot so the caller can nest another expand. */
static char *take_expand(char **slot, int *cap, const char *in) {
    char *e, *nb;
    int n = 0, i, nc;
    e = expand_full(in);
    if (!e) return 0;
    while (e[n]) n++;
    if (!*slot || *cap < n + 1) {
        nc = *cap ? *cap * 2 : 256;
        while (nc < n + 1) {
            if (nc > 0x40000000) {
                expand_release();
                last_ok = 0;
                eko("memory full");
                return 0;
            }
            nc *= 2;
        }
        nb = tpl_alloc_p(tpl_pool, (u32)nc);
        if (!nb) {
            expand_release();
            last_ok = 0;
            eko("memory full");
            return 0;
        }
        *slot = nb;
        *cap = nc;
    }
    for (i = 0; i <= n; i++) (*slot)[i] = e[i];
    expand_release();
    return *slot;
}
static int next_word(const char **s, char *w, int n) {
    int i = 0;
    while (**s == ' ') (*s)++;
    if (!**s) {
        w[0] = 0;
        return 0;
    }
    while (**s && **s != ' ' && i + 1 < n) w[i++] = *(*s)++;
    w[i] = 0;
    return 1;
}
static int fb_num(const char **s, int *v) {
    char w[32];
    if (!next_word(s, w, 32)) return 0;
    *v = eval_val(w);
    return 1;
}
static void eko_hex6(u32 c) {
    char b[8];
    int i;
    const char *h = "0123456789abcdef";
    for (i = 5; i >= 0; i--) {
        b[i] = h[c & 15];
        c >>= 4;
    }
    b[6] = 0;
    eko(b);
}

/* ========== HomeDesk — live desktop GUI (type: homedesk) ========== */
#define HD_MAX_ICONS 48
#define HD_MAX_WALL 64
/* Compact modern icon cells — small glyphs, room for centered labels. */
#define HD_IW 52
#define HD_IH 58
#define HD_GAP 14
#define HD_OX 20
#define HD_OY 36
#define HD_RAD 8
#define HD_BTN_DEF_W 32 /* black circle Home (square hit box) */
#define HD_BTN_DEF_H 32
#define HD_PANEL_W 280
#define HD_PANEL_H 208
#define HD_ICON_GW 36 /* glyph width inside cell */
#define HD_ICON_GH 32 /* glyph height (folders slightly shorter visually) */
/* Wallpaper catalog: real desk art only (skip launcher/icons). */
/* Desk wallpaper gate — any real PNG in /backgrounds except launcher art. */
#define HD_WALL_MIN_W 64
#define HD_WALL_MIN_H 64
#define HD_WALL_DIR "/backgrounds"
/* Launcher panel rect under the Home button (matches paint + hit tests). */
static void hd_panel_geo(int btn_x, int btn_y, int btn_w, int btn_h, int shw, int shh, int *px,
                         int *py) {
    int x = btn_x + btn_w / 2 - HD_PANEL_W / 2;
    int y = btn_y + btn_h + 4;
    if (x < 8) x = 8;
    if (x + HD_PANEL_W > shw - 8) x = shw - HD_PANEL_W - 8;
    if (y + HD_PANEL_H > shh) y = btn_y - HD_PANEL_H - 4;
    if (y < 0) y = 0;
    if (px) *px = x;
    if (py) *py = y;
}

static void hd_cat(char *out, int cap, const char *a, const char *b) {
    int i = 0;
    if (!out || cap < 2) return;
    if (a) while (*a && i + 1 < cap) out[i++] = *a++;
    if (b) while (*b && i + 1 < cap) out[i++] = *b++;
    out[i] = 0;
}
static void hd_user_path(char *out, int cap, const char *leaf) {
    char base[80];
    const char *u = user_name[0] ? user_name : "root";
    /* Absolute IFS path so listing does not depend on the shell cwd. */
    hd_cat(base, 80, "/users/", u);
    if (leaf && leaf[0]) {
        int i = 0;
        while (base[i] && i + 1 < 80) i++;
        if (i + 1 < 80) base[i++] = '/';
        base[i] = 0;
        hd_cat(out, cap, base, leaf);
    } else {
        hd_cat(out, cap, base, 0);
    }
}
static int hd_is_root_user(void) {
    return user_name[0] == 'r' && user_name[1] == 'o' && user_name[2] == 'o' &&
           user_name[3] == 't' && user_name[4] == 0;
}
/* Floor for PgUp: users/<you> for normal accounts, / for root. */
static int hd_at_floor(const char *path, const char *floor) {
    int i = 0;
    if (!path || !floor) return 1;
    if (!path[0] || (path[0] == '/' && !path[1])) {
        return floor[0] == 0 || (floor[0] == '/' && !floor[1]);
    }
    while (floor[i] && path[i] && floor[i] == path[i]) i++;
    if (floor[i]) return 0;
    return path[i] == 0 || path[i] == '/';
}
/* Strip the last component. Stays on the user's floor. Returns 1 when not already there. */
static int hd_view_up(char *view, const char *floor) {
    char prev[120];
    int L = 0, slash = -1;
    if (!view || hd_at_floor(view, floor)) return 0;
    hd_cat(prev, 120, view, 0);
    while (view[L]) {
        if (view[L] == '/') slash = L;
        L++;
    }
    if (slash > 0)
        view[slash] = 0;
    else if (slash == 0 && L > 1)
        view[1] = 0;
    else {
        view[0] = '/';
        view[1] = 0;
    }
    if (!hd_at_floor(view, floor) && view[0] == '/' && !view[1] && !hd_is_root_user())
        hd_cat(view, 120, floor, 0);
    if (!auth_may_see(user_name, view)) hd_cat(view, 120, prev, 0);
    return 1;
}
static u32 hd_brighten(u32 rgb, int bright) {
    u32 r = (rgb >> 16) & 0xff, g = (rgb >> 8) & 0xff, b = rgb & 0xff;
    if (bright < 16) bright = 16;
    if (bright > 255) bright = 255;
    r = (r * (u32)bright) / 128u;
    g = (g * (u32)bright) / 128u;
    b = (b * (u32)bright) / 128u;
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    return (r << 16) | (g << 8) | b;
}
static int hd_parse_u(const char *s, int *out) {
    int v = 0, any = 0;
    if (!s) return -1;
    while (*s == ' ') s++;
    while (*s >= '0' && *s <= '9') {
        v = v * 10 + (*s - '0');
        s++;
        any = 1;
        if (v > 1000000) break;
    }
    if (!any) return -1;
    *out = v;
    return 0;
}
static void hd_itoa2(char *d, int v) {
    if (v < 0) v = 0;
    if (v > 99) v = 99;
    d[0] = (char)('0' + (v / 10));
    d[1] = (char)('0' + (v % 10));
    d[2] = 0;
}
static int hd_ends_png(const char *n) {
    int len = 0;
    while (n[len]) len++;
    if (len < 5) return 0;
    return n[len - 4] == '.' &&
           (n[len - 3] == 'p' || n[len - 3] == 'P') &&
           (n[len - 2] == 'n' || n[len - 2] == 'N') &&
           (n[len - 1] == 'g' || n[len - 1] == 'G');
}
/* Skip chrome / non-wallpaper names in /backgrounds. */
static int hd_wall_skip_name(const char *n) {
    if (!n || !n[0]) return 1;
    if (!hd_ends_png(n)) return 1;
    /* launcher.png — Home button art, not a desk wall. */
    if ((n[0] == 'l' || n[0] == 'L') && (n[1] == 'a' || n[1] == 'A') &&
        (n[2] == 'u' || n[2] == 'U') && (n[3] == 'n' || n[3] == 'N'))
        return 1;
    return 0;
}
/* Load walls[idx] from /backgrounds only. Returns 0 on PNG success. */
static int hd_wall_load_i(char walls[][40], int idx) {
    char path[80];
    if (!walls || idx < 0) return -1;
    if (!walls[idx][0] || hd_wall_skip_name(walls[idx])) return -1;
    hd_cat(path, 80, HD_WALL_DIR "/", walls[idx]);
    return os_fb_wall_load(path);
}
/* Advance to next catalog PNG that actually decodes (skip broken entries). */
static int hd_wall_load_next(char walls[][40], int nw, int *wall_i, int dir) {
    int start, i, idx;
    if (!walls || !wall_i || nw < 1) return -1;
    start = *wall_i;
    for (i = 0; i < nw; i++) {
        if (dir >= 0)
            idx = (start + 1 + i) % nw;
        else
            idx = (start + nw - 1 - i) % nw;
        if (!hd_wall_load_i(walls, idx)) {
            *wall_i = idx;
            return 0;
        }
    }
    return -1;
}
/*
 * Desk wall = .png under /backgrounds that fully decodes (not IHDR-only)
 * and is at least HD_WALL_MIN_*. Skips launcher.png and non-PNG names.
 */
static int hd_wall_is_desk(const char *name) {
    char path[80];
    int w = 0, h = 0;
    if (hd_wall_skip_name(name)) return 0;
    hd_cat(path, 80, HD_WALL_DIR "/", name);
    /* Full guest PNG decode — broken / unsupported files stay out of the catalog. */
    if (os_fb_png_size(path, &w, &h)) return 0;
    if (w < HD_WALL_MIN_W || h < HD_WALL_MIN_H) return 0;
    return 1;
}
/* Forget a decoded wallpaper. The desk paint uses paper when no PNG is loaded. */
static void hd_wall_empty(void) { os_fb_wall_fill(0x00000000u); }
/*
 * Rebuild wallpaper list from /backgrounds only.
 * Every .png that fully decodes (except launcher art) is included.
 * Factory order first (vast, dusk, sea), then the rest.
 * Returns count; keeps keep_name selected in *wall_i when still present.
 */
static int hd_walls_reload(char walls[][40], int *wall_i, const char *keep_name) {
    char raw[HD_MAX_WALL][40];
    unsigned char isdir[HD_MAX_WALL];
    char ordered[HD_MAX_WALL][40];
    int used[HD_MAX_WALL];
    static const char *pref[4] = {"infinit.png", "infinit-vast.png", "dusk.png", "sea.png"};
    int nraw, i, w = 0, on = 0, pi, j, prefer = -1;
    if (!walls) return 0;
    ifs_mkdir(HD_WALL_DIR);
    nraw = ifs_names(HD_WALL_DIR, raw, isdir, HD_MAX_WALL);
    if (nraw < 0) nraw = 0;
    for (i = 0; i < nraw && w < HD_MAX_WALL; i++) {
        if (isdir[i]) continue;
        if (!hd_wall_is_desk(raw[i])) continue;
        {
            int c;
            for (c = 0; c < 40; c++) {
                walls[w][c] = raw[i][c];
                if (!raw[i][c]) break;
            }
        }
        w++;
    }
    /* Prefer factory walls at the front when present. infinit.png is the
     * picture shipped in the OS folder. */
    for (i = 0; i < w; i++) used[i] = 0;
    for (pi = 0; pi < 4; pi++) {
        for (j = 0; j < w; j++) {
            if (used[j]) continue;
            if (streq(walls[j], pref[pi])) {
                int c;
                for (c = 0; c < 40; c++) {
                    ordered[on][c] = walls[j][c];
                    if (!walls[j][c]) break;
                }
                used[j] = 1;
                on++;
                break;
            }
        }
    }
    for (j = 0; j < w; j++) {
        if (used[j]) continue;
        {
            int c;
            for (c = 0; c < 40; c++) {
                ordered[on][c] = walls[j][c];
                if (!walls[j][c]) break;
            }
            on++;
        }
    }
    for (i = 0; i < on; i++) {
        int c;
        for (c = 0; c < 40; c++) {
            walls[i][c] = ordered[i][c];
            if (!ordered[i][c]) break;
        }
    }
    if (keep_name && keep_name[0]) {
        for (i = 0; i < on; i++)
            if (streq(walls[i], keep_name)) {
                prefer = i;
                break;
            }
    }
    if (prefer < 0) prefer = 0;
    if (wall_i) *wall_i = on > 0 ? prefer : 0;
    return on;
}
/* Copy any PNG into /backgrounds/<name> and refresh the catalog. */
static int hd_wall_add_png(const char *srcpath, const char *name, char walls[][40], int *nw,
                           int *wall_i) {
    char dest[96];
    u32 n = 0, got = 0;
    u8 *buf;
    int i, dw = 0, dh = 0;
    if (!srcpath || !srcpath[0] || !name || !hd_ends_png(name)) return -1;
    if (hd_wall_skip_name(name)) return -2;
    /* Must fully decode as a desk PNG before copying into /backgrounds. */
    if (os_fb_png_size(srcpath, &dw, &dh) || dw < HD_WALL_MIN_W || dh < HD_WALL_MIN_H)
        return -3;
    if (ifs_stat(srcpath, &n) || n < 8 || n > 0x00400000u) return -1;
    buf = (u8 *)0x02000000UL; /* H_FILE */
    if (ifs_read(srcpath, buf, 0x00400000u, &got) || got < 8) return -1;
    ifs_mkdir(HD_WALL_DIR);
    hd_cat(dest, 96, HD_WALL_DIR "/", name);
    /* Already there — just select it. */
    if (!ifs_stat(dest, &n) && n > 8) {
        *nw = hd_walls_reload(walls, wall_i, name);
        return 0;
    }
    if (ifs_save(dest, buf, got)) return -1;
    *nw = hd_walls_reload(walls, wall_i, name);
    for (i = 0; i < *nw; i++)
        if (streq(walls[i], name)) {
            if (wall_i) *wall_i = i;
            break;
        }
    return 0;
}
static int hd_ends_tpl(const char *n) {
    int len = 0;
    while (n[len]) len++;
    if (len < 5) return 0;
    return n[len - 4] == '.' &&
           (n[len - 3] == 't' || n[len - 3] == 'T') &&
           (n[len - 2] == 'p' || n[len - 2] == 'P') &&
           (n[len - 1] == 'l' || n[len - 1] == 'L');
}
static int hd_hit_icon(int px, int py, int n, int *ix) {
    int i, col, row, x, y;
    for (i = 0; i < n; i++) {
        col = i % 8;
        row = i / 8;
        x = HD_OX + col * (HD_IW + HD_GAP);
        y = HD_OY + row * (HD_IH + HD_GAP);
        /* Hit the glyph + label band (compact modern cell). */
        if (px >= x && px < x + HD_IW && py >= y && py < y + HD_IH - 6) {
            *ix = i;
            return 1;
        }
    }
    return 0;
}
static void hd_save_btn(const char *path, int bx, int by) {
    char line[48];
    int i = 0;
    line[i++] = 'x';
    line[i++] = ' ';
    if (bx < 0) bx = 0;
    if (bx > 600) bx = 600;
    {
        char t[12];
        int n = 0, v = bx, j;
        if (v == 0) t[n++] = '0';
        else {
            while (v > 0 && n < 10) {
                t[n++] = (char)('0' + (v % 10));
                v /= 10;
            }
        }
        for (j = n - 1; j >= 0 && i + 1 < 48; j--) line[i++] = t[j];
    }
    line[i++] = '\n';
    line[i++] = 'y';
    line[i++] = ' ';
    {
        char t[12];
        int n = 0, v = by, j;
        if (v == 0) t[n++] = '0';
        else {
            while (v > 0 && n < 10) {
                t[n++] = (char)('0' + (v % 10));
                v /= 10;
            }
        }
        for (j = n - 1; j >= 0 && i + 1 < 48; j--) line[i++] = t[j];
    }
    line[i++] = '\n';
    line[i] = 0;
    ifs_put(path, line);
}
static void hd_load_btn(const char *path, int *bx, int *by) {
    u32 got = 0;
    char b[64];
    int i = 0, v;
    if (ifs_read(path, (u8 *)b, 63, &got) || got < 3) return;
    b[got < 63 ? got : 63] = 0;
    while (b[i]) {
        if ((b[i] == 'x' || b[i] == 'X') && b[i + 1] == ' ') {
            if (!hd_parse_u(b + i + 2, &v)) *bx = v;
        }
        if ((b[i] == 'y' || b[i] == 'Y') && b[i + 1] == ' ') {
            if (!hd_parse_u(b + i + 2, &v)) *by = v;
        }
        i++;
    }
}

/* —— HomeDesk compositor (persistent effects + per-part color wheels) —— */
#define HC_N 12
enum {
    HC_OPACITY = 0, /* window chrome glass */
    HC_PANEL,       /* launcher + Home button chrome */
    HC_ICON,        /* desktop icon fills */
    HC_TEXT,        /* labels / titles — independent of chrome */
    HC_CONTENT,     /* window body fill + body text — independent of chrome */
    HC_BLUR,
    HC_CORNER,
    HC_SHADOW,
    HC_DIM,
    HC_CURSOR,
    HC_WAIT,
    HC_ALPHA
};
/* Color targets — every chrome piece + gradients (recolor at any depth). */
#define HC_CN 19
enum {
    HC_COL_WIN = 0,
    HC_COL_TITLE,
    HC_COL_BORDER,
    HC_COL_CLOSE,
    HC_COL_MIN,
    HC_COL_MAX,
    HC_COL_SUS,
    HC_COL_ACCENT,
    HC_COL_PANEL,
    HC_COL_INK,
    HC_COL_ICONDIR,
    HC_COL_ICONFILE,
    HC_COL_HOME,
    HC_COL_PATH,
    HC_COL_STATUS,
    HC_COL_MENU,
    HC_COL_GRAD0,
    HC_COL_GRAD1,
    HC_COL_NEON
};
typedef struct {
    int v[HC_N]; /* thousandths, except HC_ALPHA is 1..255 */
    u32 col[HC_CN];
    int hide_border; /* 1 = no window border ring */
    int hide_btns;   /* 1 = no top-left window buttons */
    int res_w, res_h; /* 0 = use monitor default */
    int mac_glass; /* 1 = soft cascading shadows + glass (low-RAM byte falloff) */
    /* Optional UI surfaces (1 = show) */
    int ui_home, ui_icons, ui_path, ui_panel, ui_clock, ui_status, ui_win, ui_grad;
    int btn_free; /* 1 = Home button can move over the whole screen */
    /* Wallpaper — live zoom/stretch (Compositor → Wall). */
    int wall_zoom; /* milli, 1000 = 1× */
    int wall_fit;  /* 0 stretch 1 cover 2 contain 3 center */
    int cur_glow; /* 1 = neon color around the pointer, 0 = none */
} hd_comp;
/* Preset resolutions — floor 640×480 (tiny sizes trapped users after reboot). */
static const int hd_res_list[][2] = {
    {640, 480},   {800, 600},   {1024, 768},  {1152, 864},  {1280, 720},
    {1280, 800},  {1280, 960},  {1280, 1024}, {1366, 768},  {1400, 1050},
    {1440, 900},  {1600, 900},  {1600, 1200}, {1680, 1050}, {1920, 1080},
    {1920, 1200}, {2560, 1440}, {3840, 2160}
};
#define HD_RES_N (int)(sizeof(hd_res_list) / sizeof(hd_res_list[0]))
static const char *hc_name[HC_N] = {
    "opacity", "panel", "icon", "text", "content", "blur", "corner", "shadow", "dim",
    "cursor",  "wait",  "alpha"
};
static const char *hc_col_name[HC_CN] = {
    "win", "title", "border", "close", "min", "max", "sus",
    "accent", "panelc", "ink", "icondir", "iconfile",
    "home", "path", "status", "menu", "grad0", "grad1", "neon"
};
static const int hc_min[HC_N] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 500, 1000, 1};
static const int hc_max[HC_N] = {1000, 1000, 1000, 1000, 1000, 16000, 32000, 1000, 2000, 2000, 40000,
                                 255};
static void hd_comp_defaults(hd_comp *c) {
    c->v[HC_OPACITY] = 880; /* glassier */
    c->v[HC_PANEL] = 900;
    c->v[HC_ICON] = 1000;
    c->v[HC_TEXT] = 1000;
    c->v[HC_CONTENT] = 920;
    c->v[HC_BLUR] = 0; /* soft shadow replaces smear-prone blur pad */
    c->v[HC_CORNER] = 14000; /* 14 px curves */
    c->v[HC_SHADOW] = 420;
    c->v[HC_DIM] = 1000;
    c->v[HC_CURSOR] = 1000;
    c->v[HC_WAIT] = 8000;
    c->v[HC_ALPHA] = 8;
    /* Light Mac-like palette */
    c->col[HC_COL_WIN] = 0x00f6f6f8u;
    c->col[HC_COL_TITLE] = 0x00fafafcu;
    c->col[HC_COL_BORDER] = 0x00d8d8deu;
    c->col[HC_COL_CLOSE] = 0x00ff5f57u;
    c->col[HC_COL_MIN] = 0x00febc2eu;
    c->col[HC_COL_MAX] = 0x0028c840u;
    c->col[HC_COL_SUS] = 0x00a8a8aeu;
    c->col[HC_COL_ACCENT] = 0x00007affu;
    c->col[HC_COL_PANEL] = 0x00ffffffu;
    c->col[HC_COL_INK] = 0x001d1d1fu;
    c->col[HC_COL_ICONDIR] = 0x001a1a1cu; /* minimal black folder */
    c->col[HC_COL_ICONFILE] = 0x00000000u; /* minimal black file tile */
    c->col[HC_COL_HOME] = 0x00000000u; /* black circle Home */
    c->col[HC_COL_PATH] = 0x00ffffffu;
    c->col[HC_COL_STATUS] = 0x001d1d1fu;
    c->col[HC_COL_MENU] = 0x00f5f5f7u;
    c->col[HC_COL_GRAD0] = 0x00e8eef8u;
    c->col[HC_COL_GRAD1] = 0x00f6f6f8u;
    c->col[HC_COL_NEON] = 0x0000e5ffu; /* cyan rim — readable on black */
    c->cur_glow = 1;
    c->hide_border = 0;
    c->hide_btns = 0;
    c->res_w = 0; /* 0 → monitor */
    c->res_h = 0;
    c->mac_glass = 1; /* soft cascade on by default */
    c->ui_home = 1;
    c->ui_icons = 1;
    c->ui_path = 1;
    c->ui_panel = 1;
    c->ui_clock = 1;
    c->ui_status = 1;
    c->ui_win = 1;
    c->ui_grad = 0;
    c->btn_free = 1; /* Home button free to roam */
    c->wall_zoom = 1000;
    c->wall_fit = 0; /* clean stretch by default */
}
/* Integer HSV → 0x00RRGGBB (h 0..359, s/v 0..255). */
static u32 hd_hsv(int h, int s, int v) {
    int i, f, p, q, t, r, g, b;
    if (s < 0) s = 0;
    if (s > 255) s = 255;
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    if (h < 0) h = 0;
    h %= 360;
    if (s == 0) return ((u32)v << 16) | ((u32)v << 8) | (u32)v;
    i = h / 60;
    f = ((h % 60) * 255) / 60;
    p = (v * (255 - s)) / 255;
    q = (v * (255 - (s * f) / 255)) / 255;
    t = (v * (255 - (s * (255 - f)) / 255)) / 255;
    switch (i) {
    case 0:
        r = v;
        g = t;
        b = p;
        break;
    case 1:
        r = q;
        g = v;
        b = p;
        break;
    case 2:
        r = p;
        g = v;
        b = t;
        break;
    case 3:
        r = p;
        g = q;
        b = v;
        break;
    case 4:
        r = t;
        g = p;
        b = v;
        break;
    default:
        r = v;
        g = p;
        b = q;
        break;
    }
    return ((u32)r << 16) | ((u32)g << 8) | (u32)b;
}
static int hd_atan2_deg(int y, int x) {
    int ax = x < 0 ? -x : x, ay = y < 0 ? -y : y, a;
    if (x == 0 && y == 0) return 0;
    if (ax > ay)
        a = (45 * ay) / (ax ? ax : 1);
    else
        a = 90 - (45 * ax) / (ay ? ay : 1);
    if (x >= 0 && y >= 0) return a;
    if (x < 0 && y >= 0) return 180 - a;
    if (x < 0 && y < 0) return 180 + a;
    return 360 - a;
}
static void hd_fmt_hex6(u32 c, char *o) {
    static const char *h = "0123456789abcdef";
    int i;
    for (i = 5; i >= 0; i--) {
        o[i] = h[c & 15];
        c >>= 4;
    }
    o[6] = 0;
}
static int hd_parse_hex6(const char *s, u32 *out) {
    int i, v = 0, d;
    if (!s || !out) return -1;
    for (i = 0; i < 6; i++) {
        d = hexdig(s[i]);
        if (d < 0) return -1;
        v = (v << 4) | d;
    }
    *out = (u32)v;
    return 0;
}
static void hd_paint_wheel(int cx, int cy, int r, u32 sel) {
    int x, y, rr = r * r, ri = (r - 7) * (r - 7);
    if (ri < 1) ri = 1;
    for (y = -r; y <= r; y++) {
        for (x = -r; x <= r; x++) {
            int d2 = x * x + y * y;
            int hue;
            if (d2 > rr || d2 < ri) continue;
            hue = hd_atan2_deg(-y, x); /* screen-y down → flip */
            os_fb_pixel(cx + x, cy + y, hd_hsv(hue, 255, 255));
        }
    }
    os_fb_circle(cx, cy, 8, sel);
    os_fb_circle(cx, cy, 7, 0x00ffffffu);
    os_fb_circle(cx, cy, 5, sel);
}
static int hd_parse_dec_milli(const char *s, int *out) {
    int whole = 0, frac = 0, scale = 1, digits = 0, neg = 0;
    if (!s || !out) return -1;
    while (*s == ' ') s++;
    if (*s == '-') {
        neg = 1;
        s++;
    }
    if (*s < '0' || *s > '9') {
        if (*s != '.') return -1;
    }
    while (*s >= '0' && *s <= '9') {
        whole = whole * 10 + (*s - '0');
        s++;
    }
    if (*s == '.') {
        s++;
        while (*s >= '0' && *s <= '9' && digits < 3) {
            frac = frac * 10 + (*s - '0');
            scale *= 10;
            digits++;
            s++;
        }
        while (digits < 3) {
            frac *= 10;
            digits++;
        }
    }
    *out = whole * 1000 + frac;
    if (neg) *out = -*out;
    return 0;
}
static void hd_fmt_milli(int milli, char *o, int cap) {
    int whole, frac, n = 0, neg = 0;
    char t[16];
    int ti = 0, j;
    if (cap < 8) {
        if (cap > 0) o[0] = 0;
        return;
    }
    if (milli < 0) {
        neg = 1;
        milli = -milli;
    }
    whole = milli / 1000;
    frac = milli % 1000;
    if (neg) o[n++] = '-';
    if (whole == 0) t[ti++] = '0';
    else {
        int v = whole;
        while (v > 0 && ti < 12) {
            t[ti++] = (char)('0' + (v % 10));
            v /= 10;
        }
    }
    for (j = ti - 1; j >= 0 && n + 1 < cap; j--) o[n++] = t[j];
    if (n + 5 < cap) {
        o[n++] = '.';
        o[n++] = (char)('0' + (frac / 100) % 10);
        o[n++] = (char)('0' + (frac / 10) % 10);
        o[n++] = (char)('0' + frac % 10);
    }
    o[n] = 0;
}
static void hd_comp_clamp(hd_comp *c) {
    int i;
    for (i = 0; i < HC_N; i++) {
        if (c->v[i] < hc_min[i]) c->v[i] = hc_min[i];
        if (c->v[i] > hc_max[i]) c->v[i] = hc_max[i];
    }
}
static void hd_comp_save(const char *path, const hd_comp *c) {
    char body[1024];
    int i, n = 0;
    char num[16];
    for (i = 0; i < HC_N && n + 40 < 1000; i++) {
        const char *nm = hc_name[i];
        while (*nm && n + 1 < 1000) body[n++] = *nm++;
        body[n++] = ' ';
        if (i == HC_ALPHA) {
            int v = c->v[i], ti = 0, j;
            char t[8];
            if (v == 0) t[ti++] = '0';
            else
                while (v > 0 && ti < 7) {
                    t[ti++] = (char)('0' + (v % 10));
                    v /= 10;
                }
            for (j = ti - 1; j >= 0 && n + 1 < 1000; j--) body[n++] = t[j];
        } else {
            hd_fmt_milli(c->v[i], num, 16);
            {
                const char *p = num;
                while (*p && n + 1 < 1000) body[n++] = *p++;
            }
        }
        body[n++] = '\n';
    }
    for (i = 0; i < HC_CN && n + 24 < 1000; i++) {
        const char *nm = hc_col_name[i];
        char hx[8];
        while (*nm && n + 1 < 1000) body[n++] = *nm++;
        body[n++] = ' ';
        hd_fmt_hex6(c->col[i], hx);
        {
            const char *p = hx;
            while (*p && n + 1 < 1000) body[n++] = *p++;
        }
        body[n++] = '\n';
    }
    if (n + 40 < 1000) {
        const char *p;
        body[n++] = 'h';
        body[n++] = 'i';
        body[n++] = 'd';
        body[n++] = 'e';
        body[n++] = '_';
        body[n++] = 'b';
        body[n++] = 'o';
        body[n++] = 'r';
        body[n++] = 'd';
        body[n++] = 'e';
        body[n++] = 'r';
        body[n++] = ' ';
        body[n++] = c->hide_border ? '1' : '0';
        body[n++] = '\n';
        p = "hide_btns ";
        while (*p && n + 1 < 1000) body[n++] = *p++;
        body[n++] = c->hide_btns ? '1' : '0';
        body[n++] = '\n';
        p = "mac_glass ";
        while (*p && n + 1 < 1000) body[n++] = *p++;
        body[n++] = c->mac_glass ? '1' : '0';
        body[n++] = '\n';
        p = "btn_free ";
        while (*p && n + 1 < 1000) body[n++] = *p++;
        body[n++] = c->btn_free ? '1' : '0';
        body[n++] = '\n';
        /* ui_home icons path panel clock status win grad */
        {
            const char *keys[8] = {"ui_home", "ui_icons", "ui_path", "ui_panel",
                                   "ui_clock", "ui_status", "ui_win", "ui_grad"};
            int vals[8] = {c->ui_home, c->ui_icons, c->ui_path, c->ui_panel,
                           c->ui_clock, c->ui_status, c->ui_win, c->ui_grad};
            int u;
            for (u = 0; u < 8 && n + 20 < 1000; u++) {
                const char *q = keys[u];
                while (*q && n + 1 < 1000) body[n++] = *q++;
                body[n++] = ' ';
                body[n++] = vals[u] ? '1' : '0';
                body[n++] = '\n';
            }
        }
        p = "res ";
        while (*p && n + 1 < 1000) body[n++] = *p++;
        /* write res_w x res_h as integers */
        {
            int v = c->res_w, ti = 0, j;
            char t[12];
            if (v == 0) t[ti++] = '0';
            else
                while (v > 0 && ti < 11) {
                    t[ti++] = (char)('0' + (v % 10));
                    v /= 10;
                }
            for (j = ti - 1; j >= 0 && n + 1 < 1000; j--) body[n++] = t[j];
            body[n++] = 'x';
            v = c->res_h;
            ti = 0;
            if (v == 0) t[ti++] = '0';
            else
                while (v > 0 && ti < 11) {
                    t[ti++] = (char)('0' + (v % 10));
                    v /= 10;
                }
            for (j = ti - 1; j >= 0 && n + 1 < 1000; j--) body[n++] = t[j];
            body[n++] = '\n';
        }
        if (n + 48 < 1000) {
            const char *p2 = "wall_zoom ";
            int v = c->wall_zoom, ti = 0, j;
            char t[12];
            while (*p2 && n + 1 < 1000) body[n++] = *p2++;
            if (v < 0) v = 0;
            if (v == 0) t[ti++] = '0';
            else
                while (v > 0 && ti < 11) {
                    t[ti++] = (char)('0' + (v % 10));
                    v /= 10;
                }
            for (j = ti - 1; j >= 0 && n + 1 < 1000; j--) body[n++] = t[j];
            body[n++] = '\n';
            p2 = "wall_fit ";
            while (*p2 && n + 1 < 1000) body[n++] = *p2++;
            body[n++] = (char)('0' + (c->wall_fit & 3));
            body[n++] = '\n';
        }
        if (n + 16 < 1000) {
            const char *p2 = "glow ";
            while (*p2 && n + 1 < 1000) body[n++] = *p2++;
            body[n++] = c->cur_glow ? '1' : '0';
            body[n++] = '\n';
        }
    }
    body[n] = 0;
    ifs_put(path, body);
}
static void hd_comp_load(const char *path, hd_comp *c) {
    u32 got = 0;
    char b[1024];
    int p = 0, i;
    hd_comp_defaults(c);
    if (ifs_read(path, (u8 *)b, 1023, &got) || got < 3) return;
    b[got < 1023 ? got : 1023] = 0;
    while (b[p]) {
        for (i = 0; i < HC_N; i++) {
            const char *nm = hc_name[i];
            int k = 0, match = 1;
            while (nm[k]) {
                if (b[p + k] != nm[k]) {
                    match = 0;
                    break;
                }
                k++;
            }
            if (match && b[p + k] == ' ') {
                int v = 0;
                if (i == HC_ALPHA) {
                    if (!hd_parse_u(b + p + k + 1, &v)) c->v[i] = v;
                } else if (!hd_parse_dec_milli(b + p + k + 1, &v))
                    c->v[i] = v;
            }
        }
        for (i = 0; i < HC_CN; i++) {
            const char *nm = hc_col_name[i];
            int k = 0, match = 1;
            while (nm[k]) {
                if (b[p + k] != nm[k]) {
                    match = 0;
                    break;
                }
                k++;
            }
            if (match && b[p + k] == ' ') {
                u32 col = 0;
                const char *s = b + p + k + 1;
                while (*s == ' ') s++;
                if (!hd_parse_hex6(s, &col)) c->col[i] = col;
            }
        }
        if (startswith(b + p, "hide_border ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 12, &v)) c->hide_border = v ? 1 : 0;
        }
        if (startswith(b + p, "hide_btns ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 10, &v)) c->hide_btns = v ? 1 : 0;
        }
        if (startswith(b + p, "mac_glass ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 10, &v)) c->mac_glass = v ? 1 : 0;
        }
        if (startswith(b + p, "btn_free ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 9, &v)) c->btn_free = v ? 1 : 0;
        }
        if (startswith(b + p, "ui_home ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 8, &v)) c->ui_home = v ? 1 : 0;
        }
        if (startswith(b + p, "ui_icons ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 9, &v)) c->ui_icons = v ? 1 : 0;
        }
        if (startswith(b + p, "ui_path ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 8, &v)) c->ui_path = v ? 1 : 0;
        }
        if (startswith(b + p, "ui_panel ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 9, &v)) c->ui_panel = v ? 1 : 0;
        }
        if (startswith(b + p, "ui_clock ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 9, &v)) c->ui_clock = v ? 1 : 0;
        }
        if (startswith(b + p, "ui_status ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 10, &v)) c->ui_status = v ? 1 : 0;
        }
        if (startswith(b + p, "ui_win ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 7, &v)) c->ui_win = v ? 1 : 0;
        }
        if (startswith(b + p, "ui_grad ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 8, &v)) c->ui_grad = v ? 1 : 0;
        }
        if (startswith(b + p, "res ")) {
            const char *s = b + p + 4;
            int w = 0, h = 0;
            while (*s == ' ') s++;
            while (*s >= '0' && *s <= '9') {
                w = w * 10 + (*s - '0');
                s++;
            }
            if (*s == 'x' || *s == 'X' || *s == ' ') {
                if (*s == 'x' || *s == 'X') s++;
                while (*s == ' ') s++;
                while (*s >= '0' && *s <= '9') {
                    h = h * 10 + (*s - '0');
                    s++;
                }
            }
            c->res_w = w;
            c->res_h = h;
        }
        if (startswith(b + p, "wall_zoom ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 10, &v)) c->wall_zoom = v;
        }
        if (startswith(b + p, "wall_fit ")) {
            int v = 0;
            if (!hd_parse_u(b + p + 9, &v)) c->wall_fit = v & 3;
        }
        if (startswith(b + p, "glow ")) {
            int v = 1;
            if (!hd_parse_u(b + p + 5, &v)) c->cur_glow = v ? 1 : 0;
        }
        p++;
    }
    hd_comp_clamp(c);
    if (c->wall_zoom < 250) c->wall_zoom = 250;
    if (c->wall_zoom > 4000) c->wall_zoom = 4000;
    if (c->wall_fit < 0) c->wall_fit = 0;
    if (c->wall_fit > 3) c->wall_fit = 3;
    /* Home circle is always black (ignore old blue saved in homedesk.comp). */
    c->col[HC_COL_HOME] = 0x00000000u;
    /* Migrate old gold/light icon defaults → minimal black. */
    if (c->col[HC_COL_ICONDIR] == 0x00f5c542u) c->col[HC_COL_ICONDIR] = 0x001a1a1cu;
    if (c->col[HC_COL_ICONFILE] == 0x00f2f2f7u) c->col[HC_COL_ICONFILE] = 0x00000000u;
    /* Desk wallpaper is PNG-only — never use the grad chrome as a wall. */
    c->ui_grad = 0;
}

/* Compositor card geometry + under-cache (light slider path). */
#define HC_CX 100
#define HC_CY 8
#define HC_CW 440
#define HC_CH 464
#define HC_PAD 4
/*
 * Under-card + desk-snap buffers MUST sit in free high RAM.
 * Old 0x03A00000 / 0x03B00000 overlapped each other and FB JIT at 0x03C00000
 * (640×480×4 ≈ 1.2 MiB) — that corrupted the LFB path and looked like
 * resolution "static"/tearing on QEMU and bare metal.
 */
#define HC_UNDER 0x07000000UL /* under the card — 1 MiB arena */
#define HC_UNDER_W (HC_CW + HC_PAD * 2)
#define HC_UNDER_H (HC_CH + HC_PAD * 2)
#define HC_CROW 24
#define HC_WHEEL_CX (HC_CX + 340)
#define HC_WHEEL_CY (HC_CY + 210)
#define HC_WHEEL_R 54
/* Frozen desk under a dragged window — 12 MiB (covers ≤1920×1200×4). */
#define HD_DESK_SNAP 0x08000000UL
/* Mac-style window button geometry (left cluster). */
#define HD_BTN_R 6
#define HD_BTN_YOFF 13
#define HD_BTN_X0 14
#define HD_BTN_GAP 18

static void hd_paint_comp_card(const hd_comp *comp, int edit_row, const char *editbuf, int edit_n,
                               char *valbuf, int comp_tab, int col_sel, const char *wall_name) {
    int row, cx0 = HC_CX, cy0 = HC_CY, crow = HC_CROW;
    char jitbuf[40], hx[8];
    int card_rad = 14;
    u32 card = comp->col[HC_COL_PANEL];
    u32 ink = comp->col[HC_COL_INK];
    u32 accent = comp->col[HC_COL_ACCENT];
    /* Soft cascade shadow under the card (darkens windows beneath — no smear). */
    if (comp->mac_glass && comp->v[HC_SHADOW] > 0)
        os_fb_shadow_soft(cx0, cy0, HC_CW, HC_CH, card_rad, 3, 6, 16,
                          200 + comp->v[HC_SHADOW] / 3);
    else
        os_fb_roundbox(cx0 - HC_PAD, cy0 - HC_PAD, HC_UNDER_W, HC_UNDER_H, card_rad + 2,
                       0x00404048u);
    if (comp->v[HC_PANEL] >= 1000)
        os_fb_roundbox(cx0, cy0, HC_CW, HC_CH, card_rad, card);
    else
        os_fb_roundbox_blend(cx0, cy0, HC_CW, HC_CH, card_rad, card, comp->v[HC_PANEL]);
    os_fb_roundbox(cx0, cy0, HC_CW, 34, card_rad, comp->col[HC_COL_TITLE]);
    os_fb_box(cx0, cy0 + 22, HC_CW, 12, comp->col[HC_COL_TITLE]);
    if (comp->mac_glass)
        os_fb_roundbox_blend(cx0 + 12, cy0 + 1, HC_CW - 24, 1, 0, 0x00ffffffu, 260);
    os_fb_text(cx0 + 12, cy0 + 10, "Compositor", ink, 1);
    /* Tabs: FX | Color | Res */
    os_fb_roundbox(cx0 + 100, cy0 + 8, 28, 18, 4, comp_tab == 0 ? accent : 0x00d1d1d6u);
    os_fb_text(cx0 + 106, cy0 + 12, "FX", comp_tab == 0 ? 0x00ffffffu : ink, 1);
    os_fb_roundbox(cx0 + 132, cy0 + 8, 40, 18, 4, comp_tab == 1 ? accent : 0x00d1d1d6u);
    os_fb_text(cx0 + 136, cy0 + 12, "Color", comp_tab == 1 ? 0x00ffffffu : ink, 1);
    os_fb_roundbox(cx0 + 176, cy0 + 8, 28, 18, 4, comp_tab == 2 ? accent : 0x00d1d1d6u);
    os_fb_text(cx0 + 182, cy0 + 12, "Res", comp_tab == 2 ? 0x00ffffffu : ink, 1);
    os_fb_roundbox(cx0 + 208, cy0 + 8, 36, 18, 4, comp_tab == 3 ? accent : 0x00d1d1d6u);
    os_fb_text(cx0 + 214, cy0 + 12, "Wall", comp_tab == 3 ? 0x00ffffffu : ink, 1);
    os_fb_roundbox(cx0 + 250, cy0 + 8, 52, 18, 4,
                   os_fb_jit_active() ? 0x0034c759u : accent);
    os_fb_text(cx0 + 254, cy0 + 12, "Compile", 0x00ffffffu, 1);
    os_fb_text(cx0 + 310, cy0 + 12, "Done", accent, 1);
    os_fb_text(cx0 + 350, cy0 + 12, "Reset", 0x00ff3b30u, 1);

    if (comp_tab == 0) {
        for (row = 0; row < HC_N; row++) {
            int ry = cy0 + 40 + row * crow;
            int track_x = cx0 + 92, track_w = 200;
            int span = hc_max[row] - hc_min[row];
            int fill = span > 0 ? ((comp->v[row] - hc_min[row]) * track_w) / span : 0;
            if (fill < 0) fill = 0;
            if (fill > track_w) fill = track_w;
            os_fb_text(cx0 + 12, ry + 5, hc_name[row], ink, 1);
            os_fb_roundbox(track_x, ry + 7, track_w, 8, 4, 0x00d1d1d6u);
            if (fill > 0) os_fb_roundbox(track_x, ry + 7, fill, 8, 4, accent);
            os_fb_roundbox(track_x + fill - 6, ry + 3, 12, 16, 6, 0x00ffffffu);
            if (edit_row == row) {
                os_fb_roundbox(cx0 + 308, ry + 1, 90, 20, 4, 0x00ffffffu);
                os_fb_text(cx0 + 314, ry + 5, edit_n ? editbuf : "_", accent, 1);
            } else if (row == HC_ALPHA) {
                char t[8];
                int v = comp->v[row], ti = 0, j;
                char tmp[8];
                if (v == 0) tmp[ti++] = '0';
                else
                    while (v > 0 && ti < 7) {
                        tmp[ti++] = (char)('0' + (v % 10));
                        v /= 10;
                    }
                for (j = 0; j < ti; j++) t[j] = tmp[ti - 1 - j];
                t[ti] = 0;
                os_fb_text(cx0 + 314, ry + 5, t, ink, 1);
            } else {
                hd_fmt_milli(comp->v[row], valbuf, 16);
                os_fb_text(cx0 + 314, ry + 5, valbuf, ink, 1);
            }
        }
        /* Footer toggles: border / buttons / Mac glass cascade. */
        os_fb_roundbox(cx0 + 12, cy0 + HC_CH - 52, 88, 20, 6,
                       comp->hide_border ? accent : 0x00d1d1d6u);
        os_fb_text(cx0 + 18, cy0 + HC_CH - 48,
                   comp->hide_border ? "border off" : "border on",
                   comp->hide_border ? 0x00ffffffu : ink, 1);
        os_fb_roundbox(cx0 + 106, cy0 + HC_CH - 52, 80, 20, 6,
                       comp->hide_btns ? accent : 0x00d1d1d6u);
        os_fb_text(cx0 + 114, cy0 + HC_CH - 48,
                   comp->hide_btns ? "btns off" : "btns on",
                   comp->hide_btns ? 0x00ffffffu : ink, 1);
        os_fb_roundbox(cx0 + 192, cy0 + HC_CH - 52, 72, 20, 6,
                       comp->mac_glass ? accent : 0x00d1d1d6u);
        os_fb_text(cx0 + 198, cy0 + HC_CH - 48,
                   comp->mac_glass ? "glass" : "glass",
                   comp->mac_glass ? 0x00ffffffu : ink, 1);
        os_fb_roundbox(cx0 + 270, cy0 + HC_CH - 52, 72, 20, 6,
                       comp->ui_grad ? accent : 0x00d1d1d6u);
        os_fb_text(cx0 + 280, cy0 + HC_CH - 48, "grad",
                   comp->ui_grad ? 0x00ffffffu : ink, 1);
        os_fb_roundbox(cx0 + 348, cy0 + HC_CH - 52, 72, 20, 6,
                       comp->ui_home ? accent : 0x00d1d1d6u);
        os_fb_text(cx0 + 358, cy0 + HC_CH - 48, "home",
                   comp->ui_home ? 0x00ffffffu : ink, 1);
    } else if (comp_tab == 1) {
        /* Colors page: swatches + hue wheel for selected part. */
        os_fb_text(cx0 + 12, cy0 + 42, "pick a part, then the wheel", 0x008e8e93u, 1);
        for (row = 0; row < HC_CN; row++) {
            int col = row % 2, rr = row / 2;
            int sx = cx0 + 12 + col * 150;
            int sy = cy0 + 58 + rr * 28;
            os_fb_roundbox(sx, sy, 22, 22, 6, comp->col[row]);
            if (row == col_sel)
                os_fb_roundbox(sx - 2, sy - 2, 26, 26, 8, accent);
            os_fb_text(sx + 28, sy + 6, hc_col_name[row], ink, 1);
        }
        hd_paint_wheel(HC_WHEEL_CX, HC_WHEEL_CY, HC_WHEEL_R, comp->col[col_sel]);
        hd_fmt_hex6(comp->col[col_sel], hx);
        os_fb_text(HC_WHEEL_CX - 20, HC_WHEEL_CY + HC_WHEEL_R + 10, hx, ink, 1);
        os_fb_text(cx0 + 12, cy0 + HC_CH - 48, "wheel sets hue · click swatch first", 0x008e8e93u,
                   1);
        os_fb_roundbox(cx0 + 300, cy0 + HC_CH - 52, 72, 20, 6,
                       comp->cur_glow ? accent : 0x00d1d1d6u);
        os_fb_text(cx0 + 312, cy0 + HC_CH - 48, comp->cur_glow ? "color" : "none",
                   comp->cur_glow ? 0x00ffffffu : ink, 1);
        os_fb_text(cx0 + 248, cy0 + HC_CH - 48, "neon", ink, 1);
    } else if (comp_tab == 2) {
        /* Res page: monitor default, presets 30→4K, type WxH. */
        int mw = 640, mh = 480, pw = 0, ph = 0, vw = 0, vh = 0;
        char line[48];
        int ln = 0, ri, col, rr, sx, sy;
        os_fb_monitor_size(&mw, &mh);
        os_fb_get_size(&vw, &vh, &pw, &ph);
        os_fb_text(cx0 + 12, cy0 + 42, "F9 / Ctrl+F9 = normal monitor · Keep/Revert",
                   0x008e8e93u, 1);
        /* Monitor chip */
        os_fb_roundbox(cx0 + 12, cy0 + 58, 130, 22, 6, accent);
        os_fb_text(cx0 + 20, cy0 + 63, "Monitor", 0x00ffffffu, 1);
        {
            int v = mw, ti = 0, j;
            char t[12];
            ln = 0;
            if (!v) t[ti++] = '0';
            else
                while (v && ti < 11) {
                    t[ti++] = (char)('0' + (v % 10));
                    v /= 10;
                }
            for (j = ti - 1; j >= 0 && ln + 1 < 48; j--) line[ln++] = t[j];
            line[ln++] = 'x';
            v = mh;
            ti = 0;
            if (!v) t[ti++] = '0';
            else
                while (v && ti < 11) {
                    t[ti++] = (char)('0' + (v % 10));
                    v /= 10;
                }
            for (j = ti - 1; j >= 0 && ln + 1 < 48; j--) line[ln++] = t[j];
            line[ln] = 0;
        }
        os_fb_text(cx0 + 150, cy0 + 63, line, ink, 1);
        os_fb_text(cx0 + 12, cy0 + 88, "now:", ink, 1);
        {
            int v = pw, ti = 0, j;
            char t[12];
            ln = 0;
            if (!v) t[ti++] = '0';
            else
                while (v && ti < 11) {
                    t[ti++] = (char)('0' + (v % 10));
                    v /= 10;
                }
            for (j = ti - 1; j >= 0 && ln + 1 < 48; j--) line[ln++] = t[j];
            line[ln++] = 'x';
            v = ph;
            ti = 0;
            if (!v) t[ti++] = '0';
            else
                while (v && ti < 11) {
                    t[ti++] = (char)('0' + (v % 10));
                    v /= 10;
                }
            for (j = ti - 1; j >= 0 && ln + 1 < 48; j--) line[ln++] = t[j];
            line[ln] = 0;
        }
        os_fb_text(cx0 + 48, cy0 + 88, line, accent, 1);
        /* Preset grid */
        for (ri = 0; ri < HD_RES_N; ri++) {
            col = ri % 4;
            rr = ri / 4;
            sx = cx0 + 12 + col * 105;
            sy = cy0 + 112 + rr * 26;
            {
                int v = hd_res_list[ri][0], ti = 0, j;
                char t[12];
                ln = 0;
                if (!v) t[ti++] = '0';
                else
                    while (v && ti < 11) {
                        t[ti++] = (char)('0' + (v % 10));
                        v /= 10;
                    }
                for (j = ti - 1; j >= 0 && ln + 1 < 48; j--) line[ln++] = t[j];
                line[ln++] = 'x';
                v = hd_res_list[ri][1];
                ti = 0;
                if (!v) t[ti++] = '0';
                else
                    while (v && ti < 11) {
                        t[ti++] = (char)('0' + (v % 10));
                        v /= 10;
                    }
                for (j = ti - 1; j >= 0 && ln + 1 < 48; j--) line[ln++] = t[j];
                line[ln] = 0;
            }
            os_fb_roundbox(sx, sy, 98, 22, 5,
                           (pw == hd_res_list[ri][0] && ph == hd_res_list[ri][1]) ? accent
                                                                                 : 0x00e8e8edu);
            os_fb_text(sx + 6, sy + 5, line,
                       (pw == hd_res_list[ri][0] && ph == hd_res_list[ri][1]) ? 0x00ffffffu : ink,
                       1);
        }
        os_fb_text(cx0 + 12, cy0 + HC_CH - 52, "type 1920x1080 then Enter", 0x008e8e93u, 1);
        os_fb_roundbox(cx0 + 200, cy0 + HC_CH - 56, 160, 22, 4, 0x00ffffffu);
        os_fb_text(cx0 + 208, cy0 + HC_CH - 52, edit_n ? editbuf : "_", accent, 1);
    } else if (comp_tab == 3) {
        /* Wall — pick /backgrounds PNG, live zoom + clean stretch modes. */
        const char *fits[4] = {"Stretch", "Cover", "Contain", "Center"};
        int fi, fill, track_x = cx0 + 80, track_w = 260;
        int zmin = 250, zmax = 4000, span, zx;
        os_fb_text(cx0 + 12, cy0 + 42, "wallpaper · drop PNG in /backgrounds", 0x008e8e93u, 1);
        os_fb_roundbox(cx0 + 12, cy0 + 62, 48, 22, 6, accent);
        os_fb_text(cx0 + 22, cy0 + 67, "Prev", 0x00ffffffu, 1);
        os_fb_roundbox(cx0 + 68, cy0 + 62, 48, 22, 6, accent);
        os_fb_text(cx0 + 78, cy0 + 67, "Next", 0x00ffffffu, 1);
        os_fb_roundbox(cx0 + 124, cy0 + 62, HC_CW - 136, 22, 6, 0x00f2f2f7u);
        os_fb_text(cx0 + 132, cy0 + 67, wall_name && wall_name[0] ? wall_name : "(none)", ink, 1);
        os_fb_text(cx0 + 12, cy0 + 100, "fit", ink, 1);
        for (fi = 0; fi < 4; fi++) {
            int sx = cx0 + 12 + fi * 100;
            os_fb_roundbox(sx, cy0 + 118, 92, 22, 6, comp->wall_fit == fi ? accent : 0x00d1d1d6u);
            os_fb_text(sx + 8, cy0 + 123, fits[fi],
                       comp->wall_fit == fi ? 0x00ffffffu : ink, 1);
        }
        os_fb_text(cx0 + 12, cy0 + 158, "zoom", ink, 1);
        span = zmax - zmin;
        fill = span > 0 ? ((comp->wall_zoom - zmin) * track_w) / span : 0;
        if (fill < 0) fill = 0;
        if (fill > track_w) fill = track_w;
        os_fb_roundbox(track_x, cy0 + 162, track_w, 8, 4, 0x00d1d1d6u);
        if (fill > 0) os_fb_roundbox(track_x, cy0 + 162, fill, 8, 4, accent);
        os_fb_roundbox(track_x + fill - 6, cy0 + 158, 12, 16, 6, 0x00ffffffu);
        hd_fmt_milli(comp->wall_zoom, valbuf, 16);
        os_fb_text(cx0 + 350, cy0 + 158, valbuf, ink, 1);
        os_fb_text(cx0 + 12, cy0 + 196, "Vast/Dusk/Sea · Add wall from a PNG icon", 0x008e8e93u,
                   1);
        /* Default wallpaper chips (clickable). */
        {
            static const char *chips[3] = {"infinit-vast.png", "dusk.png", "sea.png"};
            static const char *clab[3] = {"Vast", "Dusk", "Sea"};
            int ci;
            for (ci = 0; ci < 3; ci++) {
                int sx = cx0 + 12 + ci * 140;
                int on = wall_name && wall_name[0] && streq(wall_name, chips[ci]);
                os_fb_roundbox(sx, cy0 + 214, 132, 24, 6, on ? accent : 0x00e8e8edu);
                os_fb_text(sx + 12, cy0 + 220, clab[ci], on ? 0x00ffffffu : ink, 1);
            }
        }
        /* Quick zoom chips */
        {
            static const int zchip[4] = {500, 1000, 1500, 2000};
            static const char *zlab[4] = {"0.5x", "1x", "1.5x", "2x"};
            for (zx = 0; zx < 4; zx++) {
                int sx = cx0 + 12 + zx * 100;
                os_fb_roundbox(sx, cy0 + 260, 92, 22, 6,
                               comp->wall_zoom == zchip[zx] ? accent : 0x00e8e8edu);
                os_fb_text(sx + 28, cy0 + 265, zlab[zx],
                           comp->wall_zoom == zchip[zx] ? 0x00ffffffu : ink, 1);
            }
        }
        os_fb_text(cx0 + 12, cy0 + HC_CH - 48, "Prev/Next · walls refresh rescans folder",
                   0x008e8e93u, 1);
    }
    os_fb_jit_info(jitbuf, 40);
    if (os_fb_jit_active()) {
        os_fb_roundbox(cx0 + 12, cy0 + HC_CH - 26, HC_CW - 24, 18, 4, 0x00e8f8ecu);
        os_fb_text(cx0 + 20, cy0 + HC_CH - 22, "JIT", 0x0034c759u, 1);
        os_fb_text(cx0 + 48, cy0 + HC_CH - 22, jitbuf, ink, 1);
    } else {
        os_fb_text(cx0 + 16, cy0 + HC_CH - 22, "JIT off — Compile bakes WxH binary", 0x008e8e93u,
                   1);
    }
}

/* Desk labels use HC_TEXT — independent of chrome / content glass. */
static void hd_txt(const hd_comp *c, int x, int y, const char *s, unsigned col, int sc) {
    os_fb_text_blend(x, y, s, col, sc, c->v[HC_TEXT]);
}

/* Lighten/darken a theme RGB for multi-layer Mac icon faces. */
static u32 hd_shade_rgb(u32 rgb, int delta) {
    int r = (int)((rgb >> 16) & 0xff) + delta;
    int g = (int)((rgb >> 8) & 0xff) + delta;
    int b = (int)(rgb & 0xff) + delta;
    if (r < 0) r = 0;
    if (r > 255) r = 255;
    if (g < 0) g = 0;
    if (g > 255) g = 255;
    if (b < 0) b = 0;
    if (b > 255) b = 255;
    return ((u32)r << 16) | ((u32)g << 8) | (u32)b;
}

/* Centered, truncated label under a desktop icon (5×7 glyphs → 6 px advance). */
static void hd_icon_label(const hd_comp *c, int cell_x, int lab_y, const char *name, u32 ink) {
    char lab[12];
    int n = 0, tw, lx;
    if (!name) name = "";
    while (name[n] && n < 8) {
        lab[n] = name[n];
        n++;
    }
    if (name[n] && n >= 8) {
        lab[6] = '.';
        lab[7] = '.';
        n = 8;
    }
    lab[n] = 0;
    tw = n * 6;
    lx = cell_x + (HD_IW - tw) / 2;
    if (lx < cell_x - 2) lx = cell_x - 2;
    hd_txt(c, lx, lab_y, lab, ink, 1);
}

/*
 * Minimal black HomeDesk icons — soft AA roundboxes, theme-wheel colors.
 * Folders: small tab + rounded body. Files: round tiles with light glyph lines.
 * File/folder name labels default to white (readable on PNG walls).
 */
static void hd_paint_desk_icon(const hd_comp *comp, int x, int y, int is_dir, int selected,
                               const char *name) {
    int iop = comp->v[HC_ICON];
    int ir = comp->v[HC_CORNER] / 1000;
    u32 base = is_dir ? comp->col[HC_COL_ICONDIR] : comp->col[HC_COL_ICONFILE];
    u32 accent = comp->col[HC_COL_ACCENT];
    u32 face, tab, deep, lift, linec;
    u32 lab = 0x00ffffffu; /* white name under icon */
    int gx = x + (HD_IW - HD_ICON_GW) / 2;
    int gy = y + 1;
    int gw = HD_ICON_GW;
    int gh = is_dir ? 28 : HD_ICON_GH;
    int fr;
    int dark;

    if (ir < 6) ir = 6;
    if (ir > 14) ir = 14;
    fr = ir + 2;
    if (fr > 16) fr = 16;

    dark = (((base >> 16) & 0xff) + ((base >> 8) & 0xff) + (base & 0xff)) < 120;

    /* Soft selection plate behind the glyph. */
    if (selected) {
        if (iop >= 1000)
            os_fb_roundbox(x + 1, y, HD_IW - 2, 40, 12, accent);
        else
            os_fb_roundbox_blend(x + 1, y, HD_IW - 2, 40, 12, accent, 260);
        if (comp->mac_glass)
            os_fb_roundbox_blend(x + 3, y + 1, HD_IW - 6, 1, 0, 0x00ffffffu, 180);
    }

    if (comp->mac_glass && comp->v[HC_SHADOW] > 0)
        os_fb_shadow_soft(gx, gy, gw, gh, is_dir ? ir : fr, 1, 2, 6,
                          140 + comp->v[HC_SHADOW] / 5);

    if (is_dir) {
        tab = dark ? hd_shade_rgb(base, 48) : hd_shade_rgb(base, 30);
        face = base;
        lift = dark ? hd_shade_rgb(base, 36) : hd_shade_rgb(base, 22);
        deep = dark ? hd_shade_rgb(base, -20) : hd_shade_rgb(base, -36);
        /* Always blend path so corner fringe AA softens edges. */
        os_fb_roundbox_blend(gx + 3, gy + 1, 14, 7, 3, tab, iop >= 1000 ? 1000 : iop);
        os_fb_roundbox_blend(gx, gy + 6, gw, gh - 6, ir, face, iop >= 1000 ? 1000 : iop);
        os_fb_roundbox_blend(gx + 1, gy + 7, gw - 2, (gh - 8) / 2, ir > 2 ? ir - 2 : 2, lift,
                             iop >= 1000 ? 720 : (iop * 72) / 100);
        os_fb_roundbox_blend(gx + 2, gy + gh - 4, gw - 4, 2, 1, deep,
                             iop >= 1000 ? 1000 : iop);
        if (comp->mac_glass)
            os_fb_roundbox_blend(gx + 4, gy + 8, gw - 8, 1, 0, 0x00ffffffu, dark ? 180 : 300);
    } else {
        /* Minimal round file tile — light content lines on black. */
        face = base;
        lift = dark ? hd_shade_rgb(base, 40) : hd_shade_rgb(base, 18);
        deep = dark ? hd_shade_rgb(base, -18) : hd_shade_rgb(base, -28);
        linec = dark ? 0x00e8e8edu : hd_shade_rgb(comp->col[HC_COL_INK], 40);
        if (!dark && ((face >> 16) & 0xff) > 200 && ((face >> 8) & 0xff) > 200 &&
            (face & 0xff) > 200)
            linec = hd_shade_rgb(accent, -10);
        os_fb_roundbox_blend(gx + 3, gy, gw - 6, gh, fr, face, iop >= 1000 ? 1000 : iop);
        os_fb_roundbox_blend(gx + 5, gy + 2, gw - 10, gh / 3, fr > 3 ? fr - 3 : 3, lift,
                             iop >= 1000 ? 640 : (iop * 64) / 100);
        os_fb_roundbox_blend(gx + 9, gy + gh / 2 - 1, gw - 18, 2, 1, linec,
                             iop >= 1000 ? 1000 : iop);
        os_fb_roundbox_blend(gx + 9, gy + gh / 2 + 4, gw - 22, 2, 1, linec,
                             iop >= 1000 ? 1000 : iop);
        os_fb_roundbox_blend(gx + 9, gy + gh / 2 + 9, gw - 20, 2, 1, deep,
                             iop >= 1000 ? 1000 : iop);
        if (comp->mac_glass)
            os_fb_roundbox_blend(gx + 7, gy + 2, gw - 14, 1, 0, 0x00ffffffu, dark ? 160 : 320);
    }

    hd_icon_label(comp, x, y + 42, name, selected ? accent : lab);
}

/* Mac-like curved window: soft cascade shadow, glass body/title, left dots. */
static void hd_paint_win(const hd_comp *comp, int win_x, int win_y, int win_w, int win_h,
                         int win_sus, int rad_px, const char *wtitle, const char *status,
                         const char *line2) {
    int wr = rad_px;
    int blur_pad = comp->v[HC_BLUR] / 1000;
    int cop = comp->v[HC_OPACITY];
    int cbody = comp->v[HC_CONTENT];
    int bi, bx, by, spread, str;
    u32 win = comp->col[HC_COL_WIN];
    u32 title = comp->col[HC_COL_TITLE];
    u32 border = comp->col[HC_COL_BORDER];
    u32 ink = comp->col[HC_COL_INK];
    u32 btns[4];
    if (wr < 1) wr = HD_RAD;
    if (wr < 8) wr = 8; /* Mac-like curve floor */
    if (!wtitle) wtitle = "window";
    btns[0] = comp->col[HC_COL_CLOSE];
    btns[1] = comp->col[HC_COL_MIN];
    btns[2] = comp->col[HC_COL_MAX];
    btns[3] = comp->col[HC_COL_SUS];
    /* Shadow first — darkens desk/icons/windows underneath (cascade, no smear). */
    if (comp->mac_glass && comp->v[HC_SHADOW] > 0) {
        spread = 10 + comp->v[HC_SHADOW] / 50;
        if (spread > 28) spread = 28;
        str = 180 + comp->v[HC_SHADOW] / 2;
        if (str > 700) str = 700;
        os_fb_shadow_soft(win_x, win_y, win_w, win_h, wr, 4, 8, spread, str);
    } else {
        if (blur_pad > 0)
            os_fb_roundbox_blend(win_x - blur_pad, win_y - blur_pad, win_w + blur_pad * 2,
                                 win_h + blur_pad * 2, wr + blur_pad, 0x00000000u,
                                 comp->v[HC_SHADOW] / 2 + 100);
        if (comp->v[HC_SHADOW] > 0)
            os_fb_roundbox_blend(win_x + 3, win_y + 5, win_w, win_h, wr, 0x00000000u,
                                 comp->v[HC_SHADOW]);
    }
    /* Border ring — optional. */
    if (!comp->hide_border) {
        if (cop >= 1000)
            os_fb_roundbox(win_x - 2, win_y - 2, win_w + 4, win_h + 4, wr + 2, border);
        else
            os_fb_roundbox_blend(win_x - 2, win_y - 2, win_w + 4, win_h + 4, wr + 2, border, cop);
    }
    /* Body glass. */
    if (cbody >= 1000)
        os_fb_roundbox(win_x, win_y, win_w, win_h, wr, win);
    else
        os_fb_roundbox_blend(win_x, win_y, win_w, win_h, wr, win, cbody);
    /* Title bar chrome + subtle top highlight (glass). */
    if (cop >= 1000) {
        os_fb_roundbox(win_x, win_y, win_w, 28, wr, title);
        os_fb_box(win_x, win_y + 16, win_w, 12, title);
    } else {
        os_fb_roundbox_blend(win_x, win_y, win_w, 28, wr, title, cop);
        os_fb_roundbox_blend(win_x, win_y + 16, win_w, 12, 0, title, cop);
    }
    if (comp->mac_glass)
        os_fb_roundbox_blend(win_x + wr, win_y + 1, win_w - wr * 2, 1, 0, 0x00ffffffu, 280);
    /* Simple Mac-style top-left colored dots (close / min / max / sus). */
    by = win_y + HD_BTN_YOFF;
    if (!comp->hide_btns) {
        for (bi = 0; bi < 4; bi++) {
            bx = win_x + HD_BTN_X0 + bi * HD_BTN_GAP;
            os_fb_circle(bx, by, HD_BTN_R, btns[bi]);
        }
        hd_txt(comp, win_x + HD_BTN_X0 + 4 * HD_BTN_GAP + 8, win_y + 9,
               win_sus ? "suspended" : wtitle, ink, 1);
    } else {
        hd_txt(comp, win_x + 12, win_y + 9, win_sus ? "suspended" : wtitle, ink, 1);
    }
    if (!win_sus) {
        os_fb_text_blend(win_x + 14, win_y + 44, status, ink, 1, cbody);
        if (line2 && line2[0])
            os_fb_text_blend(win_x + 14, win_y + 60, line2, ink, 1, cbody);
    }
}

/* cabbagé folder window. List starts under the path line. ".." is row 0 when not at the floor. */
static void hd_paint_cab(const hd_comp *comp, int win_x, int win_y, int win_w, int win_h,
                         int win_sus, int rad_px, const char *viewpath, char names[][40],
                         const unsigned char *isdir, int ncount, int sel, int show_up) {
    int rows, r, y, shown;
    u32 ink, accent;
    char line[48];
    if (!comp) return;
    ink = comp->col[HC_COL_INK];
    accent = comp->col[HC_COL_ACCENT];
    hd_paint_win(comp, win_x, win_y, win_w, win_h, win_sus, rad_px, "cabbag\xc3\xa9",
                 viewpath && viewpath[0] ? viewpath : "/", 0);
    if (win_sus) return;
    rows = (win_h - 70) / 14;
    if (rows < 1) rows = 1;
    if (rows > 24) rows = 24;
    y = win_y + 58;
    shown = 0;
    if (show_up && shown < rows) {
        os_fb_text(win_x + 14, y, "..", sel == -2 ? accent : ink, 1);
        y += 14;
        shown++;
    }
    for (r = 0; r < ncount && shown < rows; r++) {
        int k = 0, p = 0;
        if (isdir && isdir[r] && p + 1 < (int)sizeof line) line[p++] = '/';
        while (names[r][k] && p + 1 < (int)sizeof line) line[p++] = names[r][k++];
        line[p] = 0;
        os_fb_text(win_x + 14, y, line, r == sel ? accent : ink, 1);
        y += 14;
        shown++;
    }
    if (!shown) os_fb_text(win_x + 14, win_y + 58, "(empty)", ink, 1);
}

/* HomeDesk shell scrollback. putc copies here while sh_cap is set. */
#define SH_ROWS 36
#define SH_COLS 80
static char sh_scr[SH_ROWS][SH_COLS];
static int sh_row, sh_col, sh_view;
static void sh_screen_clear(void) {
    mem_set(sh_scr, 0, sizeof sh_scr);
    sh_row = 0;
    sh_col = 0;
    sh_view = 0;
}
static void sh_screen_nl(void) {
    if (sh_row < SH_ROWS - 1) {
        sh_row++;
        sh_col = 0;
        return;
    }
    mem_move(sh_scr[0], sh_scr[1], (u64)(SH_ROWS - 1) * SH_COLS);
    mem_set(sh_scr[SH_ROWS - 1], 0, SH_COLS);
    sh_col = 0;
}
static void sh_screen_putc(char c) {
    if (c == '\r') {
        sh_col = 0;
        return;
    }
    if (c == '\n') {
        sh_screen_nl();
        return;
    }
    if (c == '\b') {
        if (sh_col > 0) {
            sh_col--;
            sh_scr[sh_row][sh_col] = 0;
        }
        return;
    }
    if ((unsigned char)c < 32 || (unsigned char)c > 126) return;
    if (sh_col >= SH_COLS) sh_screen_nl();
    sh_scr[sh_row][sh_col++] = (char)c;
}
static void sh_screen_puts(const char *s) {
    if (!s) return;
    while (*s) sh_screen_putc(*s++);
}

/* HomeDesk shell window. Scrollback is sh_scr; the input line is separate. */
static void hd_paint_shell(const hd_comp *comp, int win_x, int win_y, int win_w, int win_h,
                           int win_sus, int rad_px, const char *prompt, const char *line,
                           int pos) {
    int body_y, st_y, cols, rows, vis, end, start, r, c, plen, off, logical;
    int cx, cy;
    char rowb[82];
    u32 shell = 0x0018181cu;
    u32 shell_ink = 0x00e8e8edu;
    u32 accent = comp ? comp->col[HC_COL_ACCENT] : 0x0000e5ffu;
    if (!prompt) prompt = "> ";
    if (!line) line = "";
    if (pos < 0) pos = 0;
    hd_paint_win(comp, win_x, win_y, win_w, win_h, win_sus, rad_px, "shell", 0, 0);
    if (win_sus) return;
    body_y = win_y + 32;
    st_y = win_y + win_h - 8;
    if (st_y < body_y + 20) st_y = body_y + 20;
    os_fb_roundbox(win_x + 8, body_y, win_w - 16, st_y - body_y, 6, shell);
    cols = (win_w - 28) / 6;
    if (cols < 8) cols = 8;
    if (cols > SH_COLS) cols = SH_COLS;
    rows = (st_y - body_y - 8) / 10;
    if (rows < 2) rows = 2;
    if (rows > SH_ROWS) rows = SH_ROWS;
    vis = rows - 1;
    end = sh_row - sh_view;
    if (end < 0) end = 0;
    if (end > sh_row) end = sh_row;
    start = end - (vis - 1);
    if (start < 0) start = 0;
    cy = body_y + 4;
    for (r = 0; r < vis; r++) {
        int src = start + r;
        rowb[0] = 0;
        if (src >= 0 && src <= sh_row) {
            for (c = 0; c < cols && c < SH_COLS; c++) {
                char ch = sh_scr[src][c];
                if (!ch) break;
                rowb[c] = ch;
            }
            rowb[c] = 0;
        }
        if (rowb[0]) os_fb_text(win_x + 14, cy, rowb, shell_ink, 1);
        cy += 10;
    }
    plen = 0;
    while (prompt[plen]) plen++;
    {
        int n = 0;
        while (line[n]) n++;
        if (pos > n) pos = n;
        logical = plen + pos;
    }
    off = 0;
    if (logical >= cols) off = logical - (cols - 1);
    c = 0;
    logical = 0;
    while (prompt[logical]) {
        if (logical >= off && c < cols) rowb[c++] = prompt[logical];
        logical++;
    }
    {
        int k = 0;
        while (line[k]) {
            if (logical >= off && c < cols) rowb[c++] = line[k];
            logical++;
            k++;
        }
    }
    rowb[c] = 0;
    os_fb_text(win_x + 14, cy, rowb, accent, 1);
    cx = win_x + 14 + (plen + pos - off) * 6;
    if (cx < win_x + 14) cx = win_x + 14;
    os_fb_box(cx, cy, 1, 8, 0x00f7f9ffu);
}

/*
 * In-desk ted — simple shell-looking editor app.
 * Tabs: File / Edit / Help. Body is a dark terminal pane.
 * menu: 0 none, 1 File, 2 Edit, 3 Help. saveas draws a name field.
 */
static void hd_paint_ted_win(const hd_comp *comp, int win_x, int win_y, int win_w, int win_h,
                             int win_sus, int rad_px, int menu, int saveas, const char *asbuf,
                             const char *desk_dir) {
    char title[48];
    int tn = 0, menu_y, body_y, st_y, rows, row, src, x, col, lend, hoff, bi, cx, cy;
    int tab_x, drop_y, di;
    u32 ink = comp->col[HC_COL_INK];
    u32 accent = comp->col[HC_COL_ACCENT];
    u32 panel = comp->col[HC_COL_PANEL];
    u32 shell = 0x0018181cu;
    u32 shell_ink = 0x00e8e8edu;
    u32 dim = 0x008e8e93u;
    const char *tabs[3] = {"File", "Edit", "Help"};
    const char *file_items[4] = {"New", "Save  ^S", "Save As…", "Quit  ^Q"};
    const char *edit_items[3] = {"Copy  ^C", "Cut   ^X", "Paste ^V"};
    const char *help_items[3] = {"^S save to desk folder", "^A Save As name", "arrows · ^Q quit"};

    title[0] = 0;
    app_s(title, &tn, 46, "ted");
    if (ted_name[0]) {
        app_s(title, &tn, 46, " · ");
        app_s(title, &tn, 46, ted_name);
    }
    if (ted_dirty) app_s(title, &tn, 46, " *");
    hd_paint_win(comp, win_x, win_y, win_w, win_h, win_sus, rad_px, title, 0, 0);
    if (win_sus) return;

    menu_y = win_y + 28;
    body_y = menu_y + 18;
    st_y = win_y + win_h - 18;
    if (st_y < body_y + 40) st_y = body_y + 40;

    /* Menu / tab strip — shell app chrome. */
    os_fb_box(win_x + 6, menu_y, win_w - 12, 16, panel);
    if (comp->mac_glass)
        os_fb_roundbox_blend(win_x + 8, menu_y + 1, win_w - 16, 1, 0, 0x00ffffffu, 200);
    tab_x = win_x + 12;
    for (di = 0; di < 3; di++) {
        int tw = 36;
        if (menu == di + 1)
            os_fb_roundbox(tab_x - 2, menu_y + 1, tw, 14, 4, accent);
        hd_txt(comp, tab_x, menu_y + 4, tabs[di], menu == di + 1 ? 0x00ffffffu : ink, 1);
        tab_x += 42;
    }
    if (desk_dir && desk_dir[0]) {
        char tip[56];
        int k = 0;
        app_s(tip, &k, 54, "dir ");
        {
            int pl = 0;
            while (desk_dir[pl]) pl++;
            if (pl > 24) app_s(tip, &k, 54, desk_dir + (pl - 24));
            else app_s(tip, &k, 54, desk_dir);
        }
        hd_txt(comp, win_x + win_w - 6 - k * 6, menu_y + 4, tip, dim, 1);
    }

    /* Dark shell body. */
    os_fb_roundbox(win_x + 8, body_y, win_w - 16, st_y - body_y - 2, 6, shell);
    if (comp->mac_glass)
        os_fb_roundbox_blend(win_x + 12, body_y + 1, win_w - 24, 1, 0, 0x00ffffffu, 120);

    rows = (st_y - body_y - 8) / 10;
    if (rows < 3) rows = 3;
    if (rows > 40) rows = 40;
    ted_see_n(rows);
    src = ted_top;
    cx = win_x + 14;
    cy = body_y + 4;
    for (row = 0; row < rows; row++) {
        if (src > ted_n) break;
        if (src == ted_n) {
            if (ted_pos != ted_n) break;
            if (ted_n > 0 && tedb[ted_n - 1] != '\n') break;
        }
        lend = ted_le(src);
        hoff = 0;
        col = 0;
        if (ted_pos >= src && ted_pos <= lend) {
            col = ted_pos - src;
            if (col * 6 >= win_w - 36) hoff = (col * 6 - (win_w - 36)) / 6 + 1;
        }
        for (x = 0; x * 6 + 20 < win_w - 16; x++) {
            char ch = ' ';
            u32 attr = shell_ink;
            bi = src + hoff + x;
            if (bi < lend && bi < ted_n) {
                ch = (char)tedb[bi];
                if (ch < 32) ch = ' ';
            }
            if (bi == ted_pos && bi <= lend) {
                os_fb_box(win_x + 12 + x * 6, body_y + 3 + row * 10, 6, 9, accent);
                attr = 0x00ffffffu;
                cx = win_x + 12 + x * 6;
                cy = body_y + 3 + row * 10;
            }
            if (ch != ' ') {
                char one[2];
                one[0] = ch;
                one[1] = 0;
                os_fb_text(win_x + 12 + x * 6, body_y + 4 + row * 10, one, attr, 1);
            }
        }
        if (lend >= ted_n) break;
        src = lend + 1;
    }
    /* Hollow cursor at EOF */
    if (ted_pos == ted_n) {
        int ecol = ted_pos - ted_ls(ted_pos) - hoff;
        int erow = ted_ln(ted_pos) - ted_ln(ted_top);
        if (erow >= 0 && erow < rows && ecol >= 0) {
            os_fb_box(win_x + 12 + ecol * 6, body_y + 3 + erow * 10, 6, 9, accent);
            cx = win_x + 12 + ecol * 6;
            cy = body_y + 3 + erow * 10;
        }
    }
    (void)cx;
    (void)cy;

    /* Dropdown menus */
    drop_y = menu_y + 16;
    if (menu == 1) {
        os_fb_roundbox(win_x + 10, drop_y, 110, 4 * 16 + 8, 6, panel);
        if (comp->mac_glass)
            os_fb_shadow_soft(win_x + 10, drop_y, 110, 4 * 16 + 8, 6, 1, 2, 6, 200);
        for (di = 0; di < 4; di++)
            hd_txt(comp, win_x + 18, drop_y + 6 + di * 16, file_items[di], ink, 1);
    } else if (menu == 2) {
        os_fb_roundbox(win_x + 52, drop_y, 110, 3 * 16 + 8, 6, panel);
        for (di = 0; di < 3; di++)
            hd_txt(comp, win_x + 60, drop_y + 6 + di * 16, edit_items[di], ink, 1);
    } else if (menu == 3) {
        os_fb_roundbox(win_x + 94, drop_y, 160, 3 * 16 + 8, 6, panel);
        for (di = 0; di < 3; di++)
            hd_txt(comp, win_x + 102, drop_y + 6 + di * 16, help_items[di], ink, 1);
    }

    /* Save As field */
    if (saveas) {
        char line[80];
        int k = 0;
        os_fb_roundbox(win_x + 10, st_y - 22, win_w - 20, 18, 4, 0x00ffffffu);
        app_s(line, &k, 78, "Save As: ");
        if (asbuf && asbuf[0]) app_s(line, &k, 78, asbuf);
        app_s(line, &k, 78, "_");
        hd_txt(comp, win_x + 16, st_y - 18, line, accent, 1);
    } else {
        char st[80];
        int k = 0;
        os_fb_box(win_x + 8, st_y - 2, win_w - 16, 16, panel);
        if (ted_arm)
            app_s(st, &k, 78, "unsaved — ^Q again quits · Esc cancels");
        else {
            app_s(st, &k, 78, "^S save  ^A as  ^Q quit  ^C/^X/^V  File/Edit tabs");
            if (ted_dirty) app_s(st, &k, 78, " *");
        }
        hd_txt(comp, win_x + 12, st_y + 2, st, dim, 1);
    }
}

/* Desk-snap arena covers up to 1920×1200 (see HD_DESK_SNAP). Use live sh_* size. */
#define HD_SNAP_MAX_W 1920
#define HD_SNAP_MAX_H 1200
#define HD_SNAP_W HD_SNAP_MAX_W
#define HD_SNAP_H HD_SNAP_MAX_H

/* Keep = persist to disk; timeout / Revert = undo (Windows/Mint-style). */
#define HD_RES_DLG_W 380
#define HD_RES_DLG_H 168
#define HD_RES_COUNTDOWN 15
static void hd_paint_res_prompt(const hd_comp *comp, int ask_w, int ask_h, int got_w, int got_h,
                                int warn, int left) {
    int dx = (sh_w - HD_RES_DLG_W) / 2;
    int dy = (sh_h - HD_RES_DLG_H) / 2;
    char line[64];
    int k;
    u32 ink = comp->col[HC_COL_INK];
    u32 accent = comp->col[HC_COL_ACCENT];
    u32 panel = comp->col[HC_COL_PANEL];
    if (dx < 8) dx = 8;
    if (dy < 8) dy = 8;
    if (comp->mac_glass && comp->v[HC_SHADOW] > 0)
        os_fb_shadow_soft(dx, dy, HD_RES_DLG_W, HD_RES_DLG_H, 12, 2, 5, 14, 280);
    os_fb_roundbox(dx, dy, HD_RES_DLG_W, HD_RES_DLG_H, 12, panel);
    os_fb_roundbox(dx, dy, HD_RES_DLG_W, 28, 12, accent);
    os_fb_box(dx, dy + 16, HD_RES_DLG_W, 12, accent);
    os_fb_text(dx + 14, dy + 9, "Keep these display settings?", 0x00ffffffu, 1);
    k = 0;
    app_s(line, &k, 62, "asked ");
    {
        int v = ask_w, ti = 0, j;
        char t[12];
        if (!v) t[ti++] = '0';
        else
            while (v && ti < 11) {
                t[ti++] = (char)('0' + (v % 10));
                v /= 10;
            }
        for (j = ti - 1; j >= 0 && k + 1 < 62; j--) line[k++] = t[j];
        line[k++] = 'x';
        v = ask_h;
        ti = 0;
        if (!v) t[ti++] = '0';
        else
            while (v && ti < 11) {
                t[ti++] = (char)('0' + (v % 10));
                v /= 10;
            }
        for (j = ti - 1; j >= 0 && k + 1 < 62; j--) line[k++] = t[j];
    }
    app_s(line, &k, 62, "  now ");
    {
        int v = got_w, ti = 0, j;
        char t[12];
        if (!v) t[ti++] = '0';
        else
            while (v && ti < 11) {
                t[ti++] = (char)('0' + (v % 10));
                v /= 10;
            }
        for (j = ti - 1; j >= 0 && k + 1 < 62; j--) line[k++] = t[j];
        line[k++] = 'x';
        v = got_h;
        ti = 0;
        if (!v) t[ti++] = '0';
        else
            while (v && ti < 11) {
                t[ti++] = (char)('0' + (v % 10));
                v /= 10;
            }
        for (j = ti - 1; j >= 0 && k + 1 < 62; j--) line[k++] = t[j];
    }
    line[k] = 0;
    os_fb_text(dx + 14, dy + 40, line, ink, 1);
    if (warn == 1)
        os_fb_text(dx + 14, dy + 56, "Clamped to LFB limit.", 0x00ff3b30u, 1);
    else if (warn == 2)
        os_fb_text(dx + 14, dy + 56, "Below usable floor — bumped up.", 0x00ff9500u, 1);
    else
        os_fb_text(dx + 14, dy + 56, "Keep saves permanently. No click = revert.", 0x008e8e93u, 1);
    k = 0;
    app_s(line, &k, 62, "Reverting in ");
    {
        int v = left > 0 ? left : 0, ti = 0, j;
        char t[8];
        if (!v) t[ti++] = '0';
        else
            while (v && ti < 7) {
                t[ti++] = (char)('0' + (v % 10));
                v /= 10;
            }
        for (j = ti - 1; j >= 0 && k + 1 < 62; j--) line[k++] = t[j];
    }
    app_s(line, &k, 62, "s");
    os_fb_text(dx + 14, dy + 74, line, accent, 1);
    os_fb_roundbox(dx + 24, dy + HD_RES_DLG_H - 48, 150, 28, 8, accent);
    os_fb_text(dx + 48, dy + HD_RES_DLG_H - 40, "Keep (save)", 0x00ffffffu, 1);
    os_fb_roundbox(dx + 200, dy + HD_RES_DLG_H - 48, 150, 28, 8, 0x00d1d1d6u);
    os_fb_text(dx + 236, dy + HD_RES_DLG_H - 40, "Revert", ink, 1);
    os_fb_text(dx + 14, dy + HD_RES_DLG_H - 16, "Enter=Keep  Esc=Revert", 0x008e8e93u, 1);
}

/* —— File meta / timestamps (sidecar *.meta + user stamp.policy) —— */
static int hd_machine_stamps_on(void) {
    char p[96];
    u32 got = 0;
    char b[8];
    hd_user_path(p, 96, "stamp.policy");
    if (ifs_read(p, (u8 *)b, 7, &got) || got < 1) return 1; /* default: record */
    return !(b[0] == '0');
}
static void hd_set_machine_stamps(int on) {
    char p[96];
    hd_user_path(p, 96, "stamp.policy");
    ifs_put(p, on ? "1\n" : "0\n");
}
static void hd_meta_name(char *o, int cap, const char *name) {
    int i = 0, j = 0;
    if (!o || cap < 6) return;
    while (name[j] && i + 6 < cap) o[i++] = name[j++];
    o[i++] = '.';
    o[i++] = 'm';
    o[i++] = 'e';
    o[i++] = 't';
    o[i++] = 'a';
    o[i] = 0;
}
/* tiny substring check without libc */
static int hd_has_sub(const char *s, const char *sub) {
    int i, j;
    if (!s || !sub || !sub[0]) return 0;
    for (i = 0; s[i]; i++) {
        for (j = 0; sub[j] && s[i + j] == sub[j]; j++) {
        }
        if (!sub[j]) return 1;
    }
    return 0;
}
static int hd_file_nostamp(const char *view, const char *name) {
    char prev[96], meta[48], path_body[64];
    u32 got = 0;
    int r;
    if (!hd_machine_stamps_on()) return 1;
    hd_meta_name(meta, 48, name);
    ifs_path(prev, 96);
    ifs_cd((char *)view);
    r = ifs_read(meta, (u8 *)path_body, 63, &got);
    ifs_cd(prev);
    if (r || got < 7) return 0;
    path_body[got < 63 ? got : 63] = 0;
    return hd_has_sub(path_body, "nostamp 1");
}
static void hd_write_meta(const char *view, const char *name, int nostamp, int clear_time) {
    char prev[96], meta[48], body[80];
    int n = 0;
    hd_meta_name(meta, 48, name);
    if (nostamp) {
        const char *p = "nostamp 1\n";
        while (*p) body[n++] = *p++;
    } else {
        const char *p = "nostamp 0\n";
        while (*p) body[n++] = *p++;
    }
    if (clear_time) {
        const char *p = "mtime 0\nctime 0\n";
        while (*p) body[n++] = *p++;
    }
    body[n] = 0;
    ifs_path(prev, 96);
    ifs_cd((char *)view);
    ifs_put(meta, body);
    ifs_cd(prev);
}

/* Parse "16:9" / "19.5:9" → aspect thousandths (aw_milli : ah_milli). Returns 1 if ok. */
static int hd_parse_aspect(const char *s, int *aw_m, int *ah_m) {
    int ai = 0, af = 0, bi = 0, bf = 0, ad = 0, bd = 0;
    const char *p = s;
    if (!s || !aw_m || !ah_m) return 0;
    while (*p >= '0' && *p <= '9') {
        ai = ai * 10 + (*p - '0');
        p++;
    }
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9' && ad < 3) {
            af = af * 10 + (*p - '0');
            ad++;
            p++;
        }
        while (ad < 3) {
            af *= 10;
            ad++;
        }
        while (*p >= '0' && *p <= '9') p++; /* drop extra fraction digits */
    }
    if (*p != ':') return 0;
    p++;
    while (*p >= '0' && *p <= '9') {
        bi = bi * 10 + (*p - '0');
        p++;
    }
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9' && bd < 3) {
            bf = bf * 10 + (*p - '0');
            bd++;
            p++;
        }
        while (bd < 3) {
            bf *= 10;
            bd++;
        }
        while (*p >= '0' && *p <= '9') p++;
    }
    if (*p && *p != ' ') return 0;
    if (ai < 1 && af < 1) return 0;
    if (bi < 1 && bf < 1) return 0;
    *aw_m = ai * 1000 + af;
    *ah_m = bi * 1000 + bf;
    if (*aw_m < 1 || *ah_m < 1) return 0;
    return 1;
}
/* Parse "1920*1080" / "1920x1080" / "1920.5*1080.25" → integer pixels (rounded).
   Fractional part is milli-pixels (sub-pixel input). Returns 1 if ok. */
static int hd_parse_res_wh(const char *s, int *ow, int *oh) {
    long long wi = 0, wf = 0, hi = 0, hf = 0;
    int wd = 0, hd = 0;
    const char *p = s;
    if (!s || !ow || !oh) return 0;
    while (*p >= '0' && *p <= '9') {
        wi = wi * 10 + (*p - '0');
        p++;
    }
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9' && wd < 3) {
            wf = wf * 10 + (*p - '0');
            wd++;
            p++;
        }
        while (wd < 3) {
            wf *= 10;
            wd++;
        }
        while (*p >= '0' && *p <= '9') p++;
    }
    while (*p == ' ') p++;
    if (*p != '*' && *p != 'x' && *p != 'X') return 0;
    p++;
    while (*p == ' ') p++;
    while (*p >= '0' && *p <= '9') {
        hi = hi * 10 + (*p - '0');
        p++;
    }
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9' && hd < 3) {
            hf = hf * 10 + (*p - '0');
            hd++;
            p++;
        }
        while (hd < 3) {
            hf *= 10;
            hd++;
        }
        while (*p >= '0' && *p <= '9') p++;
    }
    if (*p && *p != ' ') return 0;
    /* round milli-pixels to nearest integer pixel */
    wi = wi * 1000 + wf;
    hi = hi * 1000 + hf;
    *ow = (int)((wi + 500) / 1000);
    *oh = (int)((hi + 500) / 1000);
    if (*ow < 30 || *oh < 30) return 0;
    if (*ow > 7680 || *oh > 4320) return 0;
    return 1;
}
/* Parse spaced form: "1920 * 1080" / "1920.5 * 1080.25" — advances *sp. */
static int hd_try_parse_res_spaced(const char **sp, int *ow, int *oh) {
    const char *p;
    char buf[64];
    int n = 0;
    if (!sp || !*sp) return 0;
    p = *sp;
    while (*p == ' ' || *p == '\t') p++;
    if (*p < '0' || *p > '9') return 0;
    while ((*p >= '0' && *p <= '9') || *p == '.') {
        if (n + 1 < 64) buf[n++] = *p;
        p++;
    }
    while (*p == ' ' || *p == '\t') p++;
    if (*p != '*' && *p != 'x' && *p != 'X') return 0;
    if (n + 1 < 64) buf[n++] = (*p == '*' ? '*' : 'x');
    p++;
    while (*p == ' ' || *p == '\t') p++;
    if (*p < '0' || *p > '9') return 0;
    while ((*p >= '0' && *p <= '9') || *p == '.') {
        if (n + 1 < 64) buf[n++] = *p;
        p++;
    }
    buf[n] = 0;
    if (!hd_parse_res_wh(buf, ow, oh)) return 0;
    *sp = p;
    return 1;
}
/* Design canvas for an aspect (thousandths), ~480 on the short side. */
static void hd_design_for_aspect(int aw_m, int ah_m, int *vw, int *vh) {
    int short_side = 480;
    if (aw_m >= ah_m) {
        /* landscape / square */
        *vh = short_side;
        *vw = (int)(((long long)short_side * aw_m + ah_m / 2) / ah_m);
    } else {
        /* portrait */
        *vw = short_side;
        *vh = (int)(((long long)short_side * ah_m + aw_m / 2) / aw_m);
    }
    if (*vw < 30) *vw = 30;
    if (*vh < 30) *vh = 30;
    if (*vw > 7680) *vw = 7680;
    if (*vh > 4320) *vh = 4320;
}

/* HomeDesk shell session. Separate process swaps this with the kernel shell. */
static void sh_task_start(void);
static void sh_task_stop(void);
static void shell_take(const char *line);
static int hd_shell_same; /* 0 = separate process (default), 1 = same process */
static int sh_sep_armed;
static int hd_open;
struct sh_sess {
    struct ifs_cwd cwd;
    int nvars, nlists, nlines, ndef;
    int last_ok, pipes_n, prompt_user, prompt_dir, prompt_last;
    int tasm_rec, tasm_len, tasm_depth, tasm_left, direct_rec;
    int list_rec, list_depth, list_from;
    int loop_rec, loop_depth, loop_from, loop_while;
    int if_open, if_yes, install_rec;
    int def_rec, def_depth, def_from, def_acc_len;
    int brk, cont, stop_run, script_busy;
    char list_hold[32];
    char def_hold[32];
    char *loop_cond;
    char listn[MAXLIST][32];
    int lista[MAXLIST], listb[MAXLIST];
    char defn[MAXDEF][32];
    char *defb[MAXDEF];
    char *def_acc;
    int def_acc_cap;
    char tasm_buf[4096];
    char last_cmd[160];
};
static struct sh_sess sh_desk;
static struct sh_sess sh_kern;

static void sh_sess_save(struct sh_sess *s) {
    ifs_cwd_save(&s->cwd);
    s->nvars = nvars;
    s->nlists = nlists;
    s->nlines = nlines;
    s->ndef = ndef;
    s->last_ok = last_ok;
    s->pipes_n = pipes_n;
    s->prompt_user = prompt_user;
    s->prompt_dir = prompt_dir;
    s->prompt_last = prompt_last;
    s->tasm_rec = tasm_rec;
    s->tasm_len = tasm_len;
    s->tasm_depth = tasm_depth;
    s->tasm_left = tasm_left;
    s->direct_rec = direct_rec;
    s->list_rec = list_rec;
    s->list_depth = list_depth;
    s->list_from = list_from;
    s->loop_rec = loop_rec;
    s->loop_depth = loop_depth;
    s->loop_from = loop_from;
    s->loop_while = loop_while;
    s->if_open = if_open;
    s->if_yes = if_yes;
    s->install_rec = install_rec;
    s->def_rec = def_rec;
    s->def_depth = def_depth;
    s->def_from = def_from;
    s->def_acc_len = def_acc_len;
    s->brk = brk;
    s->cont = cont;
    s->stop_run = stop_run;
    s->script_busy = script_busy;
    mem_copy(s->list_hold, list_hold, 32);
    mem_copy(s->def_hold, def_hold, 32);
    mem_copy(s->listn, listn, sizeof s->listn);
    mem_copy(s->lista, lista, sizeof s->lista);
    mem_copy(s->listb, listb, sizeof s->listb);
    mem_copy(s->defn, defn, sizeof s->defn);
    mem_copy(s->tasm_buf, tasm_buf, sizeof s->tasm_buf);
    mem_copy(s->last_cmd, last_cmd, sizeof s->last_cmd);
    {
        struct tpl_ctx *dest = (s == &sh_desk) ? &ctx_desk : &ctx_kern;
        int cross = dest != ctx;
        int di;
        /* Clone rewinds the destination pool. Copy def text after that. */
        if (cross) tpl_ctx_clone(dest, ctx ? ctx : &ctx_kern);
        else ctx_flush();
        if (cross) {
            s->loop_cond = loop_cond ? tpl_strdup_p(&dest->pool, loop_cond) : 0;
            s->def_acc = def_acc ? tpl_strdup_p(&dest->pool, def_acc) : 0;
            for (di = 0; di < MAXDEF; di++)
                s->defb[di] = (di < ndef && defb[di]) ? tpl_strdup_p(&dest->pool, defb[di]) : 0;
        } else {
            s->loop_cond = loop_cond;
            s->def_acc = def_acc;
            for (di = 0; di < MAXDEF; di++) s->defb[di] = defb[di];
        }
        s->def_acc_cap = s->def_acc ? s->def_acc_len + 1 : 0;
    }
}
static void sh_sess_load(const struct sh_sess *s) {
    struct tpl_ctx *dest = (s == &sh_desk) ? &ctx_desk : &ctx_kern;
    /* Bind first. Vars and lines live in that pool, and binding flushes
       the outgoing shell with its own counts still intact. */
    ctx_bind(dest);
    nlists = s->nlists;
    ndef = s->ndef;
    last_ok = s->last_ok;
    pipes_n = s->pipes_n;
    prompt_user = s->prompt_user;
    prompt_dir = s->prompt_dir;
    prompt_last = s->prompt_last;
    tasm_rec = s->tasm_rec;
    tasm_len = s->tasm_len;
    tasm_depth = s->tasm_depth;
    tasm_left = s->tasm_left;
    direct_rec = s->direct_rec;
    list_rec = s->list_rec;
    list_depth = s->list_depth;
    list_from = s->list_from;
    loop_rec = s->loop_rec;
    loop_depth = s->loop_depth;
    loop_from = s->loop_from;
    loop_while = s->loop_while;
    if_open = s->if_open;
    if_yes = s->if_yes;
    install_rec = s->install_rec;
    def_rec = s->def_rec;
    def_depth = s->def_depth;
    def_from = s->def_from;
    def_acc_len = s->def_acc_len;
    brk = s->brk;
    cont = s->cont;
    stop_run = s->stop_run;
    script_busy = s->script_busy;
    mem_copy(list_hold, s->list_hold, 32);
    mem_copy(def_hold, s->def_hold, 32);
    mem_copy(listn, s->listn, sizeof s->listn);
    mem_copy(lista, s->lista, sizeof s->lista);
    mem_copy(listb, s->listb, sizeof s->listb);
    mem_copy(defn, s->defn, sizeof s->defn);
    mem_copy(tasm_buf, s->tasm_buf, sizeof s->tasm_buf);
    mem_copy(last_cmd, s->last_cmd, sizeof s->last_cmd);
    loop_cond = s->loop_cond;
    def_acc = s->def_acc;
    def_acc_cap = s->def_acc_cap;
    {
        int di;
        for (di = 0; di < MAXDEF; di++) defb[di] = s->defb[di];
    }
    ifs_cwd_load(&s->cwd);
}

static char sh_hist[HISTN][HISTC];
static int sh_hist_n, sh_hist_at;
static char sh_hist_cur[HISTC];
static void sh_hist_fork(void) {
    int i;
    sh_hist_n = hist_n;
    if (sh_hist_n < 0) sh_hist_n = 0;
    if (sh_hist_n > HISTN) sh_hist_n = HISTN;
    sh_hist_at = sh_hist_n;
    mem_copy(sh_hist_cur, hist_cur, HISTC);
    for (i = 0; i < HISTN; i++) mem_copy(sh_hist[i], hist_slot(i), HISTC);
}
static void sh_hist_push(const char *s) {
    int i = 0, k, same;
    if (!s || !s[0]) return;
    if (sh_hist_n > 0) {
        same = 1;
        k = 0;
        while (s[k] || sh_hist[sh_hist_n - 1][k]) {
            if (s[k] != sh_hist[sh_hist_n - 1][k]) {
                same = 0;
                break;
            }
            if (!s[k]) break;
            k++;
        }
        if (same) {
            sh_hist_at = sh_hist_n;
            return;
        }
    }
    if (sh_hist_n >= HISTN) {
        mem_move(sh_hist[0], sh_hist[1], (u64)(HISTN - 1) * HISTC);
        sh_hist_n = HISTN - 1;
    }
    while (s[i] && i < HISTC - 1) {
        sh_hist[sh_hist_n][i] = s[i];
        i++;
    }
    sh_hist[sh_hist_n][i] = 0;
    sh_hist_n++;
    sh_hist_at = sh_hist_n;
}
static void sh_hist_load_line(char *buf, int max, int *n, int *pos, const char *s) {
    int i = 0;
    if (!s) s = "";
    while (s[i] && i + 1 < max) {
        buf[i] = s[i];
        i++;
    }
    buf[i] = 0;
    *n = i;
    if (pos) *pos = i;
}
static void sh_hist_up(char *buf, int max, int *n, int *pos) {
    int i = 0;
    if (sh_hist_n <= 0 || sh_hist_at <= 0) return;
    if (sh_hist_at == sh_hist_n) {
        while (buf[i] && i < HISTC - 1) {
            sh_hist_cur[i] = buf[i];
            i++;
        }
        sh_hist_cur[i] = 0;
    }
    sh_hist_at--;
    sh_hist_load_line(buf, max, n, pos, sh_hist[sh_hist_at]);
}
static void sh_hist_down(char *buf, int max, int *n, int *pos) {
    if (sh_hist_at >= sh_hist_n) return;
    sh_hist_at++;
    if (sh_hist_at >= sh_hist_n) sh_hist_load_line(buf, max, n, pos, sh_hist_cur);
    else sh_hist_load_line(buf, max, n, pos, sh_hist[sh_hist_at]);
}

static void sh_cwd_path(const struct ifs_cwd *c, char *d, int n) {
    int i, p = 0, k;
    if (!d || n < 2) return;
    if (!c || !c->ready || c->cur < 0 || c->depth <= 0) {
        d[0] = '/';
        d[1] = 0;
        return;
    }
    for (i = 1; i <= c->depth && p < n - 1; i++) {
        d[p++] = '/';
        k = 0;
        while (c->dnm[i][k] && p < n - 1) d[p++] = c->dnm[i][k++];
    }
    d[p] = 0;
}
static void sh_prompt_from(int defr, int lrec, int orec, int trec, int drec, int irec, int puser,
                           int pdir, const char *path, char *o, int cap) {
    int n = 0;
    if (!o || cap < 4) return;
    o[0] = 0;
    if (defr) {
        app_s(o, &n, cap - 1, "def> ");
        return;
    }
    if (lrec) {
        app_s(o, &n, cap - 1, "list> ");
        return;
    }
    if (orec) {
        app_s(o, &n, cap - 1, "loop> ");
        return;
    }
    if (drec) {
        app_s(o, &n, cap - 1, "direct> ");
        return;
    }
    if (trec) {
        app_s(o, &n, cap - 1, "tasm> ");
        return;
    }
    if (irec) {
        app_s(o, &n, cap - 1, "install> ");
        return;
    }
    if (puser && user_name[0]) app_s(o, &n, cap - 2, user_name);
    if (pdir && path && path[0]) {
        if (n && n < cap - 2) o[n++] = ' ';
        app_s(o, &n, cap - 2, path);
    }
    if (n < cap - 2) o[n++] = '>';
    if (n < cap - 1) o[n++] = ' ';
    o[n] = 0;
}
static void sh_prompt_now(char *o, int cap) {
    char path[64];
    int use_desk = sh_sep_armed && !hd_shell_same && !sh_proc_sep;
    if (use_desk) {
        sh_cwd_path(&sh_desk.cwd, path, 64);
        sh_prompt_from(sh_desk.def_rec, sh_desk.list_rec, sh_desk.loop_rec, sh_desk.tasm_rec,
                       sh_desk.direct_rec, sh_desk.install_rec, sh_desk.prompt_user,
                       sh_desk.prompt_dir, path, o, cap);
    } else {
        ifs_path(path, 64);
        sh_prompt_from(def_rec, list_rec, loop_rec, tasm_rec, direct_rec, install_rec, prompt_user,
                       prompt_dir, path, o, cap);
    }
}

static int sh_gx, sh_gy, sh_gw, sh_gh, sh_grad, sh_mx, sh_my;
static const hd_comp *sh_gcomp;
static char sh_vis_pr[96];
static const char *sh_vis_line;
static int sh_vis_pos;
static void hd_shell_pump(void) {
    int pad, ux, uy, uw, uh;
    if (!sh_gcomp || sh_gw < 40 || sh_gh < 40) return;
    hd_paint_shell(sh_gcomp, sh_gx, sh_gy, sh_gw, sh_gh, 0, sh_grad,
                   sh_vis_pr[0] ? sh_vis_pr : "> ", sh_vis_line ? sh_vis_line : "", sh_vis_pos);
    pad = 16;
    ux = sh_gx - pad;
    uy = sh_gy - pad;
    uw = sh_gw + pad * 2;
    uh = sh_gh + pad * 2;
    if (ux < 0) {
        uw += ux;
        ux = 0;
    }
    if (uy < 0) {
        uh += uy;
        uy = 0;
    }
    if (ux + uw > sh_w) uw = sh_w - ux;
    if (uy + uh > sh_h) uh = sh_h - uy;
    os_fb_cursor_hide();
    if (uw > 0 && uh > 0) os_fb_present_rect(ux, uy, uw, uh);
    os_fb_cursor(sh_mx, sh_my, 0, 0, 0);
}
static void hd_shell_exec(const char *line) {
    char pr[96];
    int sep = !hd_shell_same;
    sh_prompt_now(pr, 96);
    if (!sep && prompt_last && line && line[0]) {
        log_quiet = 1;
        log_text(pr);
        log_text(line);
        log_ch('\n');
        log_quiet = 0;
    }
    sh_proc_sep = sep;
    sh_cap = 1;
    log_quiet = 1;
    sh_sep_exit = 0;
    if (sep) {
        sh_sess_save(&sh_kern);
        sh_sess_load(&sh_desk);
    }
    if (line && line[0]) {
        int k = 0;
        while (line[k] && k < 159) {
            last_cmd[k] = line[k];
            k++;
        }
        last_cmd[k] = 0;
    }
    sh_prompt_now(sh_vis_pr, 96);
    sh_vis_line = "";
    sh_vis_pos = 0;
    sh_wait_paint = hd_shell_pump;
    sh_wait_tsc = 0;
    shell_take(line);
    sh_wait_paint = 0;
    if (sep) {
        if (halted) {
            halted = 0;
            if (!sh_sep_exit) {
                eko("shell process ended");
                sh_sep_exit = 1;
            }
        }
        sh_sess_save(&sh_desk);
        sh_sess_load(&sh_kern);
    }
    sh_cap = 0;
    log_quiet = 0;
    sh_proc_sep = 0;
}
static void hd_shell_attach(void) {
    sh_screen_clear();
    sh_view = 0;
    /* Same line the kernel shell prints on clear. */
    sh_screen_puts("infinit OS 0.0003 Longview\n");
    if (hd_shell_same) {
        sh_task_stop();
        sh_sep_armed = 0;
    } else {
        sh_sess_save(&sh_desk);
        sh_hist_fork();
        sh_task_start();
        sh_sep_armed = 1;
    }
}
static void hd_shell_set_mode(int same, int open) {
    int was = hd_shell_same;
    hd_shell_same = same ? 1 : 0;
    if (!open || hd_shell_same == was) return;
    if (hd_shell_same) {
        sh_task_stop();
        sh_sep_armed = 0;
        sh_screen_puts("now the kernel shell process\n");
    } else {
        sh_sess_save(&sh_desk);
        sh_hist_fork();
        sh_task_start();
        sh_sep_armed = 1;
        sh_screen_puts("now a separate process\n");
    }
}
static void sh_shell_closed(void) {
    sh_task_stop();
    sh_sep_armed = 0;
    sh_gcomp = 0;
    sh_wait_paint = 0;
}
static void hd_shell_grow(int *x, int *y, int *w, int *h) {
    if (*w >= 520 && *h >= 300) return;
    *w = 560;
    *h = 340;
    if (*w > sh_w - 16) *w = sh_w - 16;
    if (*h > sh_h - 24) *h = sh_h - 24;
    if (*w < 200) *w = 200;
    if (*h < 140) *h = 140;
    if (*x + *w > sh_w) *x = 8;
    if (*y + *h > sh_h) *y = 24;
    if (*x < 0) *x = 0;
    if (*y < 0) *y = 0;
}

/* Open a file the way a desktop icon does. A directory is the caller's job.
 * 2 = script ran, 3 = picture shown, 0 = ted loaded, else ted_load_buf's code. */
static int hd_leaf_ok(const char *s) {
    int n = 0;
    if (!s || !s[0]) return 0;
    if (s[0] == '.' && (!s[1] || (s[1] == '.' && !s[2]))) return 0;
    while (s[n]) {
        unsigned char c = (unsigned char)s[n];
        if (c <= 32 || c == '/' || c >= 127) return 0;
        n++;
        if (n >= 40) return 0;
    }
    return 1;
}

/* 1 when query is a case-insensitive prefix of name. */
static int hd_prefix(const char *q, const char *name) {
    int a = 0;
    if (!q || !q[0] || !name) return 0;
    while (q[a] && name[a]) {
        char ca = q[a], cb = name[a];
        if (ca >= 'A' && ca <= 'Z') ca = (char)(ca - 'A' + 'a');
        if (cb >= 'A' && cb <= 'Z') cb = (char)(cb - 'A' + 'a');
        if (ca != cb) return 0;
        a++;
    }
    return q[a] == 0;
}

static void hd_join(char *dst, int cap, const char *dir, const char *leaf) {
    int k = 0;
    if (!dst || cap < 2) return;
    if (!dir) dir = "";
    while (dir[k] && k + 1 < cap) {
        dst[k] = dir[k];
        k++;
    }
    if (k > 0 && dst[k - 1] != '/' && k + 1 < cap) dst[k++] = '/';
    while (leaf && *leaf && k + 1 < cap) dst[k++] = *leaf++;
    dst[k] = 0;
}

/* A free leaf in the current directory. 0 = wrote dst. */
static int hd_fresh_name(char *dst, int cap, const char *base) {
    char try[40];
    int n, i, len = 0;
    u32 sz;
    if (!dst || cap < 2 || !base || !base[0]) return -1;
    while (base[len]) len++;
    if (ifs_stat(base, &sz) == -1) {
        i = 0;
        while (base[i] && i + 1 < cap) {
            dst[i] = base[i];
            i++;
        }
        dst[i] = 0;
        return 0;
    }
    for (n = 2; n < 100; n++) {
        int t = n, digs[4], nd = 0;
        i = 0;
        while (base[i] && i < 34) {
            try[i] = base[i];
            i++;
        }
        try[i++] = '-';
        while (t && nd < 4) {
            digs[nd++] = t % 10;
            t /= 10;
        }
        while (nd) try[i++] = (char)('0' + digs[--nd]);
        try[i] = 0;
        if (ifs_stat(try, &sz) == -1) {
            i = 0;
            while (try[i] && i + 1 < cap) {
                dst[i] = try[i];
                i++;
            }
            dst[i] = 0;
            return 0;
        }
    }
    return -1;
}

/* Copy file bytes. Directories return -2. 0 = stored. */
static int hd_file_dup(const char *src, const char *dest) {
    u8 chunk[512];
    u32 sz = 0, off = 0, got;
    int st = ifs_stat(src, &sz);
    if (st == -2) return -2;
    if (st) return -1;
    if (ifs_fill(dest, sz)) return -1;
    while (off < sz) {
        u32 n = sz - off;
        if (n > 512) n = 512;
        got = 0;
        if (ifs_read_range(src, chunk, n, off, &got) || got != n) return -1;
        if (ifs_write_range(dest, chunk, n, off)) return -1;
        off += n;
    }
    return 0;
}

static int hd_open_file(const char *path, const char *name) {
    if (hd_ends_tpl(name)) {
        os_fb_release();
        run_script(path);
        return 2;
    }
    if (hd_ends_png(name)) {
        os_fb_release();
        house_png(path);
        return 3;
    }
    return ted_load_buf(path);
}

static void cmd_homedesk(const char *rest) {
    char names[HD_MAX_ICONS][40];
    unsigned char isdir[HD_MAX_ICONS];
    char walls[HD_MAX_WALL][40];
    unsigned char wall_dir[HD_MAX_WALL];
    char home[96], hidepath[96], btnpath[96], cfgpath[96], comppath[96], pathvis[96], shellpath[96];
    char view[120], path[140];
    char floor[96], status[72], clock[16], search[40];
    char wallpath[80], editbuf[24], valbuf[16];
    int n = 0, nw = 0, i, hide = 0, menu = 0, sel = -1, desk_focus = 1;
    int show_path = 0; /* off unless Ctrl+/ or settings — no cwd chrome by default */
    int running = 1, mx, my, mb, pmb = 0, key;
    int win_x = 120, win_y = 70, win_w = 400, win_h = 280;
    int win_on = 0, win_min = 0, win_sus = 0;
    int drag = 0, dx0 = 0, dy0 = 0, resize = 0;
    int idrag = -1, idrag_x = 0, idrag_y = 0, prev_ix = 0, prev_iy = 0;
    int btn_x = 296, btn_y = 4, btn_w = HD_BTN_DEF_W, btn_h = HD_BTN_DEF_H;
    int btn_drag = 0, bdx = 0, bdy = 0, hover = 0, btn_moved = 0;
    /* Right-click file menu + clipboard + properties */
    int ctx_on = 0, ctx_x = 0, ctx_y = 0, ctx_sel = -1, props_on = 0;
    char clip_path[140], clip_name[40];
    int clip_cut = 0, clip_ok = 0;
    char stamp_path[96];
    int search_on = 0, search_n = 0;
    int term_on = 0, term_n = 0, term_pos = 0; /* in-desk shell — same runner as the kernel */
    int cab_on = 0, cab_sel = -1; /* cabbagé folder window */
    int term_dirty = 0; /* type/backspace: window-local present, not full desk */
    int desk_menu = 0, shpref_on = 0;
    int ctx_hi = 0, desk_hi = 0, pref_hi = 0, menu_row = 0, menu_col = 0;
    int ren_on = 0, ren_n = 0, ren_mode = 0;
    char ren_buf[40], ren_old[40];
    char *term;
    /* In-desk ted — shell-looking editor with File/Edit/Help tabs. */
    int ted_on = 0, ted_menu = 0, ted_saveas = 0, ted_asn = 0, ted_ui = 0;
    char ted_asbuf[72];
    int bright = 128, slide = 1, slide_sec = 8, wall_i = 0, last_sec = -1, tick = 0;
    int comp_on = 0, slide_drag = -1, edit_row = -1, edit_n = 0;
    int comp_tab = 0, col_sel = 0, wheel_drag = 0, wall_zoom_drag = 0;
    int comp_light = 0, under_ok = 0, apply_desk = 0;
    int desk_snap_ok = 0, snap_need = 0;
    /* Res keep/revert — Keep persists; timeout auto-reverts (Windows/Mint-style). */
    int res_prompt = 0, res_warn = 0, res_left = 0, res_last_sec = -1, res_light = 0;
    int res_prev_w = 0, res_prev_h = 0;
    int res_ask_w = 0, res_ask_h = 0, res_got_w = 0, res_got_h = 0;
    int prev_wx = 120, prev_wy = 70, prev_ww = 400, prev_wh = 280;
    int last_mi = -1; /* clock shows HH:MM — dirty on minute, not every second */
    int rad_px, wait_ms, nudge;
    int cx0 = HC_CX, cy0 = HC_CY, crow = HC_CROW;
    hd_comp comp;
    if (!pool_fit(&hd_term, &hd_term_cap, 256)) {
        eko("memory full");
        return;
    }
    term = hd_term;
    term[0] = 0;
    ted_asbuf[0] = 0;
    /* Default paper is a soft Mac desktop blue-gray. */
    int br = 58, bg = 72, bb = 96;
    u32 paper, ink, accent, bar;
    int hd_do_jit = 1, hd_net = 0, hd_pxpersist = 0;
    int hd_aw_m = 0, hd_ah_m = 0; /* aspect thousandths; 0 = unset */
    int hd_have_res = 0, hd_rw = 0, hd_rh = 0;
    int hd_vw = 640, hd_vh = 480; /* design canvas */
    const char *rp = rest ? rest : "";

    if (hd_open) {
        eko("homedesk is open");
        last_ok = 0;
        return;
    }
    if (!user_name[0]) {
        eko("homedesk: login first");
        last_ok = 0;
        return;
    }
    hd_user_path(home, 96, 0);
    hd_user_path(hidepath, 96, "homedesk.hide");
    hd_user_path(btnpath, 96, "homedesk.btn");
    hd_user_path(cfgpath, 96, "homedesk.cfg");
    hd_user_path(comppath, 96, "homedesk.comp");
    hd_user_path(pathvis, 96, "homedesk.path");
    hd_user_path(shellpath, 96, "homedesk.shell");
    hd_user_path(stamp_path, 96, "stamp.policy");
    clip_path[0] = 0;
    clip_name[0] = 0;
    hd_comp_load(comppath, &comp);
    /* Parameters: homedesk 16:9 1920*1080 | fbobjects | mode=… | border=0 | … */
    skipsp(&rp);
    while (*rp) {
        char key[48], val[48];
        int ki = 0, vi = 0;
        int aw_m = 0, ah_m = 0, rw = 0, rh = 0;
        /* "1920 * 1080" with spaces around * */
        if (hd_try_parse_res_spaced(&rp, &rw, &rh)) {
            hd_have_res = 1;
            hd_rw = rw;
            hd_rh = rh;
            comp.res_w = rw;
            comp.res_h = rh;
            skipsp(&rp);
            continue;
        }
        /* token may contain ':' or '*' or '.' for aspect / sub-pixel size */
        while (*rp && *rp != ' ' && *rp != '=' && ki < 47) key[ki++] = *rp++;
        key[ki] = 0;
        val[0] = 0;
        if (*rp == '=') {
            rp++;
            while (*rp && *rp != ' ' && vi < 47) val[vi++] = *rp++;
            val[vi] = 0;
        }
        skipsp(&rp);
        if (!key[0]) break;
        /* Aspect: 16:9 16:10 21:9 4:3 5:4 3:2 19.5:9 9:16 (any A:B with decimals) */
        if (!val[0] && hd_parse_aspect(key, &aw_m, &ah_m)) {
            hd_aw_m = aw_m;
            hd_ah_m = ah_m;
            hd_design_for_aspect(aw_m, ah_m, &hd_vw, &hd_vh);
            continue;
        }
        /* Size: 1920*1080  1920x1080  1920.5*1080.25 (sub-pixel → rounded) */
        if (!val[0] && hd_parse_res_wh(key, &rw, &rh)) {
            hd_have_res = 1;
            hd_rw = rw;
            hd_rh = rh;
            comp.res_w = rw;
            comp.res_h = rh;
            continue;
        }
        if (streq(key, "fbmonolith") || streq(key, "monolith"))
            os_fb_store_set(0);
        else if (streq(key, "fbobjects") || streq(key, "objects") || streq(key, "fbpx"))
            os_fb_store_set(1);
        else if (streq(key, "mode")) {
            if (streq(val, "objects") || streq(val, "object") || streq(val, "px"))
                os_fb_store_set(1);
            else
                os_fb_store_set(0);
        } else if (streq(key, "border"))
            comp.hide_border = (val[0] == '0') ? 1 : 0;
        else if (streq(key, "buttons") || streq(key, "btns"))
            comp.hide_btns = (val[0] == '0') ? 1 : 0;
        else if (streq(key, "hideborder"))
            comp.hide_border = 1;
        else if (streq(key, "hidebtns"))
            comp.hide_btns = 1;
        else if (streq(key, "glass") || streq(key, "mac") || streq(key, "macglass")) {
            if (!val[0] || val[0] != '0') {
                comp.mac_glass = 1;
                comp.v[HC_BLUR] = 0;
                if (comp.v[HC_SHADOW] < 300) comp.v[HC_SHADOW] = 420;
            } else
                comp.mac_glass = 0;
        }
        else if (streq(key, "opacity") || streq(key, "glass"))
            comp.v[HC_OPACITY] = val[0] ? eval_val(val) : comp.v[HC_OPACITY];
        else if (streq(key, "panel"))
            comp.v[HC_PANEL] = val[0] ? eval_val(val) : comp.v[HC_PANEL];
        else if (streq(key, "icon"))
            comp.v[HC_ICON] = val[0] ? eval_val(val) : comp.v[HC_ICON];
        else if (streq(key, "text"))
            comp.v[HC_TEXT] = val[0] ? eval_val(val) : comp.v[HC_TEXT];
        else if (streq(key, "content"))
            comp.v[HC_CONTENT] = val[0] ? eval_val(val) : comp.v[HC_CONTENT];
        else if (streq(key, "blur"))
            comp.v[HC_BLUR] = val[0] ? eval_val(val) : comp.v[HC_BLUR];
        else if (streq(key, "corner") || streq(key, "rad"))
            comp.v[HC_CORNER] = val[0] ? eval_val(val) : comp.v[HC_CORNER];
        else if (streq(key, "shadow"))
            comp.v[HC_SHADOW] = val[0] ? eval_val(val) : comp.v[HC_SHADOW];
        else if (streq(key, "dim"))
            comp.v[HC_DIM] = val[0] ? eval_val(val) : comp.v[HC_DIM];
        else if (streq(key, "cursor"))
            comp.v[HC_CURSOR] = val[0] ? eval_val(val) : comp.v[HC_CURSOR];
        else if (streq(key, "wait"))
            comp.v[HC_WAIT] = val[0] ? eval_val(val) : comp.v[HC_WAIT];
        else if (streq(key, "alpha"))
            comp.v[HC_ALPHA] = val[0] ? eval_val(val) : comp.v[HC_ALPHA];
        else if (streq(key, "bright") || streq(key, "k"))
            bright = val[0] ? eval_val(val) : bright;
        else if (streq(key, "slide"))
            slide = val[0] == '0' ? 0 : 1;
        else if (streq(key, "path"))
            show_path = val[0] == '0' ? 0 : 1;
        else if (streq(key, "hide") || streq(key, "hideicons"))
            hide = val[0] == '0' ? 0 : 1;
        else if (streq(key, "jit") || streq(key, "compile"))
            hd_do_jit = val[0] == '0' ? 0 : 1;
        else if (streq(key, "net"))
            hd_net = val[0] == '0' ? 0 : 1;
        else if (streq(key, "pxpersist") || streq(key, "persist"))
            hd_pxpersist = val[0] == '0' ? 0 : 1;
        else if (streq(key, "pxdir") || streq(key, "fbdir")) {
            if (val[0]) os_fb_px_dir_set(val);
        } else if (streq(key, "peer") && val[0]) {
            u32 a = 0, b = 0, c = 0, d = 0, *pp = &a;
            int dots = 0;
            const char *t = val;
            if (streq(val, "bcast") || streq(val, "0"))
                os_fb_px_peer(0);
            else {
                while (*t) {
                    if (*t >= '0' && *t <= '9') {
                        *pp = *pp * 10u + (u32)(*t - '0');
                        if (*pp > 255) break;
                    } else if (*t == '.') {
                        dots++;
                        if (dots == 1) pp = &b;
                        else if (dots == 2) pp = &c;
                        else if (dots == 3) pp = &d;
                        else break;
                    } else
                        break;
                    t++;
                }
                if (dots == 3) os_fb_px_peer((a << 24) | (b << 16) | (c << 8) | d);
            }
        } else if (streq(key, "res") || streq(key, "resolution") || streq(key, "size")) {
            /* res=1920x1080 or res=1920.5*1080.25 */
            int w = 0, h = 0;
            if (val[0] && hd_parse_res_wh(val, &w, &h)) {
                hd_have_res = 1;
                hd_rw = w;
                hd_rh = h;
                comp.res_w = w;
                comp.res_h = h;
            } else if (val[0]) {
                const char *p = val;
                while (*p >= '0' && *p <= '9') {
                    w = w * 10 + (*p - '0');
                    p++;
                }
                if (*p == 'x' || *p == 'X' || *p == '*') p++;
                while (*p >= '0' && *p <= '9') {
                    h = h * 10 + (*p - '0');
                    p++;
                }
                if (w >= 30 && h >= 30) {
                    hd_have_res = 1;
                    hd_rw = w;
                    hd_rh = h;
                    comp.res_w = w;
                    comp.res_h = h;
                }
            }
        } else if (streq(key, "aspect") && val[0]) {
            int aw = 0, ah = 0;
            if (hd_parse_aspect(val, &aw, &ah)) {
                hd_aw_m = aw;
                hd_ah_m = ah;
                hd_design_for_aspect(aw, ah, &hd_vw, &hd_vh);
            }
        } else if (streq(key, "paper") || streq(key, "ink") || streq(key, "accent") ||
                   streq(key, "win") || streq(key, "title") || streq(key, "borderc") ||
                   streq(key, "close") || streq(key, "min") || streq(key, "max") ||
                   streq(key, "sus")) {
            u32 c = 0;
            if (val[0] && parse_color(val, &c)) {
                if (streq(key, "ink")) comp.col[HC_COL_INK] = c;
                else if (streq(key, "accent")) comp.col[HC_COL_ACCENT] = c;
                else if (streq(key, "win")) comp.col[HC_COL_WIN] = c;
                else if (streq(key, "title")) comp.col[HC_COL_TITLE] = c;
                else if (streq(key, "borderc") || streq(key, "paper"))
                    comp.col[streq(key, "paper") ? HC_COL_PANEL : HC_COL_BORDER] = c;
                else if (streq(key, "close")) comp.col[HC_COL_CLOSE] = c;
                else if (streq(key, "min")) comp.col[HC_COL_MIN] = c;
                else if (streq(key, "max")) comp.col[HC_COL_MAX] = c;
                else if (streq(key, "sus")) comp.col[HC_COL_SUS] = c;
            }
        } else if (streq(key, "help") || streq(key, "?")) {
            eko("homedesk 16:9 1920*1080   aspect + size (required together)");
            eko("aspects  16:9 16:10 21:9 4:3 5:4 3:2 19.5:9 9:16  (decimals ok)");
            eko("size     1920*1080  1920x1080  1920.5*1080.25  (sub-pixel → rounded)");
            eko("fbmonolith|fbobjects mode=objects border=0 buttons=1 jit=1 net=1");
            eko("opacity panel blur corner shadow … ink= accent= peer=IP pxdir=fb");
            return;
        }
    }
    /* Aspect alone needs an explicit size (user choice). */
    if (hd_aw_m > 0 && !hd_have_res && !(comp.res_w >= 30 && comp.res_h >= 30)) {
        eko("homedesk: aspect needs a size");
        eko("example:  homedesk 16:9 1920*1080");
        eko("          homedesk 19.5:9 2538*1170");
        eko("          homedesk 9:16 1080*1920");
        last_ok = 0;
        return;
    }
    hd_open = 1;
    if (hd_have_res) {
        comp.res_w = hd_rw;
        comp.res_h = hd_rh;
    }
    /* If aspect set with size, rebuild design canvas for that aspect. */
    if (hd_aw_m > 0 && hd_ah_m > 0)
        hd_design_for_aspect(hd_aw_m, hd_ah_m, &hd_vw, &hd_vh);
    else if (hd_have_res && hd_rw > 0 && hd_rh > 0) {
        /* infer aspect from typed size */
        hd_design_for_aspect(hd_rw, hd_rh, &hd_vw, &hd_vh);
    }
    hd_comp_clamp(&comp);
    /*
     * Wipe a postage-stamp saved size (e.g. 30×30 Keep) so reboot cannot
     * trap the desk. Floor is 640×480; Ctrl+F9 / F9 restores monitor.
     */
    if (comp.res_w > 0 && (comp.res_w < 640 || comp.res_h < 480)) {
        comp.res_w = 0;
        comp.res_h = 0;
        hd_comp_save(comppath, &comp);
        eko("homedesk: cleared tiny saved resolution");
    }
    /*
     * Always 1:1 LFB (phys == design). Scaled modes looked pixelated and the
     * old snap buffer overwrote JIT — Res now clamps to a clean square map.
     */
    if (comp.res_w >= 640 && comp.res_h >= 480)
        os_fb_mode_desk(comp.res_w, comp.res_h);
    else
        os_fb_mode_monitor();
    os_fb_jit_clear();
    if (hd_do_jit) os_fb_jit_compile();
    os_fb_subpx_set("off"); /* keep text/icons sharp unless user opts in */
    if (hd_net) os_fb_px_listen(1);
    os_fb_set_alpha_thresh(comp.v[HC_ALPHA]);
    ink = comp.col[HC_COL_INK];
    accent = comp.col[HC_COL_ACCENT];
    bar = comp.col[HC_COL_PANEL];
    editbuf[0] = 0;
    if (hd_is_root_user()) {
        floor[0] = '/';
        floor[1] = 0;
        /* Root opens at filesystem / — same start as the shell after login. */
        hd_cat(view, 120, "/", 0);
    } else {
        hd_cat(floor, 96, home, 0);
        hd_cat(view, 120, home, 0);
    }
    {
        u32 got = 0;
        char b[8];
        if (!ifs_read(hidepath, (u8 *)b, 7, &got) && got > 0 && b[0] == '1') hide = 1;
        got = 0;
        /* Default off: only show cwd chrome when user toggles it on. */
        if (!ifs_read(pathvis, (u8 *)b, 7, &got) && got > 0 && b[0] == '1') show_path = 1;
        got = 0;
        hd_shell_same = 0;
        if (!ifs_read(shellpath, (u8 *)b, 7, &got) && got > 1 && b[0] == 's' && b[1] == 'a')
            hd_shell_same = 1;
    }
    hd_load_btn(btnpath, &btn_x, &btn_y);
    /* optional RGB / brightness / slide from users/<you>/homedesk.cfg */
    {
        u32 got = 0;
        char b[256];
        int p = 0, v;
        if (!ifs_read(cfgpath, (u8 *)b, 255, &got) && got > 0) {
            b[got < 255 ? got : 255] = 0;
            while (b[p]) {
                if (b[p] == 'r' && b[p + 1] == ' ') {
                    if (!hd_parse_u(b + p + 2, &v) && v <= 255) br = v;
                } else if (b[p] == 'g' && b[p + 1] == ' ') {
                    if (!hd_parse_u(b + p + 2, &v) && v <= 255) bg = v;
                } else if (b[p] == 'b' && b[p + 1] == ' ') {
                    if (!hd_parse_u(b + p + 2, &v) && v <= 255) bb = v;
                } else if (b[p] == 'k' && b[p + 1] == ' ') { /* bright */
                    if (!hd_parse_u(b + p + 2, &v)) bright = v;
                } else if (b[p] == 's' && b[p + 1] == ' ') { /* slide on/off */
                    if (!hd_parse_u(b + p + 2, &v)) slide = v ? 1 : 0;
                } else if (b[p] == 'd' && b[p + 1] == ' ') { /* duration sec */
                    if (!hd_parse_u(b + p + 2, &v) && v >= 1) slide_sec = v;
                }
                p++;
            }
        }
    }
    paper = hd_brighten(((u32)br << 16) | ((u32)bg << 8) | (u32)bb, bright);
    /* Pad only (letterbox); desk wallpaper itself is PNG-only from /backgrounds. */
    os_fb_wall_set_pad(paper);
    hd_wall_empty();

    /*
     * Wallpaper catalog = every PNG in /backgrounds that fully decodes
     * (launcher.png skipped). No gradients, paper RGB, or other paths.
     * Factory walls first (infinit.png, then vast, dusk, sea).
     */
    {
        char wsel[96], b[48], factory[48], keep[40];
        u32 got = 0;
        int k;
        keep[0] = 0;
        hd_user_path(wsel, 96, "homedesk.wall");
        if (!ifs_read(wsel, (u8 *)b, 47, &got) && got > 0) {
            b[got < 47 ? got : 47] = 0;
            for (k = 0; b[k]; k++)
                if (b[k] == '\n' || b[k] == '\r') {
                    b[k] = 0;
                    break;
                }
            if (b[0]) {
                for (k = 0; b[k] && k + 1 < 40; k++) keep[k] = b[k];
                keep[k] = 0;
            }
        }
        if (!keep[0]) {
            got = 0;
            if (!ifs_read(HD_WALL_DIR "/default", (u8 *)factory, 47, &got) && got > 0) {
                factory[got < 47 ? got : 47] = 0;
                for (k = 0; factory[k]; k++)
                    if (factory[k] == '\n' || factory[k] == '\r') {
                        factory[k] = 0;
                        break;
                    }
                if (factory[0]) {
                    for (k = 0; factory[k] && k + 1 < 40; k++) keep[k] = factory[k];
                    keep[k] = 0;
                }
            }
        }
        nw = hd_walls_reload(walls, &wall_i, keep);
    }
    os_fb_wall_set_fit(comp.wall_fit);
    os_fb_wall_set_zoom(comp.wall_zoom);
    os_fb_wall_set_pad(paper);
    if (nw > 0) {
        int loaded = 0;
        if (!hd_wall_load_i(walls, wall_i)) {
            loaded = 1;
        } else {
            for (i = 0; i < nw; i++) {
                if (!hd_wall_load_i(walls, i)) {
                    wall_i = i;
                    loaded = 1;
                    break;
                }
            }
        }
        if (loaded) {
            eko("wall ");
            eko(walls[wall_i]);
        } else {
            eko("wall png fail");
            hd_wall_empty();
        }
    } else {
        eko("wall no /backgrounds png");
        hd_wall_empty();
    }

    /* launcher PNG — decode once into cache (not every frame) */
    /* Black circle Home button (square AABB; paint uses os_fb_circle AA). */
    btn_w = HD_BTN_DEF_W;
    btn_h = HD_BTN_DEF_H;
    if (btn_x < 0) btn_x = 0;
    if (btn_y < 0) btn_y = 0;
    if (comp.btn_free) {
        if (btn_x + btn_w > sh_w) btn_x = sh_w - btn_w;
        if (btn_y + btn_h > sh_h) btn_y = sh_h - btn_h;
    } else {
        if (btn_x + btn_w > sh_w) btn_x = sh_w - btn_w;
        if (btn_y + btn_h > 60) btn_y = 4;
    }
    if (btn_x < 0) btn_x = 0;
    if (btn_y < 0) btn_y = 0;

    n = hd_names(view, names, isdir, HD_MAX_ICONS);
    if (n < 0) n = 0;

    if (os_fb_store_mode())
        eko("homedesk — objects mode (per-pixel addressable)");
    else
        eko("homedesk — polished live desktop");
    eko("C opens Compositor · Ctrl+/ toggles directory path chrome (off by default)");
    eko("arrows browse files · Ctrl+arrows move pointer · mouse · Enter opens");
    eko("+/- speed · C compositor (Cursor=size) · Esc closes · F9 monitor");
    copy_z(status, 72, view);
    search[0] = 0;

    {
        int dirty = 1;
        int lmx = -1, lmy = -1, lpanel = -1, lmenu = -1;
        int lwin = -1, lsel = -1, lhide = -1, lidrag = -1, lcomp = -1, lpath = -1;

        while (running) {
        int sec, mi, hour, day, mon, year, wd;
        int panel = 0;
        int moved;
        mouse_poll();
        mouse_fb(&mx, &my, &mb);
        /* Clamp and write back so hit-tests and the live cursor stay in sync. */
        {
            int cx = mx, cy = my, ch = 0;
            if (cx < 0) {
                cx = 0;
                ch = 1;
            }
            if (cy < 0) {
                cy = 0;
                ch = 1;
            }
            if (cx > sh_w - 1) {
                cx = sh_w - 1;
                ch = 1;
            }
            if (cy > sh_h - 1) {
                cy = sh_h - 1;
                ch = 1;
            }
            if (ch) mouse_set_fb(cx, cy);
            mx = cx;
            my = cy;
        }

        rad_px = comp.v[HC_CORNER] / 1000;
        if (rad_px < 0) rad_px = 0;
        if (rad_px > 32) rad_px = 32;
        wait_ms = comp.v[HC_WAIT] / 1000;
        if (wait_ms < 1) wait_ms = 1;
        if (wait_ms > 40) wait_ms = 40;
        nudge = 10 + (mouse_get_speed() * 8) / 1000;
        if (nudge < 4) nudge = 4;
        if (nudge > 40) nudge = 40;
        /* Compositor Cursor = circle size (small↔big). Speed is separate (+/−).
         * Neon rim is Color → neon, or none. */
        os_fb_cursor_set_size(comp.v[HC_CURSOR]);
        os_fb_cursor_set_glow(comp.cur_glow, comp.col[HC_COL_NEON]);

        cmos_now(&sec, &mi, &hour, &day, &mon, &year, &wd);
        hd_itoa2(clock, hour);
        clock[2] = ':';
        hd_itoa2(clock + 3, mi);
        clock[5] = 0;

        /* slideshow — only real /backgrounds PNGs that decode */
        if (slide && nw > 1 && sec != last_sec) {
            last_sec = sec;
            tick++;
            if (tick >= slide_sec) {
                tick = 0;
                os_fb_wall_set_fit(comp.wall_fit);
                os_fb_wall_set_zoom(comp.wall_zoom);
                os_fb_wall_set_pad(paper);
                if (!hd_wall_load_next(walls, nw, &wall_i, 1)) {
                    dirty = 1;
                    under_ok = 0;
                    desk_snap_ok = 0;
                    apply_desk = 1;
                }
            }
        }

        /* Home panel stays open while the pointer is on the button OR the panel.
         * Hover-only on the button used to drop the panel as soon as you moved
         * toward a menu row — that full-dirty thrash made the cursor jump/flicker. */
        {
            int on_btn =
                (mx >= btn_x && mx < btn_x + btn_w && my >= btn_y && my < btn_y + btn_h);
            int ppx = 0, ppy = 0, on_panel = 0, on_gap = 0;
            hd_panel_geo(btn_x, btn_y, btn_w, btn_h, sh_w, sh_h, &ppx, &ppy);
            on_panel = (mx >= ppx && mx < ppx + HD_PANEL_W && my >= ppy &&
                        my < ppy + HD_PANEL_H);
            /* 4px bridge between button and panel so leaving the button does not
             * instantly close the menu mid-move. */
            if (lpanel && mx >= ppx && mx < ppx + HD_PANEL_W) {
                if (ppy >= btn_y + btn_h)
                    on_gap = (my >= btn_y + btn_h && my < ppy);
                else if (btn_y >= ppy + HD_PANEL_H)
                    on_gap = (my >= ppy + HD_PANEL_H && my < btn_y);
            }
            hover = on_btn || (lpanel && on_panel) || on_gap;
            panel = menu || hover;
        }

        /* Full desk redraw — never from pointer moves, slider drag, or HH:MM clock alone.
         * Clock text is HH:MM so only the minute change needs a desk refresh. */
        /* Do NOT full-dirty every frame while idrag>=0 — that lagged high-res and
         * made the pointer teleport (packets piled up during the long present). */
        if (panel != lpanel || menu != lmenu || win_on != lwin || sel != lsel ||
            hide != lhide || idrag != lidrag || mi != last_mi || btn_drag || resize ||
            comp_on != lcomp || show_path != lpath || apply_desk || snap_need)
            dirty = 1;
        /* Countdown tick for display-settings dialog (no full-desk dirty). */
        if (res_prompt && sec != res_last_sec) {
            res_last_sec = sec;
            if (res_left > 0) res_left--;
            res_light = 1;
            if (res_left <= 0) {
                /* Auto-revert — same as Revert / Esc. */
                comp.res_w = res_prev_w;
                comp.res_h = res_prev_h;
                if (res_prev_w >= 640 && res_prev_h >= 480)
                    os_fb_mode_desk(res_prev_w, res_prev_h);
                else
                    os_fb_mode_monitor();
                os_fb_jit_compile();
                if (nw > 0) {
                    os_fb_wall_set_fit(comp.wall_fit);
                    os_fb_wall_set_zoom(comp.wall_zoom);
                    os_fb_wall_set_pad(paper);
                    hd_cat(wallpath, 80, "/backgrounds/", walls[wall_i]);
                    os_fb_wall_load(wallpath);
                }
                res_prompt = 0;
                res_light = 0;
                under_ok = 0;
                desk_snap_ok = 0;
                apply_desk = 1;
                dirty = 1;
                copy_z(status, 72, "display settings reverted");
            }
        }
        /* Keep a desk snap while shell/ted is open so typing stays local. */
        if ((term_on || ted_on || drag || idrag >= 0) && !desk_snap_ok) snap_need = 1;
        /* Window title-bar drag uses HD_DESK_SNAP + present_rect (pixel-smooth). */
        if (apply_desk) {
            apply_desk = 0;
            under_ok = 0;
            desk_snap_ok = 0;
            ink = comp.col[HC_COL_INK];
            accent = comp.col[HC_COL_ACCENT];
            bar = comp.col[HC_COL_PANEL];
        }
        /* Slider / decimal edit / color wheel: light card-only refresh.
         * Wall zoom uses full desk apply (wallpaper changes under the card). */
        if (comp_on && (slide_drag >= 0 || edit_row >= 0 || wheel_drag) && !wall_zoom_drag)
            comp_light = 1;

        moved = (mx != lmx || my != lmy);

        if (dirty) {
            /* PNG wallpaper when one decoded. Otherwise the desk paper color,
             * so a machine with no /backgrounds PNG is not a black screen.
             * Icons stay the theme colors; paper is only the empty backdrop. */
            if (os_fb_wall_png_ok())
                os_fb_wall_blit();
            else
                os_fb_clear(paper);
            if (comp.v[HC_DIM] != 1000) os_fb_dim(comp.v[HC_DIM]);

            /* icons — Mac-style folders + round files, theme colors / glass */
            if (!hide && comp.ui_icons) {
                for (i = 0; i < n; i++) {
                    int col = i % 8, row = i / 8;
                    int x = HD_OX + col * (HD_IW + HD_GAP);
                    int y = HD_OY + row * (HD_IH + HD_GAP);
                    if (i == idrag) {
                        x = idrag_x;
                        y = idrag_y;
                    }
                    hd_paint_desk_icon(&comp, x, y, isdir[i], i == sel || i == idrag, names[i]);
                }
            }

            /* HomeDesk button — always solid black circle (+ panel transparency). */
            if (comp.ui_home) {
                int pop = comp.v[HC_PANEL];
                int cx = btn_x + btn_w / 2;
                int cy = btn_y + btn_h / 2;
                int rr = btn_w < btn_h ? btn_w / 2 : btn_h / 2;
                u32 home_c = 0x00000000u;
                comp.col[HC_COL_HOME] = home_c;
                if (rr < 8) rr = 8;
                if (comp.mac_glass && comp.v[HC_SHADOW] > 0)
                    os_fb_shadow_soft(btn_x, btn_y, btn_w, btn_h, rr, 1, 2, 5,
                                     120 + comp.v[HC_SHADOW] / 6);
                if (pop >= 1000) {
                    os_fb_circle(cx, cy, rr, home_c);
                } else {
                    /* Soft translucent black circle via max-radius roundbox + AA. */
                    os_fb_roundbox_blend(btn_x, btn_y, btn_w, btn_h, rr, home_c, pop);
                }
            }
            if (panel && comp.ui_panel) {
                int px = 0, py = 0;
                u32 search_bg = comp.col[HC_COL_PATH]; /* white by default; compositor wheel */
                u32 search_ink = ink;                  /* black input; follows ink wheel */
                hd_panel_geo(btn_x, btn_y, btn_w, btn_h, sh_w, sh_h, &px, &py);
                if (comp.v[HC_PANEL] >= 1000) {
                    os_fb_roundbox(px, py, HD_PANEL_W, HD_PANEL_H, 12, bar);
                    os_fb_roundbox(px, py, HD_PANEL_W, 22, 10, accent);
                    os_fb_box(px, py + 14, HD_PANEL_W, 8, accent);
                } else {
                    if (comp.mac_glass && comp.v[HC_SHADOW] > 0)
                        os_fb_shadow_soft(px, py, HD_PANEL_W, HD_PANEL_H, 12, 2, 5, 14, 260);
                    os_fb_roundbox_blend(px, py, HD_PANEL_W, HD_PANEL_H, 12, bar,
                                        comp.v[HC_PANEL]);
                    os_fb_roundbox_blend(px, py, HD_PANEL_W, 22, 10, accent, comp.v[HC_PANEL]);
                    os_fb_roundbox_blend(px, py + 14, HD_PANEL_W, 8, 0, accent,
                                        comp.v[HC_PANEL]);
                    if (comp.mac_glass)
                        os_fb_roundbox_blend(px + 10, py + 1, 260, 1, 0, 0x00ffffffu, 240);
                }
                hd_txt(&comp, px + 10, py + 7, "HomeDesk", ink, 1);
                hd_txt(&comp, px + 210, py + 7, clock, ink, 1);
                /* White search field (path color) + black/ink text — soft AA corners. */
                if (comp.v[HC_PANEL] >= 1000)
                    os_fb_roundbox(px + 10, py + 30, 260, 22, 8, search_bg);
                else
                    os_fb_roundbox_blend(px + 10, py + 30, 260, 22, 8, search_bg,
                                        comp.v[HC_PANEL]);
                hd_txt(&comp, px + 16, py + 36, search_n ? search : "search...",
                       search_n ? search_ink : 0x008e8e93u, 1);
                if (menu && !search_n) {
                    int hx = menu_col ? px + 132 : px + 8;
                    int hy = py + 56 + menu_row * 20;
                    if (menu_row >= 6) {
                        hx = px + 8;
                        hy = py + 176;
                    }
                    os_fb_roundbox(hx, hy, 120, 16, 4, accent);
                }
                hd_txt(&comp, px + 16, py + 60, "cabbag\xc3\xa9", ink, 1);
                hd_txt(&comp, px + 16, py + 80, "shell", ink, 1);
                hd_txt(&comp, px + 16, py + 100, hide ? "show icons" : "hide icons", ink, 1);
                hd_txt(&comp, px + 16, py + 120, "compositor", ink, 1);
                hd_txt(&comp, px + 16, py + 140, show_path ? "hide path" : "show path", ink, 1);
                hd_txt(&comp, px + 16, py + 160, "sign out", ink, 1);
                hd_txt(&comp, px + 140, py + 60, "refresh", ink, 1);
                hd_txt(&comp, px + 140, py + 80, slide ? "slide on" : "slide off", ink, 1);
                hd_txt(&comp, px + 140, py + 100, "wall next", ink, 1);
                hd_txt(&comp, px + 140, py + 120,
                       hd_machine_stamps_on() ? "stamps on" : "stamps off", ink, 1);
                hd_txt(&comp, px + 140, py + 140, comp.btn_free ? "home free" : "home dock", ink,
                       1);
                hd_txt(&comp, px + 140, py + 160, "add wall", ink, 1);
                hd_txt(&comp, px + 16, py + 180, "walls refresh", ink, 1);
            }

            /* Directory path chrome is opt-in (Ctrl+/ or settings). */
            if (show_path && comp.ui_path) {
                if (comp.v[HC_PANEL] >= 1000)
                    os_fb_roundbox(8, sh_h - 24, 500, 18, 4, comp.col[HC_COL_PATH]);
                else
                    os_fb_roundbox_blend(8, sh_h - 24, 500, 18, 4, comp.col[HC_COL_PATH],
                                        comp.v[HC_PANEL]);
                hd_txt(&comp, 14, sh_h - 20, view, ink, 1);
                if (comp.ui_clock) hd_txt(&comp, 520, sh_h - 20, clock, ink, 1);
            } else if (comp.ui_clock) {
                hd_txt(&comp, sh_w - 60, sh_h - 20, clock, ink, 1);
            }
            if (comp.ui_status && status[0])
                hd_txt(&comp, 8, 2, status, comp.col[HC_COL_STATUS], 1);

            /* Display-settings confirm (drawn once with the desk; light path updates timer). */
            if (res_prompt)
                hd_paint_res_prompt(&comp, res_ask_w, res_ask_h, res_got_w, res_got_h, res_warn,
                                    res_left);

            /* Snap desk without window for pixel-smooth title-bar drag. */
            if (snap_need) {
                int sw = sh_w, shh = sh_h;
                if (sw > HD_SNAP_MAX_W) sw = HD_SNAP_MAX_W;
                if (shh > HD_SNAP_MAX_H) shh = HD_SNAP_MAX_H;
                os_fb_grab_rect(0, 0, sw, shh, (void *)HD_DESK_SNAP);
                desk_snap_ok = 1;
                snap_need = 0;
            }

            if (win_on && !win_min && comp.ui_win) {
                if (ted_on) {
                    hd_paint_ted_win(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, ted_menu,
                                     ted_saveas, ted_asbuf, view);
                } else if (term_on) {
                    char pr[96];
                    sh_prompt_now(pr, 96);
                    sh_gx = win_x;
                    sh_gy = win_y;
                    sh_gw = win_w;
                    sh_gh = win_h;
                    sh_grad = rad_px;
                    sh_gcomp = &comp;
                    sh_mx = mx;
                    sh_my = my;
                    hd_paint_shell(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, pr, term,
                                   term_pos);
                } else if (cab_on) {
                    hd_paint_cab(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, view, names,
                                 isdir, n, cab_sel, !hd_at_floor(view, floor));
                } else {
                    hd_paint_win(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, "window",
                                 status, 0);
                }
            }

            /* Cache desk under the card, then paint the card. */
            if (comp_on) {
                os_fb_grab_rect(cx0 - HC_PAD, cy0 - HC_PAD, HC_UNDER_W, HC_UNDER_H,
                                (void *)HC_UNDER);
                under_ok = 1;
                hd_paint_comp_card(&comp, edit_row, editbuf, edit_n, valbuf, comp_tab, col_sel,
                                   nw > 0 ? walls[wall_i] : 0);
            } else
                under_ok = 0;

            /* Right-click file context menu */
            if (ctx_on && ctx_sel >= 0 && ctx_sel < n) {
                static const char *ctx_items[] = {
                    "Open", "Copy", "Cut", "Paste", "Move…", "Delete", "Rename",
                    "Edit", "Properties", "No timestamps", "Clear stamps", "Add wall"};
                int ci, cw = 120, ch = 12 * 16 + 8;
                int mx0 = ctx_x, my0 = ctx_y;
                if (mx0 + cw > sh_w) mx0 = sh_w - cw;
                if (my0 + ch > sh_h) my0 = sh_h - ch;
                if (comp.mac_glass)
                    os_fb_shadow_soft(mx0, my0, cw, ch, 6, 2, 3, 10, 300);
                os_fb_roundbox(mx0, my0, cw, ch, 6, comp.col[HC_COL_MENU]);
                for (ci = 0; ci < 12; ci++) {
                    if (ci == ctx_hi)
                        os_fb_roundbox(mx0 + 4, my0 + 4 + ci * 16, cw - 8, 14, 3,
                                       comp.col[HC_COL_ACCENT]);
                    hd_txt(&comp, mx0 + 8, my0 + 6 + ci * 16, ctx_items[ci],
                           ci == ctx_hi ? 0x00ffffffu : ink, 1);
                }
            }
            if (desk_menu) {
                int mx0 = ctx_x, my0 = ctx_y, cw = 168, ch = 44;
                if (mx0 + cw > sh_w) mx0 = sh_w - cw;
                if (my0 + ch > sh_h) my0 = sh_h - ch;
                os_fb_roundbox(mx0, my0, cw, ch, 6, comp.col[HC_COL_MENU]);
                if (desk_hi == 0)
                    os_fb_roundbox(mx0 + 4, my0 + 4, cw - 8, 16, 3, comp.col[HC_COL_ACCENT]);
                if (desk_hi == 1)
                    os_fb_roundbox(mx0 + 4, my0 + 22, cw - 8, 16, 3, comp.col[HC_COL_ACCENT]);
                hd_txt(&comp, mx0 + 8, my0 + 6, "Shell", desk_hi == 0 ? 0x00ffffffu : ink, 1);
                hd_txt(&comp, mx0 + 8, my0 + 24, "Shell preferences",
                       desk_hi == 1 ? 0x00ffffffu : ink, 1);
            }
            if (shpref_on) {
                int mx0 = ctx_x, my0 = ctx_y, cw = 220, ch = 72;
                u32 on = comp.col[HC_COL_ACCENT];
                if (mx0 + cw > sh_w) mx0 = sh_w - cw;
                if (my0 + ch > sh_h) my0 = sh_h - ch;
                os_fb_roundbox(mx0, my0, cw, ch, 6, comp.col[HC_COL_MENU]);
                hd_txt(&comp, mx0 + 8, my0 + 6, "Shell preferences", ink, 1);
                if (pref_hi == 0) os_fb_roundbox(mx0 + 6, my0 + 24, cw - 12, 16, 4, on);
                hd_txt(&comp, mx0 + 10, my0 + 28, "Separate process",
                       pref_hi == 0 ? 0x00ffffffu : ink, 1);
                if (pref_hi == 1) os_fb_roundbox(mx0 + 6, my0 + 44, cw - 12, 16, 4, on);
                hd_txt(&comp, mx0 + 10, my0 + 48, "Same process",
                       pref_hi == 1 ? 0x00ffffffu : ink, 1);
            }

            /* Full present replaces the live FB — do not cursor_hide first
             * (that wrote a stale underlay onto the screen and looked like
             * corruption when clicks forced a redraw). */
            if (os_fb_present()) break;
            /* Long presents pile relative mouse packets — drop them so the
             * pointer stays where the user left it instead of teleporting. */
            mouse_flush();
            mouse_set_fb(mx, my);
            dirty = 0;
            comp_light = 0;
            res_light = 0;
            prev_wx = win_x;
            prev_wy = win_y;
            prev_ww = win_w;
            prev_wh = win_h;
            lpanel = panel;
            lmenu = menu;
            lwin = win_on;
            lsel = sel;
            lhide = hide;
            lidrag = idrag;
            last_mi = mi;
            lcomp = comp_on;
            lpath = show_path;
            term_dirty = 0;
            ted_ui = 0;
            /* Present clears the live cursor underlay — redraw immediately. */
            os_fb_cursor(mx, my, 0, 0, 0);
            moved = 0;
        } else if (res_light && res_prompt) {
            /* Timer-only update: redraw dialog rect, not the whole LFB. */
            int dx = (sh_w - HD_RES_DLG_W) / 2;
            int dy = (sh_h - HD_RES_DLG_H) / 2;
            if (dx < 8) dx = 8;
            if (dy < 8) dy = 8;
            hd_paint_res_prompt(&comp, res_ask_w, res_ask_h, res_got_w, res_got_h, res_warn,
                                res_left);
            os_fb_cursor_hide();
            if (os_fb_present_rect(dx - 4, dy - 4, HD_RES_DLG_W + 8, HD_RES_DLG_H + 12)) break;
            res_light = 0;
            os_fb_cursor(mx, my, 0, 0, 0);
            moved = 0;
        } else if ((term_dirty || ted_ui) && win_on && !win_min && desk_snap_ok) {
            /* In-desk shell/ted keystrokes: restore desk snap, repaint window, rect present. */
            int pad = 12 + comp.v[HC_BLUR] / 1000;
            int ux = win_x - pad, uy = win_y - pad;
            int uw = win_w + pad * 2 + 8, uh = win_h + pad * 2 + 8;
            {
                int sw = sh_w, shh = sh_h;
                if (sw > HD_SNAP_MAX_W) sw = HD_SNAP_MAX_W;
                if (shh > HD_SNAP_MAX_H) shh = HD_SNAP_MAX_H;
                os_fb_put_rect(0, 0, sw, shh, (const void *)HD_DESK_SNAP);
            }
            if (ted_on) {
                hd_paint_ted_win(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, ted_menu,
                                 ted_saveas, ted_asbuf, view);
            } else if (term_on) {
                char pr[96];
                sh_prompt_now(pr, 96);
                sh_gx = win_x;
                sh_gy = win_y;
                sh_gw = win_w;
                sh_gh = win_h;
                sh_grad = rad_px;
                sh_gcomp = &comp;
                sh_mx = mx;
                sh_my = my;
                hd_paint_shell(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, pr, term,
                               term_pos);
            } else if (cab_on) {
                hd_paint_cab(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, view, names, isdir,
                             n, cab_sel, !hd_at_floor(view, floor));
            } else {
                hd_paint_win(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, "window", status, 0);
            }
            if (ux < 0) {
                uw += ux;
                ux = 0;
            }
            if (uy < 0) {
                uh += uy;
                uy = 0;
            }
            if (ux + uw > sh_w) uw = sh_w - ux;
            if (uy + uh > sh_h) uh = sh_h - uy;
            os_fb_cursor_hide();
            if (uw > 0 && uh > 0 && os_fb_present_rect(ux, uy, uw, uh)) break;
            term_dirty = 0;
            ted_ui = 0;
            os_fb_cursor(mx, my, 0, 0, 0);
            moved = 0;
        } else if (term_dirty || ted_ui) {
            /* No desk snap yet — one full frame, then local updates. */
            snap_need = 1;
            dirty = 1;
            term_dirty = 0;
            ted_ui = 0;
            continue;
        } else if (drag && desk_snap_ok && win_on && !win_min) {
            /* Pixel-smooth window drag: restore frozen desk, paint window, present union. */
            int pad = 12 + comp.v[HC_BLUR] / 1000;
            int x0, y0, x1, y1, ux, uy, uw, uh;
            int sw = sh_w, shh = sh_h;
            if (sw > HD_SNAP_MAX_W) sw = HD_SNAP_MAX_W;
            if (shh > HD_SNAP_MAX_H) shh = HD_SNAP_MAX_H;
            os_fb_put_rect(0, 0, sw, shh, (const void *)HD_DESK_SNAP);
            if (ted_on)
                hd_paint_ted_win(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, ted_menu,
                                 ted_saveas, ted_asbuf, view);
            else if (term_on) {
                char pr[96];
                sh_prompt_now(pr, 96);
                hd_paint_shell(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, pr, term,
                               term_pos);
            } else if (cab_on)
                hd_paint_cab(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, view, names, isdir,
                             n, cab_sel, !hd_at_floor(view, floor));
            else
                hd_paint_win(&comp, win_x, win_y, win_w, win_h, win_sus, rad_px, "window", status, 0);
            x0 = prev_wx < win_x ? prev_wx : win_x;
            y0 = prev_wy < win_y ? prev_wy : win_y;
            x1 = (prev_wx + prev_ww) > (win_x + win_w) ? (prev_wx + prev_ww) : (win_x + win_w);
            y1 = (prev_wy + prev_wh) > (win_y + win_h) ? (prev_wy + prev_wh) : (win_y + win_h);
            ux = x0 - pad;
            uy = y0 - pad;
            uw = (x1 - x0) + pad * 2 + 8;
            uh = (y1 - y0) + pad * 2 + 8;
            if (ux < 0) {
                uw += ux;
                ux = 0;
            }
            if (uy < 0) {
                uh += uy;
                uy = 0;
            }
            if (ux + uw > sh_w) uw = sh_w - ux;
            if (uy + uh > sh_h) uh = sh_h - uy;
            os_fb_cursor_hide();
            if (uw > 0 && uh > 0 && os_fb_present_rect(ux, uy, uw, uh)) break;
            prev_wx = win_x;
            prev_wy = win_y;
            prev_ww = win_w;
            prev_wh = win_h;
            os_fb_cursor(mx, my, 0, 0, 0);
            moved = 0;
        } else if (idrag >= 0 && desk_snap_ok && !hide && comp.ui_icons) {
            /* Icon drag: desk snap + icon layer + rect present — never full LFB. */
            int pad = 8;
            int x0, y0, x1, y1, ux, uy, uw, uh, ii;
            int sw = sh_w, shh = sh_h;
            if (sw > HD_SNAP_MAX_W) sw = HD_SNAP_MAX_W;
            if (shh > HD_SNAP_MAX_H) shh = HD_SNAP_MAX_H;
            os_fb_put_rect(0, 0, sw, shh, (const void *)HD_DESK_SNAP);
            for (ii = 0; ii < n; ii++) {
                int col = ii % 8, row = ii / 8;
                int x = HD_OX + col * (HD_IW + HD_GAP);
                int y = HD_OY + row * (HD_IH + HD_GAP);
                if (ii == idrag) {
                    x = idrag_x;
                    y = idrag_y;
                }
                hd_paint_desk_icon(&comp, x, y, isdir[ii], ii == sel || ii == idrag, names[ii]);
            }
            x0 = prev_ix < idrag_x ? prev_ix : idrag_x;
            y0 = prev_iy < idrag_y ? prev_iy : idrag_y;
            x1 = (prev_ix + HD_IW) > (idrag_x + HD_IW) ? (prev_ix + HD_IW) : (idrag_x + HD_IW);
            y1 = (prev_iy + HD_IH) > (idrag_y + HD_IH) ? (prev_iy + HD_IH) : (idrag_y + HD_IH);
            ux = x0 - pad;
            uy = y0 - pad;
            uw = (x1 - x0) + pad * 2;
            uh = (y1 - y0) + pad * 2;
            if (ux < 0) {
                uw += ux;
                ux = 0;
            }
            if (uy < 0) {
                uh += uy;
                uy = 0;
            }
            if (ux + uw > sh_w) uw = sh_w - ux;
            if (uy + uh > sh_h) uh = sh_h - uy;
            os_fb_cursor_hide();
            if (uw > 0 && uh > 0 && os_fb_present_rect(ux, uy, uw, uh)) break;
            prev_ix = idrag_x;
            prev_iy = idrag_y;
            os_fb_cursor(mx, my, 0, 0, 0);
            moved = 0;
        } else if (comp_light && comp_on && under_ok) {
            /* Lightweight slider path: restore under, redraw card, present rect only. */
            os_fb_put_rect(cx0 - HC_PAD, cy0 - HC_PAD, HC_UNDER_W, HC_UNDER_H,
                           (const void *)HC_UNDER);
            hd_paint_comp_card(&comp, edit_row, editbuf, edit_n, valbuf, comp_tab, col_sel,
                               nw > 0 ? walls[wall_i] : 0);
            os_fb_cursor_hide();
            if (os_fb_present_rect(cx0 - HC_PAD, cy0 - HC_PAD, HC_UNDER_W, HC_UNDER_H)) break;
            comp_light = 0;
            os_fb_cursor(mx, my, 0, 0, 0);
            moved = 0;
        }
        /* Pointer-only moves restore a small underlay — no full-screen blit. */

        if (moved) os_fb_cursor(mx, my, 0, 0, 0);
        lmx = mx;
        lmy = my;

        /* Slider / window drag / res dialog: poll often so cursor and timer stay live. */
        key = os_wait((slide_drag >= 0 || wall_zoom_drag || drag || idrag >= 0 || res_prompt)
                          ? 1
                          : (moved ? 2 : wait_ms));
        if (key < 0) break;

        /* Res keep/revert — Esc always reverts while the prompt is up. */
        if (res_prompt && key) {
            if (key == 27) {
                /* Revert */
                comp.res_w = res_prev_w;
                comp.res_h = res_prev_h;
                if (res_prev_w >= 640 && res_prev_h >= 480)
                    os_fb_mode_desk(res_prev_w, res_prev_h);
                else
                    os_fb_mode_monitor();
                os_fb_jit_compile();
                if (nw > 0) {
                    os_fb_wall_set_fit(comp.wall_fit);
                    os_fb_wall_set_zoom(comp.wall_zoom);
                    os_fb_wall_set_pad(paper);
                    hd_cat(wallpath, 80, "/backgrounds/", walls[wall_i]);
                    os_fb_wall_load(wallpath);
                }
                res_prompt = 0;
                res_light = 0;
                under_ok = 0;
                desk_snap_ok = 0;
                apply_desk = 1;
                dirty = 1;
                copy_z(status, 72, "display settings reverted");
                key = 0;
                pmb = mb;
                continue;
            } else if (key == '\r' || key == '\n') {
                /* Keep — never persist under 640×480. */
                if (comp.res_w > 0 && (comp.res_w < 640 || comp.res_h < 480)) {
                    comp.res_w = res_got_w >= 640 ? res_got_w : 640;
                    comp.res_h = res_got_h >= 480 ? res_got_h : 480;
                }
                if (comp.res_w == 0 && (res_got_w < 640 || res_got_h < 480)) {
                    comp.res_w = 640;
                    comp.res_h = 480;
                    os_fb_mode_desk(640, 480);
                }
                hd_comp_save(comppath, &comp);
                os_fb_jit_compile();
                res_prompt = 0;
                res_light = 0;
                dirty = 1;
                copy_z(status, 72, "display settings saved");
                key = 0;
                pmb = mb;
                continue;
            }
            key = 0; /* eat other keys while prompting */
        }

        /*
         * F9 or Ctrl+F9 — escape hatch back to a normal desk.
         * USB HID sends K_CTRL_F9; PS/2 uses ctrl_on+K_F9. Bare F9 also works
         * so a stuck tiny mode is always recoverable.
         */
        if (!res_prompt && (key == K_F9 || key == K_CTRL_F9)) {
            int mw = 640, mh = 480, gv = 0, gh = 0, gp = 0, gph = 0;
            os_fb_monitor_size(&mw, &mh);
            if (mw < 640) mw = 640;
            if (mh < 480) mh = 480;
            res_prev_w = comp.res_w;
            res_prev_h = comp.res_h;
            res_ask_w = mw;
            res_ask_h = mh;
            /* Clear tiny sticky save immediately so reboot cannot re-trap. */
            comp.res_w = 0;
            comp.res_h = 0;
            hd_comp_save(comppath, &comp);
            os_fb_mode_desk(mw, mh);
            os_fb_get_size(&gv, &gh, &gp, &gph);
            if (gp < 640 || gph < 480) {
                os_fb_mode_monitor();
                os_fb_get_size(&gv, &gh, &gp, &gph);
                res_ask_w = 640;
                res_ask_h = 480;
            }
            res_got_w = gp;
            res_got_h = gph;
            res_warn = 0;
            if (mw > gp || mh > gph || mw > 1920 || mh > 1200)
                res_warn = 1;
            if (nw > 0) {
                os_fb_wall_set_fit(comp.wall_fit);
                os_fb_wall_set_zoom(comp.wall_zoom);
                os_fb_wall_set_pad(paper);
                hd_cat(wallpath, 80, "/backgrounds/", walls[wall_i]);
                os_fb_wall_load(wallpath);
            }
            os_fb_jit_compile();
            res_prompt = 1;
            res_left = HD_RES_COUNTDOWN;
            res_last_sec = sec;
            res_light = 0;
            under_ok = 0;
            desk_snap_ok = 0;
            apply_desk = 1;
            dirty = 1;
            copy_z(status, 72, "Keep = save · wait = revert");
            key = 0;
            pmb = mb;
            continue;
        }

        /* Esc / Ctrl+Esc window + launcher handling (before search typing). */
        if (key == 27) {
            if (ctrl_on) {
                /* Ctrl+Esc — kill every window and close the launcher. */
                win_on = 0;
                win_min = 0;
                win_sus = 0;
                menu = 0;
                search_on = 0;
                search_n = 0;
                search[0] = 0;
                term_on = 0;
                term_n = 0;
                term_pos = 0;
                term[0] = 0;
                sh_shell_closed();
                desk_menu = 0;
                shpref_on = 0;
                ted_on = 0;
                ted_menu = 0;
                ted_saveas = 0;
                cab_on = 0;
                comp_on = 0;
                edit_row = -1;
                desk_focus = 1;
                copy_z(status, 72, "all windows killed");
                key = 0;
            } else if (edit_row >= 0) {
                edit_row = -1;
                edit_n = 0;
                editbuf[0] = 0;
                key = 0;
            } else if (ted_on && (ted_menu || ted_saveas || ted_arm)) {
                /* Esc cancels Save As / menu / unsaved quit arm. */
                ted_menu = 0;
                ted_saveas = 0;
                ted_asn = 0;
                ted_asbuf[0] = 0;
                ted_arm = 0;
                ted_ui = 1;
                key = 0;
            } else if (ted_on) {
                if (ted_dirty && !ted_arm) {
                    ted_arm = 1;
                    copy_z(status, 72, "unsaved — Esc/^Q again quits");
                    ted_ui = 1;
                } else {
                    ted_on = 0;
                    ted_menu = 0;
                    win_on = 0;
                    desk_focus = 1;
                    copy_z(status, 72, "ted closed");
                    dirty = 1;
                }
                key = 0;
            } else if (ren_on) {
                ren_on = 0;
                key = 0;
                dirty = 1;
            } else if (ctx_on) {
                ctx_on = 0;
                key = 0;
                dirty = 1;
            } else if (shpref_on || desk_menu) {
                shpref_on = 0;
                desk_menu = 0;
                key = 0;
                dirty = 1;
            } else if (term_on) {
                /* Esc closes the shell window. A separate process ends with it. */
                term_on = 0;
                term_n = 0;
                term_pos = 0;
                term[0] = 0;
                win_on = 0;
                win_min = 0;
                win_sus = 0;
                sh_shell_closed();
                desk_focus = 1;
                copy_z(status, 72, "shell closed");
                key = 0;
                dirty = 1;
            } else if (comp_on) {
                comp_on = 0;
                hd_comp_save(comppath, &comp);
                copy_z(status, 72, "compositor saved");
                key = 0;
            } else if (menu || search_on) {
                /* Esc — close HomeDesk launcher panel / search. */
                menu = 0;
                search_on = 0;
                search_n = 0;
                search[0] = 0;
                desk_focus = 1;
                copy_z(status, 72, "launcher closed");
                key = 0;
            } else if (win_on) {
                /* Esc — close the focused window. */
                win_on = 0;
                win_min = 0;
                win_sus = 0;
                term_on = 0;
                term_n = 0;
                term_pos = 0;
                term[0] = 0;
                sh_shell_closed();
                ted_on = 0;
                cab_on = 0;
                desk_focus = 1;
                copy_z(status, 72, "window closed");
                key = 0;
            } else if (key == 27) {
                running = 0;
                key = 0;
            }
        }

        /* decimal / resolution type-in on compositor */
        if ((edit_row >= 0 || edit_row == -2) && key) {
            if (key == 8 || key == 127 || key == '\b' || key == K_DEL) {
                if (edit_n > 0) {
                    edit_n--;
                    editbuf[edit_n] = 0;
                }
            } else if (edit_row == -2 &&
                       ((key >= '0' && key <= '9') || key == 'x' || key == 'X' || key == ' ')) {
                if (edit_n + 1 < 20) {
                    editbuf[edit_n++] = (char)key;
                    editbuf[edit_n] = 0;
                }
            } else if (edit_row >= 0 &&
                       ((key >= '0' && key <= '9') || key == '.' || key == '-')) {
                if (edit_n + 1 < 20) {
                    editbuf[edit_n++] = (char)key;
                    editbuf[edit_n] = 0;
                }
            } else if (key == '\r' || key == '\n') {
                if (edit_row == -2) {
                    /* parse WxH */
                    const char *s = editbuf;
                    int w = 0, h = 0;
                    while (*s == ' ') s++;
                    while (*s >= '0' && *s <= '9') {
                        if (w > 6553) { w = 65536; break; }
                        w = w * 10 + (*s - '0');
                        s++;
                    }
                    while (*s >= '0' && *s <= '9') s++;
                    if (*s == 'x' || *s == 'X') s++;
                    while (*s == ' ') s++;
                    while (*s >= '0' && *s <= '9') {
                        if (h > 6553) { h = 65536; break; }
                        h = h * 10 + (*s - '0');
                        s++;
                    }
                    if (w >= 30 && h >= 30 && w <= 65535 && h <= 65535) {
                        int gv = 0, gh = 0, gp = 0, gph = 0;
                        int asked_w = w, asked_h = h;
                        if (w < 640) w = 640;
                        if (h < 480) h = 480;
                        /* Never program a mode past the safe LFB. */
                        if (w > 1920) w = 1920;
                        if (h > 1200) h = 1200;
                        res_prev_w = comp.res_w;
                        res_prev_h = comp.res_h;
                        res_ask_w = w;
                        res_ask_h = h;
                        comp.res_w = w;
                        comp.res_h = h;
                        os_fb_mode_desk(w, h);
                        os_fb_get_size(&gv, &gh, &gp, &gph);
                        res_got_w = gp;
                        res_got_h = gph;
                        res_warn = 0;
                        if (asked_w > w || asked_h > h || w > gp || h > gph)
                            res_warn = 1;
                        else if (gp < 320 || gph < 240 || w < 320 || h < 240)
                            res_warn = 2;
                        if (nw > 0) {
                            os_fb_wall_set_fit(comp.wall_fit);
                            os_fb_wall_set_zoom(comp.wall_zoom);
                            os_fb_wall_set_pad(paper);
                            hd_cat(wallpath, 80, "/backgrounds/", walls[wall_i]);
                            os_fb_wall_load(wallpath);
                        }
                        os_fb_jit_compile();
                        res_prompt = 1;
                        res_left = HD_RES_COUNTDOWN;
                        res_last_sec = sec;
                        res_light = 0;
                        under_ok = 0;
                        desk_snap_ok = 0;
                        apply_desk = 1;
                        dirty = 1;
                        if (asked_w > w || asked_h > h)
                            copy_z(status, 72, "capped 1920x1200");
                        else
                            copy_z(status, 72, "Keep = save · wait = revert");
                        edit_row = -1;
                        edit_n = 0;
                        editbuf[0] = 0;
                        key = 0;
                        pmb = mb;
                        continue;
                    } else
                        copy_z(status, 72, "bad res");
                } else {
                    int v = 0;
                    if (edit_row == HC_ALPHA) {
                        if (!hd_parse_u(editbuf, &v)) comp.v[HC_ALPHA] = v;
                    } else if (!hd_parse_dec_milli(editbuf, &v))
                        comp.v[edit_row] = v;
                    hd_comp_clamp(&comp);
                    os_fb_set_alpha_thresh(comp.v[HC_ALPHA]);
                }
                edit_row = -1;
                edit_n = 0;
                editbuf[0] = 0;
                apply_desk = 1;
                under_ok = 0;
            }
            key = 0;
        } else if (ted_on && win_on && !win_min && !win_sus && key) {
            /* In-desk ted — shell keybindings; Save writes into the live HomeDesk folder. */
            char savepath[160];
            if (ted_saveas) {
                if (key == 8 || key == 127 || key == '\b' || key == K_DEL) {
                    if (ted_asn > 0) {
                        ted_asn--;
                        ted_asbuf[ted_asn] = 0;
                        ted_ui = 1;
                    }
                } else if (key >= 32 && key < 127 && ted_asn + 1 < 71) {
                    ted_asbuf[ted_asn++] = (char)key;
                    ted_asbuf[ted_asn] = 0;
                    ted_ui = 1;
                } else if (key == '\r' || key == '\n') {
                    if (ted_asn > 0) {
                        if (ted_asbuf[0] == '/') {
                            copy_z(savepath, 160, ted_asbuf);
                            ted_set_name(ted_asbuf);
                        } else {
                            ted_set_name(ted_asbuf);
                            ted_join_dir(savepath, 160, view, ted_name);
                        }
                        ted_save(savepath);
                        copy_z(status, 72, savepath);
                        n = hd_names(view, names, isdir, HD_MAX_ICONS);
                        if (n < 0) n = 0;
                        desk_snap_ok = 0;
                        snap_need = 1;
                        dirty = 1;
                    }
                    ted_saveas = 0;
                    ted_asn = 0;
                    ted_asbuf[0] = 0;
                    ted_ui = 1;
                }
            } else if (key == 19) { /* ^S save → current HomeDesk directory */
                ted_join_dir(savepath, 160, view, ted_name);
                ted_save(savepath);
                copy_z(status, 72, "saved");
                n = hd_names(view, names, isdir, HD_MAX_ICONS);
                if (n < 0) n = 0;
                desk_snap_ok = 0;
                snap_need = 1;
                dirty = 1;
            } else if (key == 1) { /* ^A Save As */
                ted_saveas = 1;
                ted_menu = 0;
                ted_asn = 0;
                ted_asbuf[0] = 0;
                {
                    int i = 0;
                    while (ted_name[i] && i + 1 < 71) {
                        ted_asbuf[i] = ted_name[i];
                        i++;
                    }
                    ted_asbuf[i] = 0;
                    ted_asn = i;
                }
                ted_ui = 1;
            } else if (key == 17) { /* ^Q quit */
                if (ted_dirty && !ted_arm) {
                    ted_arm = 1;
                    copy_z(status, 72, "unsaved — ^Q again quits");
                    ted_ui = 1;
                } else {
                    ted_on = 0;
                    ted_menu = 0;
                    win_on = 0;
                    desk_focus = 1;
                    copy_z(status, 72, "ted closed");
                    dirty = 1;
                }
            } else if (key == 3) { /* ^C copy line */
                ted_copy_line();
                copy_z(status, 72, "copied line");
                ted_ui = 1;
            } else if (key == 24) { /* ^X cut line */
                ted_cut_line();
                ted_ui = 1;
            } else if (key == 22) { /* ^V paste */
                ted_paste();
                ted_ui = 1;
            } else if (key == 6) { /* ^F File menu */
                ted_menu = ted_menu == 1 ? 0 : 1;
                ted_ui = 1;
            } else if (key == 5) { /* ^E Edit menu — note: K_END is also 0x105, this is Ctrl+E */
                ted_menu = ted_menu == 2 ? 0 : 2;
                ted_ui = 1;
            } else if (key == K_LEFT) {
                if (ted_pos > 0) ted_pos--;
                ted_mark();
                ted_arm = 0;
                ted_ui = 1;
            } else if (key == K_RIGHT) {
                if (ted_pos < ted_n) ted_pos++;
                ted_mark();
                ted_arm = 0;
                ted_ui = 1;
            } else if (key == K_UP) {
                ted_vert(-1);
                ted_arm = 0;
                ted_ui = 1;
            } else if (key == K_DN) {
                ted_vert(1);
                ted_arm = 0;
                ted_ui = 1;
            } else if (key == K_HOME) {
                ted_pos = ted_ls(ted_pos);
                ted_mark();
                ted_arm = 0;
                ted_ui = 1;
            } else if (key == K_END) {
                ted_pos = ted_le(ted_pos);
                ted_mark();
                ted_arm = 0;
                ted_ui = 1;
            } else if (key == K_PGUP) {
                for (i = 0; i < 8; i++) ted_vert(-1);
                ted_arm = 0;
                ted_ui = 1;
            } else if (key == K_PGDN) {
                for (i = 0; i < 8; i++) ted_vert(1);
                ted_arm = 0;
                ted_ui = 1;
            } else if (key == 8 || key == 127 || key == '\b' || key == K_DEL) {
                if (key == K_DEL) ted_delc();
                else ted_bs();
                ted_ui = 1;
            } else if (key == '\r' || key == '\n') {
                if (ted_menu == 1) {
                    /* Enter activates first File item when menu open — ignore; use clicks */
                    ted_menu = 0;
                    ted_ui = 1;
                } else {
                    ted_ins('\n');
                    ted_ui = 1;
                }
            } else if (key >= 32 && key < 127) {
                ted_menu = 0;
                ted_ins(key);
                ted_ui = 1;
            }
            key = 0;
        } else if (ren_on && key) {
            int typed = 0;
            if (key == 8 || key == 127 || key == '\b' || key == K_DEL) {
                if (ren_n > 0) ren_buf[--ren_n] = 0;
                typed = 1;
            } else if (key >= 32 && key < 127 && ren_n + 1 < 40) {
                ren_buf[ren_n++] = (char)key;
                ren_buf[ren_n] = 0;
                typed = 1;
            } else if (key == '\r' || key == '\n') {
                char prev[96], src[160], dest[160];
                ifs_path(prev, 96);
                ifs_cd(view);
                if (!hd_leaf_ok(ren_buf)) {
                    copy_z(status, 72, ren_mode ? "move: bad name" : "rename: bad name");
                } else if (!ren_mode) {
                    if (ifs_ren(ren_old, ren_buf))
                        copy_z(status, 72, "rename fail");
                    else {
                        copy_z(status, 72, "renamed");
                        n = hd_names(view, names, isdir, HD_MAX_ICONS);
                        if (n < 0) n = 0;
                    }
                    ren_on = 0;
                } else if (ifs_stat(ren_buf, 0) != -2) {
                    copy_z(status, 72, "move: not a folder");
                } else {
                    int L, k;
                    hd_join(src, 160, view, ren_old);
                    hd_join(dest, 160, view, ren_buf);
                    L = 0;
                    while (dest[L]) L++;
                    if (L > 0 && dest[L - 1] != '/' && L + 1 < 160) dest[L++] = '/';
                    k = 0;
                    while (ren_old[k] && L + 1 < 160) dest[L++] = ren_old[k++];
                    dest[L] = 0;
                    if (hd_file_dup(src, dest))
                        copy_z(status, 72, "move fail");
                    else if (ifs_del(src))
                        copy_z(status, 72, "moved — source remains");
                    else {
                        copy_z(status, 72, "moved");
                        n = hd_names(view, names, isdir, HD_MAX_ICONS);
                        if (n < 0) n = 0;
                    }
                    ren_on = 0;
                }
                ifs_cd(prev);
                dirty = 1;
            }
            if (typed) {
                char b[72];
                int k = 0;
                const char *p = ren_mode ? "move into " : "rename ";
                while (*p && k + 1 < 72) b[k++] = *p++;
                p = ren_buf;
                while (*p && k + 1 < 72) b[k++] = *p++;
                b[k] = 0;
                copy_z(status, 72, b);
                dirty = 1;
            }
            key = 0;
        } else if ((ctx_on || desk_menu || shpref_on) && key) {
            if (key == K_UP || key == K_DN) {
                int dir = (key == K_DN) ? 1 : -1;
                if (ctx_on) {
                    ctx_hi += dir;
                    if (ctx_hi < 0) ctx_hi = 11;
                    if (ctx_hi > 11) ctx_hi = 0;
                } else if (shpref_on)
                    pref_hi = pref_hi ? 0 : 1;
                else
                    desk_hi = desk_hi ? 0 : 1;
                dirty = 1;
            } else if (key == '\r' || key == '\n') {
                int mx0 = ctx_x, my0 = ctx_y, cw, ch;
                if (shpref_on) {
                    cw = 220;
                    ch = 72;
                } else if (desk_menu) {
                    cw = 168;
                    ch = 44;
                } else {
                    cw = 120;
                    ch = 12 * 16 + 8;
                }
                if (mx0 + cw > sh_w) mx0 = sh_w - cw;
                if (my0 + ch > sh_h) my0 = sh_h - ch;
                mx = mx0 + 16;
                if (ctx_on)
                    my = my0 + 6 + ctx_hi * 16 + 4;
                else if (shpref_on)
                    my = my0 + (pref_hi ? 50 : 30);
                else
                    my = my0 + (desk_hi ? 30 : 10);
                mb |= 1;
                pmb &= ~1;
                mouse_set_fb(mx, my);
                dirty = 1;
            }
            key = 0;
        } else if (term_on && win_on && !win_min && !win_sus && key) {
            /* Same line editor and runner as the kernel shell (TPL and tasm).
             * Drain every key already queued before the repaint. One paint
             * per character let a fast line overflow the 8042 and drop keys. */
            char pr[96];
            while (key > 0 && term_on && win_on && !win_min && !win_sus && running) {
            if (key == 8 || key == 127 || key == '\b') {
                inpos = term_pos;
                line_back(term, &term_n);
                term_pos = inpos;
                term_dirty = 1;
            } else if (key == K_DEL || key == 4) {
                inpos = term_pos;
                line_del(term, &term_n);
                term_pos = inpos;
                term_dirty = 1;
            } else if (key == K_LEFT) {
                if (term_pos > 0) term_pos--;
                term_dirty = 1;
            } else if (key == K_RIGHT) {
                if (term_pos < term_n) term_pos++;
                term_dirty = 1;
            } else if (key == K_HOME || key == 1) {
                term_pos = 0;
                term_dirty = 1;
            } else if (key == K_END || key == 5) {
                term_pos = term_n;
                term_dirty = 1;
            } else if (key == K_UP) {
                if (!hd_shell_same && sh_sep_armed)
                    sh_hist_up(term, hd_term_cap, &term_n, &term_pos);
                else {
                    sh_hist_quiet = 1;
                    hist_up(term, hd_term_cap, &term_n);
                    sh_hist_quiet = 0;
                    term_pos = term_n;
                }
                term_dirty = 1;
            } else if (key == K_DN) {
                if (!hd_shell_same && sh_sep_armed)
                    sh_hist_down(term, hd_term_cap, &term_n, &term_pos);
                else {
                    sh_hist_quiet = 1;
                    hist_down(term, hd_term_cap, &term_n);
                    sh_hist_quiet = 0;
                    term_pos = term_n;
                }
                term_dirty = 1;
            } else if (key == K_PGUP) {
                sh_view += 4;
                if (sh_view > sh_row) sh_view = sh_row;
                term_dirty = 1;
            } else if (key == K_PGDN) {
                sh_view -= 4;
                if (sh_view < 0) sh_view = 0;
                term_dirty = 1;
            } else if (key == 3) {
                clip_copy(term, term_n);
                term_dirty = 1;
            } else if (key == 24) {
                clip_copy(term, term_n);
                term[0] = 0;
                term_n = 0;
                term_pos = 0;
                term_dirty = 1;
            } else if (key == 22) {
                int k;
                inpos = term_pos;
                for (k = 0; k < clip_n && clipb[k] && clipb[k] != '\n' && clipb[k] != '\r'; k++) {
                    if (term_n + 1 >= hd_term_cap) {
                        if (!pool_fit(&hd_term, &hd_term_cap, term_n + 2)) break;
                        term = hd_term;
                    }
                    line_insert(term, hd_term_cap, &term_n, (unsigned char)clipb[k]);
                }
                term_pos = inpos;
                term_dirty = 1;
            } else if (key == 26) {
                sh_cap = 1;
                job_on_cancel();
                sh_cap = 0;
                term_dirty = 1;
                dirty = 1;
            } else if (key >= 32 && key < 127) {
                inpos = term_pos;
                if (term_n + 1 >= hd_term_cap) {
                    if (!pool_fit(&hd_term, &hd_term_cap, term_n + 2)) {
                        term_dirty = 1;
                    } else {
                        term = hd_term;
                        line_insert(term, hd_term_cap, &term_n, key);
                        term_pos = inpos;
                        term_dirty = 1;
                    }
                } else {
                    line_insert(term, hd_term_cap, &term_n, key);
                    term_pos = inpos;
                    term_dirty = 1;
                }
            } else if (key == '\r' || key == '\n') {
                term[term_n] = 0;
                sh_prompt_now(pr, 96);
                sh_screen_puts(pr);
                sh_screen_puts(term);
                sh_screen_putc('\n');
                sh_view = 0;
                if (term_n > 0) {
                    if (!hd_shell_same && sh_sep_armed)
                        sh_hist_push(term);
                    else {
                        sh_hist_quiet = 1;
                        hist_save(term);
                        sh_hist_quiet = 0;
                    }
                    sh_gx = win_x;
                    sh_gy = win_y;
                    sh_gw = win_w;
                    sh_gh = win_h;
                    sh_grad = rad_px;
                    sh_gcomp = &comp;
                    sh_mx = mx;
                    sh_my = my;
                    hd_shell_exec(term);
                    if (sh_sep_exit) {
                        term_on = 0;
                        win_on = 0;
                        win_min = 0;
                        win_sus = 0;
                        sh_shell_closed();
                        copy_z(status, 72, "shell process ended");
                        sh_sep_exit = 0;
                    } else if (sh_leave_desk || (hd_shell_same && halted)) {
                        running = 0;
                    } else {
                        copy_z(status, 72, term);
                    }
                    n = hd_names(view, names, isdir, HD_MAX_ICONS);
                    if (n < 0) n = 0;
                }
                term_n = 0;
                term_pos = 0;
                term[0] = 0;
                under_ok = 0;
                desk_snap_ok = 0;
                snap_need = 1;
                dirty = 1;
            }
            if (!running || !term_on || !win_on || win_min || win_sus) break;
            key = shell_pull_key();
            if (key == 27) {
                /* Esc closes the window on the next pass, not mid-line. */
                key_push = 27;
                break;
            }
            }
            key = 0;
        } else if (menu && key) {
            if ((key == K_UP || key == K_DN || key == K_LEFT || key == K_RIGHT) && !search_n) {
                if (key == K_UP) {
                    if (menu_row > 0) menu_row--;
                } else if (key == K_DN) {
                    int lim = menu_col ? 5 : 6;
                    if (menu_row < lim) menu_row++;
                } else if (key == K_LEFT)
                    menu_col = 0;
                else {
                    menu_col = 1;
                    if (menu_row > 5) menu_row = 5;
                }
                dirty = 1;
            } else if ((key == K_UP || key == K_DN) && search_n > 0 && n > 0) {
                int dir = key == K_DN ? 1 : -1;
                int i0 = sel, step, found = -1;
                if (i0 < 0 || i0 >= n) i0 = dir > 0 ? -1 : n;
                for (step = 0; step < n; step++) {
                    int j = i0 + dir * (step + 1);
                    while (j < 0) j += n;
                    while (j >= n) j -= n;
                    if (hd_prefix(search, names[j])) {
                        found = j;
                        break;
                    }
                }
                if (found >= 0) {
                    sel = found;
                    copy_z(status, 72, names[sel]);
                    dirty = 1;
                }
            } else if (key == 8 || key == 127 || key == '\b' || key == K_DEL) {
                if (search_n > 0) {
                    search_n--;
                    search[search_n] = 0;
                }
                search_on = 1;
                dirty = 1;
            } else if (key >= 32 && key < 127 && search_n + 1 < 40) {
                search[search_n++] = (char)key;
                search[search_n] = 0;
                search_on = 1;
                for (i = 0; i < n; i++) {
                    if (hd_prefix(search, names[i])) {
                        sel = i;
                        copy_z(status, 72, names[i]);
                        break;
                    }
                }
                dirty = 1;
            } else if ((key == '\r' || key == '\n') && !search_n) {
                int px = 0, py = 0, ly, lx;
                hd_panel_geo(btn_x, btn_y, btn_w, btn_h, sh_w, sh_h, &px, &py);
                if (!menu_col) {
                    ly = menu_row >= 6 ? 185 : 65 + menu_row * 20;
                    lx = px + 40;
                } else {
                    ly = menu_row == 3 ? 130 : menu_row == 4 ? 150 : 65 + menu_row * 20;
                    lx = px + 180;
                }
                mx = lx;
                my = py + ly;
                mb |= 1;
                pmb &= ~1;
                mouse_set_fb(mx, my);
                dirty = 1;
            } else if (key == '\r' || key == '\n') {
                int ix = sel, step;
                if (ix < 0 || ix >= n || !hd_prefix(search, names[ix])) {
                    ix = -1;
                    for (step = 0; step < n; step++) {
                        if (hd_prefix(search, names[step])) {
                            ix = step;
                            break;
                        }
                    }
                }
                if (ix >= 0) {
                    sel = ix;
                    idrag = ix;
                    idrag_x = HD_OX + (ix % 8) * (HD_IW + HD_GAP);
                    idrag_y = HD_OY + (ix / 8) * (HD_IH + HD_GAP);
                    menu = 0;
                    search_on = 0;
                    search_n = 0;
                    search[0] = 0;
                    desk_focus = 1;
                    dirty = 1;
                }
            }
            key = 0;
        } else if (key) {
            if (key == 'c' || key == 'C') {
                comp_on = 1;
                menu = 0;
                search_on = 0;
                edit_row = -1;
                copy_z(status, 72, "compositor");
            }
            if (key == K_CTRL_SLASH) {
                show_path = !show_path;
                ifs_put(pathvis, show_path ? "1\n" : "0\n");
                copy_z(status, 72, show_path ? "path shown" : "path hidden");
            }
            if (key == 'q' || key == 'Q') {
                if (comp_on) {
                    comp_on = 0;
                    hd_comp_save(comppath, &comp);
                } else if (menu) {
                    menu = 0;
                    search_on = 0;
                } else
                    running = 0;
            }
            if (key == 'h' || key == 'H') {
                hide = !hide;
                ifs_put(hidepath, hide ? "1\n" : "0\n");
                copy_z(status, 72, hide ? "icons hidden" : "icons shown");
            }
            if (key == 'r' || key == 'R') {
                n = hd_names(view, names, isdir, HD_MAX_ICONS);
                if (n < 0) n = 0;
                copy_z(status, 72, "refreshed");
            }
            /* Z kills focused window */
            if ((key == 'z' || key == 'Z') && win_on) {
                win_on = 0;
                win_min = 0;
                win_sus = 0;
                term_on = 0;
                term_n = 0;
                term_pos = 0;
                term[0] = 0;
                sh_shell_closed();
                ted_on = 0;
                ted_menu = 0;
                ted_saveas = 0;
                cab_on = 0;
                desk_focus = 1;
                copy_z(status, 72, "window killed");
            }
            if (key == 'm' || key == 'M') {
                if (win_on && !win_min) {
                    if (win_w < 600) {
                        win_x = 16;
                        win_y = 36;
                        win_w = 608;
                        win_h = 400;
                    } else {
                        win_x = 120;
                        win_y = 70;
                        win_w = 400;
                        win_h = 280;
                    }
                }
            }
            if (key == 's' || key == 'S') {
                if (win_on) win_sus = !win_sus;
            }
            if (key == '_' || key == '-') {
                if (win_on) {
                    win_min = 1;
                    desk_focus = 1;
                }
            }
            /* Home / Super open launcher */
            if (key == K_HOME || key == K_SUPER) {
                menu = 1;
                hover = 1;
                search_on = 1;
                menu_row = 0;
                menu_col = 0;
                desk_focus = 0;
                dirty = 1;
            }
            /* PgUp / PgDn browse storage when desktop focused */
            if (desk_focus && !menu && !search_on && !(win_on && !win_min)) {
                if (key == K_PGUP) {
                    if (hd_view_up(view, floor)) {
                        n = hd_names(view, names, isdir, HD_MAX_ICONS);
                        if (n < 0) n = 0;
                        sel = -1;
                        copy_z(status, 72, view);
                    }
                }
                if (key == K_PGDN) {
                    int pick = sel;
                    if (pick < 0) {
                        for (i = 0; i < n; i++)
                            if (isdir[i]) {
                                pick = i;
                                break;
                            }
                    }
                    if (pick >= 0 && pick < n && isdir[pick]) {
                        int L = 0;
                        while (view[L] && L + 1 < 120) L++;
                        if (L > 0 && view[L - 1] != '/' && L + 1 < 120) view[L++] = '/';
                        i = 0;
                        while (names[pick][i] && L + 1 < 120) view[L++] = names[pick][i++];
                        view[L] = 0;
                        n = hd_names(view, names, isdir, HD_MAX_ICONS);
                        if (n < 0) n = 0;
                        sel = -1;
                        copy_z(status, 72, view);
                    }
                }
            }
            /* brightness [ ] */
            if (key == ']' || key == '=') {
                bright += 8;
                if (bright > 255) bright = 255;
                paper = hd_brighten(((u32)br << 16) | ((u32)bg << 8) | (u32)bb, bright);
                os_fb_wall_set_pad(paper);
                if (nw == 0) hd_wall_empty();
                else if (os_fb_wall_png_ok()) os_fb_wall_apply();
            }
            if (key == '[') {
                bright -= 8;
                if (bright < 16) bright = 16;
                paper = hd_brighten(((u32)br << 16) | ((u32)bg << 8) | (u32)bb, bright);
                os_fb_wall_set_pad(paper);
                if (nw == 0) hd_wall_empty();
                else if (os_fb_wall_png_ok()) os_fb_wall_apply();
            }
        }

        /* Right-click → file menu, or Shell / Shell preferences on empty desk. */
        if ((mb & 2) && !(pmb & 2) && !comp_on) {
            int ix = -1;
            int on_shell = term_on && win_on && !win_min && mx >= win_x && mx < win_x + win_w &&
                           my >= win_y && my < win_y + win_h;
            if (on_shell) {
                ctx_on = 0;
                desk_menu = 0;
                shpref_on = 1;
                pref_hi = hd_shell_same ? 1 : 0;
                ctx_x = mx;
                ctx_y = my;
                dirty = 1;
            } else if (!hide && comp.ui_icons && hd_hit_icon(mx, my, n, &ix)) {
                ctx_on = 1;
                ctx_hi = 0;
                ctx_sel = ix;
                ctx_x = mx;
                ctx_y = my;
                sel = ix;
                desk_menu = 0;
                shpref_on = 0;
                dirty = 1;
            } else {
                ctx_on = 0;
                shpref_on = 0;
                desk_menu = 1;
                desk_hi = 0;
                ctx_x = mx;
                ctx_y = my;
                dirty = 1;
            }
        }

        /* mouse click edge */
        if ((mb & 1) && !(pmb & 1)) {
            int ix = -1;
            int px = 0, py = 0;
            hd_panel_geo(btn_x, btn_y, btn_w, btn_h, sh_w, sh_h, &px, &py);
            /* Resolution Keep / Revert dialog — always on top while prompting. */
            if (res_prompt) {
                int dx = (sh_w - HD_RES_DLG_W) / 2;
                int dy = (sh_h - HD_RES_DLG_H) / 2;
                int by = dy + HD_RES_DLG_H - 48;
                if (dx < 8) dx = 8;
                if (dy < 8) dy = 8;
                if (my >= by && my < by + 28 && mx >= dx + 24 && mx < dx + 174) {
                    /* Keep — persist to disk (never under 640×480). */
                    if (comp.res_w > 0 && (comp.res_w < 640 || comp.res_h < 480)) {
                        comp.res_w = res_got_w >= 640 ? res_got_w : 640;
                        comp.res_h = res_got_h >= 480 ? res_got_h : 480;
                    }
                    if (comp.res_w == 0 && (res_got_w < 640 || res_got_h < 480)) {
                        comp.res_w = 640;
                        comp.res_h = 480;
                        os_fb_mode_desk(640, 480);
                    }
                    hd_comp_save(comppath, &comp);
                    os_fb_jit_compile();
                    res_prompt = 0;
                    res_light = 0;
                    dirty = 1;
                    copy_z(status, 72, "display settings saved");
                    pmb = mb;
                    continue;
                }
                if (my >= by && my < by + 28 && mx >= dx + 200 && mx < dx + 350) {
                    /* Revert — do not save */
                    comp.res_w = res_prev_w;
                    comp.res_h = res_prev_h;
                    if (res_prev_w >= 640 && res_prev_h >= 480)
                        os_fb_mode_desk(res_prev_w, res_prev_h);
                    else
                        os_fb_mode_monitor();
                    os_fb_jit_compile();
                    if (nw > 0) {
                        os_fb_wall_set_fit(comp.wall_fit);
                        os_fb_wall_set_zoom(comp.wall_zoom);
                        os_fb_wall_set_pad(paper);
                        hd_cat(wallpath, 80, "/backgrounds/", walls[wall_i]);
                        os_fb_wall_load(wallpath);
                    }
                    res_prompt = 0;
                    res_light = 0;
                    under_ok = 0;
                    desk_snap_ok = 0;
                    apply_desk = 1;
                    dirty = 1;
                    copy_z(status, 72, "display settings reverted");
                    pmb = mb;
                    continue;
                }
                /* Clicks outside the dialog are ignored while prompting. */
                pmb = mb;
                continue;
            }
            /* Shell menu and shell preferences (empty-desk right-click). */
            if (shpref_on || desk_menu) {
                int mx0 = ctx_x, my0 = ctx_y;
                int cw = shpref_on ? 220 : 168;
                int ch = shpref_on ? 72 : 44;
                int hit = 0;
                if (mx0 + cw > sh_w) mx0 = sh_w - cw;
                if (my0 + ch > sh_h) my0 = sh_h - ch;
                if (mx >= mx0 && mx < mx0 + cw && my >= my0 && my < my0 + ch) hit = 1;
                if (shpref_on && hit) {
                    int row = my - my0;
                    if (row >= 22 && row < 42) hd_shell_set_mode(0, term_on);
                    else if (row >= 42) hd_shell_set_mode(1, term_on);
                    ifs_put(shellpath, hd_shell_same ? "same\n" : "separate\n");
                    copy_z(status, 72, hd_shell_same ? "shell: same process" : "shell: separate process");
                    shpref_on = 0;
                    desk_menu = 0;
                    dirty = 1;
                    term_dirty = 1;
                    pmb = mb;
                    continue;
                }
                if (desk_menu && hit) {
                    int row = my - my0;
                    if (row < 22) {
                        if (!term_on) {
                            hd_shell_grow(&win_x, &win_y, &win_w, &win_h);
                            hd_shell_attach();
                            term_n = 0;
                            term_pos = 0;
                            term[0] = 0;
                        }
                        term_on = 1;
                        ted_on = 0;
                        cab_on = 0;
                        win_on = 1;
                        win_min = 0;
                        win_sus = 0;
                        desk_focus = 0;
                        menu = 0;
                        copy_z(status, 72, hd_shell_same ? "shell · same process" : "shell · separate process");
                        snap_need = 1;
                        desk_snap_ok = 0;
                    } else {
                        shpref_on = 1;
                    }
                    desk_menu = 0;
                    dirty = 1;
                    pmb = mb;
                    continue;
                }
                if (!hit) {
                    desk_menu = 0;
                    shpref_on = 0;
                    dirty = 1;
                }
            }
            /* Context menu hit */
            if (ctx_on && ctx_sel >= 0 && ctx_sel < n) {
                int cw = 120, ch = 12 * 16 + 8;
                int mx0 = ctx_x, my0 = ctx_y, item = -1;
                char prev[96], full[140];
                if (mx0 + cw > sh_w) mx0 = sh_w - cw;
                if (my0 + ch > sh_h) my0 = sh_h - ch;
                if (mx >= mx0 && mx < mx0 + cw && my >= my0 && my < my0 + ch) {
                    item = (my - my0 - 6) / 16;
                    if (item < 0) item = 0;
                    if (item > 11) item = 11;
                    /* build path */
                    {
                        int L = 0, k = 0;
                        while (view[L] && L + 1 < 120) {
                            full[L] = view[L];
                            L++;
                        }
                        if (L > 0 && full[L - 1] != '/' && L + 1 < 140) full[L++] = '/';
                        while (names[ctx_sel][k] && L + 1 < 140) full[L++] = names[ctx_sel][k++];
                        full[L] = 0;
                    }
                    if (item == 0) {
                        /* Open — same release path as a click, held on the icon. */
                        int ox = HD_OX + (ctx_sel % 8) * (HD_IW + HD_GAP);
                        int oy = HD_OY + (ctx_sel / 8) * (HD_IH + HD_GAP);
                        sel = ctx_sel;
                        ctx_on = 0;
                        idrag = ctx_sel;
                        idrag_x = ox;
                        idrag_y = oy;
                        dx0 = mx - ox;
                        dy0 = my - oy;
                    } else if (item == 1 || item == 2) { /* Copy / Cut */
                        int k = 0;
                        while (full[k] && k + 1 < 140) {
                            clip_path[k] = full[k];
                            k++;
                        }
                        clip_path[k] = 0;
                        k = 0;
                        while (names[ctx_sel][k] && k + 1 < 40) {
                            clip_name[k] = names[ctx_sel][k];
                            k++;
                        }
                        clip_name[k] = 0;
                        clip_cut = (item == 2);
                        clip_ok = 1;
                        copy_z(status, 72, item == 2 ? "cut" : "copied");
                        ctx_on = 0;
                        dirty = 1;
                    } else if (item == 3 && clip_ok) { /* Paste into this folder */
                        char leaf[40], destpath[160];
                        int dup;
                        ifs_path(prev, 96);
                        ifs_cd(view);
                        if (ifs_stat(clip_path, 0) == -2)
                            copy_z(status, 72, "paste: is a directory");
                        else if (hd_fresh_name(leaf, 40, clip_name))
                            copy_z(status, 72, "paste fail");
                        else {
                            hd_join(destpath, 160, view, leaf);
                            dup = hd_file_dup(clip_path, destpath);
                            if (dup == -2)
                                copy_z(status, 72, "paste: is a directory");
                            else if (dup)
                                copy_z(status, 72, "paste fail");
                            else {
                                if (clip_cut) {
                                    if (ifs_del(clip_path))
                                        copy_z(status, 72, "pasted — source remains");
                                    else {
                                        clip_ok = 0;
                                        copy_z(status, 72, "pasted");
                                    }
                                } else
                                    copy_z(status, 72, "pasted");
                                n = hd_names(view, names, isdir, HD_MAX_ICONS);
                                if (n < 0) n = 0;
                            }
                        }
                        ifs_cd(prev);
                        ctx_on = 0;
                        dirty = 1;
                    } else if (item == 5) { /* Delete */
                        ifs_path(prev, 96);
                        ifs_cd(view);
                        if (ifs_del(names[ctx_sel]))
                            copy_z(status, 72, "delete fail");
                        else {
                            copy_z(status, 72, "deleted");
                            n = hd_names(view, names, isdir, HD_MAX_ICONS);
                            if (n < 0) n = 0;
                            sel = -1;
                        }
                        ifs_cd(prev);
                        ctx_on = 0;
                        dirty = 1;
                    } else if (item == 6) { /* Rename — type the new name here */
                        int k = 0;
                        while (names[ctx_sel][k] && k + 1 < 40) {
                            ren_old[k] = names[ctx_sel][k];
                            ren_buf[k] = names[ctx_sel][k];
                            k++;
                        }
                        ren_old[k] = 0;
                        ren_buf[k] = 0;
                        ren_n = k;
                        ren_mode = 0;
                        ren_on = 1;
                        copy_z(status, 72, "rename ");
                        {
                            int s = 7;
                            k = 0;
                            while (ren_buf[k] && s + 1 < 72) status[s++] = ren_buf[k++];
                            status[s] = 0;
                        }
                        ctx_on = 0;
                        dirty = 1;
                    } else if (item == 7) { /* Edit — open in-desk ted */
                        if (hd_ends_png(names[ctx_sel])) {
                            copy_z(status, 72, "png — open to view");
                        } else {
                            char full[160];
                            int rr;
                            ted_join_dir(full, 160, view, names[ctx_sel]);
                            rr = ted_load_buf(full);
                            if (rr == -2)
                                copy_z(status, 72, "is a directory");
                            else if (rr == -3)
                                copy_z(status, 72, "File is large");
                            else if (rr == -4)
                                copy_z(status, 72, "Not a text file");
                            else if (rr)
                                copy_z(status, 72, "ted fail");
                            else {
                                ted_on = 1;
                                cab_on = 0;
                                if (term_on) sh_shell_closed();
                                term_on = 0;
                                term_n = 0;
                                term_pos = 0;
                                term[0] = 0;
                                ted_menu = 0;
                                ted_saveas = 0;
                                win_on = 1;
                                win_min = 0;
                                win_sus = 0;
                                desk_focus = 0;
                                snap_need = 1;
                                desk_snap_ok = 0;
                                if (win_w < 420) {
                                    win_w = 480;
                                    win_h = 320;
                                }
                                copy_z(status, 72, "ted");
                            }
                        }
                        ctx_on = 0;
                        dirty = 1;
                    } else if (item == 8 || item == 9 || item == 10) {
                        /* Properties / No timestamps / Clear stamps */
                        u32 sz = 0;
                        ifs_stat(full, &sz);
                        if (item == 9)
                            hd_write_meta(view, names[ctx_sel], 1, 0);
                        if (item == 10)
                            hd_write_meta(view, names[ctx_sel], hd_file_nostamp(view, names[ctx_sel]),
                                          1);
                        props_on = 1;
                        {
                            char b[72];
                            int k = 0;
                            puts_c(b, &k, 72, names[ctx_sel]);
                            puts_c(b, &k, 72, "  ");
                            puti(b, &k, 72, (int)sz);
                            puts_c(b, &k, 72, "b");
                            if (hd_file_nostamp(view, names[ctx_sel]) || !hd_machine_stamps_on())
                                puts_c(b, &k, 72, "  nostamp");
                            b[k] = 0;
                            copy_z(status, 72, b);
                        }
                        ctx_on = 0;
                        dirty = 1;
                    } else if (item == 11) { /* Add wall — copy PNG into /backgrounds */
                        int ar;
                        if (!hd_ends_png(names[ctx_sel]) || isdir[ctx_sel]) {
                            copy_z(status, 72, "add wall: pick a PNG");
                        } else {
                            ar = hd_wall_add_png(full, names[ctx_sel], walls, &nw, &wall_i);
                            if (ar == -2)
                                copy_z(status, 72, "add wall: not a desk PNG");
                            else if (ar == -3)
                                copy_z(status, 72, "add wall: need 64x64+ PNG");
                            else if (ar)
                                copy_z(status, 72, "add wall fail");
                            else {
                                hd_cat(wallpath, 80, HD_WALL_DIR "/", walls[wall_i]);
                                if (!os_fb_wall_load(wallpath)) {
                                    char wsel[96], wline[48];
                                    int k = 0;
                                    hd_user_path(wsel, 96, "homedesk.wall");
                                    while (walls[wall_i][k] && k + 1 < 46) {
                                        wline[k] = walls[wall_i][k];
                                        k++;
                                    }
                                    wline[k++] = '\n';
                                    wline[k] = 0;
                                    ifs_put(wsel, wline);
                                    copy_z(status, 72, "wall added ");
                                    {
                                        int s = 0;
                                        while (status[s]) s++;
                                        k = 0;
                                        while (walls[wall_i][k] && s + 1 < 72)
                                            status[s++] = walls[wall_i][k++];
                                        status[s] = 0;
                                    }
                                    under_ok = 0;
                                    desk_snap_ok = 0;
                                    apply_desk = 1;
                                } else
                                    copy_z(status, 72, "added — load fail");
                            }
                        }
                        ctx_on = 0;
                        dirty = 1;
                    } else if (item == 4) { /* Move into a folder you type */
                        int k = 0;
                        while (names[ctx_sel][k] && k + 1 < 40) {
                            ren_old[k] = names[ctx_sel][k];
                            k++;
                        }
                        ren_old[k] = 0;
                        ren_buf[0] = 0;
                        ren_n = 0;
                        ren_mode = 1;
                        ren_on = 1;
                        copy_z(status, 72, "move into ");
                        ctx_on = 0;
                        dirty = 1;
                    }
                    continue;
                } else {
                    ctx_on = 0;
                    dirty = 1;
                }
            }
            int on_btn, on_panel;
            /* px/py already from hd_panel_geo at click entry. */

            if (comp_on && mx >= cx0 && mx < cx0 + HC_CW && my >= cy0 && my < cy0 + HC_CH) {
                int row;
                if (my < cy0 + 36) {
                    if (mx >= cx0 + 100 && mx < cx0 + 128) {
                        comp_tab = 0;
                        under_ok = 0;
                        dirty = 1;
                    } else if (mx >= cx0 + 132 && mx < cx0 + 172) {
                        comp_tab = 1;
                        under_ok = 0;
                        dirty = 1;
                    } else if (mx >= cx0 + 176 && mx < cx0 + 204) {
                        comp_tab = 2;
                        edit_row = -1;
                        edit_n = 0;
                        editbuf[0] = 0;
                        under_ok = 0;
                        dirty = 1;
                    } else if (mx >= cx0 + 208 && mx < cx0 + 244) {
                        comp_tab = 3;
                        under_ok = 0;
                        dirty = 1;
                    } else if (mx >= cx0 + 250 && mx < cx0 + 302) {
                        char jitpath[96], jinfo[40];
                        hd_user_path(jitpath, 96, "homedesk.fbjit");
                        if (os_fb_jit_compile()) {
                            copy_z(status, 72, "compile failed");
                        } else {
                            os_fb_jit_save(jitpath);
                            os_fb_jit_info(jinfo, 40);
                            copy_z(status, 72, "compiled ");
                            {
                                int k = 0;
                                while (status[k]) k++;
                                {
                                    const char *p = jinfo;
                                    while (*p && k + 1 < 72) status[k++] = *p++;
                                    status[k] = 0;
                                }
                            }
                        }
                        under_ok = 0;
                        dirty = 1;
                    } else if (mx >= cx0 + 310 && mx < cx0 + 348) {
                        char jitpath[96];
                        hd_user_path(jitpath, 96, "homedesk.fbjit");
                        comp_on = 0;
                        hd_comp_save(comppath, &comp);
                        os_fb_set_alpha_thresh(comp.v[HC_ALPHA]);
                        if (!os_fb_jit_compile()) os_fb_jit_save(jitpath);
                        copy_z(status, 72, "compositor saved + JIT");
                    } else if (mx >= cx0 + 350 && mx < cx0 + 420) {
                        hd_comp_defaults(&comp);
                        os_fb_mode_monitor();
                        os_fb_jit_compile();
                        os_fb_set_alpha_thresh(comp.v[HC_ALPHA]);
                        os_fb_wall_set_fit(comp.wall_fit);
                        os_fb_wall_set_zoom(comp.wall_zoom);
                        os_fb_wall_set_pad(paper);
                        if (nw > 0) {
                            wall_i = 0;
                            hd_cat(wallpath, 80, "/backgrounds/", walls[0]);
                            os_fb_wall_load(wallpath);
                        }
                        apply_desk = 1;
                        under_ok = 0;
                        desk_snap_ok = 0;
                        copy_z(status, 72, "compositor reset");
                    }
                } else if (comp_tab == 0) {
                    if (my >= cy0 + HC_CH - 52 && my < cy0 + HC_CH - 32) {
                        if (mx >= cx0 + 12 && mx < cx0 + 100) {
                            comp.hide_border = !comp.hide_border;
                            hd_comp_save(comppath, &comp);
                            apply_desk = 1;
                            under_ok = 0;
                        } else if (mx >= cx0 + 106 && mx < cx0 + 186) {
                            comp.hide_btns = !comp.hide_btns;
                            hd_comp_save(comppath, &comp);
                            apply_desk = 1;
                            under_ok = 0;
                        } else if (mx >= cx0 + 192 && mx < cx0 + 264) {
                            comp.mac_glass = !comp.mac_glass;
                            if (comp.mac_glass) {
                                comp.v[HC_BLUR] = 0;
                                if (comp.v[HC_SHADOW] < 300) comp.v[HC_SHADOW] = 420;
                                if (comp.v[HC_OPACITY] > 920) comp.v[HC_OPACITY] = 880;
                            }
                            hd_comp_save(comppath, &comp);
                            apply_desk = 1;
                            under_ok = 0;
                        } else if (mx >= cx0 + 270 && mx < cx0 + 342) {
                            /* Grad is never a desk wallpaper — stay off. */
                            comp.ui_grad = 0;
                            hd_comp_save(comppath, &comp);
                            apply_desk = 1;
                            under_ok = 0;
                        } else if (mx >= cx0 + 348 && mx < cx0 + 420) {
                            comp.ui_home = !comp.ui_home;
                            hd_comp_save(comppath, &comp);
                            apply_desk = 1;
                            under_ok = 0;
                        }
                    } else
                        for (row = 0; row < HC_N; row++) {
                            int ry = cy0 + 40 + row * crow;
                            int track_x = cx0 + 92, track_w = 200;
                            if (my >= ry && my < ry + crow) {
                                if (mx >= cx0 + 308 && mx < cx0 + 410) {
                                    edit_row = row;
                                    edit_n = 0;
                                    editbuf[0] = 0;
                                } else if (mx >= track_x - 4 && mx < track_x + track_w + 8) {
                                    int span = hc_max[row] - hc_min[row];
                                    int pos = mx - track_x;
                                    if (pos < 0) pos = 0;
                                    if (pos > track_w) pos = track_w;
                                    slide_drag = row;
                                    if (span > 0)
                                        comp.v[row] = hc_min[row] + (pos * span) / track_w;
                                    hd_comp_clamp(&comp);
                                    os_fb_set_alpha_thresh(comp.v[HC_ALPHA]);
                                }
                                break;
                            }
                        }
                } else if (comp_tab == 1) {
                    /* Colors: swatch pick or wheel hue. */
                    int hit = 0;
                    for (row = 0; row < HC_CN; row++) {
                        int col = row % 2, rr = row / 2;
                        int sx = cx0 + 12 + col * 150;
                        int sy = cy0 + 58 + rr * 28;
                        if (mx >= sx && mx < sx + 140 && my >= sy && my < sy + 26) {
                            col_sel = row;
                            hit = 1;
                            under_ok = 0;
                            dirty = 1;
                            break;
                        }
                    }
                    if (my >= cy0 + HC_CH - 52 && my < cy0 + HC_CH - 30 && mx >= cx0 + 300 &&
                        mx < cx0 + 372) {
                        comp.cur_glow = comp.cur_glow ? 0 : 1;
                        hd_comp_save(comppath, &comp);
                        hit = 1;
                        under_ok = 0;
                        dirty = 1;
                        copy_z(status, 72, comp.cur_glow ? "cursor neon on" : "cursor neon none");
                    }
                    if (!hit) {
                        int dx = mx - HC_WHEEL_CX, dy = my - HC_WHEEL_CY;
                        int d2 = dx * dx + dy * dy;
                        int r2 = HC_WHEEL_R * HC_WHEEL_R;
                        int ri = (HC_WHEEL_R - 8) * (HC_WHEEL_R - 8);
                        if (d2 <= r2 && d2 >= ri / 4) {
                            int hue = hd_atan2_deg(-dy, dx);
                            comp.col[col_sel] = hd_hsv(hue, 255, 255);
                            wheel_drag = 1;
                            apply_desk = 1;
                            under_ok = 0;
                        }
                    }
                } else if (comp_tab == 2) {
                    /* Res: instant switch + always Keep/Revert prompt (not saved until Keep). */
                    int ri, applied = 0, ask_w = 0, ask_h = 0, mon = 0;
                    if (mx >= cx0 + 12 && mx < cx0 + 142 && my >= cy0 + 58 && my < cy0 + 80) {
                        int mw = 640, mh = 480;
                        os_fb_monitor_size(&mw, &mh);
                        ask_w = mw;
                        ask_h = mh;
                        mon = 1;
                        applied = 1;
                    }
                    if (!applied)
                        for (ri = 0; ri < HD_RES_N; ri++) {
                            int col = ri % 4, rr = ri / 4;
                            int sx = cx0 + 12 + col * 105;
                            int sy = cy0 + 112 + rr * 26;
                            if (mx >= sx && mx < sx + 98 && my >= sy && my < sy + 22) {
                                ask_w = hd_res_list[ri][0];
                                ask_h = hd_res_list[ri][1];
                                applied = 1;
                                break;
                            }
                        }
                    if (applied && ask_w >= 30 && ask_h >= 30) {
                        int gv = 0, gh = 0, gp = 0, gph = 0;
                        if (ask_w < 640) ask_w = 640;
                        if (ask_h < 480) ask_h = 480;
                        res_prev_w = comp.res_w;
                        res_prev_h = comp.res_h;
                        res_ask_w = ask_w;
                        res_ask_h = ask_h;
                        if (mon) {
                            comp.res_w = 0;
                            comp.res_h = 0;
                        } else {
                            comp.res_w = ask_w;
                            comp.res_h = ask_h;
                        }
                        os_fb_mode_desk(ask_w, ask_h);
                        os_fb_get_size(&gv, &gh, &gp, &gph);
                        res_got_w = gp;
                        res_got_h = gph;
                        res_warn = 0;
                        if (ask_w > gp || ask_h > gph || ask_w > 1920 || ask_h > 1200)
                            res_warn = 1;
                        else if (gp < 320 || gph < 240 || ask_w < 320 || ask_h < 240)
                            res_warn = 2;
                        if (nw > 0) {
                            os_fb_wall_set_fit(comp.wall_fit);
                            os_fb_wall_set_zoom(comp.wall_zoom);
                            os_fb_wall_set_pad(paper);
                            hd_cat(wallpath, 80, "/backgrounds/", walls[wall_i]);
                            os_fb_wall_load(wallpath);
                        }
                        os_fb_jit_compile();
                        res_prompt = 1;
                        res_left = HD_RES_COUNTDOWN;
                        res_last_sec = sec;
                        res_light = 0;
                        under_ok = 0;
                        desk_snap_ok = 0;
                        apply_desk = 1;
                        dirty = 1;
                        copy_z(status, 72, "Keep = save · wait = revert");
                        pmb = mb;
                        continue;
                    }
                    if (!applied && my >= cy0 + HC_CH - 56 && my < cy0 + HC_CH - 34 &&
                        mx >= cx0 + 200) {
                        /* Focus type-in for custom WxH */
                        edit_row = -2; /* special: resolution string */
                        edit_n = 0;
                        editbuf[0] = 0;
                        under_ok = 0;
                        dirty = 1;
                    }
                } else if (comp_tab == 3) {
                    /* Wall: prev/next, named chips, fit, zoom — apply to desk immediately. */
                    int fi, zx, wall_hit = 0, wall_redraw = 0;
                    static const int zchip[4] = {500, 1000, 1500, 2000};
                    static const char *chips[3] = {"infinit-vast.png", "dusk.png", "sea.png"};
                    char wsel[96], wline[48];
                    hd_user_path(wsel, 96, "homedesk.wall");
                    if (nw > 0 && my >= cy0 + 62 && my < cy0 + 84) {
                        os_fb_wall_set_fit(comp.wall_fit);
                        os_fb_wall_set_zoom(comp.wall_zoom);
                        os_fb_wall_set_pad(paper);
                        if (mx >= cx0 + 12 && mx < cx0 + 60) {
                            if (!hd_wall_load_next(walls, nw, &wall_i, -1)) wall_hit = 1;
                        } else if (mx >= cx0 + 68 && mx < cx0 + 116) {
                            if (!hd_wall_load_next(walls, nw, &wall_i, 1)) wall_hit = 1;
                        }
                    }
                    /* Vast / Dusk / Sea chips — only if that PNG is in /backgrounds. */
                    for (zx = 0; zx < 3; zx++) {
                        int sx = cx0 + 12 + zx * 140;
                        if (mx >= sx && mx < sx + 132 && my >= cy0 + 214 && my < cy0 + 238) {
                            int j, found = -1;
                            nw = hd_walls_reload(walls, &wall_i, 0);
                            if (hd_wall_is_desk(chips[zx])) {
                                for (j = 0; j < nw; j++)
                                    if (streq(walls[j], chips[zx])) {
                                        found = j;
                                        break;
                                    }
                            }
                            if (found >= 0) {
                                os_fb_wall_set_fit(comp.wall_fit);
                                os_fb_wall_set_zoom(comp.wall_zoom);
                                os_fb_wall_set_pad(paper);
                                if (!hd_wall_load_i(walls, found)) {
                                    wall_i = found;
                                    wall_hit = 1;
                                } else
                                    copy_z(status, 72, "wall load fail");
                            } else
                                copy_z(status, 72, "put that PNG in /backgrounds");
                            break;
                        }
                    }
                    if (wall_hit && nw > 0) {
                        int k = 0;
                        while (walls[wall_i][k] && k + 1 < 46) {
                            wline[k] = walls[wall_i][k];
                            k++;
                        }
                        wline[k++] = '\n';
                        wline[k] = 0;
                        ifs_put(wsel, wline);
                        copy_z(status, 72, walls[wall_i]);
                        under_ok = 0;
                        desk_snap_ok = 0;
                        snap_need = 0;
                        apply_desk = 1;
                        dirty = 1;
                        wall_redraw = 1;
                    }
                    for (fi = 0; fi < 4; fi++) {
                        int sx = cx0 + 12 + fi * 100;
                        if (mx >= sx && mx < sx + 92 && my >= cy0 + 118 && my < cy0 + 140) {
                            comp.wall_fit = fi;
                            os_fb_wall_set_fit(fi);
                            os_fb_wall_apply();
                            hd_comp_save(comppath, &comp);
                            under_ok = 0;
                            desk_snap_ok = 0;
                            apply_desk = 1;
                            dirty = 1;
                            wall_redraw = 1;
                            break;
                        }
                    }
                    if (my >= cy0 + 155 && my < cy0 + 178 && mx >= cx0 + 76 && mx < cx0 + 350) {
                        int track_x = cx0 + 80, track_w = 260, span = 4000 - 250, pos;
                        wall_zoom_drag = 1;
                        pos = mx - track_x;
                        if (pos < 0) pos = 0;
                        if (pos > track_w) pos = track_w;
                        comp.wall_zoom = 250 + (pos * span) / track_w;
                        os_fb_wall_set_zoom(comp.wall_zoom);
                        os_fb_wall_apply();
                        under_ok = 0;
                        desk_snap_ok = 0;
                        apply_desk = 1;
                        dirty = 1;
                        wall_redraw = 1;
                    }
                    for (zx = 0; zx < 4; zx++) {
                        int sx = cx0 + 12 + zx * 100;
                        if (mx >= sx && mx < sx + 92 && my >= cy0 + 260 && my < cy0 + 282) {
                            comp.wall_zoom = zchip[zx];
                            os_fb_wall_set_zoom(comp.wall_zoom);
                            os_fb_wall_apply();
                            hd_comp_save(comppath, &comp);
                            under_ok = 0;
                            desk_snap_ok = 0;
                            apply_desk = 1;
                            dirty = 1;
                            wall_redraw = 1;
                            break;
                        }
                    }
                    if (wall_redraw) {
                        pmb = mb; /* avoid click repeat */
                        continue; /* paint new wallpaper this frame */
                    }
                }
            } else {
            on_btn = (mx >= btn_x && mx < btn_x + btn_w && my >= btn_y && my < btn_y + btn_h);
            on_panel = (panel && mx >= px && mx < px + HD_PANEL_W && my >= py &&
                        my < py + HD_PANEL_H);
            (void)wall_dir; /* wallpaper catalog uses hd_walls_reload */

            /* Click off the launcher button/panel closes it. */
            if (menu && !on_btn && !on_panel) {
                menu = 0;
                search_on = 0;
                search_n = 0;
                search[0] = 0;
                desk_focus = 1;
            }

            /* launcher button: press starts drag; release toggles if not moved */
            if (on_btn && comp.ui_home) {
                btn_drag = 1;
                btn_moved = 0;
                bdx = mx - btn_x;
                bdy = my - btn_y;
            } else if (ctx_on) {
                /* handled below after menu geometry */
            } else if (panel && comp.ui_panel && mx >= px && mx < px + HD_PANEL_W &&
                       my >= py && my < py + HD_PANEL_H &&
                       !(win_on && !win_min && mx >= win_x && mx < win_x + win_w && my >= win_y &&
                         my < win_y + win_h)) {
                int ly = my - py;
                if (ly >= 30 && ly < 50) {
                    search_on = 1;
                } else if (ly >= 55 && ly < 75 && mx < px + 130) {
                    /* cabbagé lists this folder. Stay on the framebuffer. */
                    hide = 0;
                    menu = 0;
                    search_on = 0;
                    if (term_on) sh_shell_closed();
                    term_on = 0;
                    term_n = 0;
                    term_pos = 0;
                    term[0] = 0;
                    ted_on = 0;
                    ted_menu = 0;
                    ted_saveas = 0;
                    cab_on = 1;
                    cab_sel = -1;
                    desk_focus = 0;
                    hd_shell_grow(&win_x, &win_y, &win_w, &win_h);
                    win_on = 1;
                    win_min = 0;
                    win_sus = 0;
                    n = hd_names(view, names, isdir, HD_MAX_ICONS);
                    if (n < 0) n = 0;
                    copy_z(status, 72, view);
                    under_ok = 0;
                    desk_snap_ok = 0;
                    snap_need = 1;
                    dirty = 1;
                } else if (ly >= 75 && ly < 95 && mx < px + 130) {
                    /* Shell uses the kernel runner. Stay on the framebuffer. */
                    menu = 0;
                    search_on = 0;
                    if (!term_on) {
                        hd_shell_grow(&win_x, &win_y, &win_w, &win_h);
                        hd_shell_attach();
                        term_n = 0;
                        term_pos = 0;
                        term[0] = 0;
                    }
                    term_on = 1;
                    term_dirty = 0;
                    ted_on = 0;
                    ted_menu = 0;
                    ted_saveas = 0;
                    cab_on = 0;
                    win_on = 1;
                    win_min = 0;
                    win_sus = 0;
                    desk_focus = 0;
                    copy_z(status, 72,
                           hd_shell_same ? "shell · same process" : "shell · separate process");
                    under_ok = 0;
                    desk_snap_ok = 0;
                    snap_need = 1;
                    dirty = 1;
                } else if (ly >= 95 && ly < 115 && mx < px + 130) {
                    hide = !hide;
                    ifs_put(hidepath, hide ? "1\n" : "0\n");
                } else if (ly >= 115 && ly < 135 && mx < px + 130) {
                    comp_on = 1;
                    menu = 0;
                    search_on = 0;
                    copy_z(status, 72, "compositor");
                } else if (ly >= 120 && ly < 140 && mx >= px + 140) {
                    hd_set_machine_stamps(!hd_machine_stamps_on());
                    copy_z(status, 72,
                           hd_machine_stamps_on() ? "timestamps on" : "timestamps off (machine)");
                    dirty = 1;
                } else if (ly >= 140 && ly < 160 && mx >= px + 140) {
                    comp.btn_free = !comp.btn_free;
                    hd_comp_save(comppath, &comp);
                    copy_z(status, 72, comp.btn_free ? "home button free" : "home button docked");
                    dirty = 1;
                } else if (ly >= 135 && ly < 155 && mx < px + 130) {
                    show_path = !show_path;
                    ifs_put(pathvis, show_path ? "1\n" : "0\n");
                    copy_z(status, 72, show_path ? "path shown" : "path hidden");
                } else if (ly >= 155 && ly < 175 && mx < px + 130) {
                    running = 0;
                } else if (ly >= 155 && ly < 175 && mx >= px + 140) {
                    /* add wall — selected desktop PNG → /backgrounds catalog */
                    if (sel < 0 || sel >= n || isdir[sel] || !hd_ends_png(names[sel])) {
                        copy_z(status, 72, "select a PNG icon, then add wall");
                    } else {
                        char full[160];
                        int L = 0, k = 0, ar;
                        while (view[L] && L + 1 < 120) {
                            full[L] = view[L];
                            L++;
                        }
                        if (L > 0 && full[L - 1] != '/' && L + 1 < 140) full[L++] = '/';
                        while (names[sel][k] && L + 1 < 140) full[L++] = names[sel][k++];
                        full[L] = 0;
                        ar = hd_wall_add_png(full, names[sel], walls, &nw, &wall_i);
                        if (ar == -3)
                            copy_z(status, 72, "add wall: need 64x64+ PNG");
                        else if (ar)
                            copy_z(status, 72, "add wall fail");
                        else {
                            hd_cat(wallpath, 80, HD_WALL_DIR "/", walls[wall_i]);
                            if (!os_fb_wall_load(wallpath)) {
                                char wsel[96], wline[48];
                                k = 0;
                                hd_user_path(wsel, 96, "homedesk.wall");
                                while (walls[wall_i][k] && k + 1 < 46) {
                                    wline[k] = walls[wall_i][k];
                                    k++;
                                }
                                wline[k++] = '\n';
                                wline[k] = 0;
                                ifs_put(wsel, wline);
                                copy_z(status, 72, "wall added");
                                under_ok = 0;
                                desk_snap_ok = 0;
                                apply_desk = 1;
                            } else
                                copy_z(status, 72, "added — load fail");
                        }
                    }
                    dirty = 1;
                } else if (ly >= 175 && ly < 200 && mx < px + 160) {
                    /* Rescan /backgrounds so newly dropped PNGs join the list. */
                    char keep[40];
                    int k = 0;
                    keep[0] = 0;
                    if (nw > 0 && wall_i >= 0 && wall_i < nw) {
                        while (walls[wall_i][k] && k + 1 < 40) {
                            keep[k] = walls[wall_i][k];
                            k++;
                        }
                        keep[k] = 0;
                    }
                    nw = hd_walls_reload(walls, &wall_i, keep);
                    if (nw > 0) {
                        os_fb_wall_set_fit(comp.wall_fit);
                        os_fb_wall_set_zoom(comp.wall_zoom);
                        os_fb_wall_set_pad(paper);
                        if (hd_wall_load_i(walls, wall_i) &&
                            hd_wall_load_next(walls, nw, &wall_i, 1))
                            copy_z(status, 72, "walls refreshed — load fail");
                        else
                            copy_z(status, 72, "walls refreshed");
                        under_ok = 0;
                        desk_snap_ok = 0;
                        apply_desk = 1;
                    } else {
                        hd_wall_empty();
                        copy_z(status, 72, "no PNGs in /backgrounds");
                    }
                    dirty = 1;
                } else if (ly >= 55 && ly < 75 && mx >= px + 130) {
                    n = hd_names(view, names, isdir, HD_MAX_ICONS);
                    if (n < 0) n = 0;
                    copy_z(status, 72, "refreshed");
                } else if (ly >= 75 && ly < 95 && mx >= px + 130) {
                    slide = !slide;
                } else if (ly >= 95 && ly < 115 && mx >= px + 130 && nw > 0) {
                    char wsel[96], wline[48];
                    int k = 0;
                    os_fb_wall_set_fit(comp.wall_fit);
                    os_fb_wall_set_zoom(comp.wall_zoom);
                    os_fb_wall_set_pad(paper);
                    if (hd_wall_load_next(walls, nw, &wall_i, 1)) {
                        copy_z(status, 72, "wall load fail");
                    } else {
                        hd_user_path(wsel, 96, "homedesk.wall");
                        while (walls[wall_i][k] && k + 1 < 46) {
                            wline[k] = walls[wall_i][k];
                            k++;
                        }
                        wline[k++] = '\n';
                        wline[k] = 0;
                        ifs_put(wsel, wline);
                        copy_z(status, 72, walls[wall_i]);
                    }
                    under_ok = 0;
                    desk_snap_ok = 0;
                    apply_desk = 1;
                    dirty = 1;
                    pmb = mb;
                    continue;
                }
            } else if (win_on && !win_min) {
                int bi, hit_btn = -1;
                if (!comp.hide_btns)
                    for (bi = 0; bi < 4; bi++) {
                        int bx = win_x + HD_BTN_X0 + bi * HD_BTN_GAP;
                        int by = win_y + HD_BTN_YOFF;
                        int dx = mx - bx, dy = my - by;
                        if (dx * dx + dy * dy <= (HD_BTN_R + 2) * (HD_BTN_R + 2)) {
                            hit_btn = bi;
                            break;
                        }
                    }
                if (hit_btn == 0) {
                    win_on = 0;
                    win_sus = 0;
                    cab_on = 0;
                    desk_focus = 1; /* close */
                } else if (hit_btn == 1) {
                    win_min = 1;
                    desk_focus = 1; /* min */
                } else if (hit_btn == 2) {
                    if (win_w < 600) {
                        win_x = 16;
                        win_y = 36;
                        win_w = 608;
                        win_h = 400;
                    } else {
                        win_x = 120;
                        win_y = 70;
                        win_w = 400;
                        win_h = 280;
                    }
                } else if (hit_btn == 3) {
                    win_sus = !win_sus;
                } else if (ted_on && !win_sus && my >= win_y + 28 && my < win_y + 46 &&
                           mx >= win_x + 10 && mx < win_x + win_w - 10) {
                    /* File / Edit / Help tabs */
                    int tx = mx - (win_x + 12);
                    int which = tx / 42;
                    if (which >= 0 && which < 3) {
                        ted_menu = (ted_menu == which + 1) ? 0 : which + 1;
                        ted_saveas = 0;
                        ted_ui = 1;
                        desk_focus = 0;
                    }
                } else if (ted_on && ted_menu == 1 && my >= win_y + 44 && my < win_y + 44 + 72 &&
                           mx >= win_x + 10 && mx < win_x + 120) {
                    /* File dropdown: New / Save / Save As / Quit */
                    int item = (my - (win_y + 50)) / 16;
                    char savepath[160];
                    if (item == 0) {
                        ted_new_buf("untitled.txt");
                        ted_dirty = 1;
                        copy_z(status, 72, "new file");
                    } else if (item == 1) {
                        ted_join_dir(savepath, 160, view, ted_name);
                        ted_save(savepath);
                        copy_z(status, 72, "saved");
                        n = hd_names(view, names, isdir, HD_MAX_ICONS);
                        if (n < 0) n = 0;
                        desk_snap_ok = 0;
                        snap_need = 1;
                        dirty = 1;
                    } else if (item == 2) {
                        int i2 = 0;
                        ted_saveas = 1;
                        while (ted_name[i2] && i2 + 1 < 71) {
                            ted_asbuf[i2] = ted_name[i2];
                            i2++;
                        }
                        ted_asbuf[i2] = 0;
                        ted_asn = i2;
                    } else if (item == 3) {
                        if (ted_dirty && !ted_arm) {
                            ted_arm = 1;
                            copy_z(status, 72, "unsaved — Quit again");
                        } else {
                            ted_on = 0;
                            win_on = 0;
                            desk_focus = 1;
                            dirty = 1;
                        }
                    }
                    ted_menu = 0;
                    ted_ui = 1;
                    desk_focus = 0;
                } else if (ted_on && ted_menu == 2 && my >= win_y + 44 && my < win_y + 44 + 56 &&
                           mx >= win_x + 52 && mx < win_x + 162) {
                    int item = (my - (win_y + 50)) / 16;
                    if (item == 0) ted_copy_line();
                    else if (item == 1) ted_cut_line();
                    else if (item == 2) ted_paste();
                    ted_menu = 0;
                    ted_ui = 1;
                    desk_focus = 0;
                } else if (ted_on && ted_menu == 3) {
                    ted_menu = 0;
                    copy_z(status, 72, "^S save  ^A as  ^Q quit");
                    ted_ui = 1;
                    desk_focus = 0;
                } else if (cab_on && !ted_on && !term_on && !win_sus && my >= win_y + 58 &&
                           my < win_y + win_h - 8 && mx >= win_x + 8 && mx < win_x + win_w - 10) {
                    int show_up = !hd_at_floor(view, floor);
                    int rows = (win_h - 70) / 14;
                    int row = (my - (win_y + 58)) / 14;
                    int idx;
                    if (rows < 1) rows = 1;
                    if (rows > 24) rows = 24;
                    idx = show_up ? row - 1 : row;
                    if (row >= 0 && row < rows && show_up && row == 0) {
                        if (hd_view_up(view, floor)) {
                            n = hd_names(view, names, isdir, HD_MAX_ICONS);
                            if (n < 0) n = 0;
                            sel = -1;
                            cab_sel = -1;
                            copy_z(status, 72, view);
                            desk_snap_ok = 0;
                            snap_need = 1;
                            dirty = 1;
                        }
                    } else if (row >= 0 && row < rows && idx >= 0 && idx < n) {
                        int k = 0;
                        const char *a = view;
                        cab_sel = idx;
                        sel = idx;
                        while (*a && k + 1 < 140) path[k++] = *a++;
                        if (k > 0 && path[k - 1] != '/' && k + 1 < 140) path[k++] = '/';
                        a = names[idx];
                        while (*a && k + 1 < 140) path[k++] = *a++;
                        path[k] = 0;
                        if (isdir[idx]) {
                            hd_cat(view, 120, path, 0);
                            n = hd_names(view, names, isdir, HD_MAX_ICONS);
                            if (n < 0) n = 0;
                            sel = -1;
                            cab_sel = -1;
                            copy_z(status, 72, view);
                            desk_snap_ok = 0;
                            snap_need = 1;
                            dirty = 1;
                        } else {
                            int rr = hd_open_file(path, names[idx]);
                            if (rr == 2 || rr == 3) {
                                under_ok = 0;
                                desk_snap_ok = 0;
                                snap_need = 0;
                                comp_light = 0;
                                dirty = 1;
                                {
                                    int t = 0;
                                    mouse_poll();
                                    mouse_fb(&mx, &my, &mb);
                                    while ((mb & 1) && t++ < 400) {
                                        os_wait(2);
                                        mouse_poll();
                                        mouse_fb(&mx, &my, &mb);
                                    }
                                    pmb = mb;
                                }
                            } else if (rr == 0) {
                                ted_on = 1;
                                cab_on = 0;
                                if (term_on) sh_shell_closed();
                                term_on = 0;
                                term_n = 0;
                                term_pos = 0;
                                term[0] = 0;
                                ted_menu = 0;
                                ted_saveas = 0;
                                win_on = 1;
                                win_min = 0;
                                win_sus = 0;
                                desk_focus = 0;
                                snap_need = 1;
                                desk_snap_ok = 0;
                                copy_z(status, 72, "ted");
                                dirty = 1;
                            } else if (rr == -2)
                                copy_z(status, 72, "is a directory");
                            else if (rr == -3)
                                copy_z(status, 72, "File is large");
                            else if (rr == -4)
                                copy_z(status, 72, "Not a text file");
                            else
                                copy_z(status, 72, "ted fail");
                        }
                    }
                } else if (mx >= win_x && mx < win_x + win_w && my >= win_y &&
                           my < win_y + 28 &&
                           (comp.hide_btns || mx >= win_x + HD_BTN_X0 + 4 * HD_BTN_GAP)) {
                    drag = 1;
                    dx0 = mx - win_x;
                    dy0 = my - win_y;
                    desk_focus = 0;
                    desk_snap_ok = 0;
                    snap_need = 1;
                    prev_wx = win_x;
                    prev_wy = win_y;
                    prev_ww = win_w;
                    prev_wh = win_h;
                } else if (mx >= win_x + win_w - 10 && mx < win_x + win_w + 4 &&
                           my >= win_y + win_h - 10 && my < win_y + win_h + 4) {
                    resize = 1;
                    desk_focus = 0;
                }
            } else if (win_min && mx >= 8 && mx < 100 && my >= 456 && my < 476) {
                win_min = 0; /* restore from strip */
                desk_focus = 0;
            } else if (!hide && hd_hit_icon(mx, my, n, &ix)) {
                sel = ix;
                idrag = ix;
                idrag_x = HD_OX + (ix % 8) * (HD_IW + HD_GAP);
                idrag_y = HD_OY + (ix / 8) * (HD_IH + HD_GAP);
                prev_ix = idrag_x;
                prev_iy = idrag_y;
                dx0 = mx - idrag_x;
                dy0 = my - idrag_y;
                desk_snap_ok = 0;
                snap_need = 1;
                copy_z(status, 72, names[ix]);
                menu = 0;
                desk_focus = 1;
                dirty = 1; /* one frame to grab desk snap under icons */
            } else {
                menu = 0;
                search_on = 0;
                desk_focus = 1;
                if (win_on && !win_min && mx >= win_x && mx < win_x + win_w && my >= win_y &&
                    my < win_y + win_h)
                    desk_focus = 0;
            }
            } /* end non-compositor click branch */
        }

        /* compositor slider / color-wheel drag */
        if ((mb & 1) && slide_drag >= 0 && slide_drag < HC_N) {
            int track_x = cx0 + 92, track_w = 200;
            int span = hc_max[slide_drag] - hc_min[slide_drag];
            int pos = mx - track_x;
            if (pos < 0) pos = 0;
            if (pos > track_w) pos = track_w;
            if (span > 0) comp.v[slide_drag] = hc_min[slide_drag] + (pos * span) / track_w;
            hd_comp_clamp(&comp);
            os_fb_set_alpha_thresh(comp.v[HC_ALPHA]);
        }
        if ((mb & 1) && wheel_drag && comp_on && comp_tab == 1) {
            int dx = mx - HC_WHEEL_CX, dy = my - HC_WHEEL_CY;
            int hue = hd_atan2_deg(-dy, dx);
            comp.col[col_sel] = hd_hsv(hue, 255, 255);
            apply_desk = 1;
        }
        if ((mb & 1) && wall_zoom_drag && comp_on && comp_tab == 3) {
            int track_x = cx0 + 80, track_w = 260, span = 4000 - 250, pos;
            pos = mx - track_x;
            if (pos < 0) pos = 0;
            if (pos > track_w) pos = track_w;
            comp.wall_zoom = 250 + (pos * span) / track_w;
            os_fb_wall_set_zoom(comp.wall_zoom);
            os_fb_wall_apply();
            apply_desk = 1;
            under_ok = 0;
            desk_snap_ok = 0;
        }
        if (!(mb & 1) && slide_drag >= 0) {
            slide_drag = -1;
            apply_desk = 1;
            under_ok = 0;
        }
        if (!(mb & 1) && wheel_drag) {
            wheel_drag = 0;
            hd_comp_save(comppath, &comp); /* persist color as you pick */
            apply_desk = 1;
            under_ok = 0;
        }
        if (!(mb & 1) && wall_zoom_drag) {
            wall_zoom_drag = 0;
            hd_comp_save(comppath, &comp);
            apply_desk = 1;
            under_ok = 0;
        }

        /* drag move */
        if ((mb & 1) && btn_drag) {
            int nx = mx - bdx, ny = my - bdy;
            if (nx != btn_x || ny != btn_y) btn_moved = 1;
            btn_x = nx;
            btn_y = ny;
            if (btn_x < 0) btn_x = 0;
            if (btn_y < 0) btn_y = 0;
            if (comp.btn_free) {
                if (btn_x + btn_w > sh_w) btn_x = sh_w - btn_w;
                if (btn_y + btn_h > sh_h) btn_y = sh_h - btn_h;
            } else {
                if (btn_x + btn_w > sh_w) btn_x = sh_w - btn_w;
                if (btn_y + btn_h > 60) btn_y = 4;
            }
        }
        if ((mb & 1) && idrag >= 0) {
            idrag_x = mx - dx0;
            idrag_y = my - dy0;
        }
        if (!(mb & 1)) {
            if (btn_drag) {
                hd_save_btn(btnpath, btn_x, btn_y);
                if (!btn_moved && comp.ui_home) {
                    menu = !menu;
                    if (menu) {
                        search_on = 1;
                        menu_row = 0;
                        menu_col = 0;
                        desk_focus = 0;
                    } else {
                        search_on = 0;
                        desk_focus = 1;
                    }
                }
                btn_drag = 0;
                btn_moved = 0;
                dirty = 1;
            }
            if (idrag >= 0) {
                /* drop: if over another icon dir, open/move hint; else restore grid */
                int tx = -1;
                if (hd_hit_icon(mx, my, n, &tx) && tx != idrag && isdir[tx]) {
                    /* drop onto folder → cd into it (drag-drop nav) */
                    int L = 0;
                    while (view[L] && L + 1 < 120) L++;
                    if (L > 0 && view[L - 1] != '/' && L + 1 < 120) view[L++] = '/';
                    i = 0;
                    while (names[tx][i] && L + 1 < 120) view[L++] = names[tx][i++];
                    view[L] = 0;
                    n = hd_names(view, names, isdir, HD_MAX_ICONS);
                    if (n < 0) n = 0;
                    sel = -1;
                    copy_z(status, 72, view);
                } else if (idrag >= 0 && !(pmb & 1)) {
                    /* click without much drag → open */
                }
                /* open on release if barely moved */
                {
                    int ox = HD_OX + (idrag % 8) * (HD_IW + HD_GAP);
                    int oy = HD_OY + (idrag / 8) * (HD_IH + HD_GAP);
                    int moved = (idrag_x - ox);
                    if (moved < 0) moved = -moved;
                    {
                        int my2 = idrag_y - oy;
                        if (my2 < 0) my2 = -my2;
                        if (moved < 8 && my2 < 8) {
                            /* open */
                            int k = 0;
                            const char *a = view;
                            while (*a && k + 1 < 140) path[k++] = *a++;
                            if (k > 0 && path[k - 1] != '/' && k + 1 < 140) path[k++] = '/';
                            a = names[idrag];
                            while (*a && k + 1 < 140) path[k++] = *a++;
                            path[k] = 0;
                            if (isdir[idrag]) {
                                hd_cat(view, 120, path, 0);
                                n = hd_names(view, names, isdir, HD_MAX_ICONS);
                                if (n < 0) n = 0;
                                sel = -1;
                                copy_z(status, 72, view);
                            } else if (hd_ends_tpl(names[idrag])) {
                                /* Leave FB only for .tpl; restore pointer underlay first
                                 * (os_fb_release) and wipe light-path caches on return. */
                                os_fb_release();
                                run_script(path);
                                under_ok = 0;
                                desk_snap_ok = 0;
                                snap_need = 0;
                                comp_light = 0;
                                dirty = 1;
                                {
                                    int t = 0;
                                    mouse_poll();
                                    mouse_fb(&mx, &my, &mb);
                                    while ((mb & 1) && t++ < 400) {
                                        os_wait(2);
                                        mouse_poll();
                                        mouse_fb(&mx, &my, &mb);
                                    }
                                    pmb = mb;
                                }
                            } else if (hd_ends_png(names[idrag])) {
                                os_fb_release();
                                house_png(path);
                                under_ok = 0;
                                desk_snap_ok = 0;
                                dirty = 1;
                            } else {
                                /* Text / other files open in-desk ted (shell-looking editor). */
                                int rr = ted_load_buf(path);
                                if (rr == -2)
                                    copy_z(status, 72, "is a directory");
                                else if (rr == -3)
                                    copy_z(status, 72, "File is large");
                                else if (rr == -4)
                                    copy_z(status, 72, "Not a text file");
                                else if (rr)
                                    copy_z(status, 72, "ted fail");
                                else {
                                    ted_on = 1;
                                    cab_on = 0;
                                    if (term_on) sh_shell_closed();
                                    term_on = 0;
                                    term_n = 0;
                                    term_pos = 0;
                                    term[0] = 0;
                                    ted_menu = 0;
                                    ted_saveas = 0;
                                    win_on = 1;
                                    win_min = 0;
                                    win_sus = 0;
                                    desk_focus = 0;
                                    snap_need = 1;
                                    desk_snap_ok = 0;
                                    if (win_w < 420) {
                                        win_w = 480;
                                        win_h = 320;
                                    }
                                    copy_z(status, 72, "ted");
                                    dirty = 1;
                                }
                            }
                        }
                    }
                }
                idrag = -1;
            }
            if (drag) {
                desk_snap_ok = 0;
                snap_need = 0;
                apply_desk = 1; /* one full desk apply after smooth window drag */
            }
            drag = 0;
            resize = 0;
        }
        if (drag) {
            win_x = mx - dx0;
            win_y = my - dy0;
            if (win_x < 0) win_x = 0;
            if (win_y < 20) win_y = 20;
            if (win_x + win_w > sh_w) win_x = sh_w - win_w;
            if (win_y + win_h > sh_h) win_y = sh_h - win_h;
        }
        if (resize) {
            win_w = mx - win_x;
            win_h = my - win_y;
            if (win_w < 120) win_w = 120;
            if (win_h < 80) win_h = 80;
        }

        if (!search_on && edit_row < 0) {
            /* Ctrl+arrows move the pointer (fine control). */
            if (ctrl_on) {
                if (key == K_LEFT) mouse_nudge(-nudge, 0);
                if (key == K_RIGHT) mouse_nudge(nudge, 0);
                if (key == K_UP) mouse_nudge(0, -nudge);
                if (key == K_DN) mouse_nudge(0, nudge);
            } else if (desk_focus && !menu && !(win_on && !win_min) && n > 0 &&
                       (key == K_LEFT || key == K_RIGHT || key == K_UP || key == K_DN)) {
                /* Arrow keys move through the HomeDesk file manager icons. */
                int cols = 8, moved_sel = 0;
                if (sel < 0 || sel >= n) sel = 0;
                if (key == K_LEFT && sel > 0) {
                    sel--;
                    moved_sel = 1;
                } else if (key == K_RIGHT && sel + 1 < n) {
                    sel++;
                    moved_sel = 1;
                } else if (key == K_UP && sel >= cols) {
                    sel -= cols;
                    moved_sel = 1;
                } else if (key == K_DN && sel + cols < n) {
                    sel += cols;
                    moved_sel = 1;
                } else if (key == K_LEFT || key == K_RIGHT || key == K_UP || key == K_DN) {
                    /* At edge: still snap pointer to current selection. */
                    moved_sel = 1;
                }
                if (moved_sel && sel >= 0 && sel < n) {
                    int ix = HD_OX + (sel % cols) * (HD_IW + HD_GAP) + HD_IW / 2;
                    int iy = HD_OY + (sel / cols) * (HD_IH + HD_GAP) + HD_IH / 2;
                    mouse_set_fb(ix, iy);
                    copy_z(status, 72, names[sel]);
                    dirty = 1;
                }
            }
            /* Enter activates under the pointer, like Enter everywhere. */
            if (key == '\r' || key == '\n') {
                mb |= 1;
                pmb = 0;
                continue;
            }
            /* + / - mouse speed only (Compositor → Cursor is circle size). */
            if (desk_focus && !menu && (key == '+' || key == '=' || key == '-')) {
                int sp = mouse_get_speed();
                if (key == '-') sp -= 150;
                else sp += 150;
                if (sp < 200) sp = 200;
                if (sp > 8000) sp = 8000;
                mouse_set_speed(sp);
                {
                    char b[40];
                    int k = 0;
                    puts_c(b, &k, 40, "mouse speed ");
                    puti(b, &k, 40, sp);
                    puts_c(b, &k, 40, "/1000");
                    b[k] = 0;
                    copy_z(status, 72, b);
                }
            }
        }
        pmb = mb;
        } /* while running */
    } /* dirty/cursor scope */

    hd_comp_save(comppath, &comp);
    if (hd_pxpersist && os_fb_store_mode()) os_fb_px_save_all();
    sh_shell_closed();
    hd_open = 0;
    os_fb_release();
    eko("homedesk exit");
}

static void cmd_fb(const char *rest) {
    char w[32];
    const char *s;
    char *line;
    int x, y, x2, y2, bw, bh;
    u32 col;
    line = take_expand(&fb_line, &fb_cap, rest ? rest : "");
    if (!line) return;
    s = line;
    if (!next_word(&s, w, 32)) {
        eko("fb mode|objects|monolith|px|file|net|eko …");
        return;
    }
    if (streq(w, "subpx") || streq(w, "subpixel")) {
        char name[32];
        if (!next_word(&s, w, 32)) {
            os_fb_subpx_name(name, 32);
            prints("fb subpx ");
            eko(name);
            return;
        }
        if (streq(w, "alpha")) {
            int a = 1000;
            if (next_word(&s, w, 32)) a = eval_val(w);
            os_fb_subpx_alpha(a);
            eko("fb subpx alpha");
            return;
        }
        if (os_fb_subpx_set(w)) {
            last_ok = 0;
            eko("fb subpx rgb|bgr|rgbw|pentile|vstripe|bayer|delta|alpha|quad|single|off");
            return;
        }
        eko("fb subpx");
        return;
    }
    if (streq(w, "pixsub") || streq(w, "dot")) {
        int xm, ym, op = 1000;
        if (!fb_num(&s, &xm) || !fb_num(&s, &ym)) {
            last_ok = 0;
            eko("fb pixsub x_milli y_milli [color] [op]");
            return;
        }
        col = fb_ink;
        if (next_word(&s, w, 32)) {
            if (!parse_color(w, &col)) {
                /* might be op only */
                op = eval_val(w);
            } else if (next_word(&s, w, 32))
                op = eval_val(w);
        }
        os_fb_pixel_sub(xm, ym, col, op);
        eko("fb pixsub");
        return;
    }
    if (streq(w, "monolith")) {
        os_fb_store_set(0);
        eko("fb monolith");
        return;
    }
    if (streq(w, "objects") || streq(w, "object") || streq(w, "pxmode")) {
        os_fb_store_set(1);
        eko("fb objects");
        return;
    }
    if (streq(w, "store") || streq(w, "pxinfo")) {
        char b[80];
        int n = 0;
        puts_c(b, &n, 80, os_fb_store_mode() ? "objects " : "monolith ");
        puti(b, &n, 80, os_fb_px_count());
        puts_c(b, &n, 80, " live");
        b[n] = 0;
        eko(b);
        {
            char d[48];
            os_fb_px_dir_get(d, 48);
            prints("ifs ");
            eko(d);
        }
        return;
    }
    if (streq(w, "px") || streq(w, "obj")) {
        /* fb px x y [color|get|name N|tag T|lock|unlock|addr|file|load] */
        char a[40];
        if (!fb_num(&s, &x) || !fb_num(&s, &y)) {
            last_ok = 0;
            eko("fb px x y [color|get|name|tag|lock|file|addr]");
            return;
        }
        if (!next_word(&s, w, 32)) {
            os_fb_px_addr(x, y, a, 40);
            eko(a);
            return;
        }
        if (streq(w, "get")) {
            u32 c = 0;
            os_fb_px_get(x, y, &c);
            eko_hex6(c);
            return;
        }
        if (streq(w, "addr")) {
            os_fb_px_addr(x, y, a, 40);
            eko(a);
            return;
        }
        if (streq(w, "name")) {
            if (!next_word(&s, w, 32)) {
                last_ok = 0;
                eko("fb px x y name NAME");
                return;
            }
            if (os_fb_px_name(x, y, w)) last_ok = 0;
            else eko("fb named");
            return;
        }
        if (streq(w, "tag")) {
            if (!next_word(&s, w, 32)) {
                last_ok = 0;
                eko("fb px x y tag TAG");
                return;
            }
            if (os_fb_px_tag(x, y, w)) last_ok = 0;
            else eko("fb tagged");
            return;
        }
        if (streq(w, "lock")) {
            os_fb_px_lock(x, y, 1);
            eko("fb lock");
            return;
        }
        if (streq(w, "unlock")) {
            os_fb_px_lock(x, y, 0);
            eko("fb unlock");
            return;
        }
        if (streq(w, "file") || streq(w, "save")) {
            if (os_fb_px_to_ifs(x, y)) {
                last_ok = 0;
                eko("fb file fail");
            } else
                eko("fb file");
            return;
        }
        if (streq(w, "load")) {
            if (os_fb_px_from_ifs(x, y)) {
                last_ok = 0;
                eko("fb load fail");
            } else
                eko("fb load");
            return;
        }
        if (parse_color(w, &col)) {
            os_fb_store_set(1);
            os_fb_px_set(x, y, col);
            eko("fb px");
            return;
        }
        last_ok = 0;
        eko("fb px x y …");
        return;
    }
    if (streq(w, "file") || streq(w, "ifs")) {
        /* fb file x y  — write IFS pixel file;  fb file dir NAME */
        if (next_word(&s, w, 32) && (streq(w, "dir") || streq(w, "folder"))) {
            if (!next_word(&s, w, 32)) {
                last_ok = 0;
                eko("fb file dir PATH");
                return;
            }
            if (os_fb_px_dir_set(w)) last_ok = 0;
            else eko("fb dir");
            return;
        }
        /* re-parse: first word was consumed if not dir — handle x y */
        {
            const char *t = s;
            /* if w looks like a number, it's x */
            if (w[0] >= '0' && w[0] <= '9') {
                x = eval_val(w);
                if (!fb_num(&t, &y)) {
                    last_ok = 0;
                    eko("fb file x y");
                    return;
                }
                s = t;
                os_fb_store_set(1);
                if (os_fb_px_to_ifs(x, y)) {
                    last_ok = 0;
                    eko("fb file fail");
                } else
                    eko("fb file");
                return;
            }
        }
        if (!fb_num(&s, &x) || !fb_num(&s, &y)) {
            last_ok = 0;
            eko("fb file x y | fb file dir PATH");
            return;
        }
        os_fb_store_set(1);
        if (os_fb_px_to_ifs(x, y)) {
            last_ok = 0;
            eko("fb file fail");
        } else
            eko("fb file");
        return;
    }
    if (streq(w, "saveall") || streq(w, "persist")) {
        int n;
        os_fb_store_set(1);
        n = os_fb_px_save_all();
        {
            char b[32];
            int k = 0;
            puti(b, &k, 32, n);
            b[k] = 0;
            prints("fb saved ");
            eko(b);
        }
        return;
    }
    if (streq(w, "clearobj") || streq(w, "pxclear")) {
        os_fb_px_clear_objects();
        eko("fb objects cleared");
        return;
    }
    if (streq(w, "clone")) {
        int dx, dy;
        if (!fb_num(&s, &x) || !fb_num(&s, &y) || !fb_num(&s, &dx) || !fb_num(&s, &dy)) {
            last_ok = 0;
            eko("fb clone x y dx dy");
            return;
        }
        if (os_fb_px_clone(x, y, dx, dy)) last_ok = 0;
        else eko("fb clone");
        return;
    }
    if (streq(w, "link")) {
        int x2, y2;
        if (!fb_num(&s, &x) || !fb_num(&s, &y) || !fb_num(&s, &x2) || !fb_num(&s, &y2)) {
            last_ok = 0;
            eko("fb link x y x2 y2");
            return;
        }
        if (os_fb_px_link(x, y, x2, y2)) last_ok = 0;
        else eko("fb link");
        return;
    }
    if (streq(w, "scatter")) {
        int n = 64;
        u32 seed = 1;
        col = fb_ink;
        if (next_word(&s, w, 32)) n = eval_val(w);
        if (next_word(&s, w, 32) && !parse_color(w, &col)) seed = (u32)eval_val(w);
        if (next_word(&s, w, 32)) seed = (u32)eval_val(w);
        os_fb_store_set(1);
        os_fb_px_scatter(n, col, seed);
        eko("fb scatter");
        return;
    }
    if (streq(w, "mirror")) {
        os_fb_px_mirror();
        eko("fb mirror");
        return;
    }
    if (streq(w, "byname") || streq(w, "find")) {
        int ox = 0, oy = 0;
        u32 c = 0;
        char a[40];
        if (!next_word(&s, w, 32)) {
            last_ok = 0;
            eko("fb byname NAME");
            return;
        }
        if (os_fb_px_by_name(w, &ox, &oy, &c) < 0) {
            last_ok = 0;
            eko("fb name miss");
            return;
        }
        os_fb_px_addr(ox, oy, a, 40);
        eko(a);
        eko_hex6(c);
        return;
    }
    if (streq(w, "net")) {
        if (!next_word(&s, w, 32)) {
            eko("fb net listen|peer|send|recv|pull");
            return;
        }
        if (streq(w, "listen") || streq(w, "on")) {
            os_fb_px_listen(1);
            eko("fb net listen");
            return;
        }
        if (streq(w, "off")) {
            os_fb_px_listen(0);
            eko("fb net off");
            return;
        }
        if (streq(w, "peer")) {
            if (!next_word(&s, w, 32)) {
                last_ok = 0;
                eko("fb net peer IP|bcast");
                return;
            }
            if (streq(w, "bcast") || streq(w, "broadcast") || streq(w, "0"))
                os_fb_px_peer(0);
            else {
                /* reuse house parse via send with empty — set peer by sending 0,0? */
                /* peer stored only via os_fb_px_peer — parse in kernel simply */
                u32 a = 0, b = 0, c = 0, d = 0, *p = &a;
                int dots = 0;
                const char *t = w;
                while (*t) {
                    if (*t >= '0' && *t <= '9') {
                        *p = *p * 10u + (u32)(*t - '0');
                        if (*p > 255) {
                            last_ok = 0;
                            return;
                        }
                    } else if (*t == '.') {
                        dots++;
                        if (dots == 1) p = &b;
                        else if (dots == 2) p = &c;
                        else if (dots == 3) p = &d;
                        else {
                            last_ok = 0;
                            return;
                        }
                    } else
                        break;
                    t++;
                }
                if (dots != 3) {
                    last_ok = 0;
                    eko("fb net peer IP");
                    return;
                }
                os_fb_px_peer((a << 24) | (b << 16) | (c << 8) | d);
            }
            eko("fb net peer");
            return;
        }
        if (streq(w, "send") || streq(w, "push")) {
            char ip[32];
            ip[0] = 0;
            if (!fb_num(&s, &x) || !fb_num(&s, &y)) {
                last_ok = 0;
                eko("fb net send x y [IP]");
                return;
            }
            if (next_word(&s, w, 32)) {
                int k = 0;
                while (w[k] && k < 31) {
                    ip[k] = w[k];
                    k++;
                }
                ip[k] = 0;
            }
            if (os_fb_px_net_send(x, y, ip[0] ? ip : 0)) {
                last_ok = 0;
                eko("fb net send fail");
            } else
                eko("fb net send");
            return;
        }
        if (streq(w, "recv") || streq(w, "pull")) {
            int n = 0, g;
            os_fb_px_listen(1);
            while (n < 32 && (g = os_fb_px_net_recv())) n += g;
            {
                char b[16];
                int k = 0;
                puti(b, &k, 16, n);
                b[k] = 0;
                prints("fb net got ");
                eko(b);
            }
            return;
        }
        last_ok = 0;
        eko("fb net listen|peer|send|recv");
        return;
    }
    if (streq(w, "mode") || streq(w, "res") || streq(w, "resolution")) {
        int pw, ph, vw, vh;
        if (!fb_num(&s, &pw) || !fb_num(&s, &ph)) {
            last_ok = 0;
            eko("fb mode W H [virtual VW VH]");
            return;
        }
        vw = pw;
        vh = ph;
        if (next_word(&s, w, 32)) {
            if (streq(w, "virtual") || streq(w, "virt") || streq(w, "canvas") ||
                streq(w, "scale")) {
                if (!fb_num(&s, &vw) || !fb_num(&s, &vh)) {
                    last_ok = 0;
                    eko("fb mode W H virtual VW VH");
                    return;
                }
            } else {
                /* fb mode W H VW VH */
                vw = eval_val(w);
                if (!fb_num(&s, &vh)) {
                    last_ok = 0;
                    eko("fb mode W H [VW VH]");
                    return;
                }
            }
        }
        if (os_fb_mode_ex(pw, ph, vw, vh)) {
            last_ok = 0;
            eko("fb mode bad (30x30 .. 7680x4320)");
            return;
        }
        eko("fb mode");
        return;
    }
    if (streq(w, "info") || streq(w, "size") || streq(w, "dims")) {
        int vw, vh, pw, ph;
        char b[64];
        int n = 0;
        os_fb_get_size(&vw, &vh, &pw, &ph);
        puti(b, &n, 64, pw);
        puts_c(b, &n, 64, "x");
        puti(b, &n, 64, ph);
        puts_c(b, &n, 64, " phys  ");
        puti(b, &n, 64, vw);
        puts_c(b, &n, 64, "x");
        puti(b, &n, 64, vh);
        puts_c(b, &n, 64, " virt");
        b[n] = 0;
        eko(b);
        if (os_fb_jit_active()) {
            char j[40];
            os_fb_jit_info(j, 40);
            prints("jit ");
            eko(j);
        } else
            eko("jit off");
        return;
    }
    if (streq(w, "compile") || streq(w, "jit")) {
        if (os_fb_jit_compile()) {
            last_ok = 0;
            eko("fb compile failed");
            return;
        }
        {
            char j[40];
            os_fb_jit_info(j, 40);
            prints("fb compiled ");
            eko(j);
        }
        return;
    }
    if (streq(w, "jitoff") || streq(w, "uncache")) {
        os_fb_jit_clear();
        eko("fb jit off");
        return;
    }
    if (streq(w, "show")) {
        if (os_fb_show()) last_ok = 0;
        return;
    }
    if (streq(w, "present")) {
        if (os_fb_present()) last_ok = 0;
        else eko("fb present");
        return;
    }
    if (streq(w, "pump")) {
        unsigned ms = 16;
        int k;
        char b[16];
        if (next_word(&s, w, 32)) ms = (unsigned)atoi_s(w);
        k = os_fb_pump(ms);
        if (k < 0) {
            last_ok = 0;
            return;
        }
        itoa_s(k, b);
        set_text("fbkey", b);
        eko(b);
        return;
    }
    if (streq(w, "release") || streq(w, "off")) {
        os_fb_release();
        eko("fb off");
        return;
    }
    if (streq(w, "on")) {
        eko("fb present");
        return;
    }
    if (streq(w, "clear")) {
        col = 0;
        if (next_word(&s, w, 32) && !parse_color(w, &col)) {
            last_ok = 0;
            eko("fb color");
            return;
        }
        os_fb_clear(col);
        eko("fb clear");
        return;
    }
    if (streq(w, "ink")) {
        if (!next_word(&s, w, 32) || !parse_color(w, &fb_ink)) {
            last_ok = 0;
            eko("fb color");
            return;
        }
        eko("fb ink");
        return;
    }
    if (streq(w, "pixel")) {
        if (!fb_num(&s, &x) || !fb_num(&s, &y)) {
            last_ok = 0;
            eko("fb pixel x y color");
            return;
        }
        col = fb_ink;
        if (next_word(&s, w, 32) && !parse_color(w, &col)) {
            last_ok = 0;
            eko("fb color");
            return;
        }
        os_fb_pixel(x, y, col);
        eko("fb pixel");
        return;
    }
    if (streq(w, "line")) {
        if (!fb_num(&s, &x) || !fb_num(&s, &y) || !fb_num(&s, &x2) || !fb_num(&s, &y2)) {
            last_ok = 0;
            eko("fb line x y x2 y2 color");
            return;
        }
        col = fb_ink;
        if (next_word(&s, w, 32) && !parse_color(w, &col)) {
            last_ok = 0;
            eko("fb color");
            return;
        }
        os_fb_line(x, y, x2, y2, col);
        eko("fb line");
        return;
    }
    if (streq(w, "box")) {
        if (!fb_num(&s, &x) || !fb_num(&s, &y) || !fb_num(&s, &bw) || !fb_num(&s, &bh)) {
            last_ok = 0;
            eko("fb box x y w h color");
            return;
        }
        col = fb_ink;
        if (next_word(&s, w, 32) && !parse_color(w, &col)) {
            last_ok = 0;
            eko("fb color");
            return;
        }
        os_fb_box(x, y, bw, bh, col);
        eko("fb box");
        return;
    }
    if (streq(w, "round") || streq(w, "roundbox") || streq(w, "rbox")) {
        int rad = 8;
        if (!fb_num(&s, &x) || !fb_num(&s, &y) || !fb_num(&s, &bw) || !fb_num(&s, &bh)) {
            last_ok = 0;
            eko("fb round x y w h [rad] [color]");
            return;
        }
        col = fb_ink;
        if (next_word(&s, w, 32)) {
            if (parse_color(w, &col)) {
                /* color only — keep default rad */
            } else {
                rad = eval_val(w);
                if (next_word(&s, w, 32) && !parse_color(w, &col)) {
                    last_ok = 0;
                    eko("fb color");
                    return;
                }
            }
        }
        os_fb_roundbox(x, y, bw, bh, rad, col);
        eko("fb round");
        return;
    }
    if (streq(w, "peek")) {
        int c;
        if (!fb_num(&s, &x) || !fb_num(&s, &y)) {
            last_ok = 0;
            eko("fb peek x y");
            return;
        }
        c = os_fb_get(x, y);
        if (c < 0) {
            last_ok = 0;
            eko("fb peek");
            return;
        }
        eko_hex6((u32)c);
        return;
    }
    last_ok = 0;
    eko("fb mode compile info pixel line box round show");
}
static void paint_row(int y, const char *s, int attr) {
    int x;
    for (x = 0; x < COLS; x++) vga_cell(x, y, ' ', (u8)attr);
    if (!s) return;
    for (x = 0; s[x] && x < COLS; x++) vga_cell(x, y, s[x], (u8)attr);
}
static const char *os_word(int k) {
    if (k == 4) return "windows";
    if (k == 5) return "linux";
    if (k == 6) return "bsd";
    if (k == 7) return "other";
    return 0;
}
static void install_row(char *row, int i, int knd) {
    int n = 0;
    const char *w = os_word(knd);
    if (i >= 10) {
        row[n++] = (char)('0' + i / 10);
        row[n++] = (char)('0' + i % 10);
    } else row[n++] = (char)('0' + i);
    row[n++] = ' ';
    row[n] = 0;
    if (w) {
        app_s(row, &n, 70, w);
        app_s(row, &n, 70, "  delete ");
        app_s(row, &n, 70, w);
        app_s(row, &n, 70, "  keep");
    } else if (knd == 0) app_s(row, &n, 70, "disc  keep");
    else if (knd == 1) app_s(row, &n, 70, "infinit boot  install");
    else if (knd == 2) app_s(row, &n, 70, "infinit files  keep");
    else if (knd == 3) app_s(row, &n, 70, "empty  install");
    else app_s(row, &n, 70, "other  delete other  keep");
}
static void install_look(void) {
    int n, sel = 0, arm = 0, prev = 0;
    char row[80], hint[80];
    n = ifs_nvol();
    if (n < 1) {
        eko("sata: none");
        return;
    }
    for (;;) {
        int i, x, y, b, c, k, hn;
        const char *w;
        mouse_cell(&x, &y, &b);
        vga_fill((void *)0xb8000, (unsigned short)((0x0f << 8) | ' '), (u64)25 * COLS);
        paint_row(0, "install   name deletes it   keep leaves it   esc leaves", 0x1f);
        for (i = 0; i < n && i < 18; i++) {
            int a = (i == sel) ? 0x70 : 0x0f;
            install_row(row, i, ifs_kind(i));
            paint_row(2 + i, row, a);
        }
        w = os_word(ifs_kind(sel));
        hn = 0;
        hint[0] = 0;
        if (arm && w) {
            app_s(hint, &hn, 70, "click ");
            app_s(hint, &hn, 70, w);
            app_s(hint, &hn, 70, " to delete it");
        } else if (w) {
            app_s(hint, &hn, 70, w);
            app_s(hint, &hn, 70, "  delete ");
            app_s(hint, &hn, 70, w);
            app_s(hint, &hn, 70, "  or keep");
        } else app_s(hint, &hn, 70, "keep");
        paint_row(21, hint, 0x0f);
        paint_row(22, "install", (y == 22) ? 0x70 : 0x1f);
        paint_row(23, "delete", (y == 23) ? 0x70 : 0x0c);
        hwcursor(x, y);
        c = os_wait(40);
        if (c == 27 || c == 'q' || c == 26) break;
        if (c == K_UP && sel > 0) sel--;
        if (c == K_DN && sel + 1 < n) sel++;
        if (c == '\n' || c == '\r') {
            if (ifs_install(sel, 0)) last_ok = 0;
            break;
        }
        if (b && !prev) {
            if (y >= 2 && y < 2 + n && y < 20) {
                sel = y - 2;
                k = ifs_kind(sel);
                if (arm && k >= 4) {
                    if (ifs_install(sel, k)) last_ok = 0;
                    break;
                }
                arm = 0;
            } else if (y == 22) {
                if (ifs_install(sel, 0)) last_ok = 0;
                break;
            } else if (y == 23) arm = 1;
        }
        prev = b ? 1 : 0;
    }
    view_draw();
}
static int word_at(const char **s, char *w, int n) { return next_word(s, w, n); }
static void cmd_install(const char *rest) {
    char a[16], b[16], c[16], d[16];
    const char *s = rest ? rest : "";
    int drive = -1, wipe = 0;
    if (!word_at(&s, a, 16)) {
        install_rec = 1;
        ifs_part();
        eko("any command runs");
        eko("end leaves");
        return;
    }
    if (streq(a, "keep")) {
        int knd;
        const char *w;
        if (!word_at(&s, b, 16)) {
            eko("keep leaves it");
            return;
        }
        if (!isnum(b)) {
            last_ok = 0;
            eko("keep N");
            return;
        }
        knd = ifs_kind(atoi_s(b));
        if (knd < 0) {
            last_ok = 0;
            eko("keep N");
            return;
        }
        w = os_word(knd);
        prints("keep ");
        if (w) eko(w);
        else if (knd == 0) eko("disc");
        else if (knd == 1) eko("infinit boot");
        else if (knd == 2) eko("infinit files");
        else eko("empty");
        return;
    }
    if (streq(a, "look")) {
        install_look();
        return;
    }
    if (streq(a, "files") || streq(a, "scan")) {
        ifs_format_files(1);
        if (ifs_format_cur()) last_ok = 0;
        else eko("formatted");
        return;
    }
    if (streq(a, "sector") || streq(a, "sectors")) {
        ifs_format_files(0);
        if (ifs_format_cur()) last_ok = 0;
        else eko("formatted");
        return;
    }
    if (streq(a, "drive")) {
        if (!word_at(&s, b, 16) || !isnum(b)) {
            last_ok = 0;
            eko("install drive N");
            return;
        }
        drive = atoi_s(b);
    } else if (streq(a, "delete")) {
        if (!word_at(&s, b, 16) || !word_at(&s, c, 16) || !word_at(&s, d, 16)) {
            last_ok = 0;
            eko(install_rec ? "delete windows drive N" : "install delete windows drive N");
            return;
        }
        if (streq(b, "windows")) wipe = 4;
        else if (streq(b, "linux")) wipe = 5;
        else if (streq(b, "bsd")) wipe = 6;
        else if (streq(b, "other")) wipe = 7;
        else {
            last_ok = 0;
            eko(install_rec ? "delete windows drive N" : "install delete windows drive N");
            return;
        }
        if (!streq(c, "drive") || !isnum(d)) {
            last_ok = 0;
            eko(install_rec ? "delete windows drive N" : "install delete windows drive N");
            return;
        }
        drive = atoi_s(d);
    } else {
        last_ok = 0;
        eko("install drive N");
        return;
    }
    if (ifs_install(drive, wipe)) last_ok = 0;
}
static int looks_host(const char *s) {
    int i, n = 0, dot = 0;
    if (!s) return 0;
    while (s[n]) n++;
    if (n < 5) return 0;
    for (i = 0; i < n; i++)
        if (s[i] == '.') dot = 1;
    if (!dot) return 0;
    if (n >= 4 && s[n - 4] == '.' && s[n - 3] == 't' && s[n - 2] == 'p' && s[n - 1] == 'l')
        return 0;
    if (s[0] == 'w' && s[1] == 'w' && s[2] == 'w' && s[3] == '.') return 1;
    if (s[0] == 'h' && s[1] == 't' && s[2] == 't' && s[3] == 'p') return 1;
    if (n >= 4 && s[n - 4] == '.' && s[n - 3] == 'c' && s[n - 2] == 'o' && s[n - 1] == 'm')
        return 1;
    if (n >= 4 && s[n - 4] == '.' && s[n - 3] == 'o' && s[n - 2] == 'r' && s[n - 1] == 'g')
        return 1;
    if (n >= 4 && s[n - 4] == '.' && s[n - 3] == 'n' && s[n - 2] == 'e' && s[n - 1] == 't')
        return 1;
    return 0;
}
static int run_one(const char *s) {
    char cmd_buf[64];
    const char *cmd, *rest;
    int i = 0, id, n, nlen;
    const char *gate;
    const char *orig = s;
    skipsp(&s);
    if (!*s || *s == '#') return 0;
    /* Auto tasm at the prompt / in defs — no tasm> mode switch */
    if (is_tasm_line(s)) {
        tasm_run(s);
        return 0;
    }
    nlen = 0;
    while (s[nlen] && s[nlen] != ' ') nlen++;
    if (nlen < 63) {
        for (i = 0; i < nlen; i++) cmd_buf[i] = s[i];
        cmd_buf[nlen] = 0;
        cmd = cmd_buf;
    } else {
        cmd = tpl_strndup_p(tpl_pool, s, nlen);
        if (!cmd) {
            last_ok = 0;
            eko("memory full");
            return 0;
        }
    }
    rest = s + nlen;
    while (*rest == ' ') rest++;
    /* Bare command: inject stored default args from `defaults cmd`. */
    if (!rest[0]) {
        const char *da = defaults_args_for(cmd);
        if (da && da[0]) rest = da;
    }
    last_ok = 1;
    gate = cmd;
    if (cmd[0] == '.' && cmd[1] == '/') gate = "run";
    if (tmpl_run && !tmpl_ok(gate)) {
        last_ok = 0;
        prints("template blocks ");
        eko(cmd);
        return 0;
    }
    if (cmd[0] == '.' && cmd[1] == '/') {
        if (!cmd[2]) {
            last_ok = 0;
            eko("use ./ or run");
            return 0;
        }
        if (run_script(cmd + 2)) last_ok = 0;
        return 0;
    }
    (void)orig;
    {
        int skip_jit = 0;
        if ((streq(cmd, "eko") || streq(cmd, "echo") || streq(cmd, "say")) && rest) {
            const char *t = rest;
            skipsp(&t);
            if (startswith(t, "net") || startswith(t, "netrecv") || startswith(t, "netpull"))
                skip_jit = 1;
        }
        if (!skip_jit) {
            int j = tpl_try_jit(cmd, rest);
            if (j > 0) return 0;
            if (j < 0) return -2;
        }
    }
    if (streq(cmd, "eko") || streq(cmd, "echo") || streq(cmd, "say")) {
        const char *t = rest;
        char name[32], msg[180], ip[32];
        int k, id2;
        skipsp(&t);
        if (startswith(t, "netrecv") || startswith(t, "netpull")) {
            char got[160];
            if (os_fb_eko_net_recv(got, 160)) eko(got);
            else eko("eko net empty");
            return 0;
        }
        /* eko net [IP] message…  — UDP text to another Infinit machine (port 7425) */
        if (startswith(t, "net ") || streq(t, "net")) {
            const char *p;
            int mi = 0;
            if (startswith(t, "net ")) t += 4;
            else t += 3;
            skipsp(&t);
            ip[0] = 0;
            p = t;
            {
                int dots = 0, ok = 1, i = 0;
                while (p[i] && p[i] != ' ') {
                    if (p[i] == '.') dots++;
                    else if (p[i] < '0' || p[i] > '9') {
                        ok = 0;
                        break;
                    }
                    i++;
                }
                if (ok && dots == 3 && i > 0 && i < 31) {
                    int j;
                    for (j = 0; j < i; j++) ip[j] = p[j];
                    ip[i] = 0;
                    t = p + i;
                    skipsp(&t);
                }
            }
            while (*t && mi + 1 < 180) msg[mi++] = *t++;
            msg[mi] = 0;
            if (msg[0]) eko(msg);
            else eko("eko net [IP] text");
            if (msg[0] && os_fb_eko_net(msg, ip[0] ? ip : 0)) {
                last_ok = 0;
                eko("eko net fail");
            }
            return 0;
        }
        while (*t) {
            if (*t == '$') {
                const char *ns;
                int nl = 0;
                t++;
                ns = t;
                while ((*t >= 'A' && *t <= 'Z') || (*t >= 'a' && *t <= 'z') ||
                       (*t >= '0' && *t <= '9') || *t == '_') {
                    t++;
                    nl++;
                }
                id2 = vfind_span(ns, nl);
                if (id2 >= 0 && vtext[id2]) prints(vtext[id2]);
            } else putc(*t++);
        }
        putc('\n');
        return 0;
    }
    if (streq(cmd, "rem")) return 0;
    if (streq(cmd, "logout")) {
        /* A separate HomeDesk shell ends only itself. */
        if (sh_proc_sep) {
            eko("shell process ended");
            sh_sep_exit = 1;
            return 0;
        }
        /* Any signed-in user may return to the login screen. */
        if (sh_cap) {
            sh_leave_desk = 1;
            sh_cap = 0;
            log_quiet = 0;
            os_fb_release();
        }
        user_name[0] = 0;
        if (!login()) {
            for (;;) __asm__ volatile ("hlt");
        }
        return 0;
    }
    if (streq(cmd, "halt") || streq(cmd, "quit") || streq(cmd, "bye")) {
        if (need_cap("halt")) return 0;
        if (sh_proc_sep) {
            eko("shell process ended");
            sh_sep_exit = 1;
            return 0;
        }
        halted = 1;
        return 0;
    }
    if (streq(cmd, "help")) {
        if (rest[0]) {
            if (streq(rest, "clear")) eko("clear  wipe the work area");
            else if (streq(rest, "reset")) eko("reset  drop vars, lists, and defs");
            else if (streq(rest, "math")) eko("math  + - * / % ** ^    ^ is xor");
            else if (streq(rest, "fmath"))
                eko("fmath EXPR|status|pool|digits|div|runtime|build  any-size; Ctrl+Z cancel");
            else if (streq(rest, "defaults") || streq(rest, "default") || streq(rest, "preset") ||
                     streq(rest, "presets"))
                eko("defaults save|use|boot|machine|reset|once|cmd   persistent presets");
            else if (streq(rest, "speed") || streq(rest, "bench"))
                eko("speed [digits N] [times N] [unit s|ms|us|ns] [avg|total] command");
            else if (streq(rest, "param") || streq(rest, "pmem"))
                eko("param on|off|build|runtime|clear|toggle   param status");
            else if (streq(rest, "def") || streq(rest, "edit"))
                eko("def name … end   mixed tpl+tasm   $1..$9 $name   run scripts/name");
            else if (streq(rest, "run") || streq(rest, "scripts"))
                eko("run name   searches name .tpl .tasm scripts/  mixed tpl+tasm");
            else if (streq(rest, "list")) eko("list name    lines    end");
            else if (streq(rest, "tasm") || streq(rest, "direct")) eko("tasm or direct    end runs    home cancels");
            else if (streq(rest, "tasmops"))
                eko("time set DATE TIME   cmos_w reg,val   beep   sound on|off");
            else if (streq(rest, "keys")) eko("keys    keys reset");
            else if (streq(rest, "theme") || streq(rest, "scheme") || streq(rest, "mood") ||
                     streq(rest, "feel") || streq(rest, "palette") || streq(rest, "ink") ||
                     streq(rest, "color") || streq(rest, "paper"))
                eko("theme/mood dopamine|focus|serotonin|…  theme save  infinit=white/black");
            else if (streq(rest, "blink") || streq(rest, "hz") || streq(rest, "monitor"))
                eko("monitor flicker Hz [persist]   temp unless persist/keep/sticky");
            else if (streq(rest, "calc"))
                eko("calc EXPR   decimals  ^Z cancel  Esc hard-kill   calc int …");
            else if (streq(rest, "saver") || streq(rest, "screensaver") || streq(rest, "ss"))
                eko("screensaver cube|pyramid|ball|dvd|list|use NAME|now|…");
            else if (streq(rest, "kill") || streq(rest, "stop"))
                eko("kill|stop|abort   or Ctrl+Z / Esc in a running calc/loop");
            else if (streq(rest, "permit") || streq(rest, "caps") || streq(rest, "permission"))
                eko("permit who|grant USER ACTION|revoke|inherit USER on|off");
            else if (streq(rest, "gov") || streq(rest, "democracy") || streq(rest, "vote"))
                eko("gov on|off  voter add|del|list  propose  vote ID yes|no  tally");
            else eko("unknown");
            return 0;
        }
        eko("tpl 0.0003");
        eko("set eko echo math fmath if when unless");
        eko("fmath any-size decimal  pool digits div runtime|build");
        eko("defaults|preset  save use boot machine once cmd");
        eko("calc   monitor flicker   screensaver   screen default");
        eko("display / screen dump   (VGA text for InfinitLink)");
        eko("speed bench   time run command");
        eko("param on|off|build|runtime|clear");
        eko("until while break continue sleep inc dec rem");
        eko("def edit list end call goto direct");
        eko("tasm asm tatorsasm cpu input run boot");
        eko("cd dir -dir +dir copy paste move ren del mkdir open");
        eko("clear reset home time keys help exit quit");
        eko("theme mood feel palette scheme ink color paper");
        eko("blink Hz|kHz  cursor|screen|banner|text|all");
        eko("kill stop abort   Ctrl+Z cancel  Esc hard-kill");
        eko("template <mood>   or template run/allow (cmd templates)");
        eko("task tasks hault   alloc space");
        eko("settings recall schedule account user");
        eko("user add|del|list  admin|unadmin  adduser deluser");
        eko("permit grant|revoke|inherit|who   gov on|voter|propose|vote|tally");
        eko("download|clank download SOURCE [to DIR|here|home] [as NAME]");
        eko("repo publish|search|get|host|stealth|invite|join|pool");
        eko("marts list|add   named public pools");
        eko("cable on|chat|send|relay   serial/3.5mm text");
        eko("sound on|off|test|beep   headphone on|off");
        eko("mail infinitmail  setup chat send who");
        eko("cont back fg   prompt user dir");
        eko("prompt nolast saves the command line off");
        eko("ruby   os fs screen shell");
        eko("ruby search [local|net|both] query");
        eko("compile   tpl to tasm");
        eko("ted drives drive format off");
        eko("run file   ./file");
        eko("link on off usb eth");
        eko("tether   clank www.google.com");
        eko("fb mode compile info pixel line box round show");
        eko("install   delete windows keep other   any command");
        eko("mouse pci usb kbd");
        eko("template run exit off   solo");
        eko("draw int|float [cube|pyramid|ball|file]   draw drive   png   infhose");
        return 0;
    }
    if (streq(cmd, "home")) {
        yscroll = 0;
        list_rec = 0;
        direct_rec = 0;
        tasm_rec = 0;
        loop_rec = 0;
        install_rec = 0;
        def_rec = 0;
        def_acc_len = 0;
        if_open = 0;
        tasm_len = 0;
        cls();
        tpl_banner();
        return 0;
    }
    if (streq(cmd, "clear") || streq(cmd, "cls")) {
        cls();
        tpl_banner();
        return 0;
    }
    if (streq(cmd, "paper")) {
        /* paper            → clear screen
           paper N          → set background 0-15 (persistent via theme save)
           paper N save     → set + save personal */
        char w1[24], w2[24];
        two_words(rest, w1, 24, w2, 24);
        if (!w1[0]) {
            cls();
            tpl_banner();
            return 0;
        }
        {
            u8 v;
            if (!parse_u8_col(w1, &v)) {
                last_ok = 0;
                eko("paper 0-15");
                return 0;
            }
            theme_bg = (u8)(v & 0x0f);
            copy_z(theme_name, 32, "custom");
            theme_apply();
            if (streq(w2, "save")) theme_save(0);
            else eko("ok");
        }
        return 0;
    }
    if (streq(cmd, "reset")) {
        tpl_reset();
        return 0;
    }
    if (streq(cmd, "off")) {
        if (need_cap("halt")) return 0;
        eko("off");
        for (;;) __asm__ volatile ("cli; hlt");
    }
    if (streq(cmd, "sleep")) {
        const char *u = rest;
        int sl;
        n = eval_val(rest);
        if (n < 0) n = 0;
        while (*u && *u != ' ') u++;
        while (*u == ' ') u++;
        if (startswith(u, "ms")) sl = sleep_ms((unsigned)n);
        else if (startswith(u, "min")) sl = sleep_ms((unsigned)n * 60000);
        else if (startswith(u, "hour")) sl = sleep_ms((unsigned)n * 3600000);
        else if (startswith(u, "us")) sl = sleep_ms(n > 0 ? 1 : 0);
        else {
            if (n < 1) n = 1;
            sl = sleep_ms((unsigned)n * 1000);
        }
        if (sl == -3) {
            if (job_in_task()) return -3;
            job_on_cancel();
            return 0;
        }
        if (sl == -4) {
            if (job_in_task()) return -4;
            job_on_detach();
            return 0;
        }
        if (sl) return -2;
        return 0;
    }
    if (streq(cmd, "defaults") || streq(cmd, "default") || streq(cmd, "preset") ||
        streq(cmd, "presets")) {
        if (defaults_cmd(rest)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "fmath")) {
        job_cancel_req = 0;
        cmd_fmath(rest);
        return 0;
    }
    if (streq(cmd, "time")) {
        cmd_time(rest);
        return 0;
    }
    if (streq(cmd, "speed") || streq(cmd, "bench")) {
        cmd_speed(rest);
        return 0;
    }
    if (streq(cmd, "param") || streq(cmd, "params") || streq(cmd, "pmem")) {
        cmd_param(rest);
        return 0;
    }
    if (streq(cmd, "input")) {
        const char *t = rest;
        char *prompt, *name, *hole_p = 0, *hole_n = 0;
        char saved_p = 0, saved_n = 0;
        int i, o;
        if (*t == '"') {
            t++;
            prompt = (char *)t;
            while (*t && *t != '"') t++;
            hole_p = (char *)t;
            saved_p = *hole_p;
            *hole_p = 0;
            if (saved_p == '"') t++;
            while (*t == ' ') t++;
        } else prompt = "? ";
        name = (char *)t;
        while (*t && *t != ' ') t++;
        hole_n = (char *)t;
        saved_n = *hole_n;
        *hole_n = 0;
        if (!name[0]) {
            if (hole_p) *hole_p = saved_p;
            *hole_n = saved_n;
            last_ok = 0;
            eko("input name");
            return 0;
        }
        if (pipe_has) {
            i = 0;
            o = 0;
            while (i < pipe_hold_n &&
                   (pipe_hold[i] == ' ' || pipe_hold[i] == '\n' || pipe_hold[i] == '\r'))
                i++;
            while (i < pipe_hold_n && pipe_hold[i] != '\n' && pipe_hold[i] != '\r') {
                i++;
                o++;
            }
            if (!pool_fit(&in_buf, &in_cap, o + 1)) {
                if (hole_p) *hole_p = saved_p;
                *hole_n = saved_n;
                last_ok = 0;
                eko("memory full");
                return 0;
            }
            pipe_first_line(in_buf, in_cap);
            pipe_has = 0;
        } else {
            if (!pool_fit(&in_buf, &in_cap, 256)) {
                if (hole_p) *hole_p = saved_p;
                *hole_n = saved_n;
                last_ok = 0;
                eko("memory full");
                return 0;
            }
            rl_buf = in_buf;
            rl_cap = in_cap;
            readline(in_buf, in_cap, 0, prompt);
            in_buf = rl_buf;
            in_cap = rl_cap;
        }
        set_text(name, in_buf ? in_buf : "");
        if (hole_p) *hole_p = saved_p;
        *hole_n = saved_n;
        return 0;
    }
    if (streq(cmd, "def") || streq(cmd, "edit")) {
        char nm[32];
        const char *t = rest;
        int k = 0, id;
        while (*t && *t != ' ' && *t != '(' && k < 31) nm[k++] = *t++;
        nm[k] = 0;
        while (*t == ' ') t++;
        if (streq(cmd, "edit") && nm[0] && !t[0]) {
            id = def_find(nm);
            if (id < 0) {
                last_ok = 0;
                eko("no def");
            } else eko(defb[id]);
            return 0;
        }
        if (!nm[0]) {
            last_ok = 0;
            eko("def name");
            return 0;
        }
        /* Multi-line def: no body yet (optional params only) → record until end */
        {
            const char *probe = t;
            int only_params = 0;
            if (!*probe) only_params = 1;
            else if (*probe == '(') {
                while (*probe && *probe != ')') probe++;
                if (*probe == ')') probe++;
                skipsp(&probe);
                if (!*probe) only_params = 1;
            } else {
                /* name p1 p2 :   with nothing after colon */
                const char *c = t;
                while (*c && *c != ':') c++;
                if (*c == ':') {
                    c++;
                    skipsp(&c);
                    if (!*c) only_params = 1;
                }
            }
            if (only_params && streq(cmd, "def")) {
                k = 0;
                while (nm[k] && k < 31) {
                    def_hold[k] = nm[k];
                    k++;
                }
                def_hold[k] = 0;
                def_acc_len = 0;
                def_acc_cap = 0;
                def_acc = 0;
                /* Keep param text as first part of body for def_set */
                k = 0;
                while (t[k]) k++;
                if (!def_acc_fit(k + 2)) {
                    last_ok = 0;
                    eko("memory full");
                    return 0;
                }
                k = 0;
                while (t[k]) {
                    def_acc[k] = t[k];
                    k++;
                }
                if (k && def_acc[k - 1] != ':' && def_acc[0] == '(') {
                    /* def foo(a,b) → body starts after params when lines arrive */
                    def_acc[k++] = '\n';
                } else if (k && t[0]) {
                    def_acc[k++] = '\n';
                }
                def_acc_len = k;
                def_acc[k] = 0;
                def_depth = 1;
                def_rec = 1;
                eko("def  end closes  home cancels");
                return 0;
            }
        }
        def_set(nm, t);
        return 0;
    }
    if (streq(cmd, "list")) {
        const char *t = rest;
        int k = 0;
        if (*t == ':') t++;
        while (*t && *t != ' ' && k < 31) list_hold[k++] = *t++;
        list_hold[k] = 0;
        if (!good_id(list_hold)) {
            last_ok = 0;
            eko("list name");
            return 0;
        }
        list_from = nlines;
        list_depth = 1;
        list_rec = 1;
        eko("list  end closes  home cancels");
        return 0;
    }
    if (streq(cmd, "exit")) {
        int c;
        if (need_cap("halt")) return 0;
        eko("hit esc to exit. enter stays.");
        c = getc();
        if (c == 27) {
            if (sh_proc_sep) {
                eko("shell process ended");
                sh_sep_exit = 1;
            } else
                halted = 1;
        }
        return 0;
    }
    if (streq(cmd, "keys") || streq(cmd, "key")) {
        if (streq(rest, "reset") || startswith(rest, "reset")) {
            eko("keys reset");
            return 0;
        }
        eko("up down  history");
        eko("pgup pgdn  scroll the shell");
        eko("^Z cancel   ^C background   p pauses");
        eko("^X cut  ^V paste   ^C copies when no job");
        eko("cont fg   cont back   prompt user dir");
        eko("ps/2 and usb hid keyboard");
        eko("keys reset");
        return 0;
    }
    if (streq(cmd, "pipes") || streq(cmd, "pipe") || streq(cmd, "pipeline")) {
        char b[12];
        if (!rest[0]) {
            if (pipes_n == 0) eko("pipes unlimited");
            else {
                prints("pipes ");
                itoa_s(pipes_n, b);
                eko(b);
            }
            return 0;
        }
        if (streq(rest, "unlimited")) {
            pipes_n = 0;
            eko("pipes unlimited");
            return 0;
        }
        if (isnum(rest)) {
            pipes_n = atoi_s(rest);
            if (pipes_n < 0) pipes_n = 0;
            if (pipes_n == 0) eko("pipes unlimited");
            else {
                prints("pipes ");
                itoa_s(pipes_n, b);
                eko(b);
            }
            return 0;
        }
        last_ok = 0;
        eko("pipes n");
        return 0;
    }
    if (streq(cmd, "prompt")) {
        cmd_prompt(rest);
        return 0;
    }
    if (streq(cmd, "ruby")) {
        cmd_ruby(rest);
        return 0;
    }
    if (streq(cmd, "link")) {
        if (link_cmd(rest)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "tether")) {
        if (!rest[0]) {
            if (run_tpl_file("tether.tpl")) last_ok = 0;
            return 0;
        }
        if (streq(rest, "off")) {
            if (link_cmd("off")) last_ok = 0;
        } else if (streq(rest, "usb")) {
            if (link_cmd("usb")) last_ok = 0;
        } else if (streq(rest, "on") || streq(rest, "eth") || streq(rest, "ethernet")) {
            if (link_cmd("on")) last_ok = 0;
        } else {
            last_ok = 0;
            eko("tether on off usb eth");
        }
        return 0;
    }
    if (streq(cmd, "clank")) {
        if (clank_cmd(rest)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "download") || streq(cmd, "dl") || streq(cmd, "get") ||
        streq(cmd, "fetch")) {
        /* repo get takes priority only when first word is repo — keep download */
        cmd_download(rest);
        return 0;
    }
    if (streq(cmd, "repo") || streq(cmd, "repos") || streq(cmd, "repository")) {
        if (repo_cmd(rest)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "marts") || streq(cmd, "mart") || streq(cmd, "marketplace")) {
        if (marts_cmd(rest)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "cable") || streq(cmd, "talk") || streq(cmd, "serialchat") ||
        streq(cmd, "comlink")) {
        if (cable_cmd(rest)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "pages") || streq(cmd, "pagetable") || streq(cmd, "paging")) {
        /* pages | pages status | pages bytes N | pages Ng | pages Nm */
        extern int page_map_set_bytes(u64 bytes);
        extern void page_map_status(void);
        extern u64 page_map_get_bytes(void);
        char w[32];
        const char *t = rest;
        u64 bytes = 0;
        skipsp(&t);
        if (!*t || streq(t, "status") || streq(t, "info")) {
            page_map_status();
            return 0;
        }
        next_word(&t, w, 32);
        if (streq(w, "bytes") || streq(w, "byte") || streq(w, "b")) {
            if (!next_word(&t, w, 32)) {
                last_ok = 0;
                eko("pages bytes N");
                return 0;
            }
            {
                int i = 0;
                bytes = 0;
                while (w[i] >= '0' && w[i] <= '9') {
                    bytes = bytes * 10 + (u64)(w[i] - '0');
                    i++;
                }
            }
        } else {
            /* 8g / 4G / 512m / 65536k / raw number as bytes */
            int i = 0;
            u64 v = 0;
            while (w[i] >= '0' && w[i] <= '9') {
                v = v * 10 + (u64)(w[i] - '0');
                i++;
            }
            if (w[i] == 'g' || w[i] == 'G')
                bytes = v * 1024ULL * 1024ULL * 1024ULL;
            else if (w[i] == 'm' || w[i] == 'M')
                bytes = v * 1024ULL * 1024ULL;
            else if (w[i] == 'k' || w[i] == 'K')
                bytes = v * 1024ULL;
            else if (!w[i])
                bytes = v; /* raw bytes */
            else {
                last_ok = 0;
                eko("pages bytes N | pages 8g | pages 512m");
                return 0;
            }
        }
        if (page_map_set_bytes(bytes)) {
            last_ok = 0;
            eko("pages fail (arena limit)");
        } else {
            prints("pages ");
            {
                u64 pb = page_map_get_bytes();
                char b[24];
                int n = 0, j;
                char tmp[24];
                int ti = 0;
                u64 x = pb;
                if (!x) tmp[ti++] = '0';
                else
                    while (x && ti < 23) {
                        tmp[ti++] = (char)('0' + (int)(x % 10));
                        x /= 10;
                    }
                for (j = ti - 1; j >= 0; j--) b[n++] = tmp[j];
                b[n] = 0;
                prints(b);
            }
            eko(" bytes");
        }
        return 0;
    }
    if (streq(cmd, "sound") || streq(cmd, "headphone") || streq(cmd, "phones") ||
        streq(cmd, "spk") || streq(cmd, "beep")) {
        if (streq(cmd, "beep")) {
            char line[40];
            int n = 0;
            const char *t = "beep ";
            while (*t) line[n++] = *t++;
            t = rest;
            while (*t && n < 38) line[n++] = *t++;
            line[n] = 0;
            if (sound_cmd(line)) last_ok = 0;
        } else if (sound_cmd(rest)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "mail") || streq(cmd, "infinitmail") || streq(cmd, "imail") ||
        streq(cmd, "chat")) {
        if (streq(cmd, "chat")) {
            char line[200];
            int n = 0;
            const char *t = "chat ";
            while (*t) line[n++] = *t++;
            t = rest;
            while (*t && n < 199) line[n++] = *t++;
            line[n] = 0;
            if (mail_cmd(line)) last_ok = 0;
        } else if (mail_cmd(rest)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "png")) {
        if (house_png(rest[0] ? rest : 0)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "infhose") || streq(cmd, "house")) {
        if (house_run(rest[0] ? rest : 0)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "draw")) {
        if (house_draw(rest)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "template")) {
        cmd_template(rest);
        return 0;
    }
    if (streq(cmd, "solo")) {
        cmd_solo(rest);
        return 0;
    }
    if (streq(cmd, "cont")) {
        cmd_cont(rest);
        return 0;
    }
    if (streq(cmd, "go")) {
        /* Expand $vars so TPL AI can run OS lines from a variable when authorized. */
        char *line;
        if (!rest[0]) return 0;
        line = take_expand(&go_line, &go_cap, rest);
        if (!line) return 0;
        if (line[0]) run_line(line);
        return 0;
    }
    if (streq(cmd, "wait")) {
        eko("joined");
        return 0;
    }
    if (streq(cmd, "sh")) {
        last_ok = 0;
        eko("no shell");
        return 0;
    }
    if (streq(cmd, "fb")) {
        cmd_fb(rest);
        return 0;
    }
    if (streq(cmd, "part")) {
        ifs_part();
        return 0;
    }
    if (streq(cmd, "install")) {
        cmd_install(rest);
        return 0;
    }
    if (streq(cmd, "mouse")) {
        char mw[16];
        const char *ms = rest;
        if (next_word(&ms, mw, 16) && streq(mw, "at")) {
            int mx, my, mb;
            char bx[12], by[12], bb[12];
            mouse_poll();
            mouse_fb(&mx, &my, &mb);
            itoa_s(mx, bx);
            itoa_s(my, by);
            itoa_s(mb, bb);
            set_text("mx", bx);
            set_text("my", by);
            set_text("mbtn", bb);
            prints(bx);
            putc(' ');
            prints(by);
            putc(' ');
            eko(bb);
            return 0;
        }
        if (mouse_pci()) {
            eko("mouse pci");
            if (mouse_usb()) eko("mouse usb");
            else eko("mouse no usb");
        }
        if (mouse_ps2()) eko("mouse ps2");
        if (usb_kbd()) eko("usb keyboard");
        else if (mouse_pci()) eko("usb no keyboard");
        if (!mouse_pci() && !mouse_ps2()) {
            eko("mouse none");
            last_ok = 0;
        } else if (!mouse_usb() && !mouse_ps2()) {
            last_ok = 0;
        }
        return 0;
    }
    if (streq(cmd, "homedesk") || streq(cmd, "HomeDesk")) {
        cmd_homedesk(rest);
        return 0;
    }
    if (streq(cmd, "end") || streq(cmd, "else")) return 0;
    if (streq(cmd, "goto")) {
        char nm[32];
        const char *t = rest;
        int k = 0;
        if (*t == ':') t++;
        while (*t && *t != ' ' && k < 31) nm[k++] = *t++;
        nm[k] = 0;
        if (streq(nm, "eof")) {
            stop_run = 1;
            return 0;
        }
        n = find_label(nm);
        if (n >= 0) return n;
        last_ok = 0;
        eko("no label");
        return 0;
    }
    if (streq(cmd, "ink") || streq(cmd, "color")) {
        char w1[24], w2[24];
        u8 v;
        two_words(rest, w1, 24, w2, 24);
        if (!w1[0]) {
            cmd_theme("show");
            return 0;
        }
        if (!parse_u8_col(w1, &v)) {
            /* allow ink green as scheme shortcut */
            if (theme_set_scheme(w1)) {
                if (streq(w2, "save")) theme_save(0);
                else eko(theme_name);
                return 0;
            }
            last_ok = 0;
            eko("ink 0-15|scheme");
            return 0;
        }
        if (v > 15) {
            theme_fg = (u8)(v & 0x0f);
            theme_bg = (u8)((v >> 4) & 0x0f);
            color = v;
        } else {
            theme_fg = v;
            theme_apply();
        }
        copy_z(theme_name, 32, "custom");
        if (streq(w2, "save")) theme_save(0);
        return 0;
    }
    if (streq(cmd, "theme") || streq(cmd, "scheme") || streq(cmd, "mood") ||
        streq(cmd, "feel") || streq(cmd, "palette")) {
        cmd_theme(rest);
        return 0;
    }
    if (streq(cmd, "blink") || streq(cmd, "flicker") || streq(cmd, "hz")) {
        cmd_blink(rest);
        return 0;
    }
    if (streq(cmd, "monitor")) {
        cmd_monitor(rest);
        return 0;
    }
    if (streq(cmd, "screen")) {
        cmd_screen(rest);
        return 0;
    }
    /* Remote / host TUI: dump the VGA text screen over serial/TCP. */
    if (streq(cmd, "display") || streq(cmd, "shot") || streq(cmd, "screenshot")) {
        if (!rest || !rest[0]) cmd_screen("dump");
        else cmd_screen(rest);
        return 0;
    }
    if (streq(cmd, "saver") || streq(cmd, "screensaver") || streq(cmd, "ss")) {
        cmd_saver(rest);
        return 0;
    }
    if (streq(cmd, "calc") || streq(cmd, "calculate") || streq(cmd, "cacl")) {
        cmd_calc(rest);
        return 0;
    }
    if (streq(cmd, "kill") || streq(cmd, "stop") || streq(cmd, "abort")) {
        cmd_kill(rest);
        return 0;
    }
    if (streq(cmd, "set")) {
        char nm_small[64];
        char *nm_long = 0;
        const char *eq = rest;
        const char *nm;
        int k = 0, nlen = 0;
        const char *p = rest;
        while (*eq && *eq != '=') eq++;
        if (*eq != '=') return 0;
        while (p < eq) {
            if (*p != ' ') nlen++;
            p++;
        }
        if (nlen < 63) {
            p = rest;
            while (p < eq) {
                if (*p != ' ') nm_small[k++] = *p;
                p++;
            }
            nm_small[k] = 0;
            nm = nm_small;
        } else {
            nm_long = tpl_alloc_p(tpl_pool, (u32)nlen + 1);
            if (!nm_long) {
                last_ok = 0;
                eko("memory full");
                return 0;
            }
            p = rest;
            while (p < eq) {
                if (*p != ' ') nm_long[k++] = *p;
                p++;
            }
            nm_long[k] = 0;
            nm = nm_long;
        }
        eq++;
        while (*eq == ' ') eq++;
        set_text(nm, eq);
        return 0;
    }
    if (streq(cmd, "inc") || streq(cmd, "dec")) {
        const char *nm = rest;
        int amt = 1, nlen = 0;
        while (nm[nlen] && nm[nlen] != ' ') nlen++;
        i = nlen;
        while (rest[i] == ' ') i++;
        if (rest[i]) amt = eval_val(rest + i);
        if (cmd[0] == 'd') amt = -amt;
        if (nlen < 63) {
            char nm_small[64];
            int k;
            for (k = 0; k < nlen; k++) nm_small[k] = rest[k];
            nm_small[nlen] = 0;
            id = vfind(nm_small, 1);
        } else {
            char *nm_long = tpl_strndup_p(tpl_pool, rest, nlen);
            if (!nm_long) {
                last_ok = 0;
                eko("memory full");
                return 0;
            }
            id = vfind(nm_long, 1);
        }
        if (id < 0 || !vtext[id] || !vfit(id, 16)) return 0;
        n = atoi_s(vtext[id]) + amt;
        itoa_s(n, vtext[id]);
        return 0;
    }
    if (streq(cmd, "math")) {
        char b[16];
        n = eval_expr(rest);
        itoa_s(n, b);
        eko(b);
        return 0;
    }
    if (streq(cmd, "if") || streq(cmd, "when") || streq(cmd, "unless")) {
        const char *cond_l, *body, *els, *el_l;
        int cond_n, el_n;
        int inv = streq(cmd, "unless");
        char *hole = 0, *hole2 = 0;
        char save = 0, save2 = 0;
        els = 0;
        if (!cut_span(rest, "then", &cond_l, &cond_n, &body) &&
            !cut_span(rest, "do", &cond_l, &cond_n, &body)) {
            n = cond_true(rest);
            if (inv) n = !n;
            if_open = 1;
            if_yes = n;
            return 0;
        }
        /* Zero the gap before then/do so the condition is a C string, then restore. */
        if (cond_n >= 0 && rest[cond_n]) {
            hole = (char *)rest + cond_n;
            save = *hole;
            *hole = 0;
        }
        if (cut_span(body, "else", &el_l, &el_n, &els)) {
            hole2 = (char *)body + el_n;
            if (hole2 && *hole2) {
                save2 = *hole2;
                *hole2 = 0;
            } else hole2 = 0;
            body = el_l;
        }
        n = cond_true(rest);
        if (inv) n = !n;
        if (hole) *hole = save;
        if (n && body && body[0]) {
            int r = run_chain(body);
            if (hole2) *hole2 = save2;
            return r;
        }
        if (!n && els && els[0]) {
            int r = run_chain(els);
            if (hole2) *hole2 = save2;
            return r;
        }
        if (hole2) *hole2 = save2;
        return 0;
    }
    if (streq(cmd, "until") || streq(cmd, "while")) {
        const char *cond_l, *body;
        int cond_n;
        int isw = streq(cmd, "while");
        char *hole = 0;
        char save = 0;
        if (cut_span(rest, "then", &cond_l, &cond_n, &body) ||
            cut_span(rest, "do", &cond_l, &cond_n, &body)) {
            if (rest[cond_n]) {
                hole = (char *)rest + cond_n;
                save = *hole;
                *hole = 0;
            }
            for (;;) {
                int ok, c;
                c = getc_nb();
                if (c == 26) job_cancel_req = 1;
                else if (c == 27) {
                    job_cancel_req = 1;
                    stop_run = 1;
                    brk = 1;
                    blink_on = 0;
                } else if (c == 3) job_detach_req = 1;
                else if (c > 0) key_push = c;
                if (job_cancel_req) {
                    if (job_in_task()) {
                        if (hole) *hole = save;
                        return -3;
                    }
                    job_on_cancel();
                    break;
                }
                if (job_detach_req) {
                    if (job_in_task()) {
                        if (hole) *hole = save;
                        return -4;
                    }
                    job_detach_req = 0;
                    break;
                }
                ok = cond_true(rest);
                if (isw) {
                    if (!ok) break;
                } else if (ok) break;
                run_chain(body);
                if (brk) {
                    brk = 0;
                    break;
                }
                if (cont) {
                    cont = 0;
                    continue;
                }
                if (halted) break;
                if (sched_hit()) {
                    if (hole) *hole = save;
                    return -2;
                }
            }
            if (hole) *hole = save;
            return 0;
        }
        loop_cond = tpl_strdup_p(tpl_pool, rest);
        if (!loop_cond) {
            last_ok = 0;
            eko("memory full");
            return 0;
        }
        loop_while = isw;
        loop_from = nlines;
        loop_depth = 1;
        loop_rec = 1;
        eko("loop  end runs  home cancels");
        return 0;
    }
    if (streq(cmd, "break")) {
        brk = 1;
        return 0;
    }
    if (streq(cmd, "continue")) {
        cont = 1;
        return 0;
    }
    if (streq(cmd, "cpu")) {
        u8 *code = (u8 *)0x300000UL;
        int hi = -1, v;
        const char *p = rest;
        n = 0;
        while (*p && n < 4000) {
            if (*p == ' ' || *p == '\t') {
                p++;
                continue;
            }
            if (*p >= '0' && *p <= '9') v = *p - '0';
            else if (*p >= 'a' && *p <= 'f') v = *p - 'a' + 10;
            else if (*p >= 'A' && *p <= 'F') v = *p - 'A' + 10;
            else {
                eko("cpu: bad hex");
                return 0;
            }
            p++;
            if (hi < 0) hi = v;
            else {
                code[n++] = (u8)((hi << 4) | v);
                hi = -1;
            }
        }
        if (n == 0) return 0;
        if (code[n - 1] != 0xc3) code[n++] = 0xc3;
        ((void (*)(void))code)();
        return 0;
    }
    if (streq(cmd, "call")) {
        char nm[32];
        const char *t = rest;
        int k = 0, li, id;
        while (*t && *t != ' ' && k < 31) nm[k++] = *t++;
        nm[k] = 0;
        if (*t == ' ') t++;
        while (*t == ' ') t++;
        set_text("arg", t);
        if (streq(nm, "eof")) {
            stop_run = 1;
            return 0;
        }
        id = def_find(nm);
        if (id >= 0) {
            def_run(id, t);
            return 0;
        }
        for (li = 0; li < nlists; li++) {
            if (streq(listn[li], nm)) {
                run_range(lista[li], listb[li]);
                return 0;
            }
        }
        n = find_label(nm);
        if (n >= 0) return n;
        last_ok = 0;
        eko("no call");
        return 0;
    }
    if (streq(cmd, "disk") || streq(cmd, "drives")) {
        ifs_drives();
        return 0;
    }
    if (streq(cmd, "drive")) {
        char b[80];
        if (ifs_use(atoi_s(rest))) eko("no ifs");
        else {
            ifs_path(b, 80);
            eko(b);
        }
        return 0;
    }
    if (streq(cmd, "cd") || streq(cmd, "pwd")) {
        char b[80];
        int r;
        if (streq(cmd, "pwd")) {
            ifs_path(b, 80);
            eko(b);
            return 0;
        }
        if (need_see(rest && rest[0] ? rest : ".")) return 0;
        r = ifs_cd(rest);
        if (r < 0) eko("no dir");
        else {
            ifs_path(b, 80);
            if (!auth_may_see(user_name, b)) {
                /* Should not land outside allowed tree. */
                char home[80];
                user_path(home, 80, user_name, 0);
                ifs_cd(i_am_root() ? "/" : home);
                last_ok = 0;
                eko("need permission");
            } else
                eko(b);
        }
        return 0;
    }
    if (streq(cmd, "-dir")) {
        char b[80], prev[80];
        int r;
        ifs_path(prev, 80);
        r = ifs_up();
        if (r < 0) eko("no disk");
        else {
            ifs_path(b, 80);
            if (!auth_may_see(user_name, b)) {
                ifs_cd(prev);
                last_ok = 0;
                eko("need permission");
            } else
                eko(b);
        }
        return 0;
    }
    if (streq(cmd, "+dir")) {
        char b[80];
        if (ifs_back()) eko("no dir");
        else {
            ifs_path(b, 80);
            if (!auth_may_see(user_name, b)) {
                last_ok = 0;
                eko("need permission");
            } else
                eko(b);
        }
        return 0;
    }
    if (streq(cmd, "dir") || streq(cmd, "ls")) {
        list_visible(rest);
        return 0;
    }
    if (streq(cmd, "open")) {
        char *path;
        int h;
        path = take_expand(&open_line, &open_cap, rest ? rest : "");
        if (!path) return 0;
        if (need_see(path)) return 0;
        h = house_take(path);
        if (h > 0) return 0;
        if (h < 0) {
            last_ok = 0;
            return 0;
        }
        if (ifs_open(path)) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "mkdir")) {
        int r;
        if (need_see(rest && rest[0] ? rest : ".")) return 0;
        r = ifs_mkdir(rest);
        if (!r) eko("ok");
        else if (r == -2) {
            last_ok = 0;
            eko("Already there.");
        } else {
            last_ok = 0;
            eko("mkdir fail");
        }
        return 0;
    }
    if (streq(cmd, "put") || streq(cmd, "write")) {
        char nm[48];
        const char *t = rest;
        int k = 0, r;
        while (*t && *t != ' ' && k < 47) nm[k++] = *t++;
        nm[k] = 0;
        while (*t == ' ') t++;
        if (!nm[0]) {
            last_ok = 0;
            eko("put name text");
            return 0;
        }
        if (need_see(nm)) return 0;
        if (auth_gov_shell_locked(nm)) {
            last_ok = 0;
            eko("gov ledger locked");
            return 0;
        }
        if (*t == '"') {
            char *a = (char *)(t + 1);
            char *end = a;
            char sv;
            char *body;
            while (*end && *end != '"') end++;
            sv = *end;
            *end = 0;
            body = take_expand(&put_line, &put_cap, a);
            *end = sv;
            if (!body) return 0;
            r = ifs_put(nm, body);
        } else {
            char *body = take_expand(&put_line, &put_cap, t);
            if (!body) return 0;
            r = ifs_put(nm, body);
        }
        if (!r) eko("ok");
        else if (r == -3) {
            last_ok = 0;
            eko("File is large");
        } else {
            last_ok = 0;
            eko("put fail");
        }
        return 0;
    }
    if (streq(cmd, "del")) {
        int r;
        if (!may_del_path(rest)) {
            last_ok = 0;
            if (auth_gov_shell_locked(rest)) eko("gov ledger locked");
            else if (is_foreign_personal_theme(rest))
                eko("personal theme protected");
            else if (!may_see_path(rest)) eko("need permission");
            else eko("need admin");
            return 0;
        }
        r = ifs_del(rest);
        if (!r) eko("ok");
        else if (r == -2) {
            last_ok = 0;
            eko("not empty");
        } else {
            last_ok = 0;
            eko("no file");
        }
        return 0;
    }
    if (streq(cmd, "ren")) {
        char a[40], b[40];
        int k = 0, j = 0, r;
        const char *t = rest;
        while (*t && *t != ' ' && k < 39) a[k++] = *t++;
        a[k] = 0;
        while (*t == ' ') t++;
        while (*t && *t != ' ' && j < 39) b[j++] = *t++;
        b[j] = 0;
        if (need_see(a) || need_see(b)) return 0;
        if (auth_gov_shell_locked(a) || auth_gov_shell_locked(b)) {
            last_ok = 0;
            eko("gov ledger locked");
            return 0;
        }
        r = ifs_ren(a, b);
        if (!r) eko("ok");
        else if (r == -2) eko("Already there.");
        else eko("ren fail");
        return 0;
    }
    if (streq(cmd, "copy")) {
        char a[40], b[40];
        int k = 0, j = 0, r;
        const char *t = rest;
        while (*t && *t != ' ' && k < 39) a[k++] = *t++;
        a[k] = 0;
        while (*t == ' ') t++;
        while (*t && *t != ' ' && j < 39) b[j++] = *t++;
        b[j] = 0;
        if (!b[0]) {
            if (need_see(a)) return 0;
            k = 0;
            while (a[k] && k < 39) {
                stage[k] = a[k];
                k++;
            }
            stage[k] = 0;
            if (!stage[0]) {
                last_ok = 0;
                eko("copy name");
            } else eko("staged");
            return 0;
        }
        if (need_see(a) || need_see(b)) return 0;
        r = ifs_copy(a, b);
        if (!r) eko("ok");
        else if (r == -2) {
            last_ok = 0;
            eko("Already there.");
        } else if (r == -3) {
            last_ok = 0;
            eko("File is large");
        } else {
            last_ok = 0;
            eko("copy fail");
        }
        return 0;
    }
    if (streq(cmd, "paste")) {
        char dest[40];
        const char *t = rest;
        int k = 0, r;
        if (!stage[0]) {
            last_ok = 0;
            eko("nothing staged");
            return 0;
        }
        while (*t && *t != ' ' && k < 39) dest[k++] = *t++;
        dest[k] = 0;
        if (!dest[0]) {
            k = 0;
            while (stage[k] && k < 39) {
                dest[k] = stage[k];
                k++;
            }
            dest[k] = 0;
        }
        if (need_see(stage) || need_see(dest)) return 0;
        r = ifs_copy(stage, dest);
        if (!r) eko("ok");
        else if (r == -2) {
            last_ok = 0;
            eko("Already there.");
        } else {
            last_ok = 0;
            eko("paste fail");
        }
        return 0;
    }
    if (streq(cmd, "move")) {
        char a[40], b[40];
        int k = 0, j = 0, r;
        const char *t = rest;
        while (*t && *t != ' ' && k < 39) a[k++] = *t++;
        a[k] = 0;
        while (*t == ' ') t++;
        while (*t && *t != ' ' && j < 39) b[j++] = *t++;
        b[j] = 0;
        if (need_see(a) || need_see(b)) return 0;
        r = ifs_copy(a, b);
        if (r) {
            last_ok = 0;
            if (r == -2) eko("Already there.");
            else if (r == -3) eko("File is large");
            else eko("move fail");
            return 0;
        }
        if (ifs_del(a)) {
            last_ok = 0;
            eko("move fail");
            return 0;
        }
        eko("ok");
        return 0;
    }
    if (streq(cmd, "ted")) {
        if (need_see(rest && rest[0] ? rest : ".")) return 0;
        ted_run(rest);
        return 0;
    }
    if (streq(cmd, "alloc")) {
        char nm[48];
        const char *t = rest;
        int k = 0;
        u32 nb;
        while (*t && *t != ' ' && k < 47) nm[k++] = *t++;
        nm[k] = 0;
        while (*t == ' ') t++;
        nb = (u32)atoi_s(t);
        if (!nm[0] || !nb) {
            last_ok = 0;
            eko("alloc name bytes");
            return 0;
        }
        if (need_see(nm)) return 0;
        if (ifs_fill(nm, nb)) {
            last_ok = 0;
            eko("alloc fail");
        } else eko("ok");
        return 0;
    }
    if (streq(cmd, "space")) {
        ifs_space();
        return 0;
    }
    if (streq(cmd, "stat")) {
        u32 sz = 0;
        int r;
        char b[16];
        if (need_see(rest && rest[0] ? rest : ".")) return 0;
        r = ifs_stat(rest, &sz);
        if (r == -2) {
            eko("is a directory");
            return 0;
        }
        if (r) {
            last_ok = 0;
            eko("no file");
            return 0;
        }
        itoa_s((int)sz, b);
        prints(b);
        eko(" bytes");
        return 0;
    }
    if (streq(cmd, "tasks")) {
        task_show();
        return 0;
    }
    if (streq(cmd, "hault")) {
        task_hault(rest);
        return 0;
    }
    if (streq(cmd, "task")) {
        if (!rest[0] || task_spawn(rest, "", 1) < 0) last_ok = 0;
        return 0;
    }
    if (streq(cmd, "recall")) {
        cmd_recall(rest);
        return 0;
    }
    if (streq(cmd, "settings")) {
        cmd_settings(rest);
        return 0;
    }
    if (streq(cmd, "account")) {
        cmd_account(rest);
        return 0;
    }
    if (streq(cmd, "permit") || streq(cmd, "caps") || streq(cmd, "permission")) {
        cmd_permit(rest);
        return 0;
    }
    if (streq(cmd, "gov") || streq(cmd, "democracy")) {
        cmd_gov(rest);
        return 0;
    }
    if (streq(cmd, "users")) {
        /* Bare `users` → full pipe list (same as login), including after user add. */
        cmd_user(rest && rest[0] ? rest : "list");
        return 0;
    }
    if (streq(cmd, "user")) {
        cmd_user(rest);
        return 0;
    }
    if (streq(cmd, "adduser")) {
        char line[80];
        int n = 0;
        const char *t = "add ";
        while (*t) line[n++] = *t++;
        t = rest;
        while (*t && n < 79) line[n++] = *t++;
        line[n] = 0;
        cmd_user(line);
        return 0;
    }
    if (streq(cmd, "deluser")) {
        char line[80];
        int n = 0;
        const char *t = "del ";
        while (*t) line[n++] = *t++;
        t = rest;
        while (*t && n < 79) line[n++] = *t++;
        line[n] = 0;
        cmd_user(line);
        return 0;
    }
    if (streq(cmd, "admin") || streq(cmd, "unadmin")) {
        char line[80];
        int n = 0;
        const char *t = cmd;
        while (*t && n < 20) line[n++] = *t++;
        line[n++] = ' ';
        t = rest;
        while (*t && n < 79) line[n++] = *t++;
        line[n] = 0;
        cmd_user(line);
        return 0;
    }
    if (streq(cmd, "schedule")) {
        cmd_schedule(rest);
        return 0;
    }
    if (streq(cmd, "compile")) {
        cmd_compile(rest);
        return 0;
    }
    if (streq(cmd, "run") || streq(cmd, "boot") || streq(cmd, "bare")) {
        if (need_see(rest && rest[0] ? rest : ".")) return 0;
        run_tpl_file(rest);
        return 0;
    }
    if (streq(cmd, "format")) {
        if (ifs_format_cur()) eko("format fail");
        else eko("formatted");
        return 0;
    }
    if (streq(cmd, "direct")) {
        if (rest[0]) {
            run_line(rest);
            return 0;
        }
        direct_rec = 1;
        tasm_rec = 0;
        tasm_len = 0;
        tasm_left = 0;
        eko("direct  end runs  home cancels");
        return 0;
    }
    if (streq(cmd, "tasm") || streq(cmd, "asm") || streq(cmd, "tatorsasm")) {
        int has_sp = 0, k = 0;
        if (streq(rest, "on")) {
            tasm_rec = 1;
            direct_rec = 0;
            tasm_len = 0;
            tasm_left = 0;
            tasm_depth = 0;
            eko("tasm on");
            return 0;
        }
        if (streq(rest, "off")) {
            tasm_rec = 0;
            direct_rec = 0;
            tasm_len = 0;
            tasm_left = 0;
            tasm_depth = 0;
            eko("tasm off");
            return 0;
        }
        if (rest[0] >= '0' && rest[0] <= '9' && !has_sp) {
            tasm_left = atoi_s(rest);
            if (tasm_left < 1) tasm_left = 1;
            tasm_rec = 1;
            direct_rec = 0;
            tasm_len = 0;
            tasm_depth = 0;
            eko("tasm");
            return 0;
        }
        while (rest[k]) {
            if (rest[k] == ' ') has_sp = 1;
            k++;
        }
        if (rest[0] && !has_sp) {
            /* Same mixed runner as run — .tasm/.tpl/scripts, no mode switch */
            if (!run_script(rest)) return 0;
        }
        if (rest[0]) {
            /* Inline mixed snippet */
            exec_mixed(rest);
            return 0;
        }
        tasm_rec = 1;
        tasm_len = 0;
        tasm_depth = 0;
        eko("tasm  end runs  home cancels");
        return 0;
    }
    {
        int id = def_find(cmd);
        int li, nlen = 0;
        if (id >= 0) {
            def_run(id, rest);
            return 0;
        }
        for (li = 0; li < nlists; li++) {
            if (streq(listn[li], cmd)) {
                set_text("arg", rest);
                run_range(lista[li], listb[li]);
                return 0;
            }
        }
        while (cmd[nlen]) nlen++;
        if (nlen >= 4 && cmd[nlen - 4] == '.' && cmd[nlen - 3] == 't' &&
            cmd[nlen - 2] == 'p' && cmd[nlen - 1] == 'l') {
            last_ok = 0;
            eko("use ./ or run");
            return 0;
        }
    }
    if (looks_host(cmd)) {
        if (clank_cmd(cmd)) last_ok = 0;
        return 0;
    }
    last_ok = 0;
    prints("unknown: ");
    eko(cmd);
    return 0;
}

/* Boot step delay: pause only — no getc_nb (USB/mail/IFS may not be up). */
static void boot_pause_ms(unsigned ms) {
    unsigned i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 800; j++)
            __asm__ volatile ("pause");
}

static void step(const char *msg) {
    color = 0x0f;
    prints("  ok  ");
    eko(msg);
    boot_pause_ms(40);
}

static void splash(void) {
    color = 0x0f;
    cls();
    putc('\n');
    prints("          infinit OS\n");
    prints("             0.0003\n");
    prints("            Longview\n");
    /* Title hold. Pause only — getc_nb here used to hang QEMU before USB/mail. */
    boot_pause_ms(400);
}

static void prompt_save(void) {
    ifs_put("prompt.cfg", prompt_last ? "last 1\n" : "last 0\n");
}
static void prompt_load(void) {
    u8 b[24];
    u32 n = 0;
    int i;
    if (ifs_read("prompt.cfg", b, 23, &n)) return;
    for (i = 0; i + 6 <= (int)n; i++) {
        if (b[i] == 'l' && b[i + 1] == 'a' && b[i + 2] == 's' &&
            b[i + 3] == 't' && b[i + 4] == ' ') {
            prompt_last = b[i + 5] != '0';
            return;
        }
    }
}

static int parse_u8_col(const char *s, u8 *out) {
    unsigned v = 0;
    skipsp(&s);
    if (!*s) return 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        s += 2;
        while (*s) {
            char c = *s++;
            v <<= 4;
            if (c >= '0' && c <= '9') v |= (unsigned)(c - '0');
            else if (c >= 'a' && c <= 'f') v |= (unsigned)(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') v |= (unsigned)(c - 'A' + 10);
            else return 0;
            if (v > 255) return 0;
        }
        *out = (u8)v;
        return 1;
    }
    if (*s < '0' || *s > '9') return 0;
    while (*s >= '0' && *s <= '9') {
        v = v * 10u + (unsigned)(*s - '0');
        if (v > 255) return 0;
        s++;
    }
    if (*s && *s != ' ') return 0;
    *out = (u8)v;
    return 1;
}
static void theme_apply(void) {
    color = (u8)(((theme_bg & 0x0f) << 4) | (theme_fg & 0x0f));
}
static void theme_defaults(void) {
    theme_fg = 0x0f;
    theme_bg = 0x00;
    theme_banner = 0x0b;
    copy_z(theme_name, 32, "infinit");
    theme_apply();
}
/* Mind-effect color templates (VGA 16-color). Names are templates. */
static int theme_set_scheme(const char *name) {
    if (!name || !name[0] || streq(name, "infinit") || streq(name, "default") ||
        streq(name, "normal") || streq(name, "os")) {
        theme_defaults();
        return 1;
    }
    /* dopamine: amber/yellow reward-salience cue */
    if (streq(name, "dopamine") || streq(name, "reward") || streq(name, "amber") ||
        streq(name, "gold")) {
        theme_fg = 0x0e;
        theme_bg = 0x00;
        theme_banner = 0x0e;
        copy_z(theme_name, 32, "dopamine");
    } else if (streq(name, "focus") || streq(name, "deepwork") || streq(name, "blue")) {
        /* cool blue field — sustained attention */
        theme_fg = 0x0f;
        theme_bg = 0x01;
        theme_banner = 0x1f;
        copy_z(theme_name, 32, "focus");
    } else if (streq(name, "serotonin") || streq(name, "balance") || streq(name, "green")) {
        /* green — calm / balance association */
        theme_fg = 0x0a;
        theme_bg = 0x00;
        theme_banner = 0x0a;
        copy_z(theme_name, 32, "serotonin");
    } else if (streq(name, "happy") || streq(name, "joy") || streq(name, "uplift")) {
        theme_fg = 0x0e;
        theme_bg = 0x01;
        theme_banner = 0x1e;
        copy_z(theme_name, 32, "happy");
    } else if (streq(name, "calm") || streq(name, "ease") || streq(name, "cyan") ||
               streq(name, "aqua")) {
        theme_fg = 0x0b;
        theme_bg = 0x00;
        theme_banner = 0x0b;
        copy_z(theme_name, 32, "calm");
    } else if (streq(name, "energy") || streq(name, "activate") || streq(name, "red")) {
        theme_fg = 0x0c;
        theme_bg = 0x00;
        theme_banner = 0x0c;
        copy_z(theme_name, 32, "energy");
    } else if (streq(name, "creative") || streq(name, "imagine") || streq(name, "magenta") ||
               streq(name, "dusk")) {
        theme_fg = 0x0d;
        theme_bg = 0x00;
        theme_banner = 0x0d;
        copy_z(theme_name, 32, "creative");
    } else if (streq(name, "trust") || streq(name, "safe") || streq(name, "ocean")) {
        theme_fg = 0x09;
        theme_bg = 0x00;
        theme_banner = 0x09;
        copy_z(theme_name, 32, "trust");
    } else if (streq(name, "warmth") || streq(name, "comfort")) {
        theme_fg = 0x06;
        theme_bg = 0x00;
        theme_banner = 0x0e;
        copy_z(theme_name, 32, "warmth");
    } else if (streq(name, "night") || streq(name, "evening") || streq(name, "melatonin")) {
        /* dim amber — gentler night reading */
        theme_fg = 0x06;
        theme_bg = 0x00;
        theme_banner = 0x06;
        copy_z(theme_name, 32, "night");
    } else if (streq(name, "flow") || streq(name, "immerse")) {
        theme_fg = 0x0b;
        theme_bg = 0x01;
        theme_banner = 0x1b;
        copy_z(theme_name, 32, "flow");
    } else if (streq(name, "alert") || streq(name, "urgent")) {
        theme_fg = 0x0f;
        theme_bg = 0x04;
        theme_banner = 0x4f;
        copy_z(theme_name, 32, "alert");
    } else if (streq(name, "play") || streq(name, "spark")) {
        theme_fg = 0x0e;
        theme_bg = 0x05;
        theme_banner = 0x5e;
        copy_z(theme_name, 32, "play");
    } else if (streq(name, "rest") || streq(name, "quiet")) {
        theme_fg = 0x08;
        theme_bg = 0x00;
        theme_banner = 0x08;
        copy_z(theme_name, 32, "rest");
    } else if (streq(name, "clarity") || streq(name, "crisp")) {
        theme_fg = 0x0f;
        theme_bg = 0x00;
        theme_banner = 0x0f;
        copy_z(theme_name, 32, "clarity");
    } else if (streq(name, "matrix")) {
        theme_fg = 0x0a;
        theme_bg = 0x00;
        theme_banner = 0x0a;
        copy_z(theme_name, 32, "matrix");
    } else if (streq(name, "paper") || streq(name, "light")) {
        theme_fg = 0x00;
        theme_bg = 0x07;
        theme_banner = 0x70;
        copy_z(theme_name, 32, "paper");
    } else if (streq(name, "invert") || streq(name, "reverse")) {
        theme_fg = 0x00;
        theme_bg = 0x0f;
        theme_banner = 0xf0;
        copy_z(theme_name, 32, "invert");
    } else if (streq(name, "mono") || streq(name, "gray") || streq(name, "grey")) {
        theme_fg = 0x07;
        theme_bg = 0x00;
        theme_banner = 0x07;
        copy_z(theme_name, 32, "mono");
    } else return 0;
    theme_apply();
    return 1;
}

/* Hooks for boot/defaults.c presets (after theme/param symbols exist). */
void os_param_get(int *on, int *mode) {
    if (on) *on = pmem_on;
    if (mode) *mode = pmem_mode;
}
void os_param_set(int on, int mode) {
    pmem_on = on ? 1 : 0;
    pmem_mode = mode ? 1 : 0;
}
void os_param_machine(void) {
    pmem_reset();
    pmem_on = 0;
    pmem_mode = 0;
}
void os_prompt_get(int *user, int *dir, int *last) {
    if (user) *user = prompt_user;
    if (dir) *dir = prompt_dir;
    if (last) *last = prompt_last;
}
void os_prompt_set(int user, int dir, int last) {
    prompt_user = user ? 1 : 0;
    prompt_dir = dir ? 1 : 0;
    prompt_last = last ? 1 : 0;
}
void os_recall_get(int *on) {
    if (on) *on = recall_on;
}
void os_recall_set(int on) { recall_on = on ? 1 : 0; }
void os_rm_get(int *on) {
    if (on) *on = sched_rm;
}
void os_rm_set(int on) { sched_rm = on ? 1 : 0; }
int os_theme_get(char *name, int cap) {
    int i = 0;
    if (!name || cap < 1) return 0;
    while (theme_name[i] && i < cap - 1) {
        name[i] = theme_name[i];
        i++;
    }
    name[i] = 0;
    return i;
}
int os_theme_set(const char *name) { return theme_set_scheme(name); }
void os_theme_machine(void) { theme_set_scheme("infinit"); }
int os_sound_get(void) { return sound_get(); }
void os_sound_set(int on) { sound_set(on); }
int os_run_line(const char *s) { return run_line(s); }

static void theme_parse_blob(const u8 *b, u32 n) {
    u32 at = 0;
    while (at < n) {
        char line[80], w1[24], w2[24];
        int k = 0;
        while (at < n && b[at] != '\n' && b[at] != '\r' && k < 79)
            line[k++] = (char)b[at++];
        if (at < n && (b[at] == '\n' || b[at] == '\r')) at++;
        line[k] = 0;
        two_words(line, w1, 24, w2, 24);
        if (!w1[0] || w1[0] == '#' || streq(w1, "rem")) continue;
        if (streq(w1, "scheme") || streq(w1, "name") || streq(w1, "theme") ||
            streq(w1, "template")) {
            if (w2[0]) theme_set_scheme(w2);
        } else if (streq(w1, "ink") || streq(w1, "fg") || streq(w1, "color")) {
            u8 v;
            if (parse_u8_col(w2, &v)) {
                if (v > 15) {
                    theme_fg = (u8)(v & 0x0f);
                    theme_bg = (u8)((v >> 4) & 0x0f);
                } else theme_fg = v;
            }
        } else if (streq(w1, "paper") || streq(w1, "bg") || streq(w1, "back")) {
            u8 v;
            if (parse_u8_col(w2, &v)) theme_bg = (u8)(v & 0x0f);
        } else if (streq(w1, "banner") || streq(w1, "title")) {
            u8 v;
            if (parse_u8_col(w2, &v)) theme_banner = v;
        } else if (streq(w1, "attr")) {
            u8 v;
            if (parse_u8_col(w2, &v)) {
                theme_fg = (u8)(v & 0x0f);
                theme_bg = (u8)((v >> 4) & 0x0f);
                theme_banner = v;
            }
        }
    }
    theme_apply();
}
static int theme_load_path(const char *path) {
    u8 b[256];
    u32 got = 0;
    if (!path || !path[0]) return 0;
    if (ifs_read(path, b, 255, &got)) return 0;
    if (!got) return 0;
    b[got < 255 ? got : 255] = 0;
    theme_parse_blob(b, got);
    return 1;
}
static void theme_build_text(char *o, int cap) {
    char a[8], b[8], c[8];
    int n = 0;
    itoa_s((int)theme_fg, a);
    itoa_s((int)theme_bg, b);
    itoa_s((int)theme_banner, c);
    /* template name\nink N\npaper N\nbanner N\n */
    o[0] = 0;
    {
        const char *p = "template ";
        while (*p && n + 1 < cap) o[n++] = *p++;
        p = theme_name;
        while (*p && n + 1 < cap) o[n++] = *p++;
        if (n + 1 < cap) o[n++] = '\n';
        p = "ink ";
        while (*p && n + 1 < cap) o[n++] = *p++;
        p = a;
        while (*p && n + 1 < cap) o[n++] = *p++;
        if (n + 1 < cap) o[n++] = '\n';
        p = "paper ";
        while (*p && n + 1 < cap) o[n++] = *p++;
        p = b;
        while (*p && n + 1 < cap) o[n++] = *p++;
        if (n + 1 < cap) o[n++] = '\n';
        p = "banner ";
        while (*p && n + 1 < cap) o[n++] = *p++;
        p = c;
        while (*p && n + 1 < cap) o[n++] = *p++;
        if (n + 1 < cap) o[n++] = '\n';
    }
    o[n] = 0;
}
/* Personal theme is always allowed. System theme needs admin. */
static int theme_save(int system_scope) {
    char body[128], path[96];
    theme_build_text(body, 128);
    if (system_scope) {
        if (need_cap("theme_system")) return 0;
        if (ifs_put("/theme.cfg", body)) {
            last_ok = 0;
            eko("theme save fail");
            return 0;
        }
        eko("system theme saved");
        return 1;
    }
    if (!user_name[0]) {
        last_ok = 0;
        eko("login first");
        return 0;
    }
    user_path(path, 96, user_name, "theme.cfg");
    if (ifs_put(path, body)) {
        /* try relative when already in home */
        if (ifs_put("theme.cfg", body)) {
            last_ok = 0;
            eko("theme save fail");
            return 0;
        }
    }
    eko("personal theme saved");
    return 1;
}
static void theme_show(void) {
    char a[8], b[8], c[8], d[8];
    itoa_s((int)theme_fg, a);
    itoa_s((int)theme_bg, b);
    itoa_s((int)theme_banner, c);
    itoa_s((int)color, d);
    prints("template ");
    eko(theme_name);
    prints("ink ");
    eko(a);
    prints("paper ");
    eko(b);
    prints("banner ");
    eko(c);
    prints("attr ");
    eko(d);
    eko("personal: users/<you>/theme.cfg  (always yours)");
    eko("system:   /theme.cfg  (admin save system)");
    eko("mind templates: infinit dopamine focus serotonin happy calm energy");
    eko("  creative trust warmth night flow alert play rest clarity");
}
static void theme_load_session(void) {
    char path[96];
    theme_defaults();
    /* system default first */
    theme_load_path("/theme.cfg");
    /* personal always overrides — admin cannot disable this */
    if (user_name[0]) {
        user_path(path, 96, user_name, "theme.cfg");
        if (!theme_load_path(path)) theme_load_path("theme.cfg");
    }
    theme_apply();
}

/* ---- exact decimal blink (Hz / kHz). Frequency string kept verbatim; no float. ---- */
static int blink_cmp_zero(void) {
    int i;
    if (blink_nd < 1) return 1;
    for (i = 0; i < blink_nd; i++)
        if (blink_num[i]) return 0;
    return 1;
}
static int blink_big_mul10(u8 *d, int *n) {
    u64 carry = 0;
    int i;
    for (i = *n - 1; i >= 0; i--) {
        u64 t = (u64)d[i] * 10ULL + carry;
        d[i] = (u8)(t % 10ULL);
        carry = t / 10ULL;
    }
    while (carry) {
        int j;
        if (*n >= BLINK_DIG) return 0;
        for (j = *n; j > 0; j--) d[j] = d[j - 1];
        d[0] = (u8)(carry % 10ULL);
        carry /= 10ULL;
        (*n)++;
    }
    return 1;
}
static int blink_big_mul_u32(u8 *d, int *n, unsigned m) {
    u64 carry = 0;
    int i;
    for (i = *n - 1; i >= 0; i--) {
        u64 t = (u64)d[i] * (u64)m + carry;
        d[i] = (u8)(t % 10ULL);
        carry = t / 10ULL;
    }
    while (carry) {
        int j;
        if (*n >= BLINK_DIG) return 0;
        for (j = *n; j > 0; j--) d[j] = d[j - 1];
        d[0] = (u8)(carry % 10ULL);
        carry /= 10ULL;
        (*n)++;
    }
    return 1;
}
/* half-period ticks = floor(tsc_hz * 10^frac / (2*num)); rem for Bresenham.
   Exact rational cadence — no floating point. Huge Hz → period 0 (every poll). */
static int blink_recompute_period(void) {
    u64 sig = 0, den = 1, top, divv, q, r;
    int i, f;
    if (!tsc_hz) tsc_calibrate();
    blink_period = 0;
    blink_rem = 0;
    blink_err = 0;
    if (blink_cmp_zero()) return 1;
    for (i = 0; i < blink_nd; i++) {
        if (sig > (~0ULL) / 10ULL) {
            /* significand beyond u64: keep exact string; max toggle rate */
            blink_period = 0;
            blink_rem = 0;
            return 1;
        }
        sig = sig * 10ULL + (u64)blink_num[i];
    }
    for (f = 0; f < blink_frac; f++) {
        if (den > (~0ULL) / 10ULL) {
            blink_period = 0;
            return 1;
        }
        den *= 10ULL;
    }
    if (sig > (~0ULL) / 2ULL) {
        blink_period = 0;
        return 1;
    }
    divv = sig * 2ULL;
    /* top = tsc_hz * den — detect overflow */
    if (den != 0 && tsc_hz > (~0ULL) / den) {
        blink_period = 0;
        blink_rem = 0;
        return 1;
    }
    top = tsc_hz * den;
    q = top / divv;
    r = top % divv;
    blink_period = q;
    blink_rem = r;
    return 1;
}
static u64 blink_div_u64(void) {
    u64 v = 0;
    int i;
    for (i = 0; i < blink_nd; i++) {
        if (v > (~0ULL) / 10ULL) return ~0ULL;
        v = v * 10ULL + (u64)blink_num[i];
    }
    if (v > (~0ULL) / 2ULL) return ~0ULL;
    return v * 2ULL;
}
static int blink_set_freq_str(const char *s) {
    char raw[96];
    const char *p;
    int i = 0, frac = -1, khz = 0, mhz = 0, saw = 0;
    skipsp(&s);
    if (!*s) return 0;
    while (s[i] && s[i] != ' ' && i < 95) {
        raw[i] = s[i];
        i++;
    }
    raw[i] = 0;
    copy_z(blink_freq_s, 96, raw);
    p = raw;
    blink_nd = 0;
    blink_frac = 0;
    while (*p) {
        char c = *p++;
        if (c >= '0' && c <= '9') {
            if (blink_nd >= BLINK_DIG) {
                last_ok = 0;
                eko("blink freq too many digits");
                return 0;
            }
            blink_num[blink_nd++] = (u8)(c - '0');
            saw = 1;
            if (frac >= 0) frac++;
        } else if (c == '.' && frac < 0) frac = 0;
        else if (c == 'h' || c == 'H') break;
        else if (c == 'k' || c == 'K') {
            khz = 1;
            break;
        } else if (c == 'm' || c == 'M') {
            mhz = 1;
            break;
        } else if (c == ' ') break;
        else return 0;
    }
    if (!saw) return 0;
    while (blink_nd > 1 && blink_num[0] == 0 && frac < 0) {
        int j;
        for (j = 0; j < blink_nd - 1; j++) blink_num[j] = blink_num[j + 1];
        blink_nd--;
    }
    blink_frac = frac > 0 ? frac : 0;
    if (khz && !blink_big_mul_u32(blink_num, &blink_nd, 1000)) return 0;
    if (mhz && !blink_big_mul_u32(blink_num, &blink_nd, 1000000)) return 0;
    return blink_recompute_period();
}
static void blink_advance(void) {
    u64 divv;
    if (!blink_on || blink_cmp_zero()) return;
    blink_phase = !blink_phase;
    blink_next += blink_period ? blink_period : 1ULL;
    divv = blink_div_u64();
    if (divv && divv != ~0ULL && blink_rem) {
        blink_err += blink_rem;
        if (blink_err >= divv) {
            blink_err -= divv;
            blink_next += 1ULL;
        }
    }
}
static void blink_poll(void) {
    u64 now;
    if (!blink_on) return;
    if (!tsc_hz) tsc_calibrate();
    now = rdtsc64();
    if (blink_next == 0) blink_next = now;
    while ((long long)(now - blink_next) >= 0) {
        blink_advance();
        if (blink_period == 0 && !blink_cmp_zero()) {
            blink_next = now + 1;
            break;
        }
        if (blink_period && (now - blink_next) > blink_period * 8ULL) {
            blink_next = now + blink_period;
            break;
        }
        now = rdtsc64();
    }
}
static u8 blink_attr_map(u8 attr) {
    if (!blink_on || !blink_phase) return attr;
    return (u8)(((attr & 0x0f) << 4) | ((attr >> 4) & 0x0f));
}
static void blink_draw_overlays(void) {
    int x;
    if (!blink_on) return;
    blink_poll();
    if (blink_mode & BLINK_MD_BANNER) {
        for (x = 0; x < COLS; x++) {
            volatile u16 *vga = (volatile u16 *)0xb8000;
            u16 cell = vga[x];
            u8 ch = (u8)(cell & 0xff);
            u8 at = (u8)(cell >> 8);
            if (blink_phase) at = theme_banner ? theme_banner : at;
            else at = (u8)((theme_bg << 4) | (theme_bg & 0x0f));
            vga[x] = (u16)(((u16)at << 8) | ch);
        }
    }
    if ((blink_mode & BLINK_MD_TEXT) && blink_text[0]) {
        int n = 0, start;
        while (blink_text[n]) n++;
        start = (COLS - n) / 2;
        if (start < 0) start = 0;
        for (x = 0; x < n && start + x < COLS; x++) {
            u8 at = blink_phase ? color : (u8)((theme_bg << 4) | (theme_bg & 0x0f));
            vga_cell(start + x, 22, blink_text[x], at);
        }
    }
    if (blink_mode & BLINK_MD_STATUS) {
        for (x = 0; x < COLS; x++) {
            volatile u16 *vga = (volatile u16 *)0xb8000;
            u16 cell = vga[23 * COLS + x];
            u8 ch = (u8)(cell & 0xff);
            u8 at = blink_attr_map((u8)(cell >> 8));
            vga[23 * COLS + x] = (u16)(((u16)at << 8) | ch);
        }
    }
}
static void cmd_blink(const char *rest) {
    char w1[32], w2[32], w3[32];
    const char *p = rest ? rest : "";
    unsigned mode;
    two_words(p, w1, 32, w2, 32);
    {
        const char *t = p;
        int k = 0;
        while (*t && *t != ' ') t++;
        while (*t == ' ') t++;
        while (*t && *t != ' ') t++;
        while (*t == ' ') t++;
        while (*t && *t != ' ' && k < 31) w3[k++] = *t++;
        w3[k] = 0;
    }
    if (!w1[0] || streq(w1, "status") || streq(w1, "show")) {
        if (!blink_on) eko("blink off");
        else {
            prints("blink ");
            eko(blink_freq_s);
            prints("phase ");
            eko(blink_phase ? "1" : "0");
            if (blink_mode & BLINK_MD_CURSOR) eko("mode cursor");
            if (blink_mode & BLINK_MD_SCREEN) eko("mode screen");
            if (blink_mode & BLINK_MD_BANNER) eko("mode banner");
            if (blink_mode & BLINK_MD_TEXT) {
                prints("mode text ");
                eko(blink_text);
            }
            if (blink_mode & BLINK_MD_STATUS) eko("mode status");
        }
        return;
    }
    if (streq(w1, "off") || streq(w1, "stop") || streq(w1, "0")) {
        blink_on = 0;
        blink_phase = 0;
        blink_persist = 0;
        blink_temp_grace = 0;
        theme_apply();
        view_draw();
        eko("blink off");
        return;
    }
    mode = blink_mode;
    if (streq(w1, "cursor") || streq(w1, "screen") || streq(w1, "banner") ||
        streq(w1, "text") || streq(w1, "status") || streq(w1, "all")) {
        char hzbuf[96];
        int persist = blink_rest_has_persist(p);
        if (streq(w1, "cursor")) mode = BLINK_MD_CURSOR;
        else if (streq(w1, "screen")) mode = BLINK_MD_SCREEN;
        else if (streq(w1, "banner")) mode = BLINK_MD_BANNER;
        else if (streq(w1, "status")) mode = BLINK_MD_STATUS;
        else if (streq(w1, "all")) mode = BLINK_MD_ALL;
        else if (streq(w1, "text")) {
            mode = BLINK_MD_TEXT;
            if (w2[0] && !((w2[0] >= '0' && w2[0] <= '9') || w2[0] == '.')) {
                const char *t = p;
                copy_z(blink_text, 64, w2);
                while (*t && *t != ' ') t++;
                while (*t == ' ') t++;
                while (*t && *t != ' ') t++;
                while (*t == ' ') t++;
                blink_freq_without_persist(hzbuf, 96, t[0] ? t : "1");
                if (!blink_set_freq_str(hzbuf[0] ? hzbuf : "1")) {
                    last_ok = 0;
                    eko("blink text MSG Hz [persist]");
                    return;
                }
                blink_mode = mode;
                blink_on = 1;
                blink_phase = 0;
                blink_next = rdtsc64();
                blink_err = 0;
                blink_set_persist_mode(persist);
                eko(persist ? "blink on persist" : "blink on temp");
                return;
            }
        }
        blink_freq_without_persist(hzbuf, 96, w2[0] ? w2 : "1");
        /* also strip persist from remaining line after mode */
        {
            const char *t = p;
            while (*t && *t != ' ') t++;
            while (*t == ' ') t++;
            blink_freq_without_persist(hzbuf, 96, t[0] ? t : (w2[0] ? w2 : "1"));
        }
        if (!blink_set_freq_str(hzbuf[0] ? hzbuf : "1")) {
            last_ok = 0;
            eko("blink MODE Hz [persist]");
            return;
        }
        blink_mode = mode;
        blink_on = 1;
        blink_phase = 0;
        blink_next = rdtsc64();
        blink_err = 0;
        blink_set_persist_mode(persist);
        eko(persist ? "blink on persist" : "blink on temp");
        return;
    }
    /* blink 12.5   blink 12.5hz   blink 1.5 khz [persist] */
    {
        char hzbuf[96];
        int persist = blink_rest_has_persist(p);
        blink_freq_without_persist(hzbuf, 96, p);
        if (!blink_set_freq_str(hzbuf)) {
            last_ok = 0;
            eko("blink Hz|kHz|off|… [persist]");
            return;
        }
        if (blink_cmp_zero()) {
            blink_on = 0;
            blink_persist = 0;
            eko("blink off");
            return;
        }
        blink_on = 1;
        blink_phase = 0;
        blink_next = rdtsc64();
        blink_err = 0;
        if (!(blink_mode & BLINK_MD_ALL)) blink_mode = BLINK_MD_ALL;
        blink_set_persist_mode(persist);
        eko(persist ? "blink on persist" : "blink on temp");
    }
}

static int blink_word_persist(const char *w) {
    /* only explicit persist words — default is never persistent */
    return streq(w, "persist") || streq(w, "persistent") || streq(w, "keep") ||
           streq(w, "sticky") || streq(w, "hold") || streq(w, "stay");
}
static int blink_rest_has_persist(const char *s) {
    char w[32];
    int i;
    if (!s) return 0;
    while (*s) {
        while (*s == ' ' || *s == '\t') s++;
        if (!*s) break;
        i = 0;
        while (*s && *s != ' ' && *s != '\t' && i < 31) w[i++] = *s++;
        w[i] = 0;
        if (blink_word_persist(w)) return 1;
    }
    return 0;
}
static void blink_freq_without_persist(char *dst, int cap, const char *s) {
    int n = 0, i;
    char w[32];
    if (!dst || cap < 2) return;
    dst[0] = 0;
    if (!s) return;
    while (*s) {
        while (*s == ' ' || *s == '\t') s++;
        if (!*s) break;
        i = 0;
        while (*s && *s != ' ' && *s != '\t' && i < 31) w[i++] = *s++;
        w[i] = 0;
        if (blink_word_persist(w)) continue;
        if (n && n + 1 < cap) dst[n++] = ' ';
        i = 0;
        while (w[i] && n + 1 < cap) dst[n++] = w[i++];
    }
    dst[n] = 0;
}
static void blink_set_persist_mode(int persist) {
    blink_persist = persist ? 1 : 0;
    /* no grace: without persist, shell clears as soon as this command finishes */
    blink_temp_grace = 0;
}
static void blink_autoclear(void) {
    if (blink_on && !blink_persist) {
        blink_on = 0;
        blink_phase = 0;
        blink_temp_grace = 0;
    }
}
/* monitor flicker <Hz> [persist] — temp unless persist/keep/sticky/hold/stay */
static void cmd_monitor(const char *rest) {
    char w1[32], w2[64], hzbuf[96];
    const char *p = rest ? rest : "";
    int persist;
    two_words(p, w1, 32, w2, 64);
    if (!w1[0] || streq(w1, "status") || streq(w1, "show")) {
        if (!blink_on) eko("monitor flicker off");
        else {
            prints("monitor flicker ");
            eko(blink_freq_s[0] ? blink_freq_s : "?");
            eko(blink_persist ? "persist" : "temp");
        }
        return;
    }
    if (streq(w1, "default") || streq(w1, "reset") || streq(w1, "normal")) {
        cmd_screen("default");
        return;
    }
    if (streq(w1, "flicker") || streq(w1, "rate") || streq(w1, "hz")) {
        const char *hz;
        const char *t = p;
        while (*t && *t != ' ') t++;
        while (*t == ' ') t++;
        hz = t;
        persist = blink_rest_has_persist(hz);
        blink_freq_without_persist(hzbuf, 96, hz);
        hz = hzbuf;
        if (!hz[0] || streq(hz, "off") || streq(hz, "0") || streq(hz, "stop")) {
            blink_on = 0;
            blink_phase = 0;
            blink_persist = 0;
            blink_temp_grace = 0;
            theme_apply();
            view_draw();
            eko("monitor flicker off");
            return;
        }
        if (!blink_set_freq_str(hz)) {
            last_ok = 0;
            eko("monitor flicker Hz [persist]");
            return;
        }
        if (blink_cmp_zero()) {
            blink_on = 0;
            blink_persist = 0;
            eko("monitor flicker off");
            return;
        }
        blink_mode = BLINK_MD_SCREEN;
        blink_on = 1;
        blink_phase = 0;
        blink_next = rdtsc64();
        blink_err = 0;
        blink_set_persist_mode(persist);
        prints("monitor flicker ");
        prints(blink_freq_s);
        eko(persist ? " persist" : " (not persistent — add persist)");
        return;
    }
    /* bare: monitor 0.1000000005 [persist] */
    persist = blink_rest_has_persist(p);
    blink_freq_without_persist(hzbuf, 96, p);
    if (blink_set_freq_str(hzbuf)) {
        if (blink_cmp_zero()) {
            blink_on = 0;
            blink_persist = 0;
            eko("monitor flicker off");
            return;
        }
        blink_mode = BLINK_MD_SCREEN;
        blink_on = 1;
        blink_phase = 0;
        blink_next = rdtsc64();
        blink_err = 0;
        blink_set_persist_mode(persist);
        prints("monitor flicker ");
        prints(blink_freq_s);
        eko(persist ? " persist" : " (not persistent — add persist)");
        return;
    }
    last_ok = 0;
    eko("monitor flicker Hz [persist]|off|default");
}
static void saver_note_input(void) {
    if (!tsc_hz) tsc_calibrate();
    saver_last_tsc = rdtsc64();
}
static void saver_paths_init(void) {
    if (saver_npaths > 0) return;
    copy_z(saver_paths[0], 96, "demos/saver");
    copy_z(saver_paths[1], 96, "demos");
    saver_npaths = 2;
    if (user_name[0]) {
        char home[96];
        user_path(home, 80, user_name, "saver");
        copy_z(saver_paths[saver_npaths++], 96, home);
        user_path(home, 80, user_name, 0);
        if (saver_npaths < SAVER_PATHS) copy_z(saver_paths[saver_npaths++], 96, home);
    }
}
/* Safe for machine user: no .., no /dev, only demos/ or own users/<you>/ unless admin. */
static int saver_path_safe(const char *path) {
    char home[80];
    const char *p = path;
    int i;
    if (!path || !path[0]) return 0;
    if (p[0] == '/') p++;
    for (i = 0; path[i]; i++) {
        if (path[i] == '.' && path[i + 1] == '.') return 0;
    }
    if (startswith(p, "dev/") || streq(p, "dev")) return 0;
    if (startswith(p, "demos/") || streq(p, "demos") || startswith(p, "demos")) return 1;
    if (user_name[0]) {
        user_path(home, 80, user_name, 0);
        if (startswith(p, home) || startswith(path, home)) return 1;
        if (startswith(p, "users/")) {
            /* users/<me>/… only for non-admin */
            const char *q = p + 6;
            int n = 0;
            while (user_name[n] && q[n] == user_name[n]) n++;
            if (!user_name[n] && (q[n] == 0 || q[n] == '/')) return 1;
            if (i_am_admin()) return 1;
            return 0;
        }
    }
    /* relative single name like cube.tpl — ok, resolved under search paths */
    for (i = 0; path[i]; i++)
        if (path[i] == '/') return i_am_admin() ? 1 : 0;
    return 1;
}
static int saver_find_named(const char *name, char *out, int cap) {
    char try[120];
    u32 n = 0;
    int i, j;
    const char *exts[] = {".tpl", ".tasm", ".png", "", 0};
    saver_paths_init();
    if (!name || !name[0] || !out || cap < 8) return 0;
    if (startswith(name, "demos/") || startswith(name, "users/")) {
        if (!saver_path_safe(name)) return 0;
        if (!ifs_stat(name, &n)) {
            copy_z(out, cap, name);
            return 1;
        }
        return 0;
    }
    for (i = 0; i < saver_npaths; i++) {
        for (j = 0; exts[j]; j++) {
            int k = 0;
            const char *a = saver_paths[i], *b = name, *e = exts[j];
            while (*a && k < 110) try[k++] = *a++;
            if (k && try[k - 1] != '/' && k < 110) try[k++] = '/';
            while (*b && k < 110) try[k++] = *b++;
            while (*e && k < 110) try[k++] = *e++;
            try[k] = 0;
            if (!saver_path_safe(try)) continue;
            if (!ifs_stat(try, &n)) {
                copy_z(out, cap, try);
                return 1;
            }
        }
    }
    return 0;
}
static unsigned saver_rnd(void) {
    static u32 s = 0xA5A5u;
    s = s * 1664525u + 1013904223u;
    return s;
}
static void saver_fill(u8 ch, u8 attr) {
    int y, x;
    for (y = 0; y < 25; y++)
        for (x = 0; x < COLS; x++) vga_cell(x, y, (char)ch, attr);
}
static void saver_put_center(int row, const char *s, u8 attr) {
    int n = 0, x;
    while (s[n]) n++;
    x = (COLS - n) / 2;
    if (x < 0) x = 0;
    while (*s && x < COLS) vga_cell(x++, row, *s++, attr);
}
static void saver_hint(void) {
    /* always visible exit cue on text savers */
    saver_put_center(24, " any key / Esc / Ctrl+Z = back ", 0x70);
}
static int saver_wait_frame(unsigned ms) {
    unsigned i;
    int c;
    for (i = 0; i < ms; i++) {
        unsigned j;
        for (j = 0; j < 800; j++) __asm__ volatile ("pause");
        c = getc_nb();
        if (ansi_st == 1) {
            unsigned cspin;
            for (cspin = 0; cspin < 20000 && ansi_st == 1; cspin++) {
                c = getc_nb();
                if (c > 0 || c == 27 || ansi_st != 1) break;
                __asm__ volatile ("pause");
            }
            if (ansi_st == 1) {
                ansi_st = 0;
                c = 27;
            }
        }
        /* consume exit key — do not push into the shell prompt */
        if (c == 26 || c == 27 || c == 3 || c > 0 || c == K_UP || c == K_DN ||
            c == K_LEFT || c == K_RIGHT || c == K_HOME || c == K_END || c == K_PGUP ||
            c == K_PGDN || c == K_DEL) {
            job_cancel_req = 0;
            return 1;
        }
        if (job_cancel_req) {
            job_cancel_req = 0;
            return 1;
        }
    }
    return 0;
}
static void saver_ascii_stars(void) {
    int i, x, y;
    u8 attr = color ? color : 0x0f;
    saver_fill(' ', (u8)((theme_bg << 4) | (theme_bg & 0x0f)));
    saver_hint();
    for (;;) {
        for (i = 0; i < 40; i++) {
            x = (int)(saver_rnd() % (unsigned)COLS);
            y = (int)(saver_rnd() % 24u);
            vga_cell(x, y, (saver_rnd() & 1) ? '*' : '.', attr);
        }
        saver_hint();
        if (saver_wait_frame(80u / (unsigned)(saver_speed < 1 ? 1 : saver_speed))) return;
        for (i = 0; i < 20; i++) {
            x = (int)(saver_rnd() % (unsigned)COLS);
            y = (int)(saver_rnd() % 24u);
            vga_cell(x, y, ' ', (u8)((theme_bg << 4) | (theme_bg & 0x0f)));
        }
    }
}
static void saver_ascii_matrix(void) {
    int cols[80];
    int x, step;
    for (x = 0; x < COLS; x++) cols[x] = (int)(saver_rnd() % 25u);
    for (;;) {
        saver_fill(' ', 0x00);
        for (x = 0; x < COLS; x++) {
            int y = cols[x];
            char ch = (char)('0' + (saver_rnd() % 10u));
            if (y >= 0 && y < 24) vga_cell(x, y, ch, 0x0a);
            if (y > 0 && y < 24) vga_cell(x, y - 1, (char)('A' + (saver_rnd() % 26u)), 0x02);
            cols[x]++;
            if (cols[x] > 25 + (int)(saver_rnd() % 10u)) cols[x] = -(int)(saver_rnd() % 8u);
        }
        saver_hint();
        step = 60u / (unsigned)(saver_speed < 1 ? 1 : saver_speed);
        if (saver_wait_frame(step ? step : 1)) return;
    }
}
static void saver_ascii_clock(void) {
    for (;;) {
        char line[40];
        int n = 0, sec, min, hour, day, mon, year, i;
        u8 bcd = (u8)cmos_read(0x0b);
        saver_fill(' ', 0x1f);
        if (bcd & 0x04) {
            sec = cmos_read(0);
            min = cmos_read(2);
            hour = cmos_read(4);
            day = cmos_read(7);
            mon = cmos_read(8);
            year = cmos_read(9);
        } else {
            sec = bcd_u(cmos_read(0));
            min = bcd_u(cmos_read(2));
            hour = bcd_u(cmos_read(4));
            day = bcd_u(cmos_read(7));
            mon = bcd_u(cmos_read(8));
            year = bcd_u(cmos_read(9));
        }
        put2(line, &n, 40, hour);
        line[n++] = ':';
        put2(line, &n, 40, min);
        line[n++] = ':';
        put2(line, &n, 40, sec);
        line[n] = 0;
        saver_put_center(10, line, 0x1e);
        n = 0;
        put2(line, &n, 40, year);
        line[n++] = '-';
        put2(line, &n, 40, mon);
        line[n++] = '-';
        put2(line, &n, 40, day);
        line[n] = 0;
        saver_put_center(12, line, 0x1f);
        saver_put_center(14, "infinit OS", 0x1b);
        saver_hint();
        (void)i;
        if (saver_wait_frame(200)) return;
    }
}
static void saver_ascii_bounce(void) {
    /* Text DVD-style: "infinit OS" — true corner ~1 in 1e6 (lifetime). */
    int x = 3, y = 3, dx = 1, dy = 1;
    const char *msg = " infinit OS ";
    int len = 12;
    unsigned frames = 0;
    u8 attr = 0x0e;
    u32 rnd = 0xC0FFEEu;
    for (;;) {
        int i, hit_x, hit_y;
        saver_fill(' ', 0x00);
        for (i = 0; i < len && x + i < COLS; i++) {
            char ch = msg[i];
            if (ch == ' ') continue;
            vga_cell(x + i, y, ch, attr);
        }
        saver_hint();
        if (saver_wait_frame(55u / (unsigned)(saver_speed < 1 ? 1 : saver_speed))) return;
        x += dx;
        y += dy;
        hit_x = (x <= 0 || x + len >= COLS);
        hit_y = (y <= 0 || y >= 23);
        if (hit_x && hit_y) {
            rnd = rnd * 1664525u + 1013904223u;
            if ((rnd % 1000000u) != 0) {
                if (rnd & 1) {
                    x -= dx;
                    hit_x = 0;
                } else {
                    y -= dy;
                    hit_y = 0;
                }
            } else {
                attr = 0x1f; /* flash on the rare corner */
            }
        }
        if (hit_x) dx = -dx;
        if (hit_y) dy = -dy;
        if ((++frames & 255u) == 0) {
            static const u8 cols[6] = {0x0e, 0x0b, 0x0a, 0x0d, 0x0c, 0x09};
            attr = cols[(frames >> 8) % 6u];
        }
    }
}
static void saver_ascii_banner(void) {
    const char *msg = "  ***  infinit OS 0.0003 Longview  —  press any key  ***  ";
    int len = 0, off = 0, i, x;
    while (msg[len]) len++;
    for (;;) {
        saver_fill(' ', 0x10);
        for (x = 0; x < COLS; x++) {
            i = (off + x) % len;
            vga_cell(x, 12, msg[i], 0x1f);
        }
        saver_hint();
        off = (off + 1) % len;
        if (saver_wait_frame(70u / (unsigned)(saver_speed < 1 ? 1 : saver_speed))) return;
    }
}
static void saver_run_ascii(void) {
    if (saver_ascii == 1) saver_ascii_matrix();
    else if (saver_ascii == 2) saver_ascii_clock();
    else if (saver_ascii == 3) saver_ascii_bounce();
    else if (saver_ascii == 4) saver_ascii_banner();
    else saver_ascii_stars();
}
static void saver_run(void) {
    int was_edit = editing;
    if (saver_busy) return;
    saver_busy = 1;
    editing = 0;
    job_cancel_req = 0;
    stop_run = 0;
    if (saver_mode == SAVER_PNG) {
        house_png(saver_file[0] ? saver_file : 0);
    } else if (saver_mode == SAVER_TPL) {
        /* run once — draw/png scripts already wait for a key */
        if (saver_file[0]) {
            if (run_script(saver_file) < 0) run_line(saver_file);
        } else {
            saver_fill(' ', 0x0f);
            saver_put_center(11, "screensaver tpl: set file", 0x0f);
            saver_hint();
            saver_wait_frame(5000);
        }
    } else if (saver_mode == SAVER_BLANK) {
        saver_fill(' ', 0x00);
        saver_hint();
        while (!saver_wait_frame(200)) {
            saver_hint();
        }
    } else {
        saver_run_ascii();
    }
    /* clean return to the machine prompt */
    job_cancel_req = 0;
    stop_run = 0;
    brk = 0;
    key_push = -1;
    ansi_st = 0;
    theme_apply();
    cls();
    tpl_banner();
    eko("screensaver exit — back");
    editing = was_edit;
    saver_busy = 0;
    saver_note_input();
    view_draw();
}
static void saver_show(void) {
    char b[16];
    eko(saver_idle_on ? "screensaver idle on" : "screensaver idle off");
    itoa_s(saver_after_sec, b);
    prints("after ");
    prints(b);
    eko(" sec");
    if (saver_mode == SAVER_TPL) eko("mode tpl");
    else if (saver_mode == SAVER_PNG) eko("mode png");
    else if (saver_mode == SAVER_BLANK) eko("mode blank");
    else eko("mode ascii");
    if (saver_mode == SAVER_ASCII) {
        if (saver_ascii == 1) eko("ascii matrix");
        else if (saver_ascii == 2) eko("ascii clock");
        else if (saver_ascii == 3) eko("ascii bounce");
        else if (saver_ascii == 4) eko("ascii banner");
        else eko("ascii stars");
    }
    prints("file ");
    eko(saver_file[0] ? saver_file : "(none)");
    itoa_s(saver_speed, b);
    prints("speed ");
    eko(b);
}
static void saver_build_cfg(char *o, int cap) {
    char n[16], a[16], s[16];
    int i = 0;
    const char *p;
    itoa_s(saver_after_sec, n);
    itoa_s(saver_ascii, a);
    itoa_s(saver_speed, s);
    o[0] = 0;
#define SA_APP(str) \
    do { \
        p = (str); \
        while (*p && i + 1 < cap) o[i++] = *p++; \
    } while (0)
    SA_APP("on ");
    SA_APP(saver_idle_on ? "1\n" : "0\n");
    SA_APP("after ");
    SA_APP(n);
    SA_APP("\nmode ");
    if (saver_mode == SAVER_TPL) SA_APP("tpl\n");
    else if (saver_mode == SAVER_PNG) SA_APP("png\n");
    else if (saver_mode == SAVER_BLANK) SA_APP("blank\n");
    else SA_APP("ascii\n");
    SA_APP("ascii ");
    SA_APP(a);
    SA_APP("\nspeed ");
    SA_APP(s);
    SA_APP("\nfile ");
    SA_APP(saver_file);
    SA_APP("\n");
    {
        int pi;
        saver_paths_init();
        for (pi = 0; pi < saver_npaths && i + 8 < cap; pi++) {
            SA_APP("path ");
            SA_APP(saver_paths[pi]);
            SA_APP("\n");
        }
    }
    o[i] = 0;
#undef SA_APP
}
static void saver_parse_cfg(const u8 *b, u32 n) {
    u32 at = 0;
    while (at < n) {
        char line[100], w1[24], w2[80];
        int k = 0;
        while (at < n && b[at] != '\n' && b[at] != '\r' && k < 99) line[k++] = (char)b[at++];
        if (at < n && (b[at] == '\n' || b[at] == '\r')) at++;
        line[k] = 0;
        two_words(line, w1, 24, w2, 80);
        if (!w1[0] || w1[0] == '#') continue;
        if (streq(w1, "on")) saver_idle_on = !(streq(w2, "0") || streq(w2, "off"));
        else if (streq(w1, "after") || streq(w1, "timeout") || streq(w1, "sec"))
            saver_after_sec = atoi_s(w2);
        else if (streq(w1, "mode")) {
            if (streq(w2, "tpl") || streq(w2, "script")) saver_mode = SAVER_TPL;
            else if (streq(w2, "png") || streq(w2, "image")) saver_mode = SAVER_PNG;
            else if (streq(w2, "blank") || streq(w2, "black")) saver_mode = SAVER_BLANK;
            else saver_mode = SAVER_ASCII;
        } else if (streq(w1, "ascii") || streq(w1, "style")) {
            if (streq(w2, "matrix")) saver_ascii = 1;
            else if (streq(w2, "clock")) saver_ascii = 2;
            else if (streq(w2, "bounce")) saver_ascii = 3;
            else if (streq(w2, "banner")) saver_ascii = 4;
            else if (w2[0] >= '0' && w2[0] <= '9') saver_ascii = atoi_s(w2);
            else saver_ascii = 0;
        } else if (streq(w1, "speed")) {
            saver_speed = atoi_s(w2);
            if (saver_speed < 1) saver_speed = 1;
            if (saver_speed > 10) saver_speed = 10;
        } else if (streq(w1, "file")) {
            copy_z(saver_file, 96, w2);
        } else if (streq(w1, "path")) {
            if (w2[0] && saver_path_safe(w2) && saver_npaths < SAVER_PATHS) {
                int pi, dup = 0;
                for (pi = 0; pi < saver_npaths; pi++)
                    if (streq(saver_paths[pi], w2)) dup = 1;
                if (!dup) copy_z(saver_paths[saver_npaths++], 96, w2);
            }
        }
    }
}
static int saver_save_cfg(void) {
    char body[240], path[96];
    saver_build_cfg(body, 240);
    if (!user_name[0]) {
        last_ok = 0;
        eko("login first");
        return 0;
    }
    user_path(path, 96, user_name, "saver.cfg");
    if (ifs_put(path, body) && ifs_put("saver.cfg", body)) {
        last_ok = 0;
        eko("screensaver save fail");
        return 0;
    }
    eko("screensaver settings saved");
    return 1;
}
static int saver_load_cfg(void) {
    char path[96];
    u8 b[256];
    u32 got = 0;
    int ok = 0;
    saver_npaths = 0;
    if (user_name[0]) {
        user_path(path, 96, user_name, "saver.cfg");
        if (!ifs_read(path, b, 255, &got) && got) {
            saver_parse_cfg(b, got);
            ok = 1;
        }
    }
    if (!ok && !ifs_read("saver.cfg", b, 255, &got) && got) {
        saver_parse_cfg(b, got);
        ok = 1;
    }
    if (!ok && !ifs_read("/saver.cfg", b, 255, &got) && got) {
        saver_parse_cfg(b, got);
        ok = 1;
    }
    if (saver_npaths < 1) saver_paths_init();
    return ok;
}
static void cmd_saver(const char *rest) {
    char w1[32], w2[80];
    const char *p = rest ? rest : "";
    two_words(p, w1, 32, w2, 80);
    if (!w1[0] || streq(w1, "status") || streq(w1, "show") || streq(w1, "settings")) {
        saver_show();
        return;
    }
    if (streq(w1, "now") || streq(w1, "run") || streq(w1, "start") || streq(w1, "test")) {
        saver_run();
        return;
    }
    if (streq(w1, "on") || streq(w1, "enable")) {
        saver_idle_on = 1;
        saver_note_input();
        eko("screensaver idle on");
        return;
    }
    if (streq(w1, "off") || streq(w1, "disable")) {
        saver_idle_on = 0;
        eko("screensaver idle off");
        return;
    }
    if (streq(w1, "after") || streq(w1, "timeout") || streq(w1, "sec") || streq(w1, "idle")) {
        int s = atoi_s(w2);
        if (s < 0) s = 0;
        if (s > 86400) s = 86400;
        saver_after_sec = s;
        saver_note_input();
        eko("ok");
        return;
    }
    if (streq(w1, "mode")) {
        if (streq(w2, "tpl") || streq(w2, "script")) saver_mode = SAVER_TPL;
        else if (streq(w2, "png") || streq(w2, "image")) saver_mode = SAVER_PNG;
        else if (streq(w2, "blank") || streq(w2, "black")) saver_mode = SAVER_BLANK;
        else if (streq(w2, "ascii") || streq(w2, "text")) saver_mode = SAVER_ASCII;
        else {
            last_ok = 0;
            eko("screensaver mode ascii|tpl|png|blank");
            return;
        }
        eko("ok");
        return;
    }
    if (streq(w1, "ascii") || streq(w1, "style")) {
        saver_mode = SAVER_ASCII;
        if (streq(w2, "matrix")) saver_ascii = 1;
        else if (streq(w2, "clock")) saver_ascii = 2;
        else if (streq(w2, "bounce") || streq(w2, "dvd") || streq(w2, "logo")) saver_ascii = 3;
        else if (streq(w2, "banner")) saver_ascii = 4;
        else if (streq(w2, "stars") || !w2[0]) saver_ascii = 0;
        else if (w2[0] >= '0' && w2[0] <= '9') saver_ascii = atoi_s(w2);
        else {
            last_ok = 0;
            eko("screensaver ascii stars|matrix|clock|bounce|dvd|banner");
            return;
        }
        eko("ok");
        return;
    }
    if (streq(w1, "file") || streq(w1, "set")) {
        const char *t = p;
        char resolved[96];
        while (*t && *t != ' ') t++;
        while (*t == ' ') t++;
        if (!t[0]) t = w2;
        if (t[0] && !saver_path_safe(t)) {
            last_ok = 0;
            eko("screensaver path not allowed");
            return;
        }
        if (t[0] && saver_find_named(t, resolved, 96)) copy_z(saver_file, 96, resolved);
        else copy_z(saver_file, 96, t);
        if (saver_file[0]) {
            int n = 0;
            while (saver_file[n]) n++;
            if (n > 4 && saver_file[n - 4] == '.' && saver_file[n - 3] == 'p' &&
                saver_file[n - 2] == 'n' && saver_file[n - 1] == 'g')
                saver_mode = SAVER_PNG;
            else if (n > 4 && saver_file[n - 4] == '.')
                saver_mode = SAVER_TPL;
        }
        eko(saver_file[0] ? saver_file : "file cleared");
        return;
    }
    if (streq(w1, "use") || streq(w1, "pick") || streq(w1, "select")) {
        char resolved[96];
        if (!w2[0] || !saver_find_named(w2, resolved, 96)) {
            last_ok = 0;
            eko("screensaver use NAME  (searches demos/saver paths)");
            return;
        }
        copy_z(saver_file, 96, resolved);
        {
            int n = 0;
            while (resolved[n]) n++;
            if (n > 4 && resolved[n - 3] == 'p' && resolved[n - 2] == 'n' && resolved[n - 1] == 'g')
                saver_mode = SAVER_PNG;
            else saver_mode = SAVER_TPL;
        }
        prints("use ");
        eko(resolved);
        return;
    }
    if (streq(w1, "list") || streq(w1, "ls")) {
        int i;
        char try[120];
        u32 n = 0;
        const char *known[] = {"cube", "pyramid", "ball", "dvd", "cube_float", "stars", 0};
        saver_paths_init();
        eko("screensaver paths:");
        for (i = 0; i < saver_npaths; i++) eko(saver_paths[i]);
        eko("known:");
        for (i = 0; known[i]; i++) {
            if (saver_find_named(known[i], try, 120)) {
                prints("  ");
                eko(try);
            }
        }
        (void)n;
        return;
    }
    if (streq(w1, "paths")) {
        int i;
        saver_paths_init();
        for (i = 0; i < saver_npaths; i++) eko(saver_paths[i]);
        return;
    }
    if (streq(w1, "add") || streq(w1, "path")) {
        const char *t = p;
        int i, dup = 0;
        while (*t && *t != ' ') t++;
        while (*t == ' ') t++;
        if (!t[0]) t = w2;
        if (!t[0] || !saver_path_safe(t)) {
            last_ok = 0;
            eko("screensaver add DIR  (demos/ or users/<you>/ only)");
            return;
        }
        saver_paths_init();
        for (i = 0; i < saver_npaths; i++)
            if (streq(saver_paths[i], t)) dup = 1;
        if (!dup) {
            if (saver_npaths >= SAVER_PATHS) {
                last_ok = 0;
                eko("screensaver paths full");
                return;
            }
            copy_z(saver_paths[saver_npaths++], 96, t);
        }
        eko("ok");
        return;
    }
    if (streq(w1, "delpath") || streq(w1, "rmpath")) {
        int i, j;
        saver_paths_init();
        for (i = 0; i < saver_npaths; i++) {
            if (streq(saver_paths[i], w2)) {
                for (j = i; j < saver_npaths - 1; j++)
                    copy_z(saver_paths[j], 96, saver_paths[j + 1]);
                saver_npaths--;
                eko("ok");
                return;
            }
        }
        last_ok = 0;
        eko("no path");
        return;
    }
    if (streq(w1, "cube") || streq(w1, "pyramid") || streq(w1, "pryamid") ||
        streq(w1, "ball") || streq(w1, "sphere") || streq(w1, "dvd") ||
        streq(w1, "logo") || streq(w1, "banner") || streq(w1, "cube_float") ||
        streq(w1, "float_cube")) {
        /* shortcut: saver cube|dvd|… → draw / tpl then return */
        char resolved[96], nm[32];
        char line[48];
        int n = 0;
        const char *q;
        if (streq(w1, "pryamid")) copy_z(nm, 32, "pyramid");
        else if (streq(w1, "sphere")) copy_z(nm, 32, "ball");
        else if (streq(w1, "logo") || streq(w1, "banner")) copy_z(nm, 32, "dvd");
        else if (streq(w1, "float_cube")) copy_z(nm, 32, "cube_float");
        else copy_z(nm, 32, w1);
        if (saver_find_named(nm, resolved, 96)) {
            copy_z(saver_file, 96, resolved);
            saver_mode = SAVER_TPL;
        }
        if (streq(nm, "dvd")) {
            q = "draw dvd";
            while (*q) line[n++] = *q++;
        } else if (streq(nm, "cube_float")) {
            q = "draw float cube";
            while (*q) line[n++] = *q++;
        } else {
            q = "draw int ";
            while (*q) line[n++] = *q++;
            q = nm;
            while (*q) line[n++] = *q++;
        }
        line[n] = 0;
        saver_busy = 1;
        job_cancel_req = 0;
        run_line(line);
        job_cancel_req = 0;
        stop_run = 0;
        key_push = -1;
        ansi_st = 0;
        theme_apply();
        cls();
        tpl_banner();
        eko("screensaver exit — back");
        saver_busy = 0;
        saver_note_input();
        view_draw();
        return;
    }
    if (streq(w1, "speed")) {
        saver_speed = atoi_s(w2);
        if (saver_speed < 1) saver_speed = 1;
        if (saver_speed > 10) saver_speed = 10;
        eko("ok");
        return;
    }
    if (streq(w1, "save") || streq(w1, "persist")) {
        saver_save_cfg();
        return;
    }
    if (streq(w1, "load")) {
        if (saver_load_cfg()) eko("screensaver loaded");
        else {
            last_ok = 0;
            eko("no saver.cfg");
        }
        return;
    }
    if (streq(w1, "help")) {
        eko("screensaver now|list|use NAME|add DIR|cube|pyramid|ball|dvd|cube_float");
        eko("screensaver on|off|after N|mode|ascii|file|speed|save|load");
        eko("screensaver ascii bounce|dvd  (text banner; corner is rare)");
        return;
    }
    last_ok = 0;
    eko("screensaver now|list|use|add|cube|pyramid|ball|dvd|cube_float|…");
}
static void cmd_screen(const char *rest) {
    char a[32], b[32];
    const char *p = rest ? rest : "";
    two_words(p, a, 32, b, 32);
    if (!a[0] || streq(a, "default") || streq(a, "reset") || streq(a, "normal") ||
        streq(a, "machine") || streq(a, "stock")) {
        blink_on = 0;
        blink_phase = 0;
        blink_persist = 0;
        blink_temp_grace = 0;
        blink_mode = BLINK_MD_ALL;
        blink_freq_s[0] = 0;
        theme_defaults();
        cls();
        tpl_banner();
        eko("screen default");
        return;
    }
    if (streq(a, "flicker")) {
        cmd_monitor(p);
        return;
    }
    if (streq(a, "saver") || streq(a, "screensaver") || streq(a, "ss")) {
        const char *t = p;
        while (*t && *t != ' ') t++;
        while (*t == ' ') t++;
        cmd_saver(t);
        return;
    }
    if (streq(a, "clear") || streq(a, "cls")) {
        cls();
        tpl_banner();
        return;
    }
    /* Text dump of the live VGA screen for remote / serial / TCP clients. */
    if (streq(a, "dump") || streq(a, "show") || streq(a, "text") || streq(a, "view") ||
        streq(a, "capture") || streq(a, "shot")) {
        volatile u16 *vga = (volatile u16 *)0xb8000;
        int y, x;
        eko("---DISPLAY---");
        for (y = 0; y < 25; y++) {
            char line[88];
            int n = 0;
            for (x = 0; x < COLS; x++) {
                char ch = (char)(vga[y * COLS + x] & 0xff);
                if (ch < 32 || ch > 126) ch = ' ';
                line[n++] = ch;
            }
            while (n > 0 && line[n - 1] == ' ') n--;
            line[n] = 0;
            eko(line);
        }
        eko("---END---");
        return;
    }
    last_ok = 0;
    eko("screen default|clear|dump|flicker|saver …");
}
static void cmd_kill(const char *rest) {
    (void)rest;
    job_cancel_req = 1;
    stop_run = 1;
    brk = 1;
    blink_on = 0;
    blink_phase = 0;
    eko("killed");
}

/* ---- calc: decimal-default expression engine (scale 1e9), cancel with ^Z / Esc ---- */
#define CALC_SCALE 1000000000LL
#define CALC_DIGS 9
static int calc_cancel;
static int calc_hard;
static const char *calc_p;
static int calc_err;

static int calc_poll_kill(void) {
    int c = getc_nb();
    if (c == 26) {
        /* Ctrl+Z — soft cancel */
        job_cancel_req = 1;
        calc_cancel = 1;
        return 1;
    }
    if (c == 27) {
        /* Esc — hard kill (also ends blink / loops) */
        job_cancel_req = 1;
        stop_run = 1;
        brk = 1;
        calc_cancel = 1;
        calc_hard = 1;
        blink_on = 0;
        return 1;
    }
    if (c > 0) key_push = c;
    if (job_cancel_req) {
        calc_cancel = 1;
        return 1;
    }
    return 0;
}
/* Strong symbol: long fmath runs poll Ctrl+Z / Esc the same way as calc. */
int fmath_should_cancel(void) {
    int c = getc_nb();
    if (c == 26 || c == 27) {
        job_cancel_req = 1;
        if (c == 27) {
            stop_run = 1;
            brk = 1;
            blink_on = 0;
        }
        return 1;
    }
    if (c > 0) key_push = c;
    return job_cancel_req != 0;
}
static void calc_skip(void) {
    while (*calc_p == ' ' || *calc_p == '\t') calc_p++;
}
static long long calc_parse_num(void) {
    long long w = 0, f = 0, place = CALC_SCALE / 10;
    int neg = 0, fd = 0;
    calc_skip();
    if (*calc_p == '+') calc_p++;
    if (*calc_p == '-') {
        neg = 1;
        calc_p++;
    }
    if (!((*calc_p >= '0' && *calc_p <= '9') || *calc_p == '.')) {
        calc_err = 1;
        return 0;
    }
    while (*calc_p >= '0' && *calc_p <= '9') {
        if (w > (9223372036854775807LL - 9) / 10) {
            /* keep consuming but saturate integer part — still exact frac path below */
            while (*calc_p >= '0' && *calc_p <= '9') calc_p++;
            break;
        }
        w = w * 10 + (*calc_p - '0');
        calc_p++;
    }
    if (*calc_p == '.') {
        calc_p++;
        while (*calc_p >= '0' && *calc_p <= '9') {
            if (fd < CALC_DIGS) {
                f += (*calc_p - '0') * place;
                place /= 10;
                fd++;
            }
            /* extra digits: keep reading so input is not truncated mid-token;
               value uses full CALC_DIGS (machine scale); leftover digits ignored
               only after scale capacity — string already consumed exactly. */
            calc_p++;
        }
    }
    w = w * CALC_SCALE + f;
    return neg ? -w : w;
}
static long long calc_expr(void);
static long long calc_from_ident(void) {
    char nm[32];
    int i = 0, id;
    calc_skip();
    if (!(((*calc_p >= 'A' && *calc_p <= 'Z') || (*calc_p >= 'a' && *calc_p <= 'z') ||
           *calc_p == '_' || *calc_p == '$'))) {
        calc_err = 1;
        return 0;
    }
    if (*calc_p == '$') calc_p++;
    while (((*calc_p >= 'A' && *calc_p <= 'Z') || (*calc_p >= 'a' && *calc_p <= 'z') ||
            (*calc_p >= '0' && *calc_p <= '9') || *calc_p == '_') &&
           i < 31) {
        nm[i++] = *calc_p++;
    }
    nm[i] = 0;
    if (streq(nm, "ans") || streq(nm, "pi")) {
        if (streq(nm, "pi")) return 3141592653LL; /* 3.141592653 * 1e9 */
    }
    id = vfind(nm, 0);
    if (id < 0) {
        /* bare number-like already handled; unknown ident */
        calc_err = 1;
        return 0;
    }
    return parse_fix(vtext[id]) * (CALC_SCALE / 1000);
}
static long long calc_mul_scale(long long a, long long b) {
    /* (a * b) / CALC_SCALE without __int128 when possible */
    long long a_hi = a / CALC_SCALE, a_lo = a % CALC_SCALE;
    long long b_hi = b / CALC_SCALE, b_lo = b % CALC_SCALE;
    long long r;
    r = a_hi * b_hi * CALC_SCALE;
    r += a_hi * b_lo;
    r += a_lo * b_hi;
    r += (a_lo * b_lo) / CALC_SCALE;
    return r;
}
static long long calc_div_scale(long long a, long long b) {
    /* (a * CALC_SCALE) / b  — exact to CALC_DIGS, cancel-aware */
    long long neg = 1, q, r, frac = 0;
    int i;
    if (!b) return 0;
    if (a < 0) {
        neg = -neg;
        a = -a;
    }
    if (b < 0) {
        neg = -neg;
        b = -b;
    }
    q = a / b;
    r = a % b;
    for (i = 0; i < CALC_DIGS; i++) {
        if (calc_poll_kill()) return 0;
        r *= 10;
        frac = frac * 10 + (r / b);
        r %= b;
    }
    return neg * (q * CALC_SCALE + frac);
}
static long long calc_pow_ll(long long base, long long exp_s) {
    long long r = CALC_SCALE;
    long long e = exp_s / CALC_SCALE;
    int i;
    if (e < 0) e = 0;
    if (e > 60) e = 60;
    for (i = 0; i < (int)e; i++) {
        if (calc_poll_kill()) return 0;
        r = calc_mul_scale(r, base);
    }
    return r;
}
static long long calc_primary(void) {
    long long v;
    calc_skip();
    if (calc_poll_kill()) return 0;
    if (*calc_p == '(') {
        calc_p++;
        v = calc_expr();
        calc_skip();
        if (*calc_p == ')') calc_p++;
        else calc_err = 1;
    } else if ((*calc_p >= '0' && *calc_p <= '9') || *calc_p == '.') {
        v = calc_parse_num();
    } else if ((*calc_p >= 'A' && *calc_p <= 'Z') || (*calc_p >= 'a' && *calc_p <= 'z') ||
               *calc_p == '_' || *calc_p == '$') {
        v = calc_from_ident();
    } else {
        calc_err = 1;
        return 0;
    }
    calc_skip();
    /* postfix % → /100 */
    if (*calc_p == '%') {
        calc_p++;
        v = v / 100;
        calc_skip();
        /* optional: 50% of 200 */
        if ((calc_p[0] == 'o' || calc_p[0] == 'O') && (calc_p[1] == 'f' || calc_p[1] == 'F') &&
            (calc_p[2] == ' ' || calc_p[2] == '\t' || calc_p[2] == 0 || calc_p[2] == '(')) {
            long long rhs;
            calc_p += 2;
            calc_skip();
            rhs = calc_primary();
            v = calc_mul_scale(v, rhs);
        }
    }
    return v;
}
static long long calc_unary(void) {
    calc_skip();
    if (*calc_p == '-') {
        calc_p++;
        return -calc_unary();
    }
    if (*calc_p == '+') {
        calc_p++;
        return calc_unary();
    }
    return calc_primary();
}
static long long calc_power(void) {
    long long v = calc_unary();
    calc_skip();
    while ((*calc_p == '*' && calc_p[1] == '*') || (*calc_p == '^' && calc_p[1] != '=')) {
        int xor_op = (*calc_p == '^' && calc_p[1] != '*');
        long long r;
        if (calc_p[0] == '*' && calc_p[1] == '*') calc_p += 2;
        else if (*calc_p == '^') {
            /* ^ as power in calc (xor only if word xor) */
            calc_p++;
            xor_op = 0;
        }
        (void)xor_op;
        calc_skip();
        r = calc_unary();
        if (calc_cancel) return 0;
        v = calc_pow_ll(v, r);
        calc_skip();
    }
    return v;
}
static long long calc_term(void) {
    long long v = calc_power();
    for (;;) {
        calc_skip();
        if (calc_poll_kill()) return 0;
        if (*calc_p == '*' && calc_p[1] != '*') {
            long long r;
            calc_p++;
            r = calc_power();
            v = calc_mul_scale(v, r);
        } else if (*calc_p == '/') {
            long long r;
            calc_p++;
            r = calc_power();
            if (!r) {
                calc_err = 2;
                return 0;
            }
            v = calc_div_scale(v, r);
        } else if ((calc_p[0] == 'm' || calc_p[0] == 'M') &&
                   (calc_p[1] == 'o' || calc_p[1] == 'O') &&
                   (calc_p[2] == 'd' || calc_p[2] == 'D') &&
                   (calc_p[3] == 0 || calc_p[3] == ' ' || calc_p[3] == '\t' ||
                    calc_p[3] == '(' || calc_p[3] == '-' || calc_p[3] == '+')) {
            long long r;
            calc_p += 3;
            r = calc_power();
            if (!r) {
                calc_err = 2;
                return 0;
            }
            v = v % r;
        } else break;
    }
    return v;
}
static long long calc_expr(void) {
    long long v = calc_term();
    for (;;) {
        calc_skip();
        if (calc_poll_kill()) return 0;
        if (*calc_p == '+') {
            calc_p++;
            v += calc_term();
        } else if (*calc_p == '-') {
            calc_p++;
            v -= calc_term();
        } else break;
    }
    return v;
}
static void calc_print(long long v) {
    char b[48];
    long long ip, fp;
    int n = 0, neg = 0, i, started;
    if (v < 0) {
        neg = 1;
        v = -v;
    }
    ip = v / CALC_SCALE;
    fp = v % CALC_SCALE;
    if (neg) b[n++] = '-';
    {
        char tmp[24];
        int k = 0;
        long long t = ip;
        if (t == 0) b[n++] = '0';
        else {
            while (t && k < 24) {
                tmp[k++] = (char)('0' + (t % 10));
                t /= 10;
            }
            while (k--) b[n++] = tmp[k];
        }
    }
    if (fp) {
        b[n++] = '.';
        {
            long long place = CALC_SCALE / 10;
            for (i = 0; i < CALC_DIGS; i++) {
                int d = (int)(fp / place);
                b[n++] = (char)('0' + d);
                fp %= place;
                place /= 10;
            }
        }
        /* trim trailing zeros */
        while (n > 0 && b[n - 1] == '0') n--;
        if (n > 0 && b[n - 1] == '.') n--;
    }
    b[n] = 0;
    eko(b);
    set_text("ans", b);
    (void)started;
}
static void cmd_calc(const char *rest) {
    long long v;
    const char *s = rest ? rest : "";
    skipsp(&s);
    if (!*s) {
        eko("calc EXPR   decimals default  ^Z cancel  Esc hard-kill");
        eko("  + - * / % ** ^  ( )  50%  50% of 200  $vars  ans");
        eko("  calc int EXPR   integer math");
        return;
    }
    if (startswith(s, "int ") || startswith(s, "math ")) {
        char b[16];
        int n;
        while (*s && *s != ' ') s++;
        skipsp(&s);
        n = eval_expr(s);
        itoa_s(n, b);
        eko(b);
        set_text("ans", b);
        return;
    }
    if (startswith(s, "fmath ")) {
        while (*s && *s != ' ') s++;
        skipsp(&s);
        cmd_fmath(s);
        return;
    }
    calc_cancel = 0;
    calc_hard = 0;
    calc_err = 0;
    calc_p = s;
    v = calc_expr();
    calc_skip();
    if (calc_cancel) {
        eko(calc_hard ? "calc hard-killed" : "calc cancelled");
        last_ok = 0;
        job_cancel_req = 0;
        return;
    }
    if (calc_err == 2) {
        last_ok = 0;
        eko("division by zero");
        return;
    }
    if (calc_err || *calc_p) {
        last_ok = 0;
        eko("calc syntax");
        return;
    }
    calc_print(v);
}
static void cmd_theme(const char *rest) {
    char w1[32], w2[32];
    const char *p = rest ? rest : "";
    two_words(p, w1, 32, w2, 32);
    if (!w1[0] || streq(w1, "show") || streq(w1, "status")) {
        theme_show();
        return;
    }
    if (streq(w1, "list") || streq(w1, "schemes") || streq(w1, "templates")) {
        eko("infinit (white on black)");
        eko("dopamine focus serotonin happy calm energy creative");
        eko("trust warmth night flow alert play rest clarity");
        eko("matrix paper invert mono");
        return;
    }
    if (streq(w1, "save")) {
        if (streq(w2, "system") || streq(w2, "global") || streq(w2, "os"))
            theme_save(1);
        else theme_save(0);
        return;
    }
    if (streq(w1, "load")) {
        if (streq(w2, "system") || streq(w2, "global") || streq(w2, "os")) {
            theme_defaults();
            if (!theme_load_path("/theme.cfg")) eko("no system theme");
            else eko("system theme loaded");
        } else if (streq(w2, "personal") || streq(w2, "user") || streq(w2, "me") || !w2[0]) {
            theme_load_session();
            eko("theme loaded");
        } else if (!theme_load_path(w2)) {
            last_ok = 0;
            eko("no theme file");
        } else eko("theme loaded");
        return;
    }
    if (streq(w1, "reset") || streq(w1, "default") || streq(w1, "infinit")) {
        theme_defaults();
        eko("template infinit");
        return;
    }
    if (streq(w1, "scheme") || streq(w1, "set") || streq(w1, "template")) {
        if (!theme_set_scheme(w2[0] ? w2 : "infinit")) {
            last_ok = 0;
            eko("template NAME");
            return;
        }
        eko(theme_name);
        return;
    }
    if (streq(w1, "ink") || streq(w1, "fg") || streq(w1, "color")) {
        u8 v;
        if (!parse_u8_col(w2, &v)) {
            last_ok = 0;
            eko("theme ink 0-15");
            return;
        }
        if (v > 15) {
            theme_fg = (u8)(v & 0x0f);
            theme_bg = (u8)((v >> 4) & 0x0f);
        } else theme_fg = v;
        copy_z(theme_name, 32, "custom");
        theme_apply();
        eko("ok");
        return;
    }
    if (streq(w1, "paper") || streq(w1, "bg")) {
        u8 v;
        if (!parse_u8_col(w2, &v)) {
            last_ok = 0;
            eko("theme paper 0-15");
            return;
        }
        theme_bg = (u8)(v & 0x0f);
        copy_z(theme_name, 32, "custom");
        theme_apply();
        eko("ok");
        return;
    }
    if (streq(w1, "banner")) {
        u8 v;
        if (!parse_u8_col(w2, &v)) {
            last_ok = 0;
            eko("theme banner N");
            return;
        }
        theme_banner = v;
        copy_z(theme_name, 32, "custom");
        eko("ok");
        return;
    }
    /* bare: theme green  OR  theme 10 */
    if (theme_set_scheme(w1)) {
        eko(theme_name);
        return;
    }
    {
        u8 v;
        if (parse_u8_col(w1, &v)) {
            if (v > 15) {
                theme_fg = (u8)(v & 0x0f);
                theme_bg = (u8)((v >> 4) & 0x0f);
            } else theme_fg = v;
            copy_z(theme_name, 32, "custom");
            theme_apply();
            eko("ok");
            return;
        }
    }
    last_ok = 0;
    eko("template NAME|save|load|list|show   (alias: theme scheme)");
}
static void prepare(void) {
    color = 0x0f;
    eko("booting");
    step("long mode");
    {
        extern u64 page_map_get_bytes(void);
        u64 pb = page_map_get_bytes();
        if (pb >= (1ULL << 30) && pb <= (512ULL << 30)) {
            unsigned gib = (unsigned)(pb >> 30);
            prints("  ok  page tables ");
            if (gib >= 100) putc((char)('0' + (gib / 100) % 10));
            if (gib >= 10) putc((char)('0' + (gib / 10) % 10));
            putc((char)('0' + gib % 10));
            eko(" GiB");
            boot_pause_ms(40);
        } else
            step("page tables");
    }
    step("serial 115200");
    ps2_init();
    step("ps/2 keyboard");
    tsc_calibrate();
    step("tsc timer");
    pmem_reset();
    pmem_on = 0;
    pmem_mode = 0;
    step("param manager");
    fmath_init();
    step("fmath arena");
    defaults_init();
    step("defaults");
    mail_init();
    step("infinitmail");
    repo_init();
    step("p2p repo");
    cable_init();
    step("cable link");
    sound_init();
    step("sound");
    step("tpl core");
    step("tasm");
    step("64-bit disk");
    ruby_nvol = storage_bringup();
    storage_up = 1;
    seed_os_files();
    tmpl_load();
    prompt_load();
    defaults_boot_load();
    account_load();
    mouse_init();
    if (mouse_pci()) step("pci usb");
    if (usb_kbd()) step("usb keyboard");
    else if (mouse_usb()) step("usb mouse");
    step("tty");
    color = 0x0f;
    eko("ready");
    /* Keep the ok-lines on screen. Login continues under this log. */
    boot_pause_ms(200);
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
/* Users are folders under /users/<name>/ with pass (+ optional admin marker). */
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
    int r;
    if (!name || !name[0] || !good_id(name)) return 0;
    user_path(path, 80, name, 0);
    r = ifs_stat(path, &n);
    return r == -2; /* directory */
}
static int user_read_pass(const char *name, char *out, int cap) {
    char path[96];
    u8 b[64];
    u32 got = 0;
    int i = 0;
    if (cap < 1) return 0;
    out[0] = 0;
    user_path(path, 96, name, "pass");
    if (ifs_read(path, b, 63, &got)) return 0;
    while (i < (int)got && b[i] != '\n' && b[i] != '\r' && i + 1 < cap) {
        out[i] = (char)b[i];
        i++;
    }
    out[i] = 0;
    return 1;
}
static int user_is_admin(const char *name) { return auth_is_admin(name); }
static int i_am_admin(void) { return auth_is_admin(user_name); }
static int i_am_root(void) { return auth_is_root(user_name); }
static int need_cap(const char *action) {
    if (auth_may(user_name, action)) return 0;
    last_ok = 0;
    eko("need permission");
    return 1;
}
static int need_admin(void) { return need_cap("admin"); }
static int need_root(void) {
    if (i_am_root()) return 0;
    last_ok = 0;
    eko("need root");
    return 1;
}
static int path_ends_theme(const char *path) {
    int n = 0;
    if (!path) return 0;
    while (path[n]) n++;
    if (n < 9) return 0;
    return path[n - 9] == 't' && path[n - 8] == 'h' && path[n - 7] == 'e' &&
           path[n - 6] == 'm' && path[n - 5] == 'e' && path[n - 4] == '.' &&
           path[n - 3] == 'c' && path[n - 2] == 'f' && path[n - 1] == 'g';
}
/* Personal theme.cfg is sacred: even admin may not delete another user's. */
static int is_foreign_personal_theme(const char *path) {
    char home[80];
    const char *p = path;
    int hl = 0;
    if (!path || !path[0] || !path_ends_theme(path)) return 0;
    if (p[0] == '/') p++;
    if (!startswith(p, "users/") && !streq(path, "theme.cfg") && !streq(p, "theme.cfg"))
        return 0;
    user_path(home, 80, user_name, 0);
    while (home[hl]) hl++;
    if (startswith(p, home) && (p[hl] == 0 || p[hl] == '/')) return 0;
    if (startswith(path, home) && (path[hl] == 0 || path[hl] == '/')) return 0;
    /* theme.cfg in someone else's folder, or relative theme while not in own home */
    if (streq(path, "theme.cfg") || streq(p, "theme.cfg")) {
        char cur[160];
        const char *c;
        ifs_path(cur, 160);
        c = cur[0] == '/' ? cur + 1 : cur;
        if (startswith(c, home) || startswith(cur, home)) return 0;
        if (startswith(c, "users/")) return 1;
        return 0;
    }
    return startswith(p, "users/");
}
/* Resolve shell path to absolute for visibility checks. */
static void resolve_abs(const char *in, char *out, int cap) {
    char cur[160];
    int n = 0, i = 0;
    if (cap < 2) return;
    if (!in) in = "";
    while (in[0] == ' ') in++;
    if (!in[0] || streq(in, ".") || streq(in, "./")) {
        ifs_path(out, cap);
        return;
    }
    if (in[0] == '/') {
        out[n++] = '/';
        i = 1;
        while (in[i] == '/') i++;
        while (in[i] && n + 1 < cap) {
            if (in[i] == '/' && out[n - 1] == '/') {
                i++;
                continue;
            }
            out[n++] = in[i++];
        }
        if (n > 1 && out[n - 1] == '/') n--;
        out[n] = 0;
        return;
    }
    ifs_path(cur, 160);
    while (cur[n] && n + 1 < cap) {
        out[n] = cur[n];
        n++;
    }
    if (n > 1 && out[n - 1] == '/') n--;
    if (n + 1 < cap) out[n++] = '/';
    while (in[i] && n + 1 < cap) out[n++] = in[i++];
    if (n > 1 && out[n - 1] == '/') n--;
    out[n] = 0;
}
static int may_see_path(const char *path) {
    char abs[160];
    if (!user_name[0]) return 0;
    resolve_abs(path && path[0] ? path : ".", abs, 160);
    return auth_may_see(user_name, abs);
}
static int need_see(const char *path) {
    if (may_see_path(path)) return 0;
    last_ok = 0;
    eko("need permission");
    return 1;
}
/* List only names the current user is allowed to see. */
static void list_visible(const char *path) {
    char abs[160], child[200], names[64][40];
    unsigned char isdir[64];
    int n, i, any = 0;
    resolve_abs(path && path[0] ? path : ".", abs, 160);
    if (!auth_may_see(user_name, abs)) {
        last_ok = 0;
        eko("need permission");
        return;
    }
    n = ifs_names(path && path[0] ? path : "", names, isdir, 64);
    if (n < 0) {
        last_ok = 0;
        eko("no file");
        return;
    }
    for (i = 0; i < n; i++) {
        int L = 0;
        while (abs[L] && L + 1 < 160) L++;
        if (L == 1 && abs[0] == '/') L = 0;
        if (L > 0) {
            int j = 0;
            while (j < L && j + 1 < 200) {
                child[j] = abs[j];
                j++;
            }
            if (j + 1 < 200) child[j++] = '/';
            {
                int k = 0;
                while (names[i][k] && j + 1 < 200) child[j++] = names[i][k++];
            }
            child[j] = 0;
        } else {
            child[0] = '/';
            {
                int j = 1, k = 0;
                while (names[i][k] && j + 1 < 200) child[j++] = names[i][k++];
                child[j] = 0;
            }
        }
        if (streq(names[i], "gov")) continue; /* legacy top-level; never list */
        if (!auth_may_see(user_name, child)) continue;
        prints(names[i]);
        if (isdir[i]) putc('/');
        putc('\n');
        any = 1;
    }
    (void)any;
}
/* Filter HomeDesk icon list in place; returns new count. */
static int hd_filter_visible(const char *view, char names[][40], unsigned char *isdir, int n) {
    char child[200];
    int i, w = 0;
    if (n < 1) return 0;
    for (i = 0; i < n; i++) {
        int L = 0, j, k;
        while (view[L]) L++;
        j = 0;
        if (L == 1 && view[0] == '/') {
            child[j++] = '/';
        } else {
            while (j < L && j + 1 < 200) {
                child[j] = view[j];
                j++;
            }
            if (j + 1 < 200) child[j++] = '/';
        }
        k = 0;
        while (names[i][k] && j + 1 < 200) child[j++] = names[i][k++];
        child[j] = 0;
        if (streq(names[i], "gov")) continue; /* legacy top-level; never list */
        if (!auth_may_see(user_name, child)) continue;
        if (w != i) {
            for (k = 0; k < 40; k++) names[w][k] = names[i][k];
            if (isdir) isdir[w] = isdir[i];
        }
        w++;
    }
    return w;
}
static int hd_names(const char *view, char names[][40], unsigned char *isdir, int max) {
    int n;
    if (!auth_may_see(user_name, view && view[0] ? view : "/")) return 0;
    n = ifs_names(view, names, isdir, max);
    if (n < 0) return 0;
    return hd_filter_visible(view, names, isdir, n);
}
static int may_del_path(const char *path) {
    char home[80], cur[160], abs[160];
    int i = 0;
    if (!path || !path[0]) return 0;
    if (auth_gov_shell_locked(path)) return 0; /* toggle log / open challenge */
    if (is_foreign_personal_theme(path)) return 0;
    resolve_abs(path, abs, 160);
    if (!auth_may_see(user_name, abs)) return 0;
    if (auth_may(user_name, "del_any") || i_am_admin()) return 1;
    user_path(home, 80, user_name, 0);
    /* Absolute-style under own home */
    if (startswith(path, home) || startswith(abs, home)) {
        int hl = 0;
        while (home[hl]) hl++;
        if (abs[hl] == 0 || abs[hl] == '/') return 1;
        if (path[hl] == 0 || path[hl] == '/') return 1;
    }
    /* Relative name with no slash: only if cwd is under home */
    while (path[i] && path[i] != '/') i++;
    if (path[i] == '/') return 0;
    ifs_path(cur, 160);
    if (startswith(cur, home)) return 1;
    return 0;
}
static int user_make(const char *name, const char *pass, int admin) {
    char path[96];
    if (!good_id(name) || streq(name, "users")) return 0;
    if (!pass || !pass[0]) pass = name;
    user_path(path, 96, name, 0);
    if (ifs_mkdir(path) && !user_exists(name)) return 0;
    if (auth_pass_set(name, pass)) return 0;
    if (admin || streq(name, "root")) {
        user_path(path, 96, name, "admin");
        ifs_put(path, "1\n");
    }
    return 1;
}
static void users_seed(void) {
    u32 n = 0;
    char path[96], pass[64];
    u8 b[96];
    u32 got = 0;
    char u[32], p[32];
    int at = 0;
    ifs_mkdir("/users");
    /* Only default account is root. Extra accounts come from `user add` only. */
    if (!user_exists("root")) {
        copy_z(u, 32, "root");
        copy_z(p, 32, "root");
        if (!ifs_read("account.cfg", b, 95, &got)) {
            while (at < (int)got) {
                char line[48], w1[16], w2[32];
                int k = 0;
                while (at < (int)got && b[at] != '\n' && k < 47) line[k++] = (char)b[at++];
                if (at < (int)got && b[at] == '\n') at++;
                line[k] = 0;
                two_words(line, w1, 16, w2, 32);
                /* account.cfg may set root's password only — never auto-create others. */
                if (streq(w1, "pass") && w2[0]) copy_z(p, 32, w2);
            }
            user_make("root", p[0] ? p : "root", 1);
        } else
            user_make("root", "root", 1);
    } else {
        user_path(path, 96, "root", "admin");
        if (ifs_stat(path, &n)) ifs_put(path, "1\n");
        if (!user_read_pass("root", pass, 64)) {
            /* Cosmic lock allows first seed only when pass file missing */
            auth_pass_set("root", "root");
        }
    }
}
static void account_factory(void) {
    copy_z(acct_user, 32, "root");
    copy_z(acct_pass, 32, "root");
}
static void account_load(void) {
    account_factory();
    users_seed();
    auth_init();
    user_read_pass("root", acct_pass, 32);
    copy_z(acct_user, 32, "root");
}
/* Login popup: account is listed unless users/<name>/hidden exists.
 * New users are visible by default; admin/root: user hide|show NAME. */
static int user_login_visible(const char *name) {
    char path[96];
    u32 n = 0;
    if (!name || !name[0]) return 0;
    if (!user_exists(name)) return 0;
    user_path(path, 96, name, "hidden");
    return ifs_stat(path, &n) != 0; /* missing file ⇒ listed */
}
/* Privilege for login order: root 3, admin 2, everyone else 1. */
static int user_priv_rank(const char *name) {
    if (!name || !name[0]) return 0;
    if (auth_is_root(name)) return 3;
    if (auth_is_admin(name)) return 2;
    return 1;
}
static int name_cmp(const char *a, const char *b) {
    int i = 0;
    if (!a) a = "";
    if (!b) b = "";
    while (a[i] && b[i] && a[i] == b[i]) i++;
    return (unsigned char)a[i] - (unsigned char)b[i];
}
static void login_list_users(void) {
    char names[64][40], ordered[64][40];
    unsigned char isdir[64];
    int n, i, m = 0, any = 0;
    n = ifs_names("/users", names, isdir, 64);
    if (n < 0) return;
    for (i = 0; i < n; i++) {
        int j, k;
        if (!isdir[i] || !names[i][0]) continue;
        if (!user_login_visible(names[i])) continue;
        /* Insert by privilege high→low; same rank A–Z. */
        for (j = 0; j < m; j++) {
            int ra = user_priv_rank(names[i]), rb = user_priv_rank(ordered[j]);
            if (ra > rb || (ra == rb && name_cmp(names[i], ordered[j]) < 0)) break;
        }
        for (k = m; k > j; k--) {
            int c;
            for (c = 0; c < 40; c++) ordered[k][c] = ordered[k - 1][c];
        }
        for (k = 0; k < 40; k++) ordered[j][k] = names[i][k];
        m++;
    }
    for (i = 0; i < m; i++) {
        if (any) prints(" | ");
        prints(ordered[i]);
        any = 1;
    }
    if (any) putc('\n');
}
/* Shell `users` / `user list` — same pipe list as login (optional hidden for admin). */
static void user_print_pipe_list(int show_hidden) {
    char names[64][40], ordered[64][40];
    unsigned char isdir[64], hid[64];
    int n, i, m = 0, any = 0;
    n = ifs_names("/users", names, isdir, 64);
    if (n < 0) {
        eko("no file");
        return;
    }
    for (i = 0; i < n; i++) {
        int j, k, vis;
        if (!isdir[i] || !names[i][0]) continue;
        vis = user_login_visible(names[i]);
        if (!vis && !show_hidden) continue;
        for (j = 0; j < m; j++) {
            int ra = user_priv_rank(names[i]), rb = user_priv_rank(ordered[j]);
            if (ra > rb || (ra == rb && name_cmp(names[i], ordered[j]) < 0)) break;
        }
        for (k = m; k > j; k--) {
            int c;
            for (c = 0; c < 40; c++) ordered[k][c] = ordered[k - 1][c];
            hid[k] = hid[k - 1];
        }
        for (k = 0; k < 40; k++) ordered[j][k] = names[i][k];
        hid[j] = vis ? 0 : 1;
        m++;
    }
    for (i = 0; i < m; i++) {
        if (any) prints(" | ");
        prints(ordered[i]);
        if (hid[i]) prints("*");
        any = 1;
    }
    if (any)
        putc('\n');
    else
        eko("no users");
}
static void login_tell(void) {
    color = 0x0f;
    prints("\n");
    prints("          infinit OS\n");
    prints("             0.0003\n");
    prints("            Longview\n");
    prints("\n");
    login_list_users();
}
static void set_user(const char *s) {
    char home[80];
    copy_z(user_name, 32, s);
    /* Shell start: root at filesystem /, everyone else in their main folder —
       same floor HomeDesk uses (admins keep their own home unless root). */
    if (auth_is_root(s)) {
        ifs_cd("/");
    } else {
        user_path(home, 80, s, 0);
        ifs_cd(home);
    }
    theme_load_session();
    saver_load_cfg();
    saver_note_input();
}
static void cmd_account(const char *rest) {
    /* Compat: account pass OLD NEW → hashed users/<me>/pass */
    char a[16], b[32], c[32];
    const char *p = rest ? rest : "";
    int i;
    a[0] = b[0] = c[0] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && *p != ' ' && i < 15) a[i++] = *p++;
    a[i] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && *p != ' ' && i < 31) b[i++] = *p++;
    b[i] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && *p != ' ' && i < 31) c[i++] = *p++;
    c[i] = 0;
    if (!a[0]) {
        prints("user ");
        eko(user_name[0] ? user_name : "-");
        if (i_am_admin()) eko("admin");
        eko("account pass OLD NEW");
        eko("user add|del|list   admin|unadmin");
        eko("permit who|grant|revoke|inherit   gov on|vote|tally");
        return;
    }
    if (streq(a, "pass")) {
        if (!b[0] || !c[0]) {
            last_ok = 0;
            eko("account pass OLD NEW");
            return;
        }
        if (!auth_pass_ok(user_name, b)) {
            last_ok = 0;
            eko("fail");
            return;
        }
        if (!auth_pass_strong(c)) {
            last_ok = 0;
            eko("pass weak (min 4)");
            return;
        }
        /* Root: cosmic lock — only after proving current password (just did). */
        if (auth_is_root(user_name)) auth_root_pass_allow_once();
        {
            int r = auth_pass_set(user_name, c);
            if (r == -11) {
                last_ok = 0;
                eko("root locked");
            } else if (r) {
                last_ok = 0;
                eko("save fail");
            } else eko("pass changed");
        }
        return;
    }
    last_ok = 0;
    eko("account pass OLD NEW");
}
static void cmd_user(const char *rest) {
    char a[16], b[32], c[32], path[96];
    const char *p = rest ? rest : "";
    int i;
    a[0] = b[0] = c[0] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && *p != ' ' && i < 15) a[i++] = *p++;
    a[i] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && *p != ' ' && i < 31) b[i++] = *p++;
    b[i] = 0;
    while (*p == ' ') p++;
    i = 0;
    while (*p && *p != ' ' && i < 31) c[i++] = *p++;
    c[i] = 0;
    if (!a[0] || streq(a, "who") || streq(a, "me")) {
        prints("user ");
        eko(user_name[0] ? user_name : "-");
        if (i_am_root()) eko("root");
        else if (i_am_admin()) eko("admin");
        return;
    }
    if (streq(a, "list") || streq(a, "ls")) {
        /* Same pipe list as login; admins see hidden names marked with *. */
        user_print_pipe_list(i_am_admin());
        return;
    }
    if (streq(a, "hide")) {
        if (need_admin()) return;
        if (!b[0] || !user_exists(b)) {
            last_ok = 0;
            eko("user hide name");
            return;
        }
        user_path(path, 96, b, "hidden");
        if (ifs_put(path, "1\n")) {
            last_ok = 0;
            eko("fail");
            return;
        }
        prints("hidden ");
        eko(b);
        return;
    }
    if (streq(a, "show") || streq(a, "unhide")) {
        if (need_admin()) return;
        if (!b[0] || !user_exists(b)) {
            last_ok = 0;
            eko("user show name");
            return;
        }
        user_path(path, 96, b, "hidden");
        ifs_del(path);
        prints("shown ");
        eko(b);
        return;
    }
    if (streq(a, "add") || streq(a, "new")) {
        if (need_cap("user_add")) return;
        if (!b[0] || !good_id(b)) {
            last_ok = 0;
            eko("user add name [pass]");
            return;
        }
        if (user_exists(b)) {
            last_ok = 0;
            eko("user exists");
            return;
        }
        if (!user_make(b, c[0] ? c : b, 0)) {
            last_ok = 0;
            eko("user add fail");
            return;
        }
        /* New accounts are login-visible by default (no hidden marker). */
        prints("user ");
        eko(b);
        return;
    }
    if (streq(a, "del") || streq(a, "delete") || streq(a, "rm")) {
        if (need_cap("user_del")) return;
        if (!b[0] || !good_id(b)) {
            last_ok = 0;
            eko("user del name");
            return;
        }
        if (streq(b, "root")) {
            last_ok = 0;
            eko("no del root");
            return;
        }
        if (!user_exists(b)) {
            last_ok = 0;
            eko("no user");
            return;
        }
        user_path(path, 96, b, "pass");
        ifs_del(path);
        user_path(path, 96, b, "admin");
        ifs_del(path);
        user_path(path, 96, b, "caps");
        ifs_del(path);
        user_path(path, 96, b, "inherit");
        ifs_del(path);
        user_path(path, 96, b, "hidden");
        ifs_del(path);
        user_path(path, 96, b, 0);
        if (ifs_del(path)) {
            last_ok = 0;
            eko("user del fail");
            return;
        }
        eko("ok");
        return;
    }
    if (streq(a, "admin")) {
        if (need_root()) return;
        if (!b[0] || !user_exists(b)) {
            last_ok = 0;
            eko("admin name");
            return;
        }
        if (auth_grant(user_name, b, "admin", 0)) {
            last_ok = 0;
            eko("fail");
            return;
        }
        prints("admin ");
        eko(b);
        return;
    }
    if (streq(a, "unadmin")) {
        if (need_root()) return;
        if (!b[0] || streq(b, "root")) {
            last_ok = 0;
            eko("unadmin name");
            return;
        }
        {
            int r = auth_revoke(user_name, b, "admin");
            if (r == -4) {
                last_ok = 0;
                eko("democracy blocks");
                eko("gov propose unadmin NAME   or gov off");
                return;
            }
            if (r) {
                last_ok = 0;
                eko("fail");
                return;
            }
        }
        prints("unadmin ");
        eko(b);
        return;
    }
    last_ok = 0;
    eko("user add|del|list|hide|show|admin|unadmin|who");
}
static void boot_menu(void) {
    int i, c = 0;
    eko("boot menu");
    eko("1 boot");
    eko("2 install  scan files");
    eko("3 install  first sector");
    for (i = 0; i < 4 && !c; i++) {
        int k = os_wait(1000);
        if (k) c = k;
    }
    if (c == '2' || c == 'f' || c == 'F') {
        ifs_format_files(1);
        if (ifs_format_cur()) eko("format kept");
        else eko("formatted");
        return;
    }
    if (c == '3' || c == 's' || c == 'S') {
        ifs_format_files(0);
        if (ifs_format_cur()) eko("format kept");
        else eko("formatted");
        return;
    }
    ifs_format_files(0);
    eko("boot");
}
static int login(void) {
    char u[64], p[64];
    int tries;
    color = 0x0f;
    users_seed();
    auth_init();
    login_tell();
    for (tries = 0; tries < 5; tries++) {
        if (readline(u, 63, 0, "user: ") < 0) {
            tries--;
            continue;
        }
        if (readline(p, 63, 1, "pass: ") < 0) {
            tries--;
            continue;
        }
        if (user_exists(u) && auth_pass_ok(u, p)) {
            set_user(u);
            return 1;
        }
        color = 0x0f;
        eko("fail");
        color = 0x0f;
    }
    eko("halt");
    return 0;
}

#define NTASK 4
#define TSLICE 8
#define SCHED_SLICE 4
struct os_task {
    int used;
    int state;
    int pc;
    int n;
    int period;
    int budget;
    unsigned release;
    char name[40];
    char path[80];
    char **src;
    int src_cap;
    struct tpl_pool pool;
};
static struct os_task os_tasks[NTASK];
static int sched_cur = -1;
static unsigned sched_now;
static int rr_at = -1;

static void task_bind(void) {
    int i;
    for (i = 0; i < NTASK; i++) {
        tpl_pool_init(&os_tasks[i].pool, TPL_TASK_BASE + (u64)i * TPL_TASK_BYTES, TPL_TASK_BYTES);
        os_tasks[i].src = 0;
        os_tasks[i].src_cap = 0;
        os_tasks[i].n = 0;
    }
}
static void task_clear(void) {
    int i;
    for (i = 0; i < NTASK; i++) {
        os_tasks[i].used = 0;
        os_tasks[i].state = 0;
        os_tasks[i].period = 0;
        os_tasks[i].pc = 0;
        os_tasks[i].n = 0;
        os_tasks[i].path[0] = 0;
        os_tasks[i].release = 0;
    }
    rr_at = -1;
    sched_cur = -1;
    fg_id = -1;
    last_job = -1;
    pause_arm = 0;
    job_detach_req = 0;
    job_cancel_req = 0;
}
static int task_slot(void) {
    int i, done = -1;
    for (i = 0; i < NTASK; i++) {
        if (!os_tasks[i].used) return i;
        /* State 5 is the HomeDesk shell. It is not a finished task. */
        if (os_tasks[i].state != 1 && os_tasks[i].state != 5 && done < 0) done = i;
    }
    return done;
}
static void task_base(const char *path, char *name) {
    int i = 0, cut = 0, k = 0;
    while (path[i]) {
        if (path[i] == '/') cut = i + 1;
        i++;
    }
    while (path[cut] && k < 39) name[k++] = path[cut++];
    name[k] = 0;
}
static int task_line(struct os_task *t) {
    char **saved = lines;
    int sn = nlines, scap = lines_cap, r = 0;
    struct tpl_pool *spool = line_pool;
    if (t->state != 1) return 0;
    if (t->pc >= t->n) {
        t->state = 3;
        return 0;
    }
    lines = t->src;
    nlines = t->n;
    lines_cap = t->src_cap;
    line_pool = &t->pool;
    if (lines[t->pc][0] == ':') t->pc++;
    else if (word_is(lines[t->pc], "list")) {
        int e = find_end(t->pc);
        t->pc = (e < t->n) ? e + 1 : t->n;
    } else if (word_is(lines[t->pc], "until") || word_is(lines[t->pc], "while")) {
        const char *p = lines[t->pc];
        const char *cl, *cr;
        int ln, block = 1;
        skipsp(&p);
        while (*p && *p != ' ') p++;
        skipsp(&p);
        if (cut_span(p, "then", &cl, &ln, &cr) || cut_span(p, "do", &cl, &ln, &cr)) block = 0;
        if (!block) {
            r = run_line(lines[t->pc]);
            if (r == -3) {
                t->state = 2;
                job_zapped = 1;
            } else if (r == -2 || r == -4) {
                /* stay on this line and keep the task */
            } else if (stop_run) {
                stop_run = 0;
                t->state = 3;
            } else if (r > 0 && r < t->n) t->pc = r;
            else t->pc++;
        } else {
            int e = find_end(t->pc);
            int lim = (e < t->n) ? e + 1 : t->n;
            r = run_range(t->pc, lim);
            if (r == -3) {
                t->state = 2;
                job_zapped = 1;
            } else if (r == -2 || r == -4) {
                /* restart this loop on the next slice */
            } else if (stop_run) {
                stop_run = 0;
                t->state = 3;
            } else t->pc = lim;
        }
    } else {
        r = run_line(lines[t->pc]);
        if (r == -3) {
            t->state = 2;
            job_zapped = 1;
        } else if (r == -2 || r == -4) {
            /* kernel preempted this line; the task did not yield */
        } else if (stop_run) {
            stop_run = 0;
            t->state = 3;
        } else if (r > 0 && r < t->n) t->pc = r;
        else t->pc++;
    }
    t->src = lines;
    t->n = nlines;
    t->src_cap = lines_cap;
    lines = saved;
    nlines = sn;
    lines_cap = scap;
    line_pool = spool;
    brk = 0;
    cont = 0;
    if (t->state == 1 && t->pc >= t->n) t->state = 3;
    if (r == -2) return 2;
    return 1;
}
static int sched_ready(int i) {
    struct os_task *t;
    if (i < 0 || i >= NTASK) return 0;
    t = &os_tasks[i];
    if (!t->used || t->state != 1) return 0;
    if (sched_rm && t->period > 0 && sched_now < t->release) return 0;
    return 1;
}
static int sched_higher(int me) {
    int i, mp;
    if (me < 0 || me >= NTASK) return 0;
    mp = os_tasks[me].period;
    for (i = 0; i < NTASK; i++) {
        int p;
        if (i == me || !sched_ready(i)) continue;
        p = os_tasks[i].period;
        if (mp == 0) {
            if (p > 0) return 1;
        } else if (p > 0 && p < mp) return 1;
    }
    return 0;
}
static int sched_hit(void) {
    struct os_task *t;
    if (sched_cur < 0 || sched_cur >= NTASK) return 0;
    t = &os_tasks[sched_cur];
    if (t->budget > 0) t->budget--;
    sched_now++;
    if (t->budget <= 0) return 1;
    if (sched_rm && sched_higher(sched_cur)) return 1;
    return 0;
}
static int sched_pick(void) {
    int i, k, best;
    if (solo_on) {
        if (sched_ready(fg_id)) return fg_id;
        return -1;
    }
    if (!sched_rm) {
        if (rr_at < 0) rr_at = NTASK - 1;
        for (k = 1; k <= NTASK; k++) {
            i = (rr_at + k) % NTASK;
            if (sched_ready(i)) {
                rr_at = i;
                return i;
            }
        }
        return -1;
    }
    best = -1;
    for (i = 0; i < NTASK; i++) {
        int p, bp;
        if (!sched_ready(i)) continue;
        if (best < 0) {
            best = i;
            continue;
        }
        p = os_tasks[i].period;
        bp = os_tasks[best].period;
        if (bp == 0 && p == 0) continue;
        if (bp == 0 || (p > 0 && p < bp) || (p == bp && i < best)) best = i;
    }
    return best;
}
static void run_slice(int id) {
    int guard = 0;
    if (id < 0 || id >= NTASK || os_tasks[id].state != 1) return;
    sched_cur = id;
    os_tasks[id].budget = SCHED_SLICE;
    while (os_tasks[id].state == 1 && os_tasks[id].budget > 0 && guard < SCHED_SLICE + 2) {
        int kind = task_line(&os_tasks[id]);
        guard++;
        if (kind == 0 || kind == 2) break;
        if (os_tasks[id].budget > 0) os_tasks[id].budget--;
        sched_now++;
        if (os_tasks[id].budget <= 0) break;
        if (sched_rm && sched_higher(id)) break;
    }
    if (os_tasks[id].used && os_tasks[id].state == 1 && sched_rm &&
        os_tasks[id].period > 0 && os_tasks[id].budget <= 0)
        os_tasks[id].release = sched_now + (unsigned)os_tasks[id].period;
    sched_cur = -1;
}
static int job_in_task(void) { return sched_cur >= 0; }
static int job_running(void) {
    int i;
    if (fg_id >= 0 && fg_id < NTASK && os_tasks[fg_id].used && os_tasks[fg_id].state == 1)
        return 1;
    for (i = 0; i < NTASK; i++)
        if (os_tasks[i].used && os_tasks[i].state == 1) return 1;
    return 0;
}
static void job_on_cancel(void) {
    int id = -1, i, mode;
    mode = list_rec || direct_rec || tasm_rec || loop_rec || install_rec || if_open || def_rec;
    list_rec = 0;
    direct_rec = 0;
    tasm_rec = 0;
    loop_rec = 0;
    install_rec = 0;
    if_open = 0;
    tasm_len = 0;
    tasm_left = 0;
    stop_run = 1;
    brk = 1;
    pause_arm = 0;
    job_cancel_req = 0;
    job_detach_req = 0;
    if (fg_id >= 0 && fg_id < NTASK) id = fg_id;
    else if (last_job >= 0 && last_job < NTASK && os_tasks[last_job].used &&
             (os_tasks[last_job].state == 1 || os_tasks[last_job].state == 4))
        id = last_job;
    else {
        for (i = NTASK - 1; i >= 0; i--) {
            if (os_tasks[i].used && (os_tasks[i].state == 1 || os_tasks[i].state == 4)) {
                id = i;
                break;
            }
        }
    }
    if (id >= 0) {
        os_tasks[id].state = 2;
        job_zapped = 1;
    }
    fg_id = -1;
    if (!job_in_task()) {
        stop_run = 0;
        brk = 0;
        cont = 0;
    }
    if (id >= 0 || mode || job_zapped) eko("cancelled");
    job_zapped = 0;
}
static void job_on_detach(void) {
    int i, id = -1;
    job_detach_req = 0;
    if (fg_id >= 0 && fg_id < NTASK && os_tasks[fg_id].used && os_tasks[fg_id].state == 1)
        id = fg_id;
    else {
        for (i = NTASK - 1; i >= 0; i--) {
            if (os_tasks[i].used && os_tasks[i].state == 1) {
                id = i;
                break;
            }
        }
    }
    fg_id = -1;
    if (id >= 0) {
        last_job = id;
        pause_arm = 1;
        eko("background");
        return;
    }
    pause_arm = 0;
}
static void job_on_pause(void) {
    int i, id = last_job;
    pause_arm = 0;
    if (id < 0 || id >= NTASK || !os_tasks[id].used || os_tasks[id].state != 1) {
        id = -1;
        for (i = NTASK - 1; i >= 0; i--) {
            if (os_tasks[i].used && os_tasks[i].state == 1) {
                id = i;
                break;
            }
        }
    }
    if (id >= 0) {
        os_tasks[id].state = 4;
        last_job = id;
        fg_id = -1;
        eko("paused");
        return;
    }
    eko("no job");
}
static void sched_once(void) {
    int id;
    if (sched_lock || list_rec || tasm_rec || direct_rec || loop_rec || def_rec) return;
    id = sched_pick();
    if (id < 0) {
        sched_now++;
        return;
    }
    sched_lock = 1;
    run_slice(id);
    sched_lock = 0;
}
static void sched_foreground(int id) {
    fg_id = id;
    last_job = id;
    job_detach_req = 0;
    job_cancel_req = 0;
    while (id >= 0 && id < NTASK && os_tasks[id].state == 1) {
        int c = getc_nb();
        int pick = id;
        if (c == 26) job_cancel_req = 1;
        else if (c == 3) job_detach_req = 1;
        else if (c > 0) key_push = c;
        if (job_cancel_req || os_tasks[id].state == 2) {
            if (os_tasks[id].state == 1) os_tasks[id].state = 2;
            fg_id = -1;
            last_job = id;
            job_cancel_req = 0;
            job_detach_req = 0;
            pause_arm = 0;
            stop_run = 0;
            job_zapped = 0;
            eko("cancelled");
            return;
        }
        if (job_detach_req) {
            fg_id = -1;
            last_job = id;
            pause_arm = 1;
            job_detach_req = 0;
            eko("background");
            return;
        }
        if (sched_rm) {
            int b = sched_pick();
            if (b >= 0) pick = b;
        }
        sched_lock = 1;
        run_slice(pick);
        sched_lock = 0;
    }
    fg_id = -1;
}
static void task_slice(int id, int n) {
    int i;
    if (id < 0 || id >= NTASK || os_tasks[id].state != 1) return;
    for (i = 0; i < n && os_tasks[id].state == 1; i++) task_line(&os_tasks[id]);
}
static void task_slice_all(void) {
    int i;
    if (list_rec || tasm_rec || direct_rec || loop_rec || def_rec) return;
    for (i = 0; i < NTASK; i++)
        if (os_tasks[i].used && os_tasks[i].state == 1) task_slice(i, TSLICE);
}
static int task_spawn(const char *path, const char *arg, int back) {
    u32 got = 0, sz = 0;
    int id, st, i;
    char spec[160];
    char *text;
    char **saved_lines;
    int saved_n, saved_cap;
    struct tpl_pool *saved_lp;
    if (!path || !path[0]) {
        eko("task file.tpl");
        return -1;
    }
    i = 0;
    while (path[i] && path[i] != ' ' && i < 159) {
        spec[i] = path[i];
        i++;
    }
    spec[i] = 0;
    st = ifs_stat(spec, &sz);
    if (st == -2) {
        eko("is a directory");
        return -1;
    }
    if (st && script_find(spec, spec, 160)) {
        eko("no file");
        return -1;
    }
    id = task_slot();
    if (id < 0) {
        eko("tasks full");
        return -1;
    }
    if (!os_tasks[id].pool.base) task_bind();
    os_tasks[id].pool.at = 0;
    os_tasks[id].src = 0;
    os_tasks[id].src_cap = 0;
    os_tasks[id].n = 0;
    os_tasks[id].pc = 0;
    text = script_load(spec, &got, &os_tasks[id].pool);
    if (!text) {
        eko(got == 0xffffffffu ? "memory full" : "Not a text file");
        return -1;
    }
    saved_lines = lines;
    saved_n = nlines;
    saved_cap = lines_cap;
    saved_lp = line_pool;
    lines = 0;
    nlines = 0;
    lines_cap = 0;
    line_pool = &os_tasks[id].pool;
    if (!adopt_text(text, got)) {
        lines = saved_lines;
        nlines = saved_n;
        lines_cap = saved_cap;
        line_pool = saved_lp;
        last_ok = 0;
        eko("memory full");
        return -1;
    }
    os_tasks[id].src = lines;
    os_tasks[id].n = nlines;
    os_tasks[id].src_cap = lines_cap;
    lines = saved_lines;
    nlines = saved_n;
    lines_cap = saved_cap;
    line_pool = saved_lp;
    task_base(spec, os_tasks[id].name);
    {
        int k = 0;
        while (spec[k] && k < 79) {
            os_tasks[id].path[k] = spec[k];
            k++;
        }
        os_tasks[id].path[k] = 0;
    }
    os_tasks[id].period = 20;
    os_tasks[id].budget = SCHED_SLICE;
    os_tasks[id].release = sched_now;
    os_tasks[id].used = 1;
    os_tasks[id].state = 1;
    stop_run = 0;
    if (arg && arg[0]) set_text("arg", arg);
    if (!back) sched_foreground(id);
    return id;
}
static void task_show(void) {
    int i, any = 0;
    for (i = 0; i < NTASK; i++) {
        char b[8];
        if (!os_tasks[i].used) continue;
        any = 1;
        itoa_s(i + 1, b);
        prints(b);
        putc(' ');
        if (os_tasks[i].state == 1) prints("run ");
        else if (os_tasks[i].state == 2) prints("halt ");
        else if (os_tasks[i].state == 4) prints("pause ");
        else if (os_tasks[i].state == 5) prints("shell ");
        else prints("done ");
        eko(os_tasks[i].name);
    }
    if (!any) eko("no tasks");
}
static int sh_task_id = -1;
static void sh_task_stop(void) {
    int id = sh_task_id;
    sh_task_id = -1;
    if (id < 0 || id >= NTASK) return;
    if (os_tasks[id].state == 5) {
        os_tasks[id].used = 0;
        os_tasks[id].state = 0;
        os_tasks[id].name[0] = 0;
        os_tasks[id].path[0] = 0;
    }
}
static void sh_task_start(void) {
    int id, k;
    char **src;
    int cap;
    struct tpl_pool pool;
    const char *nm = "shell";
    const char *pt = "homedesk-shell";
    sh_task_stop();
    id = task_slot();
    if (id < 0) return;
    src = os_tasks[id].src;
    cap = os_tasks[id].src_cap;
    pool = os_tasks[id].pool;
    mem_set(&os_tasks[id], 0, sizeof os_tasks[id]);
    os_tasks[id].src = src;
    os_tasks[id].src_cap = cap;
    os_tasks[id].pool = pool;
    os_tasks[id].used = 1;
    os_tasks[id].state = 5;
    k = 0;
    while (nm[k] && k < 39) {
        os_tasks[id].name[k] = nm[k];
        k++;
    }
    os_tasks[id].name[k] = 0;
    k = 0;
    while (pt[k] && k < 79) {
        os_tasks[id].path[k] = pt[k];
        k++;
    }
    os_tasks[id].path[k] = 0;
    sh_task_id = id;
}
static void task_hault(const char *rest) {
    int i, hit = 0;
    if (!rest || !rest[0]) {
        for (i = 0; i < NTASK; i++) {
            if (os_tasks[i].used && (os_tasks[i].state == 1 || os_tasks[i].state == 4)) {
                os_tasks[i].state = 2;
                hit = 1;
            }
        }
        eko(hit ? "halted" : "no tasks");
        return;
    }
    if (rest[0] >= '0' && rest[0] <= '9') {
        int id = atoi_s(rest) - 1;
        if (id < 0 || id >= NTASK || !os_tasks[id].used) {
            last_ok = 0;
            eko("no task");
            return;
        }
        os_tasks[id].state = 2;
        eko("halted");
        return;
    }
    for (i = 0; i < NTASK; i++) {
        if (os_tasks[i].used && streq(os_tasks[i].name, rest)) {
            os_tasks[i].state = 2;
            eko("halted");
            return;
        }
    }
    last_ok = 0;
    eko("no task");
}
static int cont_id(const char *w) {
    int i;
    if (!w || !w[0]) {
        if (last_job >= 0 && last_job < NTASK && os_tasks[last_job].used &&
            (os_tasks[last_job].state == 4 || os_tasks[last_job].state == 1))
            return last_job;
        for (i = 0; i < NTASK; i++)
            if (os_tasks[i].used && os_tasks[i].state == 4) return i;
        for (i = 0; i < NTASK; i++)
            if (os_tasks[i].used && os_tasks[i].state == 1) return i;
        return -1;
    }
    if (w[0] >= '0' && w[0] <= '9') {
        int id = atoi_s(w) - 1;
        if (id < 0 || id >= NTASK || !os_tasks[id].used) return -1;
        return id;
    }
    for (i = 0; i < NTASK; i++)
        if (os_tasks[i].used && streq(os_tasks[i].name, w)) return i;
    return -1;
}
static void cmd_cont(const char *rest) {
    char w1[40], w2[16];
    int id, back = 0, mode = 0;
    two_words(rest, w1, 40, w2, 16);
    if (streq(w1, "back") || streq(w1, "fg") || streq(w1, "front")) {
        mode = 1;
        back = streq(w1, "back");
        w1[0] = 0;
    }
    if (streq(w2, "back")) {
        mode = 1;
        back = 1;
    } else if (streq(w2, "fg") || streq(w2, "front")) {
        mode = 1;
        back = 0;
    }
    id = cont_id(w1);
    if (id < 0) {
        last_ok = 0;
        eko("no job");
        return;
    }
    if (os_tasks[id].state != 1 && os_tasks[id].state != 4) {
        last_ok = 0;
        eko("no job");
        return;
    }
    os_tasks[id].state = 1;
    os_tasks[id].release = sched_now;
    os_tasks[id].budget = SCHED_SLICE;
    last_job = id;
    pause_arm = 0;
    if (mode && back) {
        fg_id = -1;
        eko("background");
        return;
    }
    if (!mode) back = 0;
    (void)back;
    eko("foreground");
    sched_foreground(id);
}
static void cmd_prompt(const char *rest) {
    char w[16];
    const char *p = rest ? rest : "";
    int seen = 0, touch = 0;
    skipsp(&p);
    if (!*p || streq(p, "off") || streq(p, "plain")) {
        prompt_user = 0;
        prompt_dir = 0;
        eko(">");
        return;
    }
    while (*p) {
        int k = 0;
        while (*p && *p != ' ' && k < 15) w[k++] = *p++;
        w[k] = 0;
        while (*p == ' ') p++;
        if (!w[0]) break;
        seen = 1;
        if (streq(w, "user")) prompt_user = 1;
        else if (streq(w, "nouser")) prompt_user = 0;
        else if (streq(w, "dir") || streq(w, "path")) prompt_dir = 1;
        else if (streq(w, "nodir") || streq(w, "nopath")) prompt_dir = 0;
        else if (streq(w, "last")) {
            prompt_last = 1;
            touch = 1;
        } else if (streq(w, "nolast")) {
            prompt_last = 0;
            touch = 1;
        } else if (streq(w, "off") || streq(w, "plain")) {
            prompt_user = 0;
            prompt_dir = 0;
        } else {
            last_ok = 0;
            eko("prompt user dir last nolast");
            return;
        }
    }
    if (touch) prompt_save();
    if (!seen) eko(">");
    else if (touch) eko(prompt_last ? "last on" : "last off");
}
static void two_words(const char *s, char *a, int na, char *b, int nb) {
    int i = 0, j = 0;
    if (na > 0) a[0] = 0;
    if (nb > 0) b[0] = 0;
    if (!s) return;
    while (*s == ' ') s++;
    while (*s && *s != ' ' && i < na - 1) a[i++] = *s++;
    if (na > 0) a[i] = 0;
    while (*s == ' ') s++;
    while (*s && *s != ' ' && j < nb - 1) b[j++] = *s++;
    if (nb > 0) b[j] = 0;
}
static void schedule_show(void) {
    int i, any = 0;
    eko(sched_rm ? "rm on" : "rm off");
    for (i = 0; i < NTASK; i++) {
        char b[16], p[16];
        if (!os_tasks[i].used) continue;
        any = 1;
        itoa_s(i + 1, b);
        prints(b);
        putc(' ');
        if (os_tasks[i].state == 1) prints("run ");
        else if (os_tasks[i].state == 2) prints("halt ");
        else if (os_tasks[i].state == 5) prints("shell ");
        else prints("done ");
        prints(os_tasks[i].name);
        putc(' ');
        itoa_s(os_tasks[i].period, p);
        eko(p);
    }
    if (!any) eko("no tasks");
}
static void schedule_save(const char *name) {
    char body[512];
    int n = 0, i;
    if (!name || !name[0]) {
        last_ok = 0;
        eko("schedule save name");
        return;
    }
    body[n++] = 'r';
    body[n++] = 'm';
    body[n++] = ' ';
    body[n++] = sched_rm ? '1' : '0';
    body[n++] = '\n';
    for (i = 0; i < NTASK && n < 480; i++) {
        int k = 0;
        char num[16];
        if (!os_tasks[i].used || !os_tasks[i].path[0]) continue;
        while (os_tasks[i].path[k] && n < 470) body[n++] = os_tasks[i].path[k++];
        if (n < 500) body[n++] = ' ';
        itoa_s(os_tasks[i].period, num);
        k = 0;
        while (num[k] && n < 500) body[n++] = num[k++];
        if (n < 510) body[n++] = '\n';
    }
    body[n] = 0;
    if (ifs_put(name, body)) {
        last_ok = 0;
        eko("save fail");
    } else eko("saved");
}
static void schedule_restore(const char *name) {
    u8 *buf = (u8 *)0x500000UL;
    u32 got = 0;
    int rr, at = 0;
    if (!name || !name[0]) {
        last_ok = 0;
        eko("schedule restore name");
        return;
    }
    rr = ifs_read(name, buf, 4000, &got);
    if (rr) {
        last_ok = 0;
        eko("no file");
        return;
    }
    if (got > 511) got = 511;
    {
        char text[512];
        mem_copy(text, buf, got);
        text[got] = 0;
        task_clear();
        while (at < (int)got) {
        char line[120], w1[80], w2[16];
        int k = 0, id, per;
        while (at < (int)got && text[at] != '\n' && k < 119) line[k++] = text[at++];
        if (at < (int)got && text[at] == '\n') at++;
        line[k] = 0;
        if (!line[0]) continue;
        two_words(line, w1, 80, w2, 16);
        if (streq(w1, "rm")) {
            sched_rm = w2[0] && w2[0] != '0';
            continue;
        }
        if (!w1[0]) continue;
        per = w2[0] ? atoi_s(w2) : 20;
        if (per < 1) per = 1;
        id = task_spawn(w1, "", 1);
        if (id >= 0) {
            os_tasks[id].period = per;
            os_tasks[id].release = sched_now;
        }
        }
    }
    eko("restored");
}
static void cmd_schedule(const char *rest) {
    char w1[80], w2[16];
    int id, per;
    two_words(rest, w1, 80, w2, 16);
    if (!w1[0]) {
        schedule_show();
        return;
    }
    if (streq(w1, "save")) {
        schedule_save(w2);
        return;
    }
    if (streq(w1, "restore")) {
        schedule_restore(w2);
        return;
    }
    per = w2[0] ? atoi_s(w2) : 20;
    if (per < 1) per = 1;
    id = task_spawn(w1, "", 1);
    if (id < 0) {
        last_ok = 0;
        return;
    }
    os_tasks[id].period = per;
    os_tasks[id].release = sched_now;
    eko("ok");
}
static void cmd_recall(const char *rest) {
    if (!rest || !rest[0]) recall_on = !recall_on;
    else if (streq(rest, "on")) recall_on = 1;
    else if (streq(rest, "off")) recall_on = 0;
    else {
        last_ok = 0;
        eko("recall on");
        return;
    }
    eko(recall_on ? "recall on" : "recall off");
}
static void cmd_settings(const char *rest) {
    char w1[32], w2[32];
    int i;
    two_words(rest, w1, 32, w2, 32);
    if (!w1[0]) {
        eko(recall_on ? "recall on" : "recall off");
        eko(sched_rm ? "rm on" : "rm off");
        eko(prompt_last ? "last on" : "last off");
        prints("account ");
        eko(acct_user);
        prints("theme ");
        eko(theme_name);
        fmath_status();
        defaults_status();
        return;
    }
    if (streq(w1, "theme") || streq(w1, "scheme") || streq(w1, "color")) {
        const char *r = rest ? rest : "";
        while (*r && *r != ' ') r++;
        while (*r == ' ') r++;
        cmd_theme(r);
        return;
    }
    if (streq(w1, "fmath")) {
        const char *r = rest ? rest : "";
        while (*r && *r != ' ') r++;
        while (*r == ' ') r++;
        if (!*r) fmath_status();
        else if (fmath_cmd(r)) last_ok = 0;
        return;
    }
    if (streq(w1, "defaults") || streq(w1, "default") || streq(w1, "preset")) {
        const char *r = rest ? rest : "";
        while (*r && *r != ' ') r++;
        while (*r == ' ') r++;
        if (!*r) defaults_status();
        else if (defaults_cmd(r)) last_ok = 0;
        return;
    }
    if (streq(w1, "recall")) {
        cmd_recall(w2);
        return;
    }
    if (streq(w1, "rm")) {
        if (!w2[0]) sched_rm = !sched_rm;
        else if (streq(w2, "on")) sched_rm = 1;
        else if (streq(w2, "off")) sched_rm = 0;
        else {
            last_ok = 0;
            eko("settings rm on");
            return;
        }
        if (sched_rm) {
            for (i = 0; i < NTASK; i++) os_tasks[i].release = sched_now;
        }
        eko(sched_rm ? "rm on" : "rm off");
        return;
    }
    last_ok = 0;
    eko("settings");
}
static void direct_exec(void) {
    char one[MAXC];
    int i = 0;
    tasm_buf[tasm_len] = 0;
    while (tasm_buf[i]) {
        int k = 0;
        while (tasm_buf[i] && tasm_buf[i] != '\n' && k < MAXC - 1) one[k++] = tasm_buf[i++];
        if (tasm_buf[i] == '\n') i++;
        one[k] = 0;
        if (one[0]) run_line(one);
    }
}
static void loop_play(void) {
    int body_b = nlines;
    loop_rec = 0;
    for (;;) {
        int ok, r, c;
        c = getc_nb();
        if (c == 26) job_cancel_req = 1;
        else if (c == 3) job_detach_req = 1;
        else if (c > 0) key_push = c;
        if (job_cancel_req) {
            job_on_cancel();
            break;
        }
        if (job_detach_req) {
            job_detach_req = 0;
            break;
        }
        if (!loop_cond) break;
        ok = cond_true(loop_cond);
        if (loop_while) {
            if (!ok) break;
        } else if (ok) break;
        r = run_range(loop_from, body_b);
        if (r == -2 || r == -3 || r == -4) break;
        if (brk) {
            brk = 0;
            break;
        }
        if (halted || stop_run) break;
        if (sched_hit()) break;
    }
    nlines = loop_from;
    loop_depth = 0;
}
static void shell_take(const char *src) {
    const char *line = src ? src : "";
    if (!line[0]) return;
    if (def_rec) {
        int k = 0;
        if (streq(line, "home") || streq(line, "cancel")) {
            def_rec = 0;
            def_acc_len = 0;
            eko("def off");
            return;
        }
        if (word_is(line, "end")) {
            def_depth--;
            if (def_depth <= 0) {
                if (!def_acc) def_acc = tpl_strdup_p(tpl_pool, "");
                if (def_acc) def_acc[def_acc_len] = 0;
                def_rec = 0;
                def_set(def_hold, def_acc ? def_acc : "");
                def_acc_len = 0;
                return;
            }
        } else if (word_is(line, "until") || word_is(line, "while") ||
                   word_is(line, "list") || word_is(line, "tasm") ||
                   word_is(line, "for") || word_is(line, "fn") ||
                   word_is(line, "function") || word_is(line, "loop") ||
                   word_is(line, "def"))
            def_depth++;
        while (line[k]) k++;
        if (!def_acc_fit(def_acc_len + k + 2)) {
            last_ok = 0;
            eko("memory full");
            return;
        }
        k = 0;
        while (line[k]) def_acc[def_acc_len++] = line[k++];
        def_acc[def_acc_len++] = '\n';
        def_acc[def_acc_len] = 0;
        return;
    }
    if (list_rec) {
        int k = 0;
        if (streq(line, "home") || streq(line, "cancel")) {
            list_rec = 0;
            nlines = list_from;
            eko("list off");
            return;
        }
        if (word_is(line, "end")) {
            list_depth--;
            if (list_depth <= 0) {
                list_finish();
                return;
            }
        } else if (word_is(line, "until") || word_is(line, "while") ||
                   word_is(line, "list") || word_is(line, "tasm") ||
                   word_is(line, "direct"))
            list_depth++;
        if (!line_push_copy(line)) {
            last_ok = 0;
            eko("memory full");
        }
        return;
    }
    if (loop_rec) {
        int k = 0;
        if (streq(line, "home") || streq(line, "cancel")) {
            loop_rec = 0;
            nlines = loop_from;
            eko("loop off");
            return;
        }
        if (word_is(line, "end")) {
            loop_depth--;
            if (loop_depth <= 0) {
                loop_play();
                return;
            }
        } else if (word_is(line, "until") || word_is(line, "while") ||
                   word_is(line, "list") || word_is(line, "tasm") ||
                   word_is(line, "direct"))
            loop_depth++;
        if (!line_push_copy(line)) {
            last_ok = 0;
            eko("memory full");
        }
        return;
    }
    if (tasm_rec || direct_rec) {
        int was_direct = direct_rec;
        if (streq(line, "home") || streq(line, "cancel")) {
            tasm_rec = 0;
            direct_rec = 0;
            tasm_len = 0;
            tasm_left = 0;
            tasm_depth = 0;
            eko(was_direct ? "direct off" : "tasm off");
            return;
        }
        if (streq(line, "end")) {
            if (tasm_depth > 0) {
                int k = 0;
                tasm_depth--;
                while (line[k] && tasm_len < 4090) tasm_buf[tasm_len++] = line[k++];
                tasm_buf[tasm_len++] = '\n';
                return;
            }
            tasm_buf[tasm_len] = 0;
            tasm_rec = 0;
            direct_rec = 0;
            tasm_left = 0;
            tasm_depth = 0;
            if (was_direct) direct_exec();
            else tasm_run(tasm_buf);
            tasm_len = 0;
            return;
        }
        if (word_is(line, "for") || word_is(line, "loop") || word_is(line, "until") ||
            word_is(line, "fn") || word_is(line, "function"))
            tasm_depth++;
        {
            int k = 0;
            while (line[k] && tasm_len < 4090) tasm_buf[tasm_len++] = line[k++];
            tasm_buf[tasm_len++] = '\n';
        }
        if (tasm_left > 0) {
            tasm_left--;
            if (tasm_left == 0) {
                tasm_buf[tasm_len] = 0;
                tasm_rec = 0;
                direct_rec = 0;
                tasm_depth = 0;
                tasm_run(tasm_buf);
                tasm_len = 0;
            }
        }
        return;
    }
    if (install_rec) {
        if (streq(line, "end") || streq(line, "home") || streq(line, "cancel")) {
            install_rec = 0;
            eko("install off");
            return;
        }
        if (streq(line, "windows") || streq(line, "linux") ||
            streq(line, "bsd") || streq(line, "other")) {
            prints("delete ");
            prints(line);
            eko(" drive N");
            prints("keep leaves ");
            eko(line);
            ifs_part();
            return;
        }
        if (streq(line, "look") || streq(line, "delete") || startswith(line, "delete ") ||
            streq(line, "keep") || startswith(line, "keep ") ||
            streq(line, "drive") || startswith(line, "drive ")) {
            cmd_install(line);
            ifs_part();
            return;
        }
        stop_run = 0;
        run_line(line);
        ifs_part();
        return;
    }
    stop_run = 0;
    run_line(line);
    blink_autoclear();
    shell_side_poll(); /* after command — mail/repo/cable, no IFS gov poll */
}
static void shell_prompt(char *o, int cap) {
    int n = 0;
    char path[64];
    o[0] = 0;
    if (cap < 4) return;
    if (prompt_user && user_name[0]) app_s(o, &n, cap - 2, user_name);
    if (prompt_dir) {
        ifs_path(path, 64);
        if (n && n < cap - 2) o[n++] = ' ';
        app_s(o, &n, cap - 2, path);
    }
    if (n < cap - 2) o[n++] = '>';
    if (n < cap - 1) o[n++] = ' ';
    o[n] = 0;
}
static void tty(void) {
    static char *line;
    static int line_max;
    char pbuf[96];
    const char *pr;
    color = 0x0f;
    nvars = 0;
    nlists = 0;
    ndef = 0;
    halted = 0;
    tasm_rec = 0;
    direct_rec = 0;
    list_rec = 0;
    loop_rec = 0;
    if_open = 0;
    for (;;) {
        if (halted) {
            halted = 0;
            install_rec = 0;
            task_clear();
            polls_armed = 0;
            if (!login()) return;
            polls_armed = 1;
            color = 0x0f;
        }
        color = 0x0f;
        if (def_rec) pr = "def> ";
        else if (list_rec) pr = "list> ";
        else if (loop_rec) pr = "loop> ";
        else if (direct_rec) pr = "direct> ";
        else if (tasm_rec) pr = "tasm> ";
        else if (install_rec) pr = "install> ";
        else {
            shell_prompt(pbuf, 96);
            pr = pbuf;
        }
        sched_pump = 1;
        if (!line) {
            line = tpl_alloc_p(tpl_pool, 256);
            if (!line) {
                sched_pump = 0;
                eko("memory full");
                return;
            }
            line_max = 256;
            line[0] = 0;
        }
        rl_buf = line;
        rl_cap = line_max;
        if (readline(line, line_max, 0, pr) < 0) {
            line = rl_buf;
            line_max = rl_cap;
            sched_pump = 0;
            continue;
        }
        line = rl_buf;
        line_max = rl_cap;
        sched_pump = 0;
        if (prompt_last && line[0]) {
            log_text(pr);
            log_text(line);
            log_ch('\n');
        }
        if (!line[0]) continue;
        shell_take(line);
    }
}

void kmain(u64 drive) {
    (void)drive;
    /* Boot log paints on the VGA screen. storage_up stays 0 until disks
     * are ready, so the status line does not call IFS. step() pauses
     * without reading the keyboard. */
    storage_up = 0;
    polls_armed = 0;
    blink_on = 0;
    desk_on = 0;
    view_ok = 0;
    tpl_init();
    log_init();
    view_ok = 1;
    hist_init();
    clip_init();
    task_bind();
    serial_init();
    splash();
    prepare();
    view_ok = 1;
    desk_on = 0; /* login / shell status = "live"; homedesk turns desk on */
    view_draw();
    boot_menu();
    if (!login()) {
        for (;;) __asm__ volatile ("hlt");
    }
    polls_armed = 1; /* USB mouse / mail / gov polls safe after login */
    tty();
    for (;;) __asm__ volatile ("hlt");
}
