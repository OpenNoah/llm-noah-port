#ifndef NK2WAITDIALOG_H
#define NK2WAITDIALOG_H

#include <qlabel.h>
#include <qtimer.h>
#include <qevent.h>

/* NK2WaitDialog — the vendor's wait dialog ("Waiting please" + the
 * animated "..." accumulation + the 3-minute timeout).
 *
 * ROUND 8eU (§38ee, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (ctor C1 @0x453bfc 816 B, start @0x45345c 768 B, procOneStep
 * @0x453308 340 B, stop @0x452f28 144 B, paintEvent @0x452f00 40 B,
 * D0 @0x45375c 408 B, D1 @0x4538f4 388 B, tr @0x5b0f84 92 B, the moc
 * @0x5b0d00-0x5b1090, _ZTV @0x63dee8 524 B). The callers =
 * VLEMainWindow::procSave()/openFromFile() (the new(244) @0x51e41c —
 * sizeof = 244 = QLabel 228 + the four 4-byte members ✓).
 *
 * BASE CHAIN: NK2WaitDialog : QLabel — the ctor @0x453c24 calls
 * QLabel::QLabel(parent, name, WFlags 0x00802013 = WRepaintNoErase |
 * WStyle_Dialog | WStyle_Customize | WType_Modal | WType_TopLevel; it was
 * misread as 0x80002013 until 2026-12-18).
 *
 * MEMBER MAP: +228 QString m_text (the ctor copy-constructs from
 * param 1 — tr("Waiting please") @0x5ccf7c when empty), +232 int
 * m_step232 (procOneStep sets 3), +236 QTimer* m_timer50 (the 50-ms
 * one-shot → procOneStep), +240 QTimer* m_timer180s (the 180000-ms
 * one-shot → stop — the 3-minute timeout).
 *
 * paintEvent @0x452f00 (40 B) = the null-guarded TAIL to
 * QFrame::paintEvent — the §9c-resolved slot 0x6448a4 → dynsym[21]
 * (the colour family's slot — 8eQ). start() does
 * qApp->installEventFilter(this) (the §9c-resolved qApp slot — the
 * filter is NEVER consumed — no eventFilter override exists in the
 * vendor — the literal no-op install reproduced). The ctor's
 * setGeometry reads the unit's static QRect @0x647A94, set to
 * QRect(64, 79, 192, 56) by the .ctors initialiser 0x452fb8 (corrected
 * 2026-12-18: it was misread as a dead function and the rect as zero).
 */
class NK2WaitDialog : public QLabel
{
    Q_OBJECT
public:
    NK2WaitDialog(const QString& text, QWidget* parent = 0,
                  const char* name = 0);
    ~NK2WaitDialog();

    void start();

public slots:
    void stop();          /* SLOT("1stop()" @0x5ccf64) — the 180-s timeout timer */

protected slots:
    void procOneStep();   /* SLOT("1procOneStep()" @0x5ccf54) — the 50-ms timer */

protected:
    void paintEvent(QPaintEvent*);   /* @0x452f00 — the §9c-resolved tail */

private:
    QString m_text;      /* +228 — the display text (the ctor's param 1) */
    int     m_step232;   /* +232 — procOneStep sets 3 (the step marker) */
    QTimer* m_timer50;   /* +236 — 50-ms one-shot → procOneStep */
    QTimer* m_timer180s; /* +240 — 180000-ms one-shot → stop */
};

#endif /* NK2WAITDIALOG_H */