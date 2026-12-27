> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# Infinit OS — Networking, hosting, repos, marts

**Version:** 0.0003  
**Sources:** `boot/net.c`, `boot/repo.c`, `boot/mail.c`, `boot/cable.c`, `boot/house.c`, `boot/kernel.c`, host `infinit`  
**Scope:** facts as implemented. No guest TCP listen. UDP services are the only peer “servers.”

---

## 1. Stack

| Layer | Implementation |
|-------|----------------|
| NIC | RTL8139 PCI (`0x8139`), polled |
| IPv4 | DHCP; QEMU slirp fallback `10.0.2.15` / gw `10.0.2.2` / dns `10.0.2.3` |
| UDP | Send/recv helpers used by mail, repos, sites, FB pixels |
| TCP | **Client only** (`tcp_open` / `tcp_round`). Local ephemeral ports **41000–59999** |
| HTTP | Outbound. Non-literal hosts go through QEMU guestfwd `10.0.2.100:80` (`GET /fetch?u=…`) |
| HTTPS | Not native TLS in-guest; proxied as HTTP fetch URL to the host page helper |

There is **no** shell command named `net` or `server`. Bring-up is `link`. Hosting is `repo host`, `repo site host`, `mail on`, etc.

---

## 2. Bring the link up

```
link
link on
link off
link usb
link t
```

| Form | Effect |
|------|--------|
| `link` | Print IP + gateway, or `link down` |
| `link on` | `nic_open` → DHCP; on fail use slirp addresses; set `link_up` |
| `link off` | Close NIC |
| `link usb` | PCI note only; phone USB tether protocol is **not** implemented |
| `link t…` | ICMP echo to gateway (`link ping` / `link no ping`) |

Aliases / helpers:

| Command | Effect |
|---------|--------|
| `tether` | Runs `tether.tpl`, or `tether on` → `link on`, `tether off` → `link off`, `tether usb` → `link usb` |
| `clank host` | Auto `link on` if down (non-P2P); fetch page into VGA text UI; Esc/`q` stops |
| Bare `www…` / `http…` / `*.com` | May dispatch to `clank` |

QEMU launch (`infinit`) attaches `-device rtl8139` and guestfwd for the page proxy.

---

## 3. What “starting a server” means here

The guest never listens on TCP. Mail, repo, and cable are polled once after each shell command (`shell_side_poll`). Repo and site packets are also read inside `marts list`, `marts add` (name lookup), `repo search`, and `repo get`. The prompt's idle wait does not poll them. `repo_poll` returns at once unless `repo on`, `repo host`, or a site host is set.

| Mode | Start | Port | Serves |
|------|-------|------|--------|
| Repo host | `repo host` / `repo host on` (also set by publish) | UDP **7422** | `users/<you>/repo/public/` |
| Site host | `repo site host` / `on` | UDP **7424** | `users/<you>/site/` |
| Mail presence / rendezvous | `mail on`; `mail rendezvous on\|host` | UDP **7421** | Beacons, intro, opaque relay |
| Marts announce | `repo pool name NAME` then `repo pool public` | UDP **7422** (`IR01M`) | Public named pool listing |
| FB / eko net | `fb net …` / `eko net` | UDP **7425** | Pixel / text blasts |
| InfinitLink | Host: `infinit remote` | TCP **7420** on host (QEMU serial) | Remote shell; not guest IP listen |
| Page proxy | Always with `./infinit` | guestfwd `10.0.2.100:80` | Host-side HTTP fetch helper |

Wire magics: mail `IM01*`, repos/marts `IR01*`, sites `IS01*`.

---

## 4. Outbound web

```
clank example.com
clank https://example.com/path
download http://example.com/a.txt
download to users/alice/download
download via METHOD SOURCE to DIR as NAME
```

Aliases: `dl`, `get`, `fetch`. The file lands in the directory you are in. `to home` or `to downloads` uses `users/<you>/download`.

On the 0.0003 disc, one word holds 63 characters. A longer address is split and a space is inserted, so the fetch fails. Use a short address.

`./infinit` sends guest HTTP for `10.0.2.100` port 80 to `tools/host/page`.

| Address you type | What the helper returns |
| --- | --- |
| `http://10.0.2.100/gh/public/mart.tpl` | That path on the GitHub branch `marts` |
| `http://10.0.2.100/fetch?u=http://HOST/FILE` | That http or https address |
| `http://10.0.2.100/mine/FILENAME` | A file in `tools/host/mine`, or the folder named by `INF_HOST_DIR` |

A literal IPv4 address is fetched directly, and the port in the address is the one used. Any other host goes through the helper. The helper refuses a body over 47000 bytes and writes nothing, so the shell prints `download fail`. An empty body prints `empty`.

The public pool name is `infinitmart`. Both machines use UDP port 7422 on this disc. HTTP port 80 is the usual port. Another HTTP port goes in the address.

Clank P2P forms:

| Form | Effect |
|------|--------|
| `clank p2p://user/page` | Peer site (HTML/TPL) |
| `clank pool://pool/user/page` | Via named pool |
| `clank site user` / lazy name | Resolve site |
| `clank search query` | Poolnet site search |

