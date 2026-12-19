/*
 * NMShiftLabel -- see nmshiftlabel.h.
 */
#include "nmshiftlabel.h"

#include <QMouseEvent>
#include <QPainter>
#include <QWhatsThis>

NMShiftLabel::NMShiftLabel(QWidget *parent)
    : QWidget(parent)
{
}

NMShiftLabel::~NMShiftLabel() = default;

void NMShiftLabel::setText(const QString &text)
{
    m_text = text;
    m_offset = 0;
    const QFontMetrics fm(font());
    m_textWidth = fm.horizontalAdvance(m_text);
    m_textHeight = fm.height();
    update();
}

void NMShiftLabel::moveText(int dx)
{
    m_offset += dx;
    if (dx < 1) {
        // Scrolled left past the start: wrap to the right edge.
        if (dx < 0 && m_offset + m_textWidth < 0)
            m_offset = width();
    } else if (m_offset - width() > 0) {
        // Scrolled right past the widget: wrap to the start (the text offset is negative).
        m_offset = -m_textWidth;
    }
    update();
}

void NMShiftLabel::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawText(m_offset, m_textHeight, m_text);
}

void NMShiftLabel::mousePressEvent(QMouseEvent *)
{
    // The vendor takes the cursor position, not the event position.
    QWhatsThis::enterWhatsThisMode();
    QWhatsThis::leaveWhatsThisMode();
}
