/*
 * Run-time locations of the device file system for the ported applications.
 *
 * On the NP1501 the applications read their pictures, help and fonts from $OPIEDIR
 * (/mnt/ProgFS/QtPalmtop), data such as sounds from /mnt/Data (QtPalmtop/data is a link
 * to it), and keep settings files in /Settings. The port resolves the same trees on the
 * host (the repository's assets/ directory holds the files copied from the vendor rootfs).
 *
 *  qpeDir():      $QPEDIR, $OPIEDIR, <app>/../share/noah/QtPalmtop, <app>/QtPalmtop,
 *                 the NOAH_QPE_DIR build setting (first existing).
 *  dataDir():     $NOAH_DATA_DIR, qpeDir()/data, qpeDir()/../Data, qpeDir()/../../Data
 *                 (the firmware layout mnt/ProgFS/QtPalmtop + mnt/Data), the NOAH_DATA_DIR
 *                 build setting.
 *  settingsDir(): $NOAH_SETTINGS_DIR, else <config>/noah/Settings (created on demand).
 *  fontDir():     $NOAH_FONT_DIR, qpeDir()/../fonts (the repository's assets/fonts, the
 *                 installed share/noah/fonts), the NOAH_FONT_DIR build setting. It holds the
 *                 device's bitmap fonts (firmware /mnt/ProgFS/qt-2.3.10/lib/fonts, converted
 *                 by scripts/convert-fonts.py).
 */
#ifndef NOAH_PATHS_H
#define NOAH_PATHS_H

#include <QString>

namespace Noah {

QString qpeDir();
QString dataDir();
QString settingsDir();
QString fontDir();

// qpeDir() + "/pics/" + rel
QString picPath(const QString &rel);
// The help page of a window: qpeDir()/help/<lang>/html/<app>-<window>.html, falling back to
// <window>.html and to the zh_CN help (the firmware's language).
QString helpFile(const QString &app, const QString &window);

} // namespace Noah

#endif
