#include "nmqwidget.h"

#include <QPaintEvent>
#include <QPainter>

NMQWidget::NMQWidget(QWidget *parent, Qt::WindowFlags f, bool hasTaskBar)
    : QWidget(parent, f)
{
    isTaskBarVisible = hasTaskBar;
}

NMQWidget::~NMQWidget() = default;

void NMQWidget::setBackgroundPixmap(const QPixmap &pm)
{
    bgPixmap = pm;
    setAutoFillBackground(true);    // the palette colour under a missing / partial pixmap
    update();
}

void NMQWidget::paintEvent(QPaintEvent *e)
{
    if (bgPixmap.isNull())
        return;
    QPainter p(this);
    p.drawTiledPixmap(e->rect(), bgPixmap, e->rect().topLeft());
}
