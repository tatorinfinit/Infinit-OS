> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)


# Using TPL

TPL is the shell and the scripting language. The prompt `>` is already TPL. You do not switch modes. A script is the same language you type by hand.

Help banner: `tpl 0.0003`.

## Say something

```
eko hello
echo hello
say hello
set name = infinit
eko hello $name
```

`eko`, `echo`, and `say` print. `$name` expands a variable.

## Numbers

```
math 3 * 4
math 2 ** 8
fmath 22 / 7
```

`math` is integer arithmetic: `+ - * / % **`. `^` is xor, not power. `fmath` is the any-size decimal engine. `inc name` and `dec name` bump an integer variable.

## A decision and a loop

```
set n = 3
if n then eko yes
until 0 then eko once
```

`if`, `when`, and `unless` test a value. `else` is the other branch. `until` and `while` run until `end`. `break` and `continue` leave or repeat the loop. One-liners use `then` or `do`.

## A routine

```
def greet(who) eko hi $who
call greet infinit
```

A longer routine:

```
def pulse
eko tick
end
call pulse
```

`$1` through `$9` are parameters, 63 characters each. `$*` is all of them. `$#` is how many. A routine body grows until the shell's memory is full. You can define 12 routines.

## Save it and run it

```
put hello.tpl "eko hello from a file"
run hello
./hello.tpl
```

`run name` looks for `name`, `name.tpl`, `name.tasm`, then `scripts/…`. A bare `file.tpl` is rejected: use `./file.tpl` or `run file.tpl`. `boot` and `bare` use the same runner. Seeded examples: `scripts/hello.tpl` and `scripts/whatsnew.tpl`.

`compile file.tpl` writes a `.tasm` version of the script.

## Mix in tasm

```
def pulse
tasm
beep 440 50
end
eko done
end
call pulse
```

Some `eko`, `set`, `math`, and `if` lines are lowered to machine code. You can also open a `tasm` … `end` block in the middle of a routine. See [TASM](TASM).

## Comments, input, lists

```
rem this line is a comment
input name
eko you typed $name
```

`list` … `end` stores a named block. `call` runs a def, a list, or a label. `goto` jumps to a label.

## Limits

A line, a variable, the text in a variable, and a routine body grow until that shell's memory is full. The shell prints `memory full` when it is.

| Cap | Value |
| --- | --- |
| Lines, line length, variables, variable text, routine bodies | Until that shell's memory is full |
| The shell you type into | 48 MiB |
| HomeDesk's shell | 48 MiB |
| Each background script | 2 MiB, and there are 4 |
| Routines | 12 |
| Lists | 16 |
| `$1` through `$9` | 63 characters each |

`fmath` stores the full decimal in `$ans` when its arena can hold it. At the prompt, `inc` and `dec` are machine instructions. A TPL variable changes when you `set` it. `math` prints an integer sum.

## Where this sits

Files, users, mail, and the desktop are shell commands, not TPL syntax. The index is [Commands](Commands). The full reference is [TPL and TASM](TPL-and-TASM) and [Chapter 8 of the user manual](User-Manual).
