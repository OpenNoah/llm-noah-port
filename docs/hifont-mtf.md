# Hifont MiniType (.mtf) fonts: notes for a later conversion

Status: **converted.** The fonts were converted to TrueType outside this repository, by the
same route as below (dump through the vendor FreeType under qemu, then fontTools), with
bitmap-only glyphs and the full character map handled. The result, `HF_Song.ttf` and
`HF_ZhiHei.ttf`, is vendor data like the other fonts: not committed, copied into
`assets/fonts` (`import-assets.py --hf-fonts DIR`). `Noah::deviceFont` maps HF_Song /
HF_ZhiHei to them; the glyph capture (`scripts/guest/glyphdump.cpp` +
`scripts/build-hfsong.py`) remains the fallback for HF_Song.

Checked against the device (SciCal's 32 px display, 137 captured characters): the advances are
the font's advance truncated to whole pixels on the device; with FreeType unhinted the
glyphs match the device's anti-aliased glyphs (88 pixel-exact, the rest within small
coverage differences; 7 glyphs whose outline starts left of the pen, `& / 9 A V Y _`, sit
1 px further right on the device). FreeType's autohinter matches worse, so the device's
`MT_do_hinting` does little at this size. Qt 6 draws the font with fractional advances, so
port text is slightly wider than the device's; that is accepted (sharper on scaled screens).

Qt 6 and the 12/16/24 px strikes: Qt uses the outlines (anti-aliased) at every size, and
even without anti-aliasing it spaces strike glyphs by the outline advances, not the
strikes' own (wider) ones. No ported app uses HF_Song at those sizes.

The rest of this file is the earlier investigation, kept for reference (some of its guesses
were corrected by the conversion: the "failing" glyphs 32835-52784 are bitmap-only glyphs,
and the cmap iterator misses characters; look them up per code point).

## The fonts

Firmware directory: `/mnt/ProgFS/qt-2.3.10/lib/fonts`. `fontdir` lists them for Qt/Embedded
2.3's FreeType renderer (scalable, Unicode, smooth):

```
HF_Song   hfhei.mtf    FT n 50 0 us
HF_ZhiHei hfhei_zh.mtf FT n 50 0 us
```

| fontdir file | target | size | names in the `info` table |
| --- | --- | --- | --- |
| `hfhei.mtf` | `hifont_song_gb18030_WT_noah_ebx_s121624_a3_jm.mtf` | 5.9 MB | `hifont_song`, 汉风宋体; "(c) Copyright Hifont System Corp. 2005-2008", dated 20081128, GB18030 |
| (unused) | `hifont_song_gb18030_WT_noah_ebx_s121624_a2_jm.mtf` | 5.9 MB | an earlier revision of the same font (smaller cmap/glyf) |
| `hfhei_zh.mtf` | `hifont_zhihei_gb18030_noah_a1_jm.mtf` | 1.3 MB | `hifont_zhihei`, 汉风直黑体; "(c) Copyright HiFont System Corp. 2005-2007" |

`s121624` in the Song file name matches its embedded bitmap strikes (12/16/24 px).

Only HF_Song matters to the current ports: Qt/Embedded's font matching picks it for large
requests (from about 27 px), e.g. SciCal's simple display (`Helvetica` 32 bold). HF_ZhiHei is
not reached by any ported app.

### Availability

The fonts were not found for download under 汉风宋体 / 汉风直黑体 / `hifont_song`, nor is Hifont
System Corp. findable as a font vendor today ("HiFont" is now an unrelated Android app). Under
the variant name **汉峰直黑体** some font-sharing sites (likefont, fontke, qiuziti) list a TrueType
font `汉峰直黑体_gb18030_noah_s110` (version "2013-5-22, 1.30", 54,860 characters, marked
"commercial use requires a licence"): apparently extracted from a later Noah device. It is the
sans (ZhiHei) font, not HF_Song, and an unofficial redistribution of a licensed font; it was not
downloaded or used. No Song counterpart (汉峰宋体) was found.

Like the other vendor files, a converted font must not be committed: only the tools, with
`scripts/import-assets.py` building the font locally from the user's firmware.

## File format (what is visible without reverse engineering the driver)

Little-endian. A 16-byte header, then a table directory of 16-byte entries, sfnt-like:

```
00 00 01 00   version 1.0?
08 00         number of tables (Song: 8, ZhiHei: 5)
"MiniType\0\0"
then per table: char tag[8] (NUL padded), uint32 offset, uint32 length
```

| table | Song a3 (offset, length) | ZhiHei (offset, length) | presumably |
| --- | --- | --- | --- |
| `info` | 0x000090, 152 | 0x000060, 152 | date, charset, copyright, English and UTF-16LE Chinese names |
| `head` | 0x000128, 80 | 0x0000f8, 68 | global metrics (FreeType reports units_per_EM 256, ascender 220, descender -36, height 294) |
| `cmap` | 0x000178, 101,372 | 0x00013c, 4,524 | character map (FreeType exposes one: platform 3, encoding 1 = Unicode) |
| `glyf` | 0x018d74, 1,459,824 | 0x0012e8, 1,269,492 | outlines: ~44 bytes per glyph, so a compact (probably stroke/delta) encoding, not TrueType `glyf` |
| `cbox` | 0x17d3e4, 16,744 | 0x1371dc, 1,868 | glyph bounding boxes (per group of glyphs?) |
| `lsbw` | 0x18154c, 972 | -- | left side bearings / widths (few entries: probably per range, CJK sharing one width) |
| `ebdt` | 0x181918, 4,350,385 | -- | embedded bitmaps (12/16/24 px) |
| `ebct` | 0x5a7ac9, 18,950 | -- | the bitmaps' index |

