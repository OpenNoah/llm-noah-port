/*
 * NK2LineEdit -- see nk2lineedit.h.
 *
 * keyPressEvent is the reverse-engineered vendor function (NK2LineEdit::keyPressEvent, vaddr
 * 0x474a4) with the Qt 2 calls replaced by their Qt 6 names: hasMarkedText/markedText ->
 * hasSelectedText/selectedText, QString::find -> indexOf. The two key tables and the text
 * table are local arrays as in the vendor.
 */
#include "nk2lineedit.h"

#include <QKeyEvent>
#include <QEvent>
#include <QResizeEvent>

int mouseInputFlag = 0;

NK2LineEdit::NK2LineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent)
{
    if (name)
        setObjectName(QString::fromLatin1(name));
}

NK2LineEdit::NK2LineEdit(const QString &text, QWidget *parent, const char *name)
    : QLineEdit(text, parent)
{
    if (name)
        setObjectName(QString::fromLatin1(name));
}

NK2LineEdit::~NK2LineEdit() = default;

// Qt 2's QLineEdit placed the text itself (paintEvent/updateOffset, no frame here): the
// baseline at (height + fm.height()) / 2 - fm.descent() - 1 and the text 2 pixels from the
// left and right edges. Qt 6 centres the line box ((height - fm.height() + 1) / 2) and keeps
// 2 more pixels on the right (cursor and bearing). Text margins move Qt 6's text to the Qt 2
// position. The device fonts carry descent + 1 (see scripts/convert-fonts.py), so Qt 6's
// fm.height() is Qt 2's and Qt 2's descent is fm.descent() - 1.
void NK2LineEdit::updateQt2TextMargins()
{
    const QFontMetrics fm(font());
    const int h = height();
    const int qt2Baseline = (h + fm.height()) / 2 - (fm.descent() - 1) - 1;
    int top = 0;
    for (int t = -fm.height(); t <= fm.height(); ++t) {
        if (t + (h - t - fm.height() + 1) / 2 + fm.ascent() == qt2Baseline) {
            top = t;
            break;
        }
    }
    setTextMargins(0, top, -2, 0);
}

void NK2LineEdit::changeEvent(QEvent *e)
{
    if (e->type() == QEvent::FontChange)
        updateQt2TextMargins();
    QLineEdit::changeEvent(e);
}

void NK2LineEdit::resizeEvent(QResizeEvent *e)
{
    updateQt2TextMargins();
    QLineEdit::resizeEvent(e);
}

void NK2LineEdit::setInputMethodEnable(bool on)
{
    setAttribute(Qt::WA_InputMethodEnabled, on);
}

