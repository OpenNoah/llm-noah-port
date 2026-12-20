/*
 * NMTitleBar -- the NP1501 window title bar ("bluestorm" QPEDecoration) as a widget.
 *
 * Draws what the device's window decoration draws above an application window:
 * pics/np1000/system/title/title_bar_bg.png scaled to the bar, the custom buttons of the
 * window's NMTitleButtonsInterface (ExtraA rightmost), the Help and Close buttons, and the
 * caption (white, bold noah 16, elided with "..."). The button rectangles follow the
 * vendor QPEDecoration::region(): from the right, Close, Help (when the window has context
 * help), then ExtraA.. with their widths and interval widths.
 *
 * Button states and clicks follow QPEManager: a press arms the button (Clicked|MouseOver),
 * leaving it clears MouseOver, a release over the armed button triggers it
 * (NMTitleButtonsInterface::ButtonClicked, helpClicked() or closeClicked()). A press on the
 * caption area moves the (frameless) top-level window.
 */
#ifndef NOAH_NMTITLEBAR_H
#define NOAH_NMTITLEBAR_H

#include "windowdecorationinterface.h"

#include <QImage>
#include <QWidget>

class NMTitleButtonsInterface;

class NMTitleBar : public QWidget
{
    Q_OBJECT
public:
    enum { TitleHeight = 26 };
    // Region ids: the WindowDecorationInterface buttons; NoRegion for the caption.
    enum { NoRegion = -1 };

    explicit NMTitleBar(NMTitleButtonsInterface *iface, QWidget *parent = nullptr);
    ~NMTitleBar() override;

    void setHelpVisible(bool on);
    bool isHelpVisible() const { return help_; }
    void setCloseVisible(bool on);
    // The np1000 "back" Close (the widget's qt_vendor_reserved flag in the vendor libqte):
    // the decoration draws button 20 (back.png) instead of Close; it still closes.
    void setCloseIsBack(bool on);

    // Caption shown in the bar (defaults to the window title of window()).
    void setCaption(const QString &c);
    QString caption() const;

    QRect buttonRect(WindowDecorationInterface::Button b) const;
    QSize sizeHint() const override;

signals:
    void helpClicked();
    void closeClicked();

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;
    void mouseMoveEvent(QMouseEvent *) override;
    void mouseReleaseEvent(QMouseEvent *) override;
    bool eventFilter(QObject *, QEvent *) override;

private:
    int regionAt(const QPoint &p) const;
    int extraWidth(int k) const;
    int intervalWidth(int k) const;
    void drawImageCentered(QPainter &p, const QRect &r, const QImage &img);
    QImage customImage(WindowDecorationInterface::Button b, int state) const;

    NMTitleButtonsInterface *iface_;
    bool help_ = true;
    bool close_ = true;
    QString caption_;
    bool ownCaption_ = false;
    int pressed_ = NoRegion;
    int state_ = 0;
    QImage bg_, help_img_, help_clk_, close_img_, close_clk_, back_img_, back_clk_, ok_img_;
    bool back_ = false;
};

#endif
