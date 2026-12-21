/* vleOutWin. Reconstructed from the vendor VLE (TU 0x4806C0..0x4865B0);
 * see vleoutwin.h and np1501 notes 16 §71. Checked against the
 * disassembly only. */

#include "vleoutwin.h"
#include "vllineedit.h"
#include "nk2table.h"
#include "nk2messagebox.h"
#include "vletablabel.h"   /* changeBlName */
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qtabwidget.h>
#include <qvbox.h>
#include <qframe.h>
#include <qlabel.h>
#include <qcheckbox.h>
#include <qlineedit.h>
#include <qcombobox.h>
#include <qpushbutton.h>
#include <qheader.h>
#include <qpainter.h>
#include <qaccel.h>
#include <math.h>
#include <stdlib.h>        /* getenv */
#include "str32.h"
#include "vltr.h"

int judge_name(const QString&);   /* vlecanvasview.cpp */

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes. */
extern int fact_two_obj[15600];
extern int just_obj_no;
/* The fields this dialog touches (see vleqiegecilixian.cpp). */
struct DlgFtoRec { Str32 name; int w1[2]; int show; char p0[216]; double d232;
                double d240; double d248; double d256; double d264; double d272;
                char p1[32]; };
#define FTO(i)      (((DlgFtoRec*)fact_two_obj)[i])

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleOutWin::~vleOutWin()
{
}

void vleOutWin::createStr()
{
    for (int i = 0; i < 5; i++) {
        m_labelText[i] = tr("");
        m_unitText[i] = tr("");
    }
    m_labelText[0] = tr("\xc3\xfb\xb3\xc6:");                         /* 名称: */
    switch (m_type) {
    case OUT_DIANDENG:
        m_labelText[1] = tr("\xb6\xee\xb6\xa8\xb5\xe7\xd1\xb9:");      /* 额定电压: */
        m_labelText[2] = tr("\xb6\xee\xb6\xa8\xb9\xa6\xc2\xca:");      /* 额定功率: */
        m_labelText[3] = tr("\xd7\xee\xb4\xf3\xb5\xe7\xc1\xf7:");      /* 最大电流: */
        m_labelText[4] = tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd");       /* 显示参数 */
        m_unitText[1] = tr("\xb7\xfc\xcc\xd8");                        /* 伏特 */
        m_unitText[2] = tr("\xcd\xdf\xcc\xd8");                        /* 瓦特 */
        m_unitText[3] = tr("\xb0\xb2\xc5\xe0");                        /* 安培 */
        break;
    case OUT_XINHAODENG:
        m_labelText[1] = tr("\xb5\xe7\xd7\xe8\xd6\xb5:");              /* 电阻值: */
        m_labelText[2] = tr("\xc6\xf0\xc1\xc1\xb5\xe7\xc1\xf7:");      /* 起亮电流: */
        m_labelText[3] = tr("\xb7\xa2\xb9\xe2\xd1\xd5\xc9\xab:");      /* 发光颜色: */
        m_labelText[4] = tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd");       /* 显示参数 */
        m_unitText[1] = tr("\xc5\xb7\xc4\xb7");                        /* 欧姆 */
        m_unitText[2] = tr("\xb0\xb2\xc5\xe0");                        /* 安培 */
        break;
    case OUT_DIANLING:
        m_labelText[1] = tr("\xb5\xe7\xc1\xe5\xb5\xe7\xd7\xe8:");      /* 电铃电阻: */
        m_labelText[2] = tr("\xc6\xf0\xd5\xf0\xb5\xe7\xc1\xf7:");      /* 起震电流: */
        m_labelText[4] = tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd");       /* 显示参数 */
        m_unitText[1] = tr("\xc5\xb7\xc4\xb7");                        /* 欧姆 */
        m_unitText[2] = tr("\xb0\xb2\xc5\xe0");                        /* 安培 */
        break;
    }
}

void vleOutWin::createValue()
{
    m_varPage = new QVBox(m_tab, 0, 0, true);
    QFrame* f = new QFrame(m_varPage);
    m_tab->addTab(m_varPage, tr("\xb1\xe4\xc1\xbf\xc1\xd0\xb1\xed"));   /* 变量列表 */
    m_table = new NK2Table(3, 2, f);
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
    m_table->setText(0, 0, tr("\xb5\xe7\xd1\xb9"));                     /* 电压 */
    m_table->setText(1, 0, tr("\xb5\xe7\xc1\xf7"));                     /* 电流 */
    m_table->setText(2, 0, tr("\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca"));     /* 消耗功率 */
}

/* Rows with an empty label are skipped; row 4 is the checkbox, whose
 * width is its text length × fontW. A unit label is placed after
 * m_edit[i] (row 0 and the colour row have no unit). */
