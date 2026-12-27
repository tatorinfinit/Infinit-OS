> [Home](Home) · [Start](Getting-Started) · [Walkthroughs](Walkthroughs) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# Command reference

Every word the 0.0003 shell accepts, most used first. Type one. It runs. `help` prints `tpl 0.0003`. `help name` prints the one-line form when that topic exists.

The first word picks the language. If that word is a tasm operation, the line runs as tasm and the shell command of the same spelling is not used. That is why `time`, `sound`, `beep`, `inc`, and `dec` are listed with the processor.

A line that is empty or starts with `#` does nothing. `rem` is a comment too.

## 1. Every time you sit down

| Command | Does |
| --- | --- |
| `help` | Prints `tpl 0.0003` and the short map. |
| `ruby` | Prints the OS, the file system, the screen, and the shell. `ruby search [local\|net\|both] query` searches. |
| `eko` `echo` `say` | Print the rest of the line. `$name` expands. They do not create a file. |
| `dir` `ls` | List this folder, or the folder you name. A directory ends with `/`. |
| `cd` | Go to a path. With no path, print where you are. |
| `pwd` | Print where you are. |
| `open` | Show a text file, or a picture that fits. Does not change the file. |
| `put` `write` | Store the rest of the line as that file. At most 159 characters. |
| `ted` | Edit a file. Ctrl+S saves. Ctrl+Q quits. A missing file starts empty. |
| `run` `boot` `bare` | Run a script. Searches the name, then `.tpl`, then `.tasm`, then `scripts/`. |
| `./file` | Run that file. `file.tpl` alone prints `use ./ or run`. |
| `homedesk` `HomeDesk` | Open the desktop. Esc returns to `>`. |
| `logout` | Back to the login prompt. A separate HomeDesk shell ends only that window. |
| `clear` `cls` | Clear the screen and print the banner. |
| `home` | Cancel a recording and clear the screen. This is not Esc. Esc leaves HomeDesk. |

## 2. Join two commands

A connector is a whole word with spaces around it. The same word inside quotes is text. `if`, `when`, `unless`, `until`, and `while` are not split. Their `then` and `do` belong to that statement.

| Kind | Words | Next command |
| --- | --- | --- |
| Always | `and` `also` `plus` `but` `yet` `however` `although` `after` `before` `;` | Runs |
| On success | `then` `so` `therefore` `thus` `because` `do` | Runs when the previous command succeeded |
| On failure | `or` `else` `otherwise` `nor` | Runs when the previous command failed |

Pairs that count as one connector: `and then`, `and so`, `and therefore`, `and thus`, `and do`, `and also`, `and plus`, `and yet`, `or else`, `or otherwise`, `but then`, `but also`, `but yet`.

`|` runs each side in order. It does not pass printed text across. `pipes` prints the stage limit. `pipes 4` allows four stages. `pipes 0` or `pipes unlimited` removes the limit. `pipe` and `pipeline` are the same command.

`and` or `or` as the first word of a line is tasm bitwise math, not a connector.

## 3. Files

| Command | Does |
| --- | --- |
| `-dir` | Go to the parent and print the path. |
| `+dir` | Return to the directory you left. |
| `mkdir` | Make a folder. |
| `del` | Delete a file. A directory must be empty. `rm` is not this command. |
| `ren` | Rename in this folder. |
| `copy` | Copy in this folder. A directory is rejected. |
| `paste` | Paste the staged name in this folder. |
| `move` | Move in this folder. |
| `stat` | Print the size. A directory prints `is a directory`. |
| `space` | Free sectors on this disk. |
| `alloc` | Create a file of the given number of bytes. |

A leaf name is 1 to 39 characters. It cannot contain a space or a slash.

## 4. The language

| Command | Does |
| --- | --- |
| `set` | `set name = value`. Names and text grow until the shell's memory is full. |
| `math` | Integer `+ - * / % **`. `^` is xor. |
| `fmath` | Decimal arithmetic of any size. Ctrl+Z cancels. |
| `input` | Read a line into a variable. |
| `if` `when` `unless` | Test. `else` is the other branch. |
| `until` `while` | Loop until `end`. |
| `break` | Leave the loop. |
| `continue` | Next pass of the loop. |
| `def` `edit` | Define a routine until `end`. `$1` through `$9` are arguments. |
| `call` | Call a routine. A comma in the arguments makes the line tasm instead. |
| `list` | Record lines until `end`. |
| `goto` | Jump to a label in the script. |
| `end` | Close a block. Alone at the prompt it does nothing. |
| `else` | The other branch. Alone at the prompt it does nothing. |
| `reset` | Drop variables, lists, and defs. |
| `defaults` `default` `preset` `presets` | Save and reuse command presets. |
| `param` `params` `pmem` | `on`, `off`, `build`, `runtime`, `clear`, `status`, `toggle`. |
| `speed` `bench` | Time the command that follows. |
| `sleep` | Pause. A bare number is seconds. `ms`, `min`, `hour`, and `us` select the unit. |
| `calc` `calculate` `cacl` | A calculator. Ctrl+Z cancels. Esc stops it. |
| `go` | Expand `$variables` in the rest of the line and run that line. |
| `compile` | Write a `.tasm` version of a `.tpl` file. |
| `direct` | Run one line, or record until `end`. Home cancels. |
| `rem` | Comment. |

