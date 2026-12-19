/*
 * NMFileHeader -- the column header strip above the file lists (rmanager).
 *
 * The vendor's NMFileView/NMResultView are QListView with columns, so they show a header
 * (文件名 / 大小 / 可用大小 at the storage root, 文件名 / 大小 elsewhere) with a sort
 * indicator; Qt 6's QListWidget has none, so the strip is drawn here. Clicking a column
 * sorts by it (clicking the sorted column again reverses).
 */
#ifndef RMANAGER_NMFILEHEADER_H
#define RMANAGER_NMFILEHEADER_H

#include <QStringList>
#include <QWidget>

class NMFileHeader : public QWidget
{
    Q_OBJECT
public:
    explicit NMFileHeader(QWidget *parent = nullptr);

    void setColumns(const QStringList &headers);
    void setSortColumn(int column, bool ascending);

    enum { Height = 24 };

signals:
    void clicked(int column);

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;

private:
    int columnAt(int x) const;
    QRect columnRect(int i) const;
    QStringList m_headers;
    int m_sortColumn = 0;
    bool m_ascending = true;
};

#endif // RMANAGER_NMFILEHEADER_H
