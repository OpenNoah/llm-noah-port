/*
 * NMResultView -- see nmresultview.h.
 */
#include "nmresultview.h"

#include <QDir>
#include "nmmessagebox.h"
#include "nmresultitem.h"
#include "noahpaths.h"

#include <QKeyEvent>
#include <QShowEvent>
#include <QPainter>
#include <QProcess>
#include <QSettings>
#include <QStyledItemDelegate>

namespace {

// The two columns: the name (with the type icon) on the left, the size on the right (the
// same delegate as NMFileView's).
class RowDelegate : public QStyledItemDelegate
{
public:
    explicit RowDelegate(QListWidget *view) : m_view(view) {}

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
        const QString size = index.data(Qt::UserRole + 1).toString();
        const QRect sizeRect(option.rect.right() - 66, option.rect.top(), 60,
                             option.rect.height());
        painter->drawText(sizeRect, Qt::AlignVCenter | Qt::AlignRight, size);
        const QRect nameRect(option.rect.left() + 22, option.rect.top(),
                             option.rect.width() - 22 - 70, option.rect.height());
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
    QListWidget *m_view;
};

} // namespace


NMResultView::NMResultView(QWidget *parent)
    : QListWidget(parent)
{
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    setUniformItemSizes(true);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setItemDelegate(new RowDelegate(this));
    connect(this, &QListWidget::itemClicked, this, &NMResultView::itemClicked);
    connect(this, &QListWidget::itemDoubleClicked, this, &NMResultView::itemDoubleClicked);
}

void NMResultView::showEvent(QShowEvent *e)
{
    // The rows were laid out while the widget was hidden (viewport width 0); redo them.
    doItemsLayout();
    QListWidget::showEvent(e);
}

void NMResultView::keyPressEvent(QKeyEvent *e)
{
    // Enter on the current item behaves like a double click (the vendor).
    if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
        if (auto *item = currentItem())
            itemDoubleClicked(item);
        return;
    }
    QListWidget::keyPressEvent(e);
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
        if (launchFile(ri->getFilePath()) != -1)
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
    QListWidgetItem *item = currentItem();
    if (!item) {
        emit endDeleting();
        return;
    }
    const QString path = static_cast<NMResultItem *>(item)->getFilePath();
    if (!QDir().remove(path)) {
        emit endDeleting();
        NMMessageBox::warning(this, tr("Delete"), tr("Delete failed!"), NMMessageBox::Ok);
        emit endDeleting();
        return;
    }
    emit endDeleting();
}

int NMResultView::launchFile(const QString &path)
{
    QSettings cfg(Noah::qpeDir() + QStringLiteral("/apps/resourcemanager.app"),
                  QSettings::IniFormat);
    const QString app = cfg.value(QStringLiteral("MineType/")
                                  + NMResultItem(this, QFileInfo(path)).getFileType().toLower()).toString();
    if (app.isEmpty())
        return -1;
    const QString exe = Noah::qpeDir() + app;
    if (!QFile::exists(exe))
        return -1;
    QProcess::startDetached(exe, { path });
    return 0;
}
