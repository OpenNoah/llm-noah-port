#!/usr/bin/env python3
"""Build a grayscale bitmap font (.otb) of the device's HF_Song rendering.

HF_Song (fontdir: hfhei.mtf -> hifont_song_..._jm.mtf) is a Hifont MiniType font that only
the vendor's FreeType (qt-2.3.10/lib/libfreetype.so.6.3.8) can open. Qt/Embedded 2.3 picks
it for large requests (from about 27 px; SciCal's simple display asks for Helvetica 32
bold). The port cannot render MTF, so the glyphs are captured from the device itself:
scripts/guest/glyphdump.cpp, run on the NP1501 VM with the vendor libraries, draws each
character with QFont(family, size, weight) and prints its anti-aliased coverage. This
script turns such a dump into an sfnt holding one bitmap strike at the dump's pixel size
(family "HFSong<size>").

The strike is a colour one (CBLC/CBDT, PNG glyphs: black, alpha = the device's coverage).
Qt's FreeType engine mishandles grayscale EBDT strikes (it draws the 8-bit samples as 1-bit
rows), but draws colour bitmap glyphs as they are. The text is always drawn black (the
pen colour does not apply to colour glyphs; the device's display text is black).

The strike holds the glyphs at twice the size, each device pixel as 2x2 pixels (ppem and
line height doubled); Noah::deviceFont asks for half the strike's line height. Qt scales
colour bitmap strikes by (requested pixel size / strike line height): 0.5 here, and the
smooth halving of doubled pixels gives back the device pixels exactly. A strike at 1x
drawn at factor 1 would also be exact at scale 1, but Qt does not apply the painter's
scale to colour bitmap glyphs whose factor is exactly 1: on a scaled screen (high DPI)
they came out at their native size in device pixels, i.e. too small. At scale 2 the
doubled pixels are drawn as they are.

Metrics: FONT_DESCENT is the device descent + 1, as for the noah fonts (convert-fonts.py),
so that Qt 6's line height (ascent + descent) equals Qt 2's (ascent + descent + 1).

Steps: a 1-bit BDF with each glyph's ink box -> fonttosfnt -c (the sfnt structure: cmap,
metrics, the strike's index) -> fontTools: the strike becomes CBLC/CBDT with PNG images.

usage: build-hfsong.py <glyphdump output> <output.otb>
"""
import io
import os
import subprocess
import sys
import tempfile

from fontTools.ttLib import TTFont, newTable
from fontTools.ttLib.tables.C_B_D_T_ import cbdt_bitmap_format_17
from PIL import Image


def read_dump(path):
    head = None
    glyphs = []
    for ln in open(path, encoding="latin-1"):
        p = ln.split()
        if not p:
            continue
        if p[0] == "F":
            head = (p[1], int(p[2]), int(p[3]), int(p[4]))     # family, size, ascent, descent
        elif p[0] == "G" and len(p) == 7:
            u, adv, x0, w, h = map(int, p[1:6])
            glyphs.append((u, adv, x0, w, h, bytes.fromhex(p[6])))
    return head, glyphs


def ink_box(w, h, data):
    xs = [x for y in range(h) for x in range(w) if data[y * w + x]]
    ys = [y for y in range(h) for x in range(w) if data[y * w + x]]
    if not xs:
        return None
    return min(xs), min(ys), max(xs) + 1, max(ys) + 1


S = 2   # strike scale (see above)