void vleOutWin::createAttr()
{
    createStr();
    m_attrPage = new QVBox(m_tab, 0, 0, true);
    QFrame* f = new QFrame(m_attrPage);
    m_tab->addTab(m_attrPage, tr("\xbb\xf9\xb1\xbe\xca\xf4\xd0\xd4"));  /* 基本属性 */
    int y = 5;
    for (int i = 0; i < 5; i++) {
        if (m_labelText[i] == tr(""))
            continue;
        if (i == 4) {
            m_show = new QCheckBox(m_labelText[4], f);
            m_show->setGeometry(m_name->x(), y, m_labelText[4].length() * m_fontW, m_fontH);
            return;
        }
        m_label[i] = new QLabel(m_labelText[i], f);
        m_label[i]->setGeometry(15, y, m_fontW * 4, m_fontH);
        m_label[i]->setAlignment(Qt::AlignRight);
        switch (i) {
        case 0:
            m_name = new QLineEdit(f);
            m_name->setGeometry(m_label[0]->x() + m_label[0]->width() + 20, y, 80, m_fontH + 3);
            m_name->setMaxLength(32);
            break;
        case 1:
        case 2:
                m_edit[i] = new VLLineEdit(f);
                m_edit[i]->setGeometry(m_label[i]->x() + m_label[i]->width() + 20, y, 80, m_fontH + 3);
            break;
        case 3: {
                if (m_type == OUT_DIANDENG) {
                    m_edit[3] = new VLLineEdit(f);
                    m_edit[3]->setGeometry(m_label[3]->x() + m_label[3]->width() + 20, y, 80, m_fontH + 3);
                }
                if (m_type == OUT_XINHAODENG) {
                    m_color = new QComboBox(f);
                    m_color->setGeometry(m_label[3]->x() + m_label[3]->width() + 20, y, 80, m_fontH + 3);
                    m_color->addItem(tr("\xba\xec\xc9\xab"));         /* 红色 */
                    m_color->addItem(tr("\xb3\xc8\xc9\xab"));         /* 橙色 */
                    m_color->addItem(tr("\xbb\xc6\xc9\xab"));         /* 黄色 */
                    m_color->addItem(tr("\xc2\xcc\xc9\xab"));         /* 绿色 */
                    m_color->addItem(tr("\xc7\xe0\xc9\xab"));         /* 青色 */
                    m_color->addItem(tr("\xc0\xbc\xc9\xab"));         /* 兰色 */
                    m_color->addItem(tr("\xd7\xcf\xc9\xab"));         /* 紫色 */
                }
            }
            break;
        }
        if (m_unitText[i] != tr("")) {
            m_unit[i] = new QLabel(m_unitText[i], f);
            m_unit[i]->setGeometry(m_edit[i]->x() + m_edit[i]->width() + 20, y, m_fontW * 2, m_fontH);
        }
        y += m_fontH + 10;
    }
}

void vleOutWin::setCaptionIni()
{
    switch (m_type) {
    case OUT_DIANDENG:
        setCaption(tr("\xb5\xe7\xb5\xc6\xb2\xce\xca\xfd\xc9\xe8\xd6\xc3"));          /* 电灯参数设置 */
        break;
    case OUT_XINHAODENG:
        setCaption(tr("\xd0\xc5\xba\xc5\xb5\xc6\xb2\xce\xca\xfd\xc9\xe8\xd6\xc3"));  /* 信号灯参数设置 */
        break;
    case OUT_DIANLING:
        setCaption(tr("\xb5\xe7\xc1\xe5\xb2\xce\xca\xfd\xc9\xe8\xd6\xc3"));          /* 电铃参数设置 */
        break;
    default:
        setCaption(tr("\xb2\xbb\xc3\xf7\xb4\xb0\xcc\xe5"));                          /* 不明窗体 */
        break;
    }
}

/* Returns the field's value, or -1000.0 after warning `msg` when it is
 * not a positive number (a NaN passes: the test is `d <= 0.0`). */
double vleOutWin::getValue(VLLineEdit* e, QString msg)
{
    bool ok = true;
    double d = e->text().toDouble(&ok);
    if (!ok || d <= 0.0) {
        NK2MessageBox::warning(this, QString(""), msg,
                               QString(), QString(), QString(), 0, -1);
        e->setFocus();
        d = -1000.0;
    }
    return d;
}

