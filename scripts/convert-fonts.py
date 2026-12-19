#!/usr/bin/env python3
"""Convert the NP1501 system bitmap fonts to compressed PCF for the Qt 6 ports.

The device's Qt/Embedded fontdir (/mnt/ProgFS/qt-2.3.10/lib/fonts) lists nine BDF fonts,
family "noah", 12/16/24 pixels, regular/bold/italic (public-domain ISAS Chinese character
set; the .qpf files next to them are pre-rendered copies). All nine carry the same XLFD
properties (FAMILY_NAME "Chinese Character", WEIGHT_NAME "Medium"), so a modern font
database would merge them; this script sets FAMILY_NAME "No12"/"No16"/"No24" (one family per size: FreeType keeps a
single bitmap strike per family), the weight and the slant
from the fontdir entry (plus CHARSET_ENCODING, see below) and the font metrics Qt/Embedded
2.3 derives (below), leaves the glyphs untouched, and writes <name>.pcf.gz with bdftopcf +
gzip.

Metrics: the Qt 2.3 BDF loader (qfontfactorybdf_qws.cpp) takes the ascent from
FONTBOUNDINGBOX (yoff + height: 14/18/26, not FONT_ASCENT 12/16/24) and the descent from
-yoff-1, else FONT_DESCENT (0); Qt 2 QFontMetrics::height() is ascent+descent+1 (19 for
noah 16), Qt 6's is ascent+descent. FONT_ASCENT is set to the Qt 2 ascent and
FONT_DESCENT to the Qt 2 descent + 1, so that text placement (vertical centring, line
spacing) comes out as on the device.

usage: convert-fonts.py <vendor fonts dir> <output dir>
"""
import gzip
import os
import re
import subprocess
import sys

FONTS = [  # file, weight name, slant (the vendor fontdir entries)
    ("noah_12.bdf", "Medium", "R"), ("noah_12_I.bdf", "Medium", "I"), ("noah_12_B.bdf", "Bold", "R"),
    ("noah_16.bdf", "Medium", "R"), ("noah_16_I.bdf", "Medium", "I"), ("noah_16_B.bdf", "Bold", "R"),
    ("noah_24.bdf", "Medium", "R"), ("noah_24_I.bdf", "Medium", "I"), ("noah_24_B.bdf", "Bold", "R"),
]


def qt2_metrics(head):
    bbx = re.search(r"^FONTBOUNDINGBOX (-?\d+) (-?\d+) (-?\d+) (-?\d+)$", head, re.M)
    h, yoff = int(bbx.group(2)), int(bbx.group(4))
    m = re.search(r"^FONT_DESCENT (-?\d+)$", head, re.M)
    descent = -yoff - 1
    if descent < 0:
        descent = int(m.group(1)) if m else 0
    return yoff + h, descent


def patch(text, weight, slant, size):
    head, sep, body = text.partition("ENDPROPERTIES\n")
    ascent, descent = qt2_metrics(head)
    lines = head.split("\n")
    out = []
    for ln in lines:
        if ln.startswith(("FAMILY_NAME ", "WEIGHT_NAME ", "SLANT ", "FOUNDRY ", "CHARSET_ENCODING ")):
            continue
        if ln.startswith("FONT_ASCENT "):
            ln = "FONT_ASCENT %d" % ascent
        elif ln.startswith("FONT_DESCENT "):
            ln = "FONT_DESCENT %d" % (descent + 1)
        if ln.startswith("FONT "):
            ln = "FONT -ISAS-No%d-%s-%s-Normal--%d-%d-75-75-C-0-ISO10646-1" % (
                size, weight, slant, size, size * 10)
        out.append(ln)
    # (No PIXEL_SIZE: FreeType then rejects the 24-pixel font, whose bounding box is 26
    # lines high; without it the size comes from the XLFD name and the font ascent.)
    # CHARSET_ENCODING "1": FreeType's PCF driver gives the font a Unicode charmap only when
    # both CHARSET_REGISTRY and CHARSET_ENCODING are present. FOUNDRY is dropped so that the
    # family name is "No<size>" (FreeType prefixes the foundry otherwise).
    props = ['FAMILY_NAME "No%d"' % size, 'WEIGHT_NAME "%s"' % weight, 'SLANT "%s"' % slant,
             'CHARSET_ENCODING "1"']
    text = "\n".join(out) + "\n".join(props) + "\n" + sep + body
    m = re.search(r"^STARTPROPERTIES (\d+)$", text, re.M)
    count = sum(1 for ln in text[m.end():text.index("ENDPROPERTIES")].split("\n")
                if ln and not ln.startswith("COMMENT"))
    return text[:m.start()] + "STARTPROPERTIES %d" % count + text[m.end():]


def main():
    src, dst = sys.argv[1], sys.argv[2]
    os.makedirs(dst, exist_ok=True)
    for name, weight, slant in FONTS:
        size = int(name.split("_")[1].split(".")[0])
        with open(os.path.join(src, name), encoding="latin-1") as f:
            text = patch(f.read(), weight, slant, size)
        pcf = subprocess.run(["bdftopcf"], input=text.encode("latin-1"),
                             stdout=subprocess.PIPE, check=True).stdout
        out = os.path.join(dst, name[:-4] + ".pcf.gz")
        with open(out, "wb") as f:
            f.write(gzip.compress(pcf, 9, mtime=0))
        print(out, len(pcf), os.path.getsize(out))


if __name__ == "__main__":
    main()
