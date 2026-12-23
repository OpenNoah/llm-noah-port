/* nk2tabbar.cpp -- NK2TabBar. The vendor map (function addresses,
 * field offsets) is in nk2tabbar.h.
 *
 * The vendor compiled NK2TabBar (0x4588B8..0x45D178, ending with its
 * QMap<long,NK2TabItem*> instances and thunks), NK2TabButton
 * (nk2tabbutton.cpp) and NK2TabItem (nk2tabitem.cpp) as three units,
 * each ending with its own template instances and thunks. The split
 * follows that layout; on its own it changes no generated code. */

#include "nk2tabbar.h"
#include <qevent.h>
#include <qpainter.h>   /* QPainter — NK2TabButton::drawButton (round 8al) */
#include <qfont.h>      /* QFont — NK2TabItem::paintEvent (round 8eR) */

extern QPixmap nk2LoadPixmap(const QString&);
    /* nk2messagebox.cpp @0x5222f0-family — PICS_PATH + name + ".png"
     * (the png→bmp chain, 8r note) */

/* ------------------------------------------------------------------ */
/* NK2TabBar                                                           */

NK2TabBar::NK2TabBar(bool b1, bool b2, QWidget* parent, const char* name)
    : QWidget(parent, name, WResizeNoErase)
{
    /* vendor @0x459020 (2384 B). The QWidget base gets flags
     * 0x100000 = WResizeNoErase (lui a3,0x10 @0x459070). The field
     * stores are at 0x459124..0x45918c; the +172 QString is the null
     * string (shared_null ref++ @0x459110..0x459174). */
    m_x212 = 0;                 /* +212 */
    m_b160 = true;              /* +160 */
    m_b161 = true;              /* +161 */
    m_b163 = b2;                /* +163 — C1 arg 3 */
    m_b162 = b1;                /* +162 — C1 arg 2 */
    m_btnW184 = 63;             /* +184 */
    m_btnH188 = 25;             /* +188 */
    m_gate168 = 4;              /* +168 */
    m_x176 = 0;                 /* +176 */
    m_x180 = 0;                 /* +180 */
    m_x164 = 1;                 /* +164 */
    m_count208 = 0;             /* +208 */
    m_edge192 = 0;              /* +192 */
    m_cur240 = 0;               /* +240 */
    m_map.clear();              /* 0x459190..0x4593a4: QMap::clear()
                                 * inlined. count == 1 runs the
                                 * recursive QMapPrivate::clear;
                                 * otherwise (0x459570) deref and a
                                 * new QMapPrivate. A new map is
                                 * empty, so either way this is a
                                 * no-op. */

    initUI();                   /* 0x4593a8 */

    /* @0x4593b8..0x4593e8: +216 = (-1, 0); +224 = (31, 0) with the
     * init values (m_x180 is its y). The +216/+224/+232
     * QPoint members start at (0, 0) from their default ctors. */
    m_pt216 = QPoint(-1, 0);
    m_pt224 = QPoint(m_x176 + 30 + m_x164, m_x180);
    if (m_b162)
        m_left200->reparent(this, 0, m_pt216, TRUE);
                                 /* 0x4593ec..0x459408, vtable slot 57
                                  * = QWidget::reparent */

    m_scroll204 = new QScrollView(this, "scroll", 2064);
                                 /* 0x459418..0x459448; 2064 =
                                  * WStyle_Tool|WStyle_Customize */
    m_scroll204->setVScrollBarMode(QScrollView::AlwaysOff);
                                 /* 0x459454, vtable slot 113 */
    m_scroll204->setHScrollBarMode(QScrollView::AlwaysOff);
                                 /* 0x459474, vtable slot 114 */
    m_scroll204->setResizePolicy(QScrollView::Manual);
                                 /* 0x459494, vtable slot 110 */
    m_pt232 = QPoint((m_btnW184 + 1 + m_x164) * m_gate168
                     + m_pt224.x(), 0);
                                 /* 0x4594a4..0x4594dc, on both paths
                                  * (the +232 store is in the beqz
                                  * delay slot): (291, 0) with the init
                                  * values. reNew puts the right
                                  * button there. */
    if (m_b163) {
        /* horizontal strip: 259 x 29 */
        m_scroll204->setFixedWidth((m_x164 + m_btnW184) * m_gate168
                                   + m_x164 + 2);
                                 /* 0x4594e0..0x4594f8 */
        m_scroll204->setFixedHeight(m_btnH188 + 4);
                                 /* 0x459504..0x459514 */
    } else {
        /* vertical: the same sum becomes the height, 259 tall by
         * 65 wide (0x459760..0x459794) */
        m_scroll204->setFixedHeight((m_x164 + m_btnW184) * m_gate168
                                    + m_x164 + 2);
        m_scroll204->setFixedWidth(m_btnW184 + 2);
    }
    m_scroll204->reparent(this, 0, m_pt224, TRUE);
                                 /* 0x459518-0x459534 — the merge */
}

