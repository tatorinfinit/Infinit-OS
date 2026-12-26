# Search this mart

Copy `public/` onto a machine, or run `mart.tpl` and follow the lines it prints.

The branch is the catalog the shell reads. `public/manifest` is the size list. Each line is a file name, a space, and the size in bytes. The files sit in that same `public/` folder. The shell loads at most 400 bytes of the manifest and at most 32 lines.

| File | What you get |
| --- | --- |
| `update.tpl` | Replaces one live file. It copies the old bytes to a free hold first, tells you each step, and leaves the hold in place. |
| `mart.tpl` | Asks before a fetch. `list`, `files`, `search`, `get`, and `host`. |
| `mart-help.txt` | The same steps as a text file you can open. |

## Search

On GitHub, the file names on this branch are the catalog.

On a machine that can hear the host:

```
link on
marts list
repo search update
```

`marts list` prints `marts public`, then `pool repo-name address` for each pool it heard. The host runs `marts list` or `repo search` at the same time. A prompt that is only waiting does not listen.

A hit looks like `repo NAME FILE SIZEb whole`. A file of 1100 bytes or less is whole. A larger one is sent in 1024-byte pieces.

`set act = files` then `run mart` prints the three names with no network.

## Install

```
set act = get
set name = update.tpl
set ok = yes
run mart
```

`repo get` saves `users/<you>/repo/download/update.tpl` and replaces that download name if it is already there. `mart.tpl` does not fetch until `ok` is `yes`. It does not publish, delete, or edit the kernel.

When the line says `saved`, `stat` that path. To move it onto a name you already use:

```
set upd = apply
set src = update.tpl
set dst = livefile.tpl
set hold = livefile.bak
set kind = tpl
run update
```

`src`, `dst`, and `hold` are three different leaf names in the current directory. If `hold` already exists, nothing is copied and nothing is deleted. If the new copy fails, the old bytes are put back and the hold stays.

`set act = help` then `run mart` prints every prompt.

## Host

Copy `manifest`, `update.tpl`, `mart.tpl`, and `mart-help.txt` into `users/<you>/repo/public/`.

```
link on
repo on
repo name YOURNAME
repo pool name YOURPOOL
repo pool public
repo host on
marts list
```

`repo host on` reads the manifest that is already in `public/`. `repo publish` appends another `name size` line when the name is already listed, so leave these four files as they are. `repo list` shows the folder, including `manifest`.

The other machine uses the address `link` printed on the host. `repo join ADDRESS` prints `joined` when the packet is sent. A host that set `repo invite CODE` ignores a search or get that omits the code. Send it with `repo join ADDRESS CODE`.

`10.0.2.15` is the address one QEMU window gives that guest. A second window is another guest with the same address. `10.0.2.2` is the QEMU gateway.

The long mart notes are on the wiki: https://github.com/tatorinfinit/Infinit-OS/wiki/Marts
