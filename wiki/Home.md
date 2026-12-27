#
<img width="640" height="360" alt="infinit-os-" src="https://github.com/user-attachments/assets/dfe4200e-0730-4a12-b132-fa7b17ac7360" />
 infinit OS

Turn a PC on and start typing. The shell speaks TPL. tasm is right there when you want the processor. One disc is the whole machine.

**0.0003 Longview** · login `root` / `root` · [download the ISO](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

The machine comes up. You type. It answers. [Walkthroughs](Walkthroughs) sit beside you for the first hour. [Commands](Commands) is every word, most used first.

This page is the all-in-one. Boot, log in, and use the files from here. The longer manuals are linked at the bottom and in the sidebar.

## This disc

One disc holds the kernel, the files, the desktop, and the manuals. You log in and the prompt is yours. The shell speaks TPL. tasm is on the same prompt when you want the processor. Files live on IFS2. The desktop is HomeDesk.

## When the installer names a disk

`install` reads the partition table and prints a short name for that disk. `linux` means the type bytes common on Linux disks. `windows` and `bsd` are the same kind of label. The name tells you which word to type if you choose to replace that disk.

| It prints | That disk is |
| --- | --- |
| `linux` | Partition types common on Linux disks |
| `windows` | Partition types common on Windows disks |
| `bsd` | BSD partition types |
| `other` | A boot record that matched none of those |
| `infinit boot` | An infinit OS boot disk |
| `infinit files` | An infinit OS file disk. It is left alone |
| `empty` | A blank disk |
| `disc` | The disc you booted from. It stays |

The label comes from the partition table, not from reading the files on the disk.

To replace a disk labeled `linux`, type that same word back: `install delete linux drive N`. If the disk is not labeled `linux`, the installer prints `not that os` and does not wipe it. `keep` leaves the disk. `end` leaves the installer.

## The one disc

Boot `infinit-os-0.0003.iso`. It already holds the kernel, the IFS2 data disk, the desktop, the scripts, and `/docs`. `infinitos.zip` is that same ISO.

| Where | What you do |
| --- | --- |
| QEMU, from the source tree | `./infinit` or `./infinit iso-boot` |
| DVD | Burn the ISO and boot it |
| Inside the OS | Manuals are at `/docs` |

Click the QEMU window so the keyboard reaches the guest.

```
user: root
pass: root
```

The prompt is `>`. `help` prints `tpl 0.0003`. `ruby` prints `os  infinit OS 0.0003`.

Do not write this ISO to a USB stick with `dd`. USB uses `./write-usb` on the boot `.img` from a full build. `./make` is the build. `./infinit-build` is not usable in this tree.

## How a file is treated

A file name is 1 to 39 characters. It cannot contain a space or a slash. A path is names joined by `/`. You are always in one directory on one IFS2 disk. `cd` and `pwd` print that directory. `cd ..` goes to the parent. Folders in a listing end with `/`.

The same bytes are not the same thing to every command. This is what each way does.

### Look

| You type | The file is treated as |
| --- | --- |
| `dir` or `ls` | A name in the listing. A directory ends with `/`. |
| `dir path` | The names inside that directory. |
| `stat name` | A size in bytes. A directory prints `is a directory`. A missing name prints `no file`. |
| `space` | Free sectors on the current disk. Not a file. |

### Read it on the shell

`open name` looks at the bytes.

| What is there | What happens |
| --- | --- |
| Nothing typed | The current directory is listed. |
| A directory | The names are listed. You stay where you were. |
| Text, up to 100000 bytes | The bytes are printed. |
| Bigger than 100000 bytes | `File is large`. |
| A zero byte inside | `Not a text file`. |
| A PNG or an infhose clip that fits the picture buffer | The picture or the clip is shown. `q` or Esc returns. |
| No such name | `no file`. |

`open` does not change the file.

### Write a short text

`put` and `write` are the same.

```
put note.txt hello
put note.txt "hello $name"
```

The name is the first word. The rest of the line, after `$` expansion, is the whole file. That text is at most 159 characters. An existing file with that name is replaced. A directory with that name fails. A missing parent directory fails. `ok` means it was stored.

`eko`, `echo`, and `say` only print. They do not create a file.

### Edit it

`ted name` is the editor.

| What is there | What happens |
| --- | --- |
| No file yet | An empty buffer. Ctrl+S creates the file. |
| Text up to 256 KiB | The bytes are loaded. You can change them. |
| A directory | `is a directory`. |
| Bigger than 256 KiB | `File is large`. |
| A zero byte | `Not a text file`. |

Ctrl+S saves. Ctrl+Q quits, and a second Ctrl+Q quits if the buffer is dirty. Ctrl+Z leaves immediately. The shell editor is the full screen. After HomeDesk it is drawn on the framebuffer, on the same screen as the shell.

`alloc name bytes` creates a file of that many bytes. It does not open an editor.

### Run it

A script is text. Each line is a shell line. `.tpl` and `.tasm` are both run by the same runner. There is no mode switch.

| You type | The file is treated as |
| --- | --- |
| `run name` | Search `name`, then `name.tpl`, then `name.tasm`, then `scripts/` with those same endings. The lines run in the shell. |
| `./file.tpl` | That path is run. `boot` and `bare` do this too. |
| `file.tpl` | Not opened. The shell prints `use ./ or run`. |
| `tasm file.tasm` | The same runner as `run`, when the name has no space. |
| `compile file.tpl` | A `.tasm` version of the script is written. |
| `task file.tpl` | A background job. The file is text, and it grows until that job's 2 MiB pool is full. `tasks` lists jobs. `hault` stops one. |

`run scripts/whatsnew.tpl` and `./scripts/hello.tpl` are the seeded examples.

### Copy, rename, remove

`copy`, `ren`, `move`, and `paste` take a bare name in the current directory. A slash or a space in the name is rejected.

| You type | The file is treated as |
| --- | --- |
| `copy old new` | A new file with the same bytes. `new` must not already exist. A directory is refused. |
| `copy old` | The name is staged. Nothing is written yet. |
| `paste new` | The staged file is copied to `new`. `paste` with no name uses the staged name. |
| `ren old new` | The directory entry is renamed. The bytes stay put. `new` must not already exist. |
| `move old new` | Copy, then delete `old`. If the copy fails, `old` stays. |
| `del name` | The file is removed. A directory is removed only when it is empty (`not empty` otherwise). |

`put` and `del` accept a path. `copy` and `ren` do not.

Root may delete files. Another account deletes only inside its own home unless it is an admin. The democracy ledger cannot be deleted from the shell. Another person's theme file is protected.

### On the desktop

`homedesk` opens the desktop. The shell window opens with `infinit OS 0.0003`. That shell is a separate process by default. Right-click the empty desk, choose **Shell preferences**, then **Same process**, to share the kernel shell.

The launcher row cabbagé opens the current folder. Arrows and Enter drive the right-click menu, the launcher, and search. Wallpaper stretches when the resolution changes.

| Icon | What happens |
| --- | --- |
| A folder | You move into it. |
| A name ending in `.tpl` | The desktop steps aside and the script runs. |
| A name ending in `.png` | The picture is shown. |
| Any other file | In-desk ted, with the same 256 KiB text rules. |

Right-click a file for Open, Copy, Cut, Paste, Move, Delete, Rename, Edit, Properties, stamps, and Add wall. Arrows move the highlight and Enter runs that row. Rename and Move ask for a name. Esc leaves a menu. Esc with nothing open leaves HomeDesk and returns to the shell. The factory picture is `/backgrounds/infinit.png`.

## TPL, in one pass

The prompt is already TPL.

```
eko hello
set name = infinit
eko hello $name
math 2 + 2
fmath 22 / 7
def greet(who) eko hi $who
call greet infinit
```

`math` is integer `+ - * / % **`. `^` is xor, not power. `fmath` is the decimal engine, and it stores the full decimal in `$ans` when its arena can hold it. `if`, `until`, and `while` need `end`, or `then` on one line. A routine is `def` … `end`. You can define 12 routines and 16 lists. A line, a variable, the text in a variable, and a routine body grow until that shell's memory is full. The shell prints `memory full` when it is. The shell you type into has 48 MiB for this text. HomeDesk's shell has another 48 MiB. Each of the 4 background scripts has 2 MiB. At the prompt, `inc` and `dec` are machine instructions. A TPL variable changes when you `set` it.

The full language is [TPL](TPL). The assembler is [TASM](TASM).

## tasm, in one pass

```
tasm
mov rax, 6
mul rax, 7
prn rax
end
```

`end` assembles and runs. Home cancels. No `in`, no `out`, and no memory operands. `beep 880 100` is the speaker. Unresolved labels do not run.

## Connect commands

One line can run several commands. A connector is a word with spaces around it. Words inside quotes are text, not connectors.

| Kind | Words | What the next command does |
| --- | --- | --- |
| Always | `and` `also` `plus` `but` `yet` `however` `although` `after` `before` and `;` | It runs. |
| Only if the last command worked | `then` `so` `therefore` `thus` `because` `do` | It runs when the previous one succeeded. |
| Only if the last command failed | `or` `else` `otherwise` `nor` | It runs when the previous one failed. |

Two words can be one connector: `and then`, `and so`, `and also`, `or else`, `but then`.

```
dir and space
eko hi or eko bye
mkdir work then put work/note.txt hello
```

`|` also runs the next command, in order. It does not feed printed text into the next command. The default pipe count is 1, so `dir | space` prints `pipes is 1` until you raise it:

```
pipes 4
dir | space
pipes 0
```

`pipes 0` means no limit. `if`, `when`, `unless`, `until`, and `while` keep their own `then` and `do`. Those lines are not split as connectors.

The dictionary is [Commands](Commands).

## Both languages, one line at a time

TPL and tasm are one runner. You do not switch modes.

A line whose first word is a machine instruction runs as tasm. A line whose first word is a shell word runs as TPL. You can mix them in a script and in a `def`.

```
eko before
mov rax, 6
mul rax, 7
prn rax
eko after
```

```
def pulse
eko tick
tasm
beep 440 50
end
eko done
end
call pulse
```

| Form | Language |
| --- | --- |
| `eko`, `set`, `math`, `put`, `run` | TPL |
| `mov`, `add`, `prn`, `beep`, `rax = 3` | tasm, even with no `tasm` line above it |
| `call greet infinit` | TPL. No comma. |
| `call twice 21, 0` | tasm, because of the comma |
| `and` or `or` as the first word | tasm bitwise op |
| `and` or `or` between two commands | A connector |

`tasm` with no arguments records until `end`. Home cancels. `tasm file.tasm` runs that file the same way `run` does. Some plain `eko`, `set`, `math`, and `if` lines are lowered to machine code when the line has no connector. The longer pages are [TPL](TPL) and [TASM](TASM).

## After you are in

```
dir
mkdir work
put work/note.txt hello
open work/note.txt
ted work/note.txt
run scripts/whatsnew.tpl
homedesk
link on
clank example.com
```

`link on` starts the ethernet client. `clank` fetches a page. It is a client. Mail, repos, and sites listen on UDP ports 7421, 7422, and 7424. `logout` returns to the login prompt. `off` powers down when the account may halt.

## The rest of the book

| Page | What it is |
| --- | --- |
| [Files](Files) | The same file rules, on their own page |
| [Walkthroughs](Walkthroughs) | Boot, desktop, network, marts, hosting, and changing the OS |
| [Checksums](Checksums) | Check a download before you boot |
| [Marts](Marts) | Share downloads alone, or as a pool |
| [Boot the two disks](Boot-Images) | Start the boot disk and the data disk without the ISO |
| [Getting started](Getting-Started) | Boot and the first commands |
| [TPL](TPL) | Scripts, defs, and limits |
| [TASM](TASM) | The assembler |
| [Commands](Commands) | Every command, most used first |
| [User manual](User-Manual) | The long reference |
| [ted](Ted) | Editor keys |
| [HomeDesk](HomeDesk) | The desktop |
| [Networking](Networking) | Link, repos, marts |
| [Clank](Clank) | The web client |
| [Mail](Mail) | InfinitMail |
| [Boot](Boot) | QEMU and bare metal |
| [What's new](What-Is-New) | What 0.0003 changed |
