#ifndef NK2TABLE_H
#define NK2TABLE_H

#include <qtable.h>
#include <qevent.h>

/* NK2Table — the vendor's table subclass (initUI's data grids).
 *
 * ROUND 8eT (§38ed, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (ctor C1(int, int, QWidget*, char*) @0x4553d0 96 B, keyPressEvent
 * @0x455270 168 B, the pressEnter/pressEsc signal emitters @0x5b1154/
 * 0x5b1174 32 B each, D0/D1, the moc @0x5b10b0-0x5b1508 + _ZTV
 * @0x63e108 836 B).
 *
 * BASE CHAIN: NK2Table : QTable : QScrollView (qtable.h:156 — the OLD
 * Qt 2.x table class — NOT QTableView!). sizeof(QTable) = 328 (probed
 * via the compile-only negative-array trick) → the ctor's `sb zero,
 * 328` = the FIRST OWN MEMBER: unsigned char m_flag328 (the NK2Multi-
 * LineEdit m_flag328 pattern — and NOTHING else in the class ever
 * writes it → ALWAYS 0 → the keyPressEvent's base-call gate always
 * passes — vestigial, reproduced literally).
 *
 * THE ctor @0x4553d0: QTable::QTable(numRows, numCols, parent, name)
 * (qtable.h:169 — the 4 declared params: a0=this hidden + a1-a3 + the
 * name on the stack) → `m_flag328 = 0` → the vptr pair (+0 = vtable+8,
 * +36 = vtable+800 — the QPD secondary).
 *
 * keyPressEvent @0x455270: the key = lhu[e+16] — if Key_Escape (4096)
 * → emit pressEsc(); else if Key_Enter (4101 = 0x1005) → emit
 * pressEnter(); then `if (m_flag328 == 0) QTable::keyPressEvent(e);`
 * (the member != 0 path SWALLOWS the event — dead: the member is
 * always 0). The emits are the moc signal emitters (the 32-B
 * activate_signal tails @0x5b1154/0x5b1174 — the signature strings
 * "pressEnter()"/"pressEsc()" off the 0x5d0000 anchor).
 *
 * The vtable: 836 B (the QTable base's large vtable + the keyPressEvent
 * override — ours must match).
 */
class NK2Table : public QTable
{
    Q_OBJECT
public:
    NK2Table(int numRows, int numCols, QWidget* parent = 0,
             const char* name = 0);
    ~NK2Table();

signals:
    void pressEsc();     /* the moc emitter @0x5b1174 (32 B) */
    void pressEnter();   /* the moc emitter @0x5b1154 (32 B) */

protected:
    void keyPressEvent(QKeyEvent*);   /* @0x455270 (168 B) — override */

public:
    /* +328 — the first own member (sizeof(QTable) = 328 probed). The
     * ctor clears it; keyPressEvent passes keys to QTable only while it
     * is 0. vleCellSet::initValue sets it to 1 directly (so the member
     * is public), making that table swallow every key after the
     * Escape/Enter signals. */
    bool m_flag328;
};

#endif /* NK2TABLE_H */