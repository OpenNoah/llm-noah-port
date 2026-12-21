/* vleBaoXianSi. Reconstructed from the vendor VLE (TU
 * 0x4962B0..0x497FC0); see vlebaoxiansi.h and np1501 notes 16 §61.
 * Checked against the disassembly only. */

#include "vlebaoxiansi.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qlabel.h>
#include <qcheckbox.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes. +12 is the
 * show-parameters flag, +248 the fuse's maximum current (double). */
extern int fact_two_obj[15600];
extern int just_obj_no;
#define FTO(i)       ((char*)fact_two_obj + (i) * 312)
#define FTO_SHOW(i)  (*(int*)(FTO(i) + 12))
#define FTO_AMP(i)   (*(double*)(FTO(i) + 248))

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleBaoXianSi::~vleBaoXianSi()
{
}

void vleBaoXianSi::clieckOk()
{
    bool ok = true;
    double d = m_current->text().toDouble(&ok);
    if (!ok || d <= 0.0) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xb1\xa3\xcf\xd5\xcb\xbf\xb5\xc4\xd7\xee\xb4\xf3\xb5\xe7\xc1\xf7\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfd\xca\xb5\xca\xfd"),
                                           /* 保险丝的最大电流必须是正实数 */
            QString(), QString(), QString(), 0, -1);
        m_current->setFocus();
        return;
    }
    FTO_AMP(just_obj_no) = d;
    FTO_SHOW(just_obj_no) = m_show->isChecked();
    accept();
}

void vleBaoXianSi::keyPressEvent(QKeyEvent* e)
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
    }
}

/* The painter on the dialog is created and destroyed unused (vendor). */
vleBaoXianSi::vleBaoXianSi(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true)
{
    setGeometry(80, 78, 160, 107);
    setCaption(tr("\xb1\xa3\xcf\xd5\xcb\xbf"));                        /* 保险丝 */
    m_fontH = YI_FONT_HEIGHT;
    m_fontW = YI_FONT_WIDTH;
    m_label = new QLabel(tr("\xd7\xee\xb4\xf3\xb5\xe7\xc1\xf7:"), client());  /* 最大电流: */
    m_label->setGeometry(10, 15, m_fontW * 3, m_fontH);
    m_current = new VLLineEdit(QString::number(FTO_AMP(just_obj_no)), client());
    m_current->setGeometry(m_label->x() + m_label->width() + 4, 15,
                           m_fontW * 2, m_fontH + 4);
    m_unitLabel = new QLabel(tr("(\xb0\xb2\xc5\xe0)"), client());           /* (安培) */
    m_unitLabel->setGeometry(m_current->x() + m_current->width() + 4, 15,
                             m_fontW * 2, m_fontH);
    int y = m_fontH + 31;
    m_show = new QCheckBox(tr("\xcf\xd4\xca\xbe\xb2\xce\xca\xfd"), client());  /* 显示参数 */
    m_show->setGeometry(20, y, m_fontW * 4, m_fontH);
    m_show->setChecked(FTO_SHOW(just_obj_no));
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());              /* 确定 */
    m_ok->setGeometry(clientWidth() / 8, clientHeight() - 26, m_fontW * 2, m_fontH + 6);
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());          /* 取消 */
    m_cancel->setGeometry(clientWidth() - clientWidth() / 3, m_ok->y(), m_fontW * 2, m_fontH + 6);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject()));
}

