#include "nmqdialog.h"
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
        if (!dialog_->bgPixmap.isNull())
            p.drawTiledPixmap(e->rect(), dialog_->bgPixmap, e->rect().topLeft());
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
    setFixedSize(w + BorderLeft + BorderRight, h + BorderTop + NMTitleBar::TitleHeight + BorderBottom);
}

QSize NMQDialog::clientSize() const
{
    return client_->size();
}

void NMQDialog::showQpeMaximized()
{
    QRect area(0, 0, 320, 240);
    if (QScreen *s = QGuiApplication::primaryScreen())
        area = s->availableGeometry();
    placed_ = true;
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
        else if (QScreen *s = QGuiApplication::primaryScreen())
            area = s->availableGeometry();
        if (area.isValid()) {
            const QSize cs(width() - BorderLeft - BorderRight,
                           height() - BorderTop - NMTitleBar::TitleHeight - BorderBottom);
            // Qt 2 QDialog::show: the frame position p = centre - half the client size - the
            // decoration offset (extraw, extrah), in integers; then, against the desktop,
            // p.x + extraw + client width <= desktop width, else p.x = width - client width
            // - extraw, and p.x >= 0 (likewise for y). A dialog as tall as the screen
            // (rmanager: 214 + title) therefore has its frame at y 0, title bar visible.
            const int extraw = BorderLeft, extrah = BorderTop + NMTitleBar::TitleHeight;
            QRect desk = area;
            if (QScreen *s = QGuiApplication::primaryScreen())
                desk = s->geometry();
            QPoint p(area.x() + area.width() / 2 - cs.width() / 2 - extraw,
                     area.y() + area.height() / 2 - cs.height() / 2 - extrah);
            if (p.x() + extraw + cs.width() > desk.width())
                p.setX(desk.width() - cs.width() - extraw);
            if (p.x() < 0)
                p.setX(0);
            if (p.y() + extrah + cs.height() > desk.height())
                p.setY(desk.height() - cs.height() - extrah);
            if (p.y() < 0)
                p.setY(0);
            move(p);
        }
    }
    QDialog::showEvent(e);
}
