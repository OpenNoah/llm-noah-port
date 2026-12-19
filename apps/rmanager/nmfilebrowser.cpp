/*
 * NMFileBrowser -- see nmfilebrowser.h.
 *
 * The path line shows the current directory: "My Disks" at the storage root ($HOME), else
 * "local:" plus the path below it (the vendor's /mnt/UsrDisk mapping), with the type icon
 * (LOCAL at the root, FOLDER below). A path wider than the line scrolls (NMShiftLabel,
 * driven by a 3 s timer, the vendor's step -2 every 200 ms).
 */
#include "nmfilebrowser.h"

#include "nmfiletypeiconset.h"
#include "nmfileview.h"
#include "nmhelpbrowser.h"
#include "nmtitlebar.h"
#include "nmmessagebox.h"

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

#include "nmmessagebox.h"
#include "nmshiftlabel.h"
#include "noahgbk.h"
#include "noahpaths.h"

#include <QCloseEvent>
#include <QDir>
#include <QEvent>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QSettings>
#include <QTimer>


NMFileBrowser::NMFileBrowser(QWidget *parent)
    : NMQDialog(parent, false)
{
    init(NMFileView::storageRoot());
}

NMFileBrowser::~NMFileBrowser() = default;

void NMFileBrowser::init(const QString &dir)
{
    setObjectName(QStringLiteral("rmanager"));
    SetCustomButtons(7);
    setWindowTitle(tr("Resource Manager"));
    setClientSize(320, 214);

    // The vendor read ~/Settings/Filebrowser.conf [View]/[Menu]; the port keeps the same
    // keys in the port's settings directory.
    QSettings cfg(Noah::settingsDir() + QStringLiteral("/Filebrowser.conf"), QSettings::IniFormat);
    // The vendor's defaults: Hidden "FALSE", Symlinks "TRUE", KeepOpen "TRUE".
    const bool hidden = cfg.value(QStringLiteral("View/Hidden"), QStringLiteral("FALSE")).toString() == QLatin1String("TRUE");
    const bool symlinks = cfg.value(QStringLiteral("View/Symlinks"), QStringLiteral("TRUE")).toString() == QLatin1String("TRUE");
    const bool keepOpen = cfg.value(QStringLiteral("Menu/KeepOpen"), QStringLiteral("TRUE")).toString() == QLatin1String("TRUE");
    Q_UNUSED(keepOpen)

    QWidget *zone = new QWidget(client());
    zone->setGeometry(0, 0, 320, 24);
    zone->setStyleSheet(QStringLiteral("background-color: #bec5ca;"));

    m_pIcon = new QLabel(zone);
    m_pIcon->setGeometry(2, 2, 20, 20);

    m_pPathShift = new NMShiftLabel(zone);
    m_pPathShift->setGeometry(26, 2, 290, 20);

    // The vendor's QListView shows a column header (文件名 / 大小 / 可用大小); NMFileHeader
    // draws it above the list.
    m_pHeader = new NMFileHeader(client());
    m_pHeader->setGeometry(0, 24, 320, NMFileHeader::Height);
    fileView = new NMFileView(dir, client(), hidden, symlinks, false);
    fileView->setGeometry(0, 24 + NMFileHeader::Height, 320, 190 - NMFileHeader::Height);
    connect(m_pHeader, &NMFileHeader::clicked, fileView, &NMFileView::sortByColumn);
    connect(fileView, &NMFileView::headersChanged, this, [this] {
        m_pHeader->setColumns(fileView->columnHeaders());
        m_pHeader->setSortColumn(fileView->sortColumn(), fileView->sortAscending());
    });
    m_pHeader->setColumns(fileView->columnHeaders());
    m_pHeader->setSortColumn(fileView->sortColumn(), fileView->sortAscending());

    // The vendor window has context help (the "?" title-bar button).
    titleBarWidget()->setHelpVisible(true);
    connect(titleBarWidget(), &NMTitleBar::helpClicked, this, [this] {
        NMHelpBrowser::showHelp(Noah::helpFile(QStringLiteral("rmanager"), objectName()), this);
    });

    connect(fileView, &NMFileView::endDeleting, this, &NMFileBrowser::hideTip);
    connect(fileView, &NMFileView::endPasting, this, &NMFileBrowser::hideTip);
    connect(fileView, &NMFileView::dirChanged, this, &NMFileBrowser::updateDirMenu);
    connect(fileView, &NMFileView::NMSelectionChanged, this, &NMFileBrowser::updateStateLabel);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &NMFileBrowser::movingPath);

    updateDirMenu();

    m_pTip = new QLabel(client());
    const QPixmap pix(Noah::picPath(QStringLiteral("np1000/systemsettings/tis_1.png")));
    m_pTip->setStyleSheet(QStringLiteral("background-image: url(%1)").arg(
        Noah::picPath(QStringLiteral("np1000/systemsettings/tis_1.png"))));
    m_pTip->setGeometry((320 - pix.width()) / 2, (214 - pix.height()) / 2, pix.width(),
                        pix.height());
    m_pTip->hide();

    installEventFilter(this);
    fileView->installEventFilter(this);
}

