# Files

A file name is 1 to 39 characters. It cannot contain a space or a slash. A path is names joined by `/`. You are always in one directory. `cd` and `pwd` print it. `cd ..` is the parent. In a listing, a directory ends with `/`.

The same bytes are treated differently by each command.

## Look

| You type | The file is treated as |
| --- | --- |
| `dir` or `ls` | A name. A directory ends with `/`. |
| `dir path` | The names inside that directory. |
| `stat name` | A size in bytes. A directory prints `is a directory`. A missing name prints `no file`. |
| `space` | Free sectors on the current disk. |

## Read it on the shell

`open name` looks at the bytes and does not change them.

| What is there | What happens |
| --- | --- |
| Nothing typed | The current directory is listed. |
| A directory | The names are listed. You stay where you were. |
| Text, up to 100000 bytes | The bytes are printed. |
| Bigger than 100000 bytes | `File is large`. |
| A zero byte inside | `Not a text file`. |
| A PNG or an infhose clip that fits the picture buffer | The picture or the clip is shown. `q` or Esc returns. |
| No such name | `no file`. |

## Write a short text

`put` and `write` are the same.

```
put note.txt hello
put note.txt "hello $name"
```

The name is the first word. The rest of the line, after `$` expansion, is the whole file. That text is at most 159 characters. An existing file is replaced. A directory with that name fails. `ok` means it was stored.

`eko`, `echo`, and `say` only print. They do not create a file.

## Edit it

`ted name` loads the file into a 256 KiB editor.

| What is there | What happens |
| --- | --- |
| No file yet | An empty buffer. Ctrl+S creates it. |
| Text up to 256 KiB | You can change it. Ctrl+S writes it back. |
| A directory | `is a directory`. |
| Bigger than 256 KiB | `File is large`. |
| A zero byte | `Not a text file`. |

Ctrl+Q quits. A dirty buffer asks for a second Ctrl+Q. Ctrl+Z leaves immediately. On the shell, ted is the full screen. After HomeDesk it is drawn on the framebuffer.

`alloc name bytes` creates a file of that size and does not open it.

## Run it

A script is text. Each line is a shell line. `.tpl` and `.tasm` use the same runner.

| You type | The file is treated as |
| --- | --- |
| `run name` | Search `name`, then `name.tpl`, then `name.tasm`, then `scripts/` with those endings. |
| `./file.tpl` | That path runs. `boot` and `bare` do this too. |
| `file.tpl` | Not opened. The shell prints `use ./ or run`. |
| `tasm file.tasm` | The same runner as `run`, when the name has no space. |
| `compile file.tpl` | A `.tasm` version of the script is written beside it. |
| `task file.tpl` | A background job. The file is text, and it grows until that job's 2 MiB pool is full. |

## Copy, rename, remove

`copy`, `ren`, `move`, and `paste` take a bare name in the current directory. A slash or a space is rejected. `put` and `del` accept a path.

| You type | The file is treated as |
| --- | --- |
| `copy old new` | A new file with the same bytes. `new` must not exist. A directory is refused. |
| `copy old` | The name is staged. Nothing is written. |
| `paste new` | The staged file is copied to `new`. |
| `ren old new` | The name changes. The bytes stay where they are. |
| `move old new` | Copy, then delete `old`. |
| `del name` | The file is removed. A directory goes only when it is empty. |

Root may delete. Another account deletes only in its own home unless it is an admin. The democracy ledger cannot be removed from the shell.

## On the desktop

`homedesk` then a click:

| Icon | What happens |
| --- | --- |
| A folder | You move into it. |
| A name ending in `.tpl` | The script runs. |
| A name ending in `.png` | The picture is shown. |
| Any other file | In-desk ted, same 256 KiB text rules. |

Right-click **Edit** also opens ted. Esc leaves HomeDesk.

Back to the [all-in-one page](Home).
