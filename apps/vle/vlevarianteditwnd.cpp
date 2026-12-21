/* VLEVariantEditWnd. Reconstructed from the vendor VLE (TU
 * 0x4ACDE0..0x4AEFD0); see vlevarianteditwnd.h and np1501 notes 16
 * §54. Checked against the disassembly only; nothing in the gate run
 * opens it. */

#include "vlevarianteditwnd.h"
#include "nk2messagebox.h"
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qaccel.h>
#include <stdlib.h>   /* getenv */
#include "vltr.h"

/* The TU's static initialiser 0x4AECDC: the nk2public picture
 * directory at 0x647C50, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* .data.rel.ro 0x63C540, indexed by m_isNew. GBK. */
static const char* const s_editCaptions[] = {
    "\xd0\xde\xb8\xc4\xb1\xe4\xc1\xbf",     /* 修改变量 */
    "\xd0\xc2\xd4\xf6\xb1\xe4\xc1\xbf",     /* 新增变量 */
};

void VLEVariantEditWnd::procCancelClicked()
{
    reject();
}

void VLEVariantEditWnd::loadData()
{
    m_name->setText(m_bl->name);
    m_value->setText(m_bl->value);
    m_note->setText(m_bl->text);
}

bool VLEVariantEditWnd::saveData()
{
    if (m_name->text() == "" || m_name->text() == QString()) {
        NK2MessageBox::message("",
            tr("\xb1\xe4\xc1\xbf\xc3\xfb\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5"),   /* 变量名不能为空 */
            QString(), 0, 0);
        m_name->setFocus();
        return false;
    }
    /* While checking for a duplicate, the edited variable's own entry
     * is renamed so nametoindex skips it. */
    QString old;
    if (m_index != -1) {
        old = myallbl.b[m_index].name;
        myallbl.b[m_index].name = "##########";
    }
    if (myallbl.nametoindex(m_name->text()) != -1) {
        NK2MessageBox::message("",
            tr("\xb1\xe4\xc1\xbf\xc3\xfb\xd6\xd8\xb8\xb4"),                   /* 变量名重复 */
            QString(), 0, 0);
        if (m_index != -1)
            myallbl.b[m_index].name = old;
        m_name->setFocus();
        return false;
    }
    if (m_index != -1)
        myallbl.b[m_index].name = old;
    if (m_value->text() == "" || m_value->text() == QString()) {
        NK2MessageBox::message("",
            tr("\xb3\xf5\xca\xbc\xd6\xb5\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5"),   /* 初始值不能为空 */
            QString(), 0, 0);
    } else {
        bool ok;
        float f = m_value->text().toFloat(&ok);
        if (!ok) {
            NK2MessageBox::message("",
                tr("\xb3\xf5\xca\xbc\xd6\xb5\xce\xde\xd0\xa7"),               /* 初始值无效 */
                QString(), 0, 0);
        } else if (m_bl->i4 != 0 && f < 0) {
            NK2MessageBox::message("",
                tr("\xb3\xf5\xca\xbc\xd6\xb5\xb1\xd8\xd0\xeb\xb2\xbb\xd0\xa1\xd3\xda" "0"),
                                         /* 初始值必须不小于0 */
                QString(), 0, 0);
        } else {
            m_bl->name = m_name->text();
            m_bl->value = m_value->text();
            m_bl->text = m_note->text();
            return true;
        }
    }
    m_value->setFocus();
    return false;
}

void VLEVariantEditWnd::procOkClicked()
{
    if (!saveData())
        return;
    accept();
}

void VLEVariantEditWnd::initUI()
{
    setCaption(tr(s_editCaptions[m_isNew]));
    setClientSize(240, 130);
    moveTo(40, 15);
    QLabel* nameLabel = new QLabel(tr("\xc3\xfb\xb3\xc6:"), client());            /* 名称: */
    QLabel* valueLabel = new QLabel(tr("\xb3\xf5\xca\xbc\xd6\xb5:"), client());   /* 初始值: */
    QLabel* noteLabel = new QLabel(tr("\xcb\xb5\xc3\xf7:"), client());            /* 说明: */
    m_name = new QLineEdit(this);
    m_value = new QLineEdit(this);
    m_note = new QLineEdit(this);
    nameLabel->setGeometry(10, 5, 55, 26);
    m_name->setGeometry(67, 5, 100, 26);
    valueLabel->setGeometry(10, 35, 55, 26);
    m_value->setGeometry(67, 35, 60, 26);
    noteLabel->setGeometry(10, 65, 55, 26);
    m_note->setGeometry(67, 65, 160, 26);
    QPushButton* ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());       /* 确定 */
    QPushButton* cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());   /* 取消 */
    ok->setGeometry(50, 98, 60, 24);
    cancel->setGeometry(130, 98, 60, 24);
    connect(ok, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    connect(cancel, SIGNAL(clicked()), this, SLOT(procCancelClicked()));
    if (m_index != -1 && m_bl->i4 != 0)
        m_name->setReadOnly(true);
    QAccel* a = new QAccel(this);
    a->connectItem(a->insertItem(Qt::Key_Enter), this, SLOT(procOkClicked()));
}

VLEVariantEditWnd::VLEVariantEditWnd(int index, bl* b, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true), m_bl(b)
{
    if (index == -1)
        m_isNew = 1;
    else
        m_isNew = 0;
    m_index = index;
    initUI();
    loadData();
}

bool VLEVariantEditWnd::add(int index, bl* b, QWidget* parent)
{
    VLEVariantEditWnd w(index, b, parent, "VLEVariantEditWnd");
    return w.exec() == 1;
}

bool VLEVariantEditWnd::edit(int index, bl* b, QWidget* parent)
{
    VLEVariantEditWnd w(index, b, parent, "VLEVariantEditWnd");
    return w.exec() == 1;
}

