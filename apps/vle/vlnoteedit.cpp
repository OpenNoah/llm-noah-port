/* vlnoteedit.cpp -- VLNoteEdit (vendor TU 0x469040..0x46BBA0), an
 * unused second note editor. See vlnoteedit.h.
 *
 * Verification: checked against the disassembly only; never run. */

#include "vlnoteedit.h"
#include "vlcolorlabel.h"
#include "nk2messagebox.h"
#include <qgroupbox.h>
#include <qmultilineedit.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpe/qpeapplication.h>

void VLNoteEdit::initUI()
{
    setCaption(tr("\xd7\xa2\xca\xcd\xb1\xe0\xbc\xad"));               /* 注释编辑 */
    setFixedSize(260, 160);
    m_group = new QGroupBox(this, 0);
    m_group->setGeometry(10, 2, 240, 95);
    m_edit = new QMultiLineEdit(m_group, 0);
    m_edit->setGeometry(2, 2, m_group->width() - 4, m_group->height() - 4);
    m_edit->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_edit->setFrameStyle(QFrame::NoFrame);
    m_edit->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_edit->setDefInputMethods(0x1d, 0x10);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    int y = m_group->y() + m_group->height() + 6;
    QLabel* l = new QLabel(tr("\xd7\xd6\xcc\xe5\xd1\xd5\xc9\xab"), this, 0, 0);   /* 字体颜色 */
    l->setGeometry(10, y, 60, 22);
    m_colorLabel = new vlColorLabel(QColor(m_color), this, 0);
    m_colorLabel->setGeometry(l->x() + l->width(), l->y(), 50, 20);
    int by = height() - 30;
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this, 0);             /* 确定 */
    m_ok->setGeometry(80, by, 50, 24);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this, 0);         /* 取消 */
    m_cancel->setGeometry(160, m_ok->y(), 50, 24);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    setFocusProxy(m_edit);
    for (uint i = 0; i < m_lines.count(); i++)
        m_edit->insertLine(m_lines[i]);
}

VLNoteEdit::VLNoteEdit(const QStringList& lines, const QColor& color,
                       QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_lines = lines;
    m_color = color;
    initUI();
}

VLNoteEdit::~VLNoteEdit()
{
}

VLNoteEdit::VLNoteEdit(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_lines.clear();
    m_color = Qt::black;
    initUI();
}

void VLNoteEdit::saveData()
{
    int n = m_edit->numLines();
    if (n == 0) {
        NK2MessageBox::warning(0, QString(""),
            tr("\xc7\xeb\xcc\xee\xc8\xeb\xd7\xa2\xca\xcd\xa1\xa3"),   /* 请填入注释。 */
            QString(), QString(), QString(), 0, -1);
        m_edit->setFocus();
        return;
    }
    int i;
    for (i = 0; i < n; i++)
        if (!m_edit->textLine(i).isEmpty())
            break;
    if (i == n) {
        NK2MessageBox::warning(0, QString(""),
            tr("\xc7\xeb\xcc\xee\xc8\xeb\xd7\xa2\xca\xcd\xa1\xa3"),   /* 请填入注释。 */
            QString(), QString(), QString(), 0, -1);
        m_edit->setFocus();
        return;
    }
    m_color = m_colorLabel->getColor();
    m_lines.clear();
    for (i = 0; i < n; i++)
        m_lines.append(m_edit->textLine(i));
    accept();
}

