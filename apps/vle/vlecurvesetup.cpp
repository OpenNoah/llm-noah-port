/* VLECurveSetup. Reconstructed from the vendor VLE (TU
 * 0x4B55F0..0x4B6690); see vlecurvesetup.h and np1501 notes 16 §55.
 * Checked against the disassembly only; nothing in the gate run opens
 * it. */

#include "vlecurvesetup.h"
#include "vlebaseattr.h"
#include "vlerelatedvarb.h"
#include <qtabwidget.h>
#include <qpushbutton.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

extern int fun_graph[960];   /* word 17: record 0 in use */

/* The TU's static initialiser 0x4B630C: the nk2public picture
 * directory at 0x647CA0, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLECurveSetup::saveData()
{
    if (m_baseAttr->saveData() && m_relVarb->saveData()) {
        fun_graph[17] = 1;
        accept();
    }
}

VLECurveSetup::~VLECurveSetup()
{
    if (m_baseAttr) {
        delete m_baseAttr;
        m_baseAttr = 0;
    }
    if (m_relVarb) {
        delete m_relVarb;
        m_relVarb = 0;
    }
    if (m_ok) {
        delete m_ok;
        m_ok = 0;
    }
    if (m_cancel) {
        delete m_cancel;
        m_cancel = 0;
    }
    if (m_tab) {
        delete m_tab;
        m_tab = 0;
    }
}

void VLECurveSetup::initUI()
{
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    setCaption(tr("\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf\xc9\xe8\xd6\xc3"));   /* 变量曲线设置 */
    setClientSize(320, 214);
    m_baseAttr = new VLEBaseAttr(this);
    m_relVarb = new VLERelatedVarb(this);
    m_tab = new QTabWidget(client());
    m_tab->setFixedSize(320, 190);
    m_tab->addTab(m_baseAttr, tr("\xbb\xf9\xb1\xbe\xca\xf4\xd0\xd4"));   /* 基本属性 */
    m_tab->addTab(m_relVarb, tr("\xb9\xd8\xc1\xaa\xb1\xe4\xc1\xbf"));    /* 关联变量 */
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());             /* 确定 */
    m_ok->setGeometry(160, 188, 60, 24);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());         /* 取消 */
    m_cancel->setGeometry(240, 188, 60, 24);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
}

VLECurveSetup::VLECurveSetup(QWidget* parent)
    : NK2Dialog(parent, "VLECurveSetup", 1, true)
{
    initUI();
}

