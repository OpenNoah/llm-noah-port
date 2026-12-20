/*
 * NMResultItem -- see nmresultitem.h.
 */
#include "nmresultitem.h"

#include "nmfiletypeiconset.h"

NMResultItem::NMResultItem(QListWidget *parent, const QFileInfo &fi)
    : QListWidgetItem(parent), m_fi(fi)
{
    setText(m_fi.fileName());
    QString iconName;
    if (!m_fi.isDir()) {
        setData(Qt::UserRole + 1, sizeString(double(m_fi.size())) + QStringLiteral(" "));
        QString ext = m_fi.fileName();
        ext.remove(0, ext.lastIndexOf(QLatin1Char('.')) + 1);
        iconName = ext;
    } else {
        setData(Qt::UserRole + 1, QStringLiteral("<DIR> "));
        iconName = m_fi.filePath().right(2) == QStringLiteral("..") ? QStringLiteral("UPDIRECT")
                                                                    : QStringLiteral("FOLDER");
    }
    setIcon(NMFileTypeIconSet::Instance()->icon(iconName));
}

QString NMResultItem::getFileType()
{
    QString t = m_fi.fileName();
    t.remove(0, t.lastIndexOf(QLatin1Char('.')) + 1);
    return t;
}

QString NMResultItem::sizeString(double size)
{
    // Same scaling as NMFileItem::sizeString.
    if (size > 1073741824.0)
        return QString::number(size * 9.313225746154785e-10, 'f', 1) + QStringLiteral("G");
    if (size > 1048576.0)
        return QString::number(size * 9.5367431640625e-07, 'f', 1) + QStringLiteral("M");
    if (size > 1024.0)
        return QString::number(size * 9.765625e-04, 'f', 1) + QStringLiteral("K");
    return QString::number(size, 'g', 6) + QStringLiteral("B");
}

QString NMResultItem::sortKey(int column, bool ascending) const
{
    const QChar s1(ascending ? QChar(0x00) : QChar(0xff));
    const QChar s2(ascending ? QChar(0xff) : QChar(0x00));
    const QString size = QString::number(m_fi.size()).rightJustified(8, QLatin1Char('0'));
    const bool up = m_fi.filePath().right(2) == QStringLiteral("..");
    if (m_fi.isDir()) {
        if (column == 0)
            return QString(s1) + s1 + (up ? s1 : s2) + text().toLower();
        if (column == 1)
            return QString(s1) + s1 + (up ? s1 : s2) + size;
        return QString(s1) + s2 + data(Qt::UserRole + column).toString().toLower();
    }
    if (column == 1)
        return QString(s1) + s2 + s2 + size;
    return QString(s1) + s2 + s2 + (column == 0 ? text() : data(Qt::UserRole + column).toString()).toLower();
}
