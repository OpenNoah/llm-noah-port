#ifndef COLORPANELBUTTON_H
#define COLORPANELBUTTON_H

#include <qframe.h>
#include <QEnterEvent>
#include <qcolor.h>

/* ColorPanelButton — the colour-swatch BUTTON of the colour-dialog family
 * (the dialog's colour grid: vlColorDialog::addColor @0x4676f8 creates one
 * per colour — `operator new(200)` → **sizeof = 200 = QFrame(188) +
 * QColor m_color @+188 + m_active bit @+196** — and connects each button's
 * selected(const QColor&) → the dialog's showChoiceColor(const QColor&)
 * (the vendor's connect strings "2selected (const QColor &)" @0x5CDCD0 /
 * "1showChoiceColor(const QColor &)" @0x5CDD30 — the digit-prefix + space
 * artefact, the nk2dialog precedent). LIVE code (the ctor is loaded at
 * addColor @0x467788; the §38dr-corrected scanner).
 *
 * ROUND 8eJ (§38dt, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (@0x466fd0-0x46757c + the moc @0x5b4590-0x5b4ca8 + the vtable @0x63f558,
 * 492 B = 108 primary fns + the QPD secondary @word 110 — vptrs
 * [this+0]=vtable+8 / [this+36]=vtable+456 — standard MI §38dl).
 * **ColorPanelButton : QFrame** (NOT QPushButton — the vtable's [52]/[54]/
 * [75]/[83]/[100-109] = the QFrame group; vtable[100] =
 * QFrame::setFrameStyle(int)).
 *
 * THE §9c FAMILY — **RESOLVED in round 8eQ (§38dz/§38ea)**: the ctor's
 * setGeometry call (slot 0x644B50 → dynsym[192] = QWidget::setGeometry
 * (int,int,int,int) — the 8eJ guess CONFIRMED) + paintEvent's base-paint
 * call (0x6448A4 → dynsym[21] = QFrame::paintEvent — the qualified
 * protected call compiles) + the setPen data (0x646F10 → dynsym[2480] =
 * Qt::black — the border is BLACK, not m_color — reproduced literally) +
 * mousePress's whole body (0x647574 → dynsym[2889] = QWidget::
 * mousePressEvent — the qualified base call) — the GOT→dynsym mapping
 * (sym = got_idx − 88) names them ALL: the "crash-if-run" signature was
 * the vendor-linker's missing-stub artifact (the patched rootfs loader
 * fills the slots at run time). All reproduced.
 *
 * THE QUIRKS (all reproduced literally):
 * - setActive stores bit 0 of +196 on both paths and sets frame style 50
 *   (active) or 0; the ctor's setActive(false) initialises the bit.
 *   (Corrected 2026-12-18: the earlier reading missed the delay slots.)
 * - enter/leave: the hover frame applies only when NOT active (the beqz
 *   delay-slot pattern: a1 = 50/0 set on BOTH paths; active → plain
 *   return).
 * - the ctor's bool param goes to QFrame's WFlags f param (0/1) + the
 *   4th param TRUE — NOT to setActive (the ctor calls setActive(FALSE)
 *   unconditionally).
 */
class ColorPanelButton : public QFrame
{
    Q_OBJECT
public:
    /* @0x4675cc (300 B) — the vendor's signature (const QColor& — the
     * RK6QColor mangling ✓). The addColor call site passes
     * (color, x, y, dialog, 0, false). */
    ColorPanelButton(const QColor &color, int x, int y, QWidget *parent,
                     const char *name, bool active);
    ~ColorPanelButton();

    /* @0x466fd0 (84 B) — m_active = b; setFrameStyle(active ? 50 : 0) */
    void setActive(bool b);

protected:
    void paintEvent(QPaintEvent *);        /* @0x467208 (416 B) */
    void enterEvent(QEnterEvent *);             /* @0x467024 (52 B) */
    void leaveEvent(QEvent *);             /* @0x467058 (52 B) */
    void mousePressEvent(QMouseEvent *);   /* @0x4671d0 (28 B) — §9c stub */
    void mouseReleaseEvent(QMouseEvent *); /* @0x4671ec (28 B) — emit selected */

signals:
    /* The moc signature string @0x5D36E4 = 'selected(const QColor&)' —
     * emitted by mouseReleaseEvent with &m_color (a1 = this+188 in the
     * jr's delay slot). The dialog's showChoiceColor receives it. */
    void selected(const QColor &color);

private:
    QColor m_color;   /* +188 — the invalid QColor() default, then the ctor's
                       * operator= (the [188]=0/[192]=RGB_INVALID words —
                       * qcolor.h:46 — same pattern as vlColorLabel) */
    unsigned int m_active : 1;  /* +196 bit 0 — written by every setActive()
                       * (the ctor's setActive(false) initialises it); the
                       * vendor's lw/and ~1/or/sw sequence. Corrected
                       * 2026-12-18 (was an int, bit 1 cleared, stored only
                       * when activating). */
};

#endif /* COLORPANELBUTTON_H */