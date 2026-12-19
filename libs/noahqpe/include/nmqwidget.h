/*
 * NMQWidget -- QWidget with the NP1501 custom title-bar interface (vendor libNMGui).
 *
 * Used by the applications as the base of their pages; the title-bar buttons take effect
 * through the top-level NMQMainWindow (the device decoration only draws them for top-level
 * widgets).
 */
#ifndef NOAH_NMQWIDGET_H
#define NOAH_NMQWIDGET_H

#include "nmtitlebuttonsinterface.h"

#include <QPixmap>
#include <QWidget>

class NMQWidget : public QWidget, public NMTitleButtonsInterface
{
    Q_OBJECT
public:
    explicit NMQWidget(QWidget *parent = nullptr, Qt::WindowFlags f = {}, bool hasTaskBar = false);
    ~NMQWidget() override;

    // Qt 2 QWidget::setBackgroundPixmap: the pixmap (tiled) is the background of this widget
    // only. Unlike a palette brush it is not inherited by the children, which in Qt 2 erase
    // to their own palette colours.
    void setBackgroundPixmap(const QPixmap &pm);
    const QPixmap &backgroundPixmap() const { return bgPixmap; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QPixmap bgPixmap;
};

#endif
