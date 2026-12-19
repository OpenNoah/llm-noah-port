#include "nmtitlebuttonsinterface.h"

#include "nmtitlebar.h"

NMTitleButtonsInterface::NMTitleButtonsInterface()
    : isTaskBarVisible(false), dwCustomButtons(0), bHasTitle(true)
{
}

NMTitleButtonsInterface::~NMTitleButtonsInterface() = default;

void NMTitleButtonsInterface::SetTitleVisible(bool isVisible)
{
    bHasTitle = isVisible;
    if (bar_)
        bar_->setVisible(isVisible);
}

bool NMTitleButtonsInterface::IsTitleVisible()
{
    return bHasTitle;
}

void NMTitleButtonsInterface::SetCustomButtons(unsigned int buttons)
{
    dwCustomButtons = buttons;
    UpdateTitleBar();
}

int NMTitleButtonsInterface::GetCustomButtons() const
{
    return int(dwCustomButtons);
}

QString NMTitleButtonsInterface::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString();
}

QImage NMTitleButtonsInterface::GetButtonImage(WindowDecorationInterface::Button, int) const
{
    return QImage();
}

void NMTitleButtonsInterface::ButtonClicked(WindowDecorationInterface::Button)
{
}

int NMTitleButtonsInterface::GetButtonWidth(WindowDecorationInterface::Button)
{
    return -1;
}

int NMTitleButtonsInterface::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

QString NMTitleButtonsInterface::GetButtonTip(WindowDecorationInterface::Button)
{
    return QString();
}

void NMTitleButtonsInterface::UpdateTitleBar()
{
    if (bar_)
        bar_->update();
}

void NMTitleButtonsInterface::setTitleBar(NMTitleBar *bar)
{
    bar_ = bar;
}

NMTitleBar *NMTitleButtonsInterface::titleBar() const
{
    return bar_;
}
