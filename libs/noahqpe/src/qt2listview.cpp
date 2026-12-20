#include "qt2listview.h"

#include "noahpaths.h"
#include "noahtheme.h"

#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QResizeEvent>
#include <QScrollBar>
#include <QStyledItemDelegate>

#include <cstdlib>

namespace Noah {

namespace {

// The list's frame as the device draws it (Qt 2 StyledPanel | Sunken, line width 2, under
// OThemeStyle): measured from the vendor screens.
const QColor kFrameColor(190, 197, 202);

// Qt 2 QPainter::drawText(x, y, w, h, flags, text) for one line: the line box at
// h / 2 - fm.height() / 2 (AlignVCenter), the baseline at its top + ascent; horizontally
// at the left, w - width (AlignRight) or w / 2 - width / 2 (AlignHCenter).
void qt2DrawText(QPainter *p, const QRect &r, Qt::Alignment align, const QString &s)
{
    const QFontMetrics fm = p->fontMetrics();
    const int tw = fm.horizontalAdvance(s);
    int x = r.x();
    if (align & Qt::AlignRight)
        x = r.x() + r.width() - tw;
    else if (align & Qt::AlignHCenter)
        x = r.x() + r.width() / 2 - tw / 2;
    int y = r.y();
    if (align & Qt::AlignBottom)
        y = r.y() + r.height() - fm.height();
    else if (!(align & Qt::AlignTop))
        y = r.y() + r.height() / 2 - fm.height() / 2;
    p->drawText(x, y + fm.ascent(), s);
}

// A line as Qt/Embedded's raster painter drew it (Bresenham, both end points); Qt 6's
// rasteriser places diagonal steps differently.
void qt2DrawLine(QPainter *p, const QColor &color, int x0, int y0, int x1, int y1)
{
    const int dx = std::abs(x1 - x0), dy = std::abs(y1 - y0);
    const int sx = x1 > x0 ? 1 : -1, sy = y1 > y0 ? 1 : -1;
    if (dx >= dy) {
        int e = dx / 2;
        for (int x = x0, y = y0;; x += sx) {
            p->fillRect(x, y, 1, 1, color);
            if (x == x1)
                break;
            if ((e -= dy) < 0) {
                y += sy;
                e += dx;
            }
        }
    } else {
        int e = dy / 2;
        for (int y = y0, x = x0;; y += sy) {
            p->fillRect(x, y, 1, 1, color);
            if (y == y1)
                break;
            if ((e -= dx) < 0) {
                x += sx;
                e += dy;
            }
        }
    }
}

QImage stylePicture(const char *name)
{
    return QImage(picPath(QStringLiteral("np1000/system/style/") + QLatin1String(name)));
}

} // namespace

// The header (QHeader, horizontal, clickable sections).
class Qt2ListViewHeader : public QWidget
{
public:
    explicit Qt2ListViewHeader(Qt2ListView *view) : QWidget(view), view_(view)
    {
        bevel_ = stylePicture("bevel.png");
        bevelDown_ = stylePicture("beveldown.png");
    }

    int sortColumn = -1;
    bool sortAscending = true;

protected:
    int sectionAt(int x) const
    {
        int pos = 0;
        for (int i = 0; i < view_->columns(); ++i) {
            pos += view_->columnWidth(i);
            if (x < pos)
                return i;
        }
        return -1;
    }

    void mousePressEvent(QMouseEvent *e) override
    {
        pressed_ = sectionAt(e->position().toPoint().x());
        update();
    }

