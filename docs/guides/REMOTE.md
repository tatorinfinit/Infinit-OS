# InfinitLink

`./infinit remote` starts the 0.0003 window and puts the guest serial console on TCP port 7420.

```
./infinit remote
```

The launcher prints `InfinitLink: TCP serial on 0.0.0.0:7420`. Login on that console is `root` / `root`. Another port is `INF_REMOTE_PORT=9000 ./infinit remote`.

This tree does not include `infinit-remote` or `demos/remote.tpl`. The disc file `scripts/remote.tpl` runs `demos/remote.tpl`, and that file is not on the 0.0003 disc.

The guest still has no TCP listen of its own. Port 7420 is the QEMU serial on the machine that ran `./infinit remote`.
