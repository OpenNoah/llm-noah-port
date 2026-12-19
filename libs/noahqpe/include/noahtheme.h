/*
 * The device widget theme (Opie "theme" style plugin with the firmware's themerc files,
 * bluestorm by default: plugins/styles/themes/<name>.themerc and pics/np1000/system/style).
 *
 * applyTheme() sets the application palette from the themerc [General] colours, installs
 * Noah::ThemeStyle (popup menus as Qt 2 QPopupMenu with the theme style, noahstyle.h) and a
 * style sheet that draws push buttons and scroll bars with the theme pixmaps. It does
 * nothing when the theme file is not found.
 */
#ifndef NOAH_THEME_H
#define NOAH_THEME_H

#include <QColor>
#include <QString>

class QApplication;

namespace Noah {

struct ThemeColors {
    QColor background { 243, 245, 247 };
    QColor foreground { 0, 12, 86 };
    QColor selectBackground { 38, 111, 230 };
    QColor selectForeground { 255, 255, 255 };
    QColor windowBackground { 243, 245, 247 };
    QColor windowForeground { 0, 0, 0 };
    QColor menuItemBackground { 255, 255, 255 };
    QColor menuItemDownBackground { 49, 106, 197 };
};

// $NOAH_THEME or "bluestorm".
QString themeName();
// The colours of the current theme (defaults when the file is missing).
const ThemeColors &themeColors();
bool applyTheme(QApplication *app, const QString &name = QString());

} // namespace Noah

#endif
