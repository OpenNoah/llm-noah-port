#ifndef NK2LINEEDIT_H
#define NK2LINEEDIT_H

/* NK2LineEdit — the NK2 framework's single-line entry field (VLE's flavour;
 * DISTINCT from libscical's NK2LineEdit — that one has a single
 * signalLineEditkeyPressEvent signal and no mouse/focus overrides; VLE's adds
 * the clicked/doubleClicked/focusIn/focusOut/keyPressed signals + the five
 * event overrides. The two live in separate binaries — VLE does NOT link
 * libscical, so no clash).
 *
 * ROUND 8eD (§38dn, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (@0x442e60-0x4431ec + the moc bodies @0x5af7d0-0x5afe90). The class is a
 * plain QLineEdit subclass with NO data members (the ctors @0x4430d8/0x443190
 * are just the QLineEdit base ctor + the two vptrs; the dtor @0x442fd4 is
 * ~QLineEdit + operator delete). The +36 secondary vptr = the QPaintDevice
 * sub-object (QWidget : QObject, QPaintDevice — §38dl).
 *
 * The five event overrides are all the same shape (decode @0x442e60-0x442fd4):
 *   call the QLineEdit base handler, THEN tail-emit the matching signal:
 *     keyPressEvent        → QLineEdit::keyPressEvent        + keyPressed(e)
 *     mousePressEvent      → QLineEdit::mousePressEvent      + clicked()
 *     mouseDoubleClickEvent→ QLineEdit::mouseDoubleClickEvent+ doubleClicked()
 *     focusInEvent         → QLineEdit::focusInEvent         + focusIn()
 *     focusOutEvent        → QLineEdit::focusOutEvent        + focusOut()
 * The five signals (clicked/doubleClicked/focusIn/focusOut 32 B emitters +
 * keyPressed(QKeyEvent*) 500 B) are moc-generated. */

#include <qlineedit.h>
#include <qstring.h>

class NK2LineEdit : public QLineEdit
{
    Q_OBJECT
public:
    /* Vendor ctor @0x443190 (92 B): QLineEdit(parent, name) + the vptrs. */
    NK2LineEdit(QWidget *parent = 0, const char *name = 0);
    /* Vendor ctor @0x4430d8 (92 B): QLineEdit(text, parent, name) + vptrs. */
    NK2LineEdit(const QString &text, QWidget *parent = 0, const char *name = 0);
    ~NK2LineEdit();

signals:
    void focusIn();
    void focusOut();
    void doubleClicked();
    void clicked();
    void keyPressed(QKeyEvent *e);

protected:
    /* the five overrides (base call + signal emission — see the file header) */
    virtual void keyPressEvent(QKeyEvent *e);
    virtual void mousePressEvent(QMouseEvent *e);
    virtual void mouseDoubleClickEvent(QMouseEvent *e);
    virtual void focusInEvent(QFocusEvent *e);
    virtual void focusOutEvent(QFocusEvent *e);
};

#endif /* NK2LINEEDIT_H */