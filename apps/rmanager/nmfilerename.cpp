/*
 * NMFileRename -- see nmfilerename.h. Fixed geometry (the vendor's): line edit
 * (18,32,218,24), OK button (240,30,60,28), prompt "Input:" painted at (18,26).
 */
#include "nmfilerename.h"

#include "noahpaths.h"

#include <QLineEdit>
#include <QPixmap>
#include <QPainter>
#include <QPushButton>

NMFileRename::NMFileRename(QWidget *parent)
    : NMQDialog(parent, false)
{
    setObjectName(QStringLiteral("FileRename"));
    setWindowTitle(tr("Rename"));
    setClientSize(320, 168);

    m_pLineEdit = new QLineEdit(client());
    m_pLineEdit->setMaxLength(30);
    m_pLineEdit->setFrame(false);
    // The vendor's line edit has no frame; on the host it needs a border to be visible
    // against the background picture.
    m_pLineEdit->setStyleSheet(
        "QLineEdit { background: white; border: 1px solid #7f9db9; }");
    m_pLineEdit->setGeometry(18, 32, 218, 24);
    connect(m_pLineEdit, &QLineEdit::returnPressed, this, &QDialog::accept);
    connect(m_pLineEdit, &QLineEdit::returnPressed, this, &NMFileRename::lostFocus);

    m_pOkButton = new QPushButton(tr("OK"), client());
    m_pOkButton->setGeometry(240, 30, 60, 28);
    connect(m_pOkButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_pOkButton, &QPushButton::clicked, this, &NMFileRename::lostFocus);

    setBackgroundPixmap(QPixmap(Noah::picPath(QStringLiteral("np1000/systemsettings/rename_bg.png"))));
}

NMFileRename::~NMFileRename() = default;

void NMFileRename::setText(const QString &text)
{
    m_pLineEdit->setText(text);
}

void NMFileRename::selectAll()
{
    m_pLineEdit->selectAll();
}

QString NMFileRename::text() const
{
    return m_pLineEdit->text();
}

void NMFileRename::closeEvent(QCloseEvent *e)
{
    reject();
    emit lostFocus();
    QDialog::closeEvent(e);
}

void NMFileRename::paintEvent(QPaintEvent *e)
{
    NMQDialog::paintEvent(e);
    QPainter p(this);
    // The prompt is painted in the client area's coordinates (the vendor painted at
    // (18,26) of the dialog; the client area starts below the title bar).
    p.translate(client()->pos());
    p.setClipRect(client()->rect());
    p.drawText(18, 26, tr("Input:"));
}
