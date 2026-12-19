/*
 * NMFileItem -- one row of the NMFileView list (rmanager, NP1501 file manager).
 *
 * Qt 6 port of the reverse-engineered class: a QListWidgetItem that knows the file it
 * stands for. The two columns are the name (with the type icon) and the size; the sort key
 * follows the vendor's key(): directories sort before files, ".." and the local disk
 * before the other directories, then the (lower-cased) name or the size.
 *
 * Host deviations (documented in the README): the local disk is $HOME (not /mnt/UsrDisk)
 * and there is no SD card (/mnt/mmc).
 */
#ifndef RMANAGER_NMFILEITEM_H
#define RMANAGER_NMFILEITEM_H

#include <QFileInfo>
#include <QListWidgetItem>

class NMFileItem : public QListWidgetItem
{
public:
    NMFileItem(QListWidget *parent, const QFileInfo &fi);
    // A storage-disk row (the vendor's /mnt/UsrDisk entry): shows total and available size
    // in the two size columns instead of the file's own size.
    NMFileItem(QListWidget *parent, const QString &name, double total, double avail);

    QString getFilePath() const { return m_fi.filePath(); }
    QString getFileName() const { return m_fi.fileName(); }
    QString getFileType();
    quint64 getFileSize() const;
    bool isDir() const { return m_fi.isDir(); }
    bool isDisk() const { return m_isDisk; }
    bool isExecutable() const { return m_fi.isExecutable(); }

    // Renames the file (the vendor's NMFileItem::rename): an empty name, the characters
    // / " ' * ?, a leading dot or a failed rename return false; "yes" at the replace prompt
    // returns true (a silent no-op).
    bool rename(const QString &name);

    // The vendor's sort key (the list sorts by it).
    QString sortKey(int column, bool ascending) const;

    // The size column's text ("<DIR> " or the size string).
    static QString sizeString(double size);

private:
    QFileInfo m_fi;
    bool m_isDisk = false;
};

#endif // RMANAGER_NMFILEITEM_H
