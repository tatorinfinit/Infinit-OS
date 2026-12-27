> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)


# Using TASM

tasm is the in-kernel x86-64 assembler. You type instructions, infinit OS assembles them, and the processor runs that code. Aliases: `asm` and `tatorsasm`.

There is no separate assembler process. TPL and tasm share one runner. See [TPL](TPL) for the shell around it.

## Run a block

```
tasm
mov rax, 6
mul rax, 7
prn rax
end
```

`end` assembles and runs. Home cancels. While you are recording, the prompt tells you that end runs and home cancels.

Other ways in:

| Form | Effect |
| --- | --- |
| `tasm` … `end` | Record, then run |
| `tasm on` / `tasm off` | Turn recording on or off |
| `tasm 4` | Record 4 lines, then run |
| `tasm file.tasm` | Run a file |
| `direct` | Direct-entry mode |

Unresolved labels and unclosed blocks do not run. You get `tasm unresolved` or `tasm open block`.

## Registers and arithmetic

```
tasm
mov rax, 5
add rax, 3
prn rax
end
```

| Group | Instructions |
| --- | --- |
| Move and math | `mov` `add` `sub` `mul` / `imul` `div` / `idiv` `mod` |
| Bits | `and` `or` `xor` `shl` `shr` `not` `neg` |
| Compare and jump | `cmp` `je` `jne` `jmp` `jl` `jge` `jle` `jg` `ja` `jbe` |
| One step | `inc` `dec` |

`prn` prints a register. With no name it prints `rax`.

## A loop and a function

```
tasm
mov rcx, 3
loop
prn rcx
end
end
```

```
tasm
fn twice a
add a, a
prn a
end
call twice 21
end
```

`for reg = a to b` … `end` counts. `until` loops. `fn name` … `end` defines a routine. `ret` and `halt` return.

`equ name expr` and `define` set an assemble-time constant. `math` at assemble time folds an expression before the code is emitted. `$name` expands before emit.

## Sound, clock, and the screen

```
tasm
sound on
beep 880 100
time
roundbox 40 36 560 400 12 0x283040
end
```

| You type | It does |
| --- | --- |
| `sound on` / `sound off` | Speaker path |
| `beep` / `tone` | Tone, optional hertz and milliseconds |
| `time` / `date` / `clock` | Show the clock |
| `time set 2026-12-10 15:01:00` | Set the CMOS clock |
| `cmos_r 0` / `cmos_w reg, val` | Read or write a CMOS register |
| `roundbox` / `rbox` | Rounded rectangle on the framebuffer |
| `eko` / `echo` / `say` | Print text from the generated code |

`help tasmops` lists the clock operations.

## What tasm will not assemble

- No `in` or `out`
- No memory operands
- Decimals belong to TPL `fmath`, not to these integer ops

Generated code sits near `0x310000`. Strings sit near `0x318000`.

## Streams

Four streams. Width is 8, 16, 32, or 64 bits.

```
stream 0 32
stream use 0
stream mix on
stream run all
```

The worked example on the disc is `demos/subpx_streams.tpl`. The framebuffer notes are in the user manual and in [TPL and TASM](TPL-and-TASM).

## Use it from a TPL routine

```
def pulse
tasm
beep 440 50
end
eko done
end
call pulse
```

That is the normal way to mix them. You do not exit the shell to assemble.
