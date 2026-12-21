/* vleFaDianJi. Reconstructed from the vendor VLE (TU
 * 0x4938E0..0x4962B0); see vlefadianji.h and np1501 notes 16 §62.
 * Checked against the disassembly only. */

#include "vlefadianji.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qlabel.h>
#include <qslider.h>
#include <qcheckbox.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes. +12 is the
 * show flag; +256/+264/+272 are the generator's doubles. */
extern int fact_two_obj[15600];
extern int just_obj_no;
#define FTO(i)      ((char*)fact_two_obj + (i) * 312)
#define FTO_SHOW(i) (*(int*)(FTO(i) + 12))
#define FTO_D(i, o) (*(double*)(FTO(i) + (o)))

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void vleFaDianJi::clieckOk()
{
    FTO_D(just_obj_no, 264) = m_qiangDu;
    FTO_D(just_obj_no, 272) = m_suLv - 11;
    FTO_SHOW(just_obj_no) = m_show->isChecked();
    accept();
}

void vleFaDianJi::newValueQiangDu(int v)
{
    m_qiangDu = v;
}

void vleFaDianJi::newValueSuLv(int v)
{
    m_suLv = v;
}

void vleFaDianJi::newValueJiaoDu(int v)
{
    m_jiaoDu = v;
}

void vleFaDianJi::keyPressEvent(QKeyEvent* e)
{
    switch (e->key()) {
    case Qt::Key_Escape:
        reject();
        break;
    case Qt::Key_Enter:
        clieckOk();
        break;
    default:
        NK2Dialog::keyPressEvent(e);
    }
}

vleFaDianJi::~vleFaDianJi()
{
}

/* The painter on the dialog is created and destroyed unused (vendor). */
vleFaDianJi::vleFaDianJi(FADIANJI_TYPE type, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true)
{
    m_type = type;
    setClientSize(320, 214);
    moveTo(0, 0);
    if (m_type == JIAOLIU_FADIANJI)
        setCaption(tr("\xbd\xbb\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa"));   /* 交流发电机 */
    else
        setCaption(tr("\xd6\xb1\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa"));   /* 直流发电机 */
    m_fontH = YI_FONT_HEIGHT;
    m_fontW = YI_FONT_WIDTH;
    m_qiangDu = (int)FTO_D(just_obj_no, 264);
    m_suLv = (int)(FTO_D(just_obj_no, 272) + 11.0);
    m_jiaoDu = (int)(FTO_D(just_obj_no, 256) * 0.5 * 3.141592653589793 / 36.0);

    m_qiangDuLabel = new QLabel(tr("\xb4\xc5\xb8\xd0\xd3\xa6\xc7\xbf\xb6\xc8:"), client());  /* 磁感应强度: */
    m_qiangDuLabel->setGeometry(10, 25, m_fontW * 4, m_fontH);
    m_qiangDuSlider = new Qt2Slider(0, 10, 1, m_qiangDu, Qt::Horizontal, client());
    m_qiangDuSlider->setGeometry(140, 25, m_fontW * 7, m_fontH + m_fontH / 2);
    m_qiangDuSlider->setTickmarks(Qt2Slider::Below);
    connect(m_qiangDuSlider, SIGNAL(valueChanged(int)), this, SLOT(newValueQiangDu(int)));
    int y = m_qiangDuSlider->height() + 25;
    m_smallLabel = new QLabel(tr("\xd0\xa1"), client());                   /* 小 */
    m_smallLabel->setGeometry(140, y, m_fontW, m_fontH);
    m_bigLabel = new QLabel(tr("\xb4\xf3"), client());                     /* 大 */
    m_bigLabel->setGeometry(m_qiangDuSlider->width() + 140 - m_fontW, y, m_fontW, m_fontH);
    int dy = m_fontH + 12;
    y += dy;

    m_suLvLabel = new QLabel(tr("\xcf\xdf\xc8\xa6\xb5\xc4\xd7\xaa\xb6\xaf\xba\xcd\xcb\xd9\xc2\xca:"), client());
                                                          /* 线圈的转动和速率: */
    m_suLvLabel->setGeometry(10, y, m_fontW * 5, m_fontH);
    m_suLvSlider = new Qt2Slider(0, 21, 1, m_suLv, Qt::Horizontal, client());
    m_suLvSlider->setGeometry(140, y, m_fontW * 7, m_fontH + m_fontH / 2);
    m_suLvSlider->setTickmarks(Qt2Slider::Below);
    connect(m_suLvSlider, SIGNAL(valueChanged(int)), this, SLOT(newValueSuLv(int)));
    y += m_suLvSlider->height();
    m_revLabel = new QLabel(tr("\xbf\xec(\xb7\xb4)"), client());           /* 快(反) */
    m_revLabel->setGeometry(140, y, m_fontW * 2, m_fontH);
    m_zeroLabel = new QLabel(tr("0"), client());
    m_zeroLabel->setGeometry(m_suLvSlider->width() / 2 + 140 - m_fontW / 2, y, m_fontW, m_fontH);
    m_fwdLabel = new QLabel(tr("(\xd5\xfd)\xbf\xec"), client());           /* (正)快 */
    m_fwdLabel->setGeometry(m_suLvSlider->width() + 140 - m_fontW * 2, y, m_fontW * 2, m_fontH);

    y += (m_fontH + 12) * 2;
    m_show = new QCheckBox(tr("\xcf\xd4\xca\xbe\xb5\xe7\xb6\xaf\xca\xc6\xb7\xbd\xcf\xf2"), client());
                                                          /* 显示电动势方向 */
    m_show->setGeometry(10, y, m_fontW * 5, m_fontH);
    m_show->setChecked(FTO_SHOW(just_obj_no));
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());              /* 确定 */
    m_ok->setGeometry(clientWidth() / 8, clientHeight() - 26, m_fontW * 2, m_fontH + 6);
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());          /* 取消 */
    m_cancel->setGeometry(clientWidth() - clientWidth() / 3, m_ok->y(), m_fontW * 2, m_fontH + 6);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject()));
}

