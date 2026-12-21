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

#endif
