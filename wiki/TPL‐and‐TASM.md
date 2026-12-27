> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# Infinit OS — TPL and TASM

**Version:** 0.0003  
**Sources:** `boot/kernel.c` (shell runner, `tasm_run`, `exec_mixed`, `run_script`)  
**Model:** One mixed runner. TPL and tasm share the same line pipeline. There is no process boundary between them.

---

## 1. TPL

TPL is the interactive shell language and the scripting language.

### Invocation

| Form | Effect |
|------|--------|
| Prompt `>` | Interactive TPL |
| `run name` | Try `name`, `name.tpl`, `name.tasm`, then `scripts/…` |
| `./file.tpl` | Run path |
| `boot` / `bare` | Same runner family |
| Bare `file.tpl` | Rejected (`use ./ or run`) |

Extension: **`.tpl`**. Help banner id: `tpl 0.0003`.

### Limits (as coded)

| Cap | Symbol / note |
|-----|----------------|
| Lines, line length, variables, variable text, def bodies | Grow until that shell's pool is full. The shell prints `memory full` |
| Defs | 12 |
| Lists | 16 |
| Call parameters `$1`…`$9` | 63 characters each |
| History | 160 lines |

The shell you type into has 48 MiB for this text. HomeDesk's shell has another 48 MiB. Each of the 4 background scripts has a 2 MiB pool. `fmath` stores the full decimal in `$ans` when the fmath arena can hold it. At the prompt, `inc` and `dec` are machine instructions. A TPL variable changes when you `set` it.

### Language

| Construct | Notes |
|-----------|-------|
| `set name = value` | Variables; `$name` expands |
| `$1`…`$9`, `$*`, `$#` | Call parameters |
| `eko` / `echo` / `say` | Print; `$vars` expanded |
| `math` | Integer ops `+ - * / % ** ^` (`^` is xor) |
| `fmath` | Any-size decimal engine |
| `inc` / `dec` | Machine instructions at the prompt. `set` changes a TPL variable |
| `if` / `when` / `unless` … `else` | Prefer `then` / `do` one-liners |
| `until` / `while` … `end` | Loops; `break` / `continue` |
| `def name … end` | Multi-line; body may mix TPL + tasm |
| `def name(p1,p2) body` | One-liner form |
| `list` … `end` | Named blocks |
| `call name args` | Call def/list/label |
| `goto` | Label jump |
| `sleep` | Delay |
| `rem` | Comment |
| `input` | Read into var |
| `tasm` … `end` | Inline assembler block |
| `compile file.tpl` | Emit `.tasm` |

Some `eko` / `set` / `math` / `if` forms may lower to tasm via `tpl_try_jit`.

### Example

```
set name = world
eko hello $name
math 3 * 4
def greet(who) eko hi $who
call greet infinit
until 0 then eko once
```

### Shell builtins (dispatch)

Files: `cd` `pwd` `dir`/`ls` `put`/`write` `open` `del` `mkdir` `copy` `paste` `move` `ren` `-dir` `+dir` `home`  
Session: `clear` `reset` `time` `keys` `logout` `halt`/`quit`/`bye` `off` `ruby`  
Users: `user` `account` `permit` `gov` `admin`  
Apps: `ted` `homedesk` `fb` `png` `draw` `sound` `screensaver` `mail` `link` `clank` `download` `repo` `marts` `cable` `mouse` `display`/`screen dump`  
Meta: `help` `settings` `recall` `schedule` `defaults`/`preset` `template` `install` `task`/`tasks`

---

## 2. TASM

In-kernel x86-64 assembler with JIT. Code buffer ~`0x310000`, strings ~`0x318000`.

### Entering

| Form | Effect |
|------|--------|
| `tasm` … `end` | Record then run (nested `for`/`fn`/`until`/`tasm` balance `end`) |
| `tasm on` / `off` | Recording flag |
| `tasm N` | Record N lines then run |
| `tasm path` / inline rest | Same mixed `run_script` / `exec_mixed` |
| `asm` / `tatorsasm` | Aliases |
| `direct` | Related direct-entry mode |

Prompt while recording: `tasm  end runs  home cancels`.

### Instruction groups

| Group | Ops |
|-------|-----|
| Move/math | `mov` `add` `sub` `mul`/`imul` `div`/`idiv` `mod` |
| Bitwise | `and` `or` `xor` `shl` `shr` `not` `neg` |
| Compare/jump | `cmp` `je` `jne` `jmp` `jl` `jge` `jle` `jg` `ja` `jbe` |
| Inc/dec | `inc` `dec` |
| Loops | `for reg = a to b` … `end`, `for n`, `loop`, `until` |
| Functions | `fn name a b` … `end`, `call name …`, `ret` / `halt` |
| Assemble-time | `equ` / `define` `name expr`, `math expr`, `$vars` before emit |
| I/O helpers | `eko`/`echo`/`say`, `prn`, `bind`, `set`, `sleep` |
| Sound | `sound on`/`off`, `beep`/`tone` [hz] [ms] |
| Clock / CMOS | `time`/`date`/`clock`, `cmos_w`/`cmosw`, `cmos_r`/`cmosr` |
| Framebuffer | `roundbox`/`rbox`, `fbmode`/`fb_mode`, `fbjit`/`fb_compile`, `fbpx`, `subpx` |
| Streams | `stream N [8\|16\|32\|64]`, `stream use N`, `stream mix on\|off`, `stream run [N\|all]` (`TASM_NSTREAM` = 4) |

Unresolved labels / open blocks abort before run (`tasm unresolved` / `tasm open block`).

**Limits:** no `in`/`out`, no memory operands. Decimals: use TPL `fmath`.

### Example

```
tasm
sound on
mov rax, 6
mul rax, 7
prn rax
beep 880 100
time
roundbox 40 36 560 400 12 0x283040
end
```

### Mix with TPL

```
def pulse
tasm
beep 440 50
end
eko done
end
call pulse
```

`run demos/mix_demo.tpl` (when seeded) exercises mixed lines without a mode switch.

---

## 3. Related

| Topic | Document |
|-------|----------|
| Subpixel + multi-width streams | `docs/guides/TASM-SUBPX-STREAMS.md` |
| HomeDesk + roundbox from tasm | `docs/HomeDesk` |
| Full command index | `docs/User-Manual` Appendix A |
