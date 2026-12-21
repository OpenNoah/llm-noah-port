#include "nk2skinbutton.h"

#include <QPainter>

NK2SkinButton::NK2SkinButton(QWidget *parent, const QPixmap &pm0, const QPixmap &pm1, const QPixmap &pm2,
                             const QString &caption, bool fixedSize, const char *name)
    : QPushButton(parent), m_pmNormal(pm0), m_pmPressed(pm1), m_pmState2(pm2), m_caption(caption),
      m_fixedSize(fixedSize)
{
    if (name)
        setObjectName(QString::fromLatin1(name));
    setFocusPolicy(Qt::NoFocus);
    setAttribute(Qt::WA_NoSystemBackground);
}

QPixmap *NK2SkinButton::pixmap(E_STATE state) const
{
    if (state == ES_State2)
        return const_cast<QPixmap *>(&m_pmState2);
    if (state == ES_State1)
        return const_cast<QPixmap *>(&m_pmPressed);
    return const_cast<QPixmap *>(&m_pmNormal);
}

QPixmap *NK2SkinButton::pixmap() const
{
    if (!isEnabled())
        return const_cast<QPixmap *>(&m_pmState2);
    if (isDown())
        return const_cast<QPixmap *>(&m_pmPressed);
    return const_cast<QPixmap *>(&m_pmNormal);
}

void NK2SkinButton::click(QPoint)
{
    emit clicked();
}

void NK2SkinButton::hide()
{
    m_forceHidden = true;
    QWidget::hide();
    if (m_captionButton)
        emit repaintTitleBar();
}

void NK2SkinButton::show()
{
    m_forceHidden = false;
    QWidget::show();
    if (m_captionButton)
        emit repaintTitleBar();
}

void NK2SkinButton::changeEvent(QEvent *e)
{
    QPushButton::changeEvent(e);
    if (e->type() == QEvent::EnabledChange && m_captionButton)
        emit repaintTitleBar();
}

// The vendor drawButton: the button takes the picture's size (plus the margin) unless it
// has a fixed size, the picture or, without one, the caption is drawn centred.
void NK2SkinButton::paintEvent(QPaintEvent *)
{
    QPixmap *pm = pixmap();
    QSize sz = size();
    if (!m_fixedSize) {
        if (pm && !pm->isNull())
            sz = QSize(pm->width() + 2 * m_margin, pm->height() + 2 * m_margin);
        else
            sz = QSize(fontMetrics().horizontalAdvance(m_caption) + 2 * m_margin, fontMetrics().height() + 2 * m_margin);
    }
    if (size() != sz) {
        setFixedSize(sz);
        return;
    }
    QPainter p(this);
    if (pm && !pm->isNull()) {
        p.drawPixmap(m_margin, m_margin, pm->scaled(sz.width() - 2 * m_margin, sz.height() - 2 * m_margin));
        return;
    }
    if (m_caption.isEmpty())
        return;
    if (!isEnabled())
        p.setPen(Qt::gray);
    p.drawText(QRect(0, isDown() ? 2 : 0, width(), height()), Qt::AlignCenter, m_caption);
}