void NK2TabBar::initUI()
{
    /* vendor @0x458a34 (1516 B) — round 8ak: the two arrow buttons
     * (NK2TabButton, the vendor new(188)) + the connects. The
     * '2clicked()' = SIGNAL(clicked()) — QButton's signal; the
     * '1left/rightbtnClicked()' = the SLOTs (SLOT="1", SIGNAL="2" —
     * qobjectdefs.h:102-104 — the summary's earlier note had them
     * swapped). The three names per button @0x5ccfb4-0x5cd010. */
    m_left200 = new NK2TabButton(QString("nk2tableft"),
                                 QString("nk2tableft_clk"),
                                 QString("nk2tableft_gry"), this, 0);
                                 /* 0x458ac0-0x458b08 ([this+200]) */
    connect(m_left200, SIGNAL(clicked()), this, SLOT(leftbtnClicked()));
                                 /* 0x458be0-0x458bf0 */
    m_right196 = new NK2TabButton(QString("nk2tabright"),
                                  QString("nk2tabright_clk"),
                                  QString("nk2tabright_gry"), this, 0);
                                 /* 0x458c54-0x458c9c ([this+196]) */
    connect(m_right196, SIGNAL(clicked()), this, SLOT(rightbtnClicked()));
                                 /* 0x458d70-0x458d84 */
}


NK2TabBar::~NK2TabBar()
{
    /* vendor D1 @0x45a2c0 (1460 B) / D0 @0x45a874 (1436 B) — round
     * 8ao DECODED: the vtable reset; the QString@172 release
     * (deleteSelf @0x45a350); the QMap teardown (the ref-- guard
     * @0x45a36c-0x45a380, the QMapPrivate::clear recursive node
     * free @0x45a438-0x45a594, the priv free); QWidget D2
     * @0x45a5a4 — which destroys the CHILDREN (the two NK2TabButton
     * arrows + the QScrollView; the items live under the scrollview
     * viewport via addChild — the whole widget tree goes with it);
     * operator delete @0x45a5bc. ALL automatic in C++ (the members +
     * the QObject children) — the empty body stands. */
}

int NK2TabBar::count()
{
    return m_count208;   /* vendor @0x4588b8: `lw v0,208(a0)` — NON-const
                            (the 8eR fix: the 8k `const` mangled ours
                            `_ZNK...` — a mismatch vs the vendor's
                            `_ZN9NK2TabBar5countEv`) */
}

void NK2TabBar::insertItem(NK2TabItem* item)
{
    /* vendor @0x4589dc (88 B): v1 = [this+208]; [this+208] = v1+1
     * (0x4589f8-0x458a08); map[v1] = item (0x4589fc-0x458a20 — the
     * operator[] + the sw s0,0(v0)). */
    long key = m_count208;
    m_count208 = key + 1;
    m_map[key] = item;
}

void NK2TabBar::setCurrentItem(int item)
{
    /* vendor @0x4588fc (196 B): the old cur ([this+240]) is the first
     * operator[] key (the delay-slot store @0x458940); map[old]
     * → setActive(FALSE) (0x458948-0x458958 — the [v0] deref loads
     * the item from the map value slot); map[item] → setActive(TRUE)
     * (0x458960-0x458988 — a missing key creates a NULL entry → the
     * vendor null-derefs — quirk, same shape here); cur = item
     * (0x458998); then the TAIL selected(item) via [0x645e20]
     * (0x45899c-0x4589a0 — NK2TabBar::selected @0x5b2774). */
    m_map[m_cur240]->setActive(false);
    m_map[item]->setActive(true);
    m_cur240 = item;
    selected(item);
}

void NK2TabBar::appendItem(QString& text)
{
    /* vendor @0x45c1b0 (672 B): the count() call FIRST (0x45c1e0 —
     * the result DROPPED by the vendor binary); the two class-name
     * QStrings 'nk2tabitem' @0x5cd064 / 'nk2tabitem_clk' @0x5cd070;
     * the new(160) @0x45c234; the C1 with (text, s2, &str44, &str40,
     * 0, 0, 0) — s2 = the v0 leftover of the QString C1. ARTIFACT:
     * the vendor libqte's sret QString ctors return the new
     * QStringData* in v0 (NOT the dest — verified at libqte 0x13e934's
     * epilogue), so the vendor's int arg = the QStringData* of
     * 'nk2tabitem' — a heap pointer as the id; the source intent was
     * plainly count() (the call exists precisely for it). The id's
     * only consumer = the clicked(int) emit (0x45df78) — the wiring
     * pending the initUI round. We pass count() (documented
     * deviation — the vendor value is an unpredictable heap pointer).
     * Then insertItem (0x45c30c) + reNew (0x45c324). */
    NK2TabItem* item = new NK2TabItem(text, count(),
                                      QString("nk2tabitem"),
                                      QString("nk2tabitem_clk"),
                                      0, 0, 0);
    insertItem(item);
    reNew();
}

