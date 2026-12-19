/*
 * NMFileItem -- see nmfileitem.h.
 */
#include "nmfileitem.h"

#include "nmfiletypeiconset.h"
#include "nmmessagebox.h"

namespace {

// The vendor's yes/no prompt: a QMessageBox::warning with 是/否 button texts (Qt 2 codes;
// NMMessageBox returns the code of the clicked button).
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

} // namespace


#include <QDir>
#include <QFile>

NMFileItem::NMFileItem(QListWidget *parent, const QString &name, double total, double avail)
    : QListWidgetItem(parent), m_isDisk(true)
{
    setText(name);
    setData(Qt::UserRole + 1, sizeString(total) + QStringLiteral(" "));
    setData(Qt::UserRole + 2, sizeString(avail) + QStringLiteral(" "));
    setIcon(NMFileTypeIconSet::Instance()->icon(QStringLiteral("LOCAL")));
}

NMFileItem::NMFileItem(QListWidget *parent, const QFileInfo &fi)
    : QListWidgetItem(parent), m_fi(fi)
{
    const QString path = m_fi.filePath();
    QString iconName;
    QString name;
    QString size;

    if (m_fi.isDir()) {
        // The vendor showed the local disk (/mnt/UsrDisk) with its total and available
        // size; the port's storage root is $HOME, listed as an ordinary directory.
        name = m_fi.fileName();
        size = QStringLiteral("<DIR> ");
        iconName = QStringLiteral("FOLDER");
    } else {
        name = m_fi.fileName();
        size = sizeString(double(m_fi.size())) + QStringLiteral(" ");
        QString ext = name;
        ext.remove(0, ext.lastIndexOf(QLatin1Char('.')) + 1);
        iconName = ext;
    }

    setText(name);
    setData(Qt::UserRole + 1, size);
    setIcon(NMFileTypeIconSet::Instance()->icon(iconName));
    setData(Qt::UserRole + 2, m_fi.filePath());
}

QString NMFileItem::getFileType()
{
    QString t = m_fi.fileName();
    t.remove(0, t.lastIndexOf(QLatin1Char('.')) + 1);
    return t;
}

quint64 NMFileItem::getFileSize() const
{
    return quint64(m_fi.size());
}

QString NMFileItem::sortKey(int column, bool ascending) const
{
    // The vendor's key(): two one-character direction prefixes, then the column's text.
    const QChar s1(ascending ? QChar(0x00) : QChar(0xff));
    const QChar s2(ascending ? QChar(0xff) : QChar(0x00));

    if (!m_fi.isDir()) {
        if (column == 1)
            return QString(s1) + s2 + s2 + QString::number(m_fi.size()).rightJustified(8, QLatin1Char('0'));
        return QString(s1) + s2 + s2 + text().toLower();
    }
    if (column == 0) {
        // ".." (up) sorts ahead of the other directories.
        const bool special = m_fi.filePath().right(2) == QStringLiteral("..");
        if (special)
            return QString(s1) + s1 + s1 + text().toLower();
        return QString(s1) + s1 + s2 + text().toLower();
    }
    if (column == 1) {
        if (m_fi.filePath().right(2) == QStringLiteral(".."))
            return QString(s1) + s1 + s1 + QString::number(m_fi.size()).rightJustified(8, QLatin1Char('0'));
        return QString(s1) + s1 + s2 + QString::number(m_fi.size()).rightJustified(8, QLatin1Char('0'));
    }
    return QString(s1) + s2 + text().toLower();
}

bool NMFileItem::rename(const QString &name)
{
    if (name.isEmpty())
        return false;
    // Characters that are not allowed in a file name: / " ' * ?
    for (const QChar &c : name) {
        if (c == QLatin1Char('/') || c == QLatin1Char('"') || c == QLatin1Char('\'')
            || c == QLatin1Char('*') || c == QLatin1Char('?'))
            return false;
    }
    if (name.startsWith(QLatin1Char('.')))
        return false;

    const QString oldPath = m_fi.filePath();
    const QString newPath = m_fi.dir().filePath(name);

    if (QFile::exists(newPath)) {
        // "File name in use, replace?"
        if (askYesNo(nullptr,
                     QString::fromUtf8("\xe4\xbf\xa1\xe6\x81\xaf\xe6\x8f\x90\xe7\xa4\xba"),   // 信息提示
                     QString::fromUtf8("\xe6\x96\x87\xe4\xbb\xb6\xe9\x87\x8d\xe5\x90\x8d,"
                                       "\xe7\xa1\xae\xe5\xae\x9a\xe6\x9b\xbf\xe6\x8d\xa2?"))  // 文件重名,确定替换?
            != NMMessageBox::Yes)
            return true;
    }

    if (!QFile::rename(oldPath, newPath)) {
        perror("rename\n");
        return false;
    }
    return true;
}

QString NMFileItem::sizeString(double size)
{
    // The vendor's flat "> limit" chain (G, M, K, B).
    if (size > 1073741824.0)
        return QString::number(size * 9.313225746154785e-10, 'f', 1) + QStringLiteral("G");
    if (size > 1048576.0)
        return QString::number(size * 9.5367431640625e-07, 'f', 1) + QStringLiteral("M");
    if (size > 1024.0)
        return QString::number(size * 9.765625e-04, 'f', 1) + QStringLiteral("K");
    return QString::number(size) + QStringLiteral("B");
}
