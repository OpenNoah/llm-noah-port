/*
 * NMTagButton -- see nmtagbutton.h. Port of the reverse-engineered libscical class.
 *
 * Qt 2 -> Qt 6: the vendor's mouse handlers paint at once (drawButtonPixmap with its own
 * QPainter outside paintEvent); here they set the tag and repaint. The vendor's debug
 * lines ("mousePressEvent" / "mouseReleaseEvent") go to the noah.nmtagbutton category.
 */
#include "nmtagbutton.h"

#include <QLoggingCategory>
#include <QMouseEvent>
#include <QPainter>

Q_LOGGING_CATEGORY(lcTagButton, "noah.nmtagbutton", QtWarningMsg)

NMTagButton::NMTagButton(const QIcon &icon, const QPixmap &pm, const QPixmap &clk,
                         const QString &text, QWidget *parent, const char *name)
    : QPushButton(icon, text, parent)
{
    init(name);
    pixmap = pm;
    clkPixmap = clk;
}

NMTagButton::NMTagButton(const QIcon &icon, const QString &text, QWidget *parent, const char *name)
    : QPushButton(icon, text, parent)
{
    init(name);
}

NMTagButton::NMTagButton(const QString &text, QWidget *parent, const char *name)
    : QPushButton(text, parent)
{
    init(name);
}

NMTagButton::NMTagButton(QWidget *parent, const char *name)
    : QPushButton(parent)
{
    init(name);
}

void NMTagButton::init(const char *name)
{
    if (name)
        setObjectName(QString::fromLatin1(name));
    setFocusPolicy(Qt::NoFocus);
    // Qt 2 erases a button to its palette Button colour before paintEvent; the clicked
    // picture, drawn at (1,1), leaves that colour in the top row and left column.
    setAutoFillBackground(true);
    tag = 0;
}

NMTagButton::~NMTagButton() = default;

int NMTagButton::getTag() const
{
    return tag;
}

void NMTagButton::setTag(int t)
{
    tag = t;
}

void NMTagButton::setPixmapData(const QPixmap &p)
{
    pixmap = p;
}

void NMTagButton::setPixmapPath(const QString &path)
{
    pixmap.load(path);
}

void NMTagButton::setClkPixmapData(const QPixmap &p)
{
    clkPixmap = p;
}

void NMTagButton::setClkPixmapPath(const QString &path)
{
    clkPixmap.load(path);
}

void NMTagButton::drawButtonPixmap(QPainter &p)
{
    if (pixmap.isNull())
        return;
    if (tag == 0) {
        p.drawPixmap(0, 0, pixmap);
    } else if (tag == 1) {
        // The clicked picture at (1,1); the normal picture stands in when it is empty.
        if (clkPixmap.isNull())
            p.drawPixmap(1, 1, pixmap);
        else
            p.drawPixmap(1, 1, clkPixmap);
    }
}

void NMTagButton::mousePressEvent(QMouseEvent *e)
{
    qCDebug(lcTagButton, "mousePressEvent");
    if (!(e->button() & Qt::LeftButton))
        return;
    tag = 1;
    repaint();
    QPushButton::mousePressEvent(e);
}

void NMTagButton::mouseReleaseEvent(QMouseEvent *e)
{
    qCDebug(lcTagButton, "mouseReleaseEvent");
    if (!(e->button() & Qt::LeftButton))
        return;
    tag = 0;
    repaint();
    QPushButton::mouseReleaseEvent(e);
}

void NMTagButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    drawButtonPixmap(p);
}