QString NMFileBrowser::GetButtonImageSrc(WindowDecorationInterface::Button button,
                                         int state) const
{
    // The vendor's names: pics/np1000/explorer/<name>[_clk|_gry].png; the disabled picture
    // is the "_gry" one, the clicked one "_clk".
    const bool up = !((state & 1) && (state & 2));
    QString s = Noah::picPath(QStringLiteral("np1000/explorer/"));
    const char *base = nullptr;
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        base = fileView->enSearch() ? (up ? "search.png" : "search_clk.png") : "search_gry.png";
        break;
    case WindowDecorationInterface::ExtraB:
        base = fileView->enDelete() ? (up ? "delete.png" : "delete_clk.png") : "delete_gry.png";
        break;
    case WindowDecorationInterface::ExtraC:
        base = fileView->enPaste() ? (up ? "paste.png" : "paste_clk.png") : "paste_gry.png";
        break;
    case WindowDecorationInterface::ExtraD:
        base = fileView->enCut() ? (up ? "cut.png" : "cut_clk.png") : "cut_gry.png";
        break;
    case WindowDecorationInterface::ExtraE:
        base = fileView->enCopy() ? (up ? "copy.png" : "copy_clk.png") : "copy_gry.png";
        break;
    case WindowDecorationInterface::ExtraF:
        base = fileView->enRename() ? (up ? "rename.png" : "rename_clk.png") : "rename_gry.png";
        break;
    case WindowDecorationInterface::ExtraG:
        base = fileView->enNewFolder() ? (up ? "new.png" : "new_clk.png") : "new_gry.png";
        break;
    default:
        return QString();
    }
    return s + QLatin1String(base);
}

void NMFileBrowser::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        if (fileView->enSearch())
            fileView->search();
        break;
    case WindowDecorationInterface::ExtraB:
        if (fileView->enDelete()) {
            if (askYesNo(this, QString::fromUtf8("\xe5\x88\xa0\xe9\x99\xa4"),                 // 删除
                         QString::fromUtf8("\xe7\xa1\xae\xe5\xae\x9a\xe5\x88\xa0\xe9\x99\xa4?"))   // 确定删除?
                == NMMessageBox::Yes) {
                showTip(QString::fromUtf8("\xe5\x88\xa0\xe9\x99\xa4\xe4\xb8\xad...\n\xe8\xaf\xb7\xe7\xa8\x8d"
                                           "\xe5\x80\x99.."));                                              // 删除中...\n请稍候..
                QTimer::singleShot(0, fileView, &NMFileView::del);
            }
        }
        break;
    case WindowDecorationInterface::ExtraC:
        if (fileView->enPaste()) {
            showTip(QString::fromUtf8("\xe7\xb2\x98\xe8\xb4\xb4\xe4\xb8\xad...\n\xe8\xaf\xb7\xe7\xa8\x8d"
                                       "\xe5\x80\x99.."));                                                    // 粘贴中...\n请稍候..
            QTimer::singleShot(0, fileView, &NMFileView::paste);
        }
        break;
    case WindowDecorationInterface::ExtraD:
        if (fileView->enCut())
            fileView->cut();
        break;
    case WindowDecorationInterface::ExtraE:
        if (fileView->enCopy())
            fileView->copy();
        break;
    case WindowDecorationInterface::ExtraF:
        if (fileView->enRename())
            fileView->rename();
        break;
    case WindowDecorationInterface::ExtraG:
        if (fileView->enNewFolder())
            fileView->newFolder();
        break;
    default:
        break;
    }
}

