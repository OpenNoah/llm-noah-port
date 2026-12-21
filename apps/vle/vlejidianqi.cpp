/* vleJiDianQi. Reconstructed from the vendor VLE (TU
 * 0x497FC0..0x49A7C0); see vlejidianqi.h and np1501 notes 16 §63.
 * Checked against the disassembly only. */

#include "vlejidianqi.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qlabel.h>
#include <qcheckbox.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

/* vlecanvasview.cpp: the relay records, 136 bytes each. +16 is the show
 * flag, +24 the coil resistance, +32 the pull-in current. */
extern int fact_dcjdq[1700];
extern int just_obj_no;
#define JDQ(i)       ((char*)fact_dcjdq + (i) * 136)
#define JDQ_SHOW(i)  (*(int*)(JDQ(i) + 16))
#define JDQ_RES(i)   (*(double*)(JDQ(i) + 24))
#define JDQ_CUR(i)   (*(double*)(JDQ(i) + 32))

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleJiDianQi::~vleJiDianQi()
{
}

void vleJiDianQi::clieckOk()
{
    bool ok = true;
    double res = m_res->text().toDouble(&ok);
    if (!ok || res <= 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb5\xe7\xb4\xc5\xcf\xdf\xc8\xa6\xb5\xc4\xb5\xe7\xd7\xe8\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"),
                                           /* 电磁线圈的电阻必须是正实数 */
            QString(), QString(), QString(), 0, -1);
        m_res->setFocus();
    } else {
        double cur = m_cur->text().toDouble(&ok);
        if (!ok || cur <= 0.0) {
            NK2MessageBox::warning(this, QString(""),
                tr("\xce\xfc\xba\xcf\xb5\xe7\xc1\xf7\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"),
                                               /* 吸合电流必须是正实数 */
                QString(), QString(), QString(), 0, -1);
            m_cur->setFocus();
        } else {
            JDQ_RES(just_obj_no) = res;
            JDQ_CUR(just_obj_no) = cur;
            JDQ_SHOW(just_obj_no) = m_show->isChecked();
            accept();
        }
    }
}

/* The painter on the dialog is created and destroyed unused (vendor). */
vleJiDianQi::vleJiDianQi(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true)
{
    setGeometry(80, 52, 160, 142);
    setCaption(tr("\xb5\xe7\xb4\xc5\xbc\xcc\xb5\xe7\xc6\xf7"));        /* 电磁继电器 */
    m_fontH = YI_FONT_HEIGHT;
    m_fontW = YI_FONT_WIDTH;
    m_resLabel = new QLabel(tr("\xcf\xdf\xc8\xa6\xb5\xe7\xd7\xe8:"), client());   /* 线圈电阻: */
    m_resLabel->setGeometry(10, 15, m_fontW * 3, m_fontH);
    m_res = new VLLineEdit(QString::number(JDQ_RES(just_obj_no)), client());
    m_res->setGeometry(m_resLabel->x() + m_resLabel->width() + 4, 15,
                       m_fontW * 2, m_fontH + 4);
    m_ohmLabel = new QLabel(tr("(\xc5\xb7\xc4\xb7)"), client());           /* (欧姆) */
    m_ohmLabel->setGeometry(m_res->x() + m_res->width() + 4, 15, m_fontW * 2, m_fontH);
    int y = m_fontH + 30;
    m_curLabel = new QLabel(tr("\xce\xfc\xba\xcf\xb5\xe7\xc1\xf7:"), client());   /* 吸合电流: */
    m_curLabel->setGeometry(10, y, m_fontW * 3, m_fontH);
    m_cur = new VLLineEdit(QString::number(JDQ_CUR(just_obj_no)), client());
    m_cur->setGeometry(m_curLabel->x() + m_curLabel->width() + 4, y,
                       m_fontW * 2, m_fontH + 4);
    m_ampLabel = new QLabel(tr("(\xb0\xb2\xc5\xe0)"), client());           /* (安培) */
    m_ampLabel->setGeometry(m_cur->x() + m_cur->width() + 4, y, m_fontW * 2, m_fontH);
    int dy = m_fontH + 15;
    y += dy;
    m_show = new QCheckBox(tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd"), client());  /* 显示参数 */
    m_show->setGeometry(20, y, m_fontW * 4, m_fontH);
    m_show->setChecked(JDQ_SHOW(just_obj_no));
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());              /* 确定 */
    m_ok->setGeometry(clientWidth() / 8, clientHeight() - 26, m_fontW * 2, m_fontH + 6);
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());          /* 取消 */
    m_cancel->setGeometry(clientWidth() - clientWidth() / 3, m_ok->y(), m_fontW * 2, m_fontH + 6);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject()));
    QAccel* a = new QAccel(this);
    a->connectItem(a->insertItem(Qt::Key_Enter), this, SLOT(clieckOk()));
    a->connectItem(a->insertItem(Qt::Key_Escape), this, SLOT(reject()));
}

