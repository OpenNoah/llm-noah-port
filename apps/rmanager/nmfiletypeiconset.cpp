/*
 * NMFileTypeIconSet -- see nmfiletypeiconset.h.
 */
#include "nmfiletypeiconset.h"

#include "noahpaths.h"

#include <QSettings>

NMFileTypeIconSet *NMFileTypeIconSet::iconSet = nullptr;

NMFileTypeIconSet::NMFileTypeIconSet()
    : m_cache(100)
{
}

NMFileTypeIconSet::~NMFileTypeIconSet() = default;

NMFileTypeIconSet *NMFileTypeIconSet::Instance()
{
    if (!iconSet)
        iconSet = new NMFileTypeIconSet();
    return iconSet;
}

QPixmap NMFileTypeIconSet::icon(const QString &name)
{
    // The vendor reads ~/Settings/qpe.conf [FileTypeIcon] (Config::User).
    QSettings cfg(Noah::settingsDir() + QStringLiteral("/qpe.conf"), QSettings::IniFormat);

    QString key = name;
    if (key.isEmpty())
        key = QStringLiteral("UNKNOWN");

    QPixmap *pm = m_cache.object(key);
    if (!pm) {
        QString rel = cfg.value(QStringLiteral("FileTypeIcon/") + key.toUpper(),
                                 QStringLiteral("pics/np1000/filetype/%1.png").arg(key.toLower()))
                        .toString();
        QString path = Noah::qpeDir() + QStringLiteral("/") + rel;
        pm = new QPixmap(path);
        if (pm->isNull()) {
            rel = cfg.value(QStringLiteral("FileTypeIcon/UNKNOWN"),
                            QStringLiteral("pics/np1000/filetype/unknown.png"))
                   .toString();
            pm = new QPixmap(Noah::qpeDir() + QStringLiteral("/") + rel);
        }
        m_cache.insert(key, pm);
    }
    return *pm;
}
