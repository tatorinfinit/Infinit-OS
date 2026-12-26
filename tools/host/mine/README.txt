Put a file in this folder on the machine that runs ./infinit.

The shell reaches it on port 80:

download http://10.0.2.100/mine/FILENAME

Point INF_HOST_DIR at another folder before ./infinit to serve that folder instead.

Port 80 is the usual HTTP port. A different port goes in the address:

download http://ADDRESS:PORT/FILENAME
