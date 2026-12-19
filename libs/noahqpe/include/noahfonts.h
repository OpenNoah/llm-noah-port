/*
 * Device font matching.
 *
 * Qt/Embedded 2.3 on the NP1501 resolves every QFont request (QFontManager::get +
 * QMemoryManager::refFont) against the firmware font directory
 * (/mnt/ProgFS/qt-2.3.10/lib/fonts):
 *   - fontdir: HF_Song and HF_ZhiHei (HiFont "MiniType" .mtf, FreeType renderer, scalable,
 *     weight 50) and the "noah" BDF fonts (12/16/24 px; regular, bold, italic);
 *   - the pre-rendered .qpf files (noah_* copies of the BDFs, simsun 13/15/17 regular).
 * A file named after the request (family_size_weight[i].qpf) is used as is; otherwise each
 * candidate is scored (QFontManager::cmpFontDef: family +1000, -|weight difference|,
 * italic match +100, and for fixed sizes +1 minus the size difference, doubled when the
 * font is bigger), fontdir order breaking ties and a QPF winning a tie with a fontdir font.
 * One point is one pixel (the FreeType renderer runs at 72 dpi).
 *
 * deviceFont() repeats that choice and returns the corresponding host font:
 *   - noah: the device's own glyphs, loaded from Noah::fontDir() (the BDFs converted to
 *     PCF by scripts/convert-fonts.py), family "Noah", exact pixel size and style;
 *   - HF_Song / simsun: the MiniType and simsun fonts are not available to Qt 6; a host
 *     Song (serif) CJK face at the requested pixel size, regular weight (the device's
 *     FreeType renderer has no synthetic bold), else the host sans face;
 *   - HF_ZhiHei: a host sans-serif CJK face.
 * $NOAH_FONT_FAMILY overrides the host families of the fallbacks.
 */
#ifndef NOAH_FONTS_H
#define NOAH_FONTS_H

#include <QFont>
#include <QString>

namespace Noah {

// The font the device would use for QFont(family, pointSize, weight, italic) (Qt 2 weights:
// 50 normal, 75 bold).
QFont deviceFont(const QString &family, int pointSize, int weight = 50, bool italic = false);
// The application default (the device's "noah" 16 pt regular).
QFont defaultFont();
// Registers the device bitmap fonts (from fontDir()) with the font database; called by
// deviceFont, returns whether the "Noah" family is available.
bool loadDeviceFonts();
// Host fallback families: sans-serif CJK (HF_ZhiHei, missing glyphs) and Song (HF_Song).
QString fontFamily();
QString songFontFamily();

} // namespace Noah

#endif
