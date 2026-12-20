/*
 * NMFileView -- see nmfileview.h.
 *
 * The list shows one row per entry (icon, name, size), directories first; ".." goes up.
 * The enable flags follow the vendor's currentItemChanged(): at the storage root every
 * action is off, on ".." or nothing only "new folder" is on, on a file all are on.
 *
 * The file operations use QFile/QDir (the vendor shelled out to mv/cp/rm); the messages
 * are the vendor's.
 */
#include "nmfileview.h"

#include "nmfileitem.h"
#include "nmfiletypeiconset.h"
#include "nmfilerename.h"
#include "nmmessagebox.h"
#include "nmdirectorycreate.h"
#include "nmfilesearch.h"
#include "noahpaths.h"
#include "rmcommon.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QKeyEvent>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QProcess>
#include <QSettings>
#include <QStorageInfo>
#include <algorithm>
#include <QShowEvent>
#include <QStyledItemDelegate>

namespace {

// The two columns: the name (with the type icon) on the left, the size on the right. The
// vendor's QListView drew them itself; a delegate keeps the list's own mouse handling (the
// vendor's two-click opening relies on it).
class RowDelegate : public QStyledItemDelegate
{
public:
    explicit RowDelegate(NMFileView *view) : m_view(view) {}

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override
    {
        painter->fillRect(option.rect,
                          option.state & QStyle::State_Selected ? option.palette.highlight()
                                                                : option.palette.base());

        const QFontMetrics fm(option.font);
        const int cy = option.rect.center().y();
        painter->setPen(option.palette.color(
            option.state & QStyle::State_Selected ? QPalette::HighlightedText
                                                  : QPalette::Text));

        const QIcon icon = index.data(Qt::DecorationRole).value<QIcon>();
        if (!icon.isNull())
            icon.paint(painter, QRect(option.rect.left() + 2, cy - 8, 16, 16));

        const int cols = m_view->columnCount();
        const int sizeW = 60;
        const int availW = cols == 3 ? 66 : 0;
        const QString size = index.data(Qt::UserRole + 1).toString();
        const QString avail = index.data(Qt::UserRole + 2).toString();
        const QRect sizeRect(option.rect.right() - sizeW - availW - 4, option.rect.top(), sizeW,
                             option.rect.height());
        painter->drawText(sizeRect, Qt::AlignVCenter | Qt::AlignRight, size);
        if (cols == 3) {
            const QRect availRect(option.rect.right() - availW, option.rect.top(), availW - 4,
                                  option.rect.height());
            painter->drawText(availRect, Qt::AlignVCenter | Qt::AlignRight, avail);
        }

        const QRect nameRect(option.rect.left() + 22, option.rect.top(),
                             option.rect.width() - 22 - sizeW - availW - 8,
                             option.rect.height());
        painter->drawText(nameRect, Qt::AlignVCenter | Qt::AlignLeft,
                          fm.elidedText(index.data(Qt::DisplayRole).toString(), Qt::ElideRight,
                                        nameRect.width()));
    }

    // The row spans the whole list width (the vendor's column 0 took the rest).
    QSize sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const override
    {
        return QSize(m_view->viewport()->width(), 20);
    }

private:
    NMFileView *m_view;
};

} // namespace

using Rm::askYesNo;
using Rm::warnOk;

NMFileView::NMFileView(const QString &dir, QWidget *parent, bool hidden, bool symlinks,
                       bool thumbnails)
    : QListWidget(parent), m_showHidden(hidden), m_showSymlinks(symlinks),
      m_showThumbnails(thumbnails)
{
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    setUniformItemSizes(true);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setSortingEnabled(false);
    setItemDelegate(new RowDelegate(this));
    // The vendor watched the listed directory with dnotify (F_NOTIFY, SIGRTMIN+1) and
    // refreshed the list from the signal handler (updateDir()).
    m_watcher = new QFileSystemWatcher(this);
    connect(m_watcher, &QFileSystemWatcher::directoryChanged, this, &NMFileView::updateDir);
    generateDir(dir);
    connect(this, &QListWidget::itemClicked, this, &NMFileView::itemClicked);
    connect(this, &QListWidget::itemDoubleClicked, this, &NMFileView::itemDoubleClicked);
    connect(this, &QListWidget::itemSelectionChanged, this, &NMFileView::currentItemChanged);
}

