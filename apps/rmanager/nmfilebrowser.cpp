/*
 * NMFileBrowser -- see nmfilebrowser.h.
 *
 * The path line shows the current directory: "My Disks" (我的磁盘) at the storage root, else
 * "local:" plus the path below $HOME (the vendor's /mnt/UsrDisk mapping), with the type
 * icon (LOCAL at the root and on the disk, FOLDER below). A path wider than the line scrolls (NMShiftLabel,
 * driven by a 3 s timer, the vendor's step -2 every 200 ms).
 */
#include "nmfilebrowser.h"

#include "nmfiletypeiconset.h"
#include "nmfileitem.h"
#include "nmfileview.h"
#include "nmhelpbrowser.h"
#include "nmtitlebar.h"
#include "nmmessagebox.h"

#include "rmcommon.h"

using Rm::askYesNo;
using Rm::warnOk;

#include "nmmessagebox.h"
#include "nmshiftlabel.h"
#include "noahgbk.h"
#include "noahpaths.h"

#include <QCloseEvent>
#include <QDir>
#include <QEvent>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QFileInfo>
#include <QLineEdit>
#include <QPushButton>
#include <QSettings>
#include <QTimer>


NMFileBrowser::NMFileBrowser(QWidget *parent)
    : NMQDialog(parent, false)
{
    init(NMFileView::storageRoot());
}

NMFileBrowser::NMFileBrowser(QWidget *parent, bool openDialog)
    : NMQDialog(parent, openDialog), m_dialog(openDialog)
{
    init(NMFileView::storageRoot());
}

NMFileBrowser::NMFileBrowser(QWidget *parent, SaveMode)
    : NMQDialog(parent, true), m_dialog(true), m_save(true)
{
    init(NMFileView::storageRoot());
}

NMFileBrowser::~NMFileBrowser() = default;

void NMFileBrowser::setFileName(const QString &name)
{
    if (m_nameEdit)
        m_nameEdit->setText(name);
}

QString NMFileBrowser::GetSaveFileName() const
{
    return fileView->cd() + QLatin1Char('/') + (m_nameEdit ? m_nameEdit->text() : QString());
}

void NMFileBrowser::setMultiSelection(bool enable)
{
    m_multi = enable;
    fileView->setSelectionMode(enable ? QAbstractItemView::ExtendedSelection
                                      : QAbstractItemView::SingleSelection);
}

void NMFileBrowser::setNameFilter(const QString &nameFilter) { fileView->setNameFilter(nameFilter); }
void NMFileBrowser::setDir(const QString &dir)
{
    fileView->setDir(dir);
    fileView->clearSelection();
    fileView->setCurrentItem(nullptr);
}

NMFileItem *NMFileBrowser::selectedItem() const
{
    const auto items = fileView->selectedItems();
    return items.isEmpty() ? nullptr : static_cast<NMFileItem *>(items.first());
}

QString NMFileBrowser::selectedPath() const
{
    NMFileItem *it = selectedItem();
    return it ? it->getFilePath() : QString();
}

// The vendor's accept: nothing selected asks for a selection (stays open); one selected
// directory is entered instead of closing.
void NMFileBrowser::accept()
{
    if (m_save) {
        // The vendor's NMSaveFileDialog::accept: no name warns; a selected directory is
        // entered; a name that is a directory enters it; an existing file asks first.
        if (m_nameEdit->text().isEmpty()) {
            warnOk(this, QCoreApplication::translate("NMSaveFileDialog", "Warning"),
                   QCoreApplication::translate("NMSaveFileDialog", "Please input filename first."));
            return;
        }
        NMFileItem *sel = selectedItem();
        if (sel && sel->isDir()) {
            fileView->setDir(sel->getFilePath());
            return;
        }
        const QString name = GetSaveFileName();
        const QFileInfo fi(name);
        if (fi.isDir()) {
            fileView->setDir(name);
            m_nameEdit->clear();
            return;
        }
        if (fi.exists()
            && askYesNo(this, QCoreApplication::translate("NMSaveFileDialog", "warning"),
                        QCoreApplication::translate("NMSaveFileDialog", "replace?"))
                != NMMessageBox::Yes)
            return;
        NMQDialog::accept();
        emit lostFocus();
        return;
    }
    NMFileItem *it = selectedItem();
    if (!it) {
        if (m_needConfirm) {
            warnOk(this, QString::fromUtf8("\xe6\x8f\x90\xe7\xa4\xba"),                       // 提示
                   QString::fromUtf8("\xe8\xaf\xb7\xe9\x80\x89\xe6\x8b\xa9\xe9\xa1\xb9\xe7\x9b\xae\xef\xbc\x8c"
                                     "\xe7\x84\xb6\xe5\x90\x8e\xe7\x82\xb9\xe5\x87\xbb\xe7\xa1\xae\xe5\xae\x9a"));  // 请选择项目，然后点击确定
            return;
        }
    } else if (!m_multi && it->isDir()) {
        fileView->setDir(it->getFilePath());
        return;
    }
    NMQDialog::accept();
    emit lostFocus();
}

