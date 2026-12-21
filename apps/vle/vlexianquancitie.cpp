/* vleXianQuanCiTie. Reconstructed from the vendor VLE (TU
 * 0x488E00..0x48EA70); see vlexianquancitie.h and np1501 notes 16 §68.
 * Checked against the disassembly only. */

#include "vlexianquancitie.h"
#include "vllineedit.h"
#include "vletablabel.h"
QPixmap vleLoadPixmap(const QString&);   /* vlfree.cpp */
#include "nk2messagebox.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qgroupbox.h>
#include <qlabel.h>
#include <qslider.h>
#include <qradiobutton.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qaccel.h>
#include <math.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

extern QString PICS_PATH;  /* vlfile.cpp */

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes. */
extern int fact_two_obj[15600];
extern int just_obj_no;
/* The fields this dialog touches (see vleqiegecilixian.cpp). */
struct FtoRec { int w[3]; int show; char p0[216]; double d232; char p1[24];
                double d264; double d272; double d280; char p2[24]; };
#define FTO_D(i, o) (((FtoRec*)fact_two_obj)[i].d##o)

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleXianQuanCiTie::~vleXianQuanCiTie()
{
}

void vleXianQuanCiTie::newValueXianQuan(int v)
{
    m_xq = v;
}

void vleXianQuanCiTie::newValueCiTie(int v)
{
    m_ct = v;
}

void vleXianQuanCiTie::choiceRadioCT(int id)
{
    m_ctGroup.setButton(id);
}

void vleXianQuanCiTie::choiceRadioXQ(int id)
{
    m_xqGroup.setButton(id);
}

/* A NaN resistance passes the check (vendor: `d <= 0.0`). */
void vleXianQuanCiTie::clieckOk()
{
    bool ok = false;
    double r = m_res->text().toDouble(&ok);
    if (!ok || r <= 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xcf\xdf\xc8\xa6\xb5\xc4\xb5\xe7\xd7\xe8\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"),
                                           /* 线圈的电阻必须是正实数 */
            QString(), QString(), QString(), 0, -1);
        m_res->setFocus();
        return;
    }
    FTO_D(just_obj_no, 232) = r;
    if (m_xqGroup.id(m_xqGroup.selected()) == 0)
        FTO_D(just_obj_no, 264) = m_xq + 1;
    else
        FTO_D(just_obj_no, 264) = -(m_xq + 1);
    if (m_ctGroup.id(m_ctGroup.selected()) == 0)
        FTO_D(just_obj_no, 272) = m_ct + 1;
    else
        FTO_D(just_obj_no, 272) = -(m_ct + 1);
    accept();
}

