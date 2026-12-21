/* VLEVariantWnd and VLEVariantItem. Reconstructed from the vendor VLE
 * (TU 0x4A8A78..0x4ACDE0); see vlevariantwnd.h and np1501 notes 16
 * §54. Checked against the disassembly only; nothing in the gate run
 * opens it. */

#include "vlevariantwnd.h"
#include "vlevarianteditwnd.h" /* VLEVariantEditWnd::add/edit */
QPixmap vleLoadPixmap(const QString&);   /* vlfree.cpp */
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include <qheader.h>
#include <qpushbutton.h>
#include <qaccel.h>
#include <stdlib.h>           /* getenv */
#include "vltr.h"

/* The TU's static initialiser 0x4A95E8 (via 0x4A989C/0x4A98BC): the
 * nk2public picture directory at 0x647C40, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* .data.rel.ro 0x63C514..0x63C540 and .rodata 0x5CEDB8. GBK. */
static const char* const s_btnIcons[] = { "add", "edit", "delete" };
static const char* const s_btnTips[] = {
    "\xcc\xed\xbc\xd3",                             /* 添加 */
    "\xb1\xe0\xbc\xad",                             /* 编辑 */
    "\xc9\xbe\xb3\xfd",                             /* 删除 */
};
static const char* const s_captions[] = {
    "\xb1\xe4\xc1\xbf\xb1\xe0\xbc\xad\xc6\xf7",     /* 变量编辑器 */
    "\xb1\xe4\xc1\xbf\xd1\xa1\xd4\xf1\xc6\xf7",     /* 变量选择器 */
};
static const char* const s_columns[] = {
    "\xc3\xfb\xb3\xc6",                             /* 名称 */
    "\xb3\xf5\xca\xbc\xd6\xb5",                     /* 初始值 */
    "\xcb\xb5\xc3\xf7",                             /* 说明 */
};
static const int s_widths[] = { 105, 56, 155 };

void VLEVariantWnd::closeEvent(QCloseEvent* e)
{
    NK2Dialog::closeEvent(e);
}

void VLEVariantWnd::procTitleButtonClicked()
{
    qDebug("%s", "procTitleButtonClicked");
    /* The vendor calls through a constant pointer-to-member table in
     * .data.rel.ro (0x63C958: New, Edit, Del), as VLFileBrowser and
     * VLEProgramWnd do. */
    static void (VLEVariantWnd::* const fn[3])() = {
        &VLEVariantWnd::procNewClicked,
        &VLEVariantWnd::procEditClicked,
        &VLEVariantWnd::procDelClicked,
    };
    for (int i = 0; i < 3; i++) {
        if (sender() == (QObject*)m_buttons[i]) {
            (this->*fn[i])();
            return;
        }
    }
}

void VLEVariantWnd::procCancelClicked()
{
    qDebug("%s", "procCancelClicked");
    reject();
}

void VLEVariantItem::setVarNote(QString& s)
{
    m_bl->text = s;
    setText(2, m_bl->text);
}

void VLEVariantItem::setVarInitValue(QString& s)
{
    m_bl->s64 = s;
    m_bl->value = m_bl->s64;
    setText(1, m_bl->value);
}

void VLEVariantItem::setVarName(QString& s)
{
    m_bl->name = s;
    setText(0, m_bl->name);
}

void VLEVariantItem::setVariant(bl* b)
{
    m_bl = b;
    setText(0, b->name);
    if (m_bl->name == "t")
        setText(1, m_bl->s64);
    else
        setText(1, m_bl->value);
    setText(2, m_bl->text);
}

VLEVariantWnd::~VLEVariantWnd()
{
    for (int i = 0; i < 3; i++) {
        if (m_buttons[i]) {
            delete m_buttons[i];
            m_buttons[i] = 0;
        }
    }
}

VLEVariantItem::~VLEVariantItem()
{
}

VLEVariantItem::VLEVariantItem(bl* b, int index, QListView* parent, QListViewItem* after)
    : QListViewItem(parent, after)
{
    setVariant(b);
    m_index = index;
}

