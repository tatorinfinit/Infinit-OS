> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# InfinitMail manual

InfinitMail is the built-in mail, chat, contacts, and LAN presence system for infinit OS. Source: `boot/mail.c`. Shell names: `mail`, `infinitmail`, `imail`. Chat also accepts bare `chat`.

Full command index lives in [`User-Manual`](../User-Manual) Part VIII. This guide explains what it is for and how to use it day to day.

---

## What it is for

InfinitMail gives each logged-in OS user a local mailbox on IFS2 and a way to talk to other infinit OS machines on the same network without a central email server.

| Job | What you use |
|-----|----------------|
| Presence on the LAN | `mail on` + `mail who` |
| Instant message | `mail chat …` or `chat …` |
| Longer message | `mail send …` |
| Share a small file or path | `mail share …` |
| Read mail | `mail inbox` → `mail open N` / `mail view N` |
| Find people again | `mail add` + `mail contacts` |
| Help peers meet across hops | `mail rendezvous` (intro + opaque relay only) |

It is **not** SMTP/IMAP/Gmail. It does not talk to the public Internet mail system. Messages move over **UDP port 7421** as InfinitMail packets (`IM01…`), preferably peer-to-peer.

---

## How it fits in the OS

1. You log in. This release ships one account, `root` / `root`. Add others with `user add`.
2. Mail files live under **`users/<you>/mail/`** on the IFS2 data disk.
3. The kernel polls mail while the shell runs (`mail_poll` from the main loop).
4. Networking needs the guest NIC up (`link on`). In QEMU that is usually RTL8139 user-net.
5. Boot step `infinitmail` calls `mail_init()`: mail starts **off**, seal starts **on**.

This tree does not seed a mail demo script. The commands below are the walkthrough.

---

## Quick start (how to use it)

After login:

```
link on
mail setup me infinit Me
mail on
mail who
```

Talk to yourself or a peer:

```
mail chat me@infinit hello
mail send friend@eko hello this is infinitmail
mail inbox
mail open 1
```

The live list is:

```
mail help
```

Aliases work the same:

```
infinitmail help
imail who
chat friend@eko hi
```

---

## Setup and identity

### Create your address

```
mail setup NAME DOMAIN [NICK]
```

- **NAME** — local part (letters, digits, `_`, `.`, `-`; must start with a letter or `_`).
- **DOMAIN** — one of: `infinit`, `eko`, `mail`, `ekomail`, `infinitmail.net`.
- **NICK** — optional display name (defaults to NAME).

Example: `mail setup me infinit Me` → address **`me@infinit`**, nick **Me**.

Profile is written to `users/<you>/mail/profile`.

### Change nick or domain later

```
mail nick NewName
mail domain eko
mail
```

Bare `mail` / `mail help` / `mail status` prints address, on/off, seal, mirror, and the command list.

---

## Turn presence on

```
mail on
mail off
```

`mail on` loads the profile, creates mailbox folders, and starts beacons so others can see you. Without `mail on`, peers will not show you as online and you will not poll reliably for new traffic.

```
mail who
mail online
mail people
```

Lists peers heard on the LAN (and via rendezvous). TTL for peer entries is short (~30 poll ticks), so quiet peers drop off until they beacon again.

```
mail poll
```

Forces one receive pass (normally the shell already polls).

---

## Contacts

```
mail add ADDR [NICK] [IP]
mail contacts
```

Add someone you care about. Optional **IP** helps when broadcast discovery is weak (for example QEMU user-net between guests). Contacts are listed from `users/<you>/mail/contacts`.

---

## Chat

```
mail chat ADDR text here…
chat ADDR text here…
mail msg ADDR …
mail say ADDR …
```

Instant line of text. With seal on (default), the body is sealed so a rendezvous host cannot read it. Delivery order:

1. Resolve ADDR to an IP (contacts / peers).
2. UDP send direct if possible.
3. Else opaque relay through a configured rendezvous.
4. Else LAN broadcast.
5. Always keep a local copy when appropriate.

---

## Mail (longer messages)

```
mail send ADDR subject body words…
```

Saves a copy under `users/<you>/mail/sent/` as numbered `.msg` files and tries the same send path as chat. Packet type is `IM01M`.

---

## Inbox and reading

```
mail inbox
mail open N
mail view N
mail read N
mail show N
```

- **inbox** — list `users/<you>/mail/inbox/`.
- **open N** — print message **N** (file `N.msg`); unseals sealed mail for your address.
- **view N** — full-screen pager; **PgUp** / **PgDn** scroll, **Esc** quit.

Sealed messages may show as sealed until you open them. Chat that arrives live can print immediately when unsealed for you.

```
mail save N [DIR]
```