`inc` and `dec` as the first word are tasm register operations, not variable math. Use `math` to change a variable.

## 5. Leave, keys, and jobs

| Command | Does |
| --- | --- |
| `keys` `key` | Print the key summary. `keys reset` resets that note. |
| `prompt` | `user`, `dir`, `last`, `off`, or bare `prompt` to reset. `prompt nolast` stops saving the command line. |
| `paper` | Bare `paper` clears the screen. `paper 0-15` sets the background. |
| `halt` `quit` `bye` | Leave the shell. Needs halt permission. |
| `off` | Power down. `cli` then `hlt`. Does not return. Needs halt permission. |
| `exit` | Press Esc to leave. Enter stays. |
| `task` | Run a script in the background. Text grows until that job's 2 MiB pool is full. |
| `tasks` | List jobs. The interactive desk shell prints as `1 shell shell`. |
| `hault` | Stop one job, or all of them when no name is given. |
| `kill` `stop` `abort` | Stop the running job. |
| `cont` | Continue a job. `cont back` and `cont fg` pick which one. |
| `wait` | Prints `joined`. |
| `sh` | Prints `no shell`. There is no second shell command. |
| `recall` | Command recall. |
| `schedule` | Save and restore session state. |
| `settings` | Session preferences. |

## 6. The desktop, the screen, and sound

| Command | Does |
| --- | --- |
| `homedesk` | Desktop. See [HomeDesk](HomeDesk) and [Walkthroughs](Walkthroughs). |
| `theme` `scheme` `mood` `feel` `palette` | Screen colors. `infinit` is the default. `theme save` stores it. |
| `ink` `color` | Set the ink. |
| `blink` `flicker` `hz` | Blink the screen at a frequency. |
| `monitor` | Screen status and flicker. |
| `screen` | Screen status. |
| `shot` `screenshot` | Dump the text screen. |
| `display` | This word is tasm, not the screenshot. Use `shot`. |
| `saver` `screensaver` `ss` | Screen saver. |
| `png` | Show a PNG. |
| `infhose` `house` | Play an infhose clip. |
| `draw` | A wire model. `draw drive` is the land drive. |
| `mouse` | Pointer and keyboard status. `mouse at` stores `mx`, `my`, and `mbtn`. |
| `sound` `headphone` `phones` | tasm. `on`, `off`, or `toggle`. |
| `beep` `spk` | tasm. A tone. |
| `tone` `note` | tasm. A note. |

## 7. Reach another machine

There is no command named `server`. Hosting is the `on` form below. Walkthroughs are on [Walkthroughs](Walkthroughs).

| Command | Does |
| --- | --- |
| `link` | Print the address, or bring the card up with `link on`. `link off` closes it. |
| `tether` | Run `tether.tpl`, or pass `on`, `off`, or `usb` through to `link`. |
| `clank` | Fetch a page. Client only. |
| `download` `dl` `get` `fetch` | Save a fetched page into the current directory. |
| `repo` `repos` `repository` | Publish, host, join, search, and get files. UDP 7422. |
| `marts` `mart` `marketplace` | List and join public pools. |
| `mail` `infinitmail` `imail` | Mail and chat. UDP 7421. |
| `chat` | The short form of mail chat. |
| `cable` `talk` `serialchat` | Text over the serial cable. |
| `eko net` | UDP text to another infinit OS machine. Port 7425. |

Mail domains are only `infinit`, `eko`, `mail`, `ekomail`, and `infinitmail.net`. `mail setup name domain [nick]` creates the address.

## 8. People

| Command | Does |
| --- | --- |
| `user` | Who you are. `user add`, `user del`, `user list`, `user hide`, `user show`. |
| `users` | The account list. |
| `adduser` `deluser` | Create or remove an account. Root cannot be removed. |
| `admin` `unadmin` | Grant or remove admin. Root only. |
| `account` | This account. `account pass OLD NEW` changes the password. |
| `permit` `caps` `permission` | `grant`, `revoke`, `inherit`, `who`. |
| `gov` `democracy` | Proposals and votes. Root stays locked. |

The seeded login is `root` / `root`.

## 9. The processor

`tasm`, `asm`, and `tatorsasm` record until `end`. Home cancels. `tasm on` starts that recording. `tasm off` stops it. `tasm file.tasm` runs the file the same way `run` does.

