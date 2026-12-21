/* vlcolorlabel.cpp — vlColorLabel (the colour-swatch label) — round 8eI
 * (§38ds, 2026-12-17). See vlcolorlabel.h for the full round documentation:
 * the class map, the base member probe (bg_col@92 / crect@76 / QLabel@228),
 * the §9c zero-slot situation, and the mouseReleaseEvent stub pending
 * vlColorDialog (8eK).
 *
 * [AUDIT 2026-12-18: the §9c "zero-slot" calls are loader-bound imports —
 * [0x6448A4] = QFrame::paintEvent, [0x646F10] = Qt::black — and both are
 * reproduced in paintEvent (round 8eQ already did so); the older wording
 * above/in vlcolorlabel.h is superseded.] */

#include "vlcolorlabel.h"

#include "vlcolordialog.h"

#include <qpainter.h>
#include <qevent.h>
#include <qrect.h>
#include "vltr.h"

vlColorLabel::vlColorLabel(QColor color, QWidget *parent, char *name)
    : QLabel(parent)
{
    /* @0x46679c (248 B): QLabel::QLabel(parent) → the vptr pair
     * ([this+0]=vtable+8, [this+36]=vtable+488 — the QPD secondary) → the
     * m_color default (the vendor writes [this+228]=0 (pix) +
     * [this+232]=0x40000000 (RGB_INVALID, qcolor.h:46) = the invalid
     * QColor() state, qcolor.h:152) → QColor::operator=(&m_color, color).
     * In C++ the member's default construction is implicit; gcc may
     * optimise the invalid words away (immediately overwritten) — the
     * semantics are identical.
     *
     * §9c RESOLVED (round 8eQ — the GOT→dynsym mapping sym = got_idx − 88,
     * §38dz): the two "unresolvable" calls ARE resolved — (a0=this,
     * a1=&m_color) via slot 0x6453EC → dynsym[743] = **QWidget::
     * qt2SetBg(this, QColor const&)** (the virtual [22] — no override
     * here → the base — EXACT — the 8eI context-guess CONFIRMED) and
     * (a0=this, a1=36) via slot 0x64631C → dynsym[1715] = **QLabel::
     * setAlignment(int)** — 36 = **Qt::AlignCenter** (Qt::AlignVCenter|Qt::AlignHCenter
     * = 0x20|0x04 — qnamespace.h:95-102 — Qt 2.3's AlignmentFlags:
     * Qt::AlignTop=0x8/Qt::AlignBottom=0x10/Qt::AlignVCenter=0x20). Both REPRODUCED
     * (the machine order: operator= FIRST @0x466810, then the calls
     * @0x466828/0x466840). */
    m_color = color;
    qt2SetBg(this, m_color);      /* §9c-resolved — the swatch's bg = the colour */
    setAlignment(Qt::AlignCenter);    /* §9c-resolved — 36 = AlignCenter (literal) */
}

vlColorLabel::~vlColorLabel()
{
    /* The vendor: D1 @0x46674c (40 B — the vptr reset + ~QLabel) + D0
     * @0x4666f4 (88 B — D1's body + operator delete) + the QPD-secondary
     * dtor thunks @0x466f80/0x466fa4 (36 B each). Our build emits the
     * standard D0/D1/D2 + thunks (gcc 4.1) — sizes may differ slightly
     * (the NK2Window D2 precedent). */
}

QColor vlColorLabel::getColor()
{
    /* @0x4665ec (108 B): the vendor does QColor::operator=(&m_color(+228),
     * this+92) then returns a copy of m_color (sret). this+92 =
     * **QWidget::bg_col** (qwidget.h:582 — probed: crect@76..92, bg_col
     * @92..100, pal@100) — the widget's background colour. bg_col is
     * PRIVATE, so the vendor's source reached it via an offset cast /
     * header hack (the machine is a raw +92 read). The public semantic
     * equivalent = qt2Bg(this) (qwidget.h:224 — `const QColor&` =
     * &bg_col). Reproduced with the accessor: same value + same side
     * effect (m_color synced from bg_col), robust codegen; the vendor's
     * raw-offset read is not reconstructable without the header hack. */
    m_color = qt2Bg(this);
    return m_color;
}

