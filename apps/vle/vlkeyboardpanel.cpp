/* VLKeyboardPanel. Reconstructed from the vendor VLE (TU
 * 0x4BFE30..0x4C1128); see vlkeyboardpanel.h and np1501 notes 16 §55.
 * Checked against the disassembly only; nothing in the gate run opens
 * it. */

#include "vlkeyboardpanel.h"
#include <qapplication.h>
#include <qpainter.h>

extern QPixmap nk2LoadPixmap(const QString&);

/* The key areas, built by the TU's static initialiser 0x4C0128 into
 * .bss 0x647CD0: 1..9, 0 and Return on the top row; E + - . Delete
 * Backspace Enter on the bottom row. */
static QRect s_keyRects[18] = {
    QRect(5, 4, 29, 20),   QRect(34, 4, 29, 20),  QRect(63, 4, 29, 20),
    QRect(92, 4, 29, 20),  QRect(120, 4, 29, 20), QRect(148, 4, 29, 20),
    QRect(176, 4, 29, 20), QRect(204, 4, 29, 20), QRect(232, 4, 29, 20),
    QRect(260, 4, 29, 20), QRect(289, 4, 25, 20),
    QRect(5, 24, 40, 20),  QRect(45, 24, 40, 20), QRect(85, 24, 40, 20),
    QRect(125, 24, 40, 20), QRect(165, 24, 40, 20), QRect(205, 24, 40, 20),
    QRect(244, 24, 70, 20),
};

/* The last posted event (.bss 0x647DF0); written, never read. */
static QKeyEvent* s_keyEvent;

/* .rodata 0x5CF3A0, parallel to s_keyRects. */
static const int s_keys[18] = {
    Qt::Key_1, Qt::Key_2, Qt::Key_3, Qt::Key_4, Qt::Key_5,
    Qt::Key_6, Qt::Key_7, Qt::Key_8, Qt::Key_9, Qt::Key_0,
    Qt::Key_Return,
    Qt::Key_E, Qt::Key_Plus, Qt::Key_Minus, Qt::Key_Period,
    Qt::Key_Delete, Qt::Key_Backspace, Qt::Key_Enter,
};

void VLKeyboardPanel::hideEvent(QHideEvent* e)
{
    /* The vendor never emits signalHide. */
    QWidget::hideEvent(e);
}

void VLKeyboardPanel::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    emit signalShow();
}

VLKeyboardPanel::~VLKeyboardPanel()
{
}

void VLKeyboardPanel::paintEvent(QPaintEvent* e)
{
    QWidget::paintEvent(e);
    if (!e || !m_state)
        return;
    QRect r = e->rect();
    QPainter p(this);
    QPixmap* pm;
    if (m_state == 1) {
        pm = &m_pressed;
    } else {
        m_state = 0;
        pm = &m_normal;
    }
    p.drawPixmap(m_keyRect.x(), m_keyRect.y(), *pm,
                 m_keyRect.x(), m_keyRect.y(), m_keyRect.width(), m_keyRect.height());
}

void VLKeyboardPanel::postKeyEvent(QEvent::Type type)
{
    QWidget* w = qApp->focusWidget();
    if (!w)
        return;
    int ascii = m_key;
    QString text = QChar(m_key);
    if (m_key == Qt::Key_Delete) {
        text = "";
        ascii = 127;
    } else if (m_key == Qt::Key_Backspace) {
        text = "";
        ascii = 8;
    } else if (m_key == Qt::Key_Enter) {
        text = "";
        ascii = 13;
    } else if (m_key == Qt::Key_E) {
        ascii += 32;
        text = QString(QChar(ascii));
    }
    s_keyEvent = new QKeyEvent(type, m_key, Qt::NoModifier, text);
    QApplication::postEvent(w, s_keyEvent);
}

void VLKeyboardPanel::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (!e || m_state != 1)
        return;
    m_state = 2;
    update(m_keyRect);
    if (m_key == Qt::Key_Return)
        hide();
    else
        postKeyEvent(QEvent::KeyRelease);
}

void VLKeyboardPanel::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    QPoint pt = e->pos();
    for (int i = 0; i < 18; i++) {
        if (s_keyRects[i].contains(pt)) {
            m_state = 1;
            m_keyRect = s_keyRects[i];
            update(m_keyRect);
            m_key = s_keys[i];
            if (m_key != Qt::Key_Return)
                postKeyEvent(QEvent::KeyPress);
            return;
        }
    }
}

void VLKeyboardPanel::initUI()
{
    setFocusPolicy(Qt::NoFocus);
    setFixedSize(316, 44);
    m_normal = nk2LoadPixmap(QString("im"));
    m_pressed = nk2LoadPixmap(QString("im_clk"));
    {
        QPalette pal = palette();
        pal.setBrush(backgroundRole(), QBrush(m_normal));
        setPalette(pal);
        setAutoFillBackground(true);
    }
}

VLKeyboardPanel::VLKeyboardPanel(QWidget* parent, const char* name)
    : QWidget(parent, Qt::Tool | Qt::FramelessWindowHint), m_state(0)
{
    initUI();
}