The tables' internal layouts are unknown. The decoder lives in the vendor FreeType,
`qt-2.3.10/lib/libfreetype.so.6.3.8` (MIPS, FreeType 2.3.x plus a `minitype` driver; symbols
include `MTF_Parser_File`, `mtf_load_font`). The FreeType in `/usr/lib` (6.3.16) cannot open
the files ("Error 2 opening face").

## Approach taken: let the vendor FreeType decode

Rather than reverse engineering the format, `scripts/guest/mtfdump.c` loads every glyph through
the vendor FreeType's public API on the device (or its VM) and prints the outlines as text. A
host script would then write a TrueType font with fontTools.

Findings from a dump of the Song font (a3):

- `FT_New_Face` works: 52,785 glyphs, family `hifont_song`, style `Regular`, face flags 0x11
  (scalable, horizontal), units_per_EM 256, one Unicode charmap with 33,131 characters.
- With `FT_LOAD_NO_SCALE` the driver returns outlines whose points are all (0, 0) and zero
  metrics. Scaled loads work: at 1024 px with `FT_LOAD_NO_HINTING | FT_LOAD_NO_BITMAP` the
  coordinates (26.6) are multiples of 256, i.e. exactly the 256-unit design grid. So the dump
  is lossless at 1024 px; dividing by 256 gives font units.
- Outlines are TrueType-style: on-curve and conic (quadratic) off-curve points
  (`tags & 3` = 1 or 0). They map directly onto a TrueType `glyf` table, without curve
  approximation. Example: '0' (glyph 20), advance 116 units, 1 contour of 25 points.
- Coverage (characters whose glyph loads): ASCII 96/96; GB2312's 6,763 hanzi all present; CJK
  Unified 20,902; CJK Extension A 6,582.
- **Open problem:** glyph ids 32,835-52,784 (19,950 glyphs, the top of the range) fail to load
  at every size (12, 16, 24, 32, 1024) and with every flag combination tried (no-bitmap,
  unhinted, default), with error -65536 (0xffff0000). 3,330 mapped characters use them: 108
  Latin Extended, 2,651 other symbols (U+0250-U+2FFF), 571 CJK punctuation/symbols
  (U+3000-U+33FF). Possibly glyphs that exist only as embedded bitmaps in `ebdt`/`ebct`
  (52,785 - 32,835 = 19,950; the bitmap tables are large) and are reached through another path,
  or a driver limit. Whether the device draws these characters at all is not yet checked
  (e.g. with glyphdump at 12/16/24 px).
- Performance: dumping all glyphs takes 17 s in the VM; the text output is 24 MB (1.1 MB
  gzipped) and copies out over the serial console in seconds.

## Remaining work

1. Decide on the failing glyph range: check what the device shows for those characters at the
   bitmap sizes and at 32 px; if they are bitmap-only, dump them as bitmaps (12/16/24 px) or
   leave them to the host fallback.
2. Host converter (`scripts/build-mtf.py`, say): dump -> fontTools `FontBuilder` with
   `glyf` (quadratic contours, UPEM 256 or scaled to 1024/2048), `hmtx` from the advances,
   `cmap` from the C lines, `name` (family `hifont_song`, Chinese name 汉风宋体),
   `OS/2`/`hhea` from the `S`/`F` lines (ascender 220, descender -36 units; Qt 2 line height
   = ascent + descent + 1, as with the noah fonts).
3. Hook into `scripts/import-assets.py` (`--mtf-dump`), and in `Noah::deviceFont` map HF_Song
   to the converted family at any size (replacing the 32 px capture and its 2x colour-strike
   workaround, see `scripts/build-hfsong.py`).
4. Fidelity: the device renders HF_Song hinted (crisp stems at 32 px); a converted TTF renders
   unhinted in Qt. Compare against the 32 px capture (`glyphdump`) and the device screenshots;
   if it is too soft, consider keeping captured strikes for the sizes the apps use, or the
   embedded bitmaps for 12/16/24 px.
5. Optionally the same for HF_ZhiHei (no bitmap tables, 5 tables only).

## Running the dumper

Build (MIPS gcc 4.1 toolchain, FreeType 2.x headers; links against the vendor library):

```sh
mipsel-linux-gcc -O1 -I<freetype>/include scripts/guest/mtfdump.c -o mtfdump \
    <rootfs>/mnt/ProgFS/qt-2.3.10/lib/libfreetype.so.6.3.8
```

Run on the device or VM, with the vendor FreeType first:

```sh
export LD_LIBRARY_PATH=/mnt/ProgFS/qt-2.3.10/lib:/lib:/usr/lib
export LD_PRELOAD=/mnt/ProgFS/qt-2.3.10/lib/libfreetype.so.6.3.8
./mtfdump /mnt/ProgFS/qt-2.3.10/lib/fonts/hfhei.mtf 1024 > song.txt
```

Output format: see the comment at the top of `mtfdump.c`.
