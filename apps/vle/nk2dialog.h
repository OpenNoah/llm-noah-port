/*
 * NK2Dialog -- the base of VLE's windows and dialogs: a decorated dialog (NMQDialog) whose
 * title-bar buttons are NK2SkinButtons kept in a hidden MyToolBar (the window decoration asks
 * this class for their pictures, widths and clicks), with a caption shortened to fit.
 */
#ifndef NK2DIALOG_H
#define NK2DIALOG_H

#include "nmqdialog.h"
#include "mytoolbar.h"

class NK2SkinButton;
class QBoxLayout;

class NK2Dialog : public NMQDialog
{
    Q_OBJECT
public:
    // flags: bit 0 = no task bar; bit 6 (0x40): the application quits when the window closes
    NK2Dialog(QWidget *parent = nullptr, const char *name = nullptr, unsigned flags = 0, bool modal = false);
    ~NK2Dialog() override;

    QImage GetButtonImage(WindowDecorationInterface::Button, int) const override;
    int GetButtonIntervalWidth(WindowDecorationInterface::Button) override;
    int GetButtonWidth(WindowDecorationInterface::Button) override;
    QString GetButtonTip(WindowDecorationInterface::Button) override;
    void ButtonClicked(WindowDecorationInterface::Button) override;

    void setCaption(const QString &);
    void resetCaption();
    MyToolBar *customBar() const { return m_customBar; }
    int buttonNo(WindowDecorationInterface::Button) const;
    void setCentralWidget(QWidget *);
    // Under the application style sheet a widget does not take its parent's font (Qt 2 did):
    // sets the dialog's font on every widget in it. Call after the widgets are created.
    void applyFontToChildren();
    // The vendor's exec(bool): exec() with the window already shown maximized
    int exec(bool maximized);
    int exec() override { return exec(false); }

public slots:
    void repaintTitleBar();

private slots:
    void titleBarChildInserted(QWidget *);
    void titleBarChildRemoved(QWidget *);

protected:
    void keyPressEvent(QKeyEvent *) override;
    void resizeEvent(QResizeEvent *) override;

private:
    unsigned m_flags;
    int m_btnBase = 0;
    MyToolBar *m_customBar;
    QString m_caption;
};

#endif
