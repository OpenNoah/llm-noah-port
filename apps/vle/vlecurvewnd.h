#ifndef VLECURVEWND_H
#define VLECURVEWND_H

/* VLECurveWnd: the floating 变量曲线 window (vendor TU
 * 0x4B99A0..0x4BC978 plus its moc code at 0x5BF200). A 160x146 widget
 * with a 26-px title label holding the 记录/停止/保存/关闭 skin buttons
 * and a VLEVarbCurve below it. Dragging the title moves the window;
 * releasing it above the screen top snaps it back to y = 0. 保存
 * writes the curve's pixmap as a PNG.
 *
 * Object layout (192 B; QWidget ends at +156):
 *   +156 记录  +160 停止  +164 保存  +168 关闭 (NK2SkinButtons)
 *   +172 the title label   +176 the VLEVarbCurve
 *   +180/+184 the press position in the title
 *   +188 recording (set by 记录, cleared by 停止; never read)
 * The slots are public (moc access 2). Notes 16 §56. */

#include <qwidget.h>

class NK2SkinButton;
class QLabel;
class VLEVarbCurve;

class VLECurveWnd : public QWidget
{
    Q_OBJECT
public:
    VLECurveWnd(QWidget* parent = 0, const char* name = 0);
    ~VLECurveWnd();

public slots:   /* declaration order = the vendor's moc slot table order */
    void procSaveClicked();
    void procRecClicked();
    void procStopClicked();

protected:
    void resizeEvent(QResizeEvent*);
    bool eventFilter(QObject*, QEvent*);

private:
    friend class VLEMainWindow;   /* m_curve, m_recording */
    void initUI();
    void initTitleWidgets();

    NK2SkinButton* m_recButton;    /* +156 */
    NK2SkinButton* m_stopButton;   /* +160 */
    NK2SkinButton* m_saveButton;   /* +164 */
    NK2SkinButton* m_closeButton;  /* +168 */
    QLabel*        m_title;        /* +172 */
    VLEVarbCurve*  m_curve;        /* +176 */
    QPoint         m_pressPos;     /* +180 the title-bar press point (a
                                    * QPoint: eventFilter copies pos()
                                    * whole, y loaded first) */
    bool           m_recording;    /* +188 */
};

#endif /* VLECURVEWND_H */
