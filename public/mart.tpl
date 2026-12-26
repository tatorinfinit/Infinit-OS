# mart.tpl — prompts for infinitmart. Set act first. Next type: run mart
# act = help list files search get host gh url join port
# q = one word. name = one path. url = one address with no spaces.
# ok = yes allows a fetch. A fetch replaces the saved file.
# The pool name is infinitmart. The main port is 7422.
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
if $act == gh then goto dogh
if $act == url then goto dourl
if $act == join then goto dojoin
if $act == port then goto doport
eko mart: unknown request. Nothing was fetched.
eko mart: Use help list files search get host gh url join port.
goto eof
:dohelp
eko mart: set act = help
eko mart: set act = list
eko mart: set act = join
eko mart: set act = files
eko mart: set act = search
eko mart: set q = update
eko mart: set act = get
eko mart: set name = update.tpl
eko mart: set ok = yes
eko mart: set act = gh
eko mart: set name = public/update.tpl
eko mart: set act = url
eko mart: set url = http://10.0.2.100/mine/README.txt
eko mart: set act = port
eko mart: set act = host
eko mart: Next type run mart
eko mart: The name to search is infinitmart.
eko mart: The main port is 7422.
eko mart: list hears public pools. The host runs marts list in that same moment.
eko mart: A heard line is the pool, the repo name, the address.
eko mart: join uses marts add infinitmart.
eko mart: files prints the names in this catalog. It uses no network.
eko mart: search prints search. A hit is repo, the repo name, the file, the size, the mode.
eko mart: get replaces that name in your download folder. ok must be yes.
eko mart: gh fetches one path from the GitHub branch. ok must be yes.
eko mart: url fetches one address. ok must be yes.
eko mart: This disc keeps one address piece at 63 characters.
eko mart: port explains 7422. An HTTP port goes in the address.
eko mart: Next, stat the saved file. Place it with update.tpl onto a free hold.
eko mart: This script does not publish. It does not delete. It does not edit the kernel.
goto eof
:dolist
eko mart: running marts list. The host needs marts list in this same moment.
go marts list
eko mart: three words on a line are the pool, the repo name, the address.
eko mart: infinitmart is the pool to look for.
eko mart: A quiet line means no public pool was heard.
eko mart: A host types repo pool name infinitmart.
eko mart: A host types repo pool public. A host stays inside marts list.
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
eko mart: The pool name is infinitmart. This search looks for a file word.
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
eko mart: A no peer line means join infinitmart. Keep ok as yes. Run mart again.
eko mart: Place the file with update.tpl. Hold must be a free name. The download copy stays.
goto eof
:dogh
if $name == name then eko mart: name is unset. set name to a path. Nothing was fetched.
if $name == name then goto eof
if $name == "" then eko mart: name is empty. Nothing was fetched.
if $name == "" then goto eof
eko mart: gh replaces your download copy of $name
eko mart: The address is http://10.0.2.100/gh/$name
eko mart: Port 80 is the helper in this window. A peer uses port 7422.
if $ok == yes then goto doghnow
eko mart: set ok = yes to allow that replace. Nothing was fetched.
goto eof
:doghnow
eko mart: fetching $name
go download http://10.0.2.100/gh/$name to home
eko mart: saved means the download folder holds the bytes. stat that path.
eko mart: download fail means the helper sent nothing. Start the next infinit window.
eko mart: Place the file with update.tpl. Hold must be a free name.
goto eof
:dourl
if $url == url then eko mart: url is unset. set url to one address. Nothing was fetched.
if $url == url then goto eof
if $url == "" then eko mart: url is empty. Nothing was fetched.
if $url == "" then goto eof
eko mart: url replaces the saved file
eko mart: This disc keeps one address piece at 63 characters.
eko mart: A long GitHub address is split. Use act = gh for this branch.
eko mart: Port 80 is the usual HTTP port. Put the port in the address when it differs.
if $ok == yes then goto dourlnow
eko mart: set ok = yes to allow that replace. Nothing was fetched.
goto eof
:dourlnow
eko mart: fetching $url
go download $url to home
eko mart: saved means the download folder holds the bytes. stat that path.
eko mart: Place the file with update.tpl. Hold must be a free name.
goto eof
:dojoin
eko mart: joining infinitmart. The host needs marts list in this same moment.
eko mart: The main port is 7422. This disc keeps every machine on 7422.
go marts add infinitmart
eko mart: marts add infinitmart means the name was sent.
eko mart: pool not found means the host was quiet. Run list with the host inside marts list.
goto eof
:doport
eko mart: The main mart port is 7422.
eko mart: On this disc every machine uses 7422. The name infinitmart is enough.
eko mart: HTTP uses port 80 when the address names no port.
eko mart: Any other HTTP port goes in the address.
eko mart: download http://ADDRESS:PORT/FILE
goto eof
:dohost
eko mart: Type these yourself. This script leaves hosting off.
eko mart: link on
eko mart: repo on
eko mart: repo name infinitmart
eko mart: repo pool name infinitmart
eko mart: repo pool public
eko mart: The main port is 7422. Others find infinitmart on that port.
eko mart: Put public/manifest in users/YOU/repo/public with the files beside it.
eko mart: repo host on reads that manifest.
eko mart: repo publish appends a second line for a name already listed. Skip it here.
eko mart: repo list
eko mart: marts list
eko mart: Another machine reads the address from link. It types marts add infinitmart.
eko mart: A plain HTTP machine is download http://THATIP/FILE
eko mart: A different HTTP port is download http://THATIP:PORT/FILE
eko mart: In this window, port 80 serves a folder on the host machine.
eko mart: download http://10.0.2.100/mine/FILENAME
goto eof
:eof
