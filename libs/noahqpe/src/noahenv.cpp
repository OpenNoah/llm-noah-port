#include "noahenv.h"

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLocale>
#include <QSet>
#include <QStandardPaths>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace Noah {

namespace {

// The executable's directory, before QCoreApplication exists (applicationDirPath needs it).
QString exeDir(const char *argv0)
{
    QString path;
#if defined(Q_OS_WIN)
    wchar_t buf[MAX_PATH * 4];
    const DWORD n = GetModuleFileNameW(nullptr, buf, DWORD(sizeof buf / sizeof *buf));
    if (n > 0 && n < sizeof buf / sizeof *buf)
        path = QString::fromWCharArray(buf, int(n));
#elif defined(Q_OS_LINUX)
    path = QFile::symLinkTarget(QStringLiteral("/proc/self/exe"));
#endif
    if (path.isEmpty() && argv0)
        path = QString::fromLocal8Bit(argv0);
    return path.isEmpty() ? QString() : QFileInfo(path).absolutePath();
}

// Reads one file into vars (later files override earlier ones).
bool readFile(const QString &file, QList<QPair<QByteArray, QByteArray>> &vars)
{
    QFile f(file);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;
    while (!f.atEnd()) {
        QByteArray line = f.readLine().trimmed();
        if (line.startsWith("\xef\xbb\xbf"))      // UTF-8 BOM (Windows Notepad)
            line = line.mid(3).trimmed();
        if (line.isEmpty() || line.startsWith('#'))
            continue;
        if (line.startsWith("export "))
            line = line.mid(7).trimmed();
        const int eq = line.indexOf('=');
        if (eq <= 0)
            continue;
        const QByteArray key = line.left(eq).trimmed();
        QByteArray value = line.mid(eq + 1).trimmed();
        if (value.size() >= 2 && (value.front() == '"' || value.front() == '\'')
            && value.back() == value.front())
            value = value.mid(1, value.size() - 2);
        vars.append({ key, value });
    }
    return true;
}

} // namespace

QStringList loadEnvFiles(const char *argv0)
{
    QStringList files;
    const QString dir = exeDir(argv0);
    if (!dir.isEmpty())
        files << dir + QStringLiteral("/noah.env");
    const QString config = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation);
    if (!config.isEmpty())
        files << config + QStringLiteral("/noah/noah.env");
    const QString extra = qEnvironmentVariable("NOAH_ENV_FILE");
    if (!extra.isEmpty())
        files << extra;

    QList<QPair<QByteArray, QByteArray>> vars;
    QStringList read;
    for (const QString &f : files) {
        if (readFile(f, vars))
            read << QDir::toNativeSeparators(f);
    }
    // The environment wins over the files; among the files, the last assignment wins.
    QSet<QByteArray> fromEnv;
    for (const auto &kv : vars) {
        if (!fromEnv.contains(kv.first) && qEnvironmentVariableIsSet(kv.first.constData()))
            fromEnv.insert(kv.first);
    }
    for (const auto &kv : vars) {
        if (!fromEnv.contains(kv.first))
            qputenv(kv.first.constData(), kv.second);
    }
    return read;
}

void applyLocale()
{
    QString name;
    for (const char *var : { "LC_ALL", "LC_MESSAGES", "LANG" }) {
        name = qEnvironmentVariable(var);
        if (!name.isEmpty())
            break;
    }
    if (name.isEmpty())
        return;
    // zh_CN.UTF-8@modifier -> zh_CN
    for (const QChar c : { QLatin1Char('.'), QLatin1Char('@') }) {
        const int cut = name.indexOf(c);
        if (cut >= 0)
            name.truncate(cut);
    }
    QLocale::setDefault(name == QLatin1String("POSIX") ? QLocale::c() : QLocale(name));
}

} // namespace Noah