void NMFileView::setNameFilter(const QString &nameFilter)
{
    m_nameFilter = nameFilter;
    updateDir();
}

void NMFileView::setDir(const QString &dir)
{
    if (dir.startsWith(QStringLiteral("/dev"))) {
        warnOk(this, tr("File Manager"), tr("Can't show /dev/ directory."));
        return;
    }
    m_dirHistory.append(m_currentDir);
    generateDir(dir);
}

void NMFileView::generateDir(const QString &dir)
{
    // The port's tree: the storage root, then $HOME and below. A directory above $HOME
    // (".." from $HOME) is the storage root; one elsewhere is $HOME.
    const QString home = QDir(QDir::homePath()).canonicalPath();
    QString target = dir;
    if (target != storageRoot()) {
        const QString canon = QDir(dir).canonicalPath();
        if (canon.isEmpty())
            return;   // the vendor: no such directory, nothing changes
        const QString canonSlash = canon.endsWith(QLatin1Char('/')) ? canon : canon + QLatin1Char('/');
        if (canon == home || canon.startsWith(home + QLatin1Char('/')))
            target = canon;
        else if (home.startsWith(canonSlash))
            target = storageRoot();
        else
            target = home;
        if (target != storageRoot() && !QFileInfo(target).isReadable())
            return;
    }

    clear();
    m_pLastClicked = nullptr;   // the items are gone
    if (!m_watcher->directories().isEmpty())
        m_watcher->removePaths(m_watcher->directories());

    if (target == storageRoot()) {
        // The storage root: the list of disks. The vendor showed /mnt/UsrDisk (and the SD
        // card); the port has the single local disk, $HOME, with its total and available
        // size.
        m_atRoot = true;
        m_currentDir = storageRoot();
        QStorageInfo info(home);
        const double total = info.isValid() ? double(info.bytesTotal()) : 0.0;
        const double avail = info.isValid() ? double(info.bytesAvailable()) : 0.0;
        addItem(new NMFileItem(this, QCoreApplication::translate("QObject", "local"), total, avail));
        // The vendor: at /mnt the paste and new-folder buttons are off.
        m_enPaste = false;
        m_enNewFolder = false;
        emit headersChanged();
    } else {
        m_atRoot = false;
        const QDir d(target);
        m_currentDir = target;
        m_watcher->addPath(m_currentDir);
        // The vendor: elsewhere paste follows the clipboard, new folder is on.
        m_enPaste = m_pasteMode != 0;
        m_enNewFolder = true;

        // ".." (up; from $HOME to the storage root).
        {
            const QFileInfo up(m_currentDir + QStringLiteral("/.."));
            auto *item = new NMFileItem(this, up);
            item->setText(QStringLiteral(".."));
            item->setData(Qt::UserRole + 1, QString());
            item->setIcon(NMFileTypeIconSet::Instance()->icon(QStringLiteral("UPDIRECT")));
            addItem(item);
        }

        const QDir::Filters filters =
            QDir::Dirs | QDir::Files | (m_showHidden ? QDir::Hidden : QFlags<QDir::Filter>());
        const QFileInfoList list =
            d.entryInfoList(filters | QDir::NoDotAndDotDot, { QDir::Name, QDir::DirsFirst });
        for (const QFileInfo &fi : list) {
            if (!m_showSymlinks && fi.isSymLink())
                continue;
            addItem(new NMFileItem(this, fi));
        }
        emit headersChanged();
    }

    sortItems(m_sortColumn, m_sortAscending);
    // The first entry is selected (the vendor selects firstChild() unconditionally).
    if (count() > 0) {
        setCurrentRow(0);
        item(0)->setSelected(true);
    }
    emit dirChanged();
    currentItemChanged();
}

QStringList NMFileView::columnHeaders() const
{
    QStringList h;
    h << tr("Name");
    if (m_atRoot) {
        h << tr("TotalSize");
        h << tr("UsableSize");
    } else {
        h << tr("Size");
    }
    return h;
}

