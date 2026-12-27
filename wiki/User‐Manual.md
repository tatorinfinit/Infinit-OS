> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# Infinit OS 0.0003 — System reference

**Version:** 0.0003 (`VERSION`: `infinit os 0.0003`)  
**ISO title:** `infinitos0.0003` (volume `INFINITOS0.0003`)  
**TPL help id:** `tpl 0.0003` (`help`)  
**Architecture:** 64-bit long mode, freestanding C and x86-64 assembly  
**Canonical path:** `docs/USER-MANUAL.md` (the repo-root `USER-MANUAL.md` is the same text)  
**License:** `LICENSE`

Describes the system **as implemented in this tree**. Speculative notes are marked **Guidance**.

## Finished build

The release you boot and hand out is already built:

| What | Path |
|------|------|
| DVD (ship this) | `dist/builds/0.0003/infinit-os-0.0003.iso` |
| USB image | `dist/builds/0.0003/infinit-os-0.0003.img` |
| Data disk | `dist/builds/0.0003/infinit-os-0.0003-data.img` |
| Pointer | `dist/CURRENT` |

Login is `root` / `root`. HomeDesk opens on `/backgrounds/infinit.png`. The boot image holds a 1014-sector kernel (the cap is 1024). The same three files are the GitHub release 0.0003.

Checked on that build: hard-disk boot and `infinit iso-boot` both reach `ready`, accept `root` / `root`, and `ruby` prints `os  infinit OS 0.0003`.

## Topic guides (code-level)

| Topic | Document |
|-------|----------|
| Networking, UDP hosts, repos, marts | [`guides/NETWORKING.md`](guides/NETWORKING.md) |
| HomeDesk desktop | [`guides/HOMEDESK.md`](guides/HOMEDESK.md) |
| TPL + TASM | [`guides/TPL-TASM.md`](guides/TPL-TASM.md) |
| InfinitMail | [`guides/INFINITMAIL.md`](guides/INFINITMAIL.md) |
| InfinitLink (remote) | [`guides/REMOTE.md`](guides/REMOTE.md) |
| Clank HTTP client | [`CLANK-MANUAL.md`](CLANK-MANUAL.md) |
| Tree / build layout | [`LAYOUT.md`](LAYOUT.md) |
| Build ISO / seed | [`BUILD-ISO.md`](BUILD-ISO.md) |

## Quick command map

```
Login:     root / root
Help:      help
Files:     dir   cd path   put f.txt text   open f.txt   del f.txt
Print:     eko hello   math 2 + 2
Script:    run hello.tpl
Assembler: tasm … end
Desktop:   homedesk          F9 = monitor restore
Net:       link on           clank example.com
Mail:      mail setup me infinit Me   mail on
Repos:      repo publish f    repo host on    repo join IP
Marts:     marts list        marts add NAME
Sound:     sound test
Leave:     logout            off (halt permission)
```

## Labels

| Label | Meaning |
|-------|---------|
| **As built** | Present in source |
| **Guidance** | Not a measured requirement |
| **Limit** | Soft or hard cap in code |

**Honesty:** TCP HTTP/HTTPS is **client-only**. InfinitMail, repos, and P2P sites **do** host UDP services (ports **7421**, **7422**, **7424**). There is no Unix syscall ABI, no IDT/IRQ-driven I/O (devices are polled), and no Linux userspace.

Tree map for humans: `docs/LAYOUT.md`.

---

# Part I — First Session

## Chapter 1. What it is

One disc. You log in and the prompt is `>`. The shell speaks TPL. tasm is on that same prompt. The disc also holds IFS2, AHCI, the RTL8139, InfinitMail, repos and sites, cable, sound, PNG, infhose, and draw. Sources are under `boot/`.

## Chapter 2. Build and run (QEMU)

```
./make
./infinit
```

**Newest kernel build:** open **`dist/CURRENT`** (or `dist/builds/NEWEST`). Right now that is **0.0003** → `dist/builds/0.0003/`.

Images land in **`dist/builds/<version>/`**. Pointers in a built tree: `dist/CURRENT`, `dist/latest`, `dist/images/current`, and `latest-build`.

| Invocation | Effect |
|------------|--------|
| `./infinit` / `./infinit window` | Windowed QEMU (HDD boot, AHCI) |
| `./infinit full` | Full screen |
| `./infinit iso-boot` | El Torito CD boot (`order=d`) — QEMU check of bare-metal DVD path |
| `./infinit cd` / `dvd` / `live` | Prefer CD boot order (HDD still attached) |
| `./infinit /path/to.img` | Custom OS image |
| `INF_SERIAL=1 ./infinit` | Headless serial (smoke: wait for `user:`) |
| `./infinit-gui` | GTK runner (ISO picker + data disk) |
| `./infinit-build` / `gui` | Build suite; ISO titled infinitos0.0003 |

`./make` (or `./infinit-build build`) writes:

| Output | Role |
|--------|------|
| `dist/builds/0.0003/infinit-os-0.0003.img` | Boot disk (~8 MiB) — **NEWEST KERNEL BUILD** / USB `dd` |
| `dist/builds/0.0003/…-data.img` / `.iso` | Data disk + El Torito ISO titled **infinitos0.0003** |
| `dist/CURRENT` | Plain-text pointer to newest (version + paths) |
| `dist/builds/NEWEST` | Version number (`0.0003`) |
| `dist/latest` | Symlink → `builds/0.0003` |
| `dist/builds/0.0001/` | Archived older builds |
| `dist/builds/0.0002/` | Reserved for 0.0002 |

Older and newer builds stay in separate folders under `dist/builds/`. `dist/images/` only holds shortcuts to the newest. ISO volume id `INFINITOS0.0003`. Boot disk embeds MBR (`TPB` + `0xAA55`, INT13 LBA + CHS fallback).

GUI run: `./infinit-gui` or Desktop **Infinit OS**. Build suite GUI: `./infinit-build gui`.

**Bare metal:** burn the `.iso` for DVD; for USB use `./write-usb /dev/sdX` (dd of the `.img`). Full map: [`guides/BOOT-GUIDE.md`](guides/BOOT-GUIDE.md), [`BUILD-ISO.md`](BUILD-ISO.md).

### Early boot (QEMU and bare metal)

`kmain` runs splash → `prepare()` → login. Boot steps print `ok …` then `ready` then `user:`.

