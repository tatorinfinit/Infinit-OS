# Start and keep a mart

A mart is the list of public pools this machine has heard on the network. It is how a few machines find each other's downloads. It is not a shop, and it is not a disk of its own.

One person can share a file with no pool. A pool is that same sharing, under a name.

The public pool for this release is `infinitmart`. This disc uses UDP port 7422 for that meeting, on every machine. HTTP downloads use port 80, or the port written in the address: `download http://ADDRESS:PORT/FILE`.

To offer files under that name, copy `public/manifest` and the files it names into `users/<you>/repo/public/`, then type:

```
link on
repo on
repo name YOURNAME
repo pool name infinitmart
repo pool public
repo host on
marts list
```

`marts add infinitmart` joins it from another machine. Run `marts list` on the host at the same time. Leave `repo publish` out when the manifest you copied is already the list. Publishing again appends another line for the same name.

## The pieces

| Piece | Where it lives |
| --- | --- |
| The card | `link on`. The card is an RTL8139. `link` then prints `link` and this machine's address. |
| Your name | `repo name NAME` prints `ok`. Saved when the config is written. |
| Files you share | `users/<you>/repo/public/`. The host loads at most 32 manifest lines. |
| The size list | `users/<you>/repo/public/manifest`. Each new publish appends `name size`. |
| Where a get lands | `users/<you>/repo/download/`, unless you set `repo to`. |
| Peers | Up to 24 in memory. The config text is short, so a long peer list is cut when it is saved. |
| The mart list | Memory only. At most 32 public pools. It is empty after a reboot until `marts list` hears them. |
| The wire | UDP port 7422. A public pool sends `IR01M`. `marts list` sends `IR01N`. |
| Sites | UDP port 7424, folder `users/<you>/site/`. Optional. |

There is no mart server and no `repo sync`. The guest does not listen in the background.

`repo_poll` runs once after each shell command, and inside `marts list`, `marts add` when it is looking up a name, `repo search`, and `repo get`. It does not run while you are only sitting at the prompt. Each of those loops reads whatever is already on the card and returns. Two machines meet when both are inside one of those commands at the same time. Repeat `marts list` on the host while the other person runs `marts list` or `repo get`.

`repo_poll` also does nothing until `repo on`, `repo host`, or a site host is set. `repo publish` and `repo host on` set that. `marts list` sets it too.

## What is still there after a reboot

`repo publish`, `repo host on`, `repo pool`, and `repo join` write `users/<you>/repo/config`. The file can hold the name, stealth, host flag, invite, download folder, pool name, public or private, admin, engine, and peers.

Boot does not read that file. `repo on`, `repo host on`, and `repo search` do. `marts list` does not. After a reboot, type `repo on` to load the file, then `repo host on` if this machine should serve. The mart list is not in the file.

`repo host off` prints `host off` and saves host as off. `repo off` prints `repo off` and clears host in memory only. The next `repo on` or `repo search` reads the old flag back from the file.

## One person

You are the only host. The other person uses the address `link` printed on your machine.

```
link on
repo name ada
repo publish note.txt
repo host on
repo list
```

`repo publish` copies the file into `public/`, appends `name size` to the manifest, turns the host on, and prints `published note.txt N bytes (whole)` or `(chunk)`. A file of 1100 bytes or less is marked whole. A larger file is sent in 1024-byte pieces. `repo list` lists `public/`, including `manifest`.

Publishing the same name again appends another line. It does not rewrite the old one. `repo unpublish note.txt` deletes the file and prints `ok`. The manifest line stays.

On the other machine, use the address from your `link` line. `10.0.2.15` is the address the default QEMU window gives this guest. A second `./infinit` window is another guest with that same address, and the two windows do not share an Ethernet. `10.0.2.2` is the QEMU gateway, not the other infinit machine.

```
link on
repo join ADDRESS
repo search note
repo get note.txt
```

Run `marts list` or `repo search` on the host at the same time, so the host is actually reading the card while the get is sent.

`repo join` prints `joined` as soon as it sends the packet. It does not wait for an answer. `repo get` prints `saved users/<you>/repo/download/note.txt N bytes whole` or `bytes chunked`. `stat` that path prints `N bytes`. That size is the size of the file the host read from `public/`. The guest has no SHA256 command.

If the host set `repo invite CODE`, the other machine sends it with `repo join ADDRESS CODE`. A search or get without that code is ignored, and the joiner is not told. `repo invite off` clears it. `repo join` still prints `joined` either way.

You do not need a pool name for this. To keep a name and stay off the mart:

```
repo pool name ada
```

That prints `pool ada`. `repo pool` then prints `pool ada private`. `marts list` on other machines will not show it.

## A pool of people

The first machine picks the name and becomes the admin.

```
link on
repo name ada
repo pool name lab
repo pool public
repo publish note.txt
repo host on
```

`repo pool name` prints `pool lab`. `repo pool public` prints `pool public` and sends one `IR01M` if the link is up and stealth is off. That one packet does not keep the machine listening. On this host, run `marts list` while the others look.

On each other machine, at the same time:

```
link on
marts list
marts add lab
repo search note
repo get note.txt
```

`marts list` prints `marts public`, then a line `lab ada ADDRESS` when it heard the announcement, or `none yet — hosts: repo pool name X / repo pool public`. The middle word is the repo name, not a separate host record.

`marts add lab` prints `marts add lab`. It sets your pool name to `lab`, marks your pool public, saves config, and sends `IR01J` with no invite field. If the pool has an invite, use `repo join ADDRESS CODE` instead. A person who already knows the address can type `marts add lab ADDRESS`.

Once your pool is public, your own `marts list` also answers `IR01N` for `lab`, as long as stealth is off. That is how the name stays visible when the first machine is not the one listening. `repo host on` is what serves files. Answering the mart list does not require it.

```
repo pool add ADDRESS
repo pool
```

`repo pool add` prints `ok`. `repo pool` prints the name, `public` or `private`, and each peer still in memory.

Anyone who is hosting can `repo publish` from their own machine. Others `repo search` and `repo get`. The mart lists pools. Files are found one peer at a time.

`repo pool private` prints `pool private` and stops the mart announcement. Peers already saved stay in the config. `repo pool clear` prints `pool none` and drops the name, the public flag, and admin. It does not delete peers.

## Keep it running

| You want | You type |
| --- | --- |
| Load the saved config | `repo on` |
| See your pool and peers | `repo pool` |
| See your files | `repo list` |
| Listen for public pools | `marts list` |
| Stop the discovery announcement | `repo stealth on` |
| Announce again | `repo stealth off` |
| Stop serving, and save that | `repo host off` |
| Stop serving until the next load | `repo off` |
| Change the download folder | `repo to work` |
| Gate search and get | `repo invite CODE` |
| Stop answering site search | `repo pool engine off` |
| Leave the pool name | `repo pool clear` |

`repo stealth on` prints `stealth on` and `not discoverable — join/invite or known IP only`. `repo pool engine off` prints `engine off`. It stops this host from answering site search. It does not stop `repo search` or `repo get`. Someone who is not the admin gets `need pool admin`.

A get that prints `no peer — repo search or repo join IP` has no peer address yet. `pool not found — try marts list or marts add NAME IP` means the name was not in memory. Pass the address.

Sizes are the check inside the guest. The release files you downloaded from GitHub are checked with SHA256 on that computer, before boot. That list is [CHECKSUMS.md](CHECKSUMS.md).
