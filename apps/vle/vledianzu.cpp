/* vleDianZu. Reconstructed from the vendor VLE (TU 0x4A05E0..0x4A8A78);
 * see vledianzu.h and np1501 notes 16 §73. Checked against the
 * disassembly only. */

#include "vledianzu.h"
#include "str32.h"
#include "vllineedit.h"
#include "vlexianglabel.h"
#include "nk2table.h"
#include "nk2messagebox.h"
#include "vletablabel.h"   /* changeBlName */
QPixmap vleLoadPixmap(const QString&);   /* vlfree.cpp */
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qtabwidget.h>
#include <qvbox.h>
#include <qframe.h>
#include <qlabel.h>
#include <qcheckbox.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qheader.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>        /* getenv */

#include "vltr.h"
int judge_name(const QString&);   /* vlecanvasview.cpp */
extern QString PICS_PATH;         /* vlfile.cpp */

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes, and the
 * 滑动变阻器 table of 224-byte records. */
extern int fact_two_obj[15600];
extern int fact_hdbzq[];
extern int just_obj_no;
/* The fields this dialog touches (see vleqiegecilixian.cpp). */
struct DzFtoRec { Str32 name; int w1[2]; int show; char p0[216]; double d232;
                double d240; double d248; double d256; double d264; double d272;
                char p1[32]; };
#define FTO(i)      (((DzFtoRec*)fact_two_obj)[i])
struct HdRec { Str32 name; int w1[2]; int i12; int show; int w2; double d24;
               double d32; double d40; double d48; double d56; double d64;
               double d72; char p0[144]; };
#define HD(i)       (((HdRec*)fact_hdbzq)[i])

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void vleDianZu::setCaptionIni()
{
    switch (m_type) {
    case DZ_PUTONG:
        setCaption(tr("\xc6\xd5\xcd\xa8\xb5\xe7\xd7\xe8"));          /* 普通电阻 */
        break;
    case DZ_HUADONG:
        setCaption(tr("\xbb\xac\xb6\xaf\xb1\xe4\xd7\xe8\xc6\xf7"));  /* 滑动变阻器 */
        break;
    case DZ_SI:
        setCaption(tr("\xb5\xe7\xd7\xe8\xcb\xbf"));                  /* 电阻丝 */
        break;
    case DZ_XIANG:
        setCaption(tr("\xb1\xe4\xd7\xe8\xcf\xe4"));                  /* 变阻箱 */
        break;
    default:
        setCaption(tr("\xb2\xbb\xc3\xf7\xb4\xb0\xcc\xe5"));          /* 不明窗体 */
        break;
    }
}

vleDianZu::~vleDianZu()
{
}

void vleDianZu::createValueWin()
{
    m_varPage = new QVBox(m_tab, 0, 0, true);
    QFrame* f = new QFrame(m_varPage);
    m_tab->addTab(m_varPage, tr("\xb1\xe4\xc1\xbf\xc1\xd0\xb1\xed"));   /* 变量列表 */
    m_table = new NK2Table(1, 2, f);
    m_table->setLeftMargin(0);
    m_table->verticalHeader()->hide();
    m_table->setGeometry(0, 0, m_tab->width(), m_tab->height() - 10);
    m_table->setColumnWidth(0, m_table->width() / 5 * 2);
    m_table->setColumnWidth(1, m_table->width() / 5 * 3);
    m_table->horizontalHeader()->setLabel(0, tr("\xb1\xe4\xc1\xbf\xcb\xb5\xc3\xf7"));   /* 变量说明 */
    m_table->horizontalHeader()->setLabel(1, tr("\xb1\xe4\xc1\xbf\xc3\xfb"));           /* 变量名 */
    m_table->setSelectionMode(QTable::NoSelection);
    m_table->m_flag328 = true;
    connect(m_table, SIGNAL(pressEnter ()), this, SLOT(clieckOk()));
    connect(m_table, SIGNAL(pressEsc ()), this, SLOT(reject()));
    if (m_type == DZ_HUADONG) {
        m_table->setNumRows(7);
        m_table->setText(0, 0, tr("\xd7\xf3\xb5\xe7\xd1\xb9"));         /* 左电压 */
        m_table->setText(1, 0, tr("\xd7\xf3\xb5\xe7\xc1\xf7"));         /* 左电流 */
        m_table->setText(2, 0, tr("\xd7\xf3\xb5\xe7\xd7\xe8"));         /* 左电阻 */
        m_table->setText(3, 0, tr("\xd3\xd2\xb5\xe7\xd1\xb9"));         /* 右电压 */
        m_table->setText(4, 0, tr("\xd3\xd2\xb5\xe7\xc1\xf7"));         /* 右电流 */
        m_table->setText(5, 0, tr("\xd3\xd2\xb5\xe7\xd7\xe8"));         /* 右电阻 */
        m_table->setText(6, 0, tr("\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca")); /* 消耗功率 */
    } else {
        m_table->setNumRows(3);
        m_table->setText(0, 0, tr("\xb5\xe7\xd1\xb9"));                 /* 电压 */
        m_table->setText(1, 0, tr("\xb5\xe7\xc1\xf7"));                 /* 电流 */
        m_table->setText(2, 0, tr("\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca")); /* 消耗功率 */
    }
}

