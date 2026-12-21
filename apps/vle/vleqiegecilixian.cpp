/* vleQieGeCiLiXian. Reconstructed from the vendor VLE (TU
 * 0x48EA70..0x4938E0); see vleqiegecilixian.h and np1501 notes 16 §67.
 * Checked against the disassembly only. */

#include "vleqiegecilixian.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qlabel.h>
#include <qcheckbox.h>
#include <qradiobutton.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include <math.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes. */
extern int fact_two_obj[15600];
extern int just_obj_no;
/* The fields this dialog touches. The struct form (not byte offsets)
 * matters: it stops GCC from hoisting the +264 address. */
struct FtoRec { int w[3]; int show; char p0[216]; double d232; char p1[24];
                double d264; double d272; double d280; char p2[24]; };
#define FTO_SHOW(i) (((FtoRec*)fact_two_obj)[i].show)
#define FTO_D(i, o) (((FtoRec*)fact_two_obj)[i].d##o)

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleQieGeCiLiXian::~vleQieGeCiLiXian()
{
}

void vleQieGeCiLiXian::clieckOk()
{
    bool ok = true;
    double len = m_len->text().toDouble(&ok);
    if (!ok || len <= 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xbd\xf0\xca\xf4\xb8\xcb\xb5\xc4\xb3\xa4\xb6\xc8\xb1\xd8\xd0\xeb\xca\xc7\xb4\xf3\xd3\xda\xc1\xe3\xb5\xc4\xca\xb5\xca\xfd"),
                                           /* 金属杆的长度必须是大于零的实数 */
            QString(), QString(), QString(), 0, -1);
        m_len->setFocus();
        return;
    }
    double v = m_speed->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xcb\xd9\xb6\xc8\xb1\xd8\xd0\xeb\xce\xaa\xca\xb5\xca\xfd"),   /* 速度必须为实数 */
            QString(), QString(), QString(), 0, -1);
        m_speed->setFocus();
        return;
    }
    double r = m_res->text().toDouble(&ok);
    if (!ok || r <= 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xd3\xd0\xd0\xa7\xb5\xe7\xd7\xe8\xb1\xd8\xd0\xeb\xca\xc7\xb4\xf3\xd3\xda\xc1\xe3\xb5\xc4\xca\xb5\xca\xfd"),
                                           /* 有效电阻必须是大于零的实数 */
            QString(), QString(), QString(), 0, -1);
        m_res->setFocus();
        return;
    }
    double b = m_b->text().toDouble(&ok);
    if (!ok || b <= 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb4\xc5\xb8\xd0\xd3\xa6\xc7\xbf\xb6\xc8\xb1\xd8\xd0\xeb\xca\xc7\xb4\xf3\xd3\xda\xc1\xe3\xb5\xc4\xca\xb5\xca\xfd"),
                                           /* 磁感应强度必须是大于零的实数 */
            QString(), QString(), QString(), 0, -1);
        m_b->setFocus();
        return;
    }
    FTO_D(just_obj_no, 232) = r;
    FTO_D(just_obj_no, 264) = b;
    FTO_D(just_obj_no, 272) = v;
    FTO_D(just_obj_no, 280) = len;
    if (m_dir.id(m_dir.selected()) == 0)
        FTO_D(just_obj_no, 264) = fabs(FTO_D(just_obj_no, 264));
    else
        FTO_D(just_obj_no, 264) = -fabs(FTO_D(just_obj_no, 264));
    if (!m_showSpeed->isChecked() && !m_showForce->isChecked())
        FTO_SHOW(just_obj_no) = 0;
    if (m_showSpeed->isChecked() && !m_showForce->isChecked())
        FTO_SHOW(just_obj_no) = 1;
    if (!m_showSpeed->isChecked() && m_showForce->isChecked())
        FTO_SHOW(just_obj_no) = 2;
    if (m_showSpeed->isChecked() && m_showForce->isChecked())
        FTO_SHOW(just_obj_no) = 3;
    accept();
}

