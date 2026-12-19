/*
 * NMDirectoryCreate -- see nmdirectorycreate.h. Fixed geometry (the vendor's): line edit
 * (18,32,218,24), OK button (240,30,60,28), prompt "Input:" painted at (18,26).
 */
#include "nmfilesearch.h"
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

#include "nmdirectorycreate.h"

#include "noahpaths.h"
#include "noahtheme.h"

#include <QFile>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>

NMDirectoryCreate::NMDirectoryCreate(QWidget *parent)
    : NMQDialog(parent, false)
{
    setObjectName(QStringLiteral("DirectoryCreate"));
    setWindowTitle(tr("NewFolder"));
    setClientSize(320, 168);

    m_pLineEdit = new QLineEdit(client());
    m_pLineEdit->setMaxLength(30);
    m_pLineEdit->setFrame(false);
    m_pLineEdit->setGeometry(18, 32, 218, 24);
    connect(m_pLineEdit, &QLineEdit::returnPressed, this, &NMDirectoryCreate::procOK);

    m_pOkButton = new QPushButton(tr("OK"), client());
    m_pOkButton->setGeometry(240, 30, 60, 28);
    connect(m_pOkButton, &QPushButton::clicked, this, &NMDirectoryCreate::procOK);

    setBackgroundPixmap(QPixmap(Noah::picPath(QStringLiteral("np1000/systemsettings/create_bg.png"))));
    // The vendor's line edit has no frame; on the host it needs a border to be visible
    // against the background picture.
    m_pLineEdit->setStyleSheet(
        "QLineEdit { background: white; border: 1px solid #7f9db9; }");
}

NMDirectoryCreate::~NMDirectoryCreate() = default;

void NMDirectoryCreate::setText(const QString &text)
{
    m_pLineEdit->setText(text);
}

QString NMDirectoryCreate::text() const
{
    return m_pLineEdit->text();
}

void NMDirectoryCreate::closeEvent(QCloseEvent *e)
{
    reject();
    emit lostFocus();
    QDialog::closeEvent(e);
}

void NMDirectoryCreate::paintEvent(QPaintEvent *e)
{
    NMQDialog::paintEvent(e);
    QPainter p(this);
    // The prompt is painted in the client area's coordinates (the vendor painted at
    // (18,26) of the dialog; the client area starts below the title bar).
    p.translate(client()->pos());
    p.setClipRect(client()->rect());
    p.drawText(18, 26, tr("Input:"));
}

void NMDirectoryCreate::procOK()
{
    if (text().isEmpty()) {
        warnOk(this, QString::fromUtf8("\xe4\xbf\xa1\xe6\x81\xaf\xe6\x8f\x90\xe7\xa4\xba"),   // 信息提示
               QString::fromUtf8("\xe8\xaf\xb7\xe8\xbe\x93\xe5\x85\xa5\xe6\x96\x87\xe4\xbb\xb6"
                                 "\xe5\xa4\xb9\xe5\x90\x8d\xe7\xa7\xb0!"));                      // 请输入文件夹名称!
        return;
    }

    if (QFile::exists(m_currentDir + QStringLiteral("/") + text())) {
        warnOk(this, QString::fromUtf8("\xe4\xbf\xa1\xe6\x81\xaf\xe6\x8f\x90\xe7\xa4\xba"),
               QString::fromUtf8("\xe6\x96\x87\xe4\xbb\xb6(\xe5\xa4\xb9)\xe5\x90\x8d\xe5\xb7\xb2"
                                 "\xe5\xad\x98\xe5\x9c\xa8\xef\xbc\x8c\xe8\xaf\xb7\xe9\x87\x8d"
                                 "\xe6\x96\xb0\xe8\xbe\x93\xe5\x85\xa5!"));                      // 文件(夹)名已存在，请重新输入!
    } else {
        accept();
        emit lostFocus();
    }
}
