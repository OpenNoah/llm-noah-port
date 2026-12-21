#ifndef VLEYIBIAOPAN_H
#define VLEYIBIAOPAN_H

/* vleYiBiaoPan: the meter dial chooser (vendor TU 0x47C200..0x4806C0
 * plus its moc code at 0x5B7150). The caption names the meter. Two
 * pictures of the dial (vleTabLabel) sit over the radio buttons
 * 接线柱正向/接线柱反向 (terminals forward/reversed); getType() then
 * returns 2 for forward and 1 for reversed. The VLECanvasView meter
 * create* functions use it. Notes 16 §69.
 *
 * Object layout (560 B; NK2Dialog ends at +236):
 *   +236 the YIBIAO_TYPE   +240/+244 the picture directory/extension
 *   +248/+252 YI_FONT_HEIGHT/WIDTH   +256 the result (getType)
 *   +260/+264 the pictures (vleTabLabel)   +268/+272 the radio buttons
 *   +276 the QButtonGroup (by value)   +520/+536 the two QPixmaps
 *   +552/+556 确定/取消 */

#include "nk2dialog.h"
#include "qt2widgets.h"
#include <qbuttongroup.h>
#include <qpixmap.h>

class QRadioButton;
class QPushButton;
class vleTabLabel;

/* The enumerator names are ours; the values follow the vendor captions
 * and pictures. */
enum YIBIAO_TYPE {
    YB_ANPEIBIAO = 0,           /* 安培表, 06_3adlb */
    YB_FUTEBIAO,                /* 伏特表, 3_15vdyb */
    YB_LINGMINDIANLIUJI,        /* 灵敏电流计, lingmindianniuji */
    YB_WEIANBIAO,               /* 微安表, haoanbiao */
    YB_SHUZI_ANPEIBIAO,         /* 数字安培表, dianniubiao */
    YB_SHUZI_FUTEBIAO,          /* 数字伏特表, dianyabiao */
    YB_SHUZI_OUMUBIAO           /* 数字欧姆表 (caption only; no pictures) */
};

class vleYiBiaoPan : public NK2Dialog
{
    Q_OBJECT
public:
    vleYiBiaoPan(YIBIAO_TYPE type, QWidget* parent = 0, const char* name = 0);
    ~vleYiBiaoPan();

    int  getType();
    void setCaptionIni();
    void choiceType();

public slots:
    void choiceRadio(int id);
    void clieckOk();   /* vendor spelling */

protected:
    void keyPressEvent(QKeyEvent* e);

private:
    YIBIAO_TYPE   m_type;       /* +236 */
    QString       m_dir;        /* +240 PICS_PATH "obj/" */
    QString       m_ext;        /* +244 ".bmp" */
    int           m_fontH;      /* +248 */
    int           m_fontW;      /* +252 */
    int           m_result;     /* +256 2 forward, 1 reversed */
    vleTabLabel*  m_pic0;       /* +260 */
    vleTabLabel*  m_pic1;       /* +264 */
    QRadioButton* m_fwd;        /* +268 接线柱正向 */
    QRadioButton* m_rev;        /* +272 接线柱反向 */
    Qt2ButtonGroup  m_group;      /* +276 */
    QPixmap       m_pm0;        /* +520 */
    QPixmap       m_pm1;        /* +536 */
    QPushButton*  m_ok;         /* +552 */
    QPushButton*  m_cancel;     /* +556 */
};

#endif /* VLEYIBIAOPAN_H */
