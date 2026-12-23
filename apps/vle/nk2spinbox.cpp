/* nk2spinbox.cpp — NK2SpinBox (the spinbox with the custom left/right
 * skin buttons) — round 8eV (§38ef, 2026-12-17). See nk2spinbox.h for
 * the class map. THE §9c RESOLUTIONS (the §38dz mapping): keyPress
 * Event's base tail (slot 0x646fc0 → dynsym[2524] = QWidget::
 * keyPressEvent). The five inlined ctor clones (@0x451fb0/0x452c34/
 * 0x452ce8/0x452d90/0x452e38 — the base call + the vptr trio + initUI)
 * are all UNREFERENCED dead copies — the ctor is INLINE here (no symbol
 * — matching the vendor's surface). */

#include "nk2spinbox.h"
#include "nk2skinbutton.h"
#include <qlineedit.h>
#include <qpushbutton.h>

extern QPixmap nk2LoadPixmap(const QString&);
    /* nk2messagebox.cpp @0x5222f0-family — PICS_PATH + name + ".png" */

void NK2SpinBox::initUI()
{
    /* @0x452134 (2748 B): editor()->setAlignment(36 = AlignCenter —
     * QLineEdit::setAlignment @0x452188) → upButton()->hide()
     * (@0x4521b8 — vtable[42]) + downButton()->hide() (@0x4521e8) — the
     * built-in arrows HIDDEN → the two skin buttons: new(256)
     * NK2SkinButton(this, nk2LoadPixmap("left"/"left_clk"/"left_gry"
     * @0x5ccf28-3c), QString("") @0x5cf380, 1, 0) @0x4522c0-0x452308
     * (the store [this+256] @0x452308) + the right twin ("right"/
     * "right_clk"/"right_gry" @0x5ccee0-ec — @0x452554-0x4525a4, the
     * store [this+260]) → the four connects (the "2clicked()"
     * @0x5cb764 = QButton's inherited signal → SLOT("1enableFocus()")
     * @0x5ccf00 / SLOT("1stepDown()") @0x5ccf10 / SLOT("1stepUp()")
     * @0x5ccf1c — @0x452730-0x4527a4) → setWrapping(true) (@0x4527b8 —
     * the vtable[116] = QSpinBox::setWrapping tail). The EH landing
     * pads (the QString/QPixmap temp cleanups @0x4527ec+) — the
     * compiler's. */
    editor()->setAlignment(Qt::AlignCenter);
    upButton()->hide();
    downButton()->hide();
    m_btnLeft = new NK2SkinButton(this,
        nk2LoadPixmap("left"), nk2LoadPixmap("left_clk"),
        nk2LoadPixmap("left_gry"), QString(""), 1, 0);
    /* 0x452464/0x45247c (added 2026-12-18): vptr+144 = setFocusPolicy */
    m_btnLeft->setFocusPolicy(QWidget::NoFocus);
    m_btnLeft->setMargin(0);
    m_btnRight = new NK2SkinButton(this,
        nk2LoadPixmap("right"), nk2LoadPixmap("right_clk"),
        nk2LoadPixmap("right_gry"), QString(""), 1, 0);
    m_btnRight->setFocusPolicy(QWidget::NoFocus);   /* 0x452704 */
    m_btnRight->setMargin(0);                       /* 0x45271c */
    connect(m_btnLeft, SIGNAL(clicked()), this, SLOT(enableFocus()));
    connect(m_btnLeft, SIGNAL(clicked()), this, SLOT(stepDown()));
    connect(m_btnRight, SIGNAL(clicked()), this, SLOT(enableFocus()));
    connect(m_btnRight, SIGNAL(clicked()), this, SLOT(stepUp()));
    setWrapping(true);
}

