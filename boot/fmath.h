/* Infinit OS fmath — arbitrary-precision decimal engine.
   Numbers may be any digit length the arena can hold (trillion, googol, …).
   Memory is configurable at build time (-DFMATH_*) and at runtime (fmath …). */
#ifndef INFINIT_FMATH_H
#define INFINIT_FMATH_H

/* Build defaults (override with -D or make INF_FMATH_*). */
#ifndef FMATH_BASE
#define FMATH_BASE 0x04800000ul
#endif
#ifndef FMATH_BYTES
#define FMATH_BYTES (2ul * 1024ul * 1024ul) /* 2 MiB working arena */
#endif
#ifndef FMATH_MAX_DIGITS
#define FMATH_MAX_DIGITS 1000000 /* hard digit cap per value / width */
#endif
#ifndef FMATH_DIV_SIG
#define FMATH_DIV_SIG 40 /* default significant digits for non-terminating / */
#endif
#ifndef FMATH_CHUNK
#define FMATH_CHUNK (64ul * 1024ul) /* bump align / reserve step */
#endif
#ifndef FMATH_ANS_CAP
#define FMATH_ANS_CAP 64 /* chars stored into $ans (full print still streams) */
#endif

void fmath_init(void);
/* Handle shell rest after "fmath". Returns 0 on success, -1 on error. */
int fmath_cmd(const char *rest);
/* One-line status for settings / ruby. */
void fmath_status(void);
/* Evaluate expression only (no config words). Prints result. 0 ok, -1 fail. */
int fmath_eval(const char *expr);
/* Snapshot / restore for defaults presets (silent, no print). */
void fmath_get(unsigned long *pool, int *digits, int *divsig, int *mode, int *on);
void fmath_set(unsigned long pool, int digits, int divsig, int mode, int on);
void fmath_machine(void); /* build-time FMATH_* factory values */

#endif
