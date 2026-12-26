# Framebuffer pixel objects

Optional mode where pixels are **addressable objects** (not only bytes in one array), with IFS files, names, tags, net, and HomeDesk parameters.

## Modes

| Mode | Command | Meaning |
|------|---------|---------|
| Monolith | `fb monolith` | Classic shadow array (default) |
| Objects | `fb objects` | Touched pixels become sparse objects |

Every pixel still has a live address even in monolith form:

```
fb://x/y   id=<y*width+x>   path=fb/x_y
```

## IFS files

```
fb file dir fb          # folder (default fb/)
fb px 100 80 ff5f57
fb px 100 80 file       # writes fb/100_80 with RRGGBB
fb saveall              # persist all live objects + fb/_index
fb px 100 80 load       # read file back into the desk
```

Only **touched** pixels become real IFS files (sparse). Full 640×480 as files is optional via tools/scripts, not forced.

## Creative tools

```
fb px x y color|get|addr|name N|tag T|lock|unlock|file|load
fb clone x y dx dy
fb link x y x2 y2
fb scatter N [color] [seed]
fb mirror
fb byname NAME
fb clearobj
```

## Network (UDP 7425)

```
eko net hello there              # broadcast text
eko net 10.0.2.15 hi             # unicast
eko netrecv                      # pull one EKO message

fb net listen
fb net peer 10.0.2.15
fb net send x y [IP]
fb net recv
```

## HomeDesk

```
homedesk fbmonolith
homedesk fbobjects
homedesk fbobjects pxpersist=1 net=1 peer=10.0.2.15
homedesk mode=objects border=0 buttons=1 res=1920x1080 jit=1
homedesk help
```

Useful knobs: `opacity` `panel` `blur` `corner` `shadow` `dim` `cursor` `wait` `alpha` `bright` `slide` `path` `hide` `ink=` `accent=` `win=` `pxdir=fb` …

## tasm

```
fbpx 40 40 0xff00ff
```

## Demo

`demos/fb_pixels.tpl` — seed with `infinit-build iso` then `run demos/fb_pixels.tpl`.