void NK2SpinBox::updateDisplay()
{
    /* @0x452070 (196 B) — the QSpinBox VIRTUAL (vtable slot 125 —
     * qspinbox.h): the base call FIRST @0x45209c → m_btnLeft-
     * >setEnabled(downButton()->isEnabled()) @0x4520d8 → m_btnRight-
     * >setEnabled(upButton()->isEnabled()) @0x452118 — the machine's
     * (widget_state>>1)&1^1 bit ops ≡ isEnabled EXACT (8eN) — the two
     * skin buttons FOLLOW the (hidden) built-in arrows' enabled state. */
    QSpinBox::updateDisplay();
    m_btnLeft->setEnabled(downButton()->isEnabled());
    m_btnRight->setEnabled(upButton()->isEnabled());
}

void NK2SpinBox::keyPressEvent(QKeyEvent* e)
{
    /* @0x451c48 (168 B): the null guard @0x451c6c → Key_Enter (4101 =
     * 0x1005) → updateDisplay() (the vtable[125] call @0x451ca8) → the
     * QWidget::keyPressEvent TAIL (§9c-resolved slot 0x646fc0 →
     * dynsym[2524] — the vendor's direct import; the qualified protected
     * call compiles). */
    if (!e) return;
    if (e->key() == Qt::Key_Enter)
        updateDisplay();
    QWidget::keyPressEvent(e);
}

void NK2SpinBox::resizeEvent(QResizeEvent*)
{
    /* @0x451cf0 (204 B): the crect-corner reads — w = x2-x1 (**NO +1 —
     * the vendor quirk — literal**) ≡ **r.width() - 1** (the corners
     * PRIVATE — qrect.h:130-133 — the public equivalent EXACT); h =
     * y2-y1+1 = height → editor->setGeometry(15, 0, w-29, h)
     * @0x451d58 → m_btnRight->setGeometry(w-14, 1, 15, h) @0x451d78 →
     * m_btnLeft->setGeometry(0, 1, 15, h) @0x451d98 — the vtable[49]
     * setGeometry calls on the editor + the two skin buttons (the 15-px
     * edge arrows). */
    const QRect& r = geometry();
    int w = r.width() - 1;      /* x2-x1 — the vendor's no-+1 quirk */
    int h = r.height();         /* y2-y1+1 */
    editor()->setGeometry(15, 0, w - 29, h);
    m_btnRight->setGeometry(w - 14, 1, 15, h);
    m_btnLeft->setGeometry(0, 1, 15, h);
}

void NK2SpinBox::focusOutEvent(QFocusEvent*)
{
    /* @0x451c18 (24 B) — the vtable[125] TAIL (updateDisplay — NO base
     * call). */
    updateDisplay();
}

void NK2SpinBox::textChanged()
{
    /* @0x451c30 (24 B) — the vtable[125] TAIL (updateDisplay). */
    updateDisplay();
}

void NK2SpinBox::enableFocus()
{
    /* @0x451c00 (24 B) — the vtable[36] TAIL (QWidget::setFocus) + the
     * SLOT connect target (×2 — the buttons' clicked()). */
    setFocus();
}

NK2SpinBox::~NK2SpinBox()
{
    /* The vendor: D1 @0x451eb0 (224 B) + D0 @0x451dbc (244 B) + the QPD
     * thunks @0x452eb0/0x452ed4 (36 B). Corrected 2026-12-18: the body
     * deletes and clears both buttons explicitly (+260 right, then +256
     * left; vptr+4 = the deleting dtor) before ~QSpinBox. */
    delete m_btnRight;
    m_btnRight = 0;
    delete m_btnLeft;
    m_btnLeft = 0;
}

/* round 8eV — the .moc include (MOCGROUPS): the moc machinery
 * (className @0x5b0950 24 B, staticMetaObject @0x5b09f4 384 B,
 * initMetaObject @0x5b0c2c 176 B, metaObject @0x5b0ce0 28 B, metaObjE)
 * — the 1 slot (enableFocus) + no signals → the identical surface (the
 * staticMetaObject size is the check — adjust the slot set if it
 * differs). */