void NMFileBrowser::init(const QString &dir)
{
    setObjectName(QStringLiteral("rmanager"));
    SetCustomButtons(7);
    setWindowTitle(tr("Resource Manager"));
    setClientSize(320, 214);
    if (m_dialog)
        SetCustomButtons(2);

    // The vendor read ~/Settings/Filebrowser.conf [View]/[Menu]; the port keeps the same
    // keys in the port's settings directory.
    QSettings cfg(Noah::settingsDir() + QStringLiteral("/Filebrowser.conf"), QSettings::IniFormat);
    // The vendor's defaults: Hidden "FALSE", Symlinks "TRUE", KeepOpen "TRUE".
    const bool hidden = cfg.value(QStringLiteral("View/Hidden"), QStringLiteral("FALSE")).toString() == QLatin1String("TRUE");
    const bool symlinks = cfg.value(QStringLiteral("View/Symlinks"), QStringLiteral("TRUE")).toString() == QLatin1String("TRUE");
    const bool keepOpen = cfg.value(QStringLiteral("Menu/KeepOpen"), QStringLiteral("TRUE")).toString() == QLatin1String("TRUE");
    Q_UNUSED(keepOpen)

    // The vendor: a zone (QHBoxLayout: the icon label, which takes the width left over, and
    // the 290x20 path label) above the list (QVBoxLayout); the zone is its layout's 20 pixels
    // high, the list takes the rest.
    // (On a desktop the window can be resized: the path label then takes the width left of
    // the icon, the list the rest; see layoutClient.)
    QWidget *zone = m_pZone = new QWidget(client());
    zone->setGeometry(0, 0, 320, 20);
    zone->setStyleSheet(QStringLiteral("background-color: #bec5ca;"));
    m_pIcon = new QLabel(zone);
    m_pIcon->setGeometry(0, 0, 30, 20);
    m_pIcon->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_pPathShift = new NMShiftLabel(zone);
    m_pPathShift->setGeometry(30, 0, 290, 20);
    fileView = new NMFileView(dir, client(), hidden, symlinks, false);
    fileView->setGeometry(0, 20, 320, 194);
    fileView->setAllColumnsShowFocus(true);
    // The vendor window has context help (the "?" title-bar button: rmanager.html).
    setContextHelp(true);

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
    if (m_dialog) {
        // Zone C: OK and Cancel (a 1x5 grid: columns 1 and 3 of five equal ones); the save
        // dialog has the file name line and the Save button under the path instead.
        zone->setGeometry(0, 0, 320, 26);
        m_pPathShift->setGeometry(30, 0, 290, 26);
        m_pIcon->setGeometry(0, 0, 30, 26);
        if (m_save) {
            QLabel *lbl = new QLabel(QCoreApplication::translate("NMSaveFileDialog", "FileName"), client());
            lbl->setGeometry(0, 26, 54, 26);
            lbl->setStyleSheet(QStringLiteral("background-color: #bec5ca;"));
            m_nameEdit = new QLineEdit(client());
            m_nameEdit->setGeometry(54, 26, 222, 26);
            m_ok = new QPushButton(QCoreApplication::translate("NMSaveFileDialog", "Save"), client());
            m_ok->setGeometry(276, 26, 44, 26);
            connect(m_ok, &QPushButton::clicked, this, &NMFileBrowser::accept);
            fileView->setGeometry(0, 52, 320, 162);
            SetCustomButtons(2);
        } else {
            fileView->setGeometry(0, 26, 320, 162);
            m_ok = new QPushButton(QString::fromUtf8("\xe7\xa1\xae\xe5\xae\x9a"), client());      // 确定
            m_cancel = new QPushButton(QString::fromUtf8("\xe5\x8f\x96\xe6\xb6\x88"), client());  // 取消
            m_ok->setGeometry(64, 188, 64, 26);
            m_cancel->setGeometry(192, 188, 64, 26);
            connect(m_ok, &QPushButton::clicked, this, &NMFileBrowser::accept);
            connect(m_cancel, &QPushButton::clicked, this, &NMFileBrowser::reject);
            connect(m_cancel, &QPushButton::clicked, this, &NMFileBrowser::lostFocus);
        }
        if (m_save)
            connect(fileView, &QListWidget::itemClicked, this, [this](QListWidgetItem *it) {
                auto *fi = static_cast<NMFileItem *>(it);   // a clicked file fills the name line
                if (fi && !fi->isDir() && !fi->isDisk())
                    m_nameEdit->setText(fi->text());
            });
        fileView->setOpenMode(true);
        connect(fileView, &NMFileView::fileChosen, this, &NMFileBrowser::accept);
        setMultiSelection(false);
        setCloseIsBack(true);
        if (m_save)
            setContextHelp(false);
    } else {
        setResizable(true);
    }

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
    if (m_dialog) {
        if (button == WindowDecorationInterface::ExtraA)
            base = fileView->enDelete() ? (up ? "delete.png" : "delete_clk.png") : "delete_gry.png";
        else if (button == WindowDecorationInterface::ExtraB)
            base = fileView->enRename() ? (up ? "rename.png" : "rename_clk.png") : "rename_gry.png";
        else
            return QString();
        return s + QLatin1String(base);
    }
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
    if (m_dialog) {
        if (button == WindowDecorationInterface::ExtraA && fileView->enDelete()) {
            if (askYesNo(this, QString::fromUtf8("\xe5\x88\xa0\xe9\x99\xa4"),
                         QString::fromUtf8("\xe7\xa1\xae\xe5\xae\x9a\xe5\x88\xa0\xe9\x99\xa4?"))
                == NMMessageBox::Yes)
                QTimer::singleShot(0, fileView, &NMFileView::del);
        } else if (button == WindowDecorationInterface::ExtraB && fileView->enRename()) {
            fileView->rename();
        }
        return;
    }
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
    const QString home = NMFileView::diskRoot();
    QString text;
    QString iconName;
    if (fileView->atStorageRoot()) {
        text = tr("My Disks");
        iconName = QStringLiteral("LOCAL");
    } else if (cd == home) {
        text = tr("local:");
        iconName = QStringLiteral("LOCAL");
    } else if (cd.startsWith(home)) {
        text = tr("local:") + (home == QLatin1String("/") ? QLatin1String("/") + cd.mid(1) : cd.mid(home.length()));
        iconName = QStringLiteral("LOCAL");
    } else {
        text = cd;
    }
    if (text.contains(QLatin1Char('/')))
        iconName = QStringLiteral("FOLDER");
    m_pIcon->setPixmap(NMFileTypeIconSet::Instance()->icon(iconName));
    m_pPathShift->setText(text);
    updatePathScroll();
    updateStateLabel(true);
}