    void mouseReleaseEvent(QMouseEvent *e) override
    {
        const int s = pressed_;
        pressed_ = -1;
        update();
        if (s >= 0 && s == sectionAt(e->position().toPoint().x()))
            emit view_->headerClicked(s);
    }

    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        const ThemeColors &c = themeColors();
        // Beyond the last section: the header's background.
        p.fillRect(rect(), c.background);
        p.setFont(font());
        int x = 0;
        for (int i = 0; i < view_->columns(); ++i) {
            const QRect fr(x, 0, view_->columnWidth(i), height());
            x += fr.width();
            if (fr.width() <= 0)
                continue;
            paintSection(p, i, fr);
        }
    }

private:
    // QHeader::paintSection (clickable: style().drawBevelButton over the whole section) and
    // paintSectionLabel. OThemeStyle's Bevel: the picture scaled into the section, a
    // 1-pixel highlight ring (Highlight = 1, Border = 0); its light and shadow colours show
    // as the theme's select colour on the device.
    void paintSection(QPainter &p, int i, const QRect &fr)
    {
        const ThemeColors &c = themeColors();
        const QImage &img = (i == pressed_) ? bevelDown_ : bevel_;
        if (!img.isNull())
            p.drawImage(fr, img);
        else
            p.fillRect(fr, i == pressed_ ? QColor(192, 192, 192) : QColor(216, 219, 224));
        p.setPen(c.selectBackground);
        p.setBrush(Qt::NoBrush);
        p.drawRect(fr.adjusted(0, 0, -1, -1));

        const QString s = view_->columnText(i);
        p.setPen(c.foreground);
        const QRect r(fr.x() + 4, fr.y() + 2, fr.width() - 6, fr.height() - 4);
        p.save();
        p.setClipRect(fr);
        qt2DrawText(&p, r, Qt::AlignLeft | Qt::AlignVCenter, s);
        p.restore();

        const int arrowWidth = height() / 2;
        const int arrowHeight = fr.height() - 6;
        const int tw = p.fontMetrics().horizontalAdvance(s) + 16;
        if (sortColumn == i && tw + arrowWidth + 2 < fr.width()) {
            const int ax = fr.x() + tw;
            const QColor col = c.selectBackground;   // light and dark: both the select colour
            const int mx = ax + arrowWidth / 2;
            if (sortAscending) {
                qt2DrawLine(&p, col, ax + arrowWidth, 4, mx, arrowHeight);
                qt2DrawLine(&p, col, mx, arrowHeight, ax, 4);
                qt2DrawLine(&p, col, ax, 4, ax + arrowWidth, 4);
            } else {
                qt2DrawLine(&p, col, ax, arrowHeight, ax + arrowWidth, arrowHeight);
                qt2DrawLine(&p, col, ax + arrowWidth, arrowHeight, mx, 4);
                qt2DrawLine(&p, col, ax, arrowHeight, mx, 4);
            }
        }
    }

    Qt2ListView *view_;
    QImage bevel_, bevelDown_;
    int pressed_ = -1;
};

// The rows: QListViewItem::paintCell for each column, then the empty area.
class Qt2ListViewDelegate : public QStyledItemDelegate
{
public:
    explicit Qt2ListViewDelegate(Qt2ListView *view) : QStyledItemDelegate(view), view_(view) {}

    QSize sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const override
    {
        int w = 0;
        for (int i = 0; i < view_->columns(); ++i)
            w += view_->columnWidth(i);
        return QSize(w, view_->rowHeight());
    }

    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &index) const override
    {
        const QListWidgetItem *item = view_->item(index.row());
        if (!item)
            return;
        const ThemeColors &c = themeColors();
        const bool selected = opt.state & QStyle::State_Selected;
        const QRect row = opt.rect;
        p->save();
        p->setFont(view_->font());
        p->fillRect(QRect(row.x(), row.y(), view_->viewport()->width() - row.x(), row.height()),
                    c.windowBackground);
        int x = row.x();
        for (int col = 0; col < view_->columns(); ++col) {
            const int w = view_->columnWidth(col);
            if (w > 0) {
                p->save();
                p->setClipRect(QRect(x, row.y(), w, row.height()));
                p->translate(x, row.y());
                paintCell(p, item, col, w, row.height(), selected, c);
                p->restore();
            }
            x += w;
        }
        p->restore();
    }