void vleOutWin::clieckOk()
{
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
    switch (m_type) {
    case OUT_DIANDENG:
        m_val[0] = getValue(m_edit[1],
            tr("\xb6\xee\xb6\xa8\xb5\xe7\xd1\xb9\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"));   /* 额定电压必须是正实数 */
        if (m_val[0] == -1000.0)
            return;
        m_val[1] = getValue(m_edit[2],
            tr("\xb6\xee\xb6\xa8\xb9\xa6\xc2\xca\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"));   /* 额定功率必须是正实数 */
        if (m_val[1] == -1000.0)
            return;
        m_val[2] = getValue(m_edit[3],
            tr("\xd7\xee\xb4\xf3\xb5\xe7\xc1\xf7\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"));   /* 最大电流必须是正实数 */
        if (m_val[2] == -1000.0)
            return;
        FTO(just_obj_no).d232 = FTO(just_obj_no).d272 = m_val[0] * m_val[0] / m_val[1];
        FTO(just_obj_no).d256 = m_val[1];
        FTO(just_obj_no).d248 = m_val[2];
        break;
    case OUT_XINHAODENG:
        m_val[0] = getValue(m_edit[1],
            tr("\xd0\xc5\xba\xc5\xb5\xc6\xb5\xc4\xb5\xe7\xd7\xe8\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"));
                                           /* 信号灯的电阻必须是正实数 */
        if (m_val[0] == -1000.0)
            return;
        m_val[1] = getValue(m_edit[2],
            tr("\xd0\xc5\xba\xc5\xb5\xc6\xb5\xc4\xc6\xf0\xc1\xc1\xb5\xe7\xc1\xf7\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"));
                                           /* 信号灯的起亮电流必须是正实数 */
        if (m_val[1] == -1000.0)
            return;
        FTO(just_obj_no).d232 = m_val[0];
        FTO(just_obj_no).d256 = m_val[1];
        FTO(just_obj_no).d264 = m_color->currentIndex() + 1;
        break;
    case OUT_DIANLING:
        m_val[0] = getValue(m_edit[1],
            tr("\xb5\xe7\xc1\xe5\xb5\xc4\xb5\xe7\xd7\xe8\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"));
                                           /* 电铃的电阻必须是正实数 */
        if (m_val[0] == -1000.0)
            return;
        m_val[1] = getValue(m_edit[2],
            tr("\xb5\xe7\xc1\xe5\xb5\xc4\xc6\xf0\xd5\xf0\xb5\xe7\xc1\xf7\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"));
                                           /* 电铃的起震电流必须是正实数 */
        if (m_val[1] == -1000.0)
            return;
        FTO(just_obj_no).d232 = m_val[0];
        FTO(just_obj_no).d256 = m_val[1];
        break;
    }
    changeBlName(FTO(just_obj_no).name, name);
    FTO(just_obj_no).name = name;
    FTO(just_obj_no).show = m_show->isChecked();
    accept();
}

void vleOutWin::nameChanged(const QString& s)
{
    m_table->setText(0, 1, s + ".u");
    m_table->setText(1, 1, s + ".i");
    m_table->setText(2, 1, s + ".p");
}

void vleOutWin::createData()
{
    m_name->setText(FTO(just_obj_no).name);
    m_show->setChecked(FTO(just_obj_no).show != 0);
    switch (m_type) {
    case OUT_DIANDENG:
        m_edit[1]->setText(QString::number(sqrt(FTO(just_obj_no).d272 * FTO(just_obj_no).d256)));
        m_edit[2]->setText(QString::number(FTO(just_obj_no).d256));
        m_edit[3]->setText(QString::number(FTO(just_obj_no).d248));
        break;
    case OUT_XINHAODENG:
        m_edit[1]->setText(QString::number(FTO(just_obj_no).d232));
        m_edit[2]->setText(QString::number(FTO(just_obj_no).d256));
        m_color->setCurrentIndex((int)FTO(just_obj_no).d264 - 1);
        break;
    case OUT_DIANLING:
        m_edit[1]->setText(QString::number(FTO(just_obj_no).d232));
        m_edit[2]->setText(QString::number(FTO(just_obj_no).d256));
        break;
    }
    m_oldName = m_name->text();
    nameChanged(m_oldName);
}

/* Types 0..2 only (an unsigned range check in the vendor code). */
vleOutWin::vleOutWin(OUT_TYPE type, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true), m_type(type)
{
    setClientSize(320, 214);
    moveTo(0, 0);
    setCaptionIni();
    if ((uint)m_type < 3) {
        m_fontH = YI_FONT_HEIGHT;
        m_fontW = YI_FONT_WIDTH;
        m_tab = new QTabWidget(client());
        m_tab->setFixedSize(clientWidth(), clientHeight() - 30);
        createAttr();
        createValue();
        createData();
        m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());          /* 确定 */
        m_ok->setGeometry(clientWidth() / 8, m_tab->height(), m_fontW * 2, m_fontH + 6);
        m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());      /* 取消 */
        m_cancel->setGeometry(clientWidth() - clientWidth() / 3, m_ok->y(), m_fontW * 2, m_fontH + 6);
        connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
        connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject()));
        connect(m_name, SIGNAL(textChanged ( const QString & )),
                this, SLOT(nameChanged( const QString & )));
        QAccel* a = new QAccel(this);
        a->connectItem(a->insertItem(Qt::Key_Enter), this, SLOT(clieckOk()));
        a->connectItem(a->insertItem(Qt::Key_Escape), this, SLOT(reject()));
    }
}

