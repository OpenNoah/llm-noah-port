/*
 * Environment settings from files, for hosts where setting environment variables is awkward
 * (Windows shortcuts, double-clicked executables).
 *
 * loadEnvFiles() reads "noah.env" files of KEY=VALUE lines and sets each variable that is
 * not already set in the environment. It runs before QApplication is constructed (from
 * QPEApplication), so Qt's own variables (QT_SCALE_FACTOR, QT_QPA_PLATFORM, ...) work too.
 * Files, later ones overriding earlier ones (the real environment overrides both):
 *   <directory of the executable>/noah.env
 *   <user config directory>/noah/noah.env   (~/.config/noah, %LOCALAPPDATA%\noah)
 *   $NOAH_ENV_FILE                          (if set)
 * Format: one KEY=VALUE per line; blank lines and lines starting with '#' are ignored; an
 * "export " prefix and quotes around the value are accepted; no variable expansion.
 *
 * applyLocale() makes LC_ALL / LC_MESSAGES / LANG (the first one set, POSIX order) Qt's
 * default locale (QLocale::setDefault), encoding and modifier stripped ("zh_CN.utf8" ->
 * zh_CN). Qt reads these variables for QLocale::system() on Unix only; this makes them work
 * on Windows as well. The apps pick their translations from QLocale() (the default).
 */
#ifndef NOAH_NOAHENV_H
#define NOAH_NOAHENV_H

#include <QStringList>

namespace Noah {

// Returns the files that were read.
QStringList loadEnvFiles(const char *argv0);
void applyLocale();

} // namespace Noah

#endif
