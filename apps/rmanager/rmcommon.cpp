/*
 * Helpers shared by the rmanager classes -- see rmcommon.h.
 */
#include "rmcommon.h"

#include "nmmessagebox.h"
#include "noahpaths.h"

#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QSettings>
#include <QStandardPaths>
#include <QTextStream>

namespace Rm {

int askYesNo(QWidget *parent, const QString &caption, const QString &text)
{
    NMMessageBox mb(caption, text, NMMessageBox::Warning, NMMessageBox::Yes, NMMessageBox::No, 0,
                    parent, true);
    mb.setButtonText(NMMessageBox::Yes, QString::fromUtf8("\xe6\x98\xaf"));   // 是
    mb.setButtonText(NMMessageBox::No, QString::fromUtf8("\xe5\x90\xa6"));    // 否
    return mb.exec();
}

int warnOk(QWidget *parent, const QString &caption, const QString &text)
{
    NMMessageBox mb(caption, text, NMMessageBox::Warning, NMMessageBox::Ok, 0, 0, parent, true);
    mb.setButtonText(NMMessageBox::Ok, QString::fromUtf8("\xe7\xa1\xae\xe5\xae\x9a"));   // 确定
    return mb.exec();
}

namespace {
// "." and ".." name the directory itself or its parent: rm/cp/mv refuse them.
bool isDotEntry(const QString &path)
{
    const QString n = QFileInfo(path).fileName();
    return n == QLatin1String(".") || n == QLatin1String("..");
}
} // namespace

bool removePath(const QString &path)
{
    if (path.isEmpty() || isDotEntry(path))
        return false;
    const QFileInfo fi(path);
    if (!fi.exists() && !fi.isSymLink())
        return true;
    if (fi.isDir() && !fi.isSymLink())
        return QDir(path).removeRecursively();
    return QFile::remove(path);
}

bool copyPath(const QString &src, const QString &dst)
{
    if (isDotEntry(src))
        return false;
    const QFileInfo fi(src);
    if (fi.isDir() && !fi.isSymLink()) {
        // Copying a directory into itself would never end (cp refuses it too).
        const QString s = fi.canonicalFilePath() + QLatin1Char('/');
        if ((QFileInfo(dst).absoluteFilePath() + QLatin1Char('/')).startsWith(s))
            return false;
        if (QFileInfo(dst).isFile())
            QFile::remove(dst);
        if (!QDir().mkpath(dst))
            return false;
        bool ok = true;
        const QFileInfoList entries =
            QDir(src).entryInfoList(QDir::AllEntries | QDir::Hidden | QDir::System
                                    | QDir::NoDotAndDotDot);
        for (const QFileInfo &e : entries)
            ok = copyPath(e.filePath(), dst + QLatin1Char('/') + e.fileName()) && ok;
        QFile::setPermissions(dst, fi.permissions());
        return ok;
    }
    // -f: an existing target is replaced.
    if (QFileInfo::exists(dst) || QFileInfo(dst).isSymLink())
        removePath(dst);
    if (fi.isSymLink())
        return QFile::link(fi.symLinkTarget(), dst);
    // QFile::copy keeps the permissions; -p also keeps the modification time.
    if (!QFile::copy(src, dst))
        return false;
    QFile out(dst);
    if (out.open(QIODevice::ReadWrite))
        out.setFileTime(fi.lastModified(), QFileDevice::FileModificationTime);
    return true;
}

bool movePath(const QString &src, const QString &dst)
{
    if (isDotEntry(src))
        return false;
    // The same file under another spelling (a case change on a case-insensitive file
    // system): a plain rename, never "replace" (that would remove the source).
    const bool same = QFileInfo::exists(dst)
                      && QFileInfo(dst).canonicalFilePath() == QFileInfo(src).canonicalFilePath();
    if (same)
        return src == dst || QFile::rename(src, dst) || QDir().rename(src, dst);
    if (QFileInfo::exists(dst) || QFileInfo(dst).isSymLink()) {
        // mv -f replaces a file; a directory only when it is empty (rename(2)).
        if (QFileInfo(dst).isDir() && !QFileInfo(dst).isSymLink()) {
            if (!QDir().rmdir(dst))
                return false;
        } else if (!QFile::remove(dst)) {
            return false;
        }
    }
    if (QFile::rename(src, dst) || QDir().rename(src, dst))
        return true;
    // Another file system: copy, then remove the source.
    if (!copyPath(src, dst))
        return false;
    return removePath(src);
}

QString fileType(const QString &fileName)
{
    QString t = fileName;
    t.remove(0, t.lastIndexOf(QLatin1Char('.')) + 1);
    return t;
}

namespace {

// The Exec= line of a .desktop link (the vendor's AppLnk::exec()).
QString desktopExec(const QString &file)
{
    QFile f(file);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return QString();
    QTextStream ts(&f);
    while (!ts.atEnd()) {
        const QString line = ts.readLine().trimmed();
        if (line.startsWith(QLatin1String("Exec="))) {
            // The program only (a link may carry arguments after it).
            return line.mid(5).trimmed().section(QLatin1Char(' '), 0, 0);
        }
    }
    return QString();
}

// The port's program for a device Exec name: next to this program (installed: all in one
// bin/ directory), in the build tree's sibling directory (build/apps/scical/SciCal), in
// $QPEDIR/bin, then on PATH; the name as given, then lower-cased.
QString findProgram(const QString &exec)
{
    if (exec.isEmpty())
        return QString();
    const QString appDir = QCoreApplication::applicationDirPath();
    QStringList names{ exec };
    if (exec.toLower() != exec)
        names << exec.toLower();
    const QStringList dirs{ appDir, appDir + QStringLiteral("/../") + exec.toLower(),
                            Noah::qpeDir() + QStringLiteral("/bin") };
    for (const QString &name : names) {
        const QString p = QStandardPaths::findExecutable(name, dirs);
        if (!p.isEmpty() && QFileInfo(p).canonicalFilePath()
                                != QFileInfo(QCoreApplication::applicationFilePath())
                                       .canonicalFilePath())
            return p;
    }
    for (const QString &name : names) {
        const QString p = QStandardPaths::findExecutable(name);
        if (!p.isEmpty())
            return p;
    }
    return QString();
}

} // namespace

int launchFile(const QString &path)
{
    QSettings cfg(Noah::qpeDir() + QStringLiteral("/apps/resourcemanager.app"),
                  QSettings::IniFormat);
    const QString link =
        cfg.value(QStringLiteral("MineType/") + fileType(QFileInfo(path).fileName()).toLower())
            .toString()
            .trimmed();
    if (link.isEmpty())
        return -1;   // the vendor tried its package handlers (_tnm_p, ipk, unipk) here
    const QString program = findProgram(desktopExec(Noah::qpeDir() + QLatin1Char('/') + link));
    if (program.isEmpty())
        return -1;
    return QProcess::startDetached(program, { path }) ? 0 : -1;
}

} // namespace Rm
