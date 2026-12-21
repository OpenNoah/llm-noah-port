/* vleYiBiao. Reconstructed from the vendor VLE (TU 0x473D70..0x47C2D0);
 * see vleyibiao.h and np1501 notes 16 §72. Checked against the
 * disassembly only. */

#include "vleyibiao.h"
#include "vllineedit.h"
#include "nk2table.h"
#include "nk2messagebox.h"
#include "vletablabel.h"   /* changeBlName */
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qtabwidget.h>
#include <qvbox.h>
#include <qframe.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qcombobox.h>
#include <qradiobutton.h>
#include <qpushbutton.h>
#include <qheader.h>
#include <qpainter.h>
#include <qaccel.h>
#include <math.h>
#include <stdlib.h>        /* getenv */
#include "str32.h"
#include "vltr.h"

int judge_name(const QString&);   /* vlecanvasview.cpp */
extern QString PICS_PATH;         /* vlfile.cpp */

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes, and the
 * 安培表/伏特表 tables of 144 bytes. */
extern int fact_two_obj[15600];
extern int fact_3_15vbiao[];
extern int fact_06_3abiao[];
extern int just_obj_no;
/* The fields this dialog touches (see vleqiegecilixian.cpp). */
struct DlgFtoRec { Str32 name; int w1[2]; int show; char p0[216]; double d232;
                double d240; double d248; double d256; double d264; double d272;
                char p1[32]; };
#define FTO(i)      (((DlgFtoRec*)fact_two_obj)[i])
struct MeterRec { Str32 name; char p0[140]; };
#define V315(i)     (((MeterRec*)fact_3_15vbiao)[i])
#define A063(i)     (((MeterRec*)fact_06_3abiao)[i])

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleYiBiao::~vleYiBiao()
{
}

/* An unused local QString lives through the whole function (vendor).
 * Types 0/1 only connect the (empty) button group. */
