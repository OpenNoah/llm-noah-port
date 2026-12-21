/*
 * VLEToolBox -- the lab's parts box: a 29x209 strip on the canvas. The top button hides it,
 * its title mark drags it, the eight others open a menu of parts (each choice sets the
 * canvas's creation key).
 */
#ifndef VLETOOLBOX_H
#define VLETOOLBOX_H

#include "qt2compat.h"
#include "vlecanvasview.h"   /* E_CREATE_KEY */

class VLEToolBox : public QWidget
{
    Q_OBJECT
public:
    explicit VLEToolBox(QWidget *parent = nullptr);
    ~VLEToolBox() override;

    static const E_CREATE_KEY OBJECT_CREATE_VALUES[8][9];
    static const char *POP_MENU_TEXTS[8][9];

signals:
    void showOrHide();
    void setKey(E_CREATE_KEY);

protected:
    void hideEvent(QHideEvent *) override;
    void showEvent(QShowEvent *) override;
    void paintEvent(QPaintEvent *) override;
    void mouseMoveEvent(QMouseEvent *) override;
    void mouseReleaseEvent(QMouseEvent *) override;
    void mousePressEvent(QMouseEvent *) override;

private:
    int procPopButtonClicked(long);
    void procButtonClicked(int);

    QPixmap m_pix, m_pixClk;
    QRect m_rect;
    QPoint m_press;
    int m_state = 0;   // 0 idle, 1 button down, 2 button up (draw normal), 3 dragging
    int m_index = -1;
    QPopupMenu *m_menu[8];
};

#endif
