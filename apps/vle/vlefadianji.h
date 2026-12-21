#ifndef VLEFADIANJI_H
#define VLEFADIANJI_H

/* vleFaDianJi: the 交流发电机/直流发电机 (AC/DC generator) settings
 * dialog (vendor TU 0x4938E0..0x4962B0 plus its moc code at 0x5B9130).
 * It edits fact_two_obj[just_obj_no] with two sliders:
 *   - 磁感应强度 (field strength) 0..10 ↔ the double at +264;
 *   - 线圈的转动和速率 (coil speed and direction) 0..21 ↔ the double at
 *     +272 + 11, i.e. -11..10 (快(反) … 0 … (正)快);
 *   - and the 显示电动势方向 checkbox ↔ the flag at +12.
 * OK/Enter stores them and accepts; 取消/Escape rejects (keyPressEvent,
 * no QAccel).
 *
 * The vendor also computes an angle from +256 (m_jiaoDu) and has a
 * newValueJiaoDu slot, but no slider is ever created for it and
 * clieckOk does not store it. Four pointer members (+288..+296, +308),
 * probably that row's labels and slider, are never set.
 *
 * Object layout (324 B; NK2Dialog ends at +236):
 *   +236/+240 YI_FONT_HEIGHT/WIDTH   +244 the type
 *   +248/+252/+256 strength, speed, angle (slider values)
 *   +260..+284 the seven labels      +300/+304 the two sliders
 *   +312 the checkbox                +316/+320 确定/取消
 * Notes 16 §62. */

#include "nk2dialog.h"
#include "qt2widgets.h"

class QLabel;
class QSlider;
class QCheckBox;
class QPushButton;

/* The two generator kinds; the vendor name is FADIANJI_TYPE, the
 * enumerator names are ours. */
enum FADIANJI_TYPE {
    JIAOLIU_FADIANJI = 0,   /* 交流 (AC) */
    ZHILIU_FADIANJI = 1     /* 直流 (DC) */
};

class vleFaDianJi : public NK2Dialog
{
    Q_OBJECT
public:
    vleFaDianJi(FADIANJI_TYPE type, QWidget* parent = 0, const char* name = 0);
    ~vleFaDianJi();

public slots:
    void clieckOk();   /* vendor spelling */
    void newValueQiangDu(int v);
    void newValueSuLv(int v);
    void newValueJiaoDu(int v);   /* never connected */

protected:
    void keyPressEvent(QKeyEvent* e);

private:
    int           m_fontH;          /* +236 */
    int           m_fontW;          /* +240 */
    FADIANJI_TYPE m_type;           /* +244 */
    int           m_qiangDu;        /* +248 */
    int           m_suLv;           /* +252 */
    int           m_jiaoDu;         /* +256 */
    QLabel*       m_qiangDuLabel;   /* +260 磁感应强度: */
    QLabel*       m_smallLabel;     /* +264 小 */
    QLabel*       m_bigLabel;       /* +268 大 */
    QLabel*       m_suLvLabel;      /* +272 线圈的转动和速率: */
    QLabel*       m_revLabel;       /* +276 快(反) */
    QLabel*       m_zeroLabel;      /* +280 0 */
    QLabel*       m_fwdLabel;       /* +284 (正)快 */
    QLabel*       m_unused288;      /* +288 never set */
    QLabel*       m_unused292;      /* +292 never set */
    QLabel*       m_unused296;      /* +296 never set */
    Qt2Slider*      m_qiangDuSlider;  /* +300 */
    Qt2Slider*      m_suLvSlider;     /* +304 */
    Qt2Slider*      m_unused308;      /* +308 never set */
    QCheckBox*    m_show;           /* +312 */
    QPushButton*  m_ok;             /* +316 */
    QPushButton*  m_cancel;         /* +320 */
};

#endif /* VLEFADIANJI_H */
