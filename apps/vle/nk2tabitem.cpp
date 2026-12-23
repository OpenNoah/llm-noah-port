/* nk2tabitem.cpp -- NK2TabItem (vendor TU 0x45DF40..0x45F078). The
 * class map is in nk2tabbar.h. The vendor compiled NK2TabBar,
 * NK2TabButton and NK2TabItem as three units; see nk2tabbar.cpp. */

#include "nk2tabbar.h"
#include <qevent.h>
#include <qpainter.h>
#include <qfont.h>

extern QPixmap nk2LoadPixmap(const QString&);
    /* nk2messagebox.cpp @0x5222f0-family: PICS_PATH + name + ".png" */


/* ------------------------------------------------------------------ */
/* NK2TabItem                                                          */

NK2TabItem::NK2TabItem(const QString& text, int id, const QString& base,
                       const QString& clickedName, QWidget* parent,
                       const char* name, unsigned flags)
    : QWidget(parent, name, flags)
{
    /* vendor @0x45e64c (296 B): the QWidget base via the
     * _ZN7QWidgetC2EPS_PKcj stub (parent = the +32 priv field's source,
     * name/flags pass through); init_param @0x45e6c4; setPixmap
     * @0x45e6e0; setFixedWidth(63) @0x45e6f8; setFixedHeight(25)
     * @0x45e710. The vendor's second vtable store at +36 (the MI
     * quirk) is not reproduced. */
    init_param(text, id, parent);
    setPixmap(base, clickedName);
    setFixedWidth(63);
    setFixedHeight(25);
}

NK2TabItem::~NK2TabItem()
{
    /* vendor D1 @0x45e8e4 (376 B) — round 8ao DECODED: the vtable
     * reset; if (priv) (@0x45e920 — the priv==0 guard = the
     * delete-null no-op): the QString text release (priv+40
     * @0x45e928-0x45e964), the QPixmap D1 ×2 (priv+0 @0x45e974,
     * priv+16 @0x45e98c), operator delete(priv) @0x45e9a4; QWidget
     * D2 @0x45e9bc. The priv holds every member — one delete. */
    delete m_priv;
}

void NK2TabItem::init_param(const QString& text, int id, QWidget* parent)
{
    /* vendor @0x45e2cc (400 B): the new(48) @0x45e2fc; the two
     * QPixmap default ctors @0x45e320/+16-stride @0x45e338; parent
     * @+32 (0x45e374); active/pressed = 0 @+36/+37 (0x45e384/
     * 0x45e388); text @+40 — the shared_null init (0x45e350-0x45e380,
     * the lazy makeSharedNull @0x45e3c8) then the operator= (0x45e390);
     * id @+44 (0x45e3a0); the store at this+156 (0x45e37c). */
    m_priv = new NK2TabItemPriv;
    m_priv->parent = parent;
    m_priv->active = false;
    m_priv->pressed = false;
    m_priv->text = text;
    m_priv->id = id;
}

void NK2TabItem::setPixmap(const QString& base, const QString& clickedName)
{
    /* vendor @0x45e100 (460 B): pxNormal(+16) = nk2LoadPixmap(base)
     * (0x45e128-0x45e158 — the temp @sp+40, the operator=, the D1);
     * pxClicked(+0) = nk2LoadPixmap(clickedName) (0x45e174-0x45e1a0);
     * update() @0x45e1c8. */
    m_priv->pxNormal = nk2LoadPixmap(base);
    m_priv->pxClicked = nk2LoadPixmap(clickedName);
    update();
}

void NK2TabItem::setPixmapData(const QPixmap& p1, const QPixmap& p2)
{
    /* vendor @0x45dff4 (112 B): pxClicked(+0) = p2 (0x45e014-0x45e028
     * — the FIRST operator= takes the SECOND arg); pxNormal(+16) = p1
     * (0x45e030-0x45e040); update() @0x45e04c. */
    m_priv->pxClicked = p2;
    m_priv->pxNormal = p1;
    update();
}

