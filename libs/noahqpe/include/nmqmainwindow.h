/*
 * NMQMainWindow -- QMainWindow with the NP1501 title bar (vendor libNMGui).
 *
 * The window is frameless; its menu widget is an NMTitleBar that draws the device's title
 * bar with this window's custom title-bar buttons (NMTitleButtonsInterface), Help and
 * Close. The central widget is the device's client area.
 *
 *  - setContextHelp(true) is the vendor WStyle_ContextHelp flag: it shows the Help button.
 *    Help opens NMHelpBrowser on the window's help page (Noah::helpFile with the
 *    application name and the window's objectName(), as the device's help lookup).
 *  - Close closes the window.
 */
#ifndef NOAH_NMQMAINWINDOW_H
#define NOAH_NMQMAINWINDOW_H

#include "nmtitlebuttonsinterface.h"

#include <QMainWindow>

class NMTitleBar;
namespace Noah { class EdgeResizer; }

class NMQMainWindow : public QMainWindow, public NMTitleButtonsInterface
{
    Q_OBJECT
public:
    explicit NMQMainWindow(QWidget *parent = nullptr, Qt::WindowFlags f = {}, bool hasTaskBar = false);
    ~NMQMainWindow() override;

    void setContextHelp(bool on);
    // A desktop addition: the edges and corners resize the window (Noah::EdgeResizer),
    // down to its minimum size (set it, e.g. the device size, before).
    void setResizable(bool on);
    // Shows the help page of this window (called by the Help button).
    virtual void showHelp();

protected:
    bool event(QEvent *) override;

private:
    NMTitleBar *bar_ = nullptr;
    Noah::EdgeResizer *resizer_ = nullptr;
};

#endif
