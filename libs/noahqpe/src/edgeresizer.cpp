#include "edgeresizer.h"

#include <QEvent>
#include <QMouseEvent>
#include <QWidget>
#include <QWindow>

namespace Noah {

EdgeResizer::EdgeResizer(QWidget *window) : QObject(window), w_(window)
{
    // The native window exists once the widget is shown (or created).
    w_->installEventFilter(this);
    installOnWindow();
}

void EdgeResizer::setEnabled(bool on)
{
    enabled_ = on;
    if (!on && hoverEdges_ && w_->windowHandle()) {
        hoverEdges_ = {};
        w_->windowHandle()->unsetCursor();
    }
    dragEdges_ = {};
}

void EdgeResizer::installOnWindow()
{
    if (installed_ || !w_->windowHandle())
        return;
    w_->windowHandle()->installEventFilter(this);
    installed_ = true;
}

bool EdgeResizer::eventFilter(QObject *o, QEvent *e)
{
    if (o == w_) {
        if (e->type() == QEvent::Show || e->type() == QEvent::WinIdChange)
            installOnWindow();
        return false;
    }
    return o == w_->windowHandle() && windowEvent(e);
}

Qt::Edges EdgeResizer::edgesAt(const QPointF &pos) const
{
    const qreal m = 5;       // the grab margin
    const qreal c = 12;      // corners: the grab margin along the other edge
    Qt::Edges e;
    const bool l = pos.x() < m, r = pos.x() >= w_->width() - m;
    const bool t = pos.y() < m, b = pos.y() >= w_->height() - m;
    const bool lc = pos.x() < c, rc = pos.x() >= w_->width() - c;
    const bool tc = pos.y() < c, bc = pos.y() >= w_->height() - c;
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

bool EdgeResizer::windowEvent(QEvent *e)
{
    if (!enabled_)
        return false;
    const QEvent::Type t = e->type();
    if (t != QEvent::MouseMove && t != QEvent::MouseButtonPress && t != QEvent::MouseButtonRelease
        && t != QEvent::Leave)
        return false;
    if (t == QEvent::Leave) {
        if (hoverEdges_ && !dragEdges_) {
            hoverEdges_ = {};
            w_->windowHandle()->unsetCursor();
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
        const QSize mn = w_->minimumSize();
        if (dragEdges_ & Qt::LeftEdge)
            g.setLeft(qMin(g.left() + qRound(d.x()), g.right() + 1 - mn.width()));
        if (dragEdges_ & Qt::RightEdge)
            g.setRight(qMax(g.right() + qRound(d.x()), g.left() + mn.width() - 1));
        if (dragEdges_ & Qt::TopEdge)
            g.setTop(qMin(g.top() + qRound(d.y()), g.bottom() + 1 - mn.height()));
        if (dragEdges_ & Qt::BottomEdge)
            g.setBottom(qMax(g.bottom() + qRound(d.y()), g.top() + mn.height() - 1));
        w_->setGeometry(g);
        return true;
    }
    if (me->buttons() & ~me->button() & Qt::LeftButton)
        return false;                       // a drag started elsewhere
    const Qt::Edges edges = edgesAt(me->position());
    if (t == QEvent::MouseMove && !(me->buttons() & Qt::LeftButton)) {
        if (edges != hoverEdges_) {
            hoverEdges_ = edges;
            if (edges)
                w_->windowHandle()->setCursor(edgeCursor(edges));
            else if (QWidget *w = w_->childAt(me->position().toPoint()))
                w_->windowHandle()->setCursor(w->cursor());
            else
                w_->windowHandle()->unsetCursor();
        }
        return false;
    }
    if (t == QEvent::MouseButtonPress && me->button() == Qt::LeftButton && edges) {
        if (!w_->windowHandle()->startSystemResize(edges)) {
            dragEdges_ = edges;
            dragStart_ = me->globalPosition();
            dragGeometry_ = w_->geometry();
        }
        return true;
    }
    return false;
}

} // namespace Noah
