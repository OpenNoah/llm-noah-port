#ifndef VLEXIANGLABEL_H
#define VLEXIANGLABEL_H

/* vleXiangLabel: the 变阻箱 (decade resistance box) face (vendor TU
 * 0x46CAC0..0x46E378 plus its moc code at 0x5B5C50). It is a QLabel
 * showing obj/Formbzx.bmp with six dials in a 3x2 grid
 * (×0.01, ×0.1, ×1 / ×10, ×100, ×1000). Each dial is drawn as a red
 * needle from the hub to one of ten tip positions. Clicking within 20 px
 * of a dial's hub advances that digit (9 wraps to 0), redraws, and emits
 * sentZuZhi(getZuZhi()). The initial value is fact_two_obj[just_obj_no]
 * +232 (double).
 *
 * Object layout (416 B; QLabel ends at +228):
 *   +228 m_pix       +244 m_digit[6]   +268 m_radius
 *   +272 m_center[6] (each dial's cell origin)
 *   +320 m_hub       +328 m_tip[10]    +408 m_value
 * Notes 16 §64. */

#include <qlabel.h>
#include <qpixmap.h>
#include <qpoint.h>

class vleXiangLabel : public QLabel
{
    Q_OBJECT
public:
    vleXiangLabel(QWidget* parent = 0, char* name = 0);
    ~vleXiangLabel();

    double getZuZhi();            /* the resistance the dials show */
    void   vlDrawBianZuXiang();   /* repaint the needles */

signals:
    void sentZuZhi(double);

protected:
    void mouseReleaseEvent(QMouseEvent* e);

private:
    QPixmap m_pix;          /* +228 */
    int     m_digit[6];     /* +244: [0] ×0.01 … [5] ×1000 */
    int     m_radius;       /* +268: hit radius around a hub */
    QPoint  m_center[6];    /* +272 */
    QPoint  m_hub;          /* +320: hub offset within a cell */
    QPoint  m_tip[10];      /* +328: needle tip per digit value */
    double  m_value;        /* +408: the initial value (stored only) */
};

#endif /* VLEXIANGLABEL_H */
