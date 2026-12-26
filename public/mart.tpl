# mart.tpl — search prompts. Install prompts. Set act first. Next type: run mart
# act = help list files search get host
# q = one word to search. name = one leaf. ok = yes allows the fetch.
# repo get replaces the same name in your download folder.
if $act == act then eko mart: act is unset. Showing help.
if $act == act then goto dohelp
if $act == "" then eko mart: act is empty. Showing help.
if $act == "" then goto dohelp
eko mart: request is $act
if $act == help then goto dohelp
if $act == list then goto dolist
if $act == files then goto dofiles
if $act == search then goto dosearch
if $act == get then goto doget
if $act == host then goto dohost
eko mart: unknown request. Nothing was fetched. Use help list files search get host.
goto eof
:dohelp
eko mart: set act = help
eko mart: set act = list
eko mart: set act = files
eko mart: set act = search
eko mart: set q = update
eko mart: set act = get
eko mart: set name = update.tpl
eko mart: set ok = yes
eko mart: Next type run mart
eko mart: list hears public pools. The host runs marts list in that same moment.
eko mart: A heard line is the pool, the repo name, the address.
eko mart: files prints the names in this catalog. It uses no network.
eko mart: search prints search. A hit is repo, the repo name, the file, the size, the mode.
eko mart: get replaces that name in your download folder. ok must be yes.
eko mart: After a get, stat the saved file. Place it with update.tpl onto a free hold.
eko mart: This script does not publish. It does not delete. It does not edit the kernel.
goto eof
:dolist
eko mart: running marts list. The host needs marts list in this same moment.
go marts list
eko mart: three words on a line are the pool, the repo name, the address.
eko mart: A quiet line means no public pool was heard.
eko mart: A host types repo pool name. A host types repo pool public. A host stays inside marts list.
goto eof
:dofiles
eko mart: update.tpl is the safe file replace.
eko mart: mart.tpl is these prompts.
eko mart: mart-help.txt is the same prompts as text.
eko mart: public/manifest lists each name with its size. The program reads that file.
goto eof
:dosearch
if $q == q then eko mart: q is unset. set q to one word. Nothing was searched.
if $q == q then goto eof
if $q == "" then eko mart: q is empty. Nothing was searched.
if $q == "" then goto eof
eko mart: running repo search. The host must be listening in this same moment.
eko mart: query is $q
go repo search $q
eko mart: a hit line starts with repo. It shows the name, the file, the size, the mode.
eko mart: no hit means no peer answered. Run list. Use the address it printed.
goto eof
:doget
if $name == name then eko mart: name is unset. set name to one leaf. Nothing was fetched.
if $name == name then goto eof
if $name == "" then eko mart: name is empty. Nothing was fetched.
if $name == "" then goto eof
eko mart: repo get replaces your download copy of $name
if $ok == yes then goto dogetnow
eko mart: set ok = yes to allow that replace. Nothing was fetched.
goto eof
:dogetnow
eko mart: fetching $name
go repo get $name
eko mart: saved means the download folder has the bytes. stat that path.
eko mart: A no peer line means join the address from list. Keep ok as yes. Run mart again.
eko mart: Place the file with update.tpl. Hold must be a free name. The download copy stays.
goto eof
:dohost
eko mart: Type these yourself. This script leaves hosting off.
eko mart: link on
eko mart: repo on
eko mart: repo name YOURNAME
eko mart: repo pool name YOURPOOL
eko mart: repo pool public
eko mart: Put public/manifest in users/YOU/repo/public with the files beside it.
eko mart: repo host on reads that manifest.
eko mart: repo publish appends another line for a name already listed. Skip it for these files.
eko mart: repo list
eko mart: marts list
goto eof
:eof
