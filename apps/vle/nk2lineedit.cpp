/* NK2LineEdit — round 8eD (§38dn): the real decode (a plain QLineEdit
 * subclass, NO data members; the five event overrides = the base call + the
 * signal emission). Dead behind the integrity gate. See nk2lineedit.h +
 * notes/16-vle.md §38dn. */

#include "nk2lineedit.h"

/* Vendor ctor @0x443190: QLineEdit(parent) + the two vptrs
 * (primary @0x63d678, the QPaintDevice secondary @0x63d670+444). */
NK2LineEdit::NK2LineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent)
{
}

/* Vendor ctor @0x4430d8: QLineEdit(text, parent) + the vptrs. */
NK2LineEdit::NK2LineEdit(const QString &text, QWidget *parent, const char *name)
    : QLineEdit(text, parent)
{
}

/* Vendor dtor @0x442fd4: the vtable reset + ~QLineEdit + operator delete
 * (no members — the automatic ~QLineEdit is the whole teardown). */
NK2LineEdit::~NK2LineEdit()
{
}

/* The five overrides — each: the QLineEdit base handler FIRST, then the
 * matching signal (the vendor tail-calls the signal emitter). Decodes
 * @0x442e60 (keyPressEvent), @0x442eb4 (mousePressEvent), @0x442efc
 * (mouseDoubleClickEvent), @0x442f44 (focusOutEvent), @0x442f8c
 * (focusInEvent). */
void NK2LineEdit::keyPressEvent(QKeyEvent *e)
{
    QLineEdit::keyPressEvent(e);
    keyPressed(e);
}

void NK2LineEdit::mousePressEvent(QMouseEvent *e)
{
    QLineEdit::mousePressEvent(e);
    clicked();
}

void NK2LineEdit::mouseDoubleClickEvent(QMouseEvent *e)
{
    QLineEdit::mouseDoubleClickEvent(e);
    doubleClicked();
}

void NK2LineEdit::focusInEvent(QFocusEvent *e)
{
    QLineEdit::focusInEvent(e);
    focusIn();
}

void NK2LineEdit::focusOutEvent(QFocusEvent *e)
{
    QLineEdit::focusOutEvent(e);
    focusOut();
}

/* round 8eD — the .moc include (MOCGROUPS): the five signals + the meta
 * machinery (className/staticMetaObject/initMetaObject/metaObject/metaObj). */
