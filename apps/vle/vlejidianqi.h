#ifndef VLEJIDIANQI_H
#define VLEJIDIANQI_H

/* vleJiDianQi: the 电磁继电器 (electromagnetic relay) settings dialog
 * (vendor TU 0x497FC0..0x49A7C0 plus its moc code at 0x5B9E10). It
 * edits fact_dcjdq[just_obj_no] (136-byte records): the 线圈电阻 (coil
 * resistance, double at +24), the 吸合电流 (pull-in current, double at
 * +32) and the 显示参数 flag (+16). OK/Enter checks that both are
 * positive numbers, stores them and accepts; 取消/Escape rejects.
 *
 * Object layout (280 B; NK2Dialog ends at +236):
 *   +236/+240 YI_FONT_HEIGHT/WIDTH
 *   +244/+248 线圈电阻: / (欧姆)     +260 the resistance VLLineEdit
 *   +252/+256 吸合电流: / (安培)     +264 the current VLLineEdit
 *   +268 the 显示参数 QCheckBox      +272/+276 确定/取消
 * Notes 16 §63. */

#include "nk2dialog.h"

class QLabel;
class QCheckBox;
class QPushButton;
class VLLineEdit;

class vleJiDianQi : public NK2Dialog
{
    Q_OBJECT
public:
    vleJiDianQi(QWidget* parent = 0, const char* name = 0);
    ~vleJiDianQi();

public slots:
    void clieckOk();   /* vendor spelling */

private:
    int          m_fontH;       /* +236 */
    int          m_fontW;       /* +240 */
    QLabel*      m_resLabel;    /* +244 */
    QLabel*      m_ohmLabel;    /* +248 */
    QLabel*      m_curLabel;    /* +252 */
    QLabel*      m_ampLabel;    /* +256 */
    VLLineEdit*  m_res;         /* +260 */
    VLLineEdit*  m_cur;         /* +264 */
    QCheckBox*   m_show;        /* +268 */
    QPushButton* m_ok;          /* +272 */
    QPushButton* m_cancel;      /* +276 */
};

#endif /* VLEJIDIANQI_H */
