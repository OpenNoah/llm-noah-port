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

#endif
