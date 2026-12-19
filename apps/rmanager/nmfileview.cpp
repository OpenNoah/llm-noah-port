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

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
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

// The vendor's prompts: a QMessageBox::warning with 是/否 or 确定 button texts (Qt 2 codes;
// NMMessageBox returns the code of the clicked button).
int askYesNo(QWidget *parent, const QString &caption, const QString &text)
{
    NMMessageBox mb(caption, text, NMMessageBox::Warning, NMMessageBox::Yes, NMMessageBox::No, 0,
                    parent, true);
    mb.setButtonText(NMMessageBox::Yes, QString::fromUtf8("\xe6\x98\xaf"));   // 是
    mb.setButtonText(NMMessageBox::No, QString::fromUtf8("\xe5\x90\xa6"));    // 否
    return mb.exec();
}

int warnOk(QWidget *parent, const QString &caption, const QString &text)
{
    NMMessageBox mb(caption, text, NMMessageBox::Warning, NMMessageBox::Ok, 0, 0, parent, true);
    mb.setButtonText(NMMessageBox::Ok, QString::fromUtf8("\xe7\xa1\xae\xe5\xae\x9a"));   // 确定
    return mb.exec();
}

} // namespace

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
    const QString home = QDir::homePath();
    clear();

    if (dir == storageRoot()) {
        // The storage root: the list of disks. The vendor showed /mnt/UsrDisk (and the SD
        // card); the port has the single local disk, $HOME, with its total and available
        // size.
        m_atRoot = true;
        m_currentDir = storageRoot();
        QStorageInfo info(home);
        const double total = info.isValid() ? double(info.bytesTotal()) : 0.0;
        const double avail = info.isValid() ? double(info.bytesAvailable()) : 0.0;
        addItem(new NMFileItem(this, QCoreApplication::translate("QObject", "local"), total, avail));
        emit headersChanged();
    } else {
        m_atRoot = false;
        QString path = dir;
        if (!path.startsWith(home) && path != home)
            path = home;
        QDir d(path);
        if (!d.exists() || !d.isReadable())
            return;
        m_currentDir = d.canonicalPath();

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
    sortItems(m_sortColumn, m_sortAscending);
}

void NMFileView::sortItems(int column, bool ascending)
{
    // Directories (and the disk / ".." rows) first, then by the column's value.
    QList<QListWidgetItem *> items;
    for (int i = 0; i < count(); ++i)
        items.append(item(i));
    std::stable_sort(items.begin(), items.end(),
                     [column, ascending, this](QListWidgetItem *a, QListWidgetItem *b) {
                         auto *fa = dynamic_cast<NMFileItem *>(a);
                         auto *fb = dynamic_cast<NMFileItem *>(b);
                         const bool da = fa && (fa->isDir() || fa->isDisk());
                         const bool db = fb && (fb->isDir() || fb->isDisk());
                         if (da != db)
                             return da;   // dirs first
                         const bool upa = a->text() == QStringLiteral("..");
                         const bool upb = b->text() == QStringLiteral("..");
                         if (upa != upb)
                             return upa;
                         int cmp = 0;
                         if (column == 0) {
                             cmp = QString::localeAwareCompare(a->text(), b->text());
                         } else {
                             const QString sa = a->data(column == 1 ? Qt::UserRole + 1
                                                                    : Qt::UserRole + 2)
                                                  .toString();
                             const QString sb = b->data(column == 1 ? Qt::UserRole + 1
                                                                    : Qt::UserRole + 2)
                                                  .toString();
                             cmp = sa.trimmed().compare(sb.trimmed(), Qt::CaseInsensitive);
                         }
                         return ascending ? cmp < 0 : cmp > 0;
                     });
    for (QListWidgetItem *it : items) {
        takeItem(row(it));
        addItem(it);
    }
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
        setDir(m_currentDir == QDir::homePath() ? storageRoot() : fi->getFilePath());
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
    } else if (fi->isDir() && item->text() == QStringLiteral("..")) {
        setDir(m_currentDir == QDir::homePath() ? storageRoot() : fi->getFilePath());
    } else if (fi->isDir()) {
        setDir(fi->getFilePath());
    } else {
        if (launchFile(fi->getFilePath()) != -1)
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
    // The clipboard is one path; the mode selects move (1) or copy (2). A paste into the
    // clipboard's own directory is refused for a move.
    if (m_currentDir.startsWith(m_clipPath))
        m_pasteMode = 0;

    const QString name = QFileInfo(m_clipPath).fileName();
    const QString target = QDir(m_currentDir).filePath(name);
    bool ok = true;
    if (m_pasteMode == 1) {
        if (QFileInfo(m_clipPath).absolutePath() == QFileInfo(m_currentDir).absoluteFilePath()) {
            // A move within the same directory is a no-op (the vendor aborted here).
        } else if (QFile::exists(target)) {
            if (askYesNo(this, tr("\xe6\x8f\x90\xe7\xa4\xba\xe4\xbf\xa1\xe6\x81\xaf"),   // 提示信息
                         tr("\xe6\x96\x87\xe4\xbb\xb6\xe5\xb7\xb2\xe5\xad\x98\xe5\x9c\xa8,"
                             "\xe7\xa1\xae\xe5\xae\x9a\xe6\x9b\xbf\xe6\x8d\xa2?"))          // 文件已存在,确定替换?
                != NMMessageBox::Yes) {
                ok = false;
            } else {
                QFile::remove(target);
                ok = QFile::rename(m_clipPath, target);
            }
        } else {
            ok = QFile::rename(m_clipPath, target);
        }
    } else if (m_pasteMode == 2) {
        QString newName = name;
        if (QFileInfo(m_clipPath).absolutePath() == QFileInfo(m_currentDir).absoluteFilePath()) {
            // Same directory: prefix 复件_ until the target name is free.
            while (QFile::exists(QDir(m_currentDir).filePath(newName)))
                newName = QStringLiteral("\xe5\xa4\x8d\xe4\xbb\xb6_") + newName;   // 复件_
        }
        const QString copyTarget = QDir(m_currentDir).filePath(newName);
        if (QFile::exists(copyTarget)) {
            if (askYesNo(this, tr("\xe6\x8f\x90\xe7\xa4\xba\xe4\xbf\xa1\xe6\x81\xaf"),
                         tr("\xe6\x96\x87\xe4\xbb\xb6\xe5\xb7\xb2\xe5\xad\x98\xe5\x9c\xa8,"
                             "\xe7\xa1\xae\xe5\xae\x9a\xe6\x9b\xbf\xe6\x8d\xa2?"))
                != NMMessageBox::Yes) {
                ok = false;
            } else {
                QFile::remove(copyTarget);
                ok = QFile::copy(m_clipPath, copyTarget);
            }
        } else {
            ok = QFile::copy(m_clipPath, copyTarget);
        }
    }

    m_enPaste = false;
    m_pasteMode = 0;
    m_clipPath.clear();
    updateDir();
    emit endPasting();
    emit NMSelectionChanged(true);

    if (!ok)
        warnOk(this, tr("Paste file"), tr("Paste failed!"));
}