void NMFileBrowser::updatePathScroll()
{
    // The vendor scrolls a path at least as wide as the label (290 + 1) after 3 s.
    const QFontMetrics fm(m_pPathShift->font());
    if (fm.horizontalAdvance(m_pPathShift->text()) < m_pPathShift->width() + 1) {
        if (m_timer->isActive())
            m_timer->stop();
        m_pPathShift->setText(m_pPathShift->text());     // back to the start
    } else if (!m_timer->isActive()) {
        m_timer->start(3000);
    }
}

void NMFileBrowser::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    layoutClient();
}

void NMFileBrowser::layoutClient()
{
    if (!fileView || !m_pTip || m_dialog)
        return;
    const int w = client()->width(), h = client()->height();
    const bool scroll = m_pPathShift->width() != w - 30;
    m_pZone->setGeometry(0, 0, w, 20);
    m_pPathShift->setGeometry(30, 0, w - 30, 20);
    fileView->setGeometry(0, 20, w, h - 20);
    m_pTip->move((w - m_pTip->width()) / 2, (h - m_pTip->height()) / 2);
    if (scroll)
        updatePathScroll();
}

void NMFileBrowser::closeEvent(QCloseEvent *e)
{
    reject();
    emit lostFocus();
    QDialog::closeEvent(e);
}

bool NMFileBrowser::eventFilter(QObject *o, QEvent *e)
{
    // The vendor: Escape goes up (or closes at the storage root), Backspace is the delete
    // button.
    if (e->type() == QEvent::KeyPress) {
        auto *ke = static_cast<QKeyEvent *>(e);
        if (ke->key() == Qt::Key_Escape) {
            if (fileView->atStorageRoot())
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
