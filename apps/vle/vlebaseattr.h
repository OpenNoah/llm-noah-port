#ifndef VLEBASEATTR_H
#define VLEBASEATTR_H

/* VLEBaseAttr: the 基本属性 page of VLECurveSetup (vendor TU
 * 0x4B37A0..0x4B55F0 plus its moc code at 0x5BD9D0). The x/y scales
 * (VLLineEdits), the background and axis colours (vlColorLabels) and a
 * live VLEVarbCurve preview the user can drag the origin on. The
 * "transparent background" label and checkbox exist but are hidden.
 * saveData writes everything back to fun_graph record 0, including the
 * origin taken from the preview.
 *
 * Object layout (200 B; QWidget ends at +156):
 *   +156..+172 five labels    +184/+188 background/axis colour labels
 *   +176/+180 x/y scale edits +192 the checkbox  +196 the preview
 * Notes 16 §55. */

#include <qwidget.h>

class QLabel;
class QCheckBox;
class VLLineEdit;
class vlColorLabel;
class VLEVarbCurve;

class VLEBaseAttr : public QWidget
{
    Q_OBJECT
public:
    VLEBaseAttr(QWidget* parent);
    ~VLEBaseAttr();

    bool saveData();

private slots:
    void xScaleChanged();
    void yScaleChanged();
    void procChkBgClicked();

private:
    void initUI();

    QLabel*       m_xScaleLabel;   /* +156 横坐标比例(值/格): */
    QLabel*       m_yScaleLabel;   /* +160 纵坐标比例(值/格): */
    QLabel*       m_bgLabel;       /* +164 坐标底色: */
    QLabel*       m_lineLabel;     /* +168 坐标轴颜色: */
    QLabel*       m_bgNullLabel;   /* +172 坐标底色透明: (hidden) */
    VLLineEdit*   m_xScale;        /* +176 */
    VLLineEdit*   m_yScale;        /* +180 */
    vlColorLabel* m_bgColor;       /* +184 */
    vlColorLabel* m_lineColor;     /* +188 */
    QCheckBox*    m_bgNull;        /* +192 (hidden) */
    VLEVarbCurve* m_curve;         /* +196 */
};

#endif /* VLEBASEATTR_H */