void VLEVariantWnd::loadData()
{
    /* The vendor calls m_list->setCurrentItem even when m_list is 0. */
    if (m_list) {
        m_list->clear();
        VLEVariantItem* prev = 0;
        for (int i = 0; i < myallbl.num; i++)
            prev = new VLEVariantItem(&myallbl.b[i], i, m_list, prev);
    }
    m_list->setCurrentItem(m_list->firstChild());
}

VLEVariantItem::VLEVariantItem(bl* b, int index, QListView* parent)
    : QListViewItem(parent)
{
    setVariant(b);
    m_index = index;
}

void VLEVariantWnd::procOkClicked()
{
    qDebug("%s", "procOkClicked");
    if (!m_list->currentItem()) {
        m_selected = 0;
        accept();
        return;
    }
    m_selected = ((VLEVariantItem*)m_list->currentItem())->m_bl;
    accept();
}

void VLEVariantWnd::initTitleWidgets()
{
    QString normal;
    QString clicked;
    QString gray;
    for (int i = 0; i < 3; i++) {
        normal = clicked = gray = s_btnIcons[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_buttons[i] = new NK2SkinButton(customBar(),
                                         vleLoadPixmap(normal),
                                         vleLoadPixmap(clicked),
                                         vleLoadPixmap(gray),
                                         tr(s_btnTips[i]));
        connect(m_buttons[i], SIGNAL(clicked()),
                this, SLOT(procTitleButtonClicked()));
    }
}

void VLEVariantWnd::initUI()
{
    setCaption(tr(s_captions[m_selectMode]));
    setClientSize(320, 214);
    initTitleWidgets();
    m_list = new QListView(client());
    m_list->setGeometry(0, 0, 320, 214 - m_selectMode * 28);
    m_list->header()->setMovingEnabled(false);
    m_list->header()->setResizeEnabled(false);
    m_list->header()->setClickEnabled(false);
    m_list->setSorting(-1, false);
    m_list->setAllColumnsShowFocus(true);
    m_list->setHScrollBarMode(0);
    for (int i = 0; i < 3; i++)
        m_list->addColumn(tr(s_columns[i]), s_widths[i]);
    if (m_selectMode) {
        QPushButton* ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), client());      /* 确定 */
        QPushButton* cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), client());  /* 取消 */
        ok->setGeometry(80, 188, 60, 24);
        cancel->setGeometry(180, 188, 60, 24);
        connect(ok, SIGNAL(clicked()), this, SLOT(procOkClicked()));
        connect(cancel, SIGNAL(clicked()), this, SLOT(procCancelClicked()));
        QAccel* a = new QAccel(this);
        a->connectItem(a->insertItem(Qt::Key_Enter), this, SLOT(procOkClicked()));
        a->connectItem(a->insertItem(Qt::Key_Escape), this, SLOT(reject()));
    } else {
        QAccel* a = new QAccel(this);
        a->connectItem(a->insertItem(Qt::Key_Enter), this, SLOT(procEditClicked()));
        a->connectItem(a->insertItem(Qt::Key_Escape), this, SLOT(reject()));
    }
}

VLEVariantWnd::VLEVariantWnd(char selectMode, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true)
{
    if (selectMode == 0)
        m_selectMode = 0;
    else
        m_selectMode = 1;
    m_selected = 0;
    initUI();
    m_changed = false;
    loadData();
}

bool VLEVariantWnd::select(bl** out, QWidget* parent)
{
    VLEVariantWnd w(1, parent, "VLEVariantWnd");
    if (w.exec() == 1) {
        *out = w.m_selected;
        if (w.m_selected)
            return true;
    }
    return false;
}

bool VLEVariantWnd::show(QWidget* parent)
{
    VLEVariantWnd w(0, parent, "VLEVariantWnd");
    w.exec();
    return w.m_changed;
}

