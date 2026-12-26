# update.tpl — safe replace. Disk steps are tpl. tasm cannot back a file up.
# Set upd src dst hold kind run note. Leaf names in this directory. No slash. No space. Not upd-last.
# copy refuses an existing name. upd-last changes only on backup, keep, apply, restore. The screen is the reply.
tasm
rem Machine check. File safety is the tpl below end.
eko update: tasm is up. Disk copy stays in tpl. tasm cannot read the disk.
mov rax, 3
add rax, 4
cmp rax, 7
jne badmark
eko update: machine mark passed. The next line should be 7.
prn rax
jmp markok
:badmark
eko update: machine mark failed. tpl steps still follow.
:markok
mov rbx, 255
and rbx, rax
end
if $upd == upd then eko update: upd is unset. Showing help.
if $upd == upd then goto dohelp
if $upd == "" then eko update: upd is empty. Showing help.
if $upd == "" then goto dohelp
eko update: request is $upd
if $upd == help then goto dohelp
if $upd == check then goto docheck
if $upd == backup then goto doback
if $upd == keep then goto doback
if $upd == apply then goto doapply
if $upd == restore then goto dorestore
if $upd == log then goto dolog
eko update: unknown request. Nothing changed. Use help check backup keep apply restore log.
goto eof
:dohelp
eko update: set upd = help. set src = newfile.tpl. set dst = livefile.tpl. set hold = livefile.bak
eko update: set kind = tpl. set run = yes. set note = short text. cd to that directory. Next type run update
eko update: kind tpl is high. kind tasm is low. kind c with asm is stored only. No c compiler. No external assembler.
eko update: backup copies dst onto a free hold. It deletes nothing. keep is backup. apply copies src onto dst.
eko update: An old dst is copied to hold first. restore uses that path. An existing hold stops the run.
eko update: If the new copy fails, the old bytes are put back. Hold is kept. This script does not start the file.
eko update: note replaces upd-last. The single word note is treated as unset. help check log leave upd-last.
eko update: Nothing here edits the kernel. Parameters are shell variables set above run update.
goto eof
:docheck
eko update: check only. Nothing is copied. Nothing is deleted. upd-last is not replaced.
if $src == src then eko update: src is unset.
if $src == src then goto chkdst
if $src == "" then eko update: src is empty.
if $src == "" then goto chkdst
set usaw = miss
go stat $src then set usaw = here
if $usaw == here then eko update: src is present. Byte count is the line above.
if $usaw == miss then eko update: src is missing. The no file line above is expected.
:chkdst
if $dst == dst then eko update: dst is unset.
if $dst == dst then goto chkhold
if $dst == "" then eko update: dst is empty.
if $dst == "" then goto chkhold
set usaw = miss
go stat $dst then set usaw = here
if $usaw == here then eko update: dst is present. Byte count is the line above.
if $usaw == miss then eko update: dst is missing. The no file line above is expected.
:chkhold
if $hold == hold then eko update: hold is unset.
if $hold == hold then goto chkend
if $hold == "" then eko update: hold is empty.
if $hold == "" then goto chkend
set usaw = miss
go stat $hold then set usaw = here
if $usaw == here then eko update: hold is present. Byte count is the line above.
if $usaw == miss then eko update: hold is free. The no file line above is expected.
:chkend
eko update: check finished. Nothing changed.
goto eof
:doback
set umsg = stopped
eko update: backup. dst is copied onto a free hold. Nothing is deleted.
if $dst == dst then goto stopback
if $dst == "" then goto stopback
if $hold == hold then goto stopback
if $hold == "" then goto stopback
if $dst == $hold then goto stopback
if $dst == upd-last then goto stopback
if $hold == upd-last then goto stopback
set uhad = old
go stat $dst or set uhad = new
if $uhad == new then eko update: dst is missing. The no file line above is expected. Nothing copied.
if $uhad == new then goto putmsg
eko update: dst is present. Byte count is the line above.
set usaw = miss
go stat $hold then set usaw = here
if $usaw == here then eko update: stopped. Hold already exists. Nothing copied. Nothing deleted.
if $usaw == here then set umsg = stopped hold exists
if $usaw == here then goto putmsg
eko update: hold is free. The no file line above is expected.
set usaw = fail
go copy $dst $hold then set usaw = kept
if $usaw == fail then eko update: stopped. Copy onto hold failed. Live dst stays. Hold was not replaced.
if $usaw == fail then set umsg = stopped backup failed
if $usaw == fail then goto putmsg
eko update: hold now keeps a copy of dst. The ok above is that copy. Live dst stays. Nothing was deleted.
set umsg = kept
goto putmsg
:dorestore
set umode = restore
eko update: restore. src should be the trusted backup. dst is the live name. hold is a free name.
goto doreplace
:doapply
set umode = apply
eko update: apply. src is the new file. dst is the live name. hold is a free name.
:doreplace
set umsg = stopped
set ustore = no
set ukind = no
eko update: mode is $umode
if $src == src then goto stopapply
if $src == "" then goto stopapply
if $dst == dst then goto stopapply
if $dst == "" then goto stopapply
if $hold == hold then goto stopapply
if $hold == "" then goto stopapply
if $src == $dst then goto stopapply
if $src == $hold then goto stopapply
if $dst == $hold then goto stopapply
if $src == upd-last then goto stopapply
if $dst == upd-last then goto stopapply
if $hold == upd-last then goto stopapply
if $kind == kind then goto stopapply
if $kind == "" then goto stopapply
if $kind == tpl then set ukind = yes
if $kind == high then set ukind = yes
if $kind == tasm then set ukind = yes
if $kind == low then set ukind = yes
if $kind == c then set ukind = yes
if $kind == asm then set ukind = yes
if $ukind == no then goto stopapply
if $kind == c then set ustore = yes
if $kind == asm then set ustore = yes
if $ustore == yes then eko update: no c compiler. No external assembler. Bytes are stored only. Not compiled. Not started.
set usaw = miss
go stat $src then set usaw = here
if $usaw == miss then eko update: stopped. src is missing. Nothing changed.
if $usaw == miss then set umsg = stopped src missing
if $usaw == miss then goto putmsg
eko update: src is present. Byte count is the line above.
set uhad = old
go stat $dst or set uhad = new
if $uhad == new then eko update: dst is absent. The no file line above is expected.
if $uhad == old then eko update: dst is present. Byte count is the line above.
if $uhad == new then goto place
set usaw = miss
go stat $hold then set usaw = here
if $usaw == here then eko update: stopped. Hold already exists. Live dst stays. Nothing deleted.
if $usaw == here then set umsg = stopped hold exists
if $usaw == here then goto putmsg
eko update: hold is free. The no file line above is expected.
set usaw = fail
go copy $dst $hold then set usaw = kept
if $usaw == fail then eko update: stopped. Copy onto hold failed. Live dst stays. Hold was not replaced.
if $usaw == fail then set umsg = stopped backup failed
if $usaw == fail then goto putmsg
eko update: hold now keeps the old dst. The ok above is that copy. Live name is removed next. Hold stays.
set usaw = fail
go del $dst then set usaw = gone
if $usaw == fail then eko update: stopped. Live dst still in place. Hold keeps the old bytes.
if $usaw == fail then set umsg = stopped live remains
if $usaw == fail then goto putmsg
eko update: live dst is removed. Hold keeps the old bytes.
:place
if $uhad == new then eko update: placing src onto dst. No old file to back up. Hold is left untouched.
set ustep = fail
go copy $src $dst then set ustep = placed
if $ustep == placed then goto placedok
if $uhad == new then eko update: place failed. dst was absent. Nothing was written. Nothing was deleted.
if $uhad == new then goto putmsg
eko update: place failed. Putting the old bytes back from hold. Hold will stay.
set usaw = fail
go copy $hold $dst then set usaw = back
if $usaw == back then eko update: live dst is the old bytes again. Hold still has them. Hold was not deleted.
if $usaw == back then set umsg = stopped place failed restored
if $usaw == back then goto putmsg
eko update: restore failed. Hold still has the old bytes. Live dst may be missing. Copy hold onto dst by hand.
set umsg = stopped restore failed
goto putmsg
:placedok
if $uhad == old then eko update: dst is the new file. Hold keeps the old bytes. Hold was not deleted.
if $uhad == new then eko update: dst was created. There was no old file to keep.
if $ustore == yes then goto saystored
set ustart = no
if $run == yes then set ustart = ask
if $ustart == no then eko update: The file was not started.
if $ustart == ask then goto tellrun
goto saymsg
:tellrun
set ustart = run
if $kind == tasm then set ustart = tasm
if $kind == low then set ustart = tasm
if $ustart == tasm then eko update: you asked for the next line. Type: tasm $dst
if $ustart == run then eko update: you asked for the next line. Type: run $dst
eko update: This script does not start that file.
goto saymsg
:saystored
eko update: The file was not started.
set umsg = stored new
if $uhad == old then set umsg = stored hold kept
goto putmsg
:saymsg
set umsg = placed new
if $uhad == old then set umsg = placed hold kept
goto putmsg
:stopback
set umsg = refused names
eko update: backup refused. No copy was made. dst [$dst] hold [$hold].
eko update: Need two different leaf names. Not upd-last. Nothing was copied. Nothing was deleted.
goto putmsg
:stopapply
set umsg = refused names
eko update: refused. No copy was made. src [$src] dst [$dst] hold [$hold] kind [$kind].
eko update: Need three different leaf names. Not upd-last. kind tpl high tasm low c asm. Nothing changed.
goto putmsg
:dolog
eko update: opening upd-last. A missing file prints no file.
set usaw = miss
open upd-last then set usaw = here
if $usaw == here then eko update: end of status. This read did not replace upd-last.
if $usaw == miss then eko update: upd-last is missing. Nothing was replaced.
goto eof
:putmsg
set unote = no
if $note == note then goto writemsg
if $note == "" then goto writemsg
set unote = yes
:writemsg
if $unote == yes then put upd-last $note
if $unote == no then put upd-last $umsg
eko update: upd-last was replaced with one line. ok above means that line was stored. It is not the copy result.
eko update: put fail means the status line was not stored. Screen lines above are what happened.
goto eof
:eof
