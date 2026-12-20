/*
 * Qt2ListView -- a Qt 2.3 QListView (flat, multi-column) with the device theme, on top of
 * QListWidget.
 *
 * Reproduces what the NP1501 apps' QListViews look like:
 *  - the frame (StyledPanel, line width 2) with the header inside it (QListView::
 *    updateGeometries: viewport margin top = header height = lineSpacing + 6);
 *  - the header sections (QHeader::paintSection / paintSectionLabel with OThemeStyle's
 *    Bevel: the bevel picture with a 1-pixel highlight ring), the label at (x + 4, y + 2) and
 *    the sort arrow (an outline triangle, ▽ ascending) at text width + 16;
 *  - the columns: addColumn(label, -1) sizes the section to the label (+ 12) in Maximum
 *    mode, which grows with the items' text; Manual columns keep their width;
 *  - the rows (QListViewItem::setup / paintCell): height max(font height, pixmap) + 2,
 *    rounded up to even; the pixmap at x 1, the text after it, "..." truncation, alignment
 *    per column; the selection fills only the columns (allColumnsShowFocus), the area to
 *    the right of the last column stays the base colour;
 *  - the vertical scroll bar where QScrollView put it under the Windows style: below the
 *    header and the frame width (y = 2 * frame + header), inside the frame on the right.
 *
 * Column texts: column 0 is the item's text(), column c > 0 is data(Qt::UserRole + c).
 * Column 0 shows the item's icon (at its own pixmap size).
 */
#ifndef NOAH_QT2LISTVIEW_H
#define NOAH_QT2LISTVIEW_H

#include <QListWidget>
#include <QVector>

class QScrollBar;

namespace Noah {

class Qt2ListViewHeader;

class Qt2ListView : public QListWidget
{
    Q_OBJECT
public:
    enum WidthMode { Manual, Maximum };

    explicit Qt2ListView(QWidget *parent = nullptr);

    int addColumn(const QString &label, int width = -1);
    void removeColumn(int column);
    int columns() const { return int(cols_.size()); }
    void setColumnText(int column, const QString &label);
    QString columnText(int column) const;
    void setColumnWidth(int column, int width);
    int columnWidth(int column) const;      // 0 for a column that does not exist
    void setColumnWidthMode(int column, WidthMode mode);
    void setColumnAlignment(int column, Qt::Alignment align);
    Qt::Alignment columnAlignment(int column) const;
    // The header's sort indicator (QHeader::setSortIndicator); column -1: none.
    void setSortIndicator(int column, bool ascending);
    void setAllColumnsShowFocus(bool on);

    int itemMargin() const { return 1; }
    int frameWidth() const { return 2; }
    int headerHeight() const;
    int rowHeight() const;
    static QString cellText(const QListWidgetItem *item, int column);
    // QListView::widthChanged: Maximum columns grow to the item's text.
    void itemWidthChanged(const QListWidgetItem *item);

signals:
    void headerClicked(int column);

protected:
    // The list's own resize (Qt 2 QWidget::resizeEvent). Qt 6's resizeEvent() of a scroll
    // area is the viewport's resize; the area's own resize does not reach it.
    virtual void listResizeEvent(QResizeEvent *) {}

    bool event(QEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void rowsInserted(const QModelIndex &parent, int start, int end) override;

private:
    friend class Qt2ListViewHeader;
    friend class Qt2ListViewDelegate;
    struct Column {
        QString label;
        int width = 0;
        WidthMode mode = Maximum;
        Qt::Alignment align = Qt::AlignLeft;
    };
    void layoutChildren();
    void columnsChanged();

    QVector<Column> cols_;
    bool allColumnsShowFocus_ = false;
    Qt2ListViewHeader *header_ = nullptr;
    QScrollBar *vbar_ = nullptr;
    bool adjustingRange_ = false;
};

} // namespace Noah

#endif
