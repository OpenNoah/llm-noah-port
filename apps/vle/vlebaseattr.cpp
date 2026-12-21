/* VLEBaseAttr. Reconstructed from the vendor VLE (TU
 * 0x4B37A0..0x4B55F0); see vlebaseattr.h and np1501 notes 16 §55.
 * Checked against the disassembly only; nothing in the gate run opens
 * it. */

#include "vlebaseattr.h"
#include "vllineedit.h"
#include "vlcolorlabel.h"
#include "vlevarbcurve.h"
#include <qlabel.h>
#include <qcheckbox.h>
#include <qfontmetrics.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

/* fun_graph record 0 (vlecanvasview.cpp): the x/y scale doubles at +0
 * and +8, the origin floats at +24/+28, the background/line RGB at
 * words 8/9, the in-use flag at word 17 and "no background" at 20. */
extern int fun_graph[960];

#define FG_D(i) (*(double*)(void*)(fun_graph + (i)))
#define FG_F(i) (*(float*)(void*)(fun_graph + (i)))

/* The TU's static initialiser 0x4B3F80: the nk2public picture
 * directory at 0x647C90, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

VLEBaseAttr::~VLEBaseAttr()
{
    if (m_curve) {
        delete m_curve;
        m_curve = 0;
    }
    if (m_xScaleLabel) {
        delete m_xScaleLabel;
        m_xScaleLabel = 0;
    }
    if (m_yScaleLabel) {
        delete m_yScaleLabel;
        m_yScaleLabel = 0;
    }
    if (m_bgLabel) {
        delete m_bgLabel;
        m_bgLabel = 0;
    }
    if (m_lineLabel) {
        delete m_lineLabel;
        m_lineLabel = 0;
    }
    if (m_bgNullLabel) {
        delete m_bgNullLabel;
        m_bgNullLabel = 0;
    }
    if (m_xScale) {
        delete m_xScale;
        m_xScale = 0;
    }
    if (m_yScale) {
        delete m_yScale;
        m_yScale = 0;
    }
    if (m_bgColor) {
        delete m_bgColor;
        m_bgColor = 0;
    }
    if (m_lineColor) {
        delete m_lineColor;
        m_lineColor = 0;
    }
    if (m_bgNull) {
        delete m_bgNull;
        m_bgNull = 0;
    }
}

void VLEBaseAttr::procChkBgClicked()
{
    m_curve->setBgIsNull(m_bgNull->isChecked());
}

void VLEBaseAttr::yScaleChanged()
{
    QString s = m_yScale->text();
    bool ok;
    float f = s.toFloat(&ok);
    if (ok)
        m_curve->setYScale(f);
}

void VLEBaseAttr::xScaleChanged()
{
    QString s = m_xScale->text();
    bool ok;
    float f = s.toFloat(&ok);
    if (ok)
        m_curve->setXScale(f);
}

bool VLEBaseAttr::saveData()
{
    fun_graph[17] = 1;
    FG_D(0) = m_xScale->text().toFloat();
    FG_D(2) = m_yScale->text().toFloat();
    fun_graph[8] = m_bgColor->getColor().rgb();
    fun_graph[9] = m_lineColor->getColor().rgb();
    fun_graph[20] = m_bgNull->isChecked();
    FG_F(6) = m_curve->originX();
    FG_F(7) = m_curve->originY();
    return true;
}

void VLEBaseAttr::initUI()
{
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    m_xScaleLabel = new QLabel(tr("\xba\xe1\xd7\xf8\xb1\xea\xb1\xc8\xc0\xfd(\xd6\xb5/\xb8\xf1):"), this);   /* 横坐标比例(值/格): */
    m_yScaleLabel = new QLabel(tr("\xd7\xdd\xd7\xf8\xb1\xea\xb1\xc8\xc0\xfd(\xd6\xb5/\xb8\xf1):"), this);   /* 纵坐标比例(值/格): */
    m_bgLabel = new QLabel(tr("\xd7\xf8\xb1\xea\xb5\xd7\xc9\xab:"), this);                                  /* 坐标底色: */
    m_lineLabel = new QLabel(tr("\xd7\xf8\xb1\xea\xd6\xe1\xd1\xd5\xc9\xab:"), this);                        /* 坐标轴颜色: */
    m_bgNullLabel = new QLabel(tr("\xd7\xf8\xb1\xea\xb5\xd7\xc9\xab\xcd\xb8\xc3\xf7:"), this);              /* 坐标底色透明: */
    m_xScale = new VLLineEdit(QString::number(FG_D(0)), this);
    m_yScale = new VLLineEdit(QString::number(FG_D(2)), this);
    m_bgColor = new vlColorLabel(QColor(fun_graph[8]), this);
    m_lineColor = new vlColorLabel(QColor(fun_graph[9]), this);
    m_bgNull = new QCheckBox(this);
    m_bgNull->setChecked(fun_graph[20]);
    m_bgNullLabel->hide();
    m_bgNull->hide();
    QFontMetrics fm(font());
    int h = fm.height();
    int step = h + fm.height() / 2;
    int eh = fm.height();
    int y = 10;
    m_xScaleLabel->move(10, y);
    m_xScale->setGeometry(113, y + 8, 36, eh);
    y += step;
    m_yScaleLabel->move(10, y);
    m_yScale->setGeometry(113, y + 8, 36, eh);
    y += step;
    m_bgLabel->move(10, y);
    m_bgColor->setGeometry(113, y + 8, 36, eh);
    y += step;
    m_lineLabel->move(10, y);
    m_lineColor->setGeometry(113, y + 8, 36, eh);
    y += step;
    m_bgNullLabel->move(10, y);
    m_bgNull->move(113, y);
    m_curve = new VLEVarbCurve(this);
    m_curve->setGeometry(151, 8, 160, 130);
    connect(m_xScale, SIGNAL(textChanged(const QString &)), this, SLOT(xScaleChanged()));
    connect(m_yScale, SIGNAL(textChanged(const QString &)), this, SLOT(yScaleChanged()));
    connect(m_bgColor, SIGNAL(retrnColor(QColor)), m_curve, SLOT(setBackgroundColor(QColor)));
    connect(m_lineColor, SIGNAL(retrnColor(QColor)), m_curve, SLOT(setLineColor(QColor)));
    connect(m_bgNull, SIGNAL(clicked()), this, SLOT(procChkBgClicked()));
}

VLEBaseAttr::VLEBaseAttr(QWidget* parent)
    : QWidget(parent)
{
    initUI();
}

