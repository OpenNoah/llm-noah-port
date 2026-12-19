/*
 * Helpers shared by the rmanager classes.
 *
 * - The vendor's prompts: QMessageBox::warning with 是/否 or 确定 button texts (Qt 2
 *   codes; NMMessageBox returns the code of the clicked button).
 * - The file operations the vendor ran through the shell (/bin/rm -rf, /bin/cp -fpR,
 *   /bin/mv -f), done with QFile/QDir so they work on any host.
 * - Opening a file with its associated application: $QPEDIR/apps/resourcemanager.app
 *   [MineType] maps the lower-cased extension to a .desktop link (the vendor's AppLnk);
 *   its Exec= program is started with the file's path as the argument.
 */
#ifndef RMANAGER_RMCOMMON_H
#define RMANAGER_RMCOMMON_H

#include <QString>

class QWidget;

namespace Rm {

int askYesNo(QWidget *parent, const QString &caption, const QString &text);
int warnOk(QWidget *parent, const QString &caption, const QString &text);

// rm -rf PATH: true when PATH no longer exists.
bool removePath(const QString &path);
// cp -fpR SRC DST (DST is the new name, not the directory to copy into).
bool copyPath(const QString &src, const QString &dst);
// mv -f SRC DST (DST is the new name): a rename, or copy + remove across file systems.
bool movePath(const QString &src, const QString &dst);

// The extension the vendor keyed the association on: everything after the last '.'
// (the whole name when there is none).
QString fileType(const QString &fileName);
// Starts the application associated with the file; -1 when there is none (or its program
// cannot be found), 0 when it was started.
int launchFile(const QString &path);

} // namespace Rm

#endif // RMANAGER_RMCOMMON_H
