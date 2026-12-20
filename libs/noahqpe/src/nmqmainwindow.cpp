#include "nmqmainwindow.h"
#include "edgeresizer.h"

#include "nmhelpbrowser.h"
#include "nmtitlebar.h"
#include "noahpaths.h"

#include <QCoreApplication>
#include <QEvent>
#include <QIcon>

NMQMainWindow::NMQMainWindow(QWidget *parent, Qt::WindowFlags f, bool hasTaskBar)
    : QMainWindow(parent, f | Qt::Window | Qt::FramelessWindowHint)
{
    isTaskBarVisible = hasTaskBar;
    bar_ = new NMTitleBar(this, this);
    bar_->setHelpVisible(false);
    setMenuWidget(bar_);
    connect(bar_, &NMTitleBar::closeClicked, this, [this] { close(); });
    connect(bar_, &NMTitleBar::helpClicked, this, [this] { showHelp(); });
}

NMQMainWindow::~NMQMainWindow() = default;

void NMQMainWindow::setContextHelp(bool on)
{
    bar_->setHelpVisible(on);
}

void NMQMainWindow::setResizable(bool on)
{
    if (!resizer_)
        resizer_ = new Noah::EdgeResizer(this);
    resizer_->setEnabled(on);
}

void NMQMainWindow::showHelp()
{
    const QString file = Noah::helpFile(QCoreApplication::applicationName(), objectName());
    NMHelpBrowser::showHelp(file, this);
}

bool NMQMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::WindowTitleChange && bar_)
        bar_->update();
    return QMainWindow::event(e);
}