void vleDianZu::showZuZhi(double z)
{
    m_label[2]->setText(QString::number(z, 'g', 6) + tr("\xc5\xb7\xc4\xb7"));   /* 欧姆 */
}

/* 变阻箱: the dials report their value through sentZuZhi. */
void vleDianZu::createXiang(QWidget* w)
{
    m_label[0] = new QLabel(tr("\xc3\xfb\xb3\xc6:"), w);                /* 名称: */
    m_label[0]->setGeometry(2, 2, m_fontW + m_fontW / 2, m_fontH);
    m_name = new QLineEdit(FTO(just_obj_no).name, w);
    m_name->setGeometry(m_label[0]->x() + m_label[0]->width(), 2, 60, m_fontH + 4);
    m_label[1] = new QLabel(tr("\xb5\xe7\xd7\xe8\xd6\xb5"), w);         /* 电阻值 */
    m_label[1]->setGeometry(m_name->x() + m_name->width() + 10, 2, m_fontW * 2, m_fontH);
    m_label[2] = new QLabel(tr("9999.55\xc5\xb7\xc4\xb7"), w);          /* 9999.55欧姆 */
    m_label[2]->setGeometry(m_label[1]->x() + m_label[1]->width(), 2, m_fontW * 4, m_fontH);
    m_show = new QCheckBox(tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd"), w);  /* 显示参数 */
    m_show->setGeometry(m_label[2]->x() + m_label[2]->width() + 10, 2, m_fontW * 4, m_fontH);
    m_show->setChecked(FTO(just_obj_no).show);
    int y = m_fontH + 7;
    m_xiang = new vleXiangLabel(w);
    m_xiang->move(0, y);
    connect(m_xiang, SIGNAL(sentZuZhi(double)), this, SLOT(showZuZhi(double)));
    showZuZhi(m_xiang->getZuZhi());
}

void vleDianZu::createHuaDong(QWidget* w)
{
    m_label[0] = new QLabel(tr("\xc3\xfb\xb3\xc6:"), w);                /* 名称: */
    m_label[0]->setGeometry(15, 5, m_fontW * 2, m_fontH);
    m_name = new QLineEdit(HD(just_obj_no).name, w);
    m_name->setGeometry(m_label[0]->x() + m_label[0]->width(), 5, 70, m_fontH + 4);
    int y = m_fontH + 12;
    m_label[1] = new QLabel(tr("\xd7\xdc\xb5\xe7\xd7\xe8:"), w);        /* 总电阻: */
    m_label[1]->setGeometry(15, y, m_fontW * 2, m_fontH);
    m_r = new VLLineEdit(QString::number(HD(just_obj_no).d24, 'g', 6), w);
    m_r->setGeometry(m_label[1]->x() + m_label[1]->width(), y, 70, m_fontH + 4);
    m_unit[0] = new QLabel(tr("(\xc5\xb7\xc4\xb7)"), w);                /* (欧姆) */
    m_unit[0]->setGeometry(m_r->x() + m_r->width() + 5, y, 70, m_fontH);
    int dy = m_fontH + 7;
    y += dy;
    m_label[2] = new QLabel(tr("\xbb\xac\xc6\xac\xce\xbb\xd6\xc3:"), w);   /* 滑片位置: */
    m_label[2]->setGeometry(15, y, m_fontW * 3, m_fontH);
    m_pos = new VLLineEdit(QString::number(HD(just_obj_no).d40 * 100.0, 'g', 6), w);
    m_pos->setGeometry(m_label[2]->x() + m_label[2]->width(), y, 35, m_fontH + 4);
    m_unit[1] = new QLabel(tr("%"), w);
    m_unit[1]->setGeometry(m_pos->x() + m_pos->width() + 5, y, 70, m_fontH);
    dy = m_fontH + 7;
    y += dy;
    m_show = new QCheckBox(tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd"), w);  /* 显示参数 */
    m_show->setGeometry(15, y, m_fontW * 4, m_fontH);
    m_show->setChecked(HD(just_obj_no).show);
}

void vleDianZu::createPuTong(QWidget* w)
{
    m_label[0] = new QLabel(tr("\xc3\xfb\xb3\xc6:"), w);                /* 名称: */
    m_label[0]->setGeometry(15, 15, m_fontW * 2, m_fontH);
    m_name = new QLineEdit(FTO(just_obj_no).name, w);
    m_name->setGeometry(m_label[0]->x() + m_label[0]->width(), 15, 60, m_fontH + 4);
    int y = m_fontH + 25;
    m_label[1] = new QLabel(tr("\xb5\xe7\xd7\xe8\xd6\xb5:"), w);        /* 电阻值: */
    m_label[1]->setGeometry(15, y, m_fontW * 2, m_fontH);
    m_r = new VLLineEdit(QString::number(FTO(just_obj_no).d232, 'g', 6), w);
    m_r->setGeometry(m_label[1]->x() + m_label[1]->width(), y, 60, m_fontH + 4);
    m_unit[0] = new QLabel(tr("(\xc5\xb7\xc4\xb7)"), w);                /* (欧姆) */
    m_unit[0]->setGeometry(m_r->x() + m_r->width() + 5, y, 60, m_fontH);
    int dy = m_fontH + 10;
    y += dy;
    m_show = new QCheckBox(tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd"), w);  /* 显示参数 */
    m_show->setGeometry(15, y, m_fontW * 4, m_fontH);
    m_show->setChecked(FTO(just_obj_no).show);
}

/* 电阻丝: parse 电阻率, 长度 and 截面积 into m_rhoV/m_lenV/m_areaV; each
 * must be positive. */
bool vleDianZu::valueJudgeDianZuSi()
{
    m_rhoV = 0.0;
    m_lenV = 0.0;
    m_areaV = 0.0;
    bool ok = false;
    m_rhoV = m_rho->text().toDouble(&ok);
    if (!ok || m_rhoV <= 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb5\xe7\xd7\xe8\xc2\xca\xb1\xd8\xd0\xeb\xca\xc7\xd2\xbb\xb8\xf6\xd5\xfd\xca\xb5\xca\xfd"),
                                           /* 电阻率必须是一个正实数 */
            QString(), QString(), QString(), 0, -1);
        m_rho->setFocus();
        return false;
    }
    m_lenV = m_len->text().toDouble(&ok);
    if (!ok || m_lenV <= 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb5\xe7\xd7\xe8\xcb\xbf\xb5\xc4\xb3\xa4\xb6\xc8\xb1\xd8\xd0\xeb\xca\xc7\xd2\xbb\xb8\xf6\xd5\xfd\xca\xb5\xca\xfd"),
                                           /* 电阻丝的长度必须是一个正实数 */
            QString(), QString(), QString(), 0, -1);
        m_len->setFocus();
        return false;
    }
    m_areaV = m_area->text().toDouble(&ok);
    if (!ok || m_areaV <= 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb5\xe7\xd7\xe8\xcb\xbf\xb5\xc4\xbd\xd8\xc3\xe6\xbb\xfd\xb1\xd8\xd0\xeb\xca\xc7\xd2\xbb\xb8\xf6\xd5\xfd\xca\xb5\xca\xfd"),
                                           /* 电阻丝的截面积必须是一个正实数 */
            QString(), QString(), QString(), 0, -1);
        m_area->setFocus();
        return false;
    }
    return true;
}

