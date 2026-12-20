#include "nmtitlebar.h"

#include "nmtitlebuttonsinterface.h"
#include "noahfonts.h"
#include "noahpaths.h"

#include <QEvent>
#include <QFontMetrics>
#include <QMouseEvent>
#include <QPainter>
#include <QWindow>

using WDI = WindowDecorationInterface;

NMTitleBar::NMTitleBar(NMTitleButtonsInterface *iface, QWidget *parent)
    : QWidget(parent), iface_(iface)
{
    const QString dir = Noah::picPath(QStringLiteral("np1000/system/title/"));
    bg_ = QImage(dir + QStringLiteral("title_bar_bg.png"));
    help_img_ = QImage(dir + QStringLiteral("HELP.png"));
    help_clk_ = QImage(dir + QStringLiteral("HELP_CLK.png"));
    close_img_ = QImage(dir + QStringLiteral("BTN_CLOSE.png"));
    close_clk_ = QImage(dir + QStringLiteral("BTN_CLOSE_CLK.png"));
    back_img_ = QImage(dir + QStringLiteral("back.png"));
    back_clk_ = QImage(dir + QStringLiteral("back_clk.png"));
    ok_img_ = QImage(dir + QStringLiteral("title_btn_ok.png"));
    setFixedHeight(TitleHeight);
    setAttribute(Qt::WA_OpaquePaintEvent);
    if (iface_)
        iface_->setTitleBar(this);
}

NMTitleBar::~NMTitleBar() = default;

void NMTitleBar::setHelpVisible(bool on)
{
    help_ = on;
    update();
}

void NMTitleBar::setCloseIsBack(bool on)
{
    back_ = on;
    update();
}

void NMTitleBar::setCloseVisible(bool on)
{
    close_ = on;
    update();
}

void NMTitleBar::setCaption(const QString &c)
{
    caption_ = c;
    ownCaption_ = true;
    update();
}

QString NMTitleBar::caption() const
{
    return ownCaption_ ? caption_ : window()->windowTitle();
}

QSize NMTitleBar::sizeHint() const
{
    return QSize(320, TitleHeight);
}

// BlueStormDecoration::metric (the device theme's decoration plugin, libbluestorm.so):
// TitleHeight 26; OKWidth, CloseWidth, HelpWidth 32; MaximizeWidth, MinimizeWidth and
// Extra[A-O]Width 19 -- 26 when Config("qpe") [Appearance] DesktopTheme reads as a number,
// which it never does on the device (the theme name; readNumEntry default 1000 -> 19).
static const int kOkWidth = 32;
static const int kCloseWidth = 32;
static const int kHelpWidth = 32;
static const int kExtraWidth = 19;

int NMTitleBar::extraWidth(int k) const
{
    int w = iface_ ? iface_->GetButtonWidth(WDI::Button(WDI::ExtraA + k)) : -1;
    return w > 0 ? w : kExtraWidth;
}

int NMTitleBar::intervalWidth(int k) const
{
    int w = iface_ ? iface_->GetButtonIntervalWidth(WDI::Button(WDI::ExtraA + k)) : 0;
    return w < 0 ? 0 : w;
}

// The vendor QPEDecoration::region() rectangles, with the bar as the title strip.
QRect NMTitleBar::buttonRect(WDI::Button b) const
{
    const int right = width() - 1;
    const int closeW = kCloseWidth;
    const int helpW = kHelpWidth;
    switch (b) {
    case WDI::Close:
        if (!close_)
            return QRect();
        return QRect(right - closeW, 0, closeW, TitleHeight);
    case WDI::Help:
        if (!help_)
            return QRect();
        return QRect(right - helpW - closeW, 0, helpW, TitleHeight);
    default:
        break;
    }
    const int k = int(b) - int(WDI::ExtraA);
    if (k < 0 || k > 14 || !iface_ || iface_->GetCustomButtons() <= k)
        return QRect();
    int x = right - extraWidth(k);
    if (help_)
        x -= helpW;
    int x1 = x - closeW;
    for (int i = 0; i < k; ++i)
        x1 -= extraWidth(i);
    for (int i = 0; i <= k; ++i)
        x1 -= intervalWidth(i);
    return QRect(x1, 0, extraWidth(k), TitleHeight);
}

int NMTitleBar::regionAt(const QPoint &p) const
{
    if (buttonRect(WDI::Close).contains(p))
        return WDI::Close;
    if (buttonRect(WDI::Help).contains(p))
        return WDI::Help;
    if (iface_) {
        for (int k = 0; k < iface_->GetCustomButtons() && k < 15; ++k) {
            WDI::Button b = WDI::Button(WDI::ExtraA + k);
            if (buttonRect(b).contains(p))
                return b;
        }
    }
    return NoRegion;
}

