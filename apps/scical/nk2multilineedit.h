/*
 * NK2MultiLineEdit -- the multi-line display of the SciCal scientific page (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class; QPlainTextEdit takes the place of Qt 2's
 * QMultiLineEdit. One signal (calculator_equ_process_signal, emitted on Return or Enter)
 * and one private slot (textChangeEvent, on textChanged: scroll to the end). The key
 * filter: digits replace a lone "0", the arrows and PageUp/PageDown pass through,
 * Backspace on one character leaves "0", '.' only once, other keys are swallowed. The
 * widget is read-only except while a key is handled.
 */
#ifndef SCICAL_NK2_MULTI_LINE_EDIT_H
#define SCICAL_NK2_MULTI_LINE_EDIT_H

#include <QPlainTextEdit>

class NK2MultiLineEdit : public QPlainTextEdit
{
    Q_OBJECT
public:
    NK2MultiLineEdit(QWidget *parent, const char *name);
    ~NK2MultiLineEdit() override;

    // QMultiLineEdit names used by the vendor code.
    QString text() const { return toPlainText(); }
    void setText(const QString &t) { setPlainText(t); }
    void backspace();
    void deselect();

protected:
    void focusInEvent(QFocusEvent *) override;
    void keyPressEvent(QKeyEvent *) override;
    void mouseReleaseEvent(QMouseEvent *) override;

private slots:
    void textChangeEvent();

signals:
    void calculator_equ_process_signal();
};

#endif