/* Vendor quirk: an unknown type only gets the 不明窗体 caption before the
 * name is stored and the dialog accepted. */
void vleDianZu::clieckOk()
{
    bool ok = true;
    QString name = m_name->text();
    if (name.isNull() || name.isEmpty()) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5"),   /* 对象名称不能为空 */
            QString(), QString(), QString(), 0, -1);
        m_tab->setCurrentIndex(0);
        m_name->setFocus();
        return;
    }
    if (m_oldName != name && judge_name(name)) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xc3\xfb\xb3\xc6\xd2\xd1\xbe\xad\xb4\xe6\xd4\xda"),
                                           /* 对象名称名称已经存在 (vendor text) */
            QString(), QString(), QString(), 0, -1);
        m_tab->setCurrentIndex(0);
        m_name->setFocus();
        return;
    }
    double r, p;
    if ((uint)m_type < 2) {
        r = m_r->text().toDouble(&ok);
        if (!ok || r <= 0.0) {
            NK2MessageBox::warning(this, QString(""),
                tr("\xc7\xeb\xca\xe4\xc8\xeb\xd2\xbb\xb8\xf6\xd5\xfd\xca\xb5\xca\xfd"),   /* 请输入一个正实数 */
                QString(), QString(), QString(), 0, -1);
            m_tab->setCurrentIndex(0);
            m_r->setFocus();
            return;
        }
    }
    if (m_type == DZ_HUADONG) {
        p = m_pos->text().toDouble(&ok);
        if (!ok || p < 0.0 || p > 100.0) {
            NK2MessageBox::warning(this, QString(""),
                tr("\xc7\xeb\xca\xe4\xc8\xeb\xd2\xbb\xb8\xf6" "0~100\xb5\xc4\xca\xb5\xca\xfd"),   /* 请输入一个0~100的实数 */
                QString(), QString(), QString(), 0, -1);
            m_tab->setCurrentIndex(0);
            m_pos->setFocus();
            return;
        }
    }
    switch (m_type) {
    case DZ_PUTONG:
        FTO(just_obj_no).d232 = r;
        break;
    case DZ_HUADONG:
        p = p / 100.0;
        HD(just_obj_no).i12 = 1;
        HD(just_obj_no).d24 = r;
        HD(just_obj_no).d48 = 0.0;
        HD(just_obj_no).d56 = 0.0;
        HD(just_obj_no).d40 = p;
        HD(just_obj_no).d64 = r * p;
        HD(just_obj_no).d72 = r * (1.0 - p);
        break;
    case DZ_SI:
        if (!valueJudgeDianZuSi())
            return;
        FTO(just_obj_no).d256 = m_rhoV;
        FTO(just_obj_no).d264 = m_lenV;
        FTO(just_obj_no).d272 = m_areaV;
        FTO(just_obj_no).d232 = m_rhoV * m_lenV / m_areaV;
        break;
    case DZ_XIANG:
        FTO(just_obj_no).d232 = m_xiang->getZuZhi();
        break;
    default:
        setCaption(tr("\xb2\xbb\xc3\xf7\xb4\xb0\xcc\xe5"));                     /* 不明窗体 */
        break;
    }
    if (m_type == DZ_HUADONG) {
        changeBlName(HD(just_obj_no).name, name);
        HD(just_obj_no).name = name;
        HD(just_obj_no).show = m_show->isChecked();
    } else {
        changeBlName(FTO(just_obj_no).name, name);
        FTO(just_obj_no).name = name;
        FTO(just_obj_no).show = m_show->isChecked();
    }
    accept();
}

