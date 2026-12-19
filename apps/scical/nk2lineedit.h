/*
 * NK2LineEdit -- single-line entry field of the SciCal calculator (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class. A QLineEdit subclass with one signal
 * (signalLineEditkeyPressEvent, carrying the key event). The global flag mouseInputFlag
 * (set while a calculator button sends its key event) switches the key filter on.
 */
#ifndef SCICAL_NK2_LINE_EDIT_H
#define SCICAL_NK2_LINE_EDIT_H

#include <QLineEdit>
#include <QString>

// Vendor global (exported by libscical): 1 while a button key event is being delivered.
extern int mouseInputFlag;

class NK2LineEdit : public QLineEdit
{
    Q_OBJECT
public:
    NK2LineEdit(QWidget *parent, const char *name);
    NK2LineEdit(const QString &text, QWidget *parent, const char *name);
    ~NK2LineEdit() override;

    // Qt 2 QLineEdit::setInputMethodEnable (vendor-patched Qt/Embedded).
    void setInputMethodEnable(bool on);

protected:
    void keyPressEvent(QKeyEvent *) override;
    void changeEvent(QEvent *) override;
    void resizeEvent(QResizeEvent *) override;

private:
    void updateQt2TextMargins();

signals:
    void signalLineEditkeyPressEvent(QKeyEvent *);
};

#endif
