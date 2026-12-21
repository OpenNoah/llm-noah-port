#ifndef VLEVARBCURVE_H
#define VLEVARBCURVE_H

/* VLEVarbCurve: the variable-curve plot (变量曲线), vendor TU
 * 0x4B6690..0x4B99A0 plus its moc code at 0x5BE660. An NK2Widget that
 * draws a 20-px grid, axes with unit labels and the "X(1:s)"/"Y(1:s)"
 * scale captions into an off-screen pixmap. While recording it appends
 * one segment per curve per tick. The curves come from fun_graph
 * record 0: up to five (x variable, y variable) pairs, each with a
 * colour.
 *
 * Object layout (592 B; NK2Widget ends at +228):
 *   +228 off-screen pixmap      +528 background colour (white)
 *   +248 QPainter               +536 line colour (black)
 *   +512/+516 origin x/y        +544 grid colour (3:1 bg:line mix)
 *   +520/+524 plot width/height +552/+556 x/y scale (1.0)
 *   +560 "no background" flag   +564/+568 last mouse point
 *   +572 drag mode: 0 none, 1 pressed, 2 dragging the origin
 *   +576 running flag           +580 timer id (never started here)
 *   +584 recording flag
 * Notes 16 §55. */

#include "qt2compat.h"
#include <qpixmap.h>
#include <qpainter.h>
#include <qcolor.h>

/* The vendor's moc signatures spell these out (setBgIsNull(BOOL),
 * setOriginX(INT32)), and both mangle as long. qglobal.h already has
 * `typedef int INT32`, so the vendor's long INT32 must have been a
 * macro; it is one here too, defined after the Qt includes. */
typedef long BOOL;
#define INT32 long

class VLEVarbCurve : public QWidget
{
    Q_OBJECT
public:
    VLEVarbCurve(QWidget* parent = 0, const char* name = 0);
    ~VLEVarbCurve();

    void setRunState(bool running);

    /* The plot pixmap by value (VLECurveWnd::procSaveClicked copies it
     * before saving). */
    QPixmap pixmap() const { return m_pixmap; }

public slots:
    void   setBackgroundColor(QColor c);
    QColor backgroundColor() const;
    void   setBgIsNull(BOOL b);
    BOOL   bgIsNull() const;
    void   setLineColor(QColor c);
    QColor lineColor() const;
    void   setXScale(float s);
    float  xScale();
    void   setYScale(float s);
    float  yScale();
    void   setOriginX(INT32 x);
    INT32  originX();
    void   setOriginY(INT32 y);
    INT32  originY();
    void   loadSetting();
    void   updateWindow();
    void   procRecClicked();
    void   procStopClicked();
    void   procClearClicked();

private slots:
    void widgetResized();
    void procTiming();

protected:
    void closeEvent(QCloseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void paintEvent(QPaintEvent*);
    void mousePressEvent(QMouseEvent*);
    void timerEvent(QTimerEvent*);
    void mouseMoveEvent(QMouseEvent*);

private:
    void calGridColor();
    void drawGrid();
    void initUI();
    void loadStartPoints();   /* the vendor's unnamed 0x4B7324; uncalled */
    void drawAxes();
    void drawCurve();
    void composeImage();

    QPixmap  m_pixmap;       /* +228 */
    QPainter2 m_painter;      /* +248 */
    int      m_originX;      /* +512 */
    int      m_originY;      /* +516 */
    int      m_width;        /* +520 */
    int      m_height;       /* +524 */
    QColor   m_bgColor;      /* +528 */
    QColor   m_lineColor;    /* +536 */
    QColor   m_gridColor;    /* +544 */
    float    m_xScale;       /* +552 */
    float    m_yScale;       /* +556 */
    BOOL     m_bgIsNull;     /* +560 */
    int      m_lastX;        /* +564 */
    int      m_lastY;        /* +568 */
    int      m_dragMode;     /* +572 */
    int      m_running;      /* +576 */
    int      m_timerId;      /* +580 */
    int      m_recording;    /* +584 */
};

#endif /* VLEVARBCURVE_H */
