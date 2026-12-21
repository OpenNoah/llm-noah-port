/*
 * Qt 2 API shims for the VLE sources, which are carried over from the reverse-engineered
 * vendor code. Only what the sources use: the GBK text codec, QCString, and a few QString
 * members that Qt 6 dropped.
 */
#ifndef VLE_QT2COMPAT_H
#define VLE_QT2COMPAT_H

#include <QByteArray>
#include <QString>
#include <QStringList>
#include "noahgbk.h"

#include <QApplication>
#include <QBrush>
#include <QColor>
#include <QCursor>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QFontMetrics>
#include <QImage>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPixmap>
#include <QPoint>
#include <QPolygon>
#include <QRect>
#include <QSize>
#include <QTimer>
#include <QWidget>
#include <QList>
#include <QMenu>
#include <QIcon>
#include <QAction>

#define QValueList QList
#include <QRgb>
typedef QPolygon QPointArray;

#ifndef TRUE
#define TRUE true
#define FALSE false
#endif

// Qt 2 setBackgroundColor()/backgroundColor() of a widget.
inline void qt2SetBg(QWidget *w, const QColor &c)
{
    QPalette p = w->palette();
    p.setColor(QPalette::Window, c);
    w->setPalette(p);
    w->setAutoFillBackground(true);
}
inline QColor qt2Bg(const QWidget *w) { return w->palette().color(QPalette::Window); }

class QCString : public QByteArray {
public:
    QCString() {}
    QCString(const QByteArray &b) : QByteArray(b) {}
    QCString(const char *s) : QByteArray(s) {}
    char *data() { return QByteArray::data(); }
    const char *data() const { return QByteArray::constData(); }
    operator const char *() const { return QByteArray::constData(); }
    uint length() const { return uint(QByteArray::size()); }
};

class QTextCodec {
public:
    static QTextCodec *codecForName(const char *, int = 0) { static QTextCodec c; return &c; }
    QString toUnicode(const char *s) const { return Noah::fromGbk(s); }
    QString toUnicode(const QByteArray &b) const { return Noah::fromGbk(b.constData(), int(b.size())); }
    QCString fromUnicode(const QString &s) const { return QCString(Noah::toGbk(s)); }
};

/* a string literal in the device's GBK encoding (the vendor's QObject::tr) */
inline QString GB(const char *s) { return Noah::fromGbk(s); }

#include "noahfonts.h"

/* A Qt 2 point is a device pixel (the 72 dpi renderer): the device font of that size. */
inline void qt2SetPointSize(QFont &f, int pt)
{
    f = Noah::deviceFont(f.family(), pt, f.bold() ? 75 : 50, f.italic());
}

/*
 * QPainter with the Qt 2 geometry: drawRect/drawEllipse/drawRoundRect/drawPie/drawArc(x, y, w, h)
 * cover w x h pixels (Qt 4 and later cover w + 1 x h + 1 for a one pixel pen, which would
 * shift every edge of the lab's pictures by a pixel).
 */
class QPainter2 : public QPainter {
public:
    QPainter2() {}
    explicit QPainter2(QPaintDevice *d) : QPainter(d) {}
    bool begin(QPaintDevice *d) { return QPainter::begin(d); }
    void drawRect(int x, int y, int w, int h) { QPainter::drawRect(x, y, w > 0 ? w - 1 : w, h > 0 ? h - 1 : h); }
    void drawRect(const QRect &r) { drawRect(r.x(), r.y(), r.width(), r.height()); }
    void drawEllipse(int x, int y, int w, int h) { QPainter::drawEllipse(x, y, w > 0 ? w - 1 : w, h > 0 ? h - 1 : h); }
    void drawPie(int x, int y, int w, int h, int a, int alen) { QPainter::drawPie(x, y, w > 0 ? w - 1 : w, h > 0 ? h - 1 : h, a, alen); }
    void drawArc(int x, int y, int w, int h, int a, int alen) { QPainter::drawArc(x, y, w > 0 ? w - 1 : w, h > 0 ? h - 1 : h, a, alen); }
    // Qt 2's current position
    void moveTo(int x, int y) { pos_ = QPoint(x, y); }
    void moveTo(const QPoint &p) { pos_ = p; }
    void lineTo(int x, int y) { QPainter::drawLine(pos_, QPoint(x, y)); pos_ = QPoint(x, y); }
    void lineTo(const QPoint &p) { lineTo(p.x(), p.y()); }
    // Qt 2 drawQuadBezier: one cubic Bezier through four control points (a, index, npoints).
    void drawQuadBezier(const QPolygon &a, int index = 0)
    {
        if (a.size() < index + 4) return;
        QPainterPath path(a[index]);
        path.cubicTo(a[index + 1], a[index + 2], a[index + 3]);
        QPainter::drawPath(path);
    }
private:
    QPoint pos_;
};

/* Qt 2 QPopupMenu: items are identified by an integer id; exec() returns the chosen id. */
class QPopupMenu : public QMenu {
public:
    explicit QPopupMenu(QWidget *parent = nullptr, const char * = nullptr) : QMenu(parent) {}
    int insertItem(const QString &text, int id, int index = -1)
    {
        QAction *a = addAction(text);
        a->setData(id);
        ids_.append(a);
        (void)index;
        return id;
    }
    int insertItem(const QIcon &icon, const QString &text, int id, int index = -1)
    {
        QAction *a = addAction(icon, text);
        a->setData(id);
        ids_.append(a);
        (void)index;
        return id;
    }
    void setItemChecked(int id, bool on)
    {
        // Qt 2 reserves the check column for every item once one item is checkable.
        for (QAction *a : ids_) a->setCheckable(true);
        for (QAction *a : ids_) if (a->data().toInt() == id) a->setChecked(on);
    }
    void setItemEnabled(int id, bool on)
    {
        for (QAction *a : ids_) if (a->data().toInt() == id) a->setEnabled(on);
    }
    void clearItems() { QMenu::clear(); ids_.clear(); }
    // -1 when dismissed (Qt 2 returned -1). The device's popup frame sits 2 pixels right and
    // 1 pixel below Qt 6's for the same position.
    int exec(const QPoint &pos, int = 0)
    {
        bool any = false;
        for (QAction *c : ids_) any = any || c->isCheckable();
        if (any)
            for (QAction *c : ids_) c->setCheckable(true);   // the check column is shared
        QAction *a = QMenu::exec(pos + QPoint(2, 1));
        return a ? a->data().toInt() : -1;
    }
private:
    QList<QAction *> ids_;
};

inline void qt2Resize(QPixmap &pm, int w, int h)
{
    pm = (w > 0 && h > 0) ? QPixmap(w, h) : QPixmap();
    if (!pm.isNull())
        pm.fill(Qt::white);
}
inline void qt2Resize(QPixmap &pm, const QSize &s) { qt2Resize(pm, s.width(), s.height()); }

/* Qt 2 QString members */
inline const char *latin1(const QString &s) { return s.toLatin1().constData(); }

#endif
