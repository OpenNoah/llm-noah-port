#ifndef VLKEYBOARDPANEL_H
#define VLKEYBOARDPANEL_H

/* VLKeyboardPanel: the on-screen numeric keypad that VLLineEdit shows
 * (vendor TU 0x4BFE30..0x4C1128 plus its moc code at 0x5BFB70). A
 * 316x44 tool window with the "im" background; pressing one of its 18
 * keys draws that key from "im_clk" and posts a QKeyEvent to the focus
 * widget. Return hides the panel instead.
 *
 * Object layout (212 B; QWidget ends at +156):
 *   +156 normal pixmap (im)     +188 the pressed key's QRect
 *   +172 pressed pixmap (im_clk) +204 the pressed key code
 *                                +208 state: 0 idle, 1 down, 2 released
 * Notes 16 §55. */

#include <qwidget.h>
#include <qpixmap.h>
#include <qevent.h>

class VLKeyboardPanel : public QWidget
{
    Q_OBJECT
public:
    VLKeyboardPanel(QWidget* parent = 0, const char* name = 0);
    ~VLKeyboardPanel();

signals:
    void signalShow();
    void signalHide();

protected:
    void hideEvent(QHideEvent*);
    void showEvent(QShowEvent*);
    void paintEvent(QPaintEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mousePressEvent(QMouseEvent*);

private:
    void initUI();
    void postKeyEvent(QEvent::Type type);

    QPixmap m_normal;    /* +156 */
    QPixmap m_pressed;   /* +172 */
    QRect   m_keyRect;   /* +188 */
    int     m_key;       /* +204 */
    int     m_state;     /* +208 */
};

#endif /* VLKEYBOARDPANEL_H */
