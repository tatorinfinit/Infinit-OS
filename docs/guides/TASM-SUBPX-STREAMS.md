# tasm: subpixel display + multi-width streams + sound

## Subpixel layouts (sleek FB/GUI)

Shell / HomeDesk present path:

```
fb subpx rgb
fb subpx bgr
fb subpx rgbw
fb subpx pentile
fb subpx vstripe
fb subpx bayer
fb subpx delta
fb subpx alpha
fb subpx alpha 700
fb subpx quad
fb subpx single
fb subpx off
```

Milli-pixel AA dots:

```
fb pixsub 100500 80000 ff5f57 1000
```

tasm high-level module:

```
tasm
subpx rgb
subpx alpha 900
pixsub 320000 240000 0xffffff 800
beep 880 80
end
```

Also: `display rgb`, `gui pentile`, `dot …`.

## Streams + 8/16/32/64 compatibility

Four concurrent JIT streams (0…3), each with a width:

```
tasm
stream 0 64
mov rax, 1
beep 523 60

stream 1 32
mov32 eax, 2
tone 659 60

stream 2 16
mov16 rax, 3

stream 3 8
mov8 rax, 255

stream mix on
stream use 0
end
```

- `width 8|16|32|64` — set current stream width (ALU results masked)
- `mov8` / `mov16` / `mov32` / `mov64` — width-prefixed moves in one listing
- `stream run all` — execute every stream that has code
- `stream mix on` — after `end`, also run sibling streams

Sound (any stream):

```
beep 440 120
tone 880 80
sound on
```

## Notes

Subpixel filters run after the crisp integer upscale so UI stays large and gains a sleek channel layout (RGB/BGR/PenTile/…). Physical FB stays integer pixels; milli-pixel coords are for AA plotting.
