#ifndef VLEBAOXIANSI_H
#define VLEBAOXIANSI_H

/* vleBaoXianSi: the 保险丝 (fuse) settings dialog (vendor TU
 * 0x4962B0..0x497FC0 plus its moc code at 0x5B9800). It edits
 * fact_two_obj[just_obj_no]: the maximum current (double at +248) and
 * the 显示参数 (show parameters) flag at +12. OK/Enter checks that the
 * current is a positive number, stores both and accepts; 取消/Escape
 * rejects. Keys are handled in keyPressEvent (no QAccel).
 *
 * Object layout (268 B; NK2Dialog ends at +236):
 *   +236/+240 YI_FONT_HEIGHT/WIDTH   +252 the current VLLineEdit
 *   +244 the 最大电流: label         +256 the 显示参数 QCheckBox
 *   +248 the (安培) label            +260/+264 确定/取消
 * Notes 16 §61. */

#include "nk2dialog.h"

class QLabel;
class QCheckBox;
class QPushButton;
class VLLineEdit;

class vleBaoXianSi : public NK2Dialog
{
    Q_OBJECT
public:
    vleBaoXianSi(QWidget* parent = 0, const char* name = 0);
    ~vleBaoXianSi();

public slots:
    void clieckOk();   /* vendor spelling */

protected:
    void keyPressEvent(QKeyEvent* e);

private:
    int          m_fontH;       /* +236 */
    int          m_fontW;       /* +240 */
    QLabel*      m_label;       /* +244 */
    QLabel*      m_unitLabel;   /* +248 */
    VLLineEdit*  m_current;     /* +252 */
    QCheckBox*   m_show;        /* +256 */
    QPushButton* m_ok;          /* +260 */
    QPushButton* m_cancel;      /* +264 */
};

#endif /* VLEBAOXIANSI_H */