- Splash and boot `step()` use **pause-only** delays (`boot_pause_ms`) so QEMU TCG does not hang polling USB/mail/IFS before they are initialized.
- VGA scroll/status stay off (`view_ok = 0`) until `prepare` finishes; serial still gets every boot line under `INF_SERIAL=1`.
- Login keys: `getc_nb` reads serial/PS/2 first; USB/mail/gov side polls start only **after login** (`polls_armed`) so the QEMU `user:` prompt accepts typing.
- **`boot/mbr.S` is unchanged** by these QEMU-safe kernel fixes — DVD/USB El Torito + CHS/LBA MBR stay the bare-metal path.

**Try this:** After `./make`, run `./infinit` (or `INF_SERIAL=1 ./infinit`), log in as `root`/`root`, type `ruby` and confirm it prints `infinit OS 0.0003`. Also try `./infinit iso-boot` for the CD path.

## Chapter 3. Login and users

Prompts: `user:` then `pass:` (password hidden). Five failures → `halt` (stops login loop).

Each account is a folder:

```
users/<name>/pass      H:<hex> hash (legacy plaintext upgraded on login)
users/<name>/admin     present ⇒ admin
users/<name>/caps      one action per line (optional param)
users/<name>/inherit   1 ⇒ admin inherits root-tier actions (root grants)
```

Default: **root** / **root** (always admin). This release seeds only that account. The login screen shows the OS name and version, then a pipe-separated account list ordered **highest privilege first** (`root` on a factory disk; `user hide name` removes one). On login, **root** lands at `/`; other users land in `/users/<name>`. Non-root users cannot list or open paths outside their home unless a higher-up grants `see`.

| Role | Powers |
|------|--------|
| **root** | Top of the tree. Login **only** with the root password (cosmic lock — not votable, not bypassable). When democracy is **off**, only root customizes permissions/users. |
| **admin / user** | Runtime powers from caps / admin marker. **Democracy on:** anyone may propose full customize (`grant USER *`, etc.) and the vote decides. **Democracy off:** permission changes are root-only (`vote required` / `need root` otherwise). |

Root’s password and account cannot be changed by democracy, inherit, grant, or any motion. Only `account pass OLD NEW` after proving `OLD` (and login itself) can touch it.

| Command | Effect |
|---------|--------|
| `logout` | Any signed-in user: return to login |
| `halt` / `quit` / `bye` | Needs `halt` permission (admin/root or granted) |
| `exit` | Needs `halt`; Esc confirms exit |
| `off` | Needs `halt`; print `off`, then `cli; hlt` forever (not ACPI power-off) |

| Command | Effect |
|---------|--------|
| `user` / `user who` | Current user and role |
| `user list` | List accounts (login-visible; admins also see `(hidden)`) |
| `user hide name` / `user show name` | Admin: hide/show name on the login user popup (new users are listed by default) |
| `user add name [pass]` / `adduser` | Create user (`user_add`); appears on login list unless later hidden |
| `user del name` / `deluser` | Remove user (`user_del`; not root); clears caps/inherit/hidden |
| `admin name` / `unadmin name` | Root only (`unadmin` may hit democracy shield) |
| `account pass OLD NEW` | Change own password (hashed; new pass min length 4) |
| `permit who` / `permit list [user]` | Show role + caps |
| `permit grant USER ACTION [param]` | Grant a capability (root, or admin with grant/inherit) |
| `permit grant USER see PATH\|\*` | Allow browse/open of that path (or everything with `*`); without this, non-root only sees their own `/users/<name>` |
| `permit revoke USER ACTION` | Revoke downward; democracy can block |
| `permit inherit USER on\|off` | Root: admin inherits root permissions |
| `gov on\|off` | Root: enable/disable smart democracy (each toggle is logged) |
| `gov log` | Show root account toggle ledger — who turned democracy on/off (uneditable below root) |
| `gov challenge` / `gov restore` | Public restore vote while democracy is **off** (separate from root) |
| `gov delithium on\|off` | Optional PQ-oriented ballot seals (Infinit delithium sponge) |
| `gov voter add\|del\|list USER` | Root enrolls voters |
| `gov propose ACTION TARGET [note]` | Open a vote (voters); rejects duplicate open elections |
| `gov propose restore democracy` | Same as `gov challenge` when democracy is off |
| `gov vote ID yes\|no` | Cast **one** locked ballot (no revote / no double count); works on open challenges even while democracy is off |
| `gov tally ID` | Optional manual close; usually **auto** when decided |

Democracy is optional and **interoperable** with classic `permit` / `admin` / `user` management. Both modes use the **same action words** (`admin`, `unadmin`, `grant`, `revoke`, `inherit`, `shield`, `unshield`).

- **No top-level `/gov` folder.** Account/permission state lives under root’s user tree (`/users/root/auth/…`). Toggle ledger: every `gov on` / `gov off` appends `on USER` / `off USER` there. Shell `put`/`del`/`ren` of that ledger is blocked for everyone below root. Open restore-challenge vote files are locked for **all** shell edits (auth-only) so root cannot erase the public challenge mid-vote.
- **Unjustified off:** turning democracy off auto-opens a **restore challenge** (`action restore` / `target democracy`). Enrolled voters may vote yes if they believe the off was not justified; a pass turns democracy back on and logs `on public`. Root may still `gov on` (challenge marked `superseded`). The public may also run `gov challenge` if needed.
- **Self-running:** when a motion is decided (absolute majority of electorate, everyone voted, or yes can no longer win), it **auto-tallies** — no babysitter.
- **Anti-fraud:** one ballot per voter per vote id; ballot lock under root’s auth tree; no second open election for the same action+target+note; delithium seals bind ballots when enabled.
- **Democracy off:** classic mode; shield files step aside. **On:** classic grant still works; shielded revoke steps aside until `unshield` / vote / `gov off`.
- **Delithium (option):** freestanding hash-based PQ-oriented seals (`boot/delithium.c`) against practical forgery and quantum search on short tags. Not a byte-identical NIST ML-DSA binary.

Legacy `account.cfg` is migrated into `users/` on first seed if present.

## Chapter 4. First commands

| Command | Effect |
|---------|--------|
| `help` | Prints `tpl 0.0003` and summary |
| `ruby` | OS / FS / screen / shell facts |
| `time` | Face + clock |
| `space` | Free space |
| `dir` / `ls` | List directory |
| `put note.txt hello` | Write a text file |
| `open note.txt` | Show text (or list a directory) |
| `cls` / `clear` / `paper` | Clear screen |
| `sound test` | Verify speaker/headphone path |

