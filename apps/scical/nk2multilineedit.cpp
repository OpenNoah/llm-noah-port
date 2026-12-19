/*
 * NK2MultiLineEdit -- see nk2multilineedit.h. Port of the reverse-engineered class.
 */
#include "nk2multilineedit.h"

#include <QKeyEvent>
#include <QScrollBar>
#include <QString>
#include <QTextCursor>

NK2MultiLineEdit::NK2MultiLineEdit(QWidget *parent, const char *name)
    : QPlainTextEdit(parent)
{
    if (name)
        setObjectName(QString::fromLatin1(name));
    // Qt 2 QMultiLineEdit text placement: lines start at the top of the contents with no
    // margin, 3 pixels in from the left and right (lr_marg), one line per lineSpacing().
    document()->setDocumentMargin(0);
    setViewportMargins(3, 0, 3, 0);
    setBackgroundRole(QPalette::Base);
    setAutoFillBackground(true);        // the margins in the Base colour, as the text area
    connect(this, &QPlainTextEdit::textChanged, this, &NK2MultiLineEdit::textChangeEvent);
}

NK2MultiLineEdit::~NK2MultiLineEdit() = default;

void NK2MultiLineEdit::backspace()
{
    QTextCursor c = textCursor();
    c.deletePreviousChar();
    setTextCursor(c);
}

void NK2MultiLineEdit::deselect()
{
    QTextCursor c = textCursor();
    c.clearSelection();
    setTextCursor(c);
}

void NK2MultiLineEdit::focusInEvent(QFocusEvent *)
{
    // The vendor body is empty (a plain return).
}

// Formula-entry line: digits replace an initial "0"; the arrows and Prior/Next pass through;
// Backspace on one character leaves "0"; '.' only once; Return/Enter is '='; every other
// key is swallowed. The widget is read-only except while a key is handled.
void NK2MultiLineEdit::keyPressEvent(QKeyEvent *e)
{
    setReadOnly(false);
    if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
        emit calculator_equ_process_signal();
        setReadOnly(true);
        return;
    }
    QString txt = text();
    if (e->key() == Qt::Key_0 ||
        e->key() == Qt::Key_1 ||
        e->key() == Qt::Key_2 ||
        e->key() == Qt::Key_3 ||
        e->key() == Qt::Key_4 ||
        e->key() == Qt::Key_5 ||
        e->key() == Qt::Key_6 ||
        e->key() == Qt::Key_7 ||
        e->key() == Qt::Key_8 ||
        e->key() == Qt::Key_9) {
        if (txt.compare(QLatin1String("0")) == 0)      // a digit over the initial "0"
            backspace();
    } else if (e->key() == Qt::Key_Up || e->key() == Qt::Key_Down ||
               e->key() == Qt::Key_PageUp || e->key() == Qt::Key_PageDown) {
    } else if (e->key() == Qt::Key_Backspace) {
        if (int(txt.length()) < 2) {
            setText(QStringLiteral("0"));
            setReadOnly(true);
            return;
        }
    } else if (e->key() == Qt::Key_Period) {
        if (txt.indexOf(QLatin1String(".")) != -1) {
            setReadOnly(true);
            return;
        }
    } else {
        setReadOnly(true);
        return;
    }
    QPlainTextEdit::keyPressEvent(e);
    setReadOnly(true);
}

void NK2MultiLineEdit::mouseReleaseEvent(QMouseEvent *e)
{
    QPlainTextEdit::mouseReleaseEvent(e);
    deselect();
}

void NK2MultiLineEdit::textChangeEvent()
{
    QScrollBar *sb = verticalScrollBar();
    sb->setValue(verticalScrollBar()->maximum());
}