void NK2TabBar::reNew()
{
    /* vendor @0x45b3ac (2656 B). Each begin()/end() call on the
     * non-const map inlines QMap::detach() (the ref>1 copy blocks with
     * operator new and QMapPrivate::copy); the ++it calls inline the
     * in-order successor walk.
     *
     * 1. Edge buttons via vtable slot 15 (QWidget::setEnabled): left
     *    disabled when cur == 0, right disabled when cur >= count-1.
     * 2. Disconnect clicked(int) from every item, setting m_x212 to
     *    each in turn (0x45b5b0..0x45b7ec).
     * 3. Restart at begin() and step m_edge192 times (0x45b954..
     *    0x45b9a4). There is no end() check, so a value past the end
     *    wraps through the header node (vendor behaviour, kept).
     *    i = 0 is set in the blez delay slot @0x45b964, so it runs on
     *    both paths.
     * 4. From there on, connect clicked(int), set m_x212 and add the
     *    item to the scroll view at x = i * (m_btnW184 + m_x164)
     *    (vtable slot 111, QScrollView::addChild). The items before
     *    the window stay disconnected.
     * 5. m_right196->reparent(this, 0, m_pt232, TRUE), then update()
     *    as a tail call. */
    if (m_cur240 == 0)
        m_left200->setEnabled(false);
    else
        m_left200->setEnabled(true);
    if (m_cur240 >= m_count208 - 1)
        m_right196->setEnabled(false);
    else
        m_right196->setEnabled(true);

    QMap<long, NK2TabItem*>::Iterator it;
    int i;
    for (it = m_map.begin(); it != m_map.end(); ++it) {
        m_x212 = *it;
        disconnect(m_x212, SIGNAL(clicked(int)),
                   this, SLOT(selectionChanged(int)));
    }

    it = m_map.begin();
    for (i = 0; i < m_edge192; i++)
        ++it;

    for (i = 0; it != m_map.end(); ++it, i++) {
        m_x212 = *it;
        connect(m_x212, SIGNAL(clicked(int)),
                this, SLOT(selectionChanged(int)));
        m_scroll204->addChild(m_x212, i * (m_btnW184 + m_x164), 0);
    }

    m_right196->reparent(this, 0, m_pt232, TRUE);
    update();
}

void NK2TabBar::leftbtnClicked()
{
    /* vendor @0x45c194 (28 B): the tail leftKeyPress via [0x644f04]
     * (the direct internal value). */
    leftKeyPress();
}

void NK2TabBar::rightbtnClicked()
{
    /* vendor @0x45c004 (28 B): the tail rightKeyPress via .got
     * [0x645b34] (gp 0x64c6e0 - 27564; the entry holds 0x45be68). An
     * earlier reading put the slot at 0x645b2c (QListViewItem::setOpen)
     * and called this a broken tail call; that was an off-by-8 address
     * error (2026-12-19). Exact. */
    rightKeyPress();
}

void NK2TabBar::selectionChanged(int item)
{
    /* vendor @0x4589c0 (28 B): the tail setCurrentItem via
     * [gp-28416]. */
    setCurrentItem(item);
}

void NK2TabBar::leftKeyPress()
{
    /* as rightKeyPress: m_cur240 is updated before selected() */
    if (m_cur240 != 0) {
        if (m_cur240 == m_edge192) {
            m_map[m_cur240]->setActive(false);
            int n = m_cur240 - 1;
            m_map[n]->setActive(true);
            m_edge192--;
            m_cur240 = n;
            emit selected(n);
            reNew();
        } else {
            m_map[m_cur240]->setActive(false);
            int n = m_cur240 - 1;
            m_map[n]->setActive(true);
            m_cur240 = n;
            emit selected(n);
            reNew();
        }
    }
}

void NK2TabBar::rightKeyPress()
{
    /* Ghidra + objdump (2026-12-18): m_cur240 is updated BEFORE
     * selected() is emitted (ours emitted first, so a slot saw the old
     * index); each branch is written out in full. */
    if (m_cur240 < m_count208 - 1) {
        if (m_gate168 < m_count208 && m_gate168 < m_count208 - m_edge192) {
            m_map[m_cur240]->setActive(false);
            int n = m_cur240 + 1;
            m_map[n]->setActive(true);
            m_edge192++;
            m_cur240 = n;
            emit selected(n);
            reNew();
        } else {
            m_map[m_cur240]->setActive(false);
            int n = m_cur240 + 1;
            m_map[n]->setActive(true);
            m_cur240 = n;
            emit selected(n);
            reNew();
        }
    }
}

void NK2TabBar::keyPressEvent(QKeyEvent* e)
{
    /* vendor @0x4588c4 (28 B): the PURE tail QWidget::keyPressEvent
     * via [0x646fc0] (runtime-probed: 0x2ba5ea1c = libqte 0x2eca1c =
     * QWidget::keyPressEvent+0) — a placeholder override. */
    QWidget::keyPressEvent(e);
}

void NK2TabBar::focusInEvent(QFocusEvent* e)
{
    /* vendor @0x4588e0 (28 B): the PURE tail QWidget::focusInEvent
     * via [0x646c3c] (runtime-probed: 0x2ba5b32c = libqte 0x2e932c =
     * QWidget::focusInEvent+0). */
    QWidget::focusInEvent(e);
}
