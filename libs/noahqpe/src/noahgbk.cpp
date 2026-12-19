#include "noahgbk.h"

#include <QStringDecoder>
#include <QStringEncoder>
#include <cstring>

namespace Noah {

namespace {
struct GbkSym {
    unsigned char a, b;
    char16_t u;
};
// Symbols of the GBK double-byte range used by the calculator texts.
const GbkSym kSyms[] = {
    { 0xa1, 0xcc, 0x221a },    // square root
    { 0xa6, 0xd0, 0x03c0 },    // pi
    { 0xa1, 0xc1, 0x00d7 },    // multiplication sign
    { 0xa1, 0xc2, 0x00f7 },    // division sign
    { 0xa3, 0xa1, 0xff01 },    // fullwidth !
};
} // namespace

QString fromGbk(const char *s, int len)
{
    if (!s)
        return QString();
    if (len < 0)
        len = int(std::strlen(s));
    QStringDecoder dec("GBK");
    if (dec.isValid())
        return dec.decode(QByteArrayView(s, len));
    QString out;
    for (int i = 0; i < len; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c < 0x80) {
            out += QChar(c);
            continue;
        }
        char16_t u = 0xfffd;
        if (i + 1 < len) {
            for (const GbkSym &g : kSyms)
                if (g.a == c && g.b == (unsigned char)s[i + 1])
                    u = g.u;
            ++i;
        }
        out += QChar(u);
    }
    return out;
}

QByteArray toGbk(const QString &s)
{
    QStringEncoder enc("GBK");
    if (enc.isValid())
        return enc.encode(s);
    QByteArray out;
    for (QChar ch : s) {
        if (ch.unicode() < 0x80) {
            out += char(ch.unicode());
            continue;
        }
        bool found = false;
        for (const GbkSym &g : kSyms) {
            if (g.u == ch.unicode()) {
                out += char(g.a);
                out += char(g.b);
                found = true;
                break;
            }
        }
        if (!found)
            out += '?';
    }
    return out;
}

} // namespace Noah
