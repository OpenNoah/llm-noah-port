/* nk2multlineedit.cpp — NK2MultiLineEdit (the VLE's multi-line edit) —
 * round 8eO (§38dy, 2026-12-17). See nk2multlineedit.h for the full round
 * documentation: the class map (QMultiLineEdit base; the five overrides =
 * base + tail signal, the NK2LineEdit pattern of 8eD; paintEvent = the
 * vendor's QTableView::paintEvent base tail call — reproduced since 8eQ;
 * it is the legitimate base, not type confusion), the DEAD-CLASS finding (the two UNNAMED identical ctor bodies
 * @0x4579b4/0x457a5c have NO callers — the class is never instantiated; the
 * ctor declared inline to match the symbol surface — the §38dq precedent),
 * the vendor ctors' (this, 0) call through slot 0x647230 (a global GOT
 * entry, not dead: resolved in round 8eQ as setFrameStyle(0) and reproduced;
 * header corrected 2026-12-18), and m_flag328@+328 (the first own
 * member — sizeof(QMultiLineEdit) = 328 probed). */

#include "nk2multlineedit.h"

void NK2MultiLineEdit::paintEvent(QPaintEvent* e)
{
    /* @0x457770 (28 B) — the vendor: the TAIL CALL to QTableView::
     * paintEvent via the baked slot 0x646550 → the .MIPS.stubs entry
     * @0x5C9910 (the import-dispatcher stub → libqt's QTableView::
     * paintEvent).
     *
     * **CORRECTED in round 8eQ (§38ea)**: the 8eO note called this "the
     * vendor's TYPE-CONFUSED call — a copy-paste bug — not compilable
     * without an access hack" — WRONG: **QMultiLineEdit : QTableView**
     * (qmultilineedit.h:53) — QTableView::paintEvent (qtableview.h:128 —
     * PROTECTED) IS the legitimate base paint handler (QMultiLineEdit
     * declares no paintEvent override — the base slot stands), and the
     * qualified protected call from the derived class COMPILES (the
     * standard protected-access-via-derived rule — the same mechanism the
     * vlColorLabel/ColorPanelButton QFrame::paintEvent fixes use). The
     * machine's tail call = the base tail call — REPRODUCED (the 8eO
     * stub replaced; the class remains never-instantiated — the surface
     * unchanged). */
    QTableView::paintEvent(e);
}

void NK2MultiLineEdit::keyPressEvent(QKeyEvent *e)
{
    /* @0x45778c (84 B): QMultiLineEdit::keyPressEvent(e) — the qualified
     * protected-virtual call (the machine's direct import ✓) → the tail
     * emit keyPressed(e) (the direct local call @0x5b2154 — the moc
     * signal, 500 B). The NK2LineEdit pattern (8eD): base first, then the
     * tail signal. */
    QMultiLineEdit::keyPressEvent(e);
    emit keyPressed(e);
}

void NK2MultiLineEdit::mousePressEvent(QMouseEvent *e)
{
    /* @0x4577e0 (72 B): base + the tail emit clicked() (@0x5b1d54, 32 B). */
    QMultiLineEdit::mousePressEvent(e);
    emit clicked();
}

void NK2MultiLineEdit::mouseDoubleClickEvent(QMouseEvent *e)
{
    /* @0x457828 (72 B): base + the tail emit doubleClicked() (@0x5b1d74). */
    QMultiLineEdit::mouseDoubleClickEvent(e);
    emit doubleClicked();
}

void NK2MultiLineEdit::focusOutEvent(QFocusEvent *e)
{
    /* @0x457870 (72 B): base + the tail emit focusOut() (@0x5b1d94). */
    QMultiLineEdit::focusOutEvent(e);
    emit focusOut();
}

void NK2MultiLineEdit::focusInEvent(QFocusEvent *e)
{
    /* @0x4578b8 (72 B): base + the tail emit focusIn() (@0x5b1db4). */
    QMultiLineEdit::focusInEvent(e);
    emit focusIn();
}

NK2MultiLineEdit::~NK2MultiLineEdit()
{
    /* The vendor: D0 @0x457900 (88 B — the vptr reset + ~QMultiLineEdit +
     * operator delete) + D1 @0x457958 (40 B) + the UNNAMED D2-ish
     * @0x457980 (the vptr reset + the ~QMultiLineEdit tail — the vtable-
     * slot loaders @0x45791c/0x457964/0x45798c) + the QPD-secondary dtor
     * thunks @0x457b00/0x457b24 (36 B each). Our build emits the standard
     * D0/D1/D2 + thunks (gcc 4.1). */
}

/* round 8eO — the .moc include (MOCGROUPS): the five signals
 * (clicked/doubleClicked/focusIn/focusOut = the 32 B emitters;
 * keyPressed(QKeyEvent*) = the 500 B signal) + the meta machinery
 * (className @0x5b1cb0, staticMetaObject @0x5b1dd4 536 B,
 * initMetaObject @0x5b20a4, metaObject @0x5b2358) — moc generates the
 * identical surface. */