void vlColorLabel::paintEvent(QPaintEvent* e)
{
    /* @0x4664b8 (308 B): the vendor: §9c call (this, event) via the
     * permanently-zero slot 0x6448A4 (intent: the base QWidget::paintEvent
     * extend-call — the only (this, QPaintEvent*) candidate — NOT
     * reproduced, it would jump to 0) → QPainter p(sp+32) →
     * p.begin((QPaintDevice*)(this+36)) [the implicit QPaintDevice*
     * conversion — the QPD sub-object ✓] → §9c: setPen's colour =
     * *[0x646F10] (a permanently-zero DATA import — a QColor* from
     * somewhere unresolvable; the machine double-derefs → NULL deref if
     * run) → the rect math: w = [this+84]-[this+76]+1, h = [this+88]-
     * [this+80]+1 = **crect's** x2-x1+1 / y2-y1+1 (the inlined rect()
     * accessor — crect@76 ✓) → drawRect(0, 0, w, h) → p.end() + ~QPainter.
     *
     * Reconstruction: the setPen colour semantically = the label's colour
     * → m_color (the class's own member — kept in sync by the ctor +
     * drawNewColor; qt2SetBg(this, m_color) in drawNewColor makes
     * bg_col == m_color anyway. — SUPERSEDED (round 8eQ): the §9c setPen
     * target RESOLVED = **Qt::black** (slot 0x646F10 → dynsym[2480] =
     * Qt::black — a 4-B OBJECT: the `QT_STATIC_CONST QColor& Qt::black`
     * static member of class Qt (qnamespace.h:54) — reference storage =
     * the QColor* — the machine's double deref [slot] → &Qt::black → the
     * stored pointer → setPen(QColor const&) ✓ — the SAME pattern as
     * qApp). The border is drawn in BLACK, not m_color — reproduced
     * literally. The §9c base-call RESOLVED = **QFrame::paintEvent**
     * (slot 0x6448A4 → dynsym[21] — the qualified protected call from
     * the derived class COMPILES — the machine's FIRST action: (this,
     * event) pass-through @0x4664d8). */
    QFrame::paintEvent(e);    /* §9c-resolved — the base extend-call FIRST */
    QPainter p;
    p.begin(this);
    p.setPen(Qt::black);      /* §9c-resolved — the border colour = Qt::black */
    QRect r = rect();
    /* the vendor's machine: w = [this+84]-[this+76]+1, h = [this+88]-
     * [this+80]+1 = crect's corner reads — the INLINED public clientWidth()/
     * clientHeight() accessors (Qt 2.3.10: clientWidth() = x2-x1+1, clientHeight() =
     * y2-y1+1 — the corners x1/y1/x2/y2 are PRIVATE, qrect.h:130-133,
     * so the vendor's source used the public accessors — inlined to the
     * raw corner reads ✓). */
    p.drawRect(0, 0, r.width(), r.height());
    p.end();
}

void vlColorLabel::mouseReleaseEvent(QMouseEvent* e)
{
    /* @0x466b5c (292 B) — the blueprint was decoded in 8eI (§38ds); the
     * wiring landed with vlColorDialog (8eK, §38du):
     *   stack vlColorDialog dlg(qt2Bg(this), this, 0) (the +92
     *   colour copied straight into the by-value parameter) (the vendor: sp+32, the
     *   ctor @0x4681b0) → connect(&dlg, "selected(const QColor&)", this,
     *   "drawNewColor(const QColor&)") (the vendor's strings "2selected
     *   (const QColor &)" @0x5CDCD0 / "1drawNewColor(const QColor &)"
     *   @0x5CDECC — SIGNAL()/SLOT() strings, reproduced verbatim (the
     *   plain names used before made connect() fail); the moc signature strings match: 'selected
     *   (const QColor&)' @0x5D36E4 / 'drawNewColor(const QColor&)'
     *   @0x5D3664) → dlg.exec() (NK2Dialog::exec @0x43a5f4 — modal: the
     *   grid's selected → drawNewColor updates the swatch + re-emits
     *   retrnColor) → the dlg dtor on scope exit (the vendor: the normal
     *   path @0x467170 + the exception path).
     * §9c: the vendor's trailing permanently-zero GOT-slot call (0x64651C
     * — THE SAME slot as vlColorDialog::mouseReleaseEvent's — the
     * family's shared broken import; the intent = the base
     * QLabel/QWidget::mouseReleaseEvent pass-down) — NOT reproduced (it
     * would jump to 0); documented (§38ds precedent). */
    vlColorDialog dlg(qt2Bg(this), this, 0);   /* one copy, into the by-value parameter */
    connect(&dlg, SIGNAL(selected (const QColor &)), this, SLOT(drawNewColor(const QColor &)));
    dlg.exec();
    /* §9c RESOLVED (round 8eQ): the trailing call (a0=this, a1=event —
     * the machine @0x466c04-0x466c14: a0=s1=this, a1=s3=event via the
     * delay slot) via slot 0x64651C → dynsym[1843] = **QWidget::
     * mouseReleaseEvent(QMouseEvent*)** — REPRODUCED (the qualified
     * protected call from the derived class compiles; the machine: the
     * base call BEFORE the dlg dtor @0x467170 — the C++ scope-exit dtor
     * runs after ✓). */
    QWidget::mouseReleaseEvent(e);
}

void vlColorLabel::drawNewColor(const QColor &color)
{
    /* @0x466658 (156 B): QColor::operator=(&m_color(+228), &color) →
     * vtable[20] = QWidget::qt2SetBg(this, &m_color) (the virtual call
     * — sets bg_col; the swatch's background IS the colour) → the emit:
     * QColor temp = copy of m_color (QColor::QColor(sp+24, &m_color)) +
     * retrnColor(&temp) — the direct local call @0x5b402c (528 B — the moc
     * signal; by-value param → the hidden-pointer temp ✓). The typo'd
     * signal name is preserved (vlcolorlabel.h). */
    m_color = color;
    qt2SetBg(this, m_color);
    emit retrnColor(m_color);
}