void NMFileView::sortByColumn(int column)
{
    if (column == m_sortColumn)
        m_sortAscending = !m_sortAscending;
    else {
        m_sortColumn = column;
        m_sortAscending = true;
    }
    QListWidgetItem *cur = currentItem();
    sortItems(m_sortColumn, m_sortAscending);
    if (cur)
        setCurrentItem(cur);
    emit headersChanged();
}

void NMFileView::sortItems(int column, bool ascending)
{
    // The vendor's QListView sorted by NMFileItem::key(): direction prefixes keep ".."
    // first and the directories ahead of the files either way; the size column compares
    // the zero-padded byte count. The descending order is the reversed key order.
    QList<QPair<QString, QListWidgetItem *>> keyed;
    while (count() > 0) {
        QListWidgetItem *it = takeItem(0);
        keyed.append({ static_cast<NMFileItem *>(it)->sortKey(column, ascending), it });
    }
    std::stable_sort(keyed.begin(), keyed.end(), [ascending](const auto &a, const auto &b) {
        const int c = a.first.compare(b.first);
        return ascending ? c < 0 : c > 0;
    });
    for (const auto &k : keyed)
        addItem(k.second);
}

void NMFileView::updateDir()
{
    generateDir(m_currentDir);
}

void NMFileView::parentDir()
{
    setDir(m_currentDir + QStringLiteral("/.."));
}

void NMFileView::lastDir()
{
    if (m_dirHistory.isEmpty())
        return;
    const QString dir = m_dirHistory.takeLast();
    generateDir(dir);
}

void NMFileView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
        if (auto *item = currentItem())
            itemDoubleClicked(item);
        return;
    }
    QListWidget::keyPressEvent(e);
}

void NMFileView::mouseDoubleClickEvent(QMouseEvent *)
{
    // The vendor opens on the second click of itemClicked(); nothing extra here.
}

void NMFileView::showEvent(QShowEvent *e)
{
    // The rows were laid out while the widget was hidden (viewport width 0); redo them.
    doItemsLayout();
    QListWidget::showEvent(e);
}

void NMFileView::itemClicked(QListWidgetItem *item)
{
    if (!item)
        return;
    if (item == m_pLastClicked) {
        itemDoubleClicked(item);
        return;
    }
    auto *fi = static_cast<NMFileItem *>(item);
    // The disk row and ".." navigate immediately (the vendor did so for the storage roots).
    if (fi->isDisk()) {
        setDir(QDir::homePath());
        return;
    }
    if (fi->isDir() && item->text() == QStringLiteral("..")) {
        setDir(fi->getFilePath());
        return;
    }
    m_pLastClicked = item;
}

void NMFileView::itemDoubleClicked(QListWidgetItem *item)
{
    if (!item)
        return;
    auto *fi = static_cast<NMFileItem *>(item);
    if (fi->isDisk()) {
        setDir(QDir::homePath());
    } else if (fi->isDir()) {
        setDir(fi->getFilePath());
    } else {
        if (Rm::launchFile(fi->getFilePath()) != -1)
            return;
        warnOk(this, tr("\xe6\x8f\x90\xe7\xa4\xba\xe4\xbf\xa1\xe6\x81\xaf"),   // 提示信息
               tr("\xe6\xad\xa4\xe6\x96\x87\xe4\xbb\xb6\xe5\x9c\xa8\xe6\xad\xa4"
                  "\xe4\xb8\x8d\xe8\x83\xbd\xe6\x89\x93\xe5\xbc\x80!"));           // 此文件在此不能打开!
    }
}

void NMFileView::currentItemChanged()
{
    int state;
    if (m_atRoot)
        state = 1;                      // at the storage root: every action off
    else {
        QListWidgetItem *item = currentItem();
        if (!item)
            state = 3;                  // nothing selected
        else
            state = (item->text() == QStringLiteral("..")) ? 0 : 2;
    }

    if (state == m_selState) {
        emit NMSelectionChanged(false);
        return;
    }
    m_selState = state;
    switch (state) {
    case 1:
        // At the storage root: every action off.
        m_enDelete = m_enPaste = m_enCut = m_enCopy = m_enRename = m_enNewFolder = false;
        emit NMSelectionChanged(true);
        return;
    case 0:
    case 3:
        // ".." selected / nothing selected: only new-folder stays enabled.
        m_enNewFolder = true;
        m_enDelete = m_enCut = m_enCopy = m_enRename = false;
        break;
    case 2:
        // A real file is selected.
        m_enNewFolder = m_enDelete = m_enCut = m_enCopy = m_enRename = true;
        emit NMSelectionChanged(true);
        return;
    }
    emit NMSelectionChanged(true);
}

