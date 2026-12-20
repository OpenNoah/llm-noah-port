/*
 * Noah::EdgeResizer -- edge and corner resizing for a frameless top-level window.
 *
 * A desktop addition: the device's windows have a fixed size and no frame. The resizer
 * filters the window's native mouse events (which arrive before the widgets under the
 * cursor see them), shows the resize cursors near the edges and corners, and resizes on a
 * drag: with the platform's own resize where there is one (Windows, an X11 window
 * manager), else by following the drag itself, down to the window's minimum size.
 * It is a separate object so that the window's own eventFilter() does not hide it.
 */
#ifndef NOAH_EDGERESIZER_H
#define NOAH_EDGERESIZER_H

#include <QObject>
#include <QPointF>
#include <QRect>

class QWidget;

namespace Noah {

class EdgeResizer : public QObject
{
public:
    // window: a top-level widget; the resizer is its child.
    explicit EdgeResizer(QWidget *window);

    void setEnabled(bool on);
    bool isEnabled() const { return enabled_; }

protected:
    bool eventFilter(QObject *o, QEvent *e) override;

private:
    Qt::Edges edgesAt(const QPointF &pos) const;
    void installOnWindow();
    bool windowEvent(QEvent *e);

    QWidget *w_;
    bool enabled_ = false;
    bool installed_ = false;
    Qt::Edges hoverEdges_;       // the edges under the cursor (resize cursor shown)
    Qt::Edges dragEdges_;        // a manual resize in progress
    QPointF dragStart_;
    QRect dragGeometry_;
};

} // namespace Noah

#endif