`in` and `out` are not assembled. Decimals stay in `fmath`. A line that starts with `:` is a label. `rax = 3` is tasm.

Inside a tasm block, `halt` and `ret` return from the machine code. At the prompt, `halt` is the shell command that leaves the shell.

| Operation | Does |
| --- | --- |
| `mov` `mov8` `mov16` `mov32` `mov64` | Copy a value into a register. |
| `add` `sub` `mul` `imul` `div` `idiv` `mod` | Arithmetic. |
| `and` `or` `xor` `shl` `shr` `not` `neg` | Bitwise. As the first word, `and` and `or` are these, not connectors. |
| `inc` `dec` | Add or subtract one from a register. Bare, that register is `rax`. |
| `cmp` | Compare. |
| `jmp` `je` `jne` `jl` `jge` `jle` `jg` `ja` `jbe` | Jump. |
| `prn` | Print a register. |
| `bind` | Bind a name. |
| `equ` `define` | Name a value. |
| `call` | With a comma, a machine call. Without a comma, a TPL routine. |
| `ret` | Return from the machine code. |
| `time` `date` `clock` | Show the clock, or `time set YYYY-MM-DD HH:MM:SS`. |
| `cmos_r` `cmosr` `cmos_w` `cmosw` | Read or write a CMOS register. |
| `beep` `spk` `tone` `note` `sound` `headphone` | Sound. |
| `fbmode` `fb_mode` `fbjit` `fb_compile` `fbcompile` | Framebuffer mode and compile. |
| `fbpx` `fbpixel` `pixsub` `pixelsub` `dot` `subpx` `subpixel` `display` `gui` | A pixel or a sub-pixel. |
| `roundbox` `rbox` | A rounded box. |
| `stream` `width` `bits` | Stream width. |

## 10. The framebuffer

`fb` with no arguments prints `fb mode|objects|monolith|px|file|net|eko …`.

| Word | You type |
| --- | --- |
| `mode` `res` `resolution` | `fb mode W H`, optionally a virtual size. |
| `monolith` | One framebuffer. |
| `objects` `object` `pxmode` | One object per pixel. |
| `store` `pxinfo` `info` `size` `dims` | How many live pixels, and the save folder. |
| `px` `obj` | `fb px x y`, then a color, `get`, `name`, `tag`, `lock`, `file`, or `addr`. |
| `subpx` `subpixel` | `rgb`, `bgr`, `rgbw`, `pentile`, `vstripe`, `bayer`, `delta`, `alpha`, `quad`, `single`, or `off`. |
| `pixsub` `dot` | `fb pixsub x_milli y_milli [color] [op]`. |
| `file` `dir` `folder` `save` `load` `ifs` `saveall` `persist` | Save or load pixel objects. |
| `clearobj` `pxclear` | Clear the objects. |
| `clone` `link` `scatter` `mirror` `byname` `find` | Copy, join, scatter, or look up a pixel. |
| `net` `listen` `peer` `send` `push` `recv` `pull` | UDP 7425. `bcast` and `broadcast` are the open peer. |
| `compile` `jit` | Compile the present path. `jitoff` and `uncache` turn it off. |
| `show` `present` `pump` `release` | Put the picture on the screen. |
| `clear` `ink` | Clear, or set the color. |
| `pixel` `line` `box` `round` `roundbox` `rbox` `peek` | Draw or read one pixel. |

## 11. Disks

`part` lists disks. `disk`, `drives`, and `drive` do that too. `format` erases the current file disk and prints `formatted`.

`install` is how infinit OS is written onto another disk. The words `linux`, `windows`, `bsd`, and `other` are labels for what the partition table looks like. They are not names of this operating system. The explanation is on [Home](Home).

| Command | Does |
| --- | --- |
| `install` | Open the installer. `end` leaves it. |
| `install look` | Show the disks. |
| `install keep N` | Leave disk N alone. |
| `install delete linux drive N` | Wipe that disk only if it is labeled `linux`. Otherwise it prints `not that os`. |
| `install delete windows drive N` | The same rule for a Windows label. |
| `install delete bsd drive N` | The same rule for a BSD label. |
| `install delete other drive N` | The same rule for `other`. |
| `pages` `pagetable` `paging` | The page-table note. |

An infinit files disk is left alone. The disc you booted from stays.

## 12. Templates

| Command | Does |
| --- | --- |
| `template` | A command allow-list. `template allow`, `template run`, `template off`, `template on`. |
| `solo` | `solo on` or `solo off`. |

While a template is running, a command that is not allowed prints `template blocks` and does not run.

## Worked lines

These are the lines people type first, with what the shell does to them.

```
eko hello
```

Prints `hello`. Nothing is written to disk.

```
set name = ada
eko hello $name
```

Prints `hello ada`. `set` stores at most 32 names.

