/*
 * NMFileTypeIconSet -- process-wide pixmap cache for the file list (rmanager).
 *
 * Qt 6 port of the reverse-engineered class: a cache of the pixmaps of the file type icons.
 * icon(name) maps a type name (LOCAL, SD_CARD, FOLDER, UPDIRECT, or a file extension) to
 * its pixmap through the qpe configuration (group FileTypeIcon, key = the upper-cased name,
 * value = a path relative to the QtPalmtop directory), falling back to
 * pics/np1000/filetype/<lower-cased name>.png and then to the UNKNOWN icon.
 */
#ifndef RMANAGER_NMFILETYPEICONSET_H
#define RMANAGER_NMFILETYPEICONSET_H

#include <QCache>
#include <QPixmap>
#include <QString>

class NMFileTypeIconSet
{
public:
    NMFileTypeIconSet();
    ~NMFileTypeIconSet();

    static NMFileTypeIconSet *Instance();
    QPixmap icon(const QString &name);

private:
    QCache<QString, QPixmap> m_cache;
    static NMFileTypeIconSet *iconSet;
};

#endif // RMANAGER_NMFILETYPEICONSET_H
