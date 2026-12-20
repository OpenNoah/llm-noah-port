#include "nmqdialog.h"
#include "edgeresizer.h"
#include "qpeapplication.h"
#include <QCoreApplication>
#include "noahpaths.h"
#include "nmhelpbrowser.h"

#include "nmtitlebar.h"
#include "noahtheme.h"

#include <QEvent>
#include <QGuiApplication>
#include <QPaintEvent>
#include <QPainter>
#include <QScreen>
#include <QWindow>
#include <QMouseEvent>

// The client area: the dialog's background (Qt 2 setBackgroundPixmap: the picture tiled,
// else the palette background) and NMQDialog::paintClient over it.
class NMQDialogClient : public QWidget
{
public:
    explicit NMQDialogClient(NMQDialog *dialog) : QWidget(dialog), dialog_(dialog)
    {
        setAutoFillBackground(true);
    }

protected:
    void paintEvent(QPaintEvent *e) override
    {
        QPainter p(this);
        const QPixmap &pm = dialog_->bgPixmap;
        if (!pm.isNull()) {
            // Tiled (Qt 2); the vendor pictures are as large as the device's client area.
            // Below the picture in a larger window (a desktop), its bottom row continues
            // it: the pictures are vertical stripes over a vertical gradient, which tile
            // across but not down.
            p.setClipRect(e->rect());
            p.drawTiledPixmap(QRect(0, 0, width(), qMin(height(), pm.height())), pm);
            if (height() > pm.height())
                p.drawTiledPixmap(QRect(0, pm.height(), width(), height() - pm.height()),
                                  pm.copy(0, pm.height() - 1, pm.width(), 1));
        }
        dialog_->paintClient(p);
    }

private:
    NMQDialog *dialog_;
};

NMQDialog::NMQDialog(QWidget *parent, bool modal, Qt::WindowFlags f)
    : QDialog(parent, f | Qt::Dialog | Qt::FramelessWindowHint)
{
    setModal(modal);
    bar_ = new NMTitleBar(this, this);
    bar_->setHelpVisible(false);
    client_ = new NMQDialogClient(this);
    connect(bar_, &NMTitleBar::closeClicked, this, [this] { reject(); });
    // Opie's context help: the help page of the application and the window's name.
    connect(bar_, &NMTitleBar::helpClicked, this, [this] {
        NMHelpBrowser::showHelp(Noah::helpFile(QCoreApplication::applicationName(), objectName()), this);
    });
}

NMQDialog::~NMQDialog() = default;

void NMQDialog::setBackgroundPixmap(const QPixmap &pm)
{
    bgPixmap = pm;
    client_->update();
}

void NMQDialog::setContextHelp(bool on)
{
    bar_->setHelpVisible(on);
}

void NMQDialog::setCloseIsBack(bool on)
{
    bar_->setCloseIsBack(on);
}

void NMQDialog::setClientSize(int w, int h)
{
    const QSize s(w + BorderLeft + BorderRight, h + BorderTop + NMTitleBar::TitleHeight + BorderBottom);
    if (resizable_ && !maximized_) {
        setMinimumSize(s);
        setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
        resize(s);
    } else {
        setFixedSize(s);
    }
}

void NMQDialog::setResizable(bool on)
{
    if (resizable_ == on)
        return;
    resizable_ = on;
    if (!resizer_)
        resizer_ = new Noah::EdgeResizer(this);
    resizer_->setEnabled(on && !maximized_);
    if (on && !maximized_) {
        setMinimumSize(size());
        setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    } else if (!on) {
        setFixedSize(size());
    }
}



QSize NMQDialog::clientSize() const
{
    return client_->size();
}