```
math 2 + 2
fmath 22 / 7
```

`math` prints an integer. `^` in `math` is xor. `fmath` keeps the decimal. Ctrl+Z cancels a long `fmath`.

```
dir and space
mkdir work then put work/note.txt hello
eko hi or eko bye
```

`and` always runs the next command. `then` runs it only after success. `or` runs it only after failure. The connector is a whole word. `and` as the first word of a line is tasm bitwise math.

```
run scripts/hello.tpl
./scripts/hello.tpl
```

Both print `eko hello from scripts/` after the script runs. `hello.tpl` with no `./` and no `run` prints `use ./ or run`.

```
tasm
mov rax, 6
mul rax, 7
prn rax
end
```

Assembles those lines and prints the product. Home cancels the recording. `end` with an open block does not run.

## Mail, in full

`mail`, `infinitmail`, and `imail` are the same. The mailbox is `users/<you>/mail/`. Mail starts off. Seal starts on. UDP port 7421. Bring the card up first with `link on`.

| You type | Does |
| --- | --- |
| `mail setup NAME DOMAIN [NICK]` | Creates the address. Domain is one of `infinit`, `eko`, `mail`, `ekomail`, `infinitmail.net`. |
| `mail domain NAME` | Switches to one of those five. |
| `mail on` / `mail off` | Presence on the network, or stop. |
| `mail who` / `mail online` | Who is here. |
| `mail add ADDR [NICK] [IP]` | Save a contact. |
| `mail chat ADDR text` | A short message. `chat ADDR text` is the same. |
| `mail send ADDR SUBJ body` | A longer message. |
| `mail share ADDR path [note]` | Share a small file. |
| `mail inbox` | List messages. |
| `mail open N` / `mail view N` | Print one, or a pager. PgUp and PgDn move. |
| `mail save N [dir]` | Save message N as a file. |
| `mail seal on` / `off` | Seal bodies. On is the start. |
| `mail rendezvous on` / `off` / `IP` | An introduction point. It does not read sealed bodies. |
| `mail help` | The live list. |

```
link on
mail setup me infinit Me
mail on
mail chat me@infinit hello
mail inbox
```

The address is `me@infinit`. A public internet mailbox is a different system.

## Repos and marts, in full

`repo`, `repos`, and `repository` are the same. Files you publish live in `users/<you>/repo/public/`. The host answers on UDP 7422. There is no `repo sync`.

| You type | Does |
| --- | --- |
| `repo name NAME` | The name people see. |
| `repo publish PATH` | Copy that file into `public/` and turn the host on. `put` and `add` are the same. |
| `repo unpublish NAME` | Remove it from `public/`. `rm` is the same here. |
| `repo host on` / `off` | Serve, or stop. |
| `repo list` | Names in `public/`. |
| `repo join IP [CODE]` | Remember a peer. |
| `repo search WORDS` | Ask the pool. |
| `repo get FILE [IP] [to DIR]` | Fetch it. A small file comes whole. A larger one comes in 1024-byte pieces. |
| `repo to DIR` | Where `get` writes. |
| `repo invite CODE` | Ask for this code on join and search. `invite off` clears it. |
| `repo stealth on` | Stop the discovery beacon. |
| `repo pool name NAME` | Name a pool. You are its admin. |
| `repo pool public` | The mart can list it. |
| `repo pool private` | The mart hides it. |
| `repo pool add IP` | Add a peer. |
| `repo pool` | Print the pool name, visibility, and peers. |
| `repo site put FILE` | Copy a page into `users/<you>/site/`. |
| `repo site host on` / `off` | Serve that folder on UDP 7424. |
| `repo site list` | Local pages and sites this machine has seen. |
| `marts list` | Ask for public pools. At most 32 are remembered. |
| `marts add NAME [IP]` | Join that pool. `join` and `use` are the same. |
| `marts search WORDS` | Search sites on the pool network. |

`mart` and `marketplace` are `marts`.

## HomeDesk keys

Typed while the desktop is the focus. The shell command is `homedesk`. Esc with nothing open leaves the desktop.

| Key | Does |
| --- | --- |
| Esc | Close the open menu, shell, or window. With nothing open, leave the desktop. |
| Arrows | Move the right-click menu, the launcher, search, then the icons. |
| Enter | Run the highlighted row. |
| C | Compositor. |
| Ctrl+/ | Path bar. |
| H | Hide or show icons. |
| R | Refresh the folder. |
| Z | Close the focused window. |
| M | Fill the screen or restore the window. |
| S | Suspend the window. |
| F9 | Ask to keep or revert the display size. |
| + / - | Pointer speed. |

Right-click rows, in order: Open, Copy, Cut, Paste, Move, Delete, Rename, Edit, Properties, stamps, Add wall. Empty-desk Shell opens the shell window. Shell preferences, then Same process, shares the text shell.
