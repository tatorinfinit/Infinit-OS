> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# Walkthroughs

Turn the machine on and follow along. Each part starts in plain language, then repeats the same steps with the real commands.

Login on a new disc is `root` / `root`. The prompt is `>`. The shell answers as soon as you type.

## 1. Turn it on

**If you are new.** Put the disc in, or start it in QEMU, and wait until it asks who you are. Type `root`, press Enter, type `root`, press Enter. You should see `>`.

**The same thing, in detail.**

| Where | What to do |
| --- | --- |
| From the source tree | `./infinit` boots the hard disk. `./infinit iso-boot` boots the ISO as a CD. |
| A DVD | Burn `infinit-os-0.0003.iso` and pick it in the firmware menu. |
| USB | Do not `dd` the ISO. `./write-usb` writes the boot `.img`. |

Click the QEMU window so the keyboard reaches the machine. `help` prints `tpl 0.0003`. `ruby` prints the name of the system you just started: infinit OS 0.0003. The shell, the files, and the desktop on this disc are that system.

### If the keyboard does nothing

Click the window once. On QEMU, Ctrl+Alt gives the mouse back to your other system. Click the infinit OS window again to type.

### What a good boot shows

```
infinit OS
0.0003
booting
ready
user:
```

`ready` means the kernel finished. `user:` is the login. A blank firmware screen means the boot disk was not the disk QEMU started from.

## 1b. Boot the two disks, without the ISO

Some people want the boot disk and the file disk as two files. Those downloads, the QEMU line, and the USB steps are on [Boot images](Boot-Images).

You need both files. `infinit-os-0.0003.img` is 8,388,608 bytes and starts the kernel. `infinit-os-0.0003-data.img` is 67,108,864 bytes and holds the accounts, scripts, desktop, and manuals. The boot disk alone reaches a shell with no seeded files.

Put the data disk next to the boot disk and keep `-data` in the name. `./infinit /path/infinit-os-0.0003.img` attaches that sibling. A hand-written QEMU line puts the boot disk on AHCI port 0 and the data disk on AHCI port 1, with `-boot order=c`.

Write only the boot disk to a USB stick (`./write-usb /dev/sdX`). The data disk stays a second SATA disk. Do not write the ISO to the stick. Do not write the data image over the stick.

## 2. Log in and leave

```
user: root
pass: root
```

| You type | What happens |
| --- | --- |
| `logout` | Back to the login prompt. In a separate HomeDesk shell, only that window ends. |
| `halt` `quit` `bye` | Leave the shell. The account must be allowed to halt. |
| `off` | Powers down and does not return. The account must be allowed to halt. |
| `exit` | Asks you to press Esc to leave. Enter stays. |

## 3. Move around

**If you are new.** `dir` shows the names here. A folder name ends with `/`. `cd scripts` goes into that folder. `pwd` prints the path you are in. `cd ..` goes back up. `open` shows a file and does not change it. `put note.txt hello` makes a small file whose whole text is `hello`. A name cannot contain a space or a slash, and it can be at most 39 characters.

Do this once, in order, and watch the screen after each line:

```
dir
cd scripts
pwd
open hello.tpl
cd ..
mkdir work
put work/note.txt hello
open work/note.txt
stat work/note.txt
```

`open hello.tpl` prints `eko hello from scripts/`. `stat` prints the size in bytes. `open` of a missing name prints `no file`. `open` of a folder lists the names and leaves you where you were. Text bigger than 100000 bytes prints `File is large`. A zero byte inside the file prints `Not a text file`.

`put` and `write` replace the whole file. The text after the name is at most 159 characters. `ok` means it was stored. A folder with that name fails. `ted work/note.txt` opens the editor. Ctrl+S saves. Ctrl+Q quits, and a second Ctrl+Q quits when the buffer is still dirty. Arrow keys move in the editor. Home, End, PgUp, and PgDn move too.

`del work/note.txt` removes that file. `del` of a folder fails until the folder is empty. `ren` and `copy` stay in the current folder. A slash in either name is rejected. Copying onto a name that already exists fails.

**The same thing, in detail.**

```
dir
cd scripts
pwd
cd ..
open readme.txt
put note.txt hello
ted note.txt
```

| Command | Does |
| --- | --- |
| `dir` or `ls` | List names. A folder ends with `/`. |
| `cd path` | Go there. `cd` with no path prints where you are. `pwd` does that too. |
| `-dir` | Go to the parent. |
| `+dir` | Go back to the directory you left. |
| `mkdir work` | Make a folder. |
| `open name` | Print text, or show a picture that fits. It does not change the file. |
| `put name text` | Store that text. At most 159 characters. `write` is the same. |
| `ted name` | Editor. Ctrl+S saves. Ctrl+Q quits. |
| `del name` | Delete. A folder must be empty. |
| `ren old new` | Rename in this folder. |
| `copy a b` | Copy in this folder. |
| `stat name` | Size in bytes. |
| `space` | Free space on this disk. |

