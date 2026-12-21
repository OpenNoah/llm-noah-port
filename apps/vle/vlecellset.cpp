/* vleCellSet. Reconstructed from the vendor VLE (TU
 * 0x46E2A0..0x473D70); see vlecellset.h and np1501 notes 16 §70.
 * Checked against the disassembly only. */

#include "vlecellset.h"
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
#include <qpushbutton.h>
#include <qheader.h>
#include <qpainter.h>
#include <stdlib.h>        /* getenv */
#include "str32.h"
#include "vltr.h"

int judge_name(const QString&);   /* vlecanvasview.cpp */

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes. */
extern int fact_two_obj[15600];
extern int just_obj_no;
/* The fields this dialog touches (see vleqiegecilixian.cpp). */
struct DlgFtoRec { Str32 name; int w1[2]; int show; char p0[216]; double d232;
                double d240; char p1[8]; double d256; double d264; char p2[40]; };
#define FTO(i)      (((DlgFtoRec*)fact_two_obj)[i])

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleCellSet::~vleCellSet()
{
}

void vleCellSet::setCaptionIni()
{
    switch (m_type) {
    case CELL_GAN_1V5:
        setCaption(tr("1.5V \xb8\xc9\xb5\xe7\xb3\xd8"));            /* 1.5V 干电池 */
        break;
    case CELL_XU:
        setCaption(tr("\xd0\xee\xb5\xe7\xb3\xd8"));                 /* 蓄电池 */
        break;
    case CELL_9V:
        setCaption(tr("9V \xb5\xe7\xb3\xd8"));                      /* 9V 电池 */
        break;
    case CELL_WUXIAN:
        setCaption(tr("\xce\xde\xcf\xde\xb5\xe7\xd4\xb4"));         /* 无限电源 */
        break;
    case CELL_GAN_GROUP:
        setCaption(tr("\xb8\xc9\xb5\xe7\xb3\xd8\xd7\xe9"));         /* 干电池组 */
        break;
    case CELL_XU_GROUP:
        setCaption(tr("\xd0\xee\xb5\xe7\xb3\xd8\xd7\xe9"));         /* 蓄电池组 */
        break;
    default:
        setCaption(tr("\xb2\xbb\xc3\xf7\xb4\xb0\xcc\xe5"));         /* 不明窗体 */
        break;
    }
}

/* Validation order: name (non-empty, unused unless unchanged),
 * resistance (>= 0), the 无限电源 voltage (>= 0), the group cell count
 * (> 0). Each failure shows a warning, switches to the first tab and
 * focuses the field. */