private:
    void paintCell(QPainter *p, const QListWidgetItem *item, int column, int width, int height,
                   bool selected, const ThemeColors &c) const
    {
        const int margin = view_->itemMargin();
        const QFontMetrics fm = p->fontMetrics();
        QPixmap icon;
        if (column == 0 && !item->icon().isNull()) {
            const QList<QSize> sizes = item->icon().availableSizes();
            icon = item->icon().pixmap(sizes.isEmpty() ? QSize(16, 16) : sizes.first());
        }
        QString t = Qt2ListView::cellText(item, column);
        // The "..." truncation.
        const int pw = icon.isNull() ? margin : icon.width() + margin;
        if (fm.horizontalAdvance(t) + pw > width) {
            QString tmp = QStringLiteral("...");
            int i = 0;
            while (i < t.size() && fm.horizontalAdvance(tmp + t[i]) + pw < width)
                tmp += t[i++];
            tmp.remove(0, 3);
            if (tmp.isEmpty())
                tmp = t.left(1);
            t = tmp + QStringLiteral("...");
        }

        int r = margin;
        p->fillRect(0, 0, width, height, c.windowBackground);
        const Qt::Alignment align = view_->columnAlignment(column);
        const int marg = margin;
        if (selected && (column == 0 || view_->allColumnsShowFocus_)) {
            p->fillRect(r - marg, 0, width - r + marg, height, c.selectBackground);
            p->setPen(c.selectForeground);
        } else {
            p->setPen(c.windowForeground);
        }
        if (!icon.isNull()) {
            p->drawPixmap(r, (height - icon.height()) / 2, icon);
            r += icon.width() + margin;
        }
        if (!t.isEmpty())
            qt2DrawText(p, QRect(r, 0, width - marg - r, height), align | Qt::AlignVCenter, t);
    }

    Qt2ListView *view_;
};

Qt2ListView::Qt2ListView(QWidget *parent)
    : QListWidget(parent)
{
    setFrameStyle(QFrame::NoFrame);
    setUniformItemSizes(true);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    verticalScrollBar()->setSingleStep(20);   // QScrollView: line step 20
    setItemDelegate(new Qt2ListViewDelegate(this));
    QPalette pal = palette();
    pal.setColor(QPalette::Base, themeColors().windowBackground);
    setPalette(pal);

    header_ = new Qt2ListViewHeader(this);
    vbar_ = new QScrollBar(Qt::Vertical, this);
    vbar_->setRange(0, 0);
    vbar_->hide();
    QScrollBar *inner = verticalScrollBar();
    connect(inner, &QScrollBar::rangeChanged, this, [this, inner](int min, int max) {
        // The device's list scrolls one pixel further than the rows add up to (measured:
        // the vendor's contents height is the rows' + 1).
        if (max > min && !adjustingRange_) {
            adjustingRange_ = true;
            inner->setRange(min, max + 1);
            adjustingRange_ = false;
            return;
        }
        vbar_->setRange(min, max);
        vbar_->setPageStep(inner->pageStep());
        vbar_->setSingleStep(inner->singleStep());
        layoutChildren();
    });
    connect(inner, &QScrollBar::valueChanged, vbar_, &QScrollBar::setValue);
    connect(vbar_, &QScrollBar::valueChanged, inner, &QScrollBar::setValue);
    layoutChildren();
}

int Qt2ListView::headerHeight() const
{
    return fontMetrics().lineSpacing() + 6;
}

int Qt2ListView::rowHeight() const
{
    // QListViewItem::setup (the pixmaps are 16 pixels, below the font height).
    int h = qMax(fontMetrics().height(), 16) + 2 * itemMargin();
    if (h % 2)
        ++h;
    return h;
}

QString Qt2ListView::cellText(const QListWidgetItem *item, int column)
{
    if (column == 0)
        return item->text();
    return item->data(Qt::UserRole + column).toString();
}

int Qt2ListView::addColumn(const QString &label, int width)
{
    Column c;
    c.label = label;
    c.mode = width >= 0 ? Manual : Maximum;
    // QHeader::addLabel: the label's bounding width + 3 * QH_MARGIN.
    c.width = width >= 0 ? width : fontMetrics().boundingRect(label).width() + 12;
    cols_.append(c);
    columnsChanged();
    return int(cols_.size()) - 1;
}

void Qt2ListView::removeColumn(int column)
{
    if (column < 0 || column >= cols_.size())
        return;
    cols_.remove(column);
    columnsChanged();
}

