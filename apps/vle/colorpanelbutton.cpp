/* colorpanelbutton.cpp — ColorPanelButton (the colour-swatch button of the
 * colour-dialog family) — round 8eJ (§38dt, 2026-12-17). See
 * colorpanelbutton.h for the full round documentation: the class map
 * (QFrame base, sizeof 200 = 188 + m_color@188 + m_active bit@196), the quirks
 * (setActive's frame style; m_active is set by the ctor's setActive(false)
 * — corrected 2026-12-18; the enter/leave active-gating via the beqz delay slot, the ctor's bool →
 * QFrame WFlags), and the three §9c GOT slots (all resolved, below).
 *
 * The §9c GOT slots are NOT dead. They are global GOT entries that are 0 in
 * the file and bound by ld.so at load time (round 8eQ, §38dz/§38ea; audit
 * 2026-12-18): the ctor's setGeometry slot 0x644B50 = QWidget::setGeometry,
 * paintEvent's base call 0x6448A4 = QFrame::paintEvent, the border pen =
 * Qt::black, mousePressEvent's slot 0x647574 = QWidget::mousePressEvent. All
 * are reproduced as the bodies below show. (Header corrected 2026-12-18; it
 * used to call them unresolvable stubs.) */

#include "colorpanelbutton.h"

#include <qpainter.h>
#include <qbrush.h>
#include <qevent.h>
#include "vltr.h"

ColorPanelButton::ColorPanelButton(const QColor &color, int x, int y,
                                   QWidget *parent, const char *name,
                                   bool active)
    : QFrame(parent)
{
    /* @0x4675cc (300 B): QFrame(parent, name, WFlags f = the ctor's bool
     * param (0/1), bool = TRUE) — the vendor's a3 = lbu[sp+80] = the bool
     * param → QFrame's WFlags f; [sp+16] = 1 → the 4th param (the qframe.h:
     * 61 signature: QFrame(QWidget*, const char*, WFlags f=0, bool = TRUE)).
     * → the m_color default ([188]=0 pix, [192]=0x40000000=RGB_INVALID —
     * qcolor.h:46) + QColor::operator=(&m_color, &color).
     * → §9c: setGeometry via the slot 0x644B50 — **RESOLVED in round
     * 8eQ (§38dz/§38ea): dynsym[192] = QWidget::setGeometry(int,int,int,
     * int) — the 8eJ context-guess CONFIRMED by the GOT→dynsym mapping**
     * with (this, x, y, 20, 20)
     * (a3 = 20 in the jalr's delay slot + [sp+16] = 20 — the ONLY 5-int
     * (this,...) candidate: the 20×20 swatch button at (x,y)) — RECONSTRUCTED
     * with the direct call (already done in 8eJ — the code below is the
     * vendor's).
     * → setActive(FALSE) — the direct local call @0x466fd0 with a1 = zero
     * in the delay slot — UNCONDITIONAL (the ctor's bool param does NOT
     * reach setActive — it went to QFrame's WFlags).
     * (setActive(false) stores m_active = 0 — corrected 2026-12-18.) */
    m_color = color;
    setGeometry(x, y, 20, 20);
    setActive(false);
}

ColorPanelButton::~ColorPanelButton()
{
    /* The vendor: D1 @0x46757c (40 B — the vptr reset + ~QFrame) + D0
     * @0x467524 (88 B — D1's body + operator delete) + the QPD-secondary
     * thunks @0x468b20/0x468b44 (36 B each). Our build emits the standard
     * D0/D1/D2 + thunks (gcc 4.1). */
}

void ColorPanelButton::setActive(bool b)
{
    /* @0x466fd0 (84 B), re-read 2026-12-18: word = (word & ~1) | (b & 1)
     * with the sw in the branch delay slot (stored on BOTH paths); then
     * setFrameStyle(50) when active, setFrameStyle(0) when not (the
     * second path's "move a1,zero" sits in the jr delay slot). The old
     * reading (mask ~2, store only when activating, always 50) missed
     * both delay slots. */
    m_active = b;
    if (m_active)
        setFrameStyle(50);
    else
        setFrameStyle(0);
}