Save message **N** as a file named from the subject. Empty DIR uses the downloads folder (you can be prompted).

```
mail downloads
mail downloads set path/to/dir
```

Show or set the default download directory (default `users/<you>/mail/download`).

---

## Share files

```
mail share ADDR path [note]
mail attach …
mail file …
```

Shares a file or directory path with ADDR. Small files can embed as hex in the packet; larger or directory shares may be a path reference for the other machine. Received embeds land in the downloads folder.

---

## Seal (default on)

```
mail seal on
mail seal off
```

**Seal on** (default): chat/mail bodies are XOR-sealed with a key derived from from+to addresses, then hex-encoded in the packet (`sealed=1` + `data=`). A rendezvous machine that only relays opaque blobs **does not** get plaintext subject/body/chat text.

**Seal off**: plaintext fields in the packet. Use only on a trusted LAN if you need easier debugging.

This is a light peer-oriented seal for the OS design, not a replacement for modern public-key crypto.

---

## Rendezvous and mirror

Sometimes two peers cannot see each other with broadcast alone. A third machine can help **introduce** them and optionally **forward sealed blobs** without reading them.

```
mail rendezvous on
mail rendezvous host
```

This machine becomes a rendezvous host (also turns mail on).

```
mail rendezvous 10.0.2.15
```

Use that IP as your rendezvous (join only; chat still prefers P2P).

```
mail rendezvous off
```

```
mail mirror on
mail mirror off
```

Mirror keeps a local copy of the rendezvous peer directory and gossips so several rendezvous/mirror nodes can **converge without a single master copy**.

Honest design rule from the source: rendezvous introduces peers and may forward opaque packets; it **never parses chat/mail bodies**.

---

## On-disk layout

Under `users/<login>/mail/`:

| Path | Role |
|------|------|
| `profile` | local, domain, nick, download path |
| `inbox/` | received `.msg` files |
| `sent/` | outbound mail copies |
| `contacts` | contact list |
| `download/` | default save/share landing |
| `mirror/` | optional rendezvous directory mirror |

---

## Wire protocol (how it works)

- **Transport:** UDP, both sides port **7421**.
- **Magic:** packets begin with `IM01` plus a type letter.

| Prefix | Role |
|--------|------|
| `IM01P` / related presence | Beacon / join / reply presence |
| `IM01W` | Who / online query |
| `IM01C` | Chat |
| `IM01M` | Mail (and share-shaped mail) |
| `IM01F` | Find / intro request (address → IP, no body) |
| `IM01R` | Intro reply (IP only) |
| `IM01X` / relay forms | Opaque blob forward through rendezvous |
| `IM01S` / `IM01G` | Directory gossip for rendezvous/mirror |

Presence and roster are visible to helpers. Chat and mail prefer sealed payloads so helpers stay blind to content.

Kernel hooks:

- `mail_init()` at boot
- `mail_cmd()` for shell `mail` / `infinitmail` / `imail` / `chat`
- `mail_poll()` from the interactive loop

---

## Two-machine example

**Machine A**

```
link on
mail setup alice infinit Alice
mail on
mail who
```

**Machine B**

```
link on
mail setup bob eko Bob
mail on
mail add alice@infinit Alice 10.0.2.15
mail chat alice@infinit hi from bob
```

**Machine A**

```
mail who
mail inbox
mail open 1
mail chat bob@eko hi back
```

If discovery fails, set IPs with `mail add` or pick one host as `mail rendezvous on` and point the other at `mail rendezvous <IP>`.

---

## Limits and honesty

- Same OS / same protocol only — not Internet email.
- Needs `link on` and UDP 7421 reachability (LAN or QEMU net).
- Message bodies are small (packet buffers on the order of a few hundred bytes).
- Seal is address-derived XOR, not libsodium-grade crypto.
- TCP HTTP in infinit OS is client-only; InfinitMail is one of the UDP services the OS **does** host (with repos on 7422 and sites on 7424).

---

## Trouble

| Symptom | Try |
|---------|-----|
| Nobody in `mail who` | `mail on` on both; `link on`; same LAN/UDP 7421; add IP with `mail add` |
| Chat stays local only | Peer IP missing; use contacts IP or rendezvous |
| `unseal fail` | Wrong local address vs `to=`; run `mail` and confirm addr |
| No inbox files | `mail setup` then `mail on`; check `users/<you>/mail/inbox` |
| Want a quiet boot | Leave mail off until you need it (`mail off` is the boot default) |

Type `mail help` inside the guest for the live command list.

---

## See also

- [`User-Manual`](../User-Manual) — Part VIII (command table), Part VII (link/clank), Part XV (trouble)
- [`LEARN.md`](../LEARN.md) — short mail track
- `mail help` — live command list inside the guest
- Source: `boot/mail.c`