---

## 5. Repos

**Module:** `boot/repo.c`. Commands: `repo` / `repos` / `repository`.  
**There is no `repo sync`.** Use `repo search` + `repo get`, or re-`join`.

### Paths (`users/<login>/`)

| Path | Role |
|------|------|
| `repo/` | Root |
| `repo/public/` | Published files |
| `repo/public/manifest` | Manifest |
| `repo/download/` | Default get dir (`repo to`) |
| `repo/config` | Persisted name, stealth, host, invite, pool, peers |
| `site/` | P2P site pages |

### Minimal host

```
link on
repo name myrepo
repo publish path/to/file
repo host on
```

Publish copies into `public/<basename>`, appends a `name size` line to the manifest, enables host, and announces unless stealth. It does not replace an older line. `repo unpublish` deletes the file and leaves the manifest line.

### Minimal join / fetch

```
link on
repo join ADDRESS
repo search query
repo get FILE [IP] [to DIR]
repo list
```

`ADDRESS` is the line `link` prints on the other machine. On the default QEMU user network this guest is `10.0.2.15` (DHCP, or the slirp fallback when DHCP fails). A second `./infinit` window is not on that Ethernet. `10.0.2.2` is the QEMU gateway. `repo join` prints `joined` when the packet is sent. It does not wait for a reply. The host only handles it while that machine is inside `marts list`, `repo search`, or `repo get`, or in the single poll after another command.

| Subcommand | Effect |
|------------|--------|
| `name NAME` | Repo display name |
| `publish` / `put` / `add` PATH | Publish file |
| `unpublish` / `rm` NAME | Remove from public |
| `host` / `host off` | Serve / stop |
| `stealth` / `hide` … | Suppress discovery beacons |
| `invite` [CODE\|off] | Gate join/search |
| `join IP [CODE]` | Add peer (`IR01J`) |
| `search` / `find` [q] | Pool query |
| `get` / `download` / `dl` FILE … | Fetch (≤~1100 B whole; else chunked, `REPO_CHUNK` 1024) |
| `to` / `dir` / `download` [path] | Default get directory |
| `list` / `ls` | Local `public/` |
| `on` / `off` | `repo on` loads `repo/config` and enables polling. `repo off` clears host in memory and does not save. `repo host off` saves host as off. |

### Pools

```
repo pool name NAME
repo pool public
repo pool private
repo pool admin on|off
repo pool engine default|off|NAME
repo pool add IP
repo pool
```

Public named pools appear in marts. Private pools do not.

---

## 6. Marts

**What:** In-memory directory of **public named pools** (max 32). Not a separate IFS tree.

```
marts list
marts add NAME [IP]
marts search QUERY
```

Aliases: `mart`, `marketplace`.

| Subcommand | Effect |
|------------|--------|
| `list` / `ls` | Broadcast discover, print public pools |
| `add` / `join` / `use` NAME [IP] | Set your pool name and join |
| `search` / `find` QUERY | Poolnet site search |

To be listed: `repo pool name NAME` and `repo pool public` while `link` is up and not stealth.

---

## 7. InfinitMail (UDP 7421)

Full detail: `docs/Mail`.

```
mail setup me infinit Me
mail on
mail who
mail chat me@infinit hello
mail send addr subj body
mail inbox
```

Domains allowed: `infinit`, `eko`, `mail`, `ekomail`, `infinitmail.net`.  
Profile under `users/<you>/mail/`.

---

## 8. P2P sites (UDP 7424)

```
repo site host on
repo site put file.html
repo site list
clank p2p://user/page
```

Pages live in `users/<you>/site/`. TPL pages expand `$vars` when served.

---

## 9. Cable (not Ethernet)

Null-modem UART COM1 `0x3F8` / COM2 `0x2F8`, 38400 8N1.

```
cable on
cable chat
```

---

## 10. Ports (hard-coded)

| Port | Proto | Use |
|------|-------|-----|
| 7420 | TCP (host) | InfinitLink / `infinit remote` |
| 7421 | UDP | InfinitMail |
| 7422 | UDP | Repos / marts |
| 7424 | UDP | Sites |
| 7425 | UDP | FB pixels / `eko net` |
| 80 | TCP client | HTTP / guestfwd proxy |
| 41000–59999 | TCP local | Ephemeral clients |

---

## 11. Permissions

- Login required for a normal shell. Repo/mail/site paths are under `users/<login>/`.
- Caps gate general IFS (`cd`, `dir`, `put`, …). Repo/mail modules do not add a separate auth gate beyond path layout and `repo invite`.
- Default `template.cfg` allow list includes `link`, `tether`, `clank` only. `repo` / `mail` / `marts` / `download` need `template allow …` or `template off` when running under `template run`.

---

## 12. Minimal end-to-end lab (two QEMU guests on a shared LAN)

Guest A:

```
link on
repo name alice
repo pool name lab
repo pool public
repo publish hello.txt
repo host on
```

Guest B:

```
link on
marts list
marts add lab
repo search hello
repo get hello.txt
```

If UDP broadcast does not cross your host networking setup, use `repo join <A-IP>` with a known address.
