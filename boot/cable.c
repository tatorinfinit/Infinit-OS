/* Cable text link — 2–3 PCs over null-modem serial (male/COM cable).
   Optional "audio"/3.5mm mode uses the same UART when a 3.5mm↔serial
   adapter is on COM1/COM2 (true analog softmodem needs a codec).
   Port A = COM1 0x3F8, Port B = COM2 0x2F8 for a third machine / relay.
   No libc. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

void eko(const char *s);
void prints(const char *s);
void putc(char c);
void mem_set(void *d, u64 v, u64 n);
void os_fill(void);
void os_redraw(void);
void os_cell(int x, int y, int ch, int attr);
int os_wait(unsigned ms);
int os_input(const char *prompt, char *buf, int max);
void port_outb(unsigned short p, unsigned char v);
unsigned char port_inb(unsigned short p);

#define COM1 0x3f8
#define COM2 0x2f8

static int cable_on;
static int cable_relay;   /* COM1 ↔ COM2 for 3-PC star via middle box */
static int cable_mode;    /* 0=serial null-modem, 1=audio/3.5mm adapter on UART */
static u16 cable_port;    /* primary TX/RX port */
static char rx_line[160];
static int rx_n;

static void outb(u16 p, u8 v) { port_outb(p, v); }
static u8 inb(u16 p) { return port_inb(p); }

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

static void uart_init(u16 base) {
    outb(base + 1, 0);    /* no IRQ */
    outb(base + 3, 0x80); /* DLAB */
    outb(base + 0, 3);    /* divisor 3 → 38400 baud (good for null-modem cables) */
    outb(base + 1, 0);
    outb(base + 3, 3);    /* 8N1 */
    outb(base + 2, 0xc7); /* FIFO */
    outb(base + 4, 0x0b); /* OUT2|RTS|DTR */
}
static void uart_putc(u16 base, char c) {
    int i;
    for (i = 0; i < 20000; i++) {
        if (inb(base + 5) & 0x20) break;
        __asm__ volatile ("pause");
    }
    outb(base, (u8)c);
}
static int uart_getc_nb(u16 base) {
    u8 lsr = inb(base + 5);
    /* No UART on this port: the bus floats and every LSR bit reads 1.
     * DR (bit 0) never clears, so an open read loop never ends. That
     * froze the shell after the first command on a PC with only COM1. */
    if (lsr == 0xff) return -1;
    if (!(lsr & 1)) return -1;
    return (int)inb(base);
}
static void uart_write(u16 base, const char *s) {
    if (!s) return;
    while (*s) {
        if (*s == '\n') uart_putc(base, '\r');
        uart_putc(base, *s++);
    }
}

static void cable_send_raw(const char *s) {
    uart_write(cable_port, s);
    if (cable_relay && cable_port == COM1) uart_write(COM2, s);
    else if (cable_relay && cable_port == COM2) uart_write(COM1, s);
}
static void cable_send_msg(const char *who, const char *text) {
    char line[200];
    int n = 0;
    const char *s = "CABLE:";
    while (*s && n < 40) line[n++] = *s++;
    s = who && who[0] ? who : "peer";
    while (*s && n < 60) line[n++] = *s++;
    line[n++] = ':';
    line[n++] = ' ';
    s = text ? text : "";
    while (*s && n < 190) line[n++] = *s++;
    line[n++] = '\n';
    line[n] = 0;
    cable_send_raw(line);
}
static void cable_emit_local(const char *line) {
    if (startswith(line, "CABLE:")) {
        prints("< ");
        eko(line + 6);
    } else {
        prints("< ");
        eko(line);
    }
}
static void cable_poll_port(u16 base) {
    int c, n = 0;
    /* Cap a single poll. A stuck DR bit must not hold the shell. */
    while (n < 160 && (c = uart_getc_nb(base)) >= 0) {
        n++;
        if (c == '\r') continue;
        if (c == '\n') {
            rx_line[rx_n] = 0;
            if (rx_n) {
                cable_emit_local(rx_line);
                if (cable_relay) {
                    u16 other = (base == COM1) ? COM2 : COM1;
                    uart_write(other, rx_line);
                    uart_putc(other, '\n');
                }
            }
            rx_n = 0;
            continue;
        }
        if (c >= 32 && c < 127 && rx_n < 158) rx_line[rx_n++] = (char)c;
    }
}
void cable_poll(void) {
    if (!cable_on) return;
    cable_poll_port(COM1);
    cable_poll_port(COM2);
}

static void cable_chat(void) {
    char line[160];
    int c, n = 0;
    eko("cable chat  Esc quit  type and Enter");
    for (;;) {
        cable_poll();
        c = os_wait(30);
        if (c <= 0) continue;
        if (c == 27 || c == 3 || c == 26) break;
        if (c == '\n' || c == '\r') {
            line[n] = 0;
            if (n) {
                prints("> ");
                eko(line);
                cable_send_msg("me", line);
            }
            n = 0;
            continue;
        }
        if (c == '\b' || c == 8 || c == 127) {
            if (n) n--;
            continue;
        }
        if (c >= 32 && c < 127 && n < 158) line[n++] = (char)c;
    }
    eko("cable chat end");
}

