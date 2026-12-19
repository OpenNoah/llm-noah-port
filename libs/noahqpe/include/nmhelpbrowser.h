/*
 * NMHelpBrowser -- the device's help window: a full-window view with the title bar
 * ("帮助", Close) over a text browser showing the application's help page.
 *
 * The firmware help pages are UTF-8 text with "\r\r\n" line ends and no markup; Qt 2's
 * text view showed them one line per paragraph, which is what this view does (pages with
 * markup are shown as rich text).
 */
#ifndef NOAH_NMHELPBROWSER_H
#define NOAH_NMHELPBROWSER_H

#include "nmtitlebuttonsinterface.h"

#include <QDialog>

class QTextBrowser;
class NMTitleBar;

class NMHelpBrowser : public QDialog, public NMTitleButtonsInterface
{
    Q_OBJECT
public:
    explicit NMHelpBrowser(QWidget *parent = nullptr);
    ~NMHelpBrowser() override;

    bool setFile(const QString &file);

    // Opens the help page over (and with the size of) the parent's window, modal.
    static void showHelp(const QString &file, QWidget *parent);

protected:
    bool event(QEvent *) override;

private:
    NMTitleBar *bar_ = nullptr;
    QTextBrowser *view_ = nullptr;
};

#endif
