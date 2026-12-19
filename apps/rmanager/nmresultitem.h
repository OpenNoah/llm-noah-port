/*
 * NMResultItem -- one row of the search-result list (NMResultView / NMSearchResult).
 *
 * Same family as NMFileItem: the name and size columns and the type icon; the launch
 * association is the same ($OPIEDIR/apps/resourcemanager.app [MineType]).
 */
#ifndef RMANAGER_NMRESULTITEM_H
#define RMANAGER_NMRESULTITEM_H

#include <QFileInfo>
#include <QListWidgetItem>

class NMResultItem : public QListWidgetItem
{
public:
    NMResultItem(QListWidget *parent, const QFileInfo &fi);

    QString getFilePath() const { return m_fi.filePath(); }
    bool isDir() const { return m_fi.isDir(); }
    bool isExecutable() const { return m_fi.isExecutable(); }
    QString getFileType();
    static QString sizeString(double size);

private:
    QFileInfo m_fi;
};

#endif // RMANAGER_NMRESULTITEM_H