void vleYiBiao::createAttr()
{
    QString unused;
    m_attrPage = new QVBox(m_tab, 0, 0, true);
    QFrame* f = new QFrame(m_attrPage);
    m_tab->addTab(m_attrPage, tr("\xbb\xf9\xb1\xbe\xca\xf4\xd0\xd4"));  /* 基本属性 */
    m_label[0] = new QLabel(tr("\xc3\xfb\xb3\xc6:"), f);                /* 名称: */
    if (m_type == YB_LINGMINDIANLIUJI) {
        m_label[0]->setGeometry(25, 15, m_fontW * 3, m_fontH);
        m_label[0]->setAlignment(Qt::AlignRight);
    } else {
        m_label[0]->setGeometry(25, 15, m_fontW + m_fontW / 2, m_fontH);
    }
    m_nameEdit = new QLineEdit(f);
    m_nameEdit->setGeometry(m_label[0]->x() + m_label[0]->width() + 12, 15, 80, m_fontH + 4);
    m_nameEdit->setMaxLength(32);
    int y = m_fontH + 25;
    if (m_type == YB_LINGMINDIANLIUJI) {
        m_label[1] = new QLabel(tr("\xc4\xda\xb2\xbf\xb5\xe7\xd7\xe8:"), f);   /* 内部电阻: */
        m_label[1]->setGeometry(25, y, m_fontW * 3, m_fontH);
        m_label[1]->setAlignment(Qt::AlignRight);
        m_edit[0] = new VLLineEdit(f);
        m_edit[0]->setGeometry(m_label[1]->x() + m_label[1]->width() + 12, y, 80, m_fontH + 4);
        m_unit[0] = new QLabel(tr("\xc5\xb7\xc4\xb7"), f);                    /* 欧姆 */
        m_unit[0]->setGeometry(m_edit[0]->x() + m_edit[0]->width() + 12, y, m_fontW * 2, m_fontH);
        int dy = m_fontH + 10;
        y += dy;
        m_label[2] = new QLabel(tr("\xc1\xe9\xc3\xf4\xb6\xc8:"), f);           /* 灵敏度: */
        m_label[2]->setAlignment(Qt::AlignRight);
        m_label[2]->setGeometry(25, y, m_fontW * 3, m_fontH);
        m_combo = new QComboBox(f);
        m_combo->setGeometry(m_label[2]->x() + m_label[2]->width() + 12, y, 80, m_fontH + 4);
        m_combo->addItem(tr("X 0.01"));
        m_combo->addItem(tr("X 0.1"));
        m_combo->addItem(tr("X 1"));
        m_combo->addItem(tr("X 10"));
        m_combo->addItem(tr("X 100"));
        m_combo->addItem(tr("X 1000"));
    } else if (m_type == YB_WEIANBIAO) {
        m_radio[0] = new QRadioButton(tr("\xca\xb9\xd3\xc3 \xce\xa2\xb0\xb2\xb1\xed\xc5\xcc"), f);  /* 使用 微安表盘 */
        m_radio[0]->setGeometry(25, y, m_fontW * 5, m_fontH);
        m_label[1] = new QLabel(tr("\xc4\xda\xd7\xe8:"), f);                   /* 内阻: */
        m_label[1]->setGeometry(m_radio[0]->x() + m_radio[0]->width(), y, m_fontW * 2, m_fontH);
        m_edit[0] = new VLLineEdit(f);
        m_edit[0]->setGeometry(m_label[1]->x() + m_label[1]->width(), y, 80, m_fontH + 4);
        m_unit[0] = new QLabel(tr("\xc5\xb7\xc4\xb7"), f);                    /* 欧姆 */
        m_unit[0]->setGeometry(m_edit[0]->x() + m_edit[0]->width() + 12, y, m_fontW * 2, m_fontH);
        int dy = m_fontH + 10;
        y += dy;
        m_radio[1] = new QRadioButton(tr("\xca\xb9\xd3\xc3 \xb7\xfc\xcc\xd8\xb1\xed\xc5\xcc"), f);  /* 使用 伏特表盘 */
        m_radio[1]->setGeometry(25, y, m_fontW * 5, m_fontH);
        m_label[2] = new QLabel(tr("\xc4\xda\xd7\xe8:"), f);                   /* 内阻: */
        m_label[2]->setGeometry(m_radio[1]->x() + m_radio[1]->width(), y, m_fontW * 2, m_fontH);
        m_edit[1] = new VLLineEdit(f);
        m_edit[1]->setGeometry(m_label[2]->x() + m_label[2]->width(), y, 80, m_fontH + 4);
        m_unit[1] = new QLabel(tr("\xc5\xb7\xc4\xb7"), f);                    /* 欧姆 */
        m_unit[1]->setGeometry(m_edit[1]->x() + m_edit[1]->width() + 12, y, m_fontW * 2, m_fontH);
        dy = m_fontH + 10;
        y += dy;
        m_radio[2] = new QRadioButton(tr("\xca\xb9\xd3\xc3 \xc5\xb7\xc4\xb7\xb1\xed\xc5\xcc"), f);  /* 使用 欧姆表盘 */
        m_radio[2]->setGeometry(25, y, m_fontW * 5, m_fontH);
        dy = m_fontH + 10;
        y += dy;
        m_default = new QPushButton(tr("\xca\xb9\xd3\xc3\xc4\xac\xc8\xcf\xd6\xb5"), f);   /* 使用默认值 */
        m_default->setGeometry(m_edit[1]->x(), y, m_fontW * 3, m_fontH + 8);
        connect(m_default, SIGNAL(clicked ()), this, SLOT(defaultValue()));
        m_group.insert(m_radio[0]);
        m_group.insert(m_radio[1]);
        m_group.insert(m_radio[2]);
        connect(&m_group, SIGNAL(idClicked(int)), this, SLOT(radioChoice(int)));
    } else {
        connect(&m_group, SIGNAL(idClicked(int)), this, SLOT(radioChoice(int)));
    }
}

void vleYiBiao::setCaptionIni()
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

/* Vendor quirks:
 * - 灵敏电流计 renames through fact_3_15vbiao[just_obj_no] (the 伏特表
 *   table) but stores the name in fact_two_obj.
 * - 微安表: a selected id below 2 validates m_edit[id]. With no button
 *   selected (id −1) that is the name field. */
