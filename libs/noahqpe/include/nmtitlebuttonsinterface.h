/*
 * NMTitleButtonsInterface -- the NP1501 custom title-bar buttons (vendor libNMGui).
 *
 * A window that inherits this interface supplies the pictures, widths and click handling
 * of up to fifteen extra title-bar buttons (ExtraA..ExtraO); the window decoration draws
 * them next to the Help and Close buttons. On the host the decoration is NMTitleBar.
 *
 * Port additions: UpdateTitleBar() repaints the title bar (the vendor applications post a
 * QPaintEvent for the title strip to the window's QWSManager for that); SetCustomButtons()
 * repaints it too.
 */
#ifndef NOAH_NMTITLEBUTTONSINTERFACE_H
#define NOAH_NMTITLEBUTTONSINTERFACE_H

#include "windowdecorationinterface.h"

#include <QImage>
#include <QPointer>
#include <QString>

class NMTitleBar;

class NMTitleButtonsInterface
{
public:
    NMTitleButtonsInterface();
    virtual ~NMTitleButtonsInterface();

    void SetTitleVisible(bool isVisible);
    bool IsTitleVisible();
    void SetCustomButtons(unsigned int);
    int GetCustomButtons() const;
    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    // <= 0: the theme's width (the OK button picture).
    virtual int GetButtonWidth(WindowDecorationInterface::Button);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);

    void UpdateTitleBar();
    void setTitleBar(NMTitleBar *bar);
    NMTitleBar *titleBar() const;

protected:
    bool isTaskBarVisible;

private:
    unsigned int dwCustomButtons;
    bool bHasTitle;
    QPointer<NMTitleBar> bar_;
};

#endif
