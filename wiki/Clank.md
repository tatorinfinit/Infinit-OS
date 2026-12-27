> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# CLANK — Infinit OS Internet Engine Manual

## 1. Overview

`clank` is the built-in HTTP client of infinit OS 0.0003. It performs outbound
web fetches over the RTL8139 NIC using a hand-written TCP/IP stack (ARP, IP,
TCP, UDP, DNS). It is **client-only**: it can request pages but cannot listen,
bind, or accept inbound connections.

## 2. Prerequisites

Before `clank` can fetch anything, the network link must be active.

```
tether on
```
or
```
tether eth
```

Verify link state. If `link_up` is false, `clank` reports `link down` and
aborts.

## 3. Command Syntax

```
clank <url>
clank download|save|get <url> [to DIR] [as NAME]
```

- `<url>` — target address, e.g. `www.google.com`, `192.168.1.1`, or
  `http://example.com/page.html`
- No arguments — prints usage (browse + download hints)

### Browse examples

```
clank www.google.com
clank http://example.com
clank 192.168.1.1/index.html
```

### Easy download (save to disk)

Default directory is **the one you are in**. Use `to DIR` for another folder.

```
cd scripts
clank download http://example.com/a.txt
clank save http://example.com/b.bin to /tmp as b.bin
clank get http://10.0.2.2/file to home
```

Same engine as shell `download` / `dl` / `get` / `fetch`. Keywords: `here` / `.` / `cwd` (current dir), `home` / `downloads` (`users/<you>/download`).

## 4. How It Works

### 4.1 Link Check
`clank_cmd` first checks `link_up`. If the NIC link is down, it attempts
`link_cmd("on")` to bring the interface up. If that fails, it prints
`link down` and returns -1.

### 4.2 URL Parsing
`fetch_url` parses the URL into:
- scheme (`http` / `https`)
- hostname (max 78 chars)
- port (default 80)
- path (default `/`, max 158 chars)

### 4.3 DNS Resolution
If the hostname is not an IPv4 literal, or if `https` is forced, `clank`
resolves via DNS:

- DNS server IP: `dns_ip` (default `10.0.0.100`)
- DNS port: 53 (UDP)
- Query: standard A record request
- If DNS fails or gateway is unknown, falls back to `gw_ip`

When using the DNS proxy path, the request is rewritten as:

```
GET /fetch?u=<urlencoded-full-url> HTTP/1.0
Host: page
Connection: close
```

sent to `10.0.0.100:80`.

### 4.4 TCP Connection
`tcp_open(ip, port)` performs:
1. ARP resolve of gateway MAC
2. TCP SYN (flags `0x02`)
3. Wait for SYN-ACK (flags `0x12`)
4. Send ACK (flags `0x10`)
5. Set `tcp_on = 1`

Source port starts at 41000 and increments.

### 4.5 HTTP Request
`tcp_round` sends an HTTP/1.0 GET:

```
GET <path> HTTP/1.0
Host: <host>
Connection: close
```

Then reads the response body into a caller-supplied buffer. Connection is
closed after the response (`Connection: close`).

### 4.6 Display
Received HTML is rendered into a text page buffer:
- `PAGE_ROWS` = 48 rows
- `PAGE_COLS` = 76 columns
- Page scrolled with up/down keys

## 5. Interactive Controls

While a page is displayed, `clank` enters a key loop:

| Key | Action |
|-----|--------|
| Up / `0x100` | Scroll page up one row |
| Down / `0x101` | Scroll page down one row |
| Backspace / `0x08` | Delete last query character |
| Enter / `\n` or `\r` | Submit Google search query |
| `q`, `Esc` (27), `Ctrl+C` (3), `Ctrl+Z` (26) | Stop and exit |

If the URL contains `google`, typed characters are collected into a query
buffer (max 40 chars). On Enter, the browser navigates to:

```
https://www.google.com/search?q=<query>
```

## 6. Technical Limits

| Item | Limit |
|------|-------|
| Connection type | Client-only (no bind/listen/accept) |
| DNS server | `10.0.0.100` (hardcoded fallback) |
| DNS port | 53 UDP |
| HTTP port | 80 (default) |
| Hostname max | 78 chars |
| Path max | 158 chars |
| Request buffer max | 690 chars |
| Page rows | 48 |
| Page cols | 76 |
| Query buffer | 40 chars |
| Concurrency | Single connection at a time |
| TLS/HTTPS | Not natively supported; routed through proxy |

## 7. Troubleshooting

| Symptom | Cause | Fix |
|---------|-------|-----|
| `link down` | NIC not up | Run `tether on` |
| `no page` | Fetch failed | Check URL, DNS, link |
| `clank www.google.com` (usage hint) | No argument provided | Supply a URL |
| Page appears blank | Empty body or parse failure | Verify server responds HTTP/1.0 |
| Cannot scroll | End of page reached | Use up/down at boundaries |

## 8. File Location

Source: `boot/net.c`, function `clank_cmd` (line 956), `fetch_url` (line 645),
`clank_once` (line 936).

## 9. Related Commands

- `tether on` — bring network link up
- `tether off` — bring network link down
- `tether usb` — USB tether mode
- `clank <url>` — fetch a web page

---

End of manual.
