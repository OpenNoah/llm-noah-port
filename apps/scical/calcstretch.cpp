#include "calcstretch.h"

#include "nmqwidget.h"

#include <QPainter>

namespace {
const int kDeviceW = 320;
const int kDeviceH = 214;
}

CalcStretch::CalcStretch(NMQWidget *page, QWidget *display, const Bands &bands)
    : page_(page), display_(display), b_(bands)
{
}

int CalcStretch::extraWidth() const
{
    return qMax(0, page_->width() - kDeviceW);
}

QPixmap CalcStretch::compose(int w, int h) const
{
    const QPixmap &pm = base_;
    const int W = w - kDeviceW, H = h - kDeviceH;
    if (pm.width() != kDeviceW || pm.height() != kDeviceH || (W <= 0 && H <= 0))
        return pm;
    const int dxL = W / 2, dxR = W - dxL;
    const int bt = b_.bandTop, bh = kDeviceH - bt;

    // Across: the panel band and the keypad band.
    QPixmap wide(w, kDeviceH);
    {
        QPainter p(&wide);
        const int c = b_.panelColumn;
        p.drawPixmap(0, 0, pm, 0, 0, c, bt);
        p.drawTiledPixmap(c, 0, W + 1, bt, pm.copy(c, 0, 1, bt));
        p.drawPixmap(c + 1 + W, 0, pm, c + 1, 0, kDeviceW - c - 1, bt);
        const int l = b_.bandLeftColumn, r = b_.bandRightColumn;
        p.drawPixmap(0, bt, pm, 0, bt, l, bh);
        p.drawTiledPixmap(l, bt, dxL + 1, bh, pm.copy(l, bt, 1, bh));
        p.drawPixmap(l + 1 + dxL, bt, pm, l + 1, bt, r - l - 1, bh);
        p.drawTiledPixmap(r + dxL, bt, dxR + 1, bh, pm.copy(r, bt, 1, bh));
        p.drawPixmap(r + 1 + W, bt, pm, r + 1, bt, kDeviceW - r - 1, bh);
    }
    if (H <= 0)
        return wide;
    // Down: the plain row repeated below the keys.
    QPixmap out(w, h);
    QPainter p(&out);
    const int at = b_.padInsertAt;
    p.drawPixmap(0, 0, wide, 0, 0, w, at);
    p.drawTiledPixmap(0, at, w, H, wide.copy(0, b_.padRow, w, 1));
    if (at < kDeviceH)
        p.drawPixmap(0, at + H, wide, 0, at, w, kDeviceH - at);
    return out;
}

void CalcStretch::apply()
{
    if (base_.isNull())
        base_ = page_->backgroundPixmap();
    const int w = qMax(kDeviceW, page_->width()), h = qMax(kDeviceH, page_->height());
    page_->setBackgroundPixmap(compose(w, h));
    const int W = w - kDeviceW, dxL = W / 2;
    QHash<QWidget *, QRect> seen;
    for (QObject *o : page_->children()) {
        auto *c = qobject_cast<QWidget *>(o);
        if (!c || c->isWindow())
            continue;
        // A child seen for the first time is at its device geometry (the pages create
        // their widgets at the device positions).
        const QRect g = geometry_.value(c, c->geometry());
        seen.insert(c, g);
        if (c == display_)
            c->setGeometry(g.adjusted(0, 0, W, 0));
        else if (g.y() >= b_.bandTop)
            c->setGeometry(g.translated(dxL, 0));
    }
    geometry_ = seen;
}
