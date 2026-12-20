/*
 * NMQDialog -- a dialog decorated like the NP1501 window decoration (vendor libNMGui).
 *
 * Frameless QDialog drawn as the device draws a decorated dialog: a 1-pixel outline in the
 * theme foreground colour, a 1-pixel inner line in the selection colour (2 pixels at the
 * bottom), and the NMTitleBar (caption = windowTitle(), Close button) on top. Content goes
 * into client(). setClientSize() sizes the dialog for a given client size; on show the
 * client area is centred over the parent window (Qt/Embedded centres the dialog widget,
 * which is the client area). showQpeMaximized() shows it as Qt/Embedded shows a maximized
 * window (QPEApplication::showMainWidget on the device).
 */
#ifndef NOAH_NMQDIALOG_H
#define NOAH_NMQDIALOG_H

#include "nmtitlebuttonsinterface.h"

#include <QDialog>

class NMTitleBar;

class NMQDialog : public QDialog, public NMTitleButtonsInterface
{
    Q_OBJECT
public:
    explicit NMQDialog(QWidget *parent = nullptr, bool modal = true, Qt::WindowFlags f = {});
    ~NMQDialog() override;

    QWidget *client() const { return client_; }
    // Qt 2 QWidget::setBackgroundPixmap: a picture painted (tiled) over the client area,
    // under its widgets (the vendor dialogs paint their background picture).
    void setBackgroundPixmap(const QPixmap &pm);
    NMTitleBar *titleBarWidget() const { return bar_; }
    void setClientSize(int w, int h);
    QSize clientSize() const;
    // Qt/Embedded's showMaximized() with the device decoration: the client area fills the
    // screen below the title strip (title at the top edge, the borders off screen). On a
    // desktop the application's main window stands for the screen.
    void showQpeMaximized();
    // Qt 2 WStyle_ContextHelp: the title bar's Help button, which opens the help page
    // <application>-<objectName>.html, <objectName>.html or <application>.html.
    void setContextHelp(bool on);
    // The vendor libqte's QWidget::qt_vendor_reserved: Close drawn as "back" (back.png).
    void setCloseIsBack(bool on);
    // A desktop addition (the device's windows have a fixed size): the window can be
    // resized by dragging its edges, down to the size given to setClientSize(). Not while
    // shown maximized (showQpeMaximized).
    void setResizable(bool on);
    bool isResizable() const { return resizable_; }

    enum { BorderLeft = 2, BorderRight = 2, BorderTop = 1, BorderBottom = 4 };   // BlueStormDecoration::metric

protected:
    // Painting over the client area's background (picture or palette), in client
    // coordinates: what the vendor dialogs' paintEvent draws on the dialog widget (which is
    // the client area under Qt/Embedded's decoration).
    virtual void paintClient(QPainter &) {}

    bool event(QEvent *) override;
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void showEvent(QShowEvent *) override;

private:
    friend class NMQDialogClient;
    friend class NMQDialogEdges;
    bool edgeEvent(QEvent *);
    NMTitleBar *bar_ = nullptr;
    QWidget *client_ = nullptr;
    bool placed_ = false;
    bool resizable_ = false;
    bool maximized_ = false;          // shown by showQpeMaximized
    bool filterInstalled_ = false;    // the edge handling's filter on the native window
    Qt::Edges hoverEdges_;            // the edges under the cursor (resize cursor shown)
    Qt::Edges dragEdges_;             // a manual resize (no native one) in progress
    QPointF dragStart_;
    QRect dragGeometry_;
    Qt::Edges edgesAt(const QPointF &pos) const;
    void installEdgeFilter();
    QPixmap bgPixmap;
};

#endif
