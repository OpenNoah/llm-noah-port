#include "nmqdialog.h"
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

// The filter on the native window, a separate object so that subclasses' eventFilter()
// overrides do not hide it.
class NMQDialogEdges : public QObject
{
public:
    explicit NMQDialogEdges(NMQDialog *d) : QObject(d), dialog_(d) {}
    bool eventFilter(QObject *o, QEvent *e) override
    {
        return o == dialog_->windowHandle() && dialog_->edgeEvent(e);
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
    if (on && !maximized_) {
        setMinimumSize(size());
        setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
        installEdgeFilter();
    } else if (!on) {
        setFixedSize(size());
    }
}

void NMQDialog::installEdgeFilter()
{
    // The native window sees every mouse event before the widgets under the cursor do, so
    // the edges (the decoration borders and a little of the content next to them) resize
    // whichever widget lies there.
    if (filterInstalled_ || !windowHandle())
        return;
    windowHandle()->installEventFilter(new NMQDialogEdges(this));
    filterInstalled_ = true;
}

Qt::Edges NMQDialog::edgesAt(const QPointF &pos) const
{
    const qreal m = 5;       // the grab margin
    const qreal c = 12;      // corners: the grab margin along the other edge
    Qt::Edges e;
    const bool l = pos.x() < m, r = pos.x() >= width() - m;
    const bool t = pos.y() < m, b = pos.y() >= height() - m;
    const bool lc = pos.x() < c, rc = pos.x() >= width() - c;
    const bool tc = pos.y() < c, bc = pos.y() >= height() - c;
    if (l || (lc && (t || b)))
        e |= Qt::LeftEdge;
    if (r || (rc && (t || b)))
        e |= Qt::RightEdge;
    if (t || (tc && (l || r)))
        e |= Qt::TopEdge;
    if (b || (bc && (l || r)))
        e |= Qt::BottomEdge;
    return e;
}

static Qt::CursorShape edgeCursor(Qt::Edges e)
{
    if (e == (Qt::LeftEdge | Qt::TopEdge) || e == (Qt::RightEdge | Qt::BottomEdge))
        return Qt::SizeFDiagCursor;
    if (e == (Qt::RightEdge | Qt::TopEdge) || e == (Qt::LeftEdge | Qt::BottomEdge))
        return Qt::SizeBDiagCursor;
    if (e & (Qt::LeftEdge | Qt::RightEdge))
        return Qt::SizeHorCursor;
    return Qt::SizeVerCursor;
}

bool NMQDialog::edgeEvent(QEvent *e)
{
    if (!resizable_ || maximized_)
        return false;
    const QEvent::Type t = e->type();
    if (t != QEvent::MouseMove && t != QEvent::MouseButtonPress && t != QEvent::MouseButtonRelease
        && t != QEvent::Leave)
        return false;
    if (t == QEvent::Leave) {
        if (hoverEdges_ && !dragEdges_) {
            hoverEdges_ = {};
            windowHandle()->unsetCursor();
        }
        return false;
    }
    auto *me = static_cast<QMouseEvent *>(e);
    if (dragEdges_) {
        // The manual resize: the dragged edges follow the cursor, down to the minimum size.
        if (t == QEvent::MouseButtonRelease) {
            dragEdges_ = {};
            return true;
        }
        if (t != QEvent::MouseMove)
            return true;
        const QPointF d = me->globalPosition() - dragStart_;
        QRect g = dragGeometry_;
        const QSize mn = minimumSize();
        if (dragEdges_ & Qt::LeftEdge)
            g.setLeft(qMin(g.left() + qRound(d.x()), g.right() + 1 - mn.width()));
        if (dragEdges_ & Qt::RightEdge)
            g.setRight(qMax(g.right() + qRound(d.x()), g.left() + mn.width() - 1));
        if (dragEdges_ & Qt::TopEdge)
            g.setTop(qMin(g.top() + qRound(d.y()), g.bottom() + 1 - mn.height()));
        if (dragEdges_ & Qt::BottomEdge)
            g.setBottom(qMax(g.bottom() + qRound(d.y()), g.top() + mn.height() - 1));
        setGeometry(g);
        return true;
    }
    if (me->buttons() & ~me->button() & Qt::LeftButton)
        return false;                       // a drag started elsewhere
    const Qt::Edges edges = edgesAt(me->position());
    if (t == QEvent::MouseMove && !(me->buttons() & Qt::LeftButton)) {
        if (edges != hoverEdges_) {
            hoverEdges_ = edges;
            if (edges)
                windowHandle()->setCursor(edgeCursor(edges));
            else if (QWidget *w = childAt(me->position().toPoint()))
                windowHandle()->setCursor(w->cursor());
            else
                windowHandle()->unsetCursor();
        }
        return false;
    }
    if (t == QEvent::MouseButtonPress && me->button() == Qt::LeftButton && edges) {
        if (!windowHandle()->startSystemResize(edges)) {
            dragEdges_ = edges;
            dragStart_ = me->globalPosition();
            dragGeometry_ = geometry();
        }
        return true;
    }
    return false;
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
    if (resizable_ && !maximized_)
        installEdgeFilter();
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