void NK2TabItem::setActive(bool b)
{
    /* vendor @0x45dfd4 (32 B): priv->active(+36) = b; tail
     * QWidget::update() (the [gp-30864] slot). */
    m_priv->active = b;
    update();
}

void NK2TabItem::mousePressEvent(QMouseEvent* e)
{
    /* vendor @0x45dfb0: priv->pressed(+37) = 1 (0x45dfd0 — the li
     * v1,1 @0x45dfc0); tail QWidget::mousePressEvent via [0x647574]
     * (runtime-probed: the base). */
    m_priv->pressed = true;
    QWidget::mousePressEvent(e);
}

void NK2TabItem::mouseReleaseEvent(QMouseEvent* e)
{
    /* vendor @0x45df40: if priv->pressed → clicked(priv->id)
     * (0x45df78 — THE id consumer) + pressed = false (0x45df8c);
     * then the base tail QWidget::mouseReleaseEvent via .got
     * [0x64651c] (gp 0x64c6e0 - 25028). An earlier reading put the
     * slot at 0x646514 (setFocusProxy) and called this a broken tail
     * call; that was an off-by-8 address error (2026-12-19). Exact. */
    if (m_priv->pressed) {
        clicked(m_priv->id);
        m_priv->pressed = false;
    }
    QWidget::mouseReleaseEvent(e);
}

void NK2TabItem::paintEvent(QPaintEvent*)
{
    /* vendor @0x45ea5c (708 B) — round 8eR (§38eb) IMPLEMENTED. The
     * full decode: QPainter p(sp+56) @0x45ea84 → p.begin((QPaintDevice-
     * *)(this+36)) @0x45eaa0-0x45eac (the implicit conversion — the QPD
     * secondary vptr ✓) → the pixmap: the guard lbu[priv+36] @0x45eab8
     * = **active** (NOT pressed — pressed is @+37!) → drawPixmap(0, 0,
     * pm, 0, 0, -1, -1) @0x45ead8-0x45eae8 — the active path a3 = priv+0
     * (pxClicked), the guard==0 path @0x45ec54: a3 += 16 (pxNormal) — and
     * the `li v0,-1` @0x45eac4 RIDES THE beqz's DELAY SLOT → BOTH paths
     * get the full-size stack args (the drawPixmap defaults 0,0,-1,-1 —
     * qpainter.h:200-201 ✓) → the font: QString("noah") @0x45eaf4-0x45eb04
     * (the family = "noah" @0x5cd080 — the VLE's custom font — the
     * copyright line's "NOAH") + QFont(family, 12, 50, italic=FALSE via
     * the [sp+16]=0 STACK arg — the 5th value) @0x45eb18-0x45eb28 +
     * setFont @0x45eb3c → the text: drawText(0, 0, x2-x1+1, y2-y1+1,
     * 36 = **AlignCenter** (qnamespace.h:95-102), *(QString*)(priv+40),
     * -1, 0, 0) @0x45ebf0-0x45ec00 (qpainter.h:231-233 — the defaults
     * -1,0,0 materialized ✓; the crect corner reads @0x45eba4-0x45ebec
     * ≡ geometry().width()/height() EXACT) → end() @0x45ec0c + ~QPainter
     * @0x45ec24. The inlined QString dtor of the "noah" temporary
     * (@0x45eb5c-0x45ec6c — refcount-- → deleteSelf) compares with
     * QString::shared_null, a loader-filled .got import (not an
     * artifact). Source shape (2026-12-19, identical): the two
     * drawPixmap calls as if/else, the QFont as a temporary passed to
     * setFont (destroyed right after it), width()/height(). */
    QPainter p;
    p.begin(this);
    if (m_priv->active)
        p.drawPixmap(0, 0, m_priv->pxClicked);
    else
        p.drawPixmap(0, 0, m_priv->pxNormal);
    p.setFont(QFont(QString("noah"), 12, 50));
    p.drawText(0, 0, width(), height(), Qt::AlignCenter, m_priv->text,
               -1, 0, 0);
    p.end();
}