def main():
    dump, out = sys.argv[1], sys.argv[2]
    (dev_family, size, ascent, descent), glyphs = read_dump(dump)
    family = "HFSong%d" % size

    # The BDF: the ink box of each glyph, every inked pixel set (the shape fonttosfnt needs;
    # the gray values replace it below).
    boxes = {}
    bdf = ["STARTFONT 2.1", "FONT -Noah-%s-Medium-R-Normal--%d-%d-75-75-P-0-ISO10646-1"
           % (family, S * size, S * size * 10),
           "SIZE %d 75 75" % (S * size),
           "FONTBOUNDINGBOX %d %d 0 %d" % (S * size * 2, S * (ascent + descent), -S * descent),
           "STARTPROPERTIES 7", 'FAMILY_NAME "%s"' % family, 'WEIGHT_NAME "Medium"', 'SLANT "R"',
           "FONT_ASCENT %d" % (S * ascent), "FONT_DESCENT %d" % (S * (descent + 1)),
           'CHARSET_REGISTRY "ISO10646"', 'CHARSET_ENCODING "1"', "ENDPROPERTIES",
           "CHARS %d" % len(glyphs)]
    for u, adv, x0, w, h, data in glyphs:
        box = ink_box(w, h, data)
        bdf += ["STARTCHAR U+%04X" % u, "ENCODING %d" % u, "SWIDTH %d 0" % (adv * 1000 // size),
                "DWIDTH %d 0" % (S * adv)]
        if box is None:
            bdf += ["BBX 0 0 0 0", "BITMAP", "ENDCHAR"]
            continue
        bx0, by0, bx1, by1 = box
        bw, bh = bx1 - bx0, by1 - by0
        # Each pixel as SxS pixels.
        boxes[u] = (S * bw, S * bh, bytes(data[y * w + x]
                                          for y in range(by0, by1) for _ in range(S)
                                          for x in range(bx0, bx1) for _ in range(S)))
        # BBX: width height xoff yoff (yoff: bottom edge relative to the baseline).
        bdf += ["BBX %d %d %d %d" % (S * bw, S * bh, S * (bx0 - x0), S * (ascent - by1)), "BITMAP"]
        for y in range(by0, by1):
            bits = "".join(("1" if data[y * w + x] else "0") * S for x in range(bx0, bx1))
            bits += "0" * (-len(bits) % 8)
            bdf += ["%0*X" % (len(bits) // 4, int(bits, 2))] * S
        bdf.append("ENDCHAR")
    bdf.append("ENDFONT")

    with tempfile.TemporaryDirectory() as tmp:
        src = os.path.join(tmp, "f.bdf")
        mono = os.path.join(tmp, "f.otb")
        open(src, "w", encoding="latin-1").write("\n".join(bdf) + "\n")
        subprocess.run(["fonttosfnt", "-c", "-o", mono, src], check=True, stderr=subprocess.DEVNULL)
        font = TTFont(mono)

    # The colour strike: ppem = the (doubled) pixel size (fonttosfnt derives it from the
    # line height), 32-bit depth, image format 17 (small metrics + PNG).
    cmap = font.getBestCmap()
    by_name = {cmap[u]: v for u, v in boxes.items()}
    eblc, ebdt = font["EBLC"], font["EBDT"]
    for strike in eblc.strikes:
        strike.bitmapSizeTable.ppemX = strike.bitmapSizeTable.ppemY = S * size
        strike.bitmapSizeTable.bitDepth = 32
        for sub in strike.indexSubTables:
            sub.imageFormat = 17
    strikes = []
    for strike_data in ebdt.strikeData:
        new = {}
        for name, g in strike_data.items():
            g.decompile()
            w, h = g.metrics.width, g.metrics.height
            img = Image.new("RGBA", (max(w, 1), max(h, 1)), (0, 0, 0, 0))
            if name in by_name:
                bw, bh, gray = by_name[name]
                if (w, h) != (bw, bh):
                    sys.exit("%s: box %dx%d, sfnt %dx%d" % (name, bw, bh, w, h))
                img.putdata([(0, 0, 0, a) for a in gray])
            png = io.BytesIO()
            img.save(png, "PNG", optimize=True)
            c = cbdt_bitmap_format_17(None, font)
            c.metrics = g.metrics
            c.imageData = png.getvalue()
            new[name] = c
        strikes.append(new)
    cblc, cbdt = newTable("CBLC"), newTable("CBDT")
    cblc.version = cbdt.version = 3.0
    cblc.strikes = eblc.strikes
    cbdt.strikeData = strikes
    del font["EBLC"], font["EBDT"]
    font["CBLC"], font["CBDT"] = cblc, cbdt
    from fontTools.misc.timeTools import timestampFromString
    font.recalcTimestamp = False   # fixed (the vendor fonts' date): a rebuild gives the same bytes
    font["head"].created = font["head"].modified = timestampFromString("Tue Nov  2 00:00:00 2010")
    font.save(out)
    print(out, family, "%d glyphs" % len(glyphs), os.path.getsize(out), "bytes")


if __name__ == "__main__":
    main()
