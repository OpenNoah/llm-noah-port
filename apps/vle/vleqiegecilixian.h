#ifndef VLEQIEGECILIXIAN_H
#define VLEQIEGECILIXIAN_H

/* vleQieGeCiLiXian: the 金属杆切割磁力线模型 (metal rod cutting magnetic
 * field lines) settings dialog (vendor TU 0x48EA70..0x4938E0 plus its
 * moc code at 0x5B8B20). It edits fact_two_obj[just_obj_no]:
 *   金属杆设置: 长度 (length, +280, > 0), 速度 (speed, +272, any number),
 *   有效电阻 (effective resistance, +232, > 0);
 *   磁场设置: 磁感应强度 (field strength, > 0) with the direction radio
 *   buttons 垂直向内/垂直向外 (into/out of the page) giving the sign of
 *   +264;
 *   显示金属杆的速度 / 显示金属杆受到的安培力 (show the speed / the
 *   Ampère force) packed into +12 as bit 0 / bit 1.
 * OK/Enter validates in that order (warning + focus on the first bad
 * field), stores and accepts; 取消/Escape rejects.
 *
 * Object layout (568 B; NK2Dialog ends at +236):
 *   +236/+240 YI_FONT_HEIGHT/WIDTH   +244..+280 the ten labels
 *   +284..+296 the four VLLineEdits  +300/+304 the two checkboxes
 *   +308/+312 the radio buttons      +316 the QButtonGroup (by value)
 *   +560/+564 确定/取消
 * Notes 16 §67. */

#include "nk2dialog.h"
#include "qt2widgets.h"
#include <qbuttongroup.h>

class QLabel;
class QCheckBox;
class QRadioButton;
class QPushButton;
class VLLineEdit;

class vleQieGeCiLiXian : public NK2Dialog
{
    Q_OBJECT
public:
    vleQieGeCiLiXian(QWidget* parent = 0, const char* name = 0);
    ~vleQieGeCiLiXian();

public slots:
    void clieckOk();   /* vendor spelling */

private:
    int           m_fontH;        /* +236 */
    int           m_fontW;        /* +240 */
    QLabel*       m_rodLabel;     /* +244 金属杆设置: */
    QLabel*       m_lenLabel;     /* +248 长度: */
    QLabel*       m_lenUnit;      /* +252 (米) */
    QLabel*       m_speedLabel;   /* +256 速度: */
    QLabel*       m_speedUnit;    /* +260 (米/秒) */
    QLabel*       m_resLabel;     /* +264 有效电阻: */
    QLabel*       m_resUnit;      /* +268 欧姆 */
    QLabel*       m_fieldLabel;   /* +272 磁场设置: */
    QLabel*       m_bLabel;       /* +276 磁感应强度 */
    QLabel*       m_bUnit;        /* +280 (特) */
    VLLineEdit*   m_len;          /* +284 */
    VLLineEdit*   m_speed;        /* +288 */
    VLLineEdit*   m_res;          /* +292 */
    VLLineEdit*   m_b;            /* +296 */
    QCheckBox*    m_showSpeed;    /* +300 */
    QCheckBox*    m_showForce;    /* +304 */
    QRadioButton* m_in;           /* +308 垂直向内 */
    QRadioButton* m_out;          /* +312 垂直向外 */
    Qt2ButtonGroup  m_dir;          /* +316 */
    QPushButton*  m_ok;           /* +560 */
    QPushButton*  m_cancel;       /* +564 */
};

#endif /* VLEQIEGECILIXIAN_H */
