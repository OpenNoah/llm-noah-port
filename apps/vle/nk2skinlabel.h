#ifndef NK2SKINLABEL_H
#define NK2SKINLABEL_H

#include <qlabel.h>
#include <qpixmap.h>
#include <qstring.h>

class QPainter;
class QMouseEvent;

/* NK2SkinLabel — the three-state pixmap label/button (initUI's toolbar:
 * the 创建新实验/打开实验范例/学习指引 buttons of VLEMainWindow).
 *
 * ROUND 8eP (§38dz, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (ctor C1 @0x4585d8 600 B, drawContents @0x458340 664 B,
 * mousePressEvent @0x457c80 100 B, mouseReleaseEvent @0x457ce4 188 B,
 * clicked @0x5b2424 32 B, D1 @0x457ec8 272 B, D0 @0x457da0 296 B, the QPD
 * thunks @0x458830/0x458854 36 B, _ZTV @0x63e958 524 B, the moc
 * @0x5b2380-0x5b26b0). THE vldeps.h STUB (a QWidget-base placeholder) is
 * REPLACED by this full class.
 *
 * BASE CHAIN: NK2SkinLabel : QLabel : QFrame : QWidget. NOTE: in this
 * tree QLabel IS QFrame-based (qlabel.h:50 `class Q_EXPORT QLabel :
 * public QFrame`) — so the ctor's setLineWidth/setMidLineWidth/setMargin
 * calls are LEGAL INHERITED QFrame methods (qframe.h:98/101/...), NOT
 * type-confusion. The vendor ctor @0x458604 calls
 * QLabel::QLabel(QWidget-, char const-, unsigned int) (qlabel.h:61 —
 * parent, name, WFlags f=0).
 *
 * MEMBER MAP (the ctor + the handlers; sizeof = 280 — the caller's
 * new(280) @0x4c9274):
 *   +228 QPixmap  m_pmN    (the normal pixmap — ctor param 2, copy-ctor)
 *   +244 QPixmap  m_pmC    (the clicked/pressed pixmap — param 3)
 *   +260 QPixmap  m_pmG    (the gray pixmap — param 4)
 *   +276 unsigned char m_state (the state byte — lbu/sb @276)
 *   (QLabel base = 228 — ltext/lpixmap(QPixmap*)/lmovie/lbuddy; the
 *   lpixmap POINTER @+192 is the CURRENT pixmap — setPixmap(m_pmN) in
 *   the ctor, swapped by the mouse handlers.)
 *
 * THE CTOR's `text` PARAM (param 5 — QString const&) IS DEAD: the
 * machine never reads the stack slot [entry_sp+20] (the QPixmap copies
 * read param 4 @+16 and the QLabel-name reads param 6 @+24; the
 * [entry_sp+16] slot is param 4 — standard o32: this=a0 hidden,
 * params 1-3 = a1-a3, params 4-6 = the stack). Reproduced literally
 * (the parameter kept — the signature must match the vendor's mangling).
 *
 * m_state IS VESTIGIAL: NOTHING ever sets it non-zero (the ctor sets 0;
 * mouseRelease re-sets 0) — the guards always pass; mouseRelease's else
 * branch (setPixmap(m_pmG)) is dead but reproduced literally.
 *
 * drawContents IS VIRTUAL — vtable slot [108] (QFrame::drawContents,
 * qframe.h:113 protected virtual — reached via QFrame::paintEvent
 * [75] in the paint chain — NOT dead code). The vtable (524 B = 131
 * slots): D1[2]/D0[3], metaObject[6]/className[7], initMetaObject[11],
 * mousePress[64]/mouseRelease[65], drawContents[108], the QLabel
 * setters [112-119] (setPixmap[116] — the virtual the mouse handlers
 * call), the QPD secondary block (offset-to-top -36 @120, the dtor
 * thunks @122/123, the QPD methods @124-130).
 */
class NK2SkinLabel : public QLabel
{
    Q_OBJECT
public:
    NK2SkinLabel(QWidget* parent, const QPixmap& n, const QPixmap& c,
                 const QPixmap& g, const QString& text, const char* name = 0);
    ~NK2SkinLabel();

signals:
    void clicked();    /* the moc emitter @0x5b2424 (32 B —
                          QObject::activate_signal); tail-emitted by
                          mouseReleaseEvent after processEvents */

protected:
    virtual void drawContents(QPainter*);     /* @0x458340 — vtable[108] */
    virtual void mousePressEvent(QMouseEvent*);   /* @0x457c80 — vtable[64] */
    virtual void mouseReleaseEvent(QMouseEvent*); /* @0x457ce4 — vtable[65] */

private:
    QPixmap       m_pmN;     /* +228 — the normal-state pixmap */
    QPixmap       m_pmC;     /* +244 — the clicked-state pixmap */
    QPixmap       m_pmG;     /* +260 — the gray-state pixmap */
    unsigned char m_state;   /* +276 — vestigial state byte (always 0) */
};

#endif /* NK2SKINLABEL_H */