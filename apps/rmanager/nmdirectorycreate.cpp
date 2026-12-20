/*
 * NMDirectoryCreate -- see nmdirectorycreate.h. Fixed geometry (the vendor's): line edit
 * (18,32,218,24), OK button (240,30,60,28), prompt "Input:" painted at (18,26).
 */
#include "nmfilesearch.h"
#include "nmmessagebox.h"

#include "rmcommon.h"

using Rm::askYesNo;
using Rm::warnOk;

#include "nmdirectorycreate.h"

#include "noahpaths.h"
#include "qt2lineedit.h"
#include "noahtheme.h"

#include <QFile>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>

NMDirectoryCreate::NMDirectoryCreate(QWidget *parent)
    : NMQDialog(parent, false)
{
    setObjectName(QStringLiteral("DirectoryCreate"));
    // WStyle_ContextHelp and qt_vendor_reserved (Close = "back to the previous window").
    setContextHelp(true);
    setCloseIsBack(true);
    setWindowTitle(tr("NewFolder"));
    setClientSize(320, 168);

    m_pLineEdit = new QLineEdit(client());
    m_pLineEdit->setMaxLength(30);
    m_pLineEdit->setFrame(false);
    Noah::setQt2TextPlacement(m_pLineEdit);   // Qt 2 QLineEdit text position
    m_pLineEdit->setGeometry(18, 32, 218, 24);
    connect(m_pLineEdit, &QLineEdit::returnPressed, this, &NMDirectoryCreate::procOK);

    m_pOkButton = new QPushButton(tr("OK"), client());
    m_pOkButton->setGeometry(240, 30, 60, 28);
    connect(m_pOkButton, &QPushButton::clicked, this, &NMDirectoryCreate::procOK);

    setBackgroundPixmap(QPixmap(Noah::picPath(QStringLiteral("np1000/systemsettings/create_bg.png"))));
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

void NMDirectoryCreate::paintClient(QPainter &p)
{
    // The vendor paintEvent: drawText(18, 26, tr("Input:")) on the dialog (= client area).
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
