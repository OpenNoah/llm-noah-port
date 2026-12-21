#include "noahtheme.h"

#include "noahpaths.h"
#include "noahstyle.h"

#include <QApplication>
#include <QFileInfo>
#include <QPalette>
#include <QSettings>
#include <QStringList>

namespace Noah {

static ThemeColors g_colors;

QString themeName()
{
    QString n = qEnvironmentVariable("NOAH_THEME");
    return n.isEmpty() ? QStringLiteral("bluestorm") : n;
}

const ThemeColors &themeColors()
{
    return g_colors;
}

static QColor readColor(QSettings &s, const QString &key, const QColor &def)
{
    const QVariant v = s.value(key);
    QStringList parts = v.toStringList();
    if (parts.size() == 1)
        parts = parts.first().split(QLatin1Char(','));
    if (parts.size() != 3)
        return def;
    return QColor(parts[0].trimmed().toInt(), parts[1].trimmed().toInt(), parts[2].trimmed().toInt());
}

bool applyTheme(QApplication *app, const QString &nameIn)
{
    const QString name = nameIn.isEmpty() ? themeName() : nameIn;
    const QString rc = qpeDir() + QStringLiteral("/plugins/styles/themes/") + name + QStringLiteral(".themerc");
    if (!QFileInfo::exists(rc))
        return false;

    QSettings s(rc, QSettings::IniFormat);
    ThemeColors c;
    c.background = readColor(s, QStringLiteral("General/background"), c.background);
    c.foreground = readColor(s, QStringLiteral("General/foreground"), c.foreground);
    c.selectBackground = readColor(s, QStringLiteral("General/selectBackground"), c.selectBackground);
    c.selectForeground = readColor(s, QStringLiteral("General/selectForeground"), c.selectForeground);
    c.windowBackground = readColor(s, QStringLiteral("General/windowBackground"), c.windowBackground);
    c.windowForeground = readColor(s, QStringLiteral("General/windowForeground"), c.windowForeground);
    c.menuItemBackground = readColor(s, QStringLiteral("MenuItem/Background"), c.menuItemBackground);
    c.menuItemDownBackground = readColor(s, QStringLiteral("MenuItemDown/Background"), c.menuItemDownBackground);
    g_colors = c;

    // Menus: Qt 2 QPopupMenu + OThemeStyle metrics and painting (noahstyle.h). Installed
    // first: setStyle resets the per-class fonts (QPEApplication sets the font afterwards).
    app->setStyle(new ThemeStyle);

    QPalette pal = app->palette();
    for (QPalette::ColorGroup g : { QPalette::Active, QPalette::Inactive }) {
        pal.setColor(g, QPalette::Window, c.background);
        pal.setColor(g, QPalette::Button, c.background);
        pal.setColor(g, QPalette::WindowText, c.foreground);
        pal.setColor(g, QPalette::ButtonText, c.foreground);
        pal.setColor(g, QPalette::Base, c.windowBackground);
        pal.setColor(g, QPalette::Text, c.windowForeground);
        pal.setColor(g, QPalette::Highlight, c.selectBackground);
        pal.setColor(g, QPalette::HighlightedText, c.selectForeground);
    }
    app->setPalette(pal);

    const QString sp = qpeDir() + QStringLiteral("/pics/np1000/system/style/");
    auto pic = [&](const char *n) { return QStringLiteral("url(\"%1%2.png\")").arg(sp, QLatin1String(n)); };
    // Arrows: Qt 2 centres them at (16 - 7) / 2 = 4, Qt 6 rounds up to 5.
    // OThemeStyle::scrollBarMetrics: the slider moves over the length between the buttons
    // less 1 (1 pixel of padding, which the groove picture covers), and is at least 12 pixels long.
    const QString css = QStringLiteral(
        "QScrollBar:vertical { width: 16px; margin: 16px 0px 16px 0px; padding-bottom: 1px; border: none;"
        "  border-image: %1 0 0 0 0 stretch stretch; }"
        "QScrollBar::handle:vertical { min-height: 12px; border-image: %2 3 3 3 3 stretch stretch;"
        "  border-width: 3px; }"
        "QScrollBar::handle:vertical:pressed { border-image: %3 3 3 3 3 stretch stretch; }"
        "QScrollBar::sub-line:vertical, QScrollBar::add-line:vertical { height: 16px;"
        "  border-image: %4 0 0 0 0 stretch stretch; subcontrol-origin: margin; }"
        "QScrollBar::sub-line:vertical { subcontrol-position: top; }"
        "QScrollBar::add-line:vertical { subcontrol-position: bottom; }"
        "QScrollBar::up-arrow:vertical { image: %5; width: 7px; height: 4px;"
        "  position: relative; left: -1px; }"
        "QScrollBar::down-arrow:vertical { image: %6; width: 7px; height: 4px;"
        "  position: relative; left: -1px; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }"
        // Qt 2 OThemeStyle: the tab pictures, the selection-coloured line edit frame, the
        // check box pictures.
        "QTabBar::tab { border-image: %7 4 4 4 4 stretch stretch; border-width: 4px; padding: 0px 7px;"
        "  margin-top: 2px; min-height: 11px; }"
        "QTabBar::tab:selected { border-image: %8 4 4 4 4 stretch stretch; margin-top: 0px; margin-bottom: -2px; }"
        "QLineEdit { border: 2px solid %9; padding: 0px; }"
        "QHeaderView::section { background: #d9dce0; border: none; border-right: 2px solid %9;"
        "  padding-left: 3px; height: 21px; }"
        "QTreeView::item { height: 18px; padding-left: 2px; padding-top: 1px; }"
        "QCheckBox::indicator { width: 13px; height: 14px; image: %10; }"
        "QCheckBox::indicator:checked { image: %11; }"
        "QRadioButton { spacing: 7px; }"
        "QRadioButton::indicator { width: 13px; height: 13px; image: %12; }"
        "QRadioButton::indicator:checked { image: %13; }")
        .arg(pic("vscrollgroove"), pic("vscrollbutton_border"), pic("vscrollbuttondown_border"),
             pic("scrollbutton_border"), pic("arrowup"), pic("arrowdown"), pic("tab"), pic("tabdown"),
             c.selectBackground.name(), pic("checkbox"), pic("checkboxdown"), pic("radio"), pic("radiodown"));
    app->setStyleSheet(app->styleSheet() + css);
    return true;
}

} // namespace Noah
