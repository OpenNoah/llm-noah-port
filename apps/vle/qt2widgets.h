/*
 * Qt 2 widgets that Qt 6 does not have (QVBox, QTable) as thin shims over Qt 6 widgets, with
 * the Qt 2 calls the VLE sources use.
 */
#ifndef VLE_QT2WIDGETS_H
#define VLE_QT2WIDGETS_H

#include "qt2compat.h"
#include <QChildEvent>
#include <QFrame>
#include <QHeaderView>
#include <QTableWidget>
#include <QVBoxLayout>

// QVBox: a frame that stacks its children vertically.
class QVBox : public QFrame
{
public:
    QVBox(QWidget *parent = nullptr, const char * = nullptr, int = 0, bool allowLines = false)
        : QFrame(parent)
    {
        m_layout = new QVBoxLayout(this);
        m_layout->setContentsMargins(0, 0, 0, 0);
        m_layout->setSpacing(0);
        Q_UNUSED(allowLines);
    }
    void setSpacing(int s) { m_layout->setSpacing(s); }
    void setMargin(int m) { m_layout->setContentsMargins(m, m, m, m); }
    void setStretchFactor(QWidget *w, int s) { m_layout->setStretchFactor(w, s); }

protected:
    void childEvent(QChildEvent *e) override
    {
        if (e->added() && e->child()->isWidgetType()) {
            QWidget *w = static_cast<QWidget *>(e->child());
            if (!w->isWindow())
                m_layout->addWidget(w);
        }
        QFrame::childEvent(e);
    }

private:
    QVBoxLayout *m_layout;
};

class QTable;

// QTable's QHeader: the labels of the column titles.
class Qt2Header
{
public:
    explicit Qt2Header(QTable *t) : m_t(t) {}
    void setLabel(int section, const QString &s);
    void hide();
    void show();
    void setResizeEnabled(bool) {}
    void setMovingEnabled(bool) {}
private:
    QTable *m_t;
};

class QTable : public QTableWidget
{
public:
    QTable(int rows, int cols, QWidget *parent = nullptr, const char * = nullptr)
        : QTableWidget(rows, cols, parent), m_hdr(this)
    {
        setHorizontalScrollMode(ScrollPerPixel);
    }
    void setNumRows(int n) { setRowCount(n); }
    void setNumCols(int n) { setColumnCount(n); }
    int numRows() const { return rowCount(); }
    int numCols() const { return columnCount(); }
    void setText(int r, int c, const QString &s)
    {
        QTableWidgetItem *it = item(r, c);
        if (!it) {
            it = new QTableWidgetItem;
            setItem(r, c, it);
        }
        it->setText(s);
    }
    QString text(int r, int c) const
    {
        const QTableWidgetItem *it = item(r, c);
        return it ? it->text() : QString();
    }
    void setLeftMargin(int w) { verticalHeader()->setFixedWidth(w); if (w == 0) verticalHeader()->hide(); }
    Qt2Header *horizontalHeader() { return &m_hdr; }
    QHeaderView *hHeader() { return QTableWidget::horizontalHeader(); }

private:
    Qt2Header m_hdr;
};

inline void Qt2Header::setLabel(int section, const QString &s)
{
    QTableWidgetItem *it = m_t->horizontalHeaderItem(section);
    if (!it) {
        it = new QTableWidgetItem;
        m_t->setHorizontalHeaderItem(section, it);
    }
    it->setText(s);
}
inline void Qt2Header::hide() { m_t->hHeader()->hide(); }
inline void Qt2Header::show() { m_t->hHeader()->show(); }


#include <QShortcut>
#include <QKeySequence>

// QAccel: key accelerators of a widget (the id is the key).
class QAccel : public QObject
{
public:
    explicit QAccel(QWidget *w) : QObject(w), m_w(w) {}
    int insertItem(int key)
    {
        auto *sc = new QShortcut(QKeySequence(key), m_w);
        m_items.insert(key, sc);
        if (key == Qt::Key_Enter)   // the host's Return key stands in for the keypad Enter
            m_items.insert(-key, new QShortcut(QKeySequence(Qt::Key_Return), m_w));
        return key;
    }
    void connectItem(int id, const QObject *receiver, const char *member)
    {
        for (int k : { id, -id })
            if (QShortcut *sc = m_items.value(k))
                connect(sc, SIGNAL(activated()), receiver, member);
    }

private:
    QWidget *m_w;
    QHash<int, QShortcut *> m_items;
};

#include <QAbstractButton>
#include <QButtonGroup>
#include <QSlider>

// Qt 2's QButtonGroup used as a plain object: insert() numbers the buttons from 0, setButton()
// checks one, selected() is the checked one.
class Qt2ButtonGroup : public QButtonGroup
{
public:
    explicit Qt2ButtonGroup(QObject *parent = nullptr) : QButtonGroup(parent) {}
    int insert(QAbstractButton *b) { int id = buttons().size(); addButton(b, id); return id; }
    void setButton(int id) { if (QAbstractButton *b = button(id)) b->setChecked(true); }
    QAbstractButton *selected() const { return checkedButton(); }
};

