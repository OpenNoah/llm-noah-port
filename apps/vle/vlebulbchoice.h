#ifndef VLEBULBCHOICE_H
#define VLEBULBCHOICE_H

/* vleBulbChoice: the 选择常用的灯泡 (choose a common bulb) dialog
 * (vendor source edit/vleBulbChoice.cpp, TU 0x4865B0..0x488ED0 plus its
 * moc code at 0x5B7DF0). It shows six bulb pictures in two columns
 * (实验室常用灯泡 lab bulbs / 照明常用灯泡 lighting bulbs). Picking one
 * (click, or arrows + Enter) copies that bulb's ratings into
 * fact_two_obj[just_obj_no] and accepts; Escape rejects.
 *
 * Object layout (436 B; NK2Dialog ends at +236):
 *   +236 m_press (the item pressed, -1 none)   +240 m_sel
 *   +244 m_pix[6]   +340 m_pixSel[6] (the *_clk highlighted pictures)
 * Notes 16 §65. */

#include "nk2dialog.h"
#include <qpixmap.h>

class vleBulbChoice : public NK2Dialog
{
    Q_OBJECT
public:
    vleBulbChoice(QWidget* parent = 0, const char* name = 0);
    ~vleBulbChoice();

    int  getPressNo(const QPoint& p);     /* item under p, or -1 */
    void drawPic();                       /* rebuild the background */

public slots:
    void choiceBulb(int n);               /* apply bulb n and accept */

protected:
    void mouseReleaseEvent(QMouseEvent* e);
    void mousePressEvent(QMouseEvent* e);
    void keyPressEvent(QKeyEvent* e);

private:
    int     m_press;        /* +236 */
    int     m_sel;          /* +240 */
    QPixmap m_pix[6];       /* +244 */
    QPixmap m_pixSel[6];    /* +340 */
};

#endif /* VLEBULBCHOICE_H */
