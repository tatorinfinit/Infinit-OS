> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# Infinit OS — HomeDesk

**Version:** 0.0003  
**Sources:** `boot/kernel.c` (`cmd_homedesk`), `boot/house.c` (LFB / wallpaper / present)  
**Start:** `homedesk` after login. Exit: **Esc** (desk) or **q** when not typing in an app.

---

## 1. Requirements

- Logged-in user (`homedesk: login first` otherwise).
- Framebuffer via Bochs/QEMU DISPI LFB.
- Seeded `/backgrounds/` PNGs. The host copies `guest/root/backgrounds/` onto the data disk when `./make` reseeds. This tree’s factory file is `infinit.png`.

---

## 2. Display limits (`house.c`)

| Symbol | Value |
|--------|-------|
| `FB_VRAM_SAFE` | 16 MiB |
| `FB_PHYS_MAX_W` × `FB_PHYS_MAX_H` | 1920 × 1200 |
| HomeDesk floor | **640 × 480** (`HD_DESK_MIN_*`) |
| Design default | 640 × 480 1:1 |
| Present | 1:1 preferred; scaled path uses bilinear |

Saved sizes under 640×480 are cleared on start and rewritten in `users/<you>/homedesk.comp`. **Keep** will not persist below the floor.

---

## 3. Start and arguments

```
homedesk
homedesk 16:9 1920*1080
homedesk fbobjects
homedesk fbobjects pxpersist=1 net=1
```

| Argument family | Effect |
|-----------------|--------|
| `A:B` + `W*H` / `WxH` | Aspect + size (size required with aspect). Sub-pixel sizes round for display |
| `fbobjects` / `mode=objects` | Per-pixel object store (see `FB-PIXELS.md`) |
| `jit=0\|1` | Bake present JIT |
| `net=1` | FB pixel UDP listen |
| Compositor keys | `opacity=` `ink=` `border=` `buttons=` … |

Root opens at `/`. Other users open at `/users/<you>/`.

---

## 4. Desktop surfaces