**Try this:** `put lab1.txt day-one` then `open lab1.txt` then `dir`.

---

# Part II — The Shell

## Chapter 5. Prompt, connectors, keys

### Prompt

Normal prompt: `>`.

| Command | Effect |
|---------|--------|
| `prompt user` / `nouser` | Show / hide user in prompt |
| `prompt dir` / `path` / `nodir` / `nopath` | Show / hide directory |
| `prompt last` / `nolast` | Keep / drop last line on screen (`prompt.cfg`) |
| `prompt off` / `plain` | Plain `>` |
| bare `prompt` | Reset to `>` |

### Connectors

Join commands on one line:

**Sequential:** `and`, `also`, `plus`, `but`, `yet`, `however`, `although`, `after`, `before`, `then`, `so`, `therefore`, `thus`, `because`, `do`

**Alternative:** `or`, `else`, `otherwise`, `nor`

```
dir and space
eko hi or eko bye
```

### Keys

| Key | Effect |
|-----|--------|
| Up / Down | Command history (always wired in `readline`) |
| PgUp / PgDn | Scroll shell log |
| Ctrl+Z | Cancel current job |
| Ctrl+C | Background job; copies when no job |
| p | Pause job when armed |
| Ctrl+X / Ctrl+V | Cut / paste on the line |

`keys` prints the built-in summary. `recall` / `settings` print recall status; history keys are not gated by that flag in code.

## Chapter 6. Files and directories

| Command | Effect |
|---------|--------|
| `dir` / `ls` | List (folders end with `/`) |
| `cd path` | Change directory |
| `cd` / `pwd` | Print path |
| `cd ..` | Parent |
| `mkdir name` | Make directory |
| `-dir` / `+dir` | Pop to parent / return |
| `open name` | Text file or directory; PNG opens as image |
| `put` / `write` | Create/overwrite text |
| `del name` | Delete (permission: admin any; user home only) |
| `ren` / `copy` / `move` | Rename / copy / move |
| `paste` | Paste buffer to a new file |
| `stat name` | Size in bytes |
| `space` | Free sectors |
| `alloc name bytes` | Create file of given size |
| `ted name` | Text editor |

`eko` / `echo` / `say` print (with `$var` expansion). They do not create files.

Open text files larger than **100000** bytes are refused (`File is large`).

**Try this:**
```
mkdir notes
cd notes
put a.txt alpha
put b.txt beta
dir
cd ..
```

## Chapter 7. Session utilities

| Command | Effect |
|---------|--------|
| `ruby` | System summary |
| `ruby search [local\|net\|both] query` | Disk and/or internet search (`find` alias; default both) |
| `time` … | Clock face; many format flags; `time set YYYY-MM-DD HH:MM:SS`; `time run CMD` (also from tasm) |
| `speed` / `bench` | Time a command (TSC; `digits`/`times`/`unit`/`avg`) |
| `param` / `pmem` | Param arena: `on`/`off`/`build`/`runtime`/`clear`/`status` |
| `ink n` / `color n` | Text ink 0–15 (or named scheme); `ink N save` keeps personal theme |
| `paper` / `paper n` | Clear screen, or set background 0–15 (`paper N save`) |
| `theme` / `scheme` | Persistent color scheme (personal + system); see below |
| `pipes` / `pipeline` | Connector limit messaging |
| `cls` / `clear` | Clear screen |
| `reset` | Clear vars, lists, defs, **tasks**, recording modes, param arena; reprint banner |
| `home` | Reset scroll / recording flags |
| `sleep n` | Sleep seconds (`ms`/`min`/`hour`/`us` units) |
| `rem …` | Comment |
| `go rest` | Run rest of line as a command |
| `input` | Read a line into a variable (TPL) |

### Color templates (persistent mind-effect schemes)

Named mood palettes. **`infinit`** is white text on black (OS identity). Apply with `theme`, `mood`, `feel`, `palette`, `scheme`, or `template <name>` (same names). Persist with `theme save` (personal) / `theme save system` (admin). Personal always wins on login.

| Command | Effect |
|---------|--------|
| `theme` / `mood` / `feel` / `palette` | Show current color template |
| `theme list` / `template colors` | List mind-effect templates |
| `theme dopamine` / `template dopamine` | Apply a template |
| `theme infinit` | White on black |
| `theme save` | Write `users/<you>/theme.cfg` |
| `theme save system` | Write `/theme.cfg` (**admin**) |
| `ink 14 save` / `paper 1 save` | Custom + save personal |

Note: bare `template` with no mood name still manages command-allow templates (`template run` / `allow` / …).

| Template | Feel (design intent) | Look |
|----------|----------------------|------|
| `infinit` | Identity / neutral | White on black |
| `dopamine` | Reward / salience | Amber on black |
| `focus` | Sustained attention | White on blue |
| `serotonin` | Calm / balance | Green on black |
| `happy` | Uplift | Yellow on blue |
| `calm` | Ease | Cyan on black |
| `energy` | Activation | Light red |
| `creative` | Associative | Magenta |
| `trust` | Safety / affiliation | Light blue |
| `warmth` | Comfort | Brown/amber |
| `night` | Evening / gentler | Dim amber |
| `flow` | Deep work | Cyan on blue |
| `alert` | Urgency | White on red |
| `play` | Spark | Yellow on magenta |
| `rest` | Quiet | Dark gray |
| `clarity` | Crisp | Bright white |

### Exact blink / monitor flicker (Hz · kHz)

No floating-point rounding: the frequency string is kept exactly; timing uses integer TSC + Bresenham remainder (no drift). Use inside `until` / `while` with `calc` / `fmath`.

```
monitor flicker 0.1000000005           # default: NOT persistent (stops when the command ends)
monitor flicker 0.1000000005 persist   # stays until off
monitor flicker off
screen default
blink 2.5hz persist
```

**Default is not persistent.** Only `persist` (or `keep` / `sticky` / `hold` / `stay`) keeps flicker running. `screen default` restores **infinit** and turns flicker off.

### Screensaver (ascii · tpl · png)

Command: **`screensaver`** (aliases: `saver`, `ss`).

Idle and/or manual. **Exit anytime:** any key, **Esc**, or **Ctrl+Z** — returns to the prompt (`screensaver exit — back`). Text savers show a bottom hint bar.

