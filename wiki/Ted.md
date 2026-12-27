> [Home](Home) · [Start](Getting-Started) · [TPL](TPL) · [TASM](TASM) · [User manual](User-Manual) · [Release](https://github.com/tatorinfinit/Infinit-OS/releases/tag/0.0003)

# ted

**ted** is the built-in text editor. It edits plain text, including the manuals under `/docs`.

## Open

```
ted notes.txt
ted /docs/User-Manual
ted /docs/HomeDesk
```

A name that is not on disk starts as an empty file. Ctrl+S writes it. `ted` with no name prints `ted name` and returns.

| Result | Meaning |
|--------|---------|
| `is a directory` | The path is a folder |
| `File is large` | Bigger than the 256 KiB buffer |
| `Not a text file` | The file contains a zero byte |
| `ted fail` | The disk read failed |

`open name` prints a text file in the shell. It is not the editor. `open` refuses files over 100000 bytes.

## Shell keys

The bottom row is `^S save  ^Q quit  ^C copy  ^X cut  ^V paste`.

| Key | Effect |
|-----|--------|
| Type | Insert at the cursor |
| Enter | New line |
| Backspace | Delete before the cursor |
| Delete | Delete at the cursor |
| Arrows | Move |
| Home / Ctrl+A | Start of line |
| End / Ctrl+E | End of line |
| PgUp / PgDn | Page |
| Ctrl+S | Save |
| Ctrl+Q | Quit. If the file is dirty, press it again |
| Ctrl+Z | Leave immediately |
| Ctrl+C | Copy the line |
| Ctrl+X | Cut the line |
| Ctrl+V | Paste |

The status row shows the path, line, and column. `*` means unsaved.

After HomeDesk, PNG, or `draw`, the shell stays on the framebuffer. ted draws into that same screen. Esc from HomeDesk returns to the shell; then `ted name` is the fullscreen editor.

## HomeDesk

Click a text file, or right-click and choose **Edit**. The window stays on the desktop.

| Key | Effect |
|-----|--------|
| Ctrl+S | Save into the folder you are viewing |
| Ctrl+A | Save As |
| Ctrl+Q | Quit (twice if unsaved) |
| Esc | Same as quit, or cancel Save As / a menu |
| Ctrl+F | File menu |
| Ctrl+E | Edit menu |
| Ctrl+C / Ctrl+X / Ctrl+V | Copy, cut, or paste the line |

File menu: New, Save, Save As, Quit. Edit menu: Copy, Cut, Paste.

There is no find, no go-to-line, and no F2 save.