void NMFileView::cut()
{
    m_pasteMode = 1;
    for (QListWidgetItem *it : selectedItems()) {
        m_enPaste = true;
        m_clipPath = static_cast<NMFileItem *>(it)->getFilePath();
        emit NMSelectionChanged(true);
        return;
    }
}

void NMFileView::copy()
{
    m_pasteMode = 2;
    for (QListWidgetItem *it : selectedItems()) {
        m_enPaste = true;
        m_clipPath = static_cast<NMFileItem *>(it)->getFilePath();
        emit NMSelectionChanged(true);
        return;
    }
}

void NMFileView::paste()
{
    // The vendor (0x424184): the clipboard is one path; the mode selects mv -f (1) or
    // cp -fpR (2). Pasting a directory into itself (or below it) clears the mode and fails
    // ("Paste failed!"); a cut into the clipboard's own directory and 否 at the replace
    // prompt end quietly; a failed mv/cp is reported as 粘贴失败 / 磁盘空间不足! (the
    // vendor's message for a non-zero exit status). Every path clears the clipboard.
    enum { Ok, Refused, Failed, Aborted } rc = Ok;
    if (m_currentDir == m_clipPath || m_currentDir.startsWith(m_clipPath + QLatin1Char('/'))) {
        m_pasteMode = 0;
        rc = Refused;
    }
    const QFileInfo clip(m_clipPath);
    const QString name = clip.fileName();
    const bool sameDir = clip.absolutePath() == m_currentDir;
    const QDir cur(m_currentDir);
    const QString replaceCaption = QString::fromUtf8("\xe6\x8f\x90\xe7\xa4\xba\xe4\xbf\xa1\xe6\x81\xaf");   // 提示信息
    const QString replaceText = QString::fromUtf8("\xe6\x96\x87\xe4\xbb\xb6\xe5\xb7\xb2\xe5\xad\x98\xe5\x9c\xa8,"
                                                  "\xe7\xa1\xae\xe5\xae\x9a\xe6\x9b\xbf\xe6\x8d\xa2?");      // 文件已存在,确定替换?

    if (m_pasteMode == 1) {
        if (sameDir) {
            rc = Aborted;   // a move onto itself
        } else if (QFileInfo::exists(cur.filePath(name))
                   && askYesNo(this, replaceCaption, replaceText) != NMMessageBox::Yes) {
            rc = Aborted;
        } else if (!Rm::movePath(m_clipPath, cur.filePath(name))) {
            rc = Failed;
        }
    } else if (m_pasteMode == 2) {
        QString newName = name;
        if (sameDir) {
            // Same directory: prefix 复件_ until the target name is free.
            while (QFileInfo::exists(cur.filePath(newName)))
                newName = QString::fromUtf8("\xe5\xa4\x8d\xe4\xbb\xb6_") + newName;   // 复件_
        }
        if (QFileInfo::exists(cur.filePath(newName))
            && askYesNo(this, replaceCaption, replaceText) != NMMessageBox::Yes) {
            rc = Aborted;
        } else if (!Rm::copyPath(m_clipPath, cur.filePath(newName))) {
            rc = Failed;
        }
    }

    m_enPaste = false;
    m_pasteMode = 0;
    m_clipPath.clear();
    updateDir();
    emit endPasting();
    emit NMSelectionChanged(true);

    if (rc == Refused)
        warnOk(this, tr("Paste file"), tr("Paste failed!"));
    else if (rc == Failed)
        warnOk(this, QString::fromUtf8("\xe7\xb2\x98\xe8\xb4\xb4\xe5\xa4\xb1\xe8\xb4\xa5"),          // 粘贴失败
               QString::fromUtf8("\xe7\xa3\x81\xe7\x9b\x98\xe7\xa9\xba\xe9\x97\xb4\xe4\xb8\x8d\xe8\xb6\xb3!"));   // 磁盘空间不足!
}