/* The painter on the dialog is created and destroyed unused (vendor). */
vleXianQuanCiTie::vleXianQuanCiTie(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true)
{
    static const char* names[4] = { "xianquan0", "xianquan1", "citie0", "citie1" };
    QPixmap pm[4];
    setClientSize(320, 214);
    moveTo(0, 0);
    setCaption(tr("\xcf\xdf\xc8\xa6\xd3\xeb\xb4\xc5\xcc\xfa"));          /* 线圈与磁铁 */
    QString dir = PICS_PATH + "obj/";
    QString ext(".bmp");
    for (int i = 0; i < 4; i++)
        pm[i] = vleLoadPixmap(dir + names[i] + ext);
    m_fontH = YI_FONT_HEIGHT;
    m_fontW = YI_FONT_WIDTH;
    m_xq = (int)fabs(FTO_D(just_obj_no, 264)) - 1;

    /* 选择线圈 */
    m_xqBox = new QGroupBox(tr("\xd1\xa1\xd4\xf1\xcf\xdf\xc8\xa6"), client());
    m_xqBox->setGeometry(0, 0, clientWidth() / 7 * 4, clientHeight() - 30);
    m_resLabel = new QLabel(tr("\xcf\xdf\xc8\xa6\xb5\xe7\xd7\xe8:"), client());   /* 线圈电阻: */
    m_resLabel->setGeometry(10, 15, m_fontW * 3, m_fontH);
    m_res = new VLLineEdit(FTO_D(just_obj_no, 232), client());
    m_res->setGeometry(m_resLabel->x() + m_resLabel->width() + 4, 15, 60, m_fontH + 2);
    m_resUnit = new QLabel(tr("\xc5\xb7\xc4\xb7"), client());              /* 欧姆 */
    m_resUnit->setGeometry(m_res->x() + m_res->width() + 4, 15, m_fontW + m_fontW / 2, m_fontH);
    int y = m_fontH + 20;
    int dy;
    m_turnsLabel = new QLabel(tr("\xcf\xdf\xc8\xa6\xd4\xd1\xca\xfd:"), client());  /* 线圈匝数: */
    m_turnsLabel->setGeometry(10, y, m_fontW * 3, m_fontH);
    m_turns = new Qt2Slider(0, 11, 1, m_xq, Qt::Horizontal, client());
    m_turns->setGeometry(m_turnsLabel->x() + m_turnsLabel->width() + 4, y, m_fontW * 4, m_fontH + m_fontH / 2);
    m_turns->setTickmarks(Qt2Slider::Below);
    connect(m_turns, SIGNAL(valueChanged(int)), this, SLOT(newValueXianQuan(int)));
    dy = m_turns->height() + 5;
    y += dy;
    m_turnsLow = new QLabel(tr("\xc9\xd9"), client());                     /* 少 */
    m_turnsLow->setGeometry(m_turns->x(), y, m_fontW, m_fontH);
    m_turnsHigh = new QLabel(tr("\xb6\xe0"), client());                    /* 多 */
    m_turnsHigh->setGeometry(m_turns->x() + m_turns->width() - m_fontW, y, m_fontW, m_fontH);
    dy = m_fontH + 5;
    y += dy;
    m_xq0 = new QRadioButton(tr("\xc8\xc6\xcf\xdf\xb7\xa8\xd2\xbb"), client());   /* 绕线法一 */
    m_xq0->setGeometry(10, y, m_fontW * 3, m_fontH);
    m_xq1 = new QRadioButton(tr("\xc8\xc6\xcf\xdf\xb7\xa8\xb6\xfe"), client());   /* 绕线法二 */
    m_xq1->setGeometry(m_xq0->x() + m_xq0->width() + 4, y, m_fontW * 3, m_fontH);
    m_xqGroup.insert(m_xq0);
    m_xqGroup.insert(m_xq1);
    if (FTO_D(just_obj_no, 264) >= 0.0)
        m_xqGroup.setButton(0);
    else
        m_xqGroup.setButton(1);
    dy = m_fontH + 5;
    y += dy;
    m_xqPic0 = new vleTabLabel(pm[0].width(), pm[0].height(), 0, client());
    m_xqPic0->setPixmap(pm[0]);
    m_xqPic0->move(m_xq0->x(), y);
    m_xqPic1 = new vleTabLabel(pm[1].width(), pm[1].height(), 1, client());
    m_xqPic1->setPixmap(pm[1]);
    m_xqPic1->move(m_xq1->x(), y);
    connect(m_xqPic0, SIGNAL(labelPlace (int)), this, SLOT(choiceRadioXQ(int)));
    connect(m_xqPic1, SIGNAL(labelPlace (int)), this, SLOT(choiceRadioXQ(int)));

    /* 选择磁铁 */
    m_ct = (int)fabs(FTO_D(just_obj_no, 272)) - 1;
    m_ctBox = new QGroupBox(tr("\xd1\xa1\xd4\xf1\xb4\xc5\xcc\xfa"), client());
    m_ctBox->setGeometry(m_xqBox->x() + m_xqBox->width() + 2, 0,
                         clientWidth() - m_xqBox->width() - 4, clientHeight() - 30);
    int x = m_ctBox->x() + 5;
    m_strLabel = new QLabel(tr("\xb4\xc5\xd0\xd4\xc7\xbf\xc8\xf5:"), client());   /* 磁性强弱: */
    m_strLabel->setGeometry(x, 15, m_fontW * 3, m_fontH);
    m_strength = new Qt2Slider(0, 11, 1, m_ct, Qt::Horizontal, client());
    m_strength->setGeometry(m_strLabel->x() + m_strLabel->width(), 15, m_fontW * 3, m_fontH + m_fontH / 2);
    m_strength->setTickmarks(Qt2Slider::Below);
    connect(m_strength, SIGNAL(valueChanged(int)), this, SLOT(newValueCiTie(int)));
    y = m_strength->height() + 15;
    m_strLow = new QLabel(tr("\xc8\xf5"), client());                       /* 弱 */
    m_strLow->setGeometry(m_strength->x(), y, m_fontW, m_fontH);
    m_strHigh = new QLabel(tr("\xc7\xbf"), client());                      /* 强 */
    m_strHigh->setGeometry(m_strength->x() + m_strength->width() - m_fontW, y, m_fontW, m_fontH);
    dy = m_fontH + 5;
    y += dy;
    m_ct0 = new QRadioButton(tr("\xb4\xc5\xcc\xfa\xd2\xbb"), client());    /* 磁铁一 */
    m_ct0->setGeometry(x, y, m_fontW * 3, m_fontH);
    m_ct1 = new QRadioButton(tr("\xb4\xc5\xcc\xfa\xb6\xfe"), client());    /* 磁铁二 */
    m_ct1->setGeometry(m_ct0->x() + m_ct0->width() + 4, y, m_fontW * 3, m_fontH);
    m_ctGroup.insert(m_ct0);
    m_ctGroup.insert(m_ct1);
    if (FTO_D(just_obj_no, 272) >= 0.0)
        m_ctGroup.setButton(0);
    else
        m_ctGroup.setButton(1);
    dy = m_fontH + 5;
    y += dy;
    m_ctPic0 = new vleTabLabel(pm[2].width(), pm[2].height(), 0, client());
    m_ctPic0->setPixmap(pm[2]);
    m_ctPic0->move(m_ct0->x(), y);
    m_ctPic1 = new vleTabLabel(pm[3].width(), pm[3].height(), 1, client());
    m_ctPic1->setPixmap(pm[3]);
    m_ctPic1->move(m_ct1->x(), y);
    connect(m_ctPic0, SIGNAL(labelPlace (int)), this, SLOT(choiceRadioCT(int)));
    connect(m_ctPic1, SIGNAL(labelPlace (int)), this, SLOT(choiceRadioCT(int)));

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

