/* vleHeiHeZi. Reconstructed from the vendor VLE (TU
 * 0x49A7C0..0x49C190); see vleheihezi.h and np1501 notes 16 §60.
 * Checked against the disassembly only. */

#include "vleheihezi.h"
#include "vlcolorlabel.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include <stdlib.h>        /* getenv */
#include "str32.h"
#include "vltr.h"

/* vlecanvasview.cpp: 100 black boxes of 7 words, viewed as rows. Word
 * 0 is the in-use flag, 1..4 the rectangle, 5 the colour and 6 the
 * password QString. */
extern int heihezi[700];
extern int just_obj_no;
/* The two forms reproduce the vendor's addressing: the colour store is
 * row-based (j*28 + 20 computed late), the password word-based. */
#define HHZ(i)     (((int (*)[7])heihezi)[i])
#define HHZ_PWD(i) (*(Str32*)(void*)&heihezi[(i) * 7 + 6])

/* The TU's static initialiser: the nk2public picture directory at
 * 0x647C00, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleHeiHeZi::~vleHeiHeZi()
{
}

/* The painter on the dialog is created and destroyed unused (vendor). */
vleHeiHeZi::vleHeiHeZi(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true)
{
    setGeometry(80, 52, 160, 142);
    setCaption(tr("\xba\xda\xba\xd0\xd7\xd3\xc9\xe8\xd6\xc3"));   /* 黑盒子设置 */
    m_fontH = YI_FONT_HEIGHT;
    m_fontW = YI_FONT_WIDTH;
    m_colorLabel = new QLabel(tr("\xd1\xd5\xc9\xab:"), client());      /* 颜色: */
    m_colorLabel->setGeometry(10, 15, m_fontW * 3, m_fontH);
    m_color = new vlColorLabel(QColor((QRgb)HHZ(just_obj_no)[5]), client());
    m_color->setGeometry(m_colorLabel->x() + m_colorLabel->width(), 15,
                         m_fontW * 3, m_fontH + 4);
    int y = m_fontH + 30;
    m_pwdLabel = new QLabel(tr("\xbf\xaa\xba\xd0\xc3\xdc\xc2\xeb:"), client());   /* 开盒密码: */
    m_pwdLabel->setGeometry(10, y, m_fontW * 3, m_fontH);
    m_pwd = new QLineEdit(client());
    m_pwd->setGeometry(m_pwdLabel->x() + m_pwdLabel->width(), y,
                       m_fontW * 3, m_fontH + 4);
    m_pwd->setFocus();
    m_pwd->setMaxLength(16);
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());          /* 确定 */
    m_ok->setGeometry(clientWidth() / 8, clientHeight() - 26, m_fontW * 2, m_fontH + 6);
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());      /* 取消 */
    m_cancel->setGeometry(clientWidth() - clientWidth() / 3, m_ok->y(), m_fontW * 2, m_fontH + 6);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject()));
    QAccel* a = new QAccel(this);
    a->connectItem(a->insertItem(Qt::Key_Enter), this, SLOT(clieckOk()));
    a->connectItem(a->insertItem(Qt::Key_Escape), this, SLOT(reject()));
}

void vleHeiHeZi::clieckOk()
{
    HHZ_PWD(just_obj_no) = m_pwd->text();
    int j = just_obj_no;
    int c = m_color->getColor().red() * 65536
            + m_color->getColor().green() * 256
            + m_color->getColor().blue();
    HHZ(j)[5] = c;
    accept();
}