void vleYiBiao::clieckOk()
{
    QString name;
    bool ok = true;
    name = m_nameEdit->text();
    if (name.isNull() || name.isEmpty()) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5"),   /* 对象名称不能为空 */
            QString(), QString(), QString(), 0, -1);
    } else if (m_oldName != name && judge_name(name)) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xc3\xfb\xb3\xc6\xd2\xd1\xbe\xad\xb4\xe6\xd4\xda"),
                                           /* 对象名称名称已经存在 (vendor text) */
            QString(), QString(), QString(), 0, -1);
    } else {
        switch (m_type) {
        case YB_ANPEIBIAO:
            changeBlName(A063(just_obj_no).name, name);
            A063(just_obj_no).name = name;
            break;
        case YB_FUTEBIAO:
            changeBlName(V315(just_obj_no).name, name);
            V315(just_obj_no).name = name;
            break;
        case YB_LINGMINDIANLIUJI: {
            double r = m_edit[0]->text().toDouble(&ok);
            if (!ok || r <= 0.0) {
                NK2MessageBox::warning(this, QString(""),
                    tr("\xc4\xda\xb2\xbf\xb5\xe7\xd7\xe8\xb5\xc4\xd7\xe8\xd6\xb5\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda" "0\xb5\xc4\xca\xb5\xca\xfd"),
                                           /* 内部电阻的阻值必须大于0的实数 */
                    QString(), QString(), QString(), 0, -1);
                m_edit[0]->setFocus();
                return;
            }
            changeBlName(V315(just_obj_no).name, name);
            FTO(just_obj_no).name = name;
            FTO(just_obj_no).d232 = r;
            FTO(just_obj_no).d256 = pow(10.0, m_combo->currentIndex() + 1.0) * 0.001;
            break;
        }
        case YB_WEIANBIAO: {
            int id = m_group.id(m_group.selected());
            double r = 22.523;
            if (id < 2) {
                r = m_edit[id]->text().toDouble(&ok);
                if (!ok || r <= 0.0) {
                    NK2MessageBox::warning(this, QString(""),
                        tr("\xc4\xda\xd7\xe8\xb5\xc4\xd7\xe8\xd6\xb5\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda" "0\xb5\xc4\xca\xb5\xca\xfd"),
                                           /* 内阻的阻值必须大于0的实数 */
                        QString(), QString(), QString(), 0, -1);
                    m_edit[id]->setFocus();
                    return;
                }
            }
            changeBlName(FTO(just_obj_no).name, name);
            FTO(just_obj_no).name = name;
            switch (id) {
            case 0:
                FTO(just_obj_no).d240 = 0.0;
                FTO(just_obj_no).d256 = 1.0;
                break;
            case 1:
                FTO(just_obj_no).d240 = 0.0;
                FTO(just_obj_no).d256 = 2.0;
                break;
            case 2:
                FTO(just_obj_no).d240 = 1.0;
                FTO(just_obj_no).d256 = 3.0;
                break;
            }
            FTO(just_obj_no).d232 = r;
            break;
        }
        case YB_SHUZI_ANPEIBIAO:
        case YB_SHUZI_FUTEBIAO:
        case YB_SHUZI_OUMUBIAO:
            changeBlName(FTO(just_obj_no).name, name);
            FTO(just_obj_no).name = name;
            break;
        }
        accept();
        return;
    }
    if (m_type < YB_SHUZI_ANPEIBIAO)
        m_tab->setCurrentIndex(0);
    m_nameEdit->setFocus();
}

void vleYiBiao::keyPressEvent(QKeyEvent* e)
{
    switch (e->key()) {
    case Qt::Key_Enter:
        clieckOk();
        break;
    case Qt::Key_Escape:
        reject();
        break;
    default:
        NK2Dialog::keyPressEvent(e);
        break;
    }
}

/* Connected for 微安表 only; the 安培表/伏特表 branches would use
 * edits those types never create. */
void vleYiBiao::defaultValue()
{
    switch (m_type) {
    case YB_ANPEIBIAO:
        m_edit[0]->setText("0.125");
        m_edit[1]->setText("0.025");
        break;
    case YB_FUTEBIAO:
        m_edit[0]->setText("990");
        m_edit[1]->setText("4990");
        break;
    case YB_WEIANBIAO:
        m_edit[0]->setText("100");
        m_edit[1]->setText(QString::number(100000000.0));
        break;
    default:
        break;
    }
}

