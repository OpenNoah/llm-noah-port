#!/usr/bin/env python3
"""Populate assets/ from an extracted NP1501 firmware root filesystem.

The ports need the vendor's run-time files (pictures, translations, help, themes, sounds,
fonts). They are not part of this repository; this script copies them from a firmware tree
with the device layout:

  assets/QtPalmtop  <- <rootfs>/mnt/ProgFS/QtPalmtop   (the files listed in assets.txt)
  assets/Data       <- <rootfs>/mnt/Data               (the files listed in assets.txt)
  assets/fonts      <- <rootfs>/mnt/ProgFS/qt-2.3.10/lib/fonts, converted by convert-fonts.py

HF_Song and HF_ZhiHei are Hifont MiniType (.mtf) fonts. Converted to TrueType (HF_Song.ttf,
HF_ZhiHei.ttf, see docs/hifont-mtf.md), they are copied into assets/fonts with --hf-fonts DIR.
Without them, HF_Song falls back to a glyph capture from the device or its VM
(scripts/guest/glyphdump.cpp; --hfsong-dump builds assets/fonts/hfsong_<size>.otb), then to
the host Song face; HF_ZhiHei falls back to the host sans face.

usage: import-assets.py <rootfs> [--dest DIR] [--hf-fonts DIR] [--hfsong-dump FILE ...]
"""
import argparse
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))

# Firmware directory -> assets subdirectory.
TREES = [("mnt/ProgFS/QtPalmtop/", "QtPalmtop"), ("mnt/Data/", "Data")]


def manifest():
    with open(os.path.join(HERE, "assets.txt"), encoding="utf-8") as f:
        return [ln.strip() for ln in f if ln.strip() and not ln.startswith("#")]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("rootfs", help="extracted firmware root (contains mnt/ProgFS, mnt/Data)")
    ap.add_argument("--dest", default=os.path.join(HERE, os.pardir, "assets"),
                    help="output directory (default: assets/ in the source tree)")
    ap.add_argument("--hf-fonts", metavar="DIR",
                    help="directory holding the converted HF_Song.ttf / HF_ZhiHei.ttf")
    ap.add_argument("--hfsong-dump", action="append", default=[],
                    help="glyphdump output of HF_Song (repeatable, one per size)")
    args = ap.parse_args()
    dest = os.path.normpath(args.dest)

    missing = []
    copied = 0
    for rel in manifest():
        for prefix, sub in TREES:
            if rel.startswith(prefix):
                out = os.path.join(dest, sub, rel[len(prefix):])
                break
        else:
            sys.exit("assets.txt: %s is outside the known trees" % rel)
        src = os.path.join(args.rootfs, rel)
        if not os.path.isfile(src):
            missing.append(rel)
            continue
        os.makedirs(os.path.dirname(out), exist_ok=True)
        shutil.copyfile(src, out)
        copied += 1
    print("copied %d files into %s" % (copied, dest), flush=True)
    if missing:
        print("missing from the firmware tree (%d):" % len(missing), file=sys.stderr)
        for rel in missing:
            print("  " + rel, file=sys.stderr)

    fonts = os.path.join(dest, "fonts")
    os.makedirs(fonts, exist_ok=True)
    subprocess.run([sys.executable, "-I", os.path.join(HERE, "convert-fonts.py"),
                    os.path.join(args.rootfs, "mnt/ProgFS/qt-2.3.10/lib/fonts"), fonts], check=True)
    if args.hf_fonts:
        for name in ("HF_Song.ttf", "HF_ZhiHei.ttf"):
            src = os.path.join(args.hf_fonts, name)
            if os.path.isfile(src):
                shutil.copyfile(src, os.path.join(fonts, name))
            else:
                print("not found: " + src, file=sys.stderr)
    for dump in args.hfsong_dump:
        # The output name follows the dump's pixel size (its "F family size ..." line).
        with open(dump, encoding="latin-1") as f:
            size = next(int(ln.split()[2]) for ln in f if ln.startswith("F "))
        subprocess.run([sys.executable, "-I", os.path.join(HERE, "build-hfsong.py"), dump,
                        os.path.join(fonts, "hfsong_%d.otb" % size)], check=True)

    return 1 if missing else 0


if __name__ == "__main__":
    sys.exit(main())
