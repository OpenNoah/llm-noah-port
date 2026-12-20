/*
 * NMResultView -- see nmresultview.h.
 */
#include "nmresultview.h"

#include <QDir>
#include "nmmessagebox.h"
#include "nmresultitem.h"
#include "noahpaths.h"
#include "rmcommon.h"

#include <QKeyEvent>
#include <QShowEvent>
#include <QPainter>
#include <QProcess>
#include <QSettings>
#include <QResizeEvent>

NMResultView::NMResultView(QWidget *parent)
    : Noah::Qt2ListView(parent)
{
    // Qt 2 QListView's default: single selection.
    setSelectionMode(QAbstractItemView::SingleSelection);
    // The vendor: the Name and Size columns, Name in Manual mode, Size right-aligned; the
    // list sorts by name (QListView's default) with the sort indicator.
    addColumn(tr("Name"), -1);
    addColumn(tr("Size"), -1);
    setColumnWidthMode(0, Manual);
    setColumnAlignment(1, Qt::AlignRight);
    setSortIndicator(m_sortColumn, m_sortAscending);
    connect(this, &Noah::Qt2ListView::headerClicked, this, &NMResultView::sortByColumn);
    connect(this, &QListWidget::itemClicked, this, &NMResultView::itemClicked);
    connect(this, &QListWidget::itemDoubleClicked, this, &NMResultView::itemDoubleClicked);
}

void NMResultView::listResizeEvent(QResizeEvent *)
{
    // The vendor's resizeEvent: column 0 takes the rest.
    setColumnWidth(0, width() - frameWidth() * 2 - columnWidth(1) - columnWidth(2) - 20);
}

void NMResultView::insertSorted(NMResultItem *item)
{
    // Qt 2's QListView keeps its items in key order.
    const QString key = item->sortKey(m_sortColumn, m_sortAscending);
    int lo = 0, hi = count();
    while (lo < hi) {
        const int mid = (lo + hi) / 2;
        const int c = static_cast<NMResultItem *>(this->item(mid))->sortKey(m_sortColumn, m_sortAscending).compare(key);
        if (m_sortAscending ? c <= 0 : c >= 0)
            lo = mid + 1;
        else
            hi = mid;
    }
    insertItem(lo, item);
}

void NMResultView::sortByColumn(int column)
{
    // QListView::changeSortColumn: the same column toggles the direction.
    if (column == m_sortColumn)
        m_sortAscending = !m_sortAscending;
    else {
        m_sortColumn = column;
        m_sortAscending = true;
    }
    QListWidgetItem *cur = currentItem();
    QList<NMResultItem *> items;
    while (count() > 0)
        items.append(static_cast<NMResultItem *>(takeItem(0)));
    for (NMResultItem *it : std::as_const(items))
        insertSorted(it);
    if (cur)
        setCurrentItem(cur);
    setSortIndicator(m_sortColumn, m_sortAscending);
}

void NMResultView::keyPressEvent(QKeyEvent *e)
{
    // Nothing on the press of Return/Enter (Qt 2's QListView); the vendor acts on the
    // release.
    if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
        m_returnPressed = true;
        e->accept();
        return;
    }
    QListWidget::keyPressEvent(e);
}

void NMResultView::keyReleaseEvent(QKeyEvent *e)
{
    // The vendor: Return/Enter on the current item behaves like a double click.
    if (e->key() != Qt::Key_Return && e->key() != Qt::Key_Enter) {
        QListWidget::keyReleaseEvent(e);
        return;
    }
    // Only a key pressed here: the release of the Return that accepted a dialog (rename,
    // new folder) does not open the entry the refresh made current. (On the device that
    // release raced the dialog's closing and usually reached the list, which then went
    // up a level.)
    if (!m_returnPressed)
        return;
    m_returnPressed = false;
    if (auto *item = currentItem())
        itemDoubleClicked(item);
}

void NMResultView::itemClicked(QListWidgetItem *item)
{
    if (!item)
        return;
    if (item == m_lastClicked) {
        itemDoubleClicked(item);
        return;
    }
    auto *ri = static_cast<NMResultItem *>(item);
    if (ri->isDir()) {
        emit clickDirItem(ri->getFilePath());
    } else {
        m_lastClicked = item;
    }
}

void NMResultView::itemDoubleClicked(QListWidgetItem *item)
{
    if (!item)
        return;
    auto *ri = static_cast<NMResultItem *>(item);
    if (ri->isDir()) {
        emit clickDirItem(ri->getFilePath());
    } else {
        if (Rm::launchFile(ri->getFilePath()) != -1)
            return;
        NMMessageBox mb(QString::fromUtf8("\xe6\x8f\x90\xe7\xa4\xba\xe4\xbf\xa1\xe6\x81\xaf"),   // 提示信息
                        QString::fromUtf8("\xe6\xad\xa4\xe6\x96\x87\xe4\xbb\xb6\xe5\x9c\xa8\xe6\xad\xa4"
                                            "\xe4\xb8\x8d\xe8\x83\xbd\xe6\x89\x93\xe5\xbc\x80!"),   // 此文件在此不能打开!
                        NMMessageBox::Warning, NMMessageBox::Ok, 0, 0, this, true);
        mb.setButtonText(NMMessageBox::Ok, QString::fromUtf8("\xe7\xa1\xae\xe5\xae\x9a"));   // 确定
        mb.exec();
    }
}

void NMResultView::cut()
{
    const auto items = selectedItems();
    if (items.isEmpty())
        return;
    emit fileChanged(TreatCut, static_cast<NMResultItem *>(items.first())->getFilePath());
}

void NMResultView::copy()
{
    const auto items = selectedItems();
    if (items.isEmpty())
        return;
    emit fileChanged(TreatCopy, static_cast<NMResultItem *>(items.first())->getFilePath());
}

void NMResultView::del()
{
    // The vendor (0x439130): only the selected entry is removed (rm -rf) and its row taken
    // out of the list; on failure endDeleting(), the warning, then endDeleting() again.
    QListWidgetItem *item = currentItem();
    if (!item || !item->isSelected()) {
        emit endDeleting();
        return;
    }
    const QString path = static_cast<NMResultItem *>(item)->getFilePath();
    if (!Rm::removePath(path)) {
        emit endDeleting();
        Rm::warnOk(this, tr("Delete"), tr("Delete failed!"));
    } else {
        delete item;
    }
    emit endDeleting();
}
