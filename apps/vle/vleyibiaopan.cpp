/* vleYiBiaoPan. Reconstructed from the vendor VLE (TU
 * 0x47C200..0x4806C0); see vleyibiaopan.h and np1501 notes 16 §69.
 * Checked against the disassembly only. */

#include "vleyibiaopan.h"
#include "vletablabel.h"
QPixmap vleLoadPixmap(const QString&);   /* vlfree.cpp */
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qradiobutton.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

extern QString PICS_PATH;  /* vlfile.cpp */

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

int vleYiBiaoPan::getType()
{
    return m_result;
}

void vleYiBiaoPan::choiceRadio(int id)
{
    if (id == 0)
        m_result = 2;
    else
        m_result = 1;
    m_group.setButton(id);
}

void vleYiBiaoPan::clieckOk()
{
    choiceRadio(m_group.id(m_group.selected()));
    accept();
}

/* The arrow keys toggle the radio buttons without updating m_result;
 * clieckOk recomputes it. */
void vleYiBiaoPan::keyPressEvent(QKeyEvent* e)
{
    switch (e->key()) {
    case Qt::Key_Enter:
        clieckOk();
        return;
    case Qt::Key_Escape:
        reject();
        return;
    case Qt::Key_Left:
    case Qt::Key_Up:
    case Qt::Key_Right:
    case Qt::Key_Down:
        if (m_group.id(m_group.selected()) == 0)
            m_group.setButton(1);
        else
            m_group.setButton(0);
        return;
    }
    NK2Dialog::keyPressEvent(e);
}

void vleYiBiaoPan::setCaptionIni()
{
    switch (m_type) {
    case YB_ANPEIBIAO:
        setCaption(tr("\xb0\xb2\xc5\xe0\xb1\xed"));                 /* 安培表 */
        break;
    case YB_FUTEBIAO:
        setCaption(tr("\xb7\xfc\xcc\xd8\xb1\xed"));                 /* 伏特表 */
        break;
    case YB_LINGMINDIANLIUJI:
        setCaption(tr("\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6"));  /* 灵敏电流计 */
        break;
    case YB_WEIANBIAO:
        setCaption(tr("\xce\xa2\xb0\xb2\xb1\xed"));                 /* 微安表 */
        break;
    case YB_SHUZI_ANPEIBIAO:
        setCaption(tr("\xca\xfd\xd7\xd6\xb0\xb2\xc5\xe0\xb1\xed"));  /* 数字安培表 */
        break;
    case YB_SHUZI_FUTEBIAO:
        setCaption(tr("\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed"));  /* 数字伏特表 */
        break;
    case YB_SHUZI_OUMUBIAO:
        setCaption(tr("\xca\xfd\xd7\xd6\xc5\xb7\xc4\xb7\xb1\xed"));  /* 数字欧姆表 */
        break;
    default:
        setCaption(tr("\xb2\xbb\xc3\xf7\xb4\xb0\xcc\xe5"));         /* 不明窗体 */
        break;
    }
}

/* Vendor quirk: the first picture label takes its height from the
 * second pixmap. */