void NK2LineEdit::keyPressEvent(QKeyEvent *e)
{
    if (mouseInputFlag == 0) {
        QWidget::keyPressEvent(e);
        return;
    }
    if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
        mouseInputFlag = 0;
        QWidget::keyPressEvent(e);
        return;
    }
    QString str;
    const int keys[13] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Qt::Key_Backspace,
                           Qt::Key_Delete };
    const QString texts[13] = { QStringLiteral("0"), QStringLiteral("1"), QStringLiteral("2"),
                                QStringLiteral("3"), QStringLiteral("4"), QStringLiteral("5"),
                                QStringLiteral("6"), QStringLiteral("7"), QStringLiteral("8"),
                                QStringLiteral("9"), QStringLiteral("."), QStringLiteral("del"),
                                QStringLiteral("del") };
    const int keys1[19] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Qt::Key_Backspace,
                            Qt::Key_Delete, Qt::Key_Up, Qt::Key_Down, Qt::Key_Left, Qt::Key_Right,
                            Qt::Key_PageUp, Qt::Key_PageDown };
    if (e->key() == Qt::Key_Escape) {
        mouseInputFlag = 0;
        QLineEdit::keyPressEvent(e);
        return;
    }
    bool found = false;
    for (int i = 0; i < 19; i++) {
        if (e->key() == keys1[i]) {
            found = true;
            break;
        }
    }
    if (!found) {                       // not a calculator key
        mouseInputFlag = 0;
        QWidget::keyPressEvent(e);
        return;
    }
    // Editing keys (and Backspace/Delete on a text of two or more characters) go to
    // QLineEdit, except a '.' that is not yet in the unmarked text. Vendor: the Delete
    // test reads the text length twice.
    if (hasSelectedText() || e->key() == Qt::Key_Enter || e->key() == Qt::Key_Left ||
        e->key() == Qt::Key_Right || e->key() == Qt::Key_Up || e->key() == Qt::Key_Down ||
        e->key() == Qt::Key_PageUp || e->key() == Qt::Key_PageDown ||
        (e->key() == Qt::Key_Backspace && text().length() >= 2) ||
        (e->key() == Qt::Key_Delete && text().length() >= 2 && text().length() >= 2)) {
        QString t = text();
        if (e->key() == Qt::Key_Backspace) {
            // Backspace at the start: the cursor moves one right first.
            if (text().length() >= 2 && cursorPosition() == 0 && t.length() != 0)
                setCursorPosition(cursorPosition() + 1);
        }
        if (e->key() == Qt::Key_Delete) {
            // Delete at the end: the cursor moves one left first.
            if (cursorPosition() == int(text().length()) && cursorPosition() == int(t.length()))
                setCursorPosition(cursorPosition() - 1);
        }
        int len = text().length();
        QString m;
        m = selectedText();
        if (len == int(m.length()) && e->key() == '.') {
            mouseInputFlag = 0;         // '.' over the whole text: dropped
            return;
        }
        if (!(t.indexOf(QLatin1Char('.')) != -1 && e->key() == '.' &&
              m.indexOf(QLatin1Char('.')) == -1)) {
            mouseInputFlag = 0;
            QLineEdit::keyPressEvent(e);
            return;
        }
    }
    // Vendor quirk: the search runs 17 entries, 4 past the end of keys (into the texts'
    // data pointers, never equal to a key); every key that gets here is in keys, so the
    // port searches the 13 entries.
    for (int i = 0; i < 13; i++) {
        if (e->key() == keys[i]) {
            str = texts[i];
            break;
        }
    }
    if (hasFocus()) {
        // At the start, '0' and '.' are ignored (the mode stays on).
        if (cursorPosition() == 0 && (e->key() == '0' || e->key() == '.'))
            return;
        int pos = cursorPosition();
        QString t = text();
        if (str.compare(QLatin1String("-")) == 0) {          // never produced by the tables
            t = QString::number(0 - t.toDouble(nullptr), 'g', 14);
            pos++;
        } else if (str.compare(QLatin1String("del")) == 0) {
            if (t.compare(QLatin1String("0")) == 0) {
            } else if (int(t.length()) < 2) {
                t = QStringLiteral("0");
                pos = 1;
            } else {
                t = t.remove(t.length() - 1, 1);
                if (t.compare(QLatin1String("-")) == 0) {
                    t = QStringLiteral("0");
                    pos = 1;
                }
            }
        } else if (str.compare(QLatin1String("clr")) == 0) {   // never produced by the tables
            t = QStringLiteral("0");
            pos = 1;
        } else if (str.compare(QLatin1String(".")) == 0) {
            if (t.indexOf(QLatin1Char('.')) == -1 && int(t.length()) < 14) {
                t = t.insert(cursorPosition(), str);
                pos++;
            }
        } else if (t.compare(QLatin1String("0")) == 0) {
            t = str;                    // a digit replaces a lone "0"
        } else if (int(t.length()) < 14) {
            t = t.insert(cursorPosition(), str);
            pos++;
        }
        setText(t);
        setCursorPosition(pos);
    }
    mouseInputFlag = 0;
}