void VLEVariantWnd::procDelClicked()
{
    qDebug("%s", "procDelClicked");
    VLEVariantItem* it = (VLEVariantItem*)m_list->currentItem();
    if (!it)
        return;
    if (it->m_bl->name == "t") {
        NK2MessageBox::message("",
            tr("\xa1\xb0t\xa1\xb1\xb1\xe4\xc1\xbf\xb2\xbb\xc4\xdc\xc9\xbe\xb3\xfd"),  /* “t”变量不能删除 */
            QString(), 0, 0);
    } else if (it->m_bl->i4 != 0) {
        NK2MessageBox::message("",
            tr("\xcf\xb5\xcd\xb3\xb1\xe4\xc1\xbf\xb2\xbb\xc4\xdc\xc9\xbe\xb3\xfd"),  /* 系统变量不能删除 */
            QString(), 0, 0);
    } else {
        if (!NK2MessageBox::query("",
                tr("\xc8\xb7\xb6\xa8\xd2\xaa\xc9\xbe\xb3\xfd\xcb\xf9\xd1\xa1\xb5\xc4\xb1\xe4\xc1\xbf\xc2\xf0\xa3\xbf"),
                                         /* 确定要删除所选的变量吗？ */
                tr("\xca\xc7"), tr("\xb7\xf1"), this, 0))   /* 是 否 */
            return;
        /* The vendor copies the name and never uses the copy. */
        QString name;
        name = it->m_bl->name;
        myallbl.deletebl(it->m_index);
        loadData();
        m_changed = true;
    }
}

/* procNewClicked is defined before procEditClicked (the vendor emits
 * them the other way round). With procEditClicked first, its stores to
 * the int fields of a local bl change how GCC 4.1 compiles the inlined
 * bl() constructor in every later function of this file, so
 * procNewClicked no longer matched. In this order both are identical. */
void VLEVariantWnd::procNewClicked()
{
    qDebug("%s", "procNewClicked");
    bl b;
    if (VLEVariantEditWnd::add(-1, &b, this)) {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].i4 = 0;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s64 = b.value;
        myallbl.b[myallbl.num - 1].value = b.value;
        myallbl.b[myallbl.num - 1].name = b.name;
        myallbl.b[myallbl.num - 1].text = b.text;
        loadData();
        m_changed = true;
    }
}

void VLEVariantWnd::procEditClicked()
{
    qDebug("%s", "procEditClicked");
    VLEVariantItem* it = (VLEVariantItem*)m_list->currentItem();
    if (!it)
        return;
    if (it->m_bl->i4 != 0) {
        NK2MessageBox::message("",
            tr("\xcf\xb5\xcd\xb3\xb1\xe4\xc1\xbf\xb2\xbb\xc4\xdc\xb1\xbb\xd0\xde\xb8\xc4"),  /* 系统变量不能被修改 */
            QString(), 0, 0);
    } else if (it->m_bl->name == "t") {
        NK2MessageBox::message("",
            tr("\xa1\xb0t\xa1\xb1\xb1\xe4\xc1\xbf\xb2\xbb\xc4\xdc\xb1\xbb\xd0\xde\xb8\xc4"),  /* “t”变量不能被修改 */
            QString(), 0, 0);
    } else {
        bl b;
        /* member by member: the vendor re-reads it->m_bl after each
         * QString assignment */
        b.i0 = it->m_bl->i0;   b.i4 = it->m_bl->i4;   b.i8 = it->m_bl->i8;
        b.i12 = it->m_bl->i12; b.i16 = it->m_bl->i16; b.i20 = it->m_bl->i20;
        b.i24 = it->m_bl->i24; b.i28 = it->m_bl->i28; b.i32 = it->m_bl->i32;
        b.i36 = it->m_bl->i36;
        b.s40 = it->m_bl->s40;
        b.s44 = it->m_bl->s44;
        b.s48 = it->m_bl->s48;
        b.name = it->m_bl->name;
        b.text = it->m_bl->text;
        b.value = it->m_bl->value;
        b.s64 = it->m_bl->s64;
        if (VLEVariantEditWnd::edit(it->m_index, &b, this)) {
            it->setVarName(b.name);
            it->setVarInitValue(b.value);
            it->setVarNote(b.text);
            m_changed = true;
        }
    }
}