void NMFileView::del()
{
    const QList<QListWidgetItem *> items = selectedItems();
    if (items.isEmpty()) {
        emit endDeleting();
        return;
    }
    for (QListWidgetItem *it : items) {
        const QString path = static_cast<NMFileItem *>(it)->getFilePath();
        if (!QDir().remove(path)) {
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
    QListWidgetItem *item = currentItem();
    if (!item)
        return;
    m_itemToRename = static_cast<NMFileItem *>(item);
    m_savedSelected = item->isSelected();
    if (selectedItems().count() != 1)
        return;
    if (!m_pRename) {
        m_pRename = new NMFileRename(parentWidget());
        connect(m_pRename, &NMFileRename::lostFocus, this, &NMFileView::endRenaming);
    }
    m_pRename->setText(item->text());
    m_pRename->selectAll();
    m_pRename->show();
}

void NMFileView::endRenaming()
{
    if (!m_pRename || !m_itemToRename)
        return;
    if (m_pRename->result() != QDialog::Accepted) {
        m_itemToRename->setSelected(m_savedSelected);
    } else if (!static_cast<NMFileItem *>(m_itemToRename)->rename(m_pRename->text())) {
        warnOk(this, tr("Rename file"), tr("Rename failed!"));
    }
    m_itemToRename = nullptr;
}

void NMFileView::newFolder()
{
    if (!m_pMkdir) {
        m_pMkdir = new NMDirectoryCreate(parentWidget());
        connect(m_pMkdir, &NMDirectoryCreate::lostFocus, this, &NMFileView::endCreating);
    }
    m_pMkdir->setCurrentDir(m_currentDir);
    m_pMkdir->show();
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
    m_pSearch->setSearchDir(m_currentDir);
    m_pSearch->show();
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

// Opens the file with the application associated with its type ($OPIEDIR/apps/
// resourcemanager.app [MineType], keyed by the lower-cased extension); the file's path is
// appended to the command. -1 when there is no association.
int NMFileView::launchFile(const QString &path)
{
    QSettings cfg(Noah::qpeDir() + QStringLiteral("/apps/resourcemanager.app"),
                  QSettings::IniFormat);
    const QString app = cfg.value(QStringLiteral("MineType/")
                                  + NMFileItem(this, QFileInfo(path)).getFileType().toLower()).toString();
    if (app.isEmpty())
        return -1;
    const QString exe = Noah::qpeDir() + app;
    if (!QFile::exists(exe))
        return -1;
    QProcess::startDetached(exe, { path });
    return 0;
}
