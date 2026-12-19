/*
 * NMFileHeader -- see nmfileheader.h.
 *
 * The vendor header (sampled from the device): cells #d8dbe0 with 1px #266fe6 borders
 * (top, bottom, left and between columns), the title in the theme foreground (#000c56) at
 * noah 12, and a small sort arrow after the sorted column's title.
 */
#include "nmfileheader.h"

#include "noahfonts.h"

#include <QMouseEvent>
#include <QPainter>

namespace {
const QColor kBg(0xd8, 0xdb, 0xe0);
const QColor kLine(0x26, 0x6f, 0xe6);
const QColor kText(0x00, 0x0c, 0x56);
} // namespace

NMFileHeader::NMFileHeader(QWidget *parent)
    : QWidget(parent)
{
    setFixedHeight(Height);
}

void NMFileHeader::setColumns(const QStringList &headers)
{
    m_headers = headers;
    update();
}

void NMFileHeader::setSortColumn(int column, bool ascending)
{
    m_sortColumn = column;
    m_ascending = ascending;
    update();
}

// The column widths mirror the vendor's QListView columns: the first takes the rest, then
// 60 (size) and 80 (available) at the storage root.
QRect NMFileHeader::columnRect(int i) const
{
    const int n = m_headers.size();
    const int w0 = n == 3 ? width() - 60 - 80 : width() - 60;
    const int widths[3] = { w0, 60, 80 };
    int x = 0;
    for (int k = 0; k < i; ++k)
        x += widths[k];
    return QRect(x, 0, widths[i], height());
}

int NMFileHeader::columnAt(int x) const
{
    for (int i = 0; i < m_headers.size(); ++i)
        if (columnRect(i).contains(QPoint(x, 0)))
            return i;
    return -1;
}

void NMFileHeader::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const int n = m_headers.size();
    for (int i = 0; i < n; ++i) {
        const QRect r = columnRect(i);
        p.fillRect(r, kBg);
    }
    // Borders.
    p.fillRect(rect(), Qt::NoBrush);
    p.setPen(kLine);
    p.drawLine(0, 0, width() - 1, 0);
    p.drawLine(0, height() - 1, width() - 1, height() - 1);
    p.drawLine(0, 0, 0, height() - 1);
    for (int i = 1; i < n; ++i) {
        const int x = columnRect(i).left();
        p.drawLine(x, 0, x, height() - 1);
    }
    // Titles and the sort arrow.
    QFont f = Noah::deviceFont(QStringLiteral("noah"), 12);
    p.setFont(f);
    p.setPen(kText);
    QFontMetrics fm(f);
    for (int i = 0; i < n; ++i) {
        const QRect r = columnRect(i);
        p.drawText(r.adjusted(6, 0, -4, 0), Qt::AlignVCenter | Qt::AlignLeft, m_headers[i]);
        if (i == m_sortColumn) {
            const int ax = r.left() + 6 + fm.horizontalAdvance(m_headers[i]) + 4;
            const int ay = r.center().y();
            QPolygon tri;
            if (m_ascending)
                tri << QPoint(ax, ay - 2) << QPoint(ax + 7, ay - 2) << QPoint(ax + 3, ay + 3);
            else
                tri << QPoint(ax, ay + 3) << QPoint(ax + 7, ay + 3) << QPoint(ax + 3, ay - 2);
            p.setBrush(kText);
            p.drawPolygon(tri);
            p.setBrush(Qt::NoBrush);
        }
    }
}

void NMFileHeader::mousePressEvent(QMouseEvent *e)
{
    const int c = columnAt(e->position().toPoint().x());
    if (c >= 0)
        emit clicked(c);
}