```
screensaver now
screensaver on|off
screensaver after 90
screensaver mode ascii|tpl|png|blank
screensaver ascii stars|matrix|clock|bounce|dvd|banner
screensaver file demos/hello.tpl
screensaver file pic.png
screensaver speed 3
screensaver save
screensaver load
screensaver now
```

| Setting | Meaning |
|---------|---------|
| `after N` | Idle seconds before auto-start (default 60) |
| `mode ascii` | Built-in text animations |
| `mode tpl` | Run a `.tpl` from `file` |
| `mode png` | Show PNG (`file` or built-in) |
| `mode blank` | Black screen |
| `speed 1..10` | Ascii animation speed |
| `save` / `load` | Personal `users/<you>/saver.cfg` |

**3D + impress savers** (any key exits):

```
screensaver cube
screensaver cube_float
screensaver pyramid
screensaver ball
screensaver dvd
draw int cube
draw float cube
draw dvd
draw drive
draw land
screensaver ascii bounce
screensaver ascii dvd
```

| Saver | Look |
|-------|------|
| `screensaver cube` | Spinning wireframe cube |
| `screensaver cube_float` | Smoother float cube |
| `screensaver dvd` | Floating **INFINIT OS** box (DVD-logo style); true corner ~once in a lifetime |
| `screensaver ascii bounce` | Text “infinit OS” bounce (same rare-corner rule) |

Files under `demos/saver/` (`dvd.tpl`, `cube.tpl`, `cube_float.tpl`, `pyramid.*`, `ball.*`, …). Manage safely:

```
screensaver list
screensaver use cube
screensaver add users/<you>/saver
screensaver paths
screensaver file demos/saver/cube.tpl
screensaver save
```

