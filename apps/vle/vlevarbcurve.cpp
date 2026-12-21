/* VLEVarbCurve. Reconstructed from the vendor VLE (TU
 * 0x4B6690..0x4B99A0); see vlevarbcurve.h and np1501 notes 16 §55.
 * Checked against the disassembly only; nothing in the gate run opens
 * it. */

#include "vlevarbcurve.h"
#include "vlallbl.h"       /* myallbl */
#include "vlfungraph.h"
#include <qtimer.h>
#include <qfontmetrics.h>
#include <qpen.h>
#include <stdlib.h>        /* getenv */
#include <math.h>          /* fabs */
#include "vltr.h"

/* The TU's static initialiser 0x4B7030: the nk2public picture
 * directory at 0x647CB0, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLEVarbCurve::setBgIsNull(BOOL b)
{
    m_bgIsNull = b;
}

BOOL VLEVarbCurve::bgIsNull() const
{
    return m_bgIsNull;
}

float VLEVarbCurve::xScale()
{
    return m_xScale;
}

float VLEVarbCurve::yScale()
{
    return m_yScale;
}

INT32 VLEVarbCurve::originX()
{
    return m_originX;
}

INT32 VLEVarbCurve::originY()
{
    return m_originY;
}

void VLEVarbCurve::setRunState(bool running)
{
    m_running = running;
}

void VLEVarbCurve::procStopClicked()
{
    FG.runState = 2;
    setRunState(false);
    m_recording = 0;
}

void VLEVarbCurve::closeEvent(QCloseEvent* e)
{
    if (m_running)
        procStopClicked();
    QWidget::closeEvent(e);
}

void VLEVarbCurve::procClearClicked()
{
    FG.runState = 3;
    prepar_fun_graph(0);
}

void VLEVarbCurve::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (e)
        m_dragMode = 0;
}

void VLEVarbCurve::calGridColor()
{
    m_gridColor.setRgb((m_bgColor.red() * 3 + m_lineColor.red()) / 4,
                       (m_bgColor.green() * 3 + m_lineColor.green()) / 4,
                       (m_bgColor.blue() * 3 + m_lineColor.blue()) / 4);
}

void VLEVarbCurve::drawGrid()
{
    m_painter.setPen(m_gridColor);
    int i;
    for (i = m_originY - 20; i >= 0; i -= 20)
        m_painter.drawLine(0, i, m_width, i);
    for (i = m_originY + 20; i <= m_height; i += 20)
        m_painter.drawLine(0, i, m_width, i);
    for (i = m_originX - 20; i >= 0; i -= 20)
        m_painter.drawLine(i, 0, i, m_height);
    for (i = m_originX + 20; i <= m_width; i += 20)
        m_painter.drawLine(i, 0, i, m_height);
}

QColor VLEVarbCurve::lineColor() const
{
    return m_lineColor;
}

QColor VLEVarbCurve::backgroundColor() const
{
    return m_bgColor;
}

void VLEVarbCurve::paintEvent(QPaintEvent* e)
{
    if (e)
        { QPainter p(this); p.drawPixmap(0, 0, m_pixmap); }
}

VLEVarbCurve::~VLEVarbCurve()
{
}

void VLEVarbCurve::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    int x = e->x();
    int y = e->y();
    m_dragMode = 1;
    m_lastX = x;
    m_lastY = y;
    if (fabs(x - m_originX) <= 6.0 && fabs(y - m_originY) <= 6.0)
        m_dragMode = 2;
}

void VLEVarbCurve::initUI()
{
    m_recording = 0;
    setWindowTitle(tr("\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf"));   /* 变量曲线 */
    setAttribute(Qt::WA_OpaquePaintEvent);
    calGridColor();
    setRunState(false);
    m_timerId = 0;
    setFocusPolicy(Qt::NoFocus);
    QTimer::singleShot(50, this, SLOT(widgetResized()));
}

