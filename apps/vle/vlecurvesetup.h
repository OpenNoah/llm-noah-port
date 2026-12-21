#ifndef VLECURVESETUP_H
#define VLECURVESETUP_H

/* VLECurveSetup: the 变量曲线设置 dialog (vendor TU 0x4B55F0..0x4B6690
 * plus its moc code at 0x5BE060). A QTabWidget with the 基本属性
 * (VLEBaseAttr) and 关联变量 (VLERelatedVarb) pages and 确定/取消.
 * 确定 runs both pages' saveData, marks fun_graph record 0 in use and
 * accepts.
 *
 * Object layout (256 B; NK2Dialog ends at +236):
 *   +236 the QTabWidget   +248 the VLEBaseAttr page
 *   +240/+244 确定/取消   +252 the VLERelatedVarb page
 * Notes 16 §55. */

#include "nk2dialog.h"

class QTabWidget;
class QPushButton;
class VLEBaseAttr;
class VLERelatedVarb;

class VLECurveSetup : public NK2Dialog
{
    Q_OBJECT
public:
    VLECurveSetup(QWidget* parent);
    ~VLECurveSetup();

private slots:
    void saveData();

private:
    void initUI();

    QTabWidget*     m_tab;        /* +236 */
    QPushButton*    m_ok;         /* +240 */
    QPushButton*    m_cancel;     /* +244 */
    VLEBaseAttr*    m_baseAttr;   /* +248 */
    VLERelatedVarb* m_relVarb;    /* +252 */
};

#endif /* VLECURVESETUP_H */