`file.tpl` by itself is rejected. Use `./file.tpl` or `run file.tpl`.

## 4. The desktop

**If you are new.** Type `homedesk` and press Enter. The picture stretches when the screen size changes. Click cabbagé to open the folder you are in. Right-click an empty spot for Shell. Right-click a file for Open, Copy, Cut, Paste, Move, Delete, Rename, Edit, Properties, stamps, and Add wall. Arrow keys move through those menus. Enter runs the row. Esc leaves the desktop and returns to `>`.

The shell window opens with `infinit OS 0.0003`. It is a separate process. Right-click, then Shell preferences, then Same process, if you want it to share the text shell. That choice is saved in `homedesk.shell`.

**The same thing, in detail.** `homedesk` needs a login. The floor is 640×480. The picture that opens is `/backgrounds/infinit.png`, and the fit is stretch, so a new resolution resamples it. A size looks like `homedesk 16:9 1920*1080`. The aspect and the size go together. After a size change the desktop asks you to keep it or revert it. No answer for 15 seconds reverts. F9 asks the same question.

Walk the desk once:

1. Type `homedesk`.
2. Click the round Home button. The launcher opens on cabbagé.
3. Press Right. The highlight moves to the next launcher row. Left moves back. Enter runs the highlighted row. Enter on cabbagé opens the folder you were in.
4. Click a folder to enter it, a file to open it, and `..` to go up.
5. Right-click a file. A gray menu appears. Down moves the highlight. Enter runs that row. Open, Copy, Cut, Paste, Move, Delete, Rename, Edit, Properties, stamps, and Add wall each do that action. Rename and Move ask for a name and do not open the shell.
6. Right-click empty desk and choose Shell. The window title is `shell` and the first line is `infinit OS 0.0003`. Type `dir` and Enter. That window is its own process. Right-click it, then Shell preferences, then Same process, if you want `cd` and `quit` to affect the text shell. The choice is the file `users/<you>/homedesk.shell`.
7. Press C for the compositor. Color, then neon, is the pointer rim. The pointer keeps a light core and a soft shadow when the rim is none.
8. Press Esc until you are back at `>`. A bare Esc with nothing open leaves the desktop. Do not press Esc to cancel a menu if you meant to stay. Close the menu first.

Keys while the desk is focused: arrows move the menu, the launcher, search, then the icons. Ctrl+arrows move the pointer. `+` and `-` change pointer speed. H hides icons. R refreshes the folder. Z closes the focused window. Full notes are on [HomeDesk](HomeDesk).

## 5. The network

**If you are new.** Type `link on`. That turns the ethernet client on. Then `clank example.com` shows that page as text. Press `q` or Esc to come back. `download http://example.com/a.txt` saves the file in the folder you are in.

**The same thing, in detail.** The card is an RTL8139. `link on` asks for an address. In QEMU, if that fails, the guest uses `10.0.2.15`. `clank` is a web client. infinit OS does not listen for incoming TCP connections. Pages that are not a raw address go out through the QEMU page helper.

```
link
link on
clank example.com
download http://example.com/a.txt
download http://example.com/a.txt to here as page.txt
```

| Words | Does |
| --- | --- |
| `link` | Print the address, or `link down`. |
| `link on` / `link off` | Open or close the card. |
| `clank host` | Fetch a page. `q` or Esc returns. |
| `download` `dl` `get` `fetch` | Save a page. Default folder is the one you are in. |
| `download to DIR` | Remember that folder until you say `to here`. |
| `tether` | Runs `tether.tpl`. `tether on` is `link on`. |

`link usb` only prints a note. A phone USB tether is not implemented.

## 6. Sharing files

There is no `apt`, no store, and no package database. A “package” here is a file you publish from your account and someone else gets by name.

**If you are new.** On the machine that has the file:

```
link on
repo name myfiles
repo publish note.txt
repo host on
```

On the other machine, after `link on`, join the address `link` printed on the first machine and get the file. That address is not `10.0.2.15`. `10.0.2.15` is the address a default QEMU window gives itself. Two QEMU windows do not share an Ethernet.

```
repo join ADDRESS
repo search note
repo get note.txt
```

Run `marts list` or `repo search` on the host while the other machine gets the file. The shell reads the card during those commands, and once after each command. It does not read it while the prompt sits idle.

**The same thing, in detail.** Published files live in `users/<you>/repo/public/`. `repo publish` appends `name size` to `public/manifest`. `repo unpublish` deletes the file and leaves that line. `repo host on` is what serves, on UDP port 7422, and only while a command is polling. `repo get` saves into `users/<you>/repo/download/` unless `repo to` changed it, and prints that path. There is no `repo sync`. `repo invite CODE` makes the host ignore a search or get that lacks the code. `repo join` still prints `joined` either way. `repo stealth on` skips the discovery announcement.

