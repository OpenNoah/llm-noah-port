/* VLERelatedVarb. Reconstructed from the vendor VLE (TU
 * 0x4B1C10..0x4B37A0); see vlerelatedvarb.h and np1501 notes 16 §55.
 * Checked against the disassembly only; nothing in the gate run opens
 * it. */

#include "vlerelatedvarb.h"
#include "vlcolorlabel.h"
#include "vlallbl.h"       /* myallbl */
#include "vlfungraph.h"
#include <qlabel.h>
#include <qcombobox.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

/* The TU's static initialiser 0x4B3308 builds these four (.bss
 * 0x647C70..0x647C84). The picture directory and the colour are
 * unused. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QString s_curve("\xc7\xfa\xcf\xdf");              /* 曲线 */
static QString s_noVar("\xce\xde\xb1\xe4\xc1\xbf");      /* 无变量 */
static QColor  s_defColor(Qt::blue);

VLERelatedVarb::~VLERelatedVarb()
{
    for (int i = 0; i < 5; i++) {
        if (m_curveLabel[i]) {
            delete m_curveLabel[i];
            m_curveLabel[i] = 0;
        }
        if (m_color[i]) {
            delete m_color[i];
            m_color[i] = 0;
        }
        if (m_xLabel[i]) {
            delete m_xLabel[i];
            m_xLabel[i] = 0;
        }
        if (m_xCombo[i]) {
            delete m_xCombo[i];
            m_xCombo[i] = 0;
        }
        if (m_yLabel[i]) {
            delete m_yLabel[i];
            m_yLabel[i] = 0;
        }
        if (m_yCombo[i]) {
            delete m_yCombo[i];
            m_yCombo[i] = 0;
        }
    }
    if (m_unused) {
        delete m_unused;
        m_unused = 0;
    }
}

bool VLERelatedVarb::saveData()
{
    for (int i = 0; i < 5; i++) {
        FG.color[i] = m_color[i]->getColor().rgb();
        FG.xName[i] = m_xCombo[i]->currentText();
        FG.yName[i] = m_yCombo[i]->currentText();
    }
    return true;
}

void VLERelatedVarb::initUI()
{
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    m_unused = 0;
    int i;
    for (i = 0; i < 5; i++) {
        m_curveLabel[i] = new QLabel(tr(s_curve.toLatin1().constData()) + QString::number(i + 1) + ":", this);
        m_color[i] = new vlColorLabel(QColor(FG.color[i]), this);
        m_xLabel[i] = new QLabel(QString(" X:"), this);
        m_xCombo[i] = new QComboBox(this);
        m_yLabel[i] = new QLabel(QString(" Y:"), this);
        m_yCombo[i] = new QComboBox(this);
        m_xCombo[i]->setFocusPolicy(Qt::ClickFocus);
        m_yCombo[i]->setFocusPolicy(Qt::ClickFocus);
        m_xCombo[i]->addItem(tr(s_noVar.toLatin1().constData()));
        m_yCombo[i]->addItem(tr(s_noVar.toLatin1().constData()));
        for (int j = 0; j < myallbl.num; j++) {
            m_xCombo[i]->addItem(myallbl.b[j].name);
            m_yCombo[i]->addItem(myallbl.b[j].name);
        }
        int idx = myallbl.nametoindex(FG.xName[i]);
        if (idx >= 0)
            m_xCombo[i]->setCurrentIndex(idx + 1);
        idx = myallbl.nametoindex(FG.yName[i]);
        if (idx >= 0)
            m_yCombo[i]->setCurrentIndex(idx + 1);
    }
    for (i = 0; i < 3; i++) {
        int y = 22 + i * 48;
        m_curveLabel[i]->setGeometry(20, y, 40, 20);
        m_color[i]->setGeometry(60, y, 40, 20);
        m_xLabel[i]->setGeometry(100, y - 12, 25, 20);
        m_xCombo[i]->setGeometry(125, y - 12, 175, 20);
        m_yLabel[i]->setGeometry(100, y + 12, 25, 20);
        m_yCombo[i]->setGeometry(125, y + 12, 175, 20);
    }
    for (i = 3; i < 5; i++) {
        m_curveLabel[i]->hide();
        m_color[i]->hide();
        m_xLabel[i]->hide();
        m_xCombo[i]->hide();
        m_yLabel[i]->hide();
        m_yCombo[i]->hide();
    }
}

VLERelatedVarb::VLERelatedVarb(QWidget* parent)
    : QWidget(parent)
{
    initUI();
}