void ColorPanelButton::paintEvent(QPaintEvent* e)
{
    /* @0x467208 (416 B): §9c base-paint call (this, event) via 0x6448A4 —
     * THE SAME slot as vlColorLabel::paintEvent's (the family's shared
     * broken import; the intent = the base QFrame/QWidget::paintEvent
     * extend-call — documented, not reproduced) → QPainter p(sp+40) →
     * p.begin((QPaintDevice*)(this+36)) → QBrush brush(sp+32, &m_color,
     * style=1 = **Qt::SolidPattern** (qnamespace.h:557-559: Qt::NoBrush=0,
     * Qt::SolidPattern=1)) → p.fillRect(2, 2, 18, 18, brush) (the swatch fill
     * — the 20×20 button minus the 2px margin) → ~QBrush → §9c:
     * p.setPen(*[0x646F10]) (THE SAME broken data slot as vlColorLabel's
     * — NULL deref if run; the target unresolvable; reconstructed with
     * m_color, consistent with vlColorLabel) → p.drawRect(2, 2, 18, 18)
     * (the border) → p.end() + ~QPainter.
     *
     * §9c RESOLVED (round 8eQ — §38dz): the base-paint call via slot
     * 0x6448A4 → dynsym[21] = **QFrame::paintEvent** (the qualified
     * protected call from the derived class compiles — the machine's
     * FIRST action: (this, event) pass-through) — REPRODUCED; the setPen
     * data via slot 0x646F10 → dynsym[2480] = **Qt::black** (the 4-B
     * OBJECT — the `QT_STATIC_CONST QColor& Qt::black` static member of class
     * Qt (qnamespace.h:54) — reference storage = the QColor* — the
     * machine's double deref ✓ — the SAME pattern as qApp) — the border
     * is drawn in BLACK, not m_color — REPRODUCED literally. */
    QFrame::paintEvent(e);    /* §9c-resolved — the base extend-call FIRST */
    QPainter p;
    p.begin(this);
    p.fillRect(2, 2, 18, 18, QBrush(m_color, Qt::SolidPattern));   /* temporary */
    p.setPen(Qt::black);      /* §9c-resolved — the border colour = Qt::black */
    p.drawRect(2, 2, 18, 18);
    p.end();
}

void ColorPanelButton::enterEvent(QEnterEvent *)
{
    /* @0x467024 (52 B): v0 = m_active (bit 0 of +196); beqz v0 → 0x467040 with the
     * DELAY SLOT li a1,50 executing on BOTH paths: active → plain return
     * (the a1 = 50 dead); NOT active → the vtable[100] tail
     * setFrameStyle(50). I.e.: the hover highlight applies only when
     * NOT active (the selected button keeps its own frame). */
    if (m_active)
        return;
    setFrameStyle(50);
}

void ColorPanelButton::leaveEvent(QEvent *)
{
    /* @0x467058 (52 B): the mirror — the delay slot move a1,zero:
     * active → return; not active → setFrameStyle(0) (the tail). */
    if (m_active)
        return;
    setFrameStyle(0);
}

void ColorPanelButton::mousePressEvent(QMouseEvent* e)
{
    /* @0x4671d0 (28 B) — the ENTIRE body = ONE tail call with (this,
     * event). §9c RESOLVED (round 8eQ — §38dz): slot 0x647574 →
     * dynsym[2889] = **QWidget::mousePressEvent(QMouseEvent*)** (the 8eJ
     * context-guess CONFIRMED — the chain ColorPanelButton → QFrame →
     * QWidget — QFrame declares no mousePressEvent override → the
     * vendor's direct call = the effective base — the qualified
     * protected call from the derived class compiles) — REPRODUCED (the
     * last statement → gcc may tail-call it ✓ — the 28-B surface). */
    QWidget::mousePressEvent(e);
}

void ColorPanelButton::mouseReleaseEvent(QMouseEvent *)
{
    /* @0x4671ec (28 B): emit selected(&m_color) — the direct local call
     * @0x5b4ab4 (the moc signal, 500 B) with a1 = this+188 in the jr's
     * delay slot. The click reaches vlColorDialog::showChoiceColor (the
     * addColor connect: "2selected (const QColor &)" → "1showChoiceColor
     * (const QColor &)"). */
    emit selected(m_color);
}