/* The painter on the dialog is created and destroyed unused (vendor). */
vleQieGeCiLiXian::vleQieGeCiLiXian(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true)
{
    setClientSize(320, 214);
    moveTo(0, 0);
    setCaption(tr("\xbd\xf0\xca\xf4\xb8\xcb\xc7\xd0\xb8\xee\xb4\xc5\xc1\xa6\xcf\xdf\xc4\xa3\xd0\xcd"));
                                                          /* 金属杆切割磁力线模型 */
    m_fontH = YI_FONT_HEIGHT;
    m_fontW = YI_FONT_WIDTH;

    m_rodLabel = new QLabel(tr("\xbd\xf0\xca\xf4\xb8\xcb\xc9\xe8\xd6\xc3:"), client());   /* 金属杆设置: */
    m_rodLabel->setGeometry(10, 15, m_fontW * 3, m_fontH);
    int y = m_fontH + 23;
    int dy;
    m_lenLabel = new QLabel(tr("\xb3\xa4\xb6\xc8:"), client());            /* 长度: */
    m_lenLabel->setGeometry(10, y, m_fontW * 2, m_fontH);
    m_len = new VLLineEdit(QString::number(FTO_D(just_obj_no, 280)), client());
    m_len->setGeometry(m_lenLabel->x() + m_lenLabel->width(), y, m_fontW * 2, m_fontH + 3);
    m_lenUnit = new QLabel(tr("(\xc3\xd7)"), client());                    /* (米) */
    m_lenUnit->setGeometry(m_len->x() + m_len->width() + 4, y, m_fontW, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    m_speedLabel = new QLabel(tr("\xcb\xd9\xb6\xc8:"), client());          /* 速度: */
    m_speedLabel->setGeometry(10, y, m_fontW * 2, m_fontH);
    m_speed = new VLLineEdit(QString::number(FTO_D(just_obj_no, 272)), client());
    m_speed->setGeometry(m_speedLabel->x() + m_speedLabel->width(), y, m_fontW * 2, m_fontH + 3);
    m_speedUnit = new QLabel(tr("(\xc3\xd7/\xc3\xeb)"), client());         /* (米/秒) */
    m_speedUnit->setGeometry(m_speed->x() + m_speed->width() + 4, y, m_fontW * 2, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    m_resLabel = new QLabel(tr("\xd3\xd0\xd0\xa7\xb5\xe7\xd7\xe8:"), client());   /* 有效电阻: */
    m_resLabel->setGeometry(10, y, m_fontW * 3, m_fontH);
    m_res = new VLLineEdit(QString::number(FTO_D(just_obj_no, 232)), client());
    m_res->setGeometry(m_resLabel->x() + m_resLabel->width(), y, m_fontW * 2, m_fontH + 3);
    m_resUnit = new QLabel(tr("\xc5\xb7\xc4\xb7"), client());              /* 欧姆 */
    m_resUnit->setGeometry(m_res->x() + m_res->width() + 4, y, m_fontW + m_fontW / 2, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    m_showSpeed = new QCheckBox(tr("\xcf\xd4\xca\xbe\xbd\xf0\xca\xf4\xb8\xcb\xb5\xc4\xcb\xd9\xb6\xc8"), client());
                                                          /* 显示金属杆的速度 */
    m_showSpeed->setGeometry(10, y, m_fontW * 6, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    m_showForce = new QCheckBox(tr("\xcf\xd4\xca\xbe\xbd\xf0\xca\xf4\xb8\xcb\xca\xdc\xb5\xbd\xb5\xc4\xb0\xb2\xc5\xe0\xc1\xa6"), client());
                                                          /* 显示金属杆受到的安培力 */
    m_showForce->setGeometry(10, y, m_fontW * 8, m_fontH);
    if (FTO_SHOW(just_obj_no) == 1 || FTO_SHOW(just_obj_no) == 3)
        m_showSpeed->setChecked(true);
    if (FTO_SHOW(just_obj_no) == 2 || FTO_SHOW(just_obj_no) == 3)
        m_showForce->setChecked(true);

    m_fieldLabel = new QLabel(tr("\xb4\xc5\xb3\xa1\xc9\xe8\xd6\xc3:"), client());   /* 磁场设置: */
    m_fieldLabel->setGeometry(180, 15, m_fontW * 3, m_fontH);
    y = m_fontH + 23;
    m_bLabel = new QLabel(tr("\xb4\xc5\xb8\xd0\xd3\xa6\xc7\xbf\xb6\xc8"), client());   /* 磁感应强度 */
    m_bLabel->setGeometry(180, y, m_fontW * 4, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    m_b = new VLLineEdit(QString::number(fabs(FTO_D(just_obj_no, 264))), client());
    m_b->setGeometry(188, y, m_fontW * 3, m_fontH + 3);
    m_bUnit = new QLabel(tr("(\xcc\xd8)"), client());                      /* (特) */
    m_bUnit->setGeometry(m_b->x() + m_b->width() + 4, y, m_fontW, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    m_in = new QRadioButton(tr("\xb4\xb9\xd6\xb1\xcf\xf2\xc4\xda XXXXXX"), client());   /* 垂直向内 XXXXXX */
    m_in->setGeometry(180, y, m_fontW * 5, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    m_out = new QRadioButton(tr("\xb4\xb9\xd6\xb1\xcf\xf2\xcd\xe2 ......"), client());  /* 垂直向外 ...... */
    m_out->setGeometry(180, y, m_fontW * 5, m_fontH);
    m_dir.insert(m_in);
    m_dir.insert(m_out);
    if (FTO_D(just_obj_no, 264) >= 0.0)
        m_dir.setButton(0);
    else
        m_dir.setButton(1);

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

