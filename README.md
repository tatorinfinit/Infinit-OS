# infinitmart

Search the name infinitmart. Take a file when you mean to.

The pool name is infinitmart. The main port is 7422. On the 0.0003 disc every machine uses 7422, so `marts list` can show the name while the host is inside `marts list` at the same time. A heard line is the pool, the repo name, and the address.

HTTP uses port 80 when the address names no port. A machine of your own can use any port. Write it in the address:

```
download http://ADDRESS:PORT/FILE
```

## Take a file from this branch

In the shell, set the request, then type `run mart`.

```
set act = gh
set name = public/update.tpl
set ok = yes
run mart
```

That fetches `http://10.0.2.100/gh/public/update.tpl` into `users/YOU/download`. The address is 38 characters. This disc keeps one address piece at 63 characters, so the short form fits. A raw GitHub address is longer and is split on this disc.

`ok` must be `yes`. The fetch replaces a file of the same name. `stat` the saved path. Place it with `update.tpl` onto a free hold.

`name` is any path on this branch, such as `README.md` or `public/mart.tpl`. The helper prefix is 21 characters, so the path can use the rest of the 63.

The helper is port 80 in the QEMU window. It answers when the machine that started `./infinit` is running a page helper that fetches. A window already open keeps the helper it started with. Open the next window after that helper is in place. `download fail` means nothing was saved.

## Any other address

```
set act = url
set url = http://10.0.2.100/mine/README.txt
set ok = yes
run mart
```

`url` is one address with no spaces, at most 63 characters on this disc. A domain goes through the window helper. A literal IP talks HTTP directly, so another person's machine can host the file:

```
download http://192.168.1.20:8080/note.txt
```

Port 80 is the usual port. The port in the address is the one the shell uses.

## Search infinitmart

On the host, type these yourself. Hosting stays off until you type `repo host on`.

```
link on
repo on
repo name infinitmart
repo pool name infinitmart
repo pool public
```

Copy `public/manifest` into `users/YOU/repo/public/` and put the files beside it. `repo host on` reads that manifest. `repo publish` appends a second line for a name already listed, so skip it for these files. Stay inside `marts list`.

On the other machine, in that same moment:

```
link on
set act = list
run mart
set act = join
run mart
set act = search
set q = update
run mart
set act = get
set name = update.tpl
set ok = yes
run mart
```

`marts add infinitmart` is the join. `repo search` looks for a file word. `repo get` saves into the download folder. A quiet list means the host was not inside `marts list`. `10.0.2.15` is this QEMU guest. `10.0.2.2` is the gateway. The prompt does not listen by itself.

## The files

| File | What it is |
| --- | --- |
| `public/manifest` | `name size` lines. The program reads this. |
| `public/mart.tpl` | The prompts. `run mart` |
| `public/mart-help.txt` | The same steps as text. |
| `public/update.tpl` | Safe replace onto a free hold. |

`set act = files` prints the names with no network. `set act = port` prints the port rules. `set act = host` prints the host lines and does not turn hosting on.

More on pools and ports: https://github.com/tatorinfinit/Infinit-OS/wiki/Marts
