/*
 * NMFileView -- the file list of the file manager (rmanager). Base Noah::Qt2ListView (the
 * vendor's QListView).
 *
 * Qt 6 port of the reverse-engineered class: the current directory, its history, the
 * enable flags of the window's title-bar buttons (search, delete, paste, cut, copy,
 * rename, new folder) and the file operations (open, cut, copy, paste, delete, rename,
 * new folder, search, launch).
 *
 * Host deviations (documented in the README): the storage root (the vendor's /mnt with
 * "UsrDisk" and "mmc") lists one disk, 本地磁盘, which is $HOME; there is no SD card. The
 * list follows the directory with QFileSystemWatcher (the vendor: dnotify + SIGRTMIN+1).
 */
#ifndef RMANAGER_NMFILEVIEW_H
#define RMANAGER_NMFILEVIEW_H

#include "nmtreattype.h"

#include "qt2listview.h"

#include <QStringList>

class NMFileItem;
class QFileSystemWatcher;
class NMFileRename;
class NMDirectoryCreate;
class NMFileSearch;

class NMFileView : public Noah::Qt2ListView
{
    Q_OBJECT
public:
    explicit NMFileView(const QString &dir, QWidget *parent = nullptr, bool hidden = false,
                        bool symlinks = false, bool thumbnails = false);

    void setDir(const QString &dir);
    QString cd() const { return m_currentDir; }
    QStringList history() const { return m_dirHistory; }
    void generateDir(const QString &dir);

    // The columns: name, total and usable size at the storage root, name and size
    // elsewhere (the vendor's generateDir). A header click sorts (QListView).
    void sortByColumn(int column);

    // The vendor's storage root: the list of disks (here: the single local disk, $HOME).
    // The local disk (本地磁盘): / on Linux, the home directory elsewhere.
    static QString diskRoot();
    static QString storageRoot() { return QStringLiteral("/__storage__"); }
    bool atStorageRoot() const { return m_atRoot; }

    // Open-dialog mode: a double click on a file chooses it (fileChosen) instead of launching it.
    void setOpenMode(bool on) { m_openMode = on; }

    void setShowHidden(bool hidden) { m_showHidden = hidden; }
    void setShowSymlinks(bool symlinks) { m_showSymlinks = symlinks; }
    void setShowThumbnails(bool thumbnails) { m_showThumbnails = thumbnails; }
    void setNameFilter(const QString &nameFilter);
    QString nameFilter() const { return m_nameFilter; }

    // The enable flags of the title-bar buttons (the vendor's +0xc4..+0xca bytes).
    bool enSearch() const { return m_enSearch; }
    bool enDelete() const { return m_enDelete; }
    bool enPaste() const { return m_enPaste; }
    bool enCut() const { return m_enCut; }
    bool enCopy() const { return m_enCopy; }
    bool enRename() const { return m_enRename; }
    bool enNewFolder() const { return m_enNewFolder; }

public slots:
    void updateDir();
    void parentDir();
    void lastDir();
    void search();
    void rename();
    void copy();
    void paste();
    void del();
    void cut();
    void newFolder();
    void selectAll();
    void deselectAll();

protected slots:
    void itemClicked(QListWidgetItem *item);
    void itemDoubleClicked(QListWidgetItem *item);
    void currentItemChanged();

signals:
    void fileChosen();
    void endPasting();
    void endDeleting();
    void dirChanged();
    void NMSelectionChanged(bool);

protected:
    void keyPressEvent(QKeyEvent *) override;
    void keyReleaseEvent(QKeyEvent *) override;
    bool m_returnPressed = false;   // a Return/Enter press came to this list
    void mouseDoubleClickEvent(QMouseEvent *) override;
    void listResizeEvent(QResizeEvent *) override;

private slots:
    void endRenaming();
    void endCreating();
    void entrySearchDir(const QString &dir);
    void treatFileChanged(E_TreatType type, const QString &path);

private:
    void sortItems(int column, bool ascending);

    bool m_enSearch = true;
    bool m_enDelete = false;
    bool m_enPaste = false;
    bool m_enCut = false;
    bool m_enCopy = false;
    bool m_enRename = false;
    bool m_enNewFolder = false;
    QString m_currentDir;
    QStringList m_dirHistory;
    NMFileRename *m_pRename = nullptr;
    NMDirectoryCreate *m_pMkdir = nullptr;
    NMFileSearch *m_pSearch = nullptr;
    // The renamed entry, by path (a refresh may replace the items while the dialog is open).
    QString m_renamePath;
    QFileSystemWatcher *m_watcher = nullptr;
    QListWidgetItem *m_pLastClicked = nullptr;
    bool m_savedSelected = false;
    bool m_showHidden;
    bool m_showSymlinks;
    bool m_showThumbnails;
    QString m_nameFilter = QStringLiteral("*");
    QString m_clipPath;
    int m_pasteMode = 0;   // 0 none, 1 cut, 2 copy
    int m_selState = 3;    // 0 ".." selected, 1 at the root, 2 a file, 3 none
    bool m_atRoot = false;
    bool m_openMode = false;
    int m_sortColumn = 0;
    bool m_sortAscending = true;
};

#endif // RMANAGER_NMFILEVIEW_H