void vleDianZu::keyPressEvent(QKeyEvent* e)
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
        break;
    }
}

void vleDianZu::accountZuZhi()
{
    if (valueJudgeDianZuSi())
        m_label[5]->setText(QString::number(m_rhoV * m_lenV / m_areaV, 'g', 6)
                            + tr("\xc5\xb7\xc4\xb7"));                  /* 欧姆 */
}

/* 电阻丝. Vendor quirk: the (米) unit label overwrites m_unit[0], so the
 * (欧姆·米) label is no longer referenced. */
void vleDianZu::createSi(QWidget* w)
{
    QPixmap pm;
    m_label[0] = new QLabel(tr("\xc3\xfb\xb3\xc6:"), w);                /* 名称: */
    m_label[0]->setGeometry(15, 5, m_fontW * 2, m_fontH);
    m_name = new QLineEdit(FTO(just_obj_no).name, w);
    m_name->setGeometry(m_label[0]->x() + m_label[0]->width(), 5, 60, m_fontH + 4);
    m_label[1] = new QLabel(tr("\xb5\xe7\xd7\xe8\xc2\xca:"), w);        /* 电阻率: */
    m_label[1]->setGeometry(m_name->x() + m_name->width() + 20, 5, m_fontW * 2, m_fontH);
    m_rho = new VLLineEdit(QString::number(FTO(just_obj_no).d256, 'g', 6), w);
    m_rho->setGeometry(m_label[1]->x() + m_label[1]->width(), 5, 60, m_fontH + 4);
    m_unit[0] = new QLabel(tr("(\xc5\xb7\xc4\xb7\xa1\xa4\xc3\xd7)"), w);   /* (欧姆·米) */
    m_unit[0]->setGeometry(m_rho->x() + m_rho->width() + 10, 5, m_fontW * 5, m_fontH);
    int y = m_fontH + 16;
    m_label[2] = new QLabel(tr("\xb5\xe7\xd7\xe8\xcb\xbf\xb3\xa4\xb6\xc8:"), w);   /* 电阻丝长度: */
    m_label[2]->setGeometry(15, y, m_fontW * 4, m_fontH);
    m_len = new VLLineEdit(QString::number(FTO(just_obj_no).d264, 'g', 6), w);
    m_len->setGeometry(m_label[2]->x() + m_label[2]->width() + 10, y, 60, m_fontH + 4);
    m_unit[0] = new QLabel(tr("(\xc3\xd7)"), w);                        /* (米) */
    m_unit[0]->setGeometry(m_len->x() + m_len->width() + 10, y, 60, m_fontH);
    int dy = m_fontH + 11;
    y += dy;
    m_label[3] = new QLabel(tr("\xb5\xe7\xd7\xe8\xcb\xbf\xbd\xd8\xc3\xe6\xbb\xfd:"), w);   /* 电阻丝截面积: */
    m_label[3]->setGeometry(15, y, m_fontW * 4, m_fontH);
    m_area = new VLLineEdit(QString::number(FTO(just_obj_no).d272, 'g', 6), w);
    m_area->setGeometry(m_label[3]->x() + m_label[3]->width() + 10, y, 60, m_fontH + 4);
    m_unit[1] = new QLabel(tr("(\xc6\xbd\xb7\xbd\xc3\xd7)"), w);        /* (平方米) */
    m_unit[1]->setGeometry(m_area->x() + m_area->width() + 10, y, 60, m_fontH);
    dy = m_fontH + 11;
    y += dy;
    m_label[4] = new QLabel(w);
    pm = vleLoadPixmap(PICS_PATH + "obj/jisuanzuzhigongshi.bmp");
    m_label[4]->setPixmap(pm);
    m_label[4]->setGeometry(15, y, pm.width(), pm.height());
    m_label[5] = new QLabel(tr("\xc5\xb7\xc4\xb7"), w);                 /* 欧姆 */
    m_label[5]->setGeometry(m_label[4]->x() + m_label[4]->width(), y + 6, m_fontW * 5, m_fontH);
    m_calc = new QPushButton(tr("\xbc\xc6\xcb\xe3\xd7\xe8\xd6\xb5"), w);   /* 计算阻值 */
    m_calc->setGeometry(m_label[5]->x() + m_label[5]->width(), y, m_fontW * 3, m_fontH + 4);
    accountZuZhi();
    connect(m_calc, SIGNAL(clicked ()), this, SLOT(accountZuZhi()));
    y = m_label[4]->y() + m_label[4]->height() + 11;
    m_show = new QCheckBox(tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd"), w);  /* 显示参数 */
    m_show->setGeometry(15, y, m_fontW * 4, m_fontH);
    m_show->setChecked(FTO(just_obj_no).show);
}

void vleDianZu::createAttrWin()
{
    if ((uint)m_type > DZ_XIANG)
        return;
    m_attrPage = new QVBox(m_tab, 0, 0, true);
    QFrame* f = new QFrame(m_attrPage);
    m_tab->addTab(m_attrPage, tr("\xbb\xf9\xb1\xbe\xca\xf4\xd0\xd4"));  /* 基本属性 */
    switch (m_type) {
    case DZ_PUTONG:
        createPuTong(f);
        break;
    case DZ_HUADONG:
        createHuaDong(f);
        break;
    case DZ_SI:
        createSi(f);
        break;
    case DZ_XIANG:
        createXiang(f);
        break;
    }
    m_name->setMaxLength(32);
}

void vleDianZu::nameChanged(const QString& s)
{
    if (m_type == DZ_HUADONG) {
        m_table->setNumRows(7);
        m_table->setText(0, 1, s + tr(".lu"));
        m_table->setText(1, 1, s + tr(".li"));
        m_table->setText(2, 1, s + tr(".lr"));
        m_table->setText(3, 1, s + tr(".ru"));
        m_table->setText(4, 1, s + tr(".ri"));
        m_table->setText(5, 1, s + tr(".rr"));
        m_table->setText(6, 1, s + tr(".p"));
    } else {
        m_table->setNumRows(3);
        m_table->setText(0, 1, s + tr(".u"));
        m_table->setText(1, 1, s + tr(".i"));
        m_table->setText(2, 1, s + tr(".p"));
    }
}

/* 普通电阻 and 滑动变阻器 use a 192×188 dialog at (64, 26), the others
 * 320×214 at (0, 0). Types 0..3 only (an unsigned range check in the
 * vendor code). The painter on the dialog is created and destroyed
 * unused (vendor). No accelerators. */
vleDianZu::vleDianZu(DIANZU_TYPE type, QWidget* parent, const char* name, uint fl)
    : NK2Dialog(parent, name, fl, true), m_type(type)
{
    const int cw = m_type < DZ_SI ? 192 : 320, ch = m_type < DZ_SI ? 188 : 214;
    if (m_type < DZ_SI) {
        setClientSize(192, 188);
        moveTo(64, 26);
    } else {
        setClientSize(320, 214);
        moveTo(0, 0);
    }
    setCaptionIni();
    if ((uint)m_type < 4) {
        m_fontH = YI_FONT_HEIGHT;
        m_fontW = YI_FONT_WIDTH;
        m_tab = new QTabWidget(client());
        m_tab->setFixedSize(cw, ch - 22);
        createAttrWin();
        createValueWin();
        m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());          /* 确定 */
        m_ok->setGeometry(cw / 8, m_tab->height(), m_fontW * 2, m_fontH + 6);
        m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());      /* 取消 */
        m_cancel->setGeometry(cw - cw / 3, m_ok->y(), m_fontW * 2, m_fontH + 6);
        connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
        connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject()));
        connect(m_name, SIGNAL(textChanged ( const QString & )),
                this, SLOT(nameChanged( const QString & )));
        m_oldName = m_name->text();
        nameChanged(m_oldName);
        applyFontToChildren();
    }
}