// Qt 2's QSlider(minValue, maxValue, pageStep, value, orientation, parent).
class Qt2Slider : public QSlider
{
public:
    enum TickSetting { NoMarks = 0, Above = 1, Below = 2, Both = 3 };
    Qt2Slider(int minV, int maxV, int pageStep, int value, Qt::Orientation o, QWidget *parent = nullptr)
        : QSlider(o, parent)
    {
        setRange(minV, maxV);
        setPageStep(pageStep);
        setValue(value);
    }
    void setTickmarks(TickSetting t)
    {
        setTickPosition(t == Below ? TicksBelow : t == Above ? TicksAbove : t == Both ? TicksBothSides : NoTicks);
    }
};

#include <QPlainTextEdit>
#include <QTextBlock>

// QMultiLineEdit over QPlainTextEdit: lines of text with the Qt 2 calls.
class QMultiLineEdit : public QPlainTextEdit
{
public:
    enum WrapMode { NoWrap = 0, WidgetWidth = 1, FixedPixelWidth = 2, FixedColumnWidth = 3 };
    enum WrapPolicy { AtWhiteSpace = 0, Anywhere = 1, AtWordBoundary = 2 };
    explicit QMultiLineEdit(QWidget *parent = nullptr, const char * = nullptr) : QPlainTextEdit(parent) {}
    void setWordWrap(WrapMode m) { setLineWrapMode(m == NoWrap ? NoWrap_ : WidgetWidth_); }
    void setWrapPolicy(WrapPolicy p)
    {
        setWordWrapMode(p == Anywhere ? QTextOption::WrapAnywhere : QTextOption::WordWrap);
    }
    int numLines() const { return blockCount(); }
    QString textLine(int i) const { return document()->findBlockByNumber(i).text(); }
    void insert(const QString &s) { insertPlainText(s); }
    // inserts a line before line 'line' (-1: after the last)
    void insertLine(const QString &s, int line = -1)
    {
        if (line < 0 || line >= blockCount()) {
            QTextCursor c(document());
            c.movePosition(QTextCursor::End);
            if (!document()->isEmpty())
                c.insertBlock();
            c.insertText(s);
        } else {
            QTextCursor c(document()->findBlockByNumber(line));
            c.insertText(s);
            c.insertBlock();
        }
    }

private:
    static const QPlainTextEdit::LineWrapMode NoWrap_ = QPlainTextEdit::NoWrap;
    static const QPlainTextEdit::LineWrapMode WidgetWidth_ = QPlainTextEdit::WidgetWidth;
};

#include <QTreeWidget>
#include <QScrollBar>

class QListView;
class QListViewItem;

// QListViewItem over QTreeWidgetItem.
class QListViewItem : public QTreeWidgetItem
{
public:
    QListViewItem(QListView *parent, QListViewItem *after = nullptr);
    QListViewItem *nextSibling() const
    {
        QTreeWidget *t = treeWidget();
        if (!t) return nullptr;
        const int i = t->indexOfTopLevelItem(const_cast<QListViewItem *>(this));
        return static_cast<QListViewItem *>(t->topLevelItem(i + 1));
    }
    void setText(int col, const QString &s) { QTreeWidgetItem::setText(col, s); }
    QString text(int col) const { return QTreeWidgetItem::text(col); }
};

// The header calls the list makes.
class Qt2ListHeader
{
public:
    explicit Qt2ListHeader(QTreeWidget *t) : m_t(t) {}
    void setMovingEnabled(bool on) { m_t->header()->setSectionsMovable(on); }
    void setResizeEnabled(bool on)
    {
        m_t->header()->setSectionResizeMode(on ? QHeaderView::Interactive : QHeaderView::Fixed);
    }
    void setClickEnabled(bool on) { m_t->header()->setSectionsClickable(on); }
private:
    QTreeWidget *m_t;
};

// QListView over QTreeWidget: top-level rows only, with the Qt 2 calls.
class QListView : public QTreeWidget
{
public:
    explicit QListView(QWidget *parent = nullptr, const char * = nullptr)
        : QTreeWidget(parent), m_hdr(this)
    {
        setRootIsDecorated(false);
        setUniformRowHeights(true);
        setColumnCount(0);
    }
    int addColumn(const QString &label, int width = -1)
    {
        const int c = columnCount();
        setColumnCount(c + 1);
        QTreeWidgetItem *h = headerItem();
        h->setText(c, label);
        if (width >= 0)
            setColumnWidth(c, width);
        return c;
    }
    Qt2ListHeader *header() { return &m_hdr; }
    QListViewItem *firstChild() const { return static_cast<QListViewItem *>(topLevelItem(0)); }
    QListViewItem *currentItem() const { return static_cast<QListViewItem *>(QTreeWidget::currentItem()); }
    void setCurrentItem(QListViewItem *i) { QTreeWidget::setCurrentItem(i); }
    void setSorting(int, bool = true) { setSortingEnabled(false); }
    void setAllColumnsShowFocus(bool) {}
    void setHScrollBarMode(int) { setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); }

private:
    Qt2ListHeader m_hdr;
};

inline QListViewItem::QListViewItem(QListView *parent, QListViewItem *after)
    : QTreeWidgetItem(static_cast<QTreeWidget *>(nullptr))
{
    if (after) {
        const int i = parent->indexOfTopLevelItem(after);
        parent->insertTopLevelItem(i + 1, this);
    } else {
        parent->addTopLevelItem(this);
    }
}

#endif
