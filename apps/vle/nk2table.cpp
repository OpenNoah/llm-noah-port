/* nk2table.cpp — NK2Table (the vendor's QTable subclass) — round 8eT
 * (§38ed, 2026-12-17). See nk2table.h for the class map: NK2Table :
 * QTable : QScrollView (the OLD Qt 2.x table class); sizeof(QTable) =
 * 328 → m_flag328 = the first own member (0 except in vleCellSet's
 * variable table, which sets it to 1); the
 * ctor forwards to QTable(numRows, numCols, parent, name); keyPress
 * Event = the Escape/Enter signal emits + the gated base call. */

#include "nk2table.h"

NK2Table::NK2Table(int numRows, int numCols, QWidget* parent,
                   const char* name)
    : QTable(numRows, numCols, parent, name)   /* @0x4553f0 — the 4
                                                  declared params (the
                                                  name rides the stack —
                                                  the 5th value) */
{
    m_flag328 = 0;    /* @0x455404 — the `sb zero,328` (the first own
                         member — the vptr pair follows @0x455408-0x45541c) */
}

void NK2Table::keyPressEvent(QKeyEvent* e)
{
    /* @0x455270 (168 B): the key = lhu[e+16] — Key_Escape (4096) →
     * emit pressEsc(); Key_Enter (4101 = 0x1005) → emit pressEnter();
     * then the gated base call: `if (m_flag328 == 0)
     * QTable::keyPressEvent(e);` — the member != 0 path SWALLOWS the
     * event (@0x4552fc bnez → the bare return). Live: vleCellSet's
     * table sets the flag to 1 (notes 16 §70). The emits: the
     * moc signal emitters @0x5b1154/0x5b1174 (the 32-B activate_signal
     * tails — the signature strings off the 0x5d0000 anchor). */
    switch (e->key()) {
    case Qt::Key_Escape:
        emit pressEsc();
        break;
    case Qt::Key_Enter:
        emit pressEnter();
        break;
    }
    if (m_flag328 == 0)
        QTable::keyPressEvent(e);
}

NK2Table::~NK2Table()
{
    /* The vendor: D0/D1 + the QPD thunks — the standard set (gcc 4.1
     * emits D0/D1/D2 + the _ZThn36_ thunks — the vtable 836 B). */
}

/* round 8eT — the .moc include (MOCGROUPS): the pressEnter/pressEsc
 * emitters + the meta machinery (className @0x5b10b0, staticMetaObject
 * @0x5b1194 324 B, initMetaObject @0x5b1390, metaObject @0x5b1508,
 * metaObjE) — moc generates the identical surface. */
