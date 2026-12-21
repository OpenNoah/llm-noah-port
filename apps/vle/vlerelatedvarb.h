#ifndef VLERELATEDVARB_H
#define VLERELATEDVARB_H

/* VLERelatedVarb: the 关联变量 page of VLECurveSetup (vendor TU
 * 0x4B1C10..0x4B37A0 plus its moc code at 0x5BD450). For each of the
 * five curves in fun_graph record 0 it has a "曲线N:" label, a colour
 * label and X/Y variable combo boxes (无变量 plus every myallbl name).
 * Only rows 0..2 are placed; rows 3 and 4 are created but hidden.
 *
 * Object layout (280 B; QWidget ends at +156), five-entry arrays:
 *   +156 the 曲线N: labels    +216 the colour labels
 *   +176 the " X:" labels     +236 the X combo boxes
 *   +196 the " Y:" labels     +256 the Y combo boxes
 *   +276 a pointer that initUI clears and the destructor deletes
 * Notes 16 §55. */

#include <qwidget.h>

class QLabel;
class QComboBox;
class vlColorLabel;

class VLERelatedVarb : public QWidget
{
    Q_OBJECT
public:
    VLERelatedVarb(QWidget* parent);
    ~VLERelatedVarb();

    bool saveData();

private:
    void initUI();

    QLabel*       m_curveLabel[5];   /* +156 */
    QLabel*       m_xLabel[5];       /* +176 */
    QLabel*       m_yLabel[5];       /* +196 */
    vlColorLabel* m_color[5];        /* +216 */
    QComboBox*    m_xCombo[5];       /* +236 */
    QComboBox*    m_yCombo[5];       /* +256 */
    QWidget*      m_unused;          /* +276 */
};

#endif /* VLERELATEDVARB_H */