void Qt2ListView::setColumnText(int column, const QString &label)
{
    if (column >= 0 && column < cols_.size()) {
        cols_[column].label = label;
        header_->update();
    }
}

QString Qt2ListView::columnText(int column) const
{
    return column >= 0 && column < cols_.size() ? cols_[column].label : QString();
}

void Qt2ListView::setColumnWidth(int column, int width)
{
    if (column < 0 || column >= cols_.size() || cols_[column].width == width)
        return;
    cols_[column].width = width;
    columnsChanged();
}

int Qt2ListView::columnWidth(int column) const
{
    return column >= 0 && column < cols_.size() ? cols_[column].width : 0;
}

void Qt2ListView::setColumnWidthMode(int column, WidthMode mode)
{
    if (column >= 0 && column < cols_.size())
        cols_[column].mode = mode;
}

void Qt2ListView::setColumnAlignment(int column, Qt::Alignment align)
{
    if (column >= 0 && column < cols_.size()) {
        cols_[column].align = align;
        viewport()->update();
    }
}

Qt::Alignment Qt2ListView::columnAlignment(int column) const
{
    return column >= 0 && column < cols_.size() ? cols_[column].align : Qt::AlignLeft;
}

void Qt2ListView::setSortIndicator(int column, bool ascending)
{
    header_->sortColumn = column;
    header_->sortAscending = ascending;
    header_->update();
}

void Qt2ListView::setAllColumnsShowFocus(bool on)
{
    allColumnsShowFocus_ = on;
    viewport()->update();
}

void Qt2ListView::itemWidthChanged(const QListWidgetItem *item)
{
    const QFontMetrics fm = fontMetrics();
    for (int c = 0; c < cols_.size(); ++c) {
        if (cols_[c].mode != Maximum)
            continue;
        // QListViewItem::width.
        int w = fm.horizontalAdvance(cellText(item, c)) + itemMargin() * 2;
        if (c == 0 && !item->icon().isNull())
            w += 16 + itemMargin();
        if (w > cols_[c].width)
            setColumnWidth(c, w);
    }
}

void Qt2ListView::rowsInserted(const QModelIndex &parent, int start, int end)
{
    QListWidget::rowsInserted(parent, start, end);
    for (int r = start; r <= end; ++r) {
        if (const QListWidgetItem *it = item(r))
            itemWidthChanged(it);
    }
}

void Qt2ListView::columnsChanged()
{
    header_->update();
    // The rows' size hint follows the columns.
    if (count() > 0)
        doItemsLayout();
    viewport()->update();
}

void Qt2ListView::layoutChildren()
{
    const int fw = frameWidth();
    const int hs = headerHeight();
    const bool showv = vbar_->maximum() > vbar_->minimum();
    const int ext = 16;   // the theme's ScrollBarExtent
    setViewportMargins(fw, fw + hs, fw + (showv ? ext : 0), fw);
    header_->setGeometry(fw, fw, width() - 2 * fw - (showv ? ext : 0), hs);
    if (showv) {
        // QScrollView::updateScrollBars, Windows style: x = w - ext - fw, y = tmarg + fw.
        const int y = fw + hs + fw;
        vbar_->setGeometry(width() - ext - fw, y, ext, height() - fw - y);
    }
    vbar_->setVisible(showv);
}

void Qt2ListView::resizeEvent(QResizeEvent *e)
{
    QListWidget::resizeEvent(e);
    layoutChildren();
}

bool Qt2ListView::event(QEvent *e)
{
    if (e->type() == QEvent::Paint) {
        // The frame and the area inside it that the viewport, header and scroll bar leave.
        QPainter p(this);
        p.fillRect(rect(), kFrameColor);
        const int fw = frameWidth();
        p.fillRect(rect().adjusted(fw, fw, -fw, -fw), themeColors().background);
        return true;
    }
    if (e->type() == QEvent::FontChange)
        layoutChildren();
    if (e->type() == QEvent::Resize) {
        const bool r = QListWidget::event(e);
        listResizeEvent(static_cast<QResizeEvent *>(e));
        layoutChildren();
        return r;
    }
    return QListWidget::event(e);
}

} // namespace Noah
