#include "nmqdialog.h"

#include "nmtitlebar.h"
#include "noahtheme.h"

#include <QEvent>
#include <QGuiApplication>
#include <QPainter>
#include <QScreen>

NMQDialog::NMQDialog(QWidget *parent, bool modal, Qt::WindowFlags f)
    : QDialog(parent, f | Qt::Dialog | Qt::FramelessWindowHint)
{
    setModal(modal);
    bar_ = new NMTitleBar(this, this);
    bar_->setHelpVisible(false);
    client_ = new QWidget(this);
    client_->setAutoFillBackground(true);
    connect(bar_, &NMTitleBar::closeClicked, this, [this] { reject(); });
}

NMQDialog::~NMQDialog() = default;

void NMQDialog::setBackgroundPixmap(const QPixmap &pm)
{
    bgPixmap = pm;
    client_->update();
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
    // The client area's background picture (Qt 2 QWidget::setBackgroundPixmap), tiled.
    if (!bgPixmap.isNull()) {
        const QRect r = client_->geometry();
        p.drawTiledPixmap(r, bgPixmap, r.topLeft());
    }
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
        if (parentWidget())
            area = parentWidget()->window()->frameGeometry();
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
