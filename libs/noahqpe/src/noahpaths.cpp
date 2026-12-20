#include "noahpaths.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QLocale>
#include <QStandardPaths>
#include <QStringList>
#include <cstdio>

namespace Noah {

static QString firstDir(const QStringList &candidates)
{
    for (const QString &c : candidates) {
        if (!c.isEmpty() && QFileInfo(c).isDir())
            return QDir::cleanPath(QFileInfo(c).absoluteFilePath());
    }
    return QString();
}

QString qpeDir()
{
    static QString dir;
    if (!dir.isNull())
        return dir;
    QStringList c;
    c << qEnvironmentVariable("QPEDIR") << qEnvironmentVariable("OPIEDIR");
    if (QCoreApplication::instance()) {
        const QString app = QCoreApplication::applicationDirPath();
        c << app + QStringLiteral("/../share/noah/QtPalmtop") << app + QStringLiteral("/QtPalmtop");
    }
#ifdef NOAH_DEFAULT_QPE_DIR
    c << QStringLiteral(NOAH_DEFAULT_QPE_DIR);
#endif
    dir = firstDir(c);
    if (dir.isEmpty()) {
        std::fprintf(stderr,
                     "noahqpe: firmware QtPalmtop directory not found; set QPEDIR (or OPIEDIR) "
                     "to an extracted copy of mnt/ProgFS/QtPalmtop\n");
        dir = QStringLiteral("");
    }
    return dir;
}

QString dataDir()
{
    static QString dir;
    if (!dir.isNull())
        return dir;
    QStringList c;
    c << qEnvironmentVariable("NOAH_DATA_DIR");
    const QString q = qpeDir();
    if (!q.isEmpty())
        c << q + QStringLiteral("/data") << q + QStringLiteral("/../Data")
          << q + QStringLiteral("/../../Data");
#ifdef NOAH_DEFAULT_DATA_DIR
    c << QStringLiteral(NOAH_DEFAULT_DATA_DIR);
#endif
    dir = firstDir(c);
    if (dir.isNull())
        dir = QStringLiteral("");
    return dir;
}

QString settingsDir()
{
    static QString dir;
    if (!dir.isNull())
        return dir;
    dir = qEnvironmentVariable("NOAH_SETTINGS_DIR");
    if (dir.isEmpty())
        dir = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
              + QStringLiteral("/noah/Settings");
    QDir().mkpath(dir);
    return dir;
}

QString fontDir()
{
    static QString dir;
    if (!dir.isNull())
        return dir;
    QStringList c;
    c << qEnvironmentVariable("NOAH_FONT_DIR");
    const QString q = qpeDir();
    if (!q.isEmpty())
        c << q + QStringLiteral("/../fonts");
#ifdef NOAH_DEFAULT_FONT_DIR
    c << QStringLiteral(NOAH_DEFAULT_FONT_DIR);
#endif
    dir = firstDir(c);
    if (dir.isNull())
        dir = QStringLiteral("");
    return dir;
}

QString picPath(const QString &rel)
{
    return qpeDir() + QStringLiteral("/pics/") + rel;
}

QString helpFile(const QString &app, const QString &window)
{
    QStringList langs;
    const QString sys = QLocale().name();       // e.g. zh_CN (Noah::applyLocale)
    langs << sys << sys.left(2) << QStringLiteral("zh_CN") << QStringLiteral("en");
    const QString base = qpeDir() + QStringLiteral("/help/");
    for (const QString &l : langs) {
        const QString d = base + l + QStringLiteral("/html/");
        for (const QString &name : { app + QLatin1Char('-') + window, window, app }) {
            if (name.isEmpty())
                continue;
            const QString f = d + name + QStringLiteral(".html");
            if (QFileInfo::exists(f))
                return f;
        }
    }
    return QString();
}

} // namespace Noah