void NMFileView::del()
{
    // The vendor (0x413e2c): every selected entry is removed with rm -rf; on the first
    // failure endDeleting(), the warning, and endDeleting() again (a vendor quirk). The
    // list refreshes from the directory watch. ".." is never removed (rm refuses it).
    QStringList paths;
    for (QListWidgetItem *it : selectedItems())
        paths.append(static_cast<NMFileItem *>(it)->getFilePath());
    if (paths.isEmpty()) {
        emit endDeleting();
        return;
    }
    for (const QString &path : std::as_const(paths)) {
        if (!Rm::removePath(path)) {
            emit endDeleting();
            warnOk(this, tr("Delete"), tr("Delete failed!"));
            emit endDeleting();
            return;
        }
    }
    emit endDeleting();
}

void NMFileView::rename()
{
    // The vendor (0x412ba0): the dialog opens only when exactly one entry is selected.
    QListWidgetItem *item = currentItem();
    if (!item)
        return;
    m_renamePath = static_cast<NMFileItem *>(item)->getFilePath();
    m_savedSelected = item->isSelected();
    if (selectedItems().count() != 1)
        return;
    if (!m_pRename) {
        m_pRename = new NMFileRename(parentWidget());
        connect(m_pRename, &NMFileRename::lostFocus, this, &NMFileView::endRenaming);
    }
    m_pRename->setText(item->text());
    m_pRename->selectAll();
    m_pRename->showQpeMaximized();    // vendor: showMaximized()
}

void NMFileView::endRenaming()
{
    // The vendor (0x41e218): cancelled -> the entry's selection state is restored;
    // accepted -> NMFileItem::rename() (no refresh here: the directory watch does it).
    if (!m_pRename || m_renamePath.isEmpty())
        return;
    const QString path = m_renamePath;
    m_renamePath.clear();
    if (m_pRename->result() != QDialog::Accepted) {
        for (int i = 0; i < count(); ++i) {
            if (static_cast<NMFileItem *>(item(i))->getFilePath() == path) {
                item(i)->setSelected(m_savedSelected);
                break;
            }
        }
    } else if (!NMFileItem(nullptr, QFileInfo(path)).rename(m_pRename->text())) {
        warnOk(this, tr("Rename file"), tr("Rename failed!"));
    }
}

void NMFileView::newFolder()
{
    if (!m_pMkdir) {
        m_pMkdir = new NMDirectoryCreate(parentWidget());
        connect(m_pMkdir, &NMDirectoryCreate::lostFocus, this, &NMFileView::endCreating);
    }
    m_pMkdir->setCurrentDir(m_currentDir);
    m_pMkdir->showQpeMaximized();    // vendor: showMaximized()
}

void NMFileView::endCreating()
{
    if (m_pMkdir && m_pMkdir->result() == QDialog::Accepted) {
        const QString path = QDir(m_currentDir).filePath(m_pMkdir->text());
        if (!QDir().mkdir(path))
            warnOk(this, m_pMkdir->text(), tr("Folder creation failed!"));
    }
}

void NMFileView::search()
{
    if (!m_pSearch) {
        m_pSearch = new NMFileSearch(parentWidget());
        connect(m_pSearch, &NMFileSearch::entryDir, this, &NMFileView::entrySearchDir);
        connect(m_pSearch, &NMFileSearch::fileChanged, this, &NMFileView::treatFileChanged);
    }
    // At the storage root the vendor searched both disks; the port's one disk is $HOME.
    m_pSearch->setSearchDir(m_atRoot ? QDir::homePath() : m_currentDir);
    m_pSearch->showQpeMaximized();    // vendor: showMaximized()
}

void NMFileView::entrySearchDir(const QString &dir)
{
    generateDir(dir);
}

void NMFileView::selectAll()
{
    for (int i = 0; i < count(); ++i) {
        if (auto *fi = dynamic_cast<NMFileItem *>(item(i)); fi && !fi->isDir())
            item(i)->setSelected(true);
    }
}

void NMFileView::deselectAll()
{
    clearSelection();
}

void NMFileView::treatFileChanged(E_TreatType type, const QString &path)
{
    m_pasteMode = type;
    m_clipPath = path;
    updateDir();
}
