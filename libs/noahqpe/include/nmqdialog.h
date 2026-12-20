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
    // screen below the title strip (title at the top edge, the borders off screen).
    void showQpeMaximized();

    enum { BorderLeft = 2, BorderRight = 2, BorderTop = 1, BorderBottom = 4 };   // BlueStormDecoration::metric

protected:
    bool event(QEvent *) override;
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void showEvent(QShowEvent *) override;

private:
    NMTitleBar *bar_ = nullptr;
    QWidget *client_ = nullptr;
    bool placed_ = false;
    QPixmap bgPixmap;
};

#endif