| Command | Does |
| --- | --- |
| `repo name NAME` | The name people see. |
| `repo publish path` | Copy that file into `public/`. `put` and `add` are the same. |
| `repo unpublish NAME` | Remove it. `rm` is the same. |
| `repo host on` / `off` | Serve, or stop serving. |
| `repo list` | Names in `public/`. |
| `repo join IP [CODE]` | Remember that peer. |
| `repo search words` | Ask the pool. |
| `repo get FILE [IP]` | Fetch it. |

## 7. Servers

infinit OS does not open a TCP port and wait. A “server” here is a UDP reply that runs only after you turn that service on.

| You want | You type | Port |
| --- | --- | --- |
| Share published files | `repo host on` | UDP 7422 |
| Share a site | `repo site host on` | UDP 7424 |
| Be reachable for mail | `mail on` | UDP 7421 |
| Announce a public pool | `repo pool name NAME` then `repo pool public` | UDP 7422 |

`mail on` sends presence. It is not an SMTP server. The page proxy on port 80 is the host helper used by QEMU, not a web server inside infinit OS.

## 8. Names and domains

Two different things are called names.

**Mail domains.** `mail setup` only accepts five domains: `infinit`, `eko`, `mail`, `ekomail`, and `infinitmail.net`. You do not register one. You pick one.

```
mail setup me infinit Me
mail on
mail who
mail chat me@infinit hello
```

That address is `me@infinit`. `mail domain eko` switches the domain later, still only to one of those five. This is not internet DNS. `me@gmail.com` is not an infinit OS mailbox.

**Site names.** A site is a folder of pages, `users/<you>/site/`. Other machines open it with `clank p2p://user/page` or, after you join a pool, `clank pool://pool/user/page`. `clank` can also take a short name and look for that site. Again, that name is inside infinit OS. It is not a DNS domain you buy.

## 9. Marts

A mart is the list of public pools this machine has heard. One person can share files with no pool. A pool is that same sharing under a name. The commands, the config file, and when the shell is actually listening are on [Marts](Marts). At most 32 public pools are remembered. The list is rebuilt each time you ask. It is not a separate disk. Run `marts list` on both machines at the same time. The prompt does not listen while it sits idle.

**If you are new.** A pool is a name a few machines share so they can find each other’s files and sites. You make the pool public, and other people see that name in the mart.

On the machine that owns the pool:

```
link on
repo pool name lab
repo pool public
repo publish note.txt
repo host on
```

On another machine:

```
link on
marts list
marts add lab
repo search note
repo get note.txt
```

**The same thing, in detail.**

| Command | Does |
| --- | --- |
| `marts list` | Ask the network and print public pools. `marts ls` is the same. |
| `marts add NAME [IP]` | Use that pool. `join` and `use` are the same. |
| `marts search words` | Search sites in the pool network. |
| `repo pool private` | Hide the pool from marts. |
| `repo pool add IP` | Add a peer to your pool. |

`mart` and `marketplace` are the same command as `marts`. A private pool does not show up in `marts list`.

## 10. Host a site

**If you are new.** Put a page in your site folder, turn the site on, and tell the other person your name.

```
put users/root/site/hello.html hello
repo site host on
repo site list
```

The other machine, after `link on` and a join:

```
clank p2p://root/hello.html
```

**The same thing, in detail.** `repo site put file` publishes a page into `users/<you>/site/`. `repo site host on` answers on UDP 7424 while a command is polling, the same way a repo host does. A `.tpl` page expands `$variables` from the shell when it is served. `clank search words` looks through the pool network. `repo site host off` stops serving.

## 11. Change the OS

You may read the source and change it for yourself. The license is `LICENSE` in the repository. The short form:

| You may | You may not, unless the author says so in writing |
| --- | --- |
| Use it on your own computers, including at a business, as the system you run | Sell the OS, or sell a changed copy |
| Run it on a server you operate | Distribute it for a business or for a school as if you were the publisher |
| Change it for personal, non-commercial use | Rebrand it, remove the copyright, or present it as your own operating system |
| Share an unchanged copy for personal, non-commercial use, with this license included | Give someone else the right to sell it |
| Fork it for personal, non-commercial use, keep this license, and name the original author | Distribute a fork for commercial or educational publishing |

A fork must not imply that the author endorses it.

The kernel source in this repository is `boot/`. `./make` compiles it. The seeded files are already on the release data disk. This repository does not include `guest/`, and `./infinit-build` is not in the tree. Do not `dd` the ISO to a USB stick.

Changing the system on your own machine is allowed. Shipping that changed system as a product, or calling it something other than infinit OS, needs written permission from the author. The license text is the rule. This page is only the map.