/* The digital meters: no tabs; the table sits under the name. */
void vleYiBiao::createShuZi()
{
    m_label[0] = new QLabel(tr("\xc3\xfb\xb3\xc6:"), client());             /* 名称: */
    m_label[0]->setGeometry(25, 15, m_fontW + m_fontW / 2, m_fontH);
    m_nameEdit = new QLineEdit(client());
    m_nameEdit->setGeometry(m_label[0]->x() + m_label[0]->width() + 20, 15, 80, m_fontH + 4);
    m_nameEdit->setMaxLength(32);
    int y = m_fontH + 25;
    m_table = new NK2Table(3, 2, client());
    m_table->setLeftMargin(0);
    m_table->verticalHeader()->hide();
    m_table->setGeometry(25, y, 170, 100);
    m_table->setColumnWidth(0, 70);
    m_table->setColumnWidth(1, 96);
    m_table->horizontalHeader()->setLabel(0, tr("\xb1\xe4\xc1\xbf\xcb\xb5\xc3\xf7"));   /* 变量说明 */
    m_table->horizontalHeader()->setLabel(1, tr("\xb1\xe4\xc1\xbf\xc3\xfb"));           /* 变量名 */
    m_table->setSelectionMode(QTable::NoSelection);
    m_table->m_flag328 = true;
    if (m_type == YB_SHUZI_OUMUBIAO) {
        m_table->setText(0, 0, tr("\xb5\xe7\xd1\xb9"));                 /* 电压 */
        m_table->setText(1, 0, tr("\xb5\xe7\xc1\xf7"));                 /* 电流 */
        m_table->setText(2, 0, tr("\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca")); /* 输出功率 */
    } else {
        m_table->setNumRows(1);
        if (m_type == YB_SHUZI_ANPEIBIAO)
            m_table->setText(0, 0, tr("\xb5\xe7\xc1\xf7"));             /* 电流 */
        else
            m_table->setText(0, 0, tr("\xb5\xe7\xd1\xb9"));             /* 电压 */
    }
}

void vleYiBiao::createValue()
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

/* 微安表 only: show the rows of the chosen mode and pick the first
 * free name 微安表N / 毫伏表N / 欧姆表N (or keep the current name).
 * Other types swap rows 1/2 by id, which no caller triggers. */
void vleYiBiao::radioChoice(int id)
{
    m_group.setButton(id);
    QString s;
    if (m_type == YB_WEIANBIAO) {
        m_label[1]->hide();
        m_edit[0]->hide();
        m_unit[0]->hide();
        m_label[2]->hide();
        m_edit[1]->hide();
        m_unit[1]->hide();
        int n;
        switch (id) {
        case 0:
            m_label[1]->show();
            m_edit[0]->show();
            m_unit[0]->show();
            for (n = 1; ; n++) {
                s = tr("\xce\xa2\xb0\xb2\xb1\xed") + QString::number(n);   /* 微安表 */
                if (!(s != FTO(just_obj_no).name) || !judge_name(s))
                    break;
            }
            break;
        case 1:
            m_label[2]->show();
            m_edit[1]->show();
            m_unit[1]->show();
            for (n = 1; ; n++) {
                s = tr("\xba\xc1\xb7\xfc\xb1\xed") + QString::number(n);   /* 毫伏表 */
                if (!(s != FTO(just_obj_no).name) || !judge_name(s))
                    break;
            }
            break;
        case 2:
            for (n = 1; ; n++) {
                s = tr("\xc5\xb7\xc4\xb7\xb1\xed") + QString::number(n);   /* 欧姆表 */
                if (!(s != FTO(just_obj_no).name) || !judge_name(s))
                    break;
            }
            break;
        default:
            return;
        }
        m_nameEdit->setText(s);
    } else {
        m_edit[id]->show();
        m_unit[id]->show();
        m_edit[id == 0]->hide();
        m_unit[id == 0]->hide();
    }
}

/* Vendor quirk: 数字伏特表 (5) also writes rows 1/2 of its one-row
 * table (signed test: types 0..3, 5, 6 and negatives get three rows;
 * types above 6 only .u). */
