#ifndef NK2SPINBOX_H
#define NK2SPINBOX_H

#include <qspinbox.h>
#include <qevent.h>

class NK2SkinButton;

/* NK2SpinBox — the vendor's spinbox with the CUSTOM left/right skin
 * buttons replacing the built-in up/down arrows.
 *
 * ROUND 8eV (§38ef, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (initUI @0x452134 2748 B, keyPressEvent @0x451c48 168 B,
 * resizeEvent @0x451cf0 204 B, updateDisplay @0x452070 196 B,
 * enableFocus @0x451c00 24 B, focusOutEvent @0x451c18 24 B,
 * textChanged @0x451c30 24 B, D0 @0x451dbc 244 B, D1 @0x451eb0 224 B,
 * the moc @0x5b0950-0x5b0ce0, _ZTV @0x63dc90 580 B).
 *
 * BASE CHAIN: NK2SpinBox : QSpinBox : QFrame, QRangeControl
 * (qspinbox.h:55 — the THREE-vptr layout: the primary (QFrame/QWidget
 * chain) @+0, the QPaintDevice @+36, the QRangeControl secondary @+188
 * (offset-to-top -188 — vtable slot 140; the ctor clones store its vptr
 * at [this+188] = vtable+568 — all compiler-generated from the plain
 * `: QSpinBox(parent, name)`). sizeof(QSpinBox) = 256 (probed) → the
 * members: +256 NK2SkinButton* m_btnLeft, +260 NK2SkinButton*
 * m_btnRight.
 *
 * THE ctor IS INLINE (NO vendor ctor symbol — the five inlined ctor
 * clones @0x451fb0/0x452c34/0x452ce8/0x452d90/0x452e38 — all
 * UNREFERENCED dead copies — the base call + the vptr trio + initUI).
 *
 * initUI @0x452134: editor()->setAlignment(36 = AlignCenter) →
 * upButton()->hide() + downButton()->hide() (the built-in arrows) →
 * m_btnLeft = new(256) NK2SkinButton(this, nk2LoadPixmap("left"),
 * ("left_clk"), ("left_gry"), QString(""), 1, 0) → m_btnRight = the
 * same with ("right")/("right_clk")/("right_gry") → the four connects
 * (m_btnLeft clicked → SLOT(enableFocus()) @0x5ccf00 + SLOT(stepDown())
 * @0x5ccf10; m_btnRight clicked → SLOT(enableFocus()) + SLOT(stepUp())
 * @0x5ccf1c — the "2clicked()" = QButton's inherited signal @0x5cb764)
 * → setWrapping(true) (the vtable[116] tail @0x4527b8).
 *
 * updateDisplay @0x452070 = the QSpinBox VIRTUAL (vtable slot 125 —
 * qspinbox.h `virtual void updateDisplay()`): the base call FIRST →
 * m_btnLeft->setEnabled(downButton()->isEnabled()) →
 * m_btnRight->setEnabled(upButton()->isEnabled()) (the (state>>1)&1^1
 * bit ops ≡ isEnabled EXACT — 8eN). focusOutEvent/textChanged = the
 * 24-B vtable[125] TAILS (updateDisplay); enableFocus = the 24-B
 * vtable[36] TAIL (QWidget::setFocus) + a SLOT (the connects).
 * keyPressEvent @0x451c48: the null guard → Key_Enter (4101) →
 * updateDisplay() → the QWidget::keyPressEvent tail (§9c-resolved slot
 * 0x646fc0 → dynsym[2524]). resizeEvent @0x451cf0: the crect-corner
 * reads (w = x2-x1 — NO +1 (the vendor quirk), h = y2-y1+1) →
 * editor->setGeometry(15, 0, w-29, h) + m_btnRight->setGeometry(w-14,
 * 1, 15, h) + m_btnLeft->setGeometry(0, 1, 15, h).
 */
class NK2SpinBox : public QSpinBox
{
    Q_OBJECT
public:
    /* the INLINE ctor (no vendor symbol — the five inlined clones are
     * dead copies; the machine: the QSpinBox base + the vptr trio +
     * initUI) */
    NK2SpinBox(QWidget* parent = 0, const char* name = 0)
        : QSpinBox(parent, name)
    { initUI(); }
    ~NK2SpinBox();

protected slots:
    void enableFocus();    /* @0x451c00 (24 B) — the setFocus vtable tail
                              + the SLOT connect target (×2) */
    void textChanged();    /* @0x451c30 (24 B) — the updateDisplay vtable
                              tail — **a SLOT in the vendor's metaobject**
                              (the staticMetaObject's string table:
                              "enableFocus()" @0x5d3440 + "textChanged()"
                              @0x5d3450 + the superclass "QSpinBox"
                              @0x5d3460 — the 8eV size check: the 316→384
                              delta = this second slot) */

protected:
    void initUI();             /* @0x452134 (2748 B) */
    void updateDisplay();      /* @0x452070 — the QSpinBox virtual (slot 125) */
    void keyPressEvent(QKeyEvent*);   /* @0x451c48 (168 B) */
    void resizeEvent(QResizeEvent*);  /* @0x451cf0 (204 B) */
    void focusOutEvent(QFocusEvent*); /* @0x451c18 (24 B) — the updateDisplay tail */

private:
    NK2SkinButton* m_btnLeft;   /* +256 — the left skin button */
    NK2SkinButton* m_btnRight;  /* +260 — the right skin button */
};

#endif /* NK2SPINBOX_H */