void vleCellSet::clieckOk()
{
    bool ok = true;
    QString t;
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
    t = m_r->text();
    if (t.isEmpty()) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb5\xe7\xd7\xe8\xd6\xb5\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5"),   /* 电阻值不能为空 */
            QString(), QString(), QString(), 0, -1);
        m_tab->setCurrentIndex(0);
        m_r->setFocus();
        return;
    }
    double r = t.toDouble(&ok);
    if (!ok || r < 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb5\xe7\xd7\xe8\xd6\xb5\xb1\xd8\xd0\xeb\xce\xaa\xb4\xf3\xd3\xda\xbb\xf2\xb5\xc8\xd3\xda" "0\xb5\xc4\xca\xb5\xca\xfd"),
                                           /* 电阻值必须为大于或等于0的实数 */
            QString(), QString(), QString(), 0, -1);
        m_tab->setCurrentIndex(0);
        m_r->setFocus();
        return;
    }
    double v = 0.0;
    if (m_type == CELL_WUXIAN) {
        t = m_v->text();
        if (t.isEmpty()) {
            NK2MessageBox::warning(this, QString(""),
                tr("\xb5\xe7\xd1\xb9\xd6\xb5\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5"),   /* 电压值不能为空 */
                QString(), QString(), QString(), 0, -1);
            m_tab->setCurrentIndex(0);
            m_v->setFocus();
            return;
        }
        v = t.toDouble(&ok);
        if (!ok || v < 0.0) {
            NK2MessageBox::warning(this, QString(""),
                tr("\xb5\xe7\xd1\xb9\xd6\xb5\xb1\xd8\xd0\xeb\xce\xaa\xb4\xf3\xd3\xda\xbb\xf2\xb5\xc8\xd3\xda" "0\xb5\xc4\xca\xb5\xca\xfd"),
                                           /* 电压值必须为大于或等于0的实数 */
                QString(), QString(), QString(), 0, -1);
            m_tab->setCurrentIndex(0);
            m_v->setFocus();
            return;
        }
    }
    int n = 0;
    if (m_type == CELL_GAN_GROUP || m_type == CELL_XU_GROUP) {
        t = m_n->text();
        if (t.isEmpty()) {
            NK2MessageBox::warning(this, QString(""),
                tr("\xc7\xeb\xca\xe4\xc8\xeb\xd2\xbb\xb8\xf6\xb4\xf3\xd3\xda" "0\xb5\xc4\xd5\xfb\xca\xfd"),
                                           /* 请输入一个大于0的整数 */
                QString(), QString(), QString(), 0, -1);
            m_tab->setCurrentIndex(0);
            m_n->setFocus();
            return;
        }
        n = t.toInt(&ok);
        if (!ok || n <= 0) {
            NK2MessageBox::warning(this, QString(""),
                tr("\xc7\xeb\xca\xe4\xc8\xeb\xd2\xbb\xb8\xf6\xb4\xf3\xd3\xda" "0\xb5\xc4\xd5\xfb\xca\xfd"),
                                           /* 请输入一个大于0的整数 */
                QString(), QString(), QString(), 0, -1);
            m_tab->setCurrentIndex(0);
            m_n->setFocus();
            return;
        }
    }
    changeBlName(FTO(just_obj_no).name, name);
    FTO(just_obj_no).name = name;
    FTO(just_obj_no).show = m_show->isChecked();
    if (m_type < CELL_GAN_GROUP) {
        FTO(just_obj_no).d232 = r;
    } else {
        FTO(just_obj_no).d264 = r;
        FTO(just_obj_no).d256 = n;
        FTO(just_obj_no).d232 = r * n;
        if (m_type == CELL_XU_GROUP)
            FTO(just_obj_no).d240 = n * 2.0;
        else
            FTO(just_obj_no).d240 = n * 1.5;
    }
    if (m_type == CELL_WUXIAN)
        FTO(just_obj_no).d240 = v;
    accept();
}

void vleCellSet::keyPressEvent(QKeyEvent* e)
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

/* Vendor quirks: both branches choose the same 显示参数 text, and the
 * checkbox width uses that text's length. */
void vleCellSet::initCellOne()
{
    QString s;
    m_basePage = new QVBox(m_tab, 0, 0, true);
    QFrame* f = new QFrame(m_basePage);
    m_nameLabel = new QLabel(tr("\xc3\xfb\xb3\xc6:"), f);              /* 名称: */
    m_nameLabel->setGeometry(5, 5, m_fontW * 2, m_fontH);
    m_name = new QLineEdit(f);
    m_name->setGeometry(m_nameLabel->x() + m_nameLabel->width(), 5, 60, m_fontH + 4);
    m_name->setMaxLength(32);
    int y = m_fontH + 10;
    int dy;
    m_vLabel = new QLabel(tr("\xb5\xe7\xd1\xb9\xd6\xb5:"), f);         /* 电压值: */
    m_vLabel->setGeometry(5, y, m_fontW * 2, m_fontH);
    if (m_type == CELL_WUXIAN) {
        m_v = new VLLineEdit(f);
        m_v->setGeometry(m_vLabel->x() + m_vLabel->width(), y, 60, m_fontH + 4);
    }
    switch (m_type) {
    case CELL_GAN_1V5:
        s = tr(" 1.5 \xb7\xfc\xcc\xd8");                                /*  1.5 伏特 */
        break;
    case CELL_XU:
        s = tr("  2  \xb7\xfc\xcc\xd8");                                /*   2  伏特 */
        break;
    case CELL_9V:
        s = tr("  9  \xb7\xfc\xcc\xd8");                                /*   9  伏特 */
        break;
    case CELL_WUXIAN:
        s = tr("(\xb7\xfc\xcc\xd8)");                                   /* (伏特) */
        break;
    default:
        break;
    }
    m_vUnit = new QLabel(s, f);
    if (m_type == CELL_WUXIAN)
        m_vUnit->setGeometry(m_v->x() + m_v->width() + 5, y, 60, m_fontH);
    else
        m_vUnit->setGeometry(m_vLabel->x() + m_vLabel->width(), y, m_fontW * 4, m_fontH);
    dy = m_fontH + 5;
    y += dy;
    m_rLabel = new QLabel(tr("\xc4\xda\xd7\xe8:"), f);                 /* 内阻: */
    m_rLabel->setGeometry(5, y, m_fontW * 2, m_fontH);
    m_r = new VLLineEdit(f);
    m_r->setGeometry(m_rLabel->x() + m_rLabel->width(), y, 60, m_fontH + 4);
    m_rUnit = new QLabel(tr("(\xc5\xb7\xc4\xb7)"), f);                 /* (欧姆) */
    m_rUnit->setGeometry(m_r->x() + m_r->width() + 5, y, 60, m_fontH);
    dy = m_fontH + 10;
    y += dy;
    if (m_type == CELL_GAN_1V5)
        s = tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd");                    /* 显示参数 */
    else
        s = tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd");                    /* 显示参数 */
    m_show = new QCheckBox(s, f);
    m_show->setGeometry(5, y, s.length() * m_fontW, m_fontH);
    m_tab->addTab(m_basePage, tr("\xbb\xf9\xb1\xbe\xca\xf4\xd0\xd4"));  /* 基本属性 */
}

void vleCellSet::initValue()
{
    m_varPage = new QVBox(m_tab, 0, 0, true);
    QFrame* f = new QFrame(m_varPage);
    m_table = new NK2Table(3, 2, f);
    m_table->setLeftMargin(0);
    m_table->verticalHeader()->hide();
    m_table->setGeometry(0, 0, m_tab->width(), m_tab->height());
    m_table->setColumnWidth(0, m_table->width() / 5 * 2);
    m_table->setColumnWidth(1, m_table->width() / 5 * 3);
    m_table->horizontalHeader()->setLabel(0, tr("\xb1\xe4\xc1\xbf\xcb\xb5\xc3\xf7"));   /* 变量说明 */
    m_table->horizontalHeader()->setLabel(1, tr("\xb1\xe4\xc1\xbf\xc3\xfb"));           /* 变量名 */
    m_table->setSelectionMode(QTable::NoSelection);
    m_table->m_flag328 = 1;
    connect(m_table, SIGNAL(pressEnter ()), this, SLOT(clieckOk()));
    connect(m_table, SIGNAL(pressEsc ()), this, SLOT(reject()));
    m_tab->addTab(m_varPage, tr("\xb1\xe4\xc1\xbf\xc1\xd0\xb1\xed"));   /* 变量列表 */
    m_table->setText(0, 0, tr("\xb5\xe7\xd1\xb9"));                     /* 电压 */
    m_table->setText(1, 0, tr("\xb5\xe7\xc1\xf7"));                     /* 电流 */
    m_table->setText(2, 0, tr("\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca"));     /* 输出功率 */
}