// NMTitleButtonsInterface::drawButton: centred in the button rectangle, never scaled. The
// width is the region width + 1 and the height the title height (QPEDecoration::paintButton
// passes brect.width()+1, brect.height(); checked against the device: the 21-line button
// pictures sit at y 2, the 20-line speaker picture at y 3).
void NMTitleBar::drawImageCentered(QPainter &p, const QRect &r, const QImage &img)
{
    if (img.isNull() || r.isNull())
        return;
    const int w = r.width() + 1, h = r.height();
    const int dx = r.x() + (w - qMin(img.width(), w)) / 2;
    const int dy = r.y() + (h - qMin(img.height(), h)) / 2;
    p.drawImage(dx, dy, img);
}

QImage NMTitleBar::customImage(WDI::Button b, int state) const
{
    QImage img = iface_->GetButtonImage(b, state);
    if (img.isNull()) {
        const QString src = iface_->GetButtonImageSrc(b, state);
        if (!src.isEmpty())
            img = QImage(src);
    }
    return img;
}

void NMTitleBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    if (!bg_.isNull()) {
        // BlueStormDecoration::drawArea(Title): the picture unscaled from the left, cropped
        // to the strip (tiled when the strip is wider).
        for (int x = 0; x < width(); x += bg_.width())
            p.drawImage(x, 0, bg_, 0, 0, qMin(bg_.width(), width() - x), qMin(bg_.height(), height()));
    }
    else
        p.fillRect(rect(), QColor(92, 116, 150));

    if (iface_) {
        for (int k = 0; k < iface_->GetCustomButtons() && k < 15; ++k) {
            WDI::Button b = WDI::Button(WDI::ExtraA + k);
            int st = (pressed_ == b) ? state_ : 0;
            drawImageCentered(p, buttonRect(b), customImage(b, st));
        }
    }
    const bool helpDown = pressed_ == WDI::Help && (state_ & QWSButton::MouseOver);
    const bool closeDown = pressed_ == WDI::Close && (state_ & QWSButton::MouseOver);
    if (help_) {
        QRect r = buttonRect(WDI::Help);
        const QImage &img = helpDown && !help_clk_.isNull() ? help_clk_ : help_img_;
        p.drawImage(r.x() + (r.width() - img.width()) / 2, (TitleHeight - img.height()) / 2, img);
    }
    if (close_) {
        QRect r = buttonRect(WDI::Close);
        const QImage &up = back_ ? back_img_ : close_img_;
        const QImage &down = back_ ? back_clk_ : close_clk_;
        const QImage &img = closeDown && !down.isNull() ? down : up;
        p.drawImage(r.x() + (r.width() - img.width()) / 2, (TitleHeight - img.height()) / 2, img);
    }

    // Caption: WindowDecorationInterface::drawArea(TitleText) of the vendor -- x 3, width
    // minus the OK and Close widths, truncated with "..." at the first character that
    // does not fit.
    QFont f = Noah::deviceFont(QStringLiteral("noah"), 16, 75);
    p.setFont(f);
    p.setPen(Qt::white);
    const int availW = width() - kOkWidth - kCloseWidth - 3;
    const QString cap = caption();
    QString text = cap;
    QFontMetrics fm(f);
    for (int i = 0; i < cap.length(); ++i) {
        if (availW < fm.horizontalAdvance(cap.left(i) + QStringLiteral("..."))) {
            text = cap.left(i - 1) + QStringLiteral("...");
            break;
        }
    }
    p.drawText(QRect(3, 0, availW, TitleHeight), Qt::AlignVCenter | Qt::AlignLeft, text);
}

void NMTitleBar::mousePressEvent(QMouseEvent *e)
{
    if (e->button() != Qt::LeftButton)
        return;
    int r = regionAt(e->position().toPoint());
    if (r == NoRegion) {
        QWidget *w = window();
        if (w->isWindow() && w->windowHandle() && (w->windowFlags() & Qt::FramelessWindowHint))
            w->windowHandle()->startSystemMove();
        return;
    }
    pressed_ = r;
    state_ = QWSButton::Clicked | QWSButton::MouseOver;
    update();
}

void NMTitleBar::mouseMoveEvent(QMouseEvent *e)
{
    if (pressed_ == NoRegion)
        return;
    int st = QWSButton::Clicked;
    if (regionAt(e->position().toPoint()) == pressed_)
        st |= QWSButton::MouseOver;
    if (st != state_) {
        state_ = st;
        update();
    }
}

void NMTitleBar::mouseReleaseEvent(QMouseEvent *e)
{
    if (pressed_ == NoRegion || e->button() != Qt::LeftButton)
        return;
    const int r = pressed_;
    const bool hit = regionAt(e->position().toPoint()) == r;
    pressed_ = NoRegion;
    state_ = 0;
    update();
    if (!hit)
        return;
    if (r == WDI::Close)
        emit closeClicked();
    else if (r == WDI::Help)
        emit helpClicked();
    else if (iface_)
        iface_->ButtonClicked(WDI::Button(r));
}

bool NMTitleBar::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::WindowTitleChange)
        update();
    return QWidget::eventFilter(o, e);
}
