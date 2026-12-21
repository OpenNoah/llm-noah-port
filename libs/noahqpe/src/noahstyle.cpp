#include "noahstyle.h"

#include "noahpaths.h"
#include "noahtheme.h"

#include <QMenu>
#include <QPainter>
#include <QStyleFactory>
#include <QStyleOptionButton>
#include <QStyleOptionMenuItem>

namespace Noah {

// QWindowsStyle (Qt 2.3) popup-menu constants.
static const int kItemFrame = 2;            // motifItemFrame
static const int kWinItemHMargin = 3;       // motifItemHMargin (QWindowsStyle)
static const int kTabSpacing = 12;          // motifTabSpacing
static const int kCheckMarkHMargin = 2;     // motifCheckMarkHMargin
static const int kRightBorder = 12;         // windowsRightBorder
static const int kCheckMarkWidth = 12;      // windowsCheckMarkWidth
// OThemeStyle::drawPopupMenuItem constants.
static const int kThemeItemHMargin = 5;
static const int kThemeItemVMargin = 4;
static const int kPopupLineWidth = 2;       // QWindowsStyle::polishPopupMenu

// Qt 2 QColorGroup(fg, bg, bg.light(150), bg.dark(), bg.dark(120), fg, base) (OThemeBase::
// makeColorGroup, Windows shading); midlight is (button + light) / 2.
struct Qt2ColorGroup {
    QColor button, light, midlight, dark, shadow;
    explicit Qt2ColorGroup(const QColor &bg)
        : button(bg), light(bg.lighter(150)), dark(bg.darker(200)), shadow(Qt::black)
    {
        midlight = QColor((button.red() + light.red()) / 2, (button.green() + light.green()) / 2,
                          (button.blue() + light.blue()) / 2);
    }
};

static void winShades(QPainter *p, const QRect &r, const QColor &c1, const QColor &c2,
                      const QColor &c3, const QColor &c4)
{
    const int x = r.x(), y = r.y(), w = r.width(), h = r.height();
    if (w < 2 || h < 2)
        return;
    const QPoint a1[3] = { QPoint(x, y + h - 2), QPoint(x, y), QPoint(x + w - 2, y) };
    p->setPen(c1);
    p->drawPolyline(a1, 3);
    const QPoint a2[3] = { QPoint(x, y + h - 1), QPoint(x + w - 1, y + h - 1), QPoint(x + w - 1, y) };
    p->setPen(c2);
    p->drawPolyline(a2, 3);
    if (w > 4 && h > 4) {
        const QPoint a3[3] = { QPoint(x + 1, y + h - 3), QPoint(x + 1, y + 1), QPoint(x + w - 3, y + 1) };
        p->setPen(c3);
        p->drawPolyline(a3, 3);
        const QPoint a4[3] = { QPoint(x + 1, y + h - 2), QPoint(x + w - 2, y + h - 2), QPoint(x + w - 2, y + 1) };
        p->setPen(c4);
        p->drawPolyline(a4, 3);
    }
}

ThemeStyle::ThemeStyle(QStyle *base)
    : QProxyStyle(base ? base : QStyleFactory::create(QStringLiteral("Fusion")))
{
    const QString dir = qpeDir() + QStringLiteral("/pics/np1000/system/style/");
    checkMark = QPixmap(dir + QStringLiteral("checkboxdown.png"));
    buttonImage = QImage(dir + QStringLiteral("button.png"));
    buttonDownImage = QImage(dir + QStringLiteral("buttondown.png"));
}

// OThemeStyle::drawBaseButton for PushButton / PushButtonDown (bluestorm: Border 1,
// Highlight 0, Scale Full, no border pixmap): the picture smooth-scaled into the rectangle
// inset by the decoration width (1), over the button colour (no PushButton colour in the
// theme: the general background, 243,245,247), which fills the button rectangle: it shows
// as a light 1-pixel frame and in the picture's transparent corners against darker dialog
// backgrounds (rmanager's dialogs).
void ThemeStyle::drawButtonPanel(QPainter *p, const QRect &r, bool sunken) const
{
    const QImage &img = sunken ? buttonDownImage : buttonImage;
    const QRect in = r.adjusted(1, 1, -1, -1);
    p->fillRect(r, themeColors().background);
    if (img.isNull() || in.width() <= 0 || in.height() <= 0) {
        p->fillRect(in, themeColors().background);
        return;
    }
    p->drawImage(in.topLeft(), img.scaled(in.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
}

int ThemeStyle::pixelMetric(PixelMetric m, const QStyleOption *opt, const QWidget *w) const
{
    switch (m) {
    case PM_MenuPanelWidth:
        return kPopupLineWidth;
    case PM_MenuHMargin:
    case PM_MenuVMargin:
    case PM_MenuDesktopFrameWidth:
    case PM_MenuTearoffHeight:
        return 0;
    default:
        return QProxyStyle::pixelMetric(m, opt, w);
    }
}

QSize ThemeStyle::sizeFromContents(ContentsType type, const QStyleOption *opt, const QSize &size,
                                   const QWidget *w) const
{
    if (type == CT_Menu)
        return size;
    if (type == CT_PushButton) {
        // Qt/Embedded 2.3 QPushButton::sizeHint (text button, button margin 6, no default
        // indicator); size is the text size.
        const auto *b = qstyleoption_cast<const QStyleOptionButton *>(opt);
        if (b && b->icon.isNull()) {
            const int margin = 6;
            const int th = size.height();
            return QSize(size.width() + margin + th / 8 + 4, th + th / 8 + 4 + margin);
        }
        return QProxyStyle::sizeFromContents(type, opt, size, w);
    }
    if (type != CT_MenuItem)
        return QProxyStyle::sizeFromContents(type, opt, size, w);
    const auto *mi = qstyleoption_cast<const QStyleOptionMenuItem *>(opt);
    if (!mi)
        return QProxyStyle::sizeFromContents(type, opt, size, w);
    if (mi->menuItemType == QStyleOptionMenuItem::Separator)
        return QSize(10, 2);

    // OThemeStyle::popupMenuItemHeight (decoration width 0: offset 4).
    const int offset = 4;
    int h = 0;
    if (mi->checked)
        h = checkMark.isNull() ? offset + 16 : checkMark.height() + offset;
    if (!mi->icon.isNull()) {
        // The vendor sizes an item by the height of its picture; Qt 6 passes the widest icon
        // (scaled to the style's icon size).
        int ih = mi->maxIconWidth;
        const QList<QSize> sizes = mi->icon.availableSizes();
        if (!sizes.isEmpty())
            ih = sizes.first().height();
        h = qMax(h, ih + offset);
    }
    h = qMax(h, mi->fontMetrics.height() + offset);

    // Text width (QMenu passes the text width plus the tab width) +
    // QWindowsStyle::extraPopupMenuItemWidth (checkable).
    const int maxpmw = mi->maxIconWidth > 0 ? mi->maxIconWidth + 4 : 0;
    int wd = size.width() + 2 * kWinItemHMargin + 2 * kItemFrame;
    if (mi->text.contains(QLatin1Char('\t')))
        wd += kTabSpacing;
    if (maxpmw)
        wd += maxpmw + 2;   // 4 narrower than Qt's own, measured against the device
    if (maxpmw < kCheckMarkWidth)
    {
        // a menu with check marks reserves a 20 pixel check column (measured against the device)
        bool anyCheck = false;
        if (const QMenu *m = qobject_cast<const QMenu *>(w))
            for (QAction *a : m->actions())
                anyCheck = anyCheck || a->isCheckable();
        wd += kCheckMarkWidth - maxpmw + (anyCheck ? 6 : 0);
    }
    wd += kCheckMarkHMargin;
    wd += kRightBorder;
    return QSize(wd, h);
}

void ThemeStyle::drawPrimitive(PrimitiveElement pe, const QStyleOption *opt, QPainter *p,
                               const QWidget *w) const
{
    switch (pe) {
    case PE_PanelButtonCommand:
        drawButtonPanel(p, opt->rect, opt->state & (State_Sunken | State_On));
        return;
    case PE_PanelMenu:
        p->fillRect(opt->rect, themeColors().menuItemBackground);
        return;
    case PE_FrameMenu: {
        const Qt2ColorGroup g(themeColors().menuItemDownBackground);
        winShades(p, opt->rect, g.midlight, g.shadow, g.light, g.dark);
        return;
    }
    case PE_FrameTabWidget: {
        // OThemeStyle: the pane is a 2 pixel frame under the page (the page covers the whole pane).
        p->setPen(Qt::NoPen);
        p->setBrush(QColor(190, 197, 202));
        const QRect r = opt->rect;
        p->drawRect(r.x(), r.y(), r.width(), 2);
        p->drawRect(r.x(), r.bottom() - 1, r.width(), 2);
        p->drawRect(r.x(), r.y(), 2, r.height());
        p->drawRect(r.right() - 1, r.y(), 2, r.height());
        return;
    }
    default:
        QProxyStyle::drawPrimitive(pe, opt, p, w);
    }
}

void ThemeStyle::drawControl(ControlElement ce, const QStyleOption *opt, QPainter *p,
                             const QWidget *w) const
{
    if (const auto *b = qstyleoption_cast<const QStyleOptionButton *>(opt)) {
        const bool sunken = b->state & (State_Sunken | State_On);
        switch (ce) {
        case CE_PushButton:
            // Bevel and label; the theme draws no focus rectangle on push buttons.
            drawControl(CE_PushButtonBevel, opt, p, w);
            drawControl(CE_PushButtonLabel, opt, p, w);
            return;
        case CE_PushButtonBevel:
            drawButtonPanel(p, b->rect, sunken);
            return;
        case CE_PushButtonLabel: {
            // OThemeStyle::drawPushButtonLabel: centred in the rectangle inset by the
            // decoration width; white on the device (vendor theme), dimmed when disabled.
            const QRect r = b->rect.adjusted(1, 1, -1, -1);
            QRect tr = r;
            if (!b->icon.isNull()) {
                const QPixmap pm = b->icon.pixmap(b->iconSize, (b->state & State_Enabled) ? QIcon::Normal : QIcon::Disabled);
                const QSize ps = pm.deviceIndependentSize().toSize();
                p->drawPixmap(r.x() + 6, r.y() + r.height() / 2 - ps.height() / 2, pm);
                tr.adjust(ps.width() + 8, 0, 0, 0);
            }
            p->save();
            p->setPen((b->state & State_Enabled) ? QColor(Qt::white) : QColor(0xc0, 0xc8, 0xd8));
            p->drawText(tr, Qt::AlignCenter | Qt::TextShowMnemonic, b->text);
            p->restore();
            return;
        }
        default:
            break;
        }
    }
    if (ce == CE_MenuEmptyArea) {
        p->fillRect(opt->rect, themeColors().menuItemBackground);
        return;
    }
    const auto *mi = qstyleoption_cast<const QStyleOptionMenuItem *>(opt);
    if (ce != CE_MenuItem || !mi) {
        QProxyStyle::drawControl(ce, opt, p, w);
        return;
    }

    const QRect r = mi->rect;
    const int x = r.x(), y = r.y(), wd = r.width(), h = r.height();
    const bool dis = !(mi->state & State_Enabled);
    const bool act = (mi->state & State_Selected) && !dis;
    const Qt2ColorGroup down(themeColors().menuItemDownBackground);
    const Qt2ColorGroup item(themeColors().menuItemBackground);
    const QColor text = Qt::black;      // colour-group foreground (default palette)

    if (mi->menuItemType == QStyleOptionMenuItem::Separator) {
        p->setPen(dis ? item.dark : down.dark);
        p->drawLine(x, y, x + wd, y);
        p->setPen(dis ? item.light : down.light);
        p->drawLine(x, y + 1, x + wd, y + 1);
        return;
    }

    p->save();
    p->fillRect(r, act ? themeColors().menuItemDownBackground : themeColors().menuItemBackground);

    const int maxpmw = qMax(mi->maxIconWidth > 0 ? mi->maxIconWidth + 4 : 0, 20);
    const int checkcol = maxpmw;
    if (!mi->icon.isNull()) {
        const QIcon::Mode mode = dis ? QIcon::Disabled : act ? QIcon::Active : QIcon::Normal;
        const QPixmap pm = mi->icon.pixmap(mi->maxIconWidth > 0 ? mi->maxIconWidth : 16, mode);
        QRect pmr(QPoint(0, 0), pm.deviceIndependentSize().toSize());
        pmr.moveCenter(QRect(x - 2, y, checkcol, h).center());   // measured against the device
        p->drawPixmap(pmr.topLeft(), pm);
    } else if (mi->checked && !dis && !checkMark.isNull()) {
        const int mw = checkcol + kItemFrame, mh = h - 2 * kItemFrame;
        p->drawPixmap(x + kItemFrame + (mw - checkMark.width()) / 2,
                      y + kItemFrame + (mh - checkMark.height()) / 2, checkMark);
    }

    const int xm = kItemFrame + checkcol + kThemeItemHMargin - (mi->icon.isNull() ? 0 : 4);
    QString s = mi->text;
    const int flags = Qt::AlignVCenter | Qt::TextShowMnemonic | Qt::TextDontClip | Qt::TextSingleLine;
    const int m = kThemeItemVMargin;
    const int tab = mi->reservedShortcutWidth;
    const int t = s.indexOf(QLatin1Char('\t'));
    p->setFont(mi->font);
    if (t >= 0) {
        const QString accel = s.mid(t + 1);
        const int ax = x + wd - tab - kRightBorder - kThemeItemHMargin - kItemFrame;
        if (dis && !act) {
            p->setPen(item.light);
            p->drawText(QRect(ax + 1, y + m + 1, tab, h - 2 * m), flags, accel);
        }
        p->setPen(text);
        p->drawText(QRect(ax, y + m, tab, h - 2 * m), flags, accel);
        s = s.left(t);
    }
    if (dis && !act) {
        p->setPen(item.light);
        p->drawText(QRect(x + xm + 1, y + m + 1, wd - xm + 1, h - 2 * m), flags, s);
    }
    p->setPen(text);
    p->drawText(QRect(x + xm, y + m, wd - xm - tab + 1, h - 2 * m), flags, s);

    if (mi->menuItemType == QStyleOptionMenuItem::SubMenu) {
        const int dim = (h - 2 * kItemFrame) / 2;
        QStyleOptionMenuItem arrow = *mi;
        arrow.rect = QRect(x + wd - 6 - kItemFrame - dim, y + h / 2 - dim / 2, dim, dim);
        arrow.palette.setColor(QPalette::ButtonText, act ? Qt::white : text);
        QProxyStyle::drawPrimitive(PE_IndicatorArrowRight, &arrow, p, w);
    }
    p->restore();
}

int ThemeStyle::styleHint(StyleHint sh, const QStyleOption *opt, const QWidget *w,
                          QStyleHintReturn *ret) const
{
    switch (sh) {
    case SH_Menu_SpaceActivatesItem:
    case SH_Menu_MouseTracking:
        return 1;
    case SH_Menu_Scrollable:
    case SH_Menu_FadeOutOnHide:
    case SH_Menu_SupportsSections:
        return 0;
    default:
        return QProxyStyle::styleHint(sh, opt, w, ret);
    }
}

QAction *execPopupMenu(QMenu *menu, const QPoint &globalPos)
{
    // QPopupMenu::popup: the whole menu inside the screen, no item active.
    const QSize sz = menu->sizeHint();
    QRect screen;
    if (QWidget *top = menu->parentWidget() ? menu->parentWidget()->window() : nullptr)
        screen = QRect(top->mapToGlobal(QPoint(0, 0)), top->size());
    int x = globalPos.x(), y = globalPos.y();
    if (screen.isValid()) {
        if (x + sz.width() > screen.right() + 1)
            x = screen.right() + 1 - sz.width();
        if (y + sz.height() > screen.bottom() + 1)
            y = screen.bottom() + 1 - sz.height();
        if (x < screen.left())
            x = screen.left();
        if (y < screen.top())
            y = screen.top();
    }
    return menu->exec(QPoint(x, y));
}

} // namespace Noah