int cable_cmd(const char *rest) {
    char a[24], b[80], c[80];
    const char *p = rest ? rest : "";
    int i;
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

    if (!a[0] || streq(a, "help") || streq(a, "status")) {
        eko("cable  (null-modem / COM text link)");
        prints("on ");
        eko(cable_on ? "yes" : "no");
        prints("mode ");
        eko(cable_mode ? "audio/3.5mm-adapter" : "serial");
        prints("port ");
        eko(cable_port == COM2 ? "com2" : "com1");
        prints("relay ");
        eko(cable_relay ? "on" : "off");
        eko("cable on|off|chat|send TEXT|port 1|2|relay on|off");
        eko("cable serial | cable audio   (3.5mm via serial adapter on COM)");
        eko("2 PCs: null-modem COM1↔COM1");
        eko("3 PCs: middle PC cable relay on  (COM1+COM2)");
        return 0;
    }
    if (streq(a, "on") || streq(a, "start")) {
        uart_init(COM1);
        uart_init(COM2);
        cable_on = 1;
        if (!cable_port) cable_port = COM1;
        cable_send_raw("CABLE:hello\n");
        eko(cable_mode ? "cable audio on (UART adapter)" : "cable serial on");
        return 0;
    }
    if (streq(a, "off") || streq(a, "stop")) {
        cable_on = 0;
        cable_relay = 0;
        eko("cable off");
        return 0;
    }
    if (streq(a, "serial") || streq(a, "com") || streq(a, "null") || streq(a, "modem")) {
        cable_mode = 0;
        uart_init(COM1);
        uart_init(COM2);
        cable_on = 1;
        cable_port = COM1;
        eko("cable serial  (null-modem / male COM cable)");
        return 0;
    }
    if (streq(a, "audio") || streq(a, "jack") || streq(a, "3.5") || streq(a, "aux") ||
        streq(a, "mauz") || streq(a, "male")) {
        cable_mode = 1;
        uart_init(COM1);
        uart_init(COM2);
        cable_on = 1;
        cable_port = COM1;
        eko("cable audio/3.5mm");
        eko("use a 3.5mm-to-serial adapter on COM, or null-modem");
        eko("(pure analog softmodem needs a sound codec — not in-kernel)");
        return 0;
    }
    if (streq(a, "port") || streq(a, "com")) {
        if (streq(b, "2") || streq(b, "com2") || streq(b, "b")) {
            cable_port = COM2;
            uart_init(COM2);
            eko("port com2");
        } else {
            cable_port = COM1;
            uart_init(COM1);
            eko("port com1");
        }
        cable_on = 1;
        return 0;
    }
    if (streq(a, "relay")) {
        if (streq(b, "off")) {
            cable_relay = 0;
            eko("relay off");
        } else {
            uart_init(COM1);
            uart_init(COM2);
            cable_on = 1;
            cable_relay = 1;
            eko("relay on  (COM1↔COM2 for 3 PCs)");
        }
        return 0;
    }
    if (streq(a, "send") || streq(a, "say") || streq(a, "tx")) {
        char text[160];
        int n = 0;
        if (!cable_on) {
            uart_init(COM1);
            uart_init(COM2);
            cable_on = 1;
            if (!cable_port) cable_port = COM1;
        }
        if (!b[0]) {
            if (os_input("cable> ", text, 160) < 0 || !text[0]) {
                eko("cable send TEXT");
                return -1;
            }
            cable_send_msg("me", text);
            eko("sent");
            return 0;
        }
        while (b[n] && n < 80) {
            text[n] = b[n];
            n++;
        }
        if (c[0] && n < 158) {
            text[n++] = ' ';
            i = 0;
            while (c[i] && n < 159) text[n++] = c[i++];
        }
        text[n] = 0;
        cable_send_msg("me", text);
        eko("sent");
        return 0;
    }
    if (streq(a, "chat") || streq(a, "talk")) {
        if (!cable_on) {
            uart_init(COM1);
            uart_init(COM2);
            cable_on = 1;
            if (!cable_port) cable_port = COM1;
        }
        cable_chat();
        return 0;
    }
    if (streq(a, "ping")) {
        if (!cable_on) {
            uart_init(COM1);
            uart_init(COM2);
            cable_on = 1;
        }
        cable_send_raw("CABLE:ping\n");
        eko("ping");
        return 0;
    }
    eko("cable help");
    return -1;
}
void cable_init(void) {
    cable_on = 0;
    cable_relay = 0;
    cable_mode = 0;
    cable_port = COM1;
    rx_n = 0;
    mem_set(rx_line, 0, sizeof rx_line);
}
