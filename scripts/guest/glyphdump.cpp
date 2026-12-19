// Guest helper (Qt/Embedded 2.3, runs on the NP1501 or its VM): renders glyphs with the
// device's own font matching and renderer and prints them as text, for
// scripts/build-hfsong.py.
//
// Build (MIPS gcc 4.1 toolchain, Qt 2.3.10 headers, the vendor libqte.so):
//   mipsel-linux-g++ -O1 -DQWS -fno-exceptions -fno-rtti -I<qt-2.3.10>/include glyphdump.cpp \
//       -o glyphdump -L<dir with libqte.so> -lqte -Wl,--unresolved-symbols=ignore-in-shared-libs
// Run on the device, with the vendor FreeType (the one in /usr/lib cannot open the MTF):
//   export QTDIR=/mnt/ProgFS/qt-2.3.10 QPEDIR=/mnt/ProgFS/QtPalmtop QWS_DISPLAY=LinuxFb:
//   export LD_LIBRARY_PATH=$QTDIR/lib:$QPEDIR/lib:/lib:/usr/lib
//   export LD_PRELOAD="$QPEDIR/lib/preloadable_libiconv.so $QTDIR/lib/libfreetype.so.6.3.8"
//   ./glyphdump Helvetica 32 75 chars.txt > hfsong32.txt     (qpe must be running)
//
// Usage: glyphdump <family> <size> <weight> <utf8-chars-file>
// Output: "F <infoFamily> <infoSize> <ascent> <descent>" then per glyph
//         "G <ucs> <advance> <x0> <w> <h> <gray hex, row major>" (x0: cell origin offset).
#include <qapplication.h>
#include <qfile.h>
#include <qfont.h>
#include <qfontinfo.h>
#include <qfontmetrics.h>
#include <qimage.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextstream.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    QApplication app(argc, argv, QApplication::GuiClient);
    if (argc < 5)
        return 2;
    QFont f(argv[1], atoi(argv[2]), atoi(argv[3]));
    QFontMetrics fm(f);
    QFontInfo fi(f);
    printf("F %s %d %d %d\n", fi.family().latin1(), fi.pointSize(), fm.ascent(), fm.descent());

    QFile file(argv[4]);
    if (!file.open(IO_ReadOnly))
        return 3;
    QByteArray raw = file.readAll();
    QString chars = QString::fromUtf8(raw.data(), raw.size());

    const int pad = 8;
    const int h = fm.ascent() + fm.descent();
    for (unsigned int i = 0; i < chars.length(); ++i) {
        QChar c = chars[i];
        if (c.unicode() < 32)
            continue;
        int adv = fm.width(c);
        int w = adv + 2 * pad;
        QPixmap pm(w, h);
        pm.fill(Qt::white);
        QPainter p(&pm);
        p.setFont(f);
        p.setPen(Qt::black);
        p.drawText(pad, fm.ascent(), QString(c));
        p.end();
        QImage img = pm.convertToImage();
        printf("G %d %d %d %d %d ", c.unicode(), adv, pad, w, h);
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
                printf("%02x", 255 - qGreen(img.pixel(x, y)));
        printf("\n");
    }
    return 0;
}