Search paths default to `demos/saver`, `demos`, and `users/<you>/saver`. Only **demos/** and **your** user folder are allowed (no `..`, no `/dev`); admins may add other `users/` paths. Put custom savers in `users/<you>/saver/` then `screensaver add` / `screensaver use`.

### calc (decimal equations)

```
calc 1.5 + 2.25 * 3
calc (10 + 2) ** 2
calc 50% of 200
calc 200 * 25%
calc int 2 + 2
calc fmath 1.5 * 2
```

Decimals are default (9 fractional places, integer scale — accurate, cancel-aware even if slow). Operators: `+ - * / ** ^ ( )`, postfix `%`, `50% of x`, `mod`, `$vars`, `ans`, `pi`. Result stored in `$ans`.

### Stop anything running

| Action | Effect |
|--------|--------|
| **Ctrl+Z** | Cancel calc / loop / job |
| **Esc** | Hard-kill (also stops flicker) |
| `kill` / `stop` / `abort` | Same hard stop from the prompt |

**Try this:** `monitor flicker 0.5` then `calc 2 ** 20` — press Ctrl+Z to cancel, or Esc to hard-kill. Then `screen default`.

### fmath — any-size decimal engine

`fmath` keeps exact decimals for `+ - * %` and integer `**` / `^`. A googol (`10 ** 100`) is fine. There is no time limit: work runs until it finishes, the arena is full, or you cancel (Ctrl+Z / Esc). Non-terminating `/` uses configurable significant digits (`fmath div N`). Integer exponents may be arbitrarily large (slow is OK). Fractional exponents need an integer exponent for exact `**` today.

| Command | Effect |
|---------|--------|
| `fmath EXPR` | Evaluate (prints full result; `$ans` keeps a short prefix) |
| `fmath status` | on/off, runtime\|build, pool used/max, digits, div |
| `fmath runtime` / `fmath build` | Memory mode (like `param`) |
| `fmath pool BYTES` | Cap the working arena within the build max |
| `fmath digits N` | Max digits per value / width |
| `fmath div N` | Significant digits for division |
| `fmath on\|off\|clear\|toggle` | Enable / wipe arena |

Build-time (host `./make`): `INF_FMATH_BYTES`, `INF_FMATH_DIGITS`, `INF_FMATH_DIV`, `INF_FMATH_BASE`, `INF_FMATH_CHUNK`. Default arena is 2 MiB at `0x04800000`, up to 1e6 digits, div sig 40. `settings` also prints fmath status; `settings fmath …` forwards to these knobs.

```
fmath 10 ** 100
fmath 12345678901234567890 * 98765432109876543210
fmath div 80
fmath 1 / 7
fmath pool 1048576
fmath status
```

Demo: `run demos/fmath_big.tpl`.

### defaults / preset — persistent command knobs

Save the current machine knobs (fmath pool/digits/div, param, prompt, recall, theme, sound, …) as a named preset, apply it, pin it across boots, or run one command under a preset then restore.

| Command | Effect |
|---------|--------|
| `defaults` / `preset` | Show active + boot preset |
| `defaults save NAME` | Snapshot current knobs → `presets/NAME.cfg` |
| `defaults use NAME` | Apply preset now |
| `defaults show NAME` | Print preset knobs |
| `defaults boot NAME` | Persistent boot template (survives reboot) |
| `defaults boot machine` | Boot with factory knobs |
| `defaults machine` | Apply factory knobs now |
| `defaults reset` | Factory knobs + clear boot preset |
| `defaults once NAME CMD…` | Apply NAME, run CMD, restore previous knobs |
| `defaults cmd COMMAND ARGS` | Bare `COMMAND` runs with ARGS |
| `defaults cmd COMMAND -` | Clear that command’s default args |

```
fmath div 80
fmath digits 500000
defaults save bigmath
defaults boot bigmath
defaults once machine fmath 2+3
defaults cmd fmath status
fmath
defaults machine
```

Aliases: `default`, `presets`. Also: `settings defaults …`.

---

# Part III — TPL

**Full language reference:** [`guides/TPL-TASM.md`](guides/TPL-TASM.md).

## Chapter 8. Language

TPL is the interactive shell and the scripting language. Same runner as tasm (mixed lines, no mode switch).

| Construct | Notes |
|-----------|-------|
| `set name = value` | Variables; `$name` expands |
| `math` / `fmath` | Integer math / any-size decimal fmath (pool, digits, div, runtime\|build) |
| `if` / `when` / `unless` / `else` | Conditions |
| `until` / `while` … `end` | Loops; `break` / `continue` |
| `def name …` / `def name(p1,p2) body` | Routines; multi-line `def` … `end` |
| `$1`…`$9`, `$*`, `$#`, `$name` | Parameters |
| `list` … `end` | Named blocks |
| `call name args` | Call def/list |
| Mixed tasm | Auto tasm ops and `tasm`…`end` blocks inside defs/scripts |

A line, a variable, the text in a variable, and a routine body grow until that shell's memory is full. The shell prints `memory full` when it is. The shell you type into has 48 MiB for this text. HomeDesk's shell has another 48 MiB. Each of the 4 background scripts has 2 MiB. You can define 12 routines and 16 lists. `$1` through `$9` keep 63 characters each. History keeps 160 lines. `fmath` stores the full decimal in `$ans` when its arena can hold it.

`inc` and `dec` at the prompt are machine instructions. A TPL variable changes when you `set` it. `math` prints an integer sum.

**Try this:**
```
set name = world
eko hello $name
math 3 * 4
def greet(who) eko hi $who
call greet infinit
```

## Chapter 9. Running scripts

| Command | Effect |
|---------|--------|
| `run name` | Unified runner: `name`, `.tpl`, `.tasm`, then `scripts/`… |
| `boot` / `bare` / `./file` | Same family |
| `tasm file` | Same mixed runner for files |

No mode switch: TPL and tasm lines share one runner. Seeded examples: `scripts/hello.tpl` and `scripts/whatsnew.tpl`.

**Try this:** `run hello` or `run scripts/whatsnew.tpl`.

---

# Part IV — tasm

**Full language reference:** [`guides/TPL-TASM.md`](guides/TPL-TASM.md). Streams/subpx: [`guides/TASM-SUBPX-STREAMS.md`](guides/TASM-SUBPX-STREAMS.md).

## Chapter 10. Entering tasm

Type CPU ops; they JIT and run. Mix with TPL without switching modes.

| Form | Effect |
|------|--------|
| `tasm` … `end` | Interactive record (nested `for`/`fn`/`loop`/`until` close with `end`) |
| `tasm on` / `off` | Recording on/off |
| `tasm N` | Record N lines then run |
| `tasm file` / `tasm snippet` | File or inline mixed run |
| `asm` / `tatorsasm` | Aliases |
| `direct` | Related direct-entry mode |
| `cpu` / `compile` | Related CPU/compile helpers |

## Chapter 11. Instructions (as built)

| Group | Ops |
|-------|-----|
| Move/math | `mov` `add` `sub` `mul`/`imul` `div`/`idiv` `mod` |
| Bitwise | `and` `or` `xor` `shl` `shr` `not` `neg` |
| Compare/jump | `cmp` `je` `jne` `jmp` `jl` `jge` `jle` `jg` `ja` `jbe` |
| Inc/dec | `inc` `dec` |
| Loops | `for reg = a to b` … `end`, `for n`, `loop`, `until` |
| Functions | `fn name a b` … `end`, `call name 1,2`, `ret`/`halt` |
| Assemble-time | `equ name expr`, `math expr`, `$vars` expanded before emit |
| I/O helpers | `eko`/`echo`/`say`, `prn`, `bind`, `set`, `sleep` |
| Sound | `sound on`/`off`, `beep [hz] [ms]` |
| Clock / CMOS | `time`/`date`/`clock` show or set; `cmos_w`/`cmos_r` |

### Clock and CMOS (64-bit tasm)

Same CMOS RTC as the shell `time set` path (ports `0x70`/`0x71`). High-level set uses the shared `YYYY-MM-DD HH:MM:SS` parser; low-level ops poke registers directly.

| Op | Effect |
|----|--------|
| `time` / `date` / `clock` | Show face + clock (aliases: `show` `now` `get`) |
| `time set YYYY-MM-DD HH:MM:SS` | Set CMOS date and time |
| `time 2026-12-10 15:01:00` | Same set without the `set` keyword |
| `clock 15:01:00` | Time-only set (date kept) when the parser accepts it |
| `cmos_w reg, val` / `cmosw` | Write CMOS register (immediate args) |
| `cmos_r reg` / `cmosr` | Read CMOS register → `rax` |

`help tasmops` lists these. Prefer high-level `time set` unless you need raw register access.

Unresolved labels and open blocks abort before run (`tasm unresolved` / `tasm open block`).

**Limits:** no `in`/`out`, no memory operands. Integer ops as above; use TPL `fmath` for decimals.

Buffers: JIT code ~`0x310000`, strings ~`0x318000`, expand ~`0x31a000`.

**Try this:**
```
tasm
sound on
mov rax, 6
mul rax, 7
prn rax
beep 880 100
time
time set 2026-12-10 15:01:00
cmos_r 0
prn rax
end
```

---

# Part V — Tasks

## Chapter 12. Jobs

| Command | Effect |
|---------|--------|
| `task` / `tasks` | List / manage background work |
| `cont` | Continue |
| `wait` | Wait |
| `solo` | Solo mode related |
| `schedule` | Scheduler; includes save/restore paths in code |
| `settings` | Settings including optional reclaim `rm` |
| `hault` | Related halt spelling variant for tasks |

`NTASK` is **4**. Scheduling is cooperative round-robin by default; optional reclaim via settings.

---

# Part VI — Storage

## Chapter 13. Disks and IFS2

| Command | Effect |
|---------|--------|
| `disk` / `drive` / `drives` | Disk inventory |
| `format` | Format volume (destructive) |
| `part` | Partition helper |
| `install` | Install flow |
| `space` / `stat` / `alloc` | Free space / size / allocate |

IFS2 is the only filesystem (whole-disk style). Seeded dirs include `root`, `usr`, `scripts`, `users`.

---

# Part VII — Network (TCP clients + UDP hosts)

**Full guide:** [`guides/NETWORKING.md`](guides/NETWORKING.md) — link bring-up, what “server” means (UDP hosts only), repos, marts, ports.

## Chapter 14. Link and clank

| Command | Effect |
|---------|--------|
| `link` | Bring up RTL8139 / DHCP / status (`link on`) |
| `tether` | Tether helper |
| `clank host` | Fetch and show a page (text UI) |
| Bare `www…` / `http…` / hostname | May dispatch to clank |

TCP HTTP/HTTPS is **outbound client** (often via the guestfwd page proxy at `10.0.2.100`). There is **no guest TCP listen**. Peer “servers” are UDP: mail **7421**, repos/marts **7422**, sites **7424**.

### Clank P2P / poolnet sites

| Form | Effect |
|------|--------|
| `clank p2p://user/page` | LAN/peer site (HTML/TPL) |
| `clank pool://pool/user/page` | Via named pool |
| `clank site user` / `clank alice` | Lazy resolve (exact/prefix/fuzzy) |
| `clank search query` | Poolnet site search engine |

## Chapter 15. Download

**Default:** save into the **directory you are in** (cwd). Specify another folder with `to DIR`.

```
download http://example.com/a.txt
download http://example.com/a.txt to mydir
download 10.0.2.2/file.bin to here as data.bin
download URL to home
download to mydir
clank download http://example.com/a.txt
clank save URL to scripts as page.bin
download via METHOD SOURCE to DIR as NAME
```

| Form | Effect |
|------|--------|
| `download URL` | Save into **cwd** |
| `to here` / `.` / `cwd` / `pwd` | Current directory |
| `to home` / `downloads` | `users/<you>/download` |
| `download to DIR` | Sticky default (until `to here`) |
| `as NAME` | Choose file name |
| `clank download\|save\|get\|dl\|fetch …` | Same save path through clank |

Aliases: `dl`, `get`, `fetch`.  
Custom: `def download_METHOD(src, dest) …` then `download via METHOD …`. Sets `$src`, `$dest`, `$dir`.  
A download address is one shell word. The download command keeps that word whole, up to 199 characters. `./infinit` hands HTTP for `10.0.2.100` port 80 to `tools/host/page`. `download http://10.0.2.100/gh/public/mart.tpl` fetches that file from the GitHub `marts` branch. `download http://10.0.2.100/mine/FILENAME` fetches a file you placed in `tools/host/mine`. A literal IPv4 address is fetched directly, and a port written in the address is the port used. The helper writes nothing when the body is over 47000 bytes, and the shell prints `download fail`.  
Guest tour: `run scripts/whatsnew.tpl`. Full notes: [`WHAT-IS-NEW-0.0003.md`](WHAT-IS-NEW-0.0003.md).

---

# Part VIII — InfinitMail

**Idea:** mail and chat between users and LAN peers; seal by default.

**Full guide:** [`guides/INFINITMAIL.md`](guides/INFINITMAIL.md) (what it is for, how to use it, protocol, trouble).

UDP **7421**. Profile under `users/<you>/mail/`.

| Command | Effect |
|---------|--------|
| `mail setup name domain [nick]` | Create address |
| Domains | `infinit`, `eko`, `mail`, `ekomail`, `infinitmail.net` |
| `mail on` / `off` | Presence + poll |
| `mail who` / `online` | Peers on LAN |
| `mail add addr [nick] [ip]` | Contacts |
| `mail chat addr text` / `chat …` | Instant message |
| `mail send addr subj body` | Mail |
| `mail share addr path [note]` | Share file/dir (small files embed) |
| `mail inbox` / `open N` / `view N` | List / print / full-screen pager (PgUp/PgDn) |
| `mail save N [dir]` | Save as file named by subject (prompts for dir) |
| `mail downloads [set path]` | Default download folder |
| `mail seal on\|off` | Seal by default (rendezvous cannot read bodies) |
| `mail rendezvous on\|off\|IP` | Intro-only rendezvous; opaque relay if needed |
| `mail mirror on\|off` | Mirror rendezvous directory; masterless converge |

Aliases: `infinitmail`, `imail`.

**Try this:**
```
mail setup me infinit Me
mail on
mail who
mail chat me@infinit hello self
mail inbox
```

---

# Part IX — Repos, marts, sites

UDP **7422** (repos/marts), **7424** (sites). Config under `users/<you>/repo/`.  
The public pool name is `infinitmart`. This disc uses 7422 on every machine. HTTP uses port 80, or the port written in the address.  
**Full procedures:** [`guides/NETWORKING.md`](guides/NETWORKING.md) §§5–8 and [`guides/MARTS.md`](guides/MARTS.md). There is **no `repo sync`**.

## Chapter 16. Repos

| Command | Effect |
|---------|--------|
| `repo name NAME` | Name repo |
| `repo publish path` | Publish into `public/` (any size; chunked copy) |
| `repo unpublish` / `rm` | Remove published file |
| `repo host on\|off` | Serve public files |
| `repo stealth on\|off` | Undiscoverable beacons |
| `repo invite CODE` | Gate search/get; `invite off` clears |
| `repo join IP [CODE]` | Add peer |
| `repo pool` | Show pool name/visibility/peers |
| `repo pool name NAME` | Optional named pool (you become admin) |
| `repo pool public` / `private` | Public ⇒ listed in marts |
| `repo pool engine default\|off\|NAME` | Pool admin sets search engine |
| `repo pool admin on\|off` | Admin flag |
| `repo pool add IP` | Add peer |
| `repo search query` | Search pool |
| `repo get FILE [IP] [to DIR]` | Download (whole if small; else chunked) |
| `repo to DIR` | Default get directory |
| `repo list` | List `public/` |

## Chapter 17. Marts

| Command | Effect |
|---------|--------|
| `marts list` | Public named pools |
| `marts add NAME [IP]` | Join public pool |
| `marts search QUERY` | Poolnet site search |

Aliases: `mart`, `marketplace`. Pools are optional.

## Chapter 18. P2P sites

| Command | Effect |
|---------|--------|
| `repo site host on\|off` | Serve `users/<you>/site/` |
| `repo site put file` | Publish HTML/TPL into site |
| `repo site list` | Local pages + discovered sites |

TPL pages expand `$vars` when served. Clank opens them via `p2p://` / `pool://` / lazy names.

---

# Part IX½ — InfinitLink

`./infinit remote` starts QEMU and puts the guest serial console on TCP port 7420. Login there is `root` / `root`. `INF_REMOTE_PORT` changes the port.

**Full guide:** [`guides/REMOTE.md`](guides/REMOTE.md)

This tree does not include `infinit-remote` or `demos/remote.tpl`. `scripts/remote.tpl` on the disc calls that missing demo. The guest does not listen on TCP. Port 7420 belongs to QEMU on the machine that started `./infinit remote`.

---

# Part X — Cable and sound

## Chapter 19. Cable (2–3 PCs)

Null-modem / COM serial (38400 8N1). 3.5mm via a **3.5mm↔serial adapter** on COM (`cable audio`).

| Command | Effect |
|---------|--------|
| `cable on` / `serial` / `start` | Enable COM1+COM2 |
| `cable audio` / `3.5` / `jack` | Same UART path for jack adapters |
| `cable chat` / `talk` | Interactive chat (Esc quits) |
| `cable send TEXT` | One line |
| `cable port 1\|2` | Primary COM |
| `cable relay on\|off` | Middle PC bridges COM1↔COM2 |
| `cable ping` | Test line |
| `cable off` / `stop` | Disable |

Aliases: `talk`, `serialchat`, `comlink`.

## Chapter 20. Sound / headphone

| Command | Effect |
|---------|--------|
| `sound on` / `headphone on` | Enable (AC97 unmute when present) |
| `sound off` / `headphone off` | Mute |
| `sound toggle` | Flip |
| `sound test` / `check` | Scale + chord |
| `beep [hz] [ms]` | PC speaker (no-op if off) |

Default **on**. Infhose AC97 playback respects the toggle. tasm: `sound on`/`off`, `beep`.

---

# Part XI — Media

| Command | Effect |
|---------|--------|
| `png` | PNG viewer/helper |
| `infhose` | Infhose media (AC97 when available) |
| `house` | House / media player path |
| `draw` | Wireframe drawer |
| `fb` | Framebuffer helpers (`clear`, ink, peek, …) |
| `mouse` | PCI/USB mouse/keyboard status |

Host-side glTF/OBJ helpers may exist outside the guest; they are not in-kernel.

---

# Part XI½ — HomeDesk

**Full guide:** [`guides/HOMEDESK.md`](guides/HOMEDESK.md).

| Item | Fact |
|------|------|
| Start | `homedesk` (login required) |
| LFB floor | 640×480; max ~1920×1200 within 16 MiB VRAM |
| F9 / Ctrl+F9 | Monitor restore; Keep/Revert; clears tiny saved res |
| Res | Instant switch + always Keep/Revert |
| Wall | `/backgrounds/*.png` only (skip `launcher.png`, need a full decode and at least 64×64). Factory pick is the file named in `/backgrounds/default`, which is `infinit.png`. A later choice is saved in `users/<you>/homedesk.wall`. |
| Fit | Default wallpaper fit is stretch, so a resolution change resamples the picture. |
| Pointer | Light core, soft drop shadow, optional neon rim. Compositor → Color → neon, then color or none. |
| Right-click | Open, Copy, Cut, Paste, Move, Delete, Rename, Edit, Properties, stamps, Add wall. Rename and Move ask for a name. Each row does that action. |
| Keys | Arrows move the right-click menu, the launcher, and search, then the icons. Enter runs the highlighted row. |
| Launcher | cabbagé opens the current folder. A folder enters, a file opens, and .. goes up. |
| After Esc | The desk closes and the shell prompt `>` is drawn on the same screen. `echo` still returns to that prompt. |
| shell | Same TPL and tasm runner as the text shell, including connectors and history. It opens with `infinit OS 0.0003`. Default is a separate process (`quit` ends only that window). Right-click → Shell preferences → Same process shares the kernel shell. Saved in `homedesk.shell` |
| ted | In-desk editor; Save writes into the current desk folder |
| Config | `users/<you>/homedesk.comp` `.cfg` `.wall` `.hide` `.path` `.btn` `.shell` |

---

# Part XII — ted, template, settings

## ted

`ted name` — fullscreen text editor (buffer cap **256 KiB**). A missing file starts empty; Ctrl+S creates it. After HomeDesk the editor is drawn on the same framebuffer as the shell. HomeDesk also opens an in-desk ted window. See `guides/HOMEDESK.md` and `guides/ted-guide.md`. Keys: Ctrl+S save, Ctrl+Q quit (twice if unsaved), Ctrl+C copy line, Ctrl+X cut line, Ctrl+V paste, arrows, Home, End, PgUp, PgDn. Ctrl+Z leaves the editor.

## template

`template` / sandbox allow-lists (`template.cfg`). `solo` related.

## settings / schedule / recall

`settings`, `schedule` (including save/restore in code), `recall` — session preferences and scheduler state.

---

# Part XIII — Build and install

From the repo root:

```bash
./make                      # kernel + reseed the data disk + El Torito ISO
INF_NO_RESEED=1 ./make      # rebuild kernel and ISO, keep the data disk
```

`./infinit-build` needs `tools/host/suite_core.py`. That file is not in this tree, so the release is produced by `./make`. `./make` still writes the ISO through `tools/host/write_iso.py`. With `INF_NO_RESEED` unset, that script formats the 64 MiB data disk as IFS2 and copies `guest/scripts`, `guest/custom`, `guest/demos`, `guest/root` (including `/backgrounds/infinit.png`), `docs`, and `boot`.

Linked objects: `entry`, `bones`, `kernel`, `fmath`, `defaults`, `auth`, `delithium`, `ahci`, `ifs`, `png`, `house`, `net`, `mouse`, `mail`, `repo`, `cable`, `sound`, `paging`, `mbr_blob`.

| Output | Use |
|--------|-----|
| `dist/builds/0.0003/infinit-os-0.0003.iso` | Burn for DVD. This is the file to distribute. |
| `dist/builds/0.0003/infinit-os-0.0003.img` | USB via `./write-usb /dev/sdX`. Do not dd the ISO. |
| `dist/builds/0.0003/infinit-os-0.0003-data.img` | QEMU data disk. The same bytes are `DATA.IMG` inside the ISO at the moment `./make` finishes. |

Check: `INF_SERIAL=1 ./infinit` and `INF_SERIAL=1 ./infinit iso-boot`. Expect `ready`, then `user:`, then `root` / `root`, then `ruby` printing `os  infinit OS 0.0003`.

Install, format, and part are destructive. Confirm before use on a real disk. A live CD keeps SATA disks for writes when they are attached.

---

# Part XIV — Internals (summary)

For hobby OS authors building a **compatibility layer** (IFS2, boot images, InfinitMail UDP, InfinitLink, behavioral twin), see the full referenced breakdown:

**[`docs/guides/TECHNICAL-BREAKDOWN-0.0003.md`](guides/TECHNICAL-BREAKDOWN-0.0003.md)** — boot chain, memory map, IFS2 on-disk layout, AHCI, protocols, shell/TPL/tasm surface, and a compat cookbook. It cites live `boot/` sources.

| Topic | As built |
|-------|----------|
| Boot | BIOS → MBR → `entry.S` → long mode → `kmain` |
| I/O | Polled (no IDT-driven IRQs for these paths) |
| FS | IFS2 |
| NIC | RTL8139 client + UDP services for mail/repo/site |
| Tasks | Cooperative; `NTASK` 4 |

### Memory map (selected)

| Address | Use |
|---------|-----|
| `0x310000` | tasm JIT |
| `0x318000` | tasm strings |
| `0x31a000` | tasm expand |
| `0x03410000` | Clank/page buffer |
| `0x03700000` | Site page staging |
| `0x04000000` | FB shadow (`house`) |
| `0x04200000` | UHCI frames (`mouse`) |
| `0x500000` | File-read scratch |

---

# Part XV — Trouble

| Symptom | Check |
|---------|-------|
| No keyboard | PS/2 init; USB UHCI keyboard; BIOS USB legacy |
| No net page | `link on`; proxy/`10.0.2.100`; DNS |
| No mail peers | `mail on`; UDP 7421; same LAN |
| No sound | `sound on`; `sound test`; PC speaker vs AC97 |
| Cable silent | Null-modem wiring; both sides `cable on`; baud 38400 |

---

# Appendices

## Appendix A — Top-level command index (dispatch)

**Session / UI:** `help` `home` `clear` `cls` `paper` `reset` `off` `halt` `quit` `bye` `logout` `exit` `keys` `key` `prompt` `ruby` `ink` `color` `theme` `scheme` `mood` `calc` `monitor` `screen` `saver` `screensaver` `blink` `kill` `stop` `pipes` `pipe` `pipeline` `sleep` `rem` `go` `time` `speed` `bench`

**TPL:** `eko` `echo` `say` `set` `math` `fmath` `input` `inc` `dec` `if` `when` `unless` `else` `until` `while` `break` `continue` `def` `edit` `list` `end` `call` `goto` `param` `params` `pmem`

**tasm / run:** `tasm` `asm` `tatorsasm` `direct` `cpu` `compile` `run` `boot` `bare`

**Files:** `cd` `pwd` `dir` `ls` `-dir` `+dir` `mkdir` `open` `put` `write` `del` `ren` `copy` `paste` `move` `ted` `alloc` `space` `stat`

**Disk:** `disk` `drives` `drive` `format` `part` `install`

**Tasks / accounts:** `task` `tasks` `hault` `cont` `wait` `sh` `solo` `template` `recall` `settings` `schedule` `account` `user` `users` `adduser` `deluser` `admin` `unadmin` `permit` `gov`

**Net / P2P:** `link` `tether` `clank` `download` `dl` `get` `fetch` `repo` `repos` `repository` `marts` `mart` `marketplace`

**Mail:** `mail` `infinitmail` `imail` `chat`

**Cable / sound:** `cable` `talk` `serialchat` `comlink` `sound` `headphone` `phones` `spk` `beep`

**Media:** `png` `infhose` `house` `draw` `fb` `mouse`

Also: `./file`; bare host/URL → `clank`; def/list names as commands.

## Appendix B — Source map (`boot/`, live line counts)

| File | Lines |
|------|------:|
| `kernel.c` | 17571 |
| `house.c` | 3692 |
| `repo.c` | 2250 |
| `mail.c` | 2059 |
| `auth.c` | 1917 |
| `ifs.c` | 1536 |
| `net.c` | 1377 |
| `fmath.c` | 1191 |
| `mouse.c` | 706 |
| `defaults.c` | 704 |
| `png.c` | 458 |
| `bones.S` | 392 |
| `cable.c` | 328 |
| `ahci.c` | 279 |
| `sound.c` | 195 |
| `mbr.S` | 175 |
| `entry.S` | 153 |
| `delithium.c` | 133 |
| `paging.c` | 101 |
| `kernel.ld` | 26 |

## Appendix C — What `./make` seeds

`guest/scripts/`: `hello.tpl` `homedesk.tpl` `remote.tpl` `start.tpl` `whatsnew.tpl`

`guest/demos/`: `fb_pixels.tpl` `subpx_streams.tpl`

`guest/root/backgrounds/infinit.png` is the factory wallpaper. `/backgrounds/default` names that file.

`draw drive` is a shell command (W/S gas, A/D steer, Esc quit). This tree does not seed `mail_demo.tpl`, `mix_demo.tpl`, or `scripts/mix.tpl`.

## Appendix D — Glossary

| Term | Meaning |
|------|---------|
| TPL | Built-in shell language |
| tasm | In-kernel x86-64 assembler (`tatorsasm`) |
| IFS2 | Guest filesystem |
| InfinitMail | Mail/chat/P2P presence (UDP 7421) |
| marts | Marketplace of public named pools |
| poolnet | Cross-pool discovery/search for sites |
| clank | Page viewer (HTTP client + P2P sites) |

## Appendix E — Learning checklist

Tick these off in order. Each item is something you can **do**, not only read.

### Tourist
- [ ] `./make` and `./infinit` from the repo root  
- [ ] Log in as `root` / `root`  
- [ ] `help`, `ruby`, `time`, `sound test`  
- [ ] `theme green` then `theme save` (persists after logout)  
- [ ] `screensaver cube` then exit with Esc or any key  
- [ ] Create and open a file with `put` / `open`  
- [ ] `dir`, `mkdir`, `cd`

### Scripter
- [ ] `set` + `eko $var` + `math`  
- [ ] One-line `def` + `call`  
- [ ] Multi-line `def` … `end` with a parameter  
- [ ] `run` a `.tpl` (or type the same lines interactively)  
- [ ] Mix a `mov`/`prn` line inside a TPL script

### Assembler
- [ ] Interactive `tasm` … `end`  
- [ ] `for` loop or `fn` + `call`  
- [ ] `equ` + expression immediate  
- [ ] `beep` from tasm with `sound on`
- [ ] `time` / `time set` / `cmos_r` from tasm

### Network / mail
- [ ] `link on`  
- [ ] `mail setup` + `mail on` + `mail who`  
- [ ] `mail view` or `mail open` on a message  
- [ ] Optional: `clank` a site or `clank search`

### Builder
- [ ] `./make` or `./infinit-build build` → `infinit-os-0.0003.*` / `infinitos0.0003.iso`  
- [ ] Know builds live in `dist/builds/0.000x/` (`dist/latest` = newest)  
- [ ] Skim `docs/LAYOUT.md`  
- [ ] Find one source file under `boot/` that matches a feature you used  

## Appendix F — License

See `LICENSE` in the repository root.

---

*End of manual — audited for accuracy and revised for learning (infinit OS 0.0003).*
