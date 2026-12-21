/* vleNoteEdit. Reconstructed from the vendor VLE (TU
 * 0x49D980..0x4A05E0); see vlenoteedit.h and np1501 notes 16 §66.
 * Checked against the disassembly only. */

#include "vlenoteedit.h"
#include "vlcolorlabel.h"
#include "vlallbl.h"       /* myallbl */
#include "nk2messagebox.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT */
#include <QTimer>
#include <qgroupbox.h>
#include <qmultilineedit.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qstringlist.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

/* vlecanvasview.cpp: 100 notes of 14 words. Word 0 is the in-use flag,
 * 3/4 the width/height, 6 the colour, 7 the line height and 12 the
 * QStringList of lines. */
extern int zhu_shi_s[1400];
extern int just_obj_no;
#define ZS(i)       (zhu_shi_s + (i) * 14)
#define ZS_LINES(i) (*(QStringList*)(void*)(ZS(i) + 12))

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleNoteEdit::~vleNoteEdit()
{
}

void vleNoteEdit::createData()
{
    for (uint i = 0; i < ZS_LINES(just_obj_no).count(); i++)
        m_edit->insertLine(ZS_LINES(just_obj_no)[i]);
}

/* Vendor quirk: the stored width (word 3) is that of the last line, not
 * the widest one. */
void vleNoteEdit::saveData()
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
    QPainter p(this);
    ZS_LINES(just_obj_no).clear();
    int w;
    for (i = 0; i < n; i++) {
        w = p.fontMetrics().horizontalAdvance(m_edit->textLine(i));
        ZS_LINES(just_obj_no).append(m_edit->textLine(i));
    }
    int* rec = ZS(just_obj_no);
    rec[7] = YI_FONT_HEIGHT;
    rec[3] = w;
    rec[4] = (int)(YI_FONT_HEIGHT * 1.1 * n);
    rec[0] = 1;
    rec[6] = m_color->getColor().red() * 65536
             + m_color->getColor().green() * 256
             + m_color->getColor().blue();
    accept();
}

void vleNoteEdit::procVariantSelected(int i)
{
    if (i > 0) {
        QString s = "{" + myallbl.b[i - 1].name + "}";
        m_edit->insert(s);
        m_combo->setCurrentIndex(0);
    }
}

vleNoteEdit::vleNoteEdit(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true)
{
    setCaption(tr("\xd7\xa2\xca\xcd\xb1\xe0\xbc\xad"));                /* 注释编辑 */
    setClientSize(320, 214);
    moveTo(0, 0);
    m_group = new QGroupBox(client());
    m_group->setGeometry(10, 5, 300, 88);
    m_edit = new QMultiLineEdit(m_group);
    m_edit->setGeometry(2, 2, m_group->width() - 4, m_group->height() - 4);
    m_edit->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_edit->setFrameStyle(QFrame::NoFrame);
    m_edit->setWrapPolicy(QMultiLineEdit::Anywhere);
    int y = m_group->y() + m_group->height() + 15;
    QLabel* l = new QLabel(tr("\xd7\xd6\xcc\xe5\xd1\xd5\xc9\xab"), client());   /* 字体颜色 */
    l->setGeometry(10, y, 60, 22);
    m_color = new vlColorLabel(QColor((QRgb)zhu_shi_s[just_obj_no * 14 + 6]), client());
    m_color->setGeometry(l->x() + l->width(), l->y(), 50, 20);
    m_combo = new QComboBox(client());
    m_combo->setGeometry(l->x() + l->width() + 60, y, 180, 22);
    m_combo->clear();
    m_combo->addItem(tr("\xd1\xa1\xd4\xf1\xb1\xe4\xc1\xbf\xb2\xe5\xc8\xeb\xb5\xb1\xc7\xb0\xce\xbb\xd6\xc3"));
                                                          /* 选择变量插入当前位置 */
    for (int i = 0; i < myallbl.num; i++)
        m_combo->addItem(myallbl.b[i].name);
    connect(m_combo, SIGNAL(activated(int)), this, SLOT(procVariantSelected(int)));
    m_combo->setCurrentIndex(0);
    int by = clientHeight() - 30;
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());              /* 确定 */
    m_ok->setGeometry(80, by, 50, 24);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());          /* 取消 */
    m_cancel->setGeometry(160, m_ok->y(), 50, 24);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    m_edit->setFocus();
    QTimer::singleShot(0, m_edit, SLOT(setFocus()));   // (Qt 6 only grants focus once the dialog is shown)
    createData();
}