void vleYiBiao::nameChanged(const QString& s)
{
    if (m_type == YB_SHUZI_ANPEIBIAO) {
        m_table->setText(0, 1, s + tr(".i"));
    } else if (m_type <= YB_SHUZI_OUMUBIAO) {
        m_table->setText(0, 1, s + tr(".u"));
        m_table->setText(1, 1, s + tr(".i"));
        m_table->setText(2, 1, s + tr(".p"));
    } else {
        m_table->setText(0, 1, s + tr(".u"));
    }
}

/* Vendor quirk: 微安表 shows +232 in both 内阻 fields. */
void vleYiBiao::createData()
{
    switch (m_type) {
    case YB_ANPEIBIAO:
        m_nameEdit->setText(A063(just_obj_no).name);
        break;
    case YB_FUTEBIAO:
        m_nameEdit->setText(V315(just_obj_no).name);
        break;
    case YB_LINGMINDIANLIUJI:
        m_edit[0]->setText(QString::number(FTO(just_obj_no).d232, 'g', 6));
        if (fabs(FTO(just_obj_no).d256 - 0.01) < 1e-6)
            m_combo->setCurrentIndex(0);
        if (fabs(FTO(just_obj_no).d256 - 0.1) < 1e-6)
            m_combo->setCurrentIndex(1);
        if (fabs(FTO(just_obj_no).d256 - 1.0) < 1e-6)
            m_combo->setCurrentIndex(2);
        if (fabs(FTO(just_obj_no).d256 - 10.0) < 1e-6)
            m_combo->setCurrentIndex(3);
        if (fabs(FTO(just_obj_no).d256 - 100.0) < 1e-6)
            m_combo->setCurrentIndex(4);
        if (fabs(FTO(just_obj_no).d256 - 1000.0) < 1e-6)
            m_combo->setCurrentIndex(5);
        break;
    case YB_WEIANBIAO:
        m_edit[0]->setText(QString::number(FTO(just_obj_no).d232, 'g', 6));
        m_edit[1]->setText(QString::number(FTO(just_obj_no).d232, 'g', 6));
        switch ((int)FTO(just_obj_no).d256) {
        case 1:
            radioChoice(0);
            break;
        case 2:
            radioChoice(1);
            break;
        case 3:
            radioChoice(2);
            break;
        }
        break;
    default:
        break;
    }
    if (m_type > YB_FUTEBIAO && m_type != YB_WEIANBIAO)
        m_nameEdit->setText(FTO(just_obj_no).name);
    m_oldName = m_nameEdit->text();
    nameChanged(m_oldName);
}

/* Types 0..6 only (an unsigned range check in the vendor code). The
 * painter on the dialog is created and destroyed unused (vendor). */
vleYiBiao::vleYiBiao(YIBIAO_TYPE type, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true), m_type(type)
{
    setClientSize(320, 214);
    moveTo(0, 0);
    setCaptionIni();
    if ((uint)m_type < 7) {
        m_fontH = YI_FONT_HEIGHT;
        m_fontW = YI_FONT_WIDTH;
        m_dir = PICS_PATH + "obj/";
        m_ext = ".bmp";
        switch (m_type) {
        case YB_ANPEIBIAO:
        case YB_FUTEBIAO:
        case YB_LINGMINDIANLIUJI:
        case YB_WEIANBIAO:
            m_tab = new QTabWidget(client());
            m_tab->setFixedSize(clientWidth(), clientHeight() - 26);
            createAttr();
            createValue();
            break;
        case YB_SHUZI_ANPEIBIAO:
        case YB_SHUZI_FUTEBIAO:
        case YB_SHUZI_OUMUBIAO:
            createShuZi();
            break;
        }
        createData();
        m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());          /* 确定 */
        m_ok->setGeometry(clientWidth() / 8, clientHeight() - 26, m_fontW * 2, m_fontH + 6);
        m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());      /* 取消 */
        m_cancel->setGeometry(clientWidth() - clientWidth() / 3, m_ok->y(), m_fontW * 2, m_fontH + 6);
        connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
        connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject()));
        connect(m_nameEdit, SIGNAL(textChanged ( const QString & )),
                this, SLOT(nameChanged( const QString & )));
        QAccel* a = new QAccel(this);
        a->connectItem(a->insertItem(Qt::Key_Enter), this, SLOT(clieckOk()));
        a->connectItem(a->insertItem(Qt::Key_Escape), this, SLOT(reject()));
    }
}