/* Reload each curve's previous point from the current variable values.
 * The vendor has it (0x4B7324) but nothing calls it; unlike drawCurve
 * it uses toFloat and has no "t" case. */
void VLEVarbCurve::loadStartPoints()
{
    for (int k = 0; k < 5; k++) {
        if (FG.xName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf")
            && FG.yName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf"))   /* 无变量 */
            continue;
        if (FG.xName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf")) {
            FG.prevX[k] = 0;
        } else {
            int i = myallbl.nametoindex(FG.xName[k]);
            if (i == -1)
                FG.prevX[k] = 0;
            else
                FG.prevX[k] = myallbl.b[i].value.toFloat();
        }
        if (FG.yName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf")) {
            FG.prevY[k] = 0;
        } else {
            int i = myallbl.nametoindex(FG.yName[k]);
            if (i == -1)
                FG.prevY[k] = 0;
            else
                FG.prevY[k] = myallbl.b[i].value.toFloat();
        }
    }
}

void VLEVarbCurve::drawAxes()
{
    m_painter.setPen(m_lineColor);
    m_painter.drawLine(0, m_originY, m_width, m_originY);
    m_painter.drawLine(m_originX, 0, m_originX, m_height);
    QFontMetrics fm(m_painter.font());
    int h = fm.height();
    int w = fm.horizontalAdvance(QString("0"));
    m_painter.drawText(m_originX - w, h + m_originY, QString("0"));
    int i;
    float v;
    for (i = m_originY - 20, v = 1.0f; i >= 0; i -= 20, v += 1.0f)
        m_painter.drawText(m_originX, i + h / 3, QString::number(v));
    for (i = m_originY + 20, v = -1.0f; i <= m_height; i += 20, v -= 1.0f)
        m_painter.drawText(m_originX, i + h / 3, QString::number(v));
    for (i = m_originX + 20, v = 1.0f; i <= m_width; i += 20, v += 1.0f)
        m_painter.drawText(i - w, h + m_originY, QString::number(v));
    for (i = m_originX - 20, v = -1.0f; i >= 0; i -= 20, v -= 1.0f)
        m_painter.drawText(i - w, h + m_originY, QString::number(v));
    m_painter.setPen(Qt::red);
    m_painter.drawText(5, 15, tr("X(%1:%1)").arg(1).arg(m_xScale));
    m_painter.drawText(5, 32, tr("Y(%1:%1)").arg(1).arg(m_yScale));
}

void VLEVarbCurve::drawCurve()
{
    if (!FG.inUse || FG.runState != 1)
        return;
    m_painter.begin(&m_pixmap);
    QPen oldPen = m_painter.pen();
    QPen pen = m_painter.pen();
    pen.setWidth(1);
    for (int k = 0; k < 5; k++) {
        if (FG.xName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf")
            && FG.yName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf"))   /* 无变量 */
            continue;
        if (FG.xName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf"))
            FG.curX[k] = 0;
        else if (FG.xName[k] == "t")
            FG.curX[k] = FG.t;
        else
            FG.curX[k] = myallbl.b[myallbl.nametoindex(FG.xName[k])].value.toDouble();
        if (FG.yName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf"))
            FG.curY[k] = 0;
        else if (FG.yName[k] == "t")
            FG.curY[k] = FG.t;
        else
            FG.curY[k] = myallbl.b[myallbl.nametoindex(FG.yName[k])].value.toDouble();
        if (FG.curX[k] > 1e20 || FG.curY[k] > 1e20) {
            /* The vendor stops here without ending the painter. */
            FG.runState = 2;
            return;
        }
        pen.setColor(QColor(FG.color[k]));
        m_painter.setPen(pen);
        m_painter.moveTo((int)(FG.originX + FG.prevX[k] / FG.xScale * 20.0 + 0.5),
                         (int)(FG.originY + FG.prevY[k] / FG.yScale * -20.0 + 0.5));
        m_painter.lineTo((int)(FG.originX + FG.curX[k] / FG.xScale * 20.0 + 0.5),
                         (int)(FG.originY + FG.curY[k] / FG.yScale * -20.0 + 0.5));
        FG.prevX[k] = FG.curX[k];
        FG.prevY[k] = FG.curY[k];
    }
    m_painter.setPen(oldPen);
    m_painter.end();
}

void VLEVarbCurve::composeImage()
{
    if (m_recording == 1) {
        drawCurve();
    } else {
        int w = width();
        int h = height();
        m_width = w;
        m_height = h;
        qt2Resize(m_pixmap, w, h);
        m_pixmap.fill(m_bgColor);
        m_painter.begin(&m_pixmap);
        QFont f(m_painter.font());
        f.setPointSize(12);
        m_painter.setFont(f);
        drawGrid();
        drawAxes();
        m_painter.end();
    }
    repaint(0, 0, width(), height());
}

void VLEVarbCurve::updateWindow()
{
    composeImage();
}

void VLEVarbCurve::procTiming()
{
    updateWindow();
}

void VLEVarbCurve::timerEvent(QTimerEvent* e)
{
    if (e->timerId() == m_timerId)
        procTiming();
    else
        QObject::timerEvent(e);
}

void VLEVarbCurve::procRecClicked()
{
    updateWindow();
    m_recording = 1;
    FG.runState = 1;
    myallbl.b[0].value = "0";
    myallbl.b[0].s64 = "0";
    FG.t = 0;
    prepar_fun_graph(0);
    setRunState(true);
}

void VLEVarbCurve::setOriginY(INT32 y)
{
    m_originY = y;
    updateWindow();
}

void VLEVarbCurve::setOriginX(INT32 x)
{
    m_originX = x;
    updateWindow();
}

void VLEVarbCurve::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (!e || !m_dragMode || m_recording == 1)
        return;
    if (m_dragMode == 1) {
    } else if (m_dragMode == 2) {
        int x = e->x();
        int y = e->y();
        m_originX += x - m_lastX;
        m_originY += y - m_lastY;
        if (m_originX < 0)
            m_originX = 0;
        else if (m_originX > width())
            m_originX = width() - 1;
        if (m_originY < 0)
            m_originY = 0;
        else if (m_originY > height())
            m_originY = height() - 1;
        FG.originX = m_originX;
        FG.originY = m_originY;
        m_lastX = x;
        m_lastY = y;
        updateWindow();
    }
}

void VLEVarbCurve::setYScale(float s)
{
    m_yScale = s;
    updateWindow();
}

void VLEVarbCurve::setXScale(float s)
{
    m_xScale = s;
    updateWindow();
}

void VLEVarbCurve::setLineColor(QColor c)
{
    m_lineColor = c;
    calGridColor();
    updateWindow();
}

void VLEVarbCurve::setBackgroundColor(QColor c)
{
    m_bgColor = c;
    calGridColor();
    updateWindow();
}

void VLEVarbCurve::loadSetting()
{
    setXScale(FG.xScale);
    setYScale(FG.yScale);
    setBackgroundColor(QColor(FG.bgRgb));
    setLineColor(QColor(FG.lineRgb));
    setBgIsNull(FG.bgIsNull);
    setOriginX((int)FG.originX);
    setOriginY((int)FG.originY);
}

VLEVarbCurve::VLEVarbCurve(QWidget* parent, const char* name)
    : QWidget(parent),
      m_originX(0), m_originY(0), m_width(0), m_height(0),
      m_bgColor(Qt::white), m_lineColor(Qt::black),
      m_xScale(1.0f), m_yScale(1.0f), m_bgIsNull(0), m_dragMode(0)
{
    initUI();
    loadSetting();
}

void VLEVarbCurve::widgetResized()
{
    int w = width();
    int h = height();
    m_width = w;
    m_height = h;
    if (!FG.inUse) {
        FG.originX = w / 2;
        FG.originY = h / 2;
    }
    m_originX = (int)FG.originX;
    m_originY = (int)FG.originY;
    updateWindow();
}

