/*
 * NMSearchResult -- see nmsearchresult.h.
 */
#include "nmsearchresult.h"

#include "nmmessagebox.h"
#include "nmresultitem.h"
#include "nmmessagebox.h"
#include "nmresultview.h"

namespace {

// The vendor's yes/no prompt: a QMessageBox::warning with 是/否 button texts (Qt 2 codes;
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

#include "noahpaths.h"

#include <QFileInfo>
#include <QVBoxLayout>
#include <QLabel>
#include <QTimer>

NMSearchResult::NMSearchResult(QWidget *parent)
    : NMQDialog(parent, false)
{
    setObjectName(QStringLiteral("SearchResult"));
    SetCustomButtons(4);
    setWindowTitle(tr("Search"));
    // The vendor showed the result window maximised (showMaximized).
    setClientSize(320, 214);

    // The view fills the client area (a layout: a manual geometry here would be the
    // not-yet-laid-out client width, i.e. 0).
    auto *lay = new QVBoxLayout(client());
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);
    m_pView = new NMResultView(client());
    lay->addWidget(m_pView);

    connect(m_pView, &NMResultView::fileChanged, this, &NMSearchResult::fileChanged);
    connect(m_pView, &NMResultView::endDeleting, this, &NMSearchResult::hideTip);
    connect(m_pView, &NMResultView::itemSelectionChanged, this, &NMSearchResult::updateStateLabel);
    connect(m_pView, &NMResultView::clickDirItem, this, &NMSearchResult::procDirItem);

    m_pTip = new QLabel(client());
    const QPixmap pix(Noah::picPath(QStringLiteral("np1000/systemsettings/tis_1.png")));
    m_pTip->setGeometry((320 - pix.width()) / 2, (200 - pix.height()) / 2, pix.width(),
                        pix.height());
    m_pTip->setStyleSheet(QStringLiteral("background-image: url(%1)").arg(Noah::picPath(
        QStringLiteral("np1000/systemsettings/tis_1.png"))));
    m_pTip->hide();

    updateStateLabel();
}

NMSearchResult::~NMSearchResult() = default;

void NMSearchResult::insertItem(const QString &path)
{
    new NMResultItem(m_pView, QFileInfo(path));
}

void NMSearchResult::clear()
{
    m_pView->clear();
}

void NMSearchResult::selectedFirstItem()
{
    if (m_pView->count() > 0) {
        m_pView->setCurrentRow(0);
        m_pView->item(0)->setSelected(true);
    }
}

void NMSearchResult::showTip(const QString &tip)
{
    m_pTip->show();
    m_pTip->setText(tip);
}

void NMSearchResult::hideTip()
{
    m_pTip->hide();
}

void NMSearchResult::updateStateLabel()
{
    const bool has = m_pView->currentItem() != nullptr;
    m_cut = m_copy = m_rename = m_delete = has;
    UpdateTitleBar();
}

void NMSearchResult::procDirItem(const QString &dir)
{
    emit clickDirItem(dir);
    close();
}

void NMSearchResult::closeEvent(QCloseEvent *e)
{
    reject();
    emit lostFocus();
    QDialog::closeEvent(e);
}

QString NMSearchResult::GetButtonImageSrc(WindowDecorationInterface::Button button,
                                          int state) const
{
    // The vendor's pictures: pics/np1000/explorer/<name>[_clk|_gry].png; state bit 0 is
    // pressed, bit 1 (inverted) selects the "clicked" variant.
    const bool up = !((state & 1) && (state & 2));
    QString s = Noah::picPath(QStringLiteral("np1000/explorer/"));
    switch (button) {
    case WindowDecorationInterface::ExtraA:   // delete
        s += m_delete ? (up ? QStringLiteral("delete.png") : QStringLiteral("delete_clk.png"))
                      : QStringLiteral("delete_gry.png");
        break;
    case WindowDecorationInterface::ExtraB:   // cut
        s += m_cut ? (up ? QStringLiteral("cut.png") : QStringLiteral("cut_clk.png"))
                   : QStringLiteral("cut_gry.png");
        break;
    case WindowDecorationInterface::ExtraC:   // copy
        s += m_copy ? (up ? QStringLiteral("copy.png") : QStringLiteral("copy_clk.png"))
                    : QStringLiteral("copy_gry.png");
        break;
    case WindowDecorationInterface::ExtraD:   // rename
        s += m_rename ? (up ? QStringLiteral("rename.png") : QStringLiteral("rename_clk.png"))
                      : QStringLiteral("rename_gry.png");
        break;
    default:
        break;
    }
    return s;
}

void NMSearchResult::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:   // delete
        if (!m_delete)
            break;
        if (askYesNo(this, QString::fromUtf8("\xe5\x88\xa0\xe9\x99\xa4"),                 // 删除
                     QString::fromUtf8("\xe7\xa1\xae\xe5\xae\x9a\xe5\x88\xa0\xe9\x99\xa4?"))   // 确定删除?
            != NMMessageBox::Yes) {
            showTip(QString::fromUtf8("\xe5\x88\xa0\xe9\x99\xa4\xe4\xb8\xad...\n\xe8\xaf\xb7\xe7\xa8\x8d"
                                       "\xe5\x80\x99.."));                                                // 删除中...\n请稍候..
            QTimer::singleShot(0, m_pView, &NMResultView::del);
        }
        break;
    case WindowDecorationInterface::ExtraB:   // cut
        if (m_cut)
            m_pView->cut();
        break;
    case WindowDecorationInterface::ExtraC:   // copy
        if (m_copy)
            m_pView->copy();
        break;
    default:
        break;
    }
}