| Surface | Behavior |
|---------|----------|
| Icons | Minimal black folders + round file tiles (AA edges); theme colors `icondir` / `iconfile`; white name labels by default |
| Path chrome | Off by default; **Ctrl+/** or launcher toggle; saved in `homedesk.path` |
| Pointer | Light core, soft drop shadow, optional neon rim; **Compositor → Cursor** = size (2–18px); **Color → neon** plus **color** / **none**; `+/-` = speed |
| Icon arrows | ←↑↓→ move selection; pointer snaps to icon |
| Wallpaper | Only `.png` files in `/backgrounds/` (full decode, at least 64×64; `launcher.png` is skipped). No gradients. Factory order: `infinit.png`, then `infinit-vast.png`, `dusk.png`, `sea.png` when those files exist. **Add wall** / **walls refresh** update the catalog; slide / wall next cycle only those PNGs. |
| Windows | Mac chrome: glass, soft shadow, traffic-light dots |
| Home button | Black circle (compositor `home` color + panel transparency); click opens launcher; white search field uses `path` bg + `ink` text; position in `homedesk.btn` |
| Right-click | Open Copy Cut Paste Move Delete Rename Edit Properties stamps Add wall. Arrows and Enter. Rename and Move ask for a name |
| ted | In-desk editor window (File / Edit / Help); Save → current HomeDesk folder; Save As / ^A |
| shell | Same runner as the text shell: TPL and tasm, connectors, history. Default is a separate process. Right-click → Shell preferences → Same process shares the kernel shell |

---

## 5. Compositor (key **C**)

Tabs: **FX** | **Color** | **Res** | **Wall** | Compile | Done | Reset  
Persist: `users/<you>/homedesk.comp`

### FX

Opacity, panel, icon, text, content, blur, corner, shadow, dim, cursor, wait, alpha.  
Toggles: border, buttons, glass, grad, home.

### Color

Per-part wheel: win, title, border, close/min/max/sus, accent, panel, ink, icondir, iconfile, home, path, status, menu, grad0, grad1, neon.

**neon** is the pointer rim. The chip **color** / **none** turns that rim on or off. The pointer always keeps a light core and a soft drop shadow, so it stays visible on a black wallpaper when the rim is none. Cursor size stays on the FX tab.

### Res

- Tap **Monitor** or a preset → mode switches **immediately** (temporary until confirmed).
- Dialog (Windows/Mint-style): **Keep these display settings?**
  - **Keep (save)** — writes `homedesk.comp` (persistent)
  - **Revert** / **Esc** — undo
  - No click within **15s** — auto-revert
- Countdown updates with a small present_rect (no full-LFB redraw every frame).
- Presets start at 640×480; include 1280×1024 and other modes up to the LFB clamp.
- **F9** / **Ctrl+F9** → monitor restore with the same dialog.

### Wall

- Prev / Next walk every PNG in `/backgrounds/`. Chips **Vast** / **Dusk** / **Sea** select `infinit-vast.png`, `dusk.png`, and `sea.png` when those files are present. The picture that opens on a fresh desk is whatever `/backgrounds/default` names (`infinit.png` in this release).
- Default fit is stretch, so a resolution change resamples the picture.
- Zoom slider (live resample; source kept decoded).
- Choice saved in `users/<you>/homedesk.wall`.
- Full-screen grad does **not** paint over an active wallpaper.

---

## 6. Keys (desk focused)

| Key | Effect |
|-----|--------|
| Esc | Close menu / shell / window; quit desk when idle. The shell comes back on the same screen, prompt `>` |
| Ctrl+Esc | Kill windows + launcher |
| q | Close compositor / menu / quit |
| C | Compositor |
| Ctrl+/ | Path chrome |
| H | Hide/show icons (`homedesk.hide`) |
| R | Refresh listing |
| Z | Kill focused window |
| M | Max / restore window |
| S | Suspend window |
| [ ] | Brightness |
| Arrows | Right-click menu, launcher, search, then icons |
| Ctrl+arrows | Move pointer |
| Enter | Highlighted row, search match, or icon |
| +/- | Mouse speed |
| F9 / Ctrl+F9 | Monitor restore + Keep/Revert |
| PgUp / PgDn | Directory up / into selected folder |

In-desk **shell** is the kernel shell on the framebuffer. It opens with `infinit OS 0.0003`. Enter runs the line through the same TPL and tasm runner, including connectors (`and`, `then`, `or`, `;`, `|`) and Up/Down history. PgUp/PgDn scroll the window. Esc closes the window.

Default is a separate process: directory, variables, defs, and history stay off the text shell. `quit`, `exit`, `logout`, and `halt` end that window. `off` powers off. Right-click the shell, then **Shell preferences → Same process**, to share the kernel shell (`cd` and `quit` then affect it). Saved in `homedesk.shell`.

In-desk **ted**: ^S save (into current view dir), ^A Save As, ^Q quit, ^C/^X/^V line clip, File/Edit tabs.

---

## 7. Launcher (Home button)

Labels include: cabbagé, shell, hide icons, compositor, path, sign out, refresh, slide, wall next, stamps, home free/dock.

**cabbagé** opens this folder. Click a folder to enter, a file to open, or .. to go up.

---

## 8. Persistent files (`users/<you>/`)

| File | Role |
|------|------|
| `homedesk.comp` | Compositor FX/colors/res/wall_zoom/wall_fit/UI flags |
| `homedesk.cfg` | Paper RGB, brightness, slideshow |
| `homedesk.wall` | Last wallpaper basename |
| `homedesk.hide` | Icons hidden |
| `homedesk.path` | Path chrome visible |
| `homedesk.btn` | Home button x,y |
| `homedesk.shell` | `separate` (default) or `same` |
| `stamp.policy` | Machine timestamps on/off |

---

## 9. Backgrounds (install / boot defaults)

Host seed (copied to IFS `/backgrounds/` on reseed/install):

```
guest/root/backgrounds/infinit.png        # factory wallpaper (1280×720)
guest/root/backgrounds/default            # one line: infinit.png
guest/root/backgrounds/README.txt
```

`infinit.png` is also the file at the root of the infinit-os folder. The seed copy is the one HomeDesk reads. `dusk.png`, `sea.png`, and `infinit-vast.png` are used only if you add those files. `launcher.png` is never a wall.

| When | Wallpaper source |
|------|------------------|
| Fresh install / reseed / first HomeDesk | `/backgrounds/default` → `infinit.png` |
| After you pick Prev/Next or a chip | `users/<you>/homedesk.wall` overrides the factory file |
| Delete `homedesk.wall` | Back to `/backgrounds/default` |

Put a PNG of at least 64×64 in `guest/root/backgrounds/` and `./make`, or copy it to `/backgrounds` and run walls refresh.

---

## 10. Pixel objects

`homedesk fbobjects` — see `docs/guides/FB-PIXELS.md`. Optional `net=1`, `pxpersist=1`.