int NMFileBrowser::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

QString NMFileBrowser::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        return tr("clicked to search");
    case WindowDecorationInterface::ExtraB:
        return tr("clicked to delete the select item");
    case WindowDecorationInterface::ExtraC:
        return tr("clicked to paster the file");
    case WindowDecorationInterface::ExtraD:
        return tr("clicked to cut the select file");
    case WindowDecorationInterface::ExtraE:
        return tr("clicked to copy the select file");
    case WindowDecorationInterface::ExtraF:
        return tr("clicked to rename the select file");
    case WindowDecorationInterface::ExtraG:
        return tr("clicked to creat new folder");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}

void NMFileBrowser::showTip(const QString &tip)
{
    m_pTip->show();
    m_pTip->setText(tip);
}

void NMFileBrowser::hideTip()
{
    m_pTip->hide();
}

void NMFileBrowser::updateStateLabel(bool selected)
{
    if (selected)
        UpdateTitleBar();
}

void NMFileBrowser::movingPath()
{
    m_pPathShift->moveText(-2);
    m_timer->start(200);
}

void NMFileBrowser::updateDirMenu()
{
    const QString cd = fileView->cd();
    const QString home = QDir::homePath();
    QString text;
    QString iconName;
    if (fileView->atStorageRoot()) {
        text = tr("My Disks");
        iconName = QStringLiteral("LOCAL");
    } else if (cd == home) {
        text = tr("local:");
        iconName = QStringLiteral("LOCAL");
    } else if (cd.startsWith(home)) {
        text = tr("local:") + cd.mid(home.length());
        iconName = QStringLiteral("LOCAL");
    } else {
        text = cd;
    }
    if (text.contains(QLatin1Char('/')))
        iconName = QStringLiteral("FOLDER");
    m_pIcon->setPixmap(NMFileTypeIconSet::Instance()->icon(iconName));
    m_pPathShift->setText(text);
    const QFontMetrics fm(m_pPathShift->font());
    if (fm.horizontalAdvance(text) < 291) {
        if (m_timer->isActive())
            m_timer->stop();
    } else {
        m_timer->start(3000);
    }
    updateStateLabel(true);
}

void NMFileBrowser::closeEvent(QCloseEvent *e)
{
    reject();
    emit lostFocus();
    QDialog::closeEvent(e);
}

bool NMFileBrowser::eventFilter(QObject *o, QEvent *e)
{
    // The vendor: Escape goes up (or closes at the root), Backspace is the delete button.
    if (e->type() == QEvent::KeyPress) {
        auto *ke = static_cast<QKeyEvent *>(e);
        if (ke->key() == Qt::Key_Escape) {
            if (fileView->cd() == QDir::homePath())
                close();
            else {
                fileView->generateDir(fileView->cd() + QStringLiteral("/.."));
                return true;
            }
        } else if (ke->key() == Qt::Key_Backspace) {
            ButtonClicked(WindowDecorationInterface::ExtraB);
        }
    }
    return QDialog::eventFilter(o, e);
}
