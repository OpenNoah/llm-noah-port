/*
 * Noah::ThemeStyle -- the parts of the device widget style that a style sheet cannot
 * express exactly, as a QProxyStyle over the host style.
 *
 * Popup menus: Qt 2.3 QPopupMenu sizes and the Opie theme style (OThemeStyle with the
 * firmware themerc, bluestorm) painting:
 *   - frame: QWindowsStyle::polishPopupMenu line width 2, QStyle::drawPopupPanel ->
 *     qDrawWinPanel (raised) in the MenuItemDown colour group (the popup is the active
 *     window): outer midlight / shadow, inner light / dark;
 *   - item height: OThemeStyle::popupMenuItemHeight -- font height + 4 (decoration width
 *     0 + 4), at least the check-mark pixmap height + 4 for a checked item; separators 2;
 *   - item width: text width + QWindowsStyle::extraPopupMenuItemWidth for a checkable
 *     menu (every menu is checkable under QWindowsStyle): 2*3 + 2*2 + 12 + 2 + 12 = 36
 *     (+ icon column, + 12 for a tab); separators 10;
 *   - item: MenuItem background (white), the active item in MenuItemDown (49,106,197);
 *     the check-mark pixmap (style/checkboxdown) centred in x+2, 22 wide; text at
 *     x + 27, y + 4, height h - 8, vertically centred, in the colour group foreground
 *     (the default palette's, black).
 *
 * Push buttons: Qt 2.3 QPushButton::sizeHint (text + margin 6 + h/8 + 4 wide, text height
 * + h/8 + 4 + 6 high) and OThemeStyle::drawBaseButton: the theme picture (style/button,
 * buttondown when pressed) smooth-scaled into the rectangle inset by 1, the label centred,
 * white as on the device; no focus rectangle.
 */
#ifndef NOAH_STYLE_H
#define NOAH_STYLE_H

#include <QImage>
#include <QPixmap>
#include <QPoint>
#include <QProxyStyle>

class QMenu;
class QAction;

namespace Noah {

class ThemeStyle : public QProxyStyle
{
    Q_OBJECT
public:
    explicit ThemeStyle(QStyle *base = nullptr);

    int pixelMetric(PixelMetric m, const QStyleOption *opt = nullptr,
                    const QWidget *w = nullptr) const override;
    QSize sizeFromContents(ContentsType type, const QStyleOption *opt, const QSize &size,
                           const QWidget *w) const override;
    void drawPrimitive(PrimitiveElement pe, const QStyleOption *opt, QPainter *p,
                       const QWidget *w = nullptr) const override;
    void drawControl(ControlElement ce, const QStyleOption *opt, QPainter *p,
                     const QWidget *w = nullptr) const override;
    int styleHint(StyleHint sh, const QStyleOption *opt = nullptr, const QWidget *w = nullptr,
                  QStyleHintReturn *ret = nullptr) const override;

private:
    void drawButtonPanel(QPainter *p, const QRect &r, bool sunken) const;

    QPixmap checkMark;
    QImage buttonImage, buttonDownImage;
};

// Qt 2 QPopupMenu::popup + exec: shows the menu at globalPos moved inside the device
// screen (the top-level window of parent, 320x240 on the device) and runs it; returns the
// triggered action.
QAction *execPopupMenu(QMenu *menu, const QPoint &globalPos);

} // namespace Noah

#endif
