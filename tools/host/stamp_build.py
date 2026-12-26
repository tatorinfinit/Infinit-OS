#!/usr/bin/env python3
"""Record when a 0.0003 image was built. Prints the lines ./make expects."""
import argparse
import datetime
import os


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", required=True)
    ap.add_argument("--build-dir", required=True)
    ap.add_argument("--name", required=True)
    ap.add_argument("--version", required=True)
    ap.add_argument("--boot", default="")
    ap.add_argument("--data", default="")
    ap.add_argument("--iso", default="")
    args = ap.parse_args()
    now = datetime.datetime.now()
    hour = now.strftime("%I").lstrip("0") or "12"
    ampm = now.strftime("%p").lower()
    visual = "%s-%s%s-%ss" % (hour, now.strftime("%M"), ampm, now.strftime("%S"))
    day = now.strftime("%Y-%m-%d")
    hour_dir = "%s%s" % (hour, ampm)
    rel = "dist/builds/stamps/%s/%s/%s-%s" % (day, hour_dir, visual, args.name)
    dest = os.path.join(args.root, rel)
    os.makedirs(dest, exist_ok=True)
    for src, leaf in (
        (args.boot, "boot.img"),
        (args.data, "data.img"),
        (args.iso, "os.iso"),
    ):
        if src and os.path.isfile(src):
            link = os.path.join(dest, leaf)
            if os.path.lexists(link):
                os.remove(link)
            try:
                os.link(src, link)
            except OSError:
                pass
    note = os.path.join(dest, "README.txt")
    with open(note, "w") as fh:
        fh.write("infinit OS %s\nbuilt %s\n" % (args.version, now.strftime("%Y-%m-%dT%H:%M:%S")))
    human = now.strftime("%Y-%m-%d %H:%M:%S")
    print("STAMP_REL=%s" % rel)
    print("STAMP_HUMAN=%s" % human)
    print("STAMP_VISUAL=%s" % visual)
    print("STAMP_DAY=%s" % day)
    print("STAMP_HOUR=%s" % hour_dir)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
