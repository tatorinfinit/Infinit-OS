/* Headphone / sound gate + PC speaker beeps. AC97 line-out unmute when present.
   Toggle with sound on|off (aliases: headphone). No libc. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

void port_outb(unsigned short p, unsigned char v);
unsigned char port_inb(unsigned short p);
void port_outw(unsigned short p, unsigned short v);
unsigned short port_inw(unsigned short p);
void port_outl(unsigned short p, unsigned int v);
unsigned int port_inl(unsigned short p);
void eko(const char *s);
void prints(const char *s);

static int sound_on = 1; /* default on — user can toggle off */
static u16 ac97_nam, ac97_nabm;
static int ac97_ok;

static void speaker_off(void) {
    port_outb(0x61, (unsigned char)(port_inb(0x61) & 0xfc));
}
static void speaker_on(void) {
    port_outb(0x61, (unsigned char)(port_inb(0x61) | 3));
}
static void pit_tone(unsigned hz) {
    u32 div;
    if (hz < 20) hz = 20;
    if (hz > 20000) hz = 20000;
    div = 1193182u / hz;
    port_outb(0x43, 0xb6);
    port_outb(0x42, (unsigned char)(div & 255));
    port_outb(0x42, (unsigned char)((div >> 8) & 255));
}
static void pause_ms(unsigned ms) {
    unsigned i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 800; j++)
            __asm__ volatile ("pause");
}

static int ac97_probe(void) {
    u8 bus, slot, fun;
    ac97_ok = 0;
    ac97_nam = ac97_nabm = 0;
    for (bus = 0; bus < 32 && !ac97_ok; bus++) {
        for (slot = 0; slot < 32 && !ac97_ok; slot++) {
            for (fun = 0; fun < 8; fun++) {
                u32 id, cls, b0, b1, cmd;
                port_outl(0xcf8, 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                                   ((u32)fun << 8));
                id = port_inl(0xcfc);
                if ((id & 0xffff) == 0xffff) continue;
                port_outl(0xcf8, 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                                   ((u32)fun << 8) | 0x08);
                cls = port_inl(0xcfc);
                if (((cls >> 24) & 255) != 0x04) continue;
                if (((cls >> 16) & 255) != 0x01) continue;
                port_outl(0xcf8, 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                                   ((u32)fun << 8) | 0x10);
                b0 = port_inl(0xcfc);
                port_outl(0xcf8, 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                                   ((u32)fun << 8) | 0x14);
                b1 = port_inl(0xcfc);
                if (!(b0 & 1) || !(b1 & 1)) continue;
                port_outl(0xcf8, 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                                   ((u32)fun << 8) | 0x04);
                cmd = port_inl(0xcfc);
                port_outl(0xcfc, cmd | 5);
                ac97_nam = (u16)(b0 & ~3u);
                ac97_nabm = (u16)(b1 & ~3u);
                ac97_ok = 1;
                break;
            }
        }
    }
    return ac97_ok ? 0 : -1;
}
static void ac97_headphone(int unmute) {
    if (!ac97_ok && ac97_probe()) return;
    if (!ac97_ok) return;
    /* Master 0x02, Headphone 0x04 — 0 = unmuted max-ish on many codecs */
    if (unmute) {
        port_outw((unsigned short)(ac97_nam + 0x02), 0x0000);
        port_outw((unsigned short)(ac97_nam + 0x04), 0x0000);
        port_outw((unsigned short)(ac97_nam + 0x18), 0x0808); /* PCM out */
    } else {
        port_outw((unsigned short)(ac97_nam + 0x02), 0x8000);
        port_outw((unsigned short)(ac97_nam + 0x04), 0x8000);
    }
}

int sound_get(void) { return sound_on; }
void sound_set(int on) {
    sound_on = on ? 1 : 0;
    if (!sound_on) {
        speaker_off();
        ac97_headphone(0);
    } else {
        ac97_headphone(1);
    }
}
void sound_beep(unsigned hz, unsigned ms) {
    if (!sound_on) return;
    if (!hz) hz = 880;
    if (!ms) ms = 120;
    if (ms > 5000) ms = 5000;
    pit_tone(hz);
    speaker_on();
    pause_ms(ms);
    speaker_off();
}
void sound_stop(void) {
    speaker_off();
    if (ac97_ok) {
        port_outb((unsigned short)(ac97_nabm + 0x1b), 0);
        port_outb((unsigned short)(ac97_nabm + 0x1b), 2);
    }
}
int sound_cmd(const char *rest) {
    const char *p = rest ? rest : "";
    char a[24];
    int i = 0;
    while (*p == ' ') p++;
    while (*p && *p != ' ' && i < 23) a[i++] = *p++;
    a[i] = 0;
    while (*p == ' ') p++;
    if (!a[0] || (a[0] == 's' && a[1] == 't')) { /* status / empty */
        prints("sound ");
        eko(sound_on ? "on" : "off");
        if (!ac97_probe()) eko("headphone ac97");
        else eko("speaker");
        eko("sound on|off|toggle|test   headphone on|off   beep [hz] [ms]");
        return 0;
    }
    if (a[0] == 'o' && a[1] == 'n' && a[2] == 0) {
        sound_set(1);
        eko("sound on");
        return 0;
    }
    if (a[0] == 'o' && a[1] == 'f' && a[2] == 'f' && a[3] == 0) {
        sound_set(0);
        eko("sound off");
        return 0;
    }
    if ((a[0] == 't' && a[1] == 'o' && a[2] == 'g') || (a[0] == 't' && a[1] == 'g')) {
        sound_set(!sound_on);
        eko(sound_on ? "sound on" : "sound off");
        return 0;
    }
    if ((a[0] == 't' && a[1] == 'e') || (a[0] == 'c' && a[1] == 'h')) { /* test / check */
        static const unsigned notes[] = {523, 587, 659, 698, 784, 880, 988, 1047};
        int i, was = sound_on;
        if (!sound_on) {
            sound_set(1);
            eko("sound on for test");
        }
        eko("sound test");
        if (!ac97_probe()) eko("ac97 headphone");
        else eko("pc speaker");
        for (i = 0; i < 8; i++) {
            sound_beep(notes[i], 140);
            pause_ms(40);
        }
        sound_beep(523, 80);
        pause_ms(30);
        sound_beep(659, 80);
        pause_ms(30);
        sound_beep(784, 200);
        eko("sound test done");
        if (!was) sound_set(0);
        return 0;
    }
    if (a[0] == 'b') { /* beep */
        unsigned hz = 880, ms = 120;
        unsigned v = 0;
        while (*p >= '0' && *p <= '9') v = v * 10 + (unsigned)(*p++ - '0');
        if (v) hz = v;
        while (*p == ' ') p++;
        v = 0;
        while (*p >= '0' && *p <= '9') v = v * 10 + (unsigned)(*p++ - '0');
        if (v) ms = v;
        sound_beep(hz, ms);
        return 0;
    }
    eko("sound on|off|toggle|test|beep");
    return -1;
}
void sound_init(void) {
    sound_on = 1;
    speaker_off();
    ac97_probe();
    if (ac97_ok) ac97_headphone(1);
}