void vleYiBiaoPan::choiceType()
{
    switch (m_type) {
    case YB_ANPEIBIAO:
        m_pm0 = vleLoadPixmap(m_dir + "06_3adlb2" + m_ext);
        m_pm1 = vleLoadPixmap(m_dir + "06_3adlb" + m_ext);
        break;
    case YB_FUTEBIAO:
        m_pm0 = vleLoadPixmap(m_dir + "3_15vdyb2" + m_ext);
        m_pm1 = vleLoadPixmap(m_dir + "3_15vdyb" + m_ext);
        break;
    case YB_LINGMINDIANLIUJI:
        m_pm0 = vleLoadPixmap(m_dir + "lingmindianniuji2" + m_ext);
        m_pm1 = vleLoadPixmap(m_dir + "lingmindianniuji1" + m_ext);
        break;
    case YB_WEIANBIAO:
        m_pm0 = vleLoadPixmap(m_dir + "haoanbiao2" + m_ext);
        m_pm1 = vleLoadPixmap(m_dir + "haoanbiao1" + m_ext);
        break;
    case YB_SHUZI_ANPEIBIAO:
        m_pm0 = vleLoadPixmap(m_dir + "dianniubiao01" + m_ext);
        m_pm1 = vleLoadPixmap(m_dir + "dianniubiao00" + m_ext);
        break;
    case YB_SHUZI_FUTEBIAO:
        m_pm0 = vleLoadPixmap(m_dir + "dianyabiao01" + m_ext);
        m_pm1 = vleLoadPixmap(m_dir + "dianyabiao00" + m_ext);
        break;
    default:
        return;
    }
    m_pic0 = new vleTabLabel(m_pm0.width(), m_pm1.height(), 0, client());
    m_pic0->setPixmap(m_pm0);
    m_pic0->move((clientWidth() / 2 - m_pm0.width()) / 2, 30);
    m_pic1 = new vleTabLabel(m_pm1.width(), m_pm1.height(), 1, client());
    m_pic1->setPixmap(m_pm1);
    m_pic1->move(clientWidth() / 2 + (clientWidth() / 2 - m_pm1.width()) / 2, 30);
    m_fwd = new QRadioButton(tr("\xbd\xd3\xcf\xdf\xd6\xf9\xd5\xfd\xcf\xf2"), client());   /* 接线柱正向 */
    m_fwd->setGeometry(m_pic0->x(), m_pic0->y() + m_pic0->height() + 10, m_fontW * 4, m_fontH);
    m_rev = new QRadioButton(tr("\xbd\xd3\xcf\xdf\xd6\xf9\xb7\xb4\xcf\xf2"), client());   /* 接线柱反向 */
    m_rev->setGeometry(m_pic1->x(), m_pic1->y() + m_pic1->height() + 10, m_fontW * 4, m_fontH);
    m_group.insert(m_fwd);
    m_group.insert(m_rev);
    m_group.setButton(0);
    m_result = 2;
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());              /* 确定 */
    m_ok->setGeometry(clientWidth() / 8, clientHeight() - 26, m_fontW * 2, m_fontH + 6);
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());          /* 取消 */
    m_cancel->setGeometry(clientWidth() - clientWidth() / 3, m_ok->y(), m_fontW * 2, m_fontH + 6);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject()));
    connect(m_pic0, SIGNAL(labelPlace (int)), this, SLOT(choiceRadio(int)));
    connect(m_pic1, SIGNAL(labelPlace (int)), this, SLOT(choiceRadio(int)));
    connect(&m_group, SIGNAL(idReleased(int)), this, SLOT(choiceRadio(int)));
    QAccel* a = new QAccel(this);
    a->connectItem(a->insertItem(Qt::Key_Enter), this, SLOT(clieckOk()));
    a->connectItem(a->insertItem(Qt::Key_Escape), this, SLOT(reject()));
}

vleYiBiaoPan::~vleYiBiaoPan()
{
}

/* The painter on the dialog is created and destroyed unused (vendor). */
vleYiBiaoPan::vleYiBiaoPan(YIBIAO_TYPE type, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true), m_type(type)
{
    setClientSize(320, 214);
    moveTo(0, 0);
    m_fontH = YI_FONT_HEIGHT;
    m_fontW = YI_FONT_WIDTH;
    setCaptionIni();
    switch (m_type) {   /* an unsigned range check in the vendor code */
    case YB_ANPEIBIAO:
    case YB_FUTEBIAO:
    case YB_LINGMINDIANLIUJI:
    case YB_WEIANBIAO:
    case YB_SHUZI_ANPEIBIAO:
    case YB_SHUZI_FUTEBIAO:
        m_dir = PICS_PATH + "obj/";
        m_ext = ".bmp";
        choiceType();
        break;
    default:
        break;
    }
}