namespace {

// The "screen" a maximized window fills and dialogs are kept on. On a device-sized display
// (QPEApplication::showMainWidget maximizes the main window there) that is the screen. On a
// desktop the main window is a normal window of the device's size, and it stands for the
// device screen: its title bar and client area for a decorated main window (whose borders
// lie off the device screen), else its client area.
QRect deviceScreen(const QWidget *self)
{
    const QScreen *s = QGuiApplication::primaryScreen();
    if (!s)
        return QRect(0, 0, 320, 240);
    if (s->geometry().width() <= 350)
        return s->availableGeometry();
    const QWidget *top = nullptr;
    if (auto *app = qobject_cast<QPEApplication *>(QCoreApplication::instance()))
        top = app->mainWidget();
    if (!top || top == self || !top->isVisible())
        top = self->parentWidget() ? self->parentWidget()->window() : nullptr;
    if (!top || top == self || !top->isVisible())
        return s->availableGeometry();
    if (auto *d = qobject_cast<const NMQDialog *>(top))
        return QRect(d->client()->mapToGlobal(QPoint(0, -NMTitleBar::TitleHeight)),
                     QSize(d->client()->width(), d->client()->height() + NMTitleBar::TitleHeight));
    return top->geometry();
}

} // namespace

void NMQDialog::showQpeMaximized()
{
    const QRect area = deviceScreen(this);
    placed_ = true;
    maximized_ = true;
    if (resizer_)
        resizer_->setEnabled(false);
    setClientSize(area.width(), area.height() - NMTitleBar::TitleHeight);
    move(area.x() - BorderLeft, area.y() - BorderTop);
    show();
    // Qt/Embedded activates a top-level window when it is shown (keyboard focus to its
    // focus widget); without a window manager (X11 kiosk, Xvfb) Qt 6 does not.
    raise();
    activateWindow();
}

bool NMQDialog::event(QEvent *e)
{
    if (e->type() == QEvent::WindowTitleChange && bar_)
        bar_->update();
    return QDialog::event(e);
}

void NMQDialog::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const Noah::ThemeColors &c = Noah::themeColors();
    p.fillRect(rect(), c.selectBackground);
    p.setPen(c.foreground);
    p.drawRect(rect().adjusted(0, 0, -1, -1));
}

void NMQDialog::resizeEvent(QResizeEvent *e)
{
    // The decoration's title strip spans the client columns (QPEDecoration region Title).
    bar_->setGeometry(BorderLeft, BorderTop, width() - BorderLeft - BorderRight, NMTitleBar::TitleHeight);
    client_->setGeometry(BorderLeft, BorderTop + NMTitleBar::TitleHeight,
                         width() - BorderLeft - BorderRight,
                         height() - BorderTop - NMTitleBar::TitleHeight - BorderBottom);
    QDialog::resizeEvent(e);
}

void NMQDialog::showEvent(QShowEvent *e)
{
    if (!placed_) {
        placed_ = true;
        QRect area;
        if (parentWidget()) {
            // Qt 2 centres over the parent's top-level widget, which under Qt/Embedded is
            // the client area (the decoration is outside it).
            QWidget *top = parentWidget()->window();
            if (auto *d = qobject_cast<NMQDialog *>(top))
                area = QRect(d->client()->mapToGlobal(QPoint(0, 0)), d->client()->size());
            else
                area = top->frameGeometry();
        }
        else
            area = deviceScreen(this);
        if (area.isValid()) {
            const QSize cs(width() - BorderLeft - BorderRight,
                           height() - BorderTop - NMTitleBar::TitleHeight - BorderBottom);
            // Qt 2 QDialog::show: the frame position p = centre - half the client size - the
            // decoration offset (extraw, extrah), in integers; then, against the desktop,
            // p.x + extraw + client width <= desktop width, else p.x = width - client width
            // - extraw, and p.x >= 0 (likewise for y). A dialog as tall as the screen
            // (rmanager: 214 + title) therefore has its frame at y 0, title bar visible.
            const int extraw = BorderLeft, extrah = BorderTop + NMTitleBar::TitleHeight;
            const QRect desk = deviceScreen(this);
            QPoint p(area.x() + area.width() / 2 - cs.width() / 2 - extraw,
                     area.y() + area.height() / 2 - cs.height() / 2 - extrah);
            if (p.x() + extraw + cs.width() > desk.right() + 1)
                p.setX(desk.right() + 1 - cs.width() - extraw);
            if (p.x() < desk.x())
                p.setX(desk.x());
            if (p.y() + extrah + cs.height() > desk.bottom() + 1)
                p.setY(desk.bottom() + 1 - cs.height() - extrah);
            if (p.y() < desk.y())
                p.setY(desk.y());
            move(p);
        }
    }
    QDialog::showEvent(e);
}
