/* vleInputPassword. Reconstructed from the vendor VLE (TU
 * 0x49C190..0x49D980); see vleinputpassword.h and np1501 notes 16 §60.
 * Checked against the disassembly only. */

#include "vleinputpassword.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include <stdlib.h>        /* getenv */
#include "str32.h"
#include "vltr.h"

/* vlecanvasview.cpp: 100 black boxes of 7 words. Word 0 is the in-use
 * flag and word 6 the password QString. */
extern int heihezi[700];
extern int just_obj_no;
void deal_heihezi_data();
#define HHZ_FLAG(i) (heihezi[(i) * 7])
#define HHZ_PWD(i)  (*(Str32*)(void*)&heihezi[(i) * 7 + 6])

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleInputPassword::~vleInputPassword()
{
}

void vleInputPassword::clieckOk()
{
    if (HHZ_PWD(just_obj_no) == m_pwd->text()) {
        HHZ_FLAG(just_obj_no) = 0;
        deal_heihezi_data();
        accept();
    } else {
        NK2MessageBox::warning(this, QString(""),
                               tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xc3\xdc\xc2\xeb\xb2\xbb\xd5\xfd\xc8\xb7"),
                                                          /* 您输入的密码不正确 */
                               QString(), QString(), QString(), 0, -1);
        m_pwd->setFocus();
        m_pwd->setText(QString(""));
    }
}

/* The painter on the dialog is created and destroyed unused (vendor). */
vleInputPassword::vleInputPassword(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true)
{
    setGeometry(53, 52, 212, 71);
    setCaption(tr("\xca\xe4\xc8\xeb\xbf\xaa\xba\xd0\xc3\xdc\xc2\xeb"));   /* 输入开盒密码 */
    m_fontH = YI_FONT_HEIGHT;
    m_fontW = YI_FONT_WIDTH;
    m_label = new QLabel(tr("\xc7\xeb\xca\xe4\xc8\xeb\xbf\xaa\xba\xd0\xc3\xdc\xc2\xeb:"), client());
                                                          /* 请输入开盒密码: */
    m_label->setGeometry(10, 15, m_fontW * 5, m_fontH);
    m_pwd = new QLineEdit(client());
    m_pwd->setGeometry(m_label->x() + m_label->width(), 15, m_fontW * 4, m_fontH + 4);
    m_pwd->setFocus();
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

