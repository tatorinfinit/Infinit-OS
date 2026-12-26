infinit OS 0.0003
64-bit long mode. TPL at the prompt. tasm for machine code.
Ports, block copies, the screen fill, and size math are boot/bones.S.

Build
  ./make

Run
  infinit              a window, from any directory
  infinit full         full screen
  infinit window       a window
  Ctrl+Alt+F toggles full screen. Ctrl+Alt releases the mouse.
  The script finds QEMU, its libraries, and the display on this machine.
  INF_SERIAL=1 keeps the display off.

Login
  The seeded account is root / root.
  account              show the account
  account name NEW     rename it
  account pass OLD NEW change the pass
  user add NAME        create another account

Drives
  Every AHCI disk and disc is claimed at boot.
  A blank disk, or the old IFS1 disk, becomes IFS2.
  The boot disk keeps the loader. Its files start after the kernel.
  The star is the disk you are on. drive N switches.
  format wipes the current disk's files. It does not touch the loader.

Files
  pwd
  cd path          cd with no path prints the directory
  cd ..
  dir              ls is the same. A directory ends with /
  mkdir name
  open name        a directory is listed. Text is printed.
  put name text    write is the same
  del name         an empty directory can be removed
  ren old new
  copy old new
  run file         looks for name, name.tpl, name.tasm, then scripts/
  ./file.tpl       runs that file
  file.tpl         rejected. The shell prints: use ./ or run
  task name.tpl    runs it while the prompt stays up
  tasks            lists each one. hault stops them
  schedule file N  run file every N ticks. The kernel switches tasks
  schedule         show the scheduler
  schedule save name
  schedule restore name
  alloc name bytes writes a file of that many bytes
  space            free sectors on this disk. The ceiling is the disk
  stat name        size in bytes
  ted name         editor, 256 KiB. Ctrl+S saves. Ctrl+Q quits. A missing file starts empty.
  -dir             parent, and remembers where you were
  +dir             back from -dir

TPL
  The prompt is > . prompt user makes it infinit>. prompt dir adds the
  folder. The command you type stays on the screen. prompt nolast
  turns that off and keeps it off. prompt last turns it back on.
  TPL 0.0003 is how you program.
  eko prints the words typed next to it.
  The words stay the same. eko, set, math, and if compile to tasm
  and run as machine code. compile file.tpl writes file.tasm.
  math 2 + 3 is an add. math 2**3 is the value 8.
  A name, until, fmath, and the file commands stay interpreted.
  tasm, asm, and tatorsasm assemble. direct runs TPL lines until end.
  clear wipes the work area and redraws the banner.
  reset drops variables, lists, defs, and tasks.
  def, edit, list, call, if, math, and fmath are TPL.
  math ^ is xor. fmath is decimal. copy with one name stages a paste.
  keys reset restores the key line. exit asks. Esc leaves, Enter stays.
  home cancels tasm, direct, a list, or a loop.
  time prints the clock. time 12, time 24, time date, time iso,
  time short, time clock, time long, and time full change the face.
  time set 2026-12-04 15:04:05 writes the clock.
  ruby prints the machine record: os, fs, screen, shell, cpu, memory.
  cont brings a paused job back. cont back leaves it in the background.
  cont fg takes the screen until it ends, ^C, or ^Z.
  settings shows recall and rm. Both start off.
  Up and down recall commands. recall on and recall off stay as settings.
  settings rm on is rate-monotonic. A shorter period runs first.
  The task does not yield. The kernel takes the CPU back.

  Names can include a path, as in cd /root/work or put /root/work/note hello

Screen
  Black background, white text.
  A white block is the cursor. Left and right move it. Home and end
  move to the ends of the line. ^A and ^E do the same. ^D deletes
  the character on the cursor.
  ^X cuts the line. ^V pastes. ^C copies the line when no job is running.
  While a job is running, ^C leaves it running in the background.
  The next p pauses that job. ^Z cancels the job from any mode.
  The editor uses the same clipboard. A password is not copied.
  ^Z in the editor cancels and leaves it.

ted
  ^S saves. ^Q quits. A second ^Q leaves an unsaved file as it was.
  Arrows, home, end, page up, and page down move in the file.
  Enter starts a line. A missing file starts empty and is written on ^S.
  The bottom row lists the keys. The row above it shows the place.

Scroll and history
  up and down recall commands
  pgup and pgdn scroll the whole shell
  The boot logo is infinit OS 0.0003. It scrolls above the screen.
  tpl 0.0003 is not printed at boot. ruby os shows the version.
  At the live line, home and end move the cursor
  typing or the left and right arrows return to the bottom
  The status row shows live, or scroll A-B of T, plus the disk and the directory

tasm
  infinit> tasm
  tasm> eko from the assembler
  tasm> end
  home cancels. tasm name runs that file. mov and add take a register or a number.
  prn prints a register. cmp, je, jne, and jmp are in the same listing.

off powers the machine down. logout returns to login.
halt logs out. hault stops a task. hault with no name stops every running task.

House, link, and clank
  png shows a picture. open of a PNG does the same. q or esc returns.
  infhose plays the house video. house is the same command.
  Samples can be 16 or 64 bit. The codec hears 16. q or esc returns.
  draw and draw float show a wire model. draw int is the default.
  A file of v and f lines is a model. With no file, a cube is drawn.
  tether runs tether.tpl. That file is pure TPL. It turns the ethernet link on.
  The phone's closed protocol stays in the phone app.
  link on, link off, link usb, and link eth control the same link.
  link usb names a controller. It does not drive the phone.
  clank www.google.com fetches the live page and paints it on the text screen.
  q, esc, or ^Z returns to the shell.
  template run limits commands to the saved list. template exit leaves it.
  template off disables it until template on. solo gives one program the CPU.
  solo off shares the CPU again. template save keeps the list across a reboot.

The QEMU drives are image files next to this tree.
Do not point a drive at the Linux disk.