/* Vendor quirk: the checkbox width uses the cell-count label's length. */
void vleCellSet::initCellGroup()
{
    QString s;
    m_basePage = new QVBox(m_tab, 0, 0, true);
    QFrame* f = new QFrame(m_basePage);
    m_nameLabel = new QLabel(tr("\xc3\xfb\xb3\xc6:"), f);              /* 名称: */
    m_nameLabel->setGeometry(5, 0, m_fontW * 2, m_fontH);
    m_name = new QLineEdit(f);
    m_name->setGeometry(m_nameLabel->x() + m_nameLabel->width(), 0, 60, m_fontH + 4);
    m_name->setMaxLength(32);
    int y = m_fontH + 8;
    int dy;
    m_vLabel = new QLabel(tr("\xb5\xa5\xbd\xda\xb5\xe7\xd1\xb9\xd6\xb5:"), f);   /* 单节电压值: */
    m_vLabel->setGeometry(5, y, m_fontW * 4, m_fontH);
    if (m_type == CELL_GAN_GROUP)
        s = tr(" 1.5 \xb7\xfc\xcc\xd8");                                /*  1.5 伏特 */
    else if (m_type == CELL_XU_GROUP)
        s = tr("  2  \xb7\xfc\xcc\xd8");                                /*   2  伏特 */
    m_vUnit = new QLabel(s, f);
    m_vUnit->setGeometry(m_vLabel->x() + m_vLabel->width(), y, m_fontW * 4, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    m_rLabel = new QLabel(tr("\xb5\xa5\xbd\xda\xc4\xda\xd7\xe8"), f);  /* 单节内阻 */
    m_rLabel->setGeometry(5, y, m_fontW * 3, m_fontH);
    m_r = new VLLineEdit(f);
    m_r->setGeometry(m_rLabel->x() + m_rLabel->width(), y, 60, m_fontH + 3);
    m_rUnit = new QLabel(tr("(\xc5\xb7\xc4\xb7)"), f);                 /* (欧姆) */
    m_rUnit->setGeometry(m_r->x() + m_r->width() + 5, y, 60, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    if (m_type == CELL_GAN_GROUP)
        s = tr("\xb5\xe7\xb3\xd8\xbd\xda\xca\xfd");                    /* 电池节数 */
    else if (m_type == CELL_XU_GROUP)
        s = tr("\xd0\xee\xb5\xe7\xb3\xd8\xbd\xda\xca\xfd");            /* 蓄电池节数 */
    m_nLabel = new QLabel(s, f);
    m_nLabel->setGeometry(5, y, m_fontW * 3, m_fontH);
    m_n = new VLLineEdit(f);
    m_n->setGeometry(m_nLabel->x() + m_nLabel->width(), y, 60, m_fontH + 3);
    m_n->setMaxLength(4);
    m_nUnit = new QLabel(tr("(\xbd\xda)"), f);                         /* (节) */
    m_nUnit->setGeometry(m_n->x() + m_n->width() + 5, y, 60, m_fontH);
    dy = m_fontH + 8;
    y += dy;
    m_show = new QCheckBox(tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd"), f); /* 显示参数 */
    m_show->setGeometry(5, y, s.length() * m_fontW, m_fontH);
    m_tab->addTab(m_basePage, tr("\xbb\xf9\xb1\xbe\xca\xf4\xd0\xd4"));  /* 基本属性 */
}

void vleCellSet::nameChanged(const QString& s)
{
    m_table->setText(0, 1, s + tr(".u"));
    m_table->setText(1, 1, s + tr(".i"));
    m_table->setText(2, 1, s + tr(".p"));
}

void vleCellSet::createData()
{
    m_name->setText(FTO(just_obj_no).name);
    if (m_type < CELL_GAN_GROUP) {
        m_r->setText(QString::number(FTO(just_obj_no).d232));
    } else {
        m_r->setText(QString::number(FTO(just_obj_no).d264));
        m_n->setText(QString::number(FTO(just_obj_no).d256));
    }
    if (m_type == CELL_WUXIAN)
        m_v->setText(QString::number(FTO(just_obj_no).d240));
    m_show->setChecked(FTO(just_obj_no).show != 0);
    m_oldName = m_name->text();
    nameChanged(m_oldName);
}

/* Types 0..5 only (an unsigned range check in the vendor code). */
vleCellSet::vleCellSet(CELLTYPE type, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true), m_type(type)
{
    setClientSize(192, 188);
    moveTo(80, 26);
    setCaptionIni();
    if ((uint)m_type < 6) {
        m_fontH = YI_FONT_HEIGHT;
        m_fontW = YI_FONT_WIDTH;
        m_tab = new QTabWidget(client());
        m_tab->setFixedSize(clientWidth(), clientHeight() - 26);
        if (m_type < CELL_GAN_GROUP)
            initCellOne();
        else
            initCellGroup();
        initValue();
        createData();
        m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());          /* 确定 */
        m_ok->setGeometry(clientWidth() / 8, m_tab->height() + 4, m_fontW * 2, m_fontH + 6);
        m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());      /* 取消 */
        m_cancel->setGeometry(clientWidth() - clientWidth() / 3, m_ok->y(), m_fontW * 2, m_fontH + 6);
        connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
        connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject()));
        connect(m_name, SIGNAL(textChanged ( const QString & )),
                this, SLOT(nameChanged( const QString & )));
    }
}

