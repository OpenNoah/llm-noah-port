/* vleBulbChoice. Reconstructed from the vendor VLE (TU
 * 0x4865B0..0x488ED0); see vlebulbchoice.h and np1501 notes 16 §65.
 * Checked against the disassembly only. */

#include "vlebulbchoice.h"
QPixmap vleLoadPixmap(const QString&);   /* vlfree.cpp */
#include <qpainter.h>
#include <qtimer.h>
#include <stdlib.h>        /* getenv */
#include "vltr.h"

extern QString PICS_PATH;  /* vlfile.cpp */

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes. */
extern int fact_two_obj[15600];
extern int just_obj_no;
#define FTO_D(i, o) (*(double*)((char*)fact_two_obj + (i) * 312 + (o)))

/* The TU's static initialisers: the nk2public picture directory
 * (unused here) and the six picture names. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QString s_bulbName[6] = { "01", "02", "03", "04", "05", "06" };

/* The bulbs (vendor .rodata 0x5CE5C8): rated voltage, rated power, then
 * the values stored at +264, the nominal resistance (unused) and the
 * value stored at +248. */
static const double s_bulb[6][5] = {
    {   2.5,   0.75, 3.0,    8.3, 0.36 },
    {   3.8,   1.14, 7.0,   12.7, 0.36 },
    {   6.3,   0.95, 4.0,   42.0, 0.18 },
    { 220.0,  40.0,  3.0, 1210.0, 0.22 },
    { 220.0,  60.0,  6.0,  806.7, 0.33 },
    { 220.0, 100.0,  8.0,  484.0, 0.55 },
};

void vleBulbChoice::choiceBulb(int n)
{
    int k = n * 5;
    const double* b = &s_bulb[0][0];
    FTO_D(just_obj_no, 248) = b[k + 4];
    FTO_D(just_obj_no, 256) = b[k + 1];
    FTO_D(just_obj_no, 264) = b[k + 2];
    m_sel = n;
    double r = b[k] * b[k] / b[k + 1];
    FTO_D(just_obj_no, 272) = r;
    FTO_D(just_obj_no, 232) = r;
    accept();
}

int vleBulbChoice::getPressNo(const QPoint& p)
{
    QRect r;
    for (int i = 0; i < 6; i++) {
        int x, row;
        if (i < 3) {
            x = 9;
            row = i;
        } else {
            x = 169;
            row = i - 3;
        }
        r.setRect(x, row * 56 + 23, m_pix[0].width(), m_pix[0].height());
        if (r.contains(p))
            return i;
    }
    return -1;
}

void vleBulbChoice::mouseReleaseEvent(QMouseEvent* e)
{
    NK2Dialog::mouseReleaseEvent(e);
    int n = getPressNo(e->pos());
    if (n < 0 || n != m_press)
        return;
    choiceBulb(n);
}

vleBulbChoice::~vleBulbChoice()
{
}

void vleBulbChoice::drawPic()
{
    QPixmap pm(size());
    pm.fill(palette().window().color());
    QPainter p(&pm);
    QFont f(font());   // the application font (the device's "noah")
    f.setPointSize(12);
    p.setFont(f);
    p.drawText(9, 16, tr("\xca\xb5\xd1\xe9\xca\xd2\xb3\xa3\xd3\xc3\xb5\xc6\xc5\xdd"));   /* 实验室常用灯泡 */
    p.drawText(169, 16, tr("\xd5\xd5\xc3\xf7\xb3\xa3\xd3\xc3\xb5\xc6\xc5\xdd"));       /* 照明常用灯泡 */
    for (int i = 0; i < 6; i++) {
        int x, row;
        if (i < 3) {
            x = 9;
            row = i;
        } else {
            x = 169;
            row = i - 3;
        }
        int y = row * 56 + 23;
        if (m_sel == i)
            p.drawPixmap(x, y, m_pixSel[i]);
        else
            p.drawPixmap(x, y, m_pix[i]);
    }
    p.end();
    setBackgroundPixmap(pm);
}

void vleBulbChoice::mousePressEvent(QMouseEvent* e)
{
    /* The vendor's trace macro, expanded with its own file name. */
    qDebug("[%s:%d]%s", "edit/vleBulbChoice.cpp", 132, "mousePressEvent");
    NK2Dialog::mousePressEvent(e);
    m_press = getPressNo(e->pos());
    if (m_press < 0)
        return;
    m_sel = m_press;
    drawPic();
}

void vleBulbChoice::keyPressEvent(QKeyEvent* e)
{
    NK2Dialog::keyPressEvent(e);
    switch (e->key()) {
    case Qt::Key_Escape:
        reject();
        break;
    case Qt::Key_Enter:
        choiceBulb(m_sel);
        break;
    case Qt::Key_Left:
    case Qt::Key_Right:
        if (m_sel < 3)
            m_sel += 3;
        else
            m_sel -= 3;
        drawPic();
        break;
    case Qt::Key_Up:
        if (m_sel > 0)
            m_sel--;
        else
            m_sel = 5;
        drawPic();
        break;
    case Qt::Key_Down:
        if (m_sel < 5)
            m_sel++;
        else
            m_sel = 0;
        drawPic();
        break;
    }
}

/* flags = 1 (0 in the other dialogs): taskbarIsVisible() is false. */
vleBulbChoice::vleBulbChoice(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true)
{
    setCaption(tr("\xd1\xa1\xd4\xf1\xb3\xa3\xd3\xc3\xb5\xc4\xb5\xc6\xc5\xdd"));   /* 选择常用的灯泡 */
    setClientSize(320, 214);
    QString png(".png");
    for (int i = 0; i < 6; i++) {
        m_pix[i] = vleLoadPixmap(PICS_PATH + s_bulbName[i] + png);
        m_pixSel[i] = vleLoadPixmap(PICS_PATH + s_bulbName[i] + "_clk" + png);
    }
    m_press = -1;
    m_sel = 0;
    drawPic();
    QTimer::singleShot(50, this, SLOT(setFocus()));
}

