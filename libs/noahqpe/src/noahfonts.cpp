#include "noahfonts.h"

#include "noahpaths.h"

#include <QDir>
#include <QFontDatabase>
#include <QFontInfo>
#include <QLoggingCategory>
#include <QStringList>
#include <QVector>

#include <cstdlib>

Q_LOGGING_CATEGORY(lcFonts, "noah.fonts", QtWarningMsg)

namespace Noah {

static QString firstFamily(const char *const *preferred, int n)
{
    const QStringList families = QFontDatabase::families();
    for (int i = 0; i < n; ++i) {
        if (families.contains(QString::fromLatin1(preferred[i])))
            return QString::fromLatin1(preferred[i]);
    }
    return QString();
}

QString fontFamily()
{
    static QString family;
    if (!family.isEmpty())
        return family;
    family = qEnvironmentVariable("NOAH_FONT_FAMILY");
    if (family.isEmpty()) {
        static const char *const preferred[] = { "Noto Sans CJK SC", "Source Han Sans SC",
                                                 "WenQuanYi Micro Hei", "WenQuanYi Zen Hei",
                                                 "Microsoft YaHei", "Droid Sans Fallback",
                                                 "Noto Sans", "DejaVu Sans" };
        family = firstFamily(preferred, int(sizeof preferred / sizeof *preferred));
        if (family.isEmpty())
            family = QFontDatabase::systemFont(QFontDatabase::GeneralFont).family();
    }
    return family;
}

QString songFontFamily()
{
    static QString family;
    if (!family.isEmpty())
        return family;
    family = qEnvironmentVariable("NOAH_SONG_FONT_FAMILY");
    if (family.isEmpty()) {
        static const char *const preferred[] = { "Noto Serif CJK SC", "Source Han Serif SC",
                                                 "AR PL UMing CN", "AR PL SungtiL GB",
                                                 "SimSun", "NSimSun", "Songti SC" };
        family = firstFamily(preferred, int(sizeof preferred / sizeof *preferred));
        if (family.isEmpty())
            family = fontFamily();
    }
    return family;
}

bool loadDeviceFonts()
{
    static int state = -1;
    if (state >= 0)
        return state == 1;
    state = 0;
    const QString dir = fontDir();
    if (dir.isEmpty()) {
        qCWarning(lcFonts, "device font directory not found (set NOAH_FONT_DIR); using host fonts");
        return false;
    }
    // noah_*.otb: the noah fonts; HF_Song.ttf, HF_ZhiHei.ttf: the Hifont MiniType fonts
    // converted to TrueType; hfsong_<px>.otb: HF_Song captured from the device (fallback).
    const QStringList files = QDir(dir).entryList({ QStringLiteral("noah_*.otb"),
                                                    QStringLiteral("HF_*.ttf"),
                                                    QStringLiteral("hfsong_*.otb") },
                                                  QDir::Files, QDir::Name);
    for (const QString &f : files) {
        const int id = QFontDatabase::addApplicationFont(dir + QLatin1Char('/') + f);
        qCDebug(lcFonts) << "load" << f << id << QFontDatabase::applicationFontFamilies(id);
        if (id >= 0)
            state = 1;
    }
    if (state == 1 && !QFontDatabase::families().contains(QStringLiteral("No16")))
        state = 0;
    if (state == 0)
        qCWarning(lcFonts) << "no device fonts loaded from" << dir << "; using host fonts";
    return state == 1;
}

namespace {

enum Kind { NoahFont, HFSong, HFZhiHei, SimSun };

struct Candidate {
    Kind kind;
    const char *family;
    int weight;
    bool italic;
    int pointSize;      // decipoints; 0 = scalable
    bool qpf;
};

// The firmware fonts in the order Qt/Embedded sees them: the fontdir entries, then the
// .qpf files (QDir name order).
const Candidate kCandidates[] = {
    { HFSong, "HF_Song", 50, false, 0, false },
    { HFZhiHei, "HF_ZhiHei", 50, false, 0, false },
    { NoahFont, "noah", 50, false, 120, false },
    { NoahFont, "noah", 50, true, 120, false },
    { NoahFont, "noah", 75, false, 120, false },
    { NoahFont, "noah", 50, false, 160, false },
    { NoahFont, "noah", 50, true, 160, false },
    { NoahFont, "noah", 75, false, 160, false },
    { NoahFont, "noah", 50, false, 240, false },
    { NoahFont, "noah", 50, true, 240, false },
    { NoahFont, "noah", 75, false, 240, false },
    { NoahFont, "noah", 50, false, 120, true },
    { NoahFont, "noah", 50, true, 120, true },
    { NoahFont, "noah", 75, false, 120, true },
    { NoahFont, "noah", 50, false, 160, true },
    { NoahFont, "noah", 50, true, 160, true },
    { NoahFont, "noah", 75, false, 160, true },
    { NoahFont, "noah", 50, false, 240, true },
    { NoahFont, "noah", 50, true, 240, true },
    { NoahFont, "noah", 75, false, 240, true },
    { SimSun, "simsun", 50, false, 130, true },
    { SimSun, "simsun", 50, false, 150, true },
    { SimSun, "simsun", 50, false, 170, true },
};

// QFontManager::cmpFontDef.
int cmpFontDef(const QString &family, int pointSize, int weight, bool italic, const Candidate &c)
{
    int r = 100;
    if (family.compare(QLatin1String(c.family), Qt::CaseInsensitive) == 0)
        r += 1000;
    r -= std::abs(weight - c.weight);
    if (italic == c.italic)
        r += 100;
    if (c.pointSize) {
        if (c.pointSize > pointSize)
            r += 1 - (c.pointSize - pointSize) * 2;
        else
            r += 1 - (pointSize - c.pointSize);
    }
    return r;
}

const Candidate *matchFont(const QString &family, int pointSize, int weight, bool italic)
{
    // An exact pre-rendered file (fontKey: lower-case family, decipoints, weight, "i").
    for (const Candidate &c : kCandidates) {
        if (c.qpf && family.compare(QLatin1String(c.family), Qt::CaseInsensitive) == 0 &&
            c.pointSize == pointSize && c.weight == weight && c.italic == italic)
            return &c;
    }
    // QFontManager::get: the first best fontdir font (strictly greater wins).
    const Candidate *best = nullptr;
    int bestVal = 0;
    for (const Candidate &c : kCandidates) {
        if (c.qpf)
            continue;
        int v = cmpFontDef(family, pointSize, weight, italic, c);
        if (best == nullptr || v > bestVal) {
            best = &c;
            bestVal = v;
        }
    }
    // QPF close matching: a QPF at least as good replaces it.
    for (const Candidate &c : kCandidates) {
        if (!c.qpf)
            continue;
        int v = cmpFontDef(family, pointSize, weight, italic, c);
        if (v >= bestVal) {
            best = &c;
            bestVal = v;
        }
    }
    return best;
}

} // namespace

QFont deviceFont(const QString &family, int pointSize, int weight, bool italic)
{
    const int deci = pointSize * 10;
    const Candidate *c = matchFont(family, deci, weight, italic);
    QFont f;
    if (c->kind == NoahFont && loadDeviceFonts()) {
        // One family per size ("No12", "No16", "No24"): FreeType keeps one bitmap strike per family.
        const QString noah = QStringLiteral("No%1").arg(c->pointSize / 10);
        f = QFont(noah);
        f.setPixelSize(c->pointSize / 10);
        f.setWeight(c->weight >= 75 ? QFont::Bold : QFont::Normal);
        f.setItalic(c->italic);
        // The device glyphs only; characters missing from them fall back to the host CJK
        // face through Qt's font merging.
        f.setStyleStrategy(QFont::PreferBitmap);
        f.setFamilies({ noah, fontFamily() });
        qCDebug(lcFonts) << family << pointSize << weight << italic << "-> noah" << c->pointSize / 10
                         << c->weight << c->italic << (c->qpf ? "qpf" : "bdf");
        return f;
    }
    if ((c->kind == HFSong || c->kind == HFZhiHei) && loadDeviceFonts()) {
        // The converted outline font. Drawn with Qt's own rendering (anti-aliased, unhinted,
        // fractional advances) rather than the device's: the shapes are the device's, the
        // spacing is slightly wider (the device truncates each advance to whole pixels), and
        // it stays sharp on scaled screens. The faces are regular only; the device does not
        // embolden them, so the requested weight is not applied.
        const QString hf = QLatin1String(c->family);
        if (QFontDatabase::families().contains(hf)) {
            f = QFont(hf);
            f.setPixelSize(pointSize);
            f.setWeight(QFont::Normal);
            f.setHintingPreference(QFont::PreferNoHinting);
            f.setStyleStrategy(QFont::PreferAntialias);
            f.setFamilies({ hf, c->kind == HFSong ? songFontFamily() : fontFamily() });
            qCDebug(lcFonts) << family << pointSize << weight << italic << "->" << hf;
            return f;
        }
    }
    if (c->kind == HFSong && loadDeviceFonts()) {
        // Without the converted font: a strike captured from the device at this pixel size: its anti-aliased glyphs;
        // characters it lacks come from the host Song face.
        const QString hf = QStringLiteral("HFSong%1").arg(pointSize);
        if (QFontDatabase::families().contains(hf)) {
            f = QFont(hf);
            // Qt scales a colour bitmap strike by pixel size / strike line height. The strike
            // holds the glyphs at twice the size, its line height twice Qt 2's (ascent +
            // descent + 1 = size + 1 for the FreeType renderer); this asks for half of it,
            // which gives the device pixels at scale 1 (see scripts/build-hfsong.py).
            f.setPixelSize(pointSize + 1);
            f.setFamilies({ hf, songFontFamily() });
            qCDebug(lcFonts) << family << pointSize << weight << italic << "-> HF_Song as" << hf;
            return f;
        }
    }
    switch (c->kind) {
    case HFZhiHei:
        f = QFont(fontFamily());
        break;
    case NoahFont:      // device fonts missing: a host face of the same size
    case HFSong:
    case SimSun:
    default:
        f = QFont(songFontFamily());
        break;
    }
    f.setPixelSize(c->pointSize ? c->pointSize / 10 : pointSize);
    f.setWeight(c->weight >= 75 ? QFont::Bold : QFont::Normal);
    f.setItalic(c->italic);
    f.setStyleStrategy(QFont::PreferAntialias);
    qCDebug(lcFonts) << family << pointSize << weight << italic << "->" << c->family << "as"
                     << f.family() << f.pixelSize() << f.weight();
    return f;
}

QFont defaultFont()
{
    return deviceFont(QStringLiteral("noah"), 16, 50, false);
}

} // namespace Noah
