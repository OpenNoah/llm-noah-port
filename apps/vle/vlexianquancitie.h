#ifndef VLEXIANQUANCITIE_H
#define VLEXIANQUANCITIE_H

/* vleXianQuanCiTie: the 线圈与磁铁 (coil and magnet) settings dialog
 * (vendor TU 0x488E00..0x48EA70 plus its moc code at 0x5B8400). It edits
 * fact_two_obj[just_obj_no]:
 *   选择线圈 (coil): 线圈电阻 (resistance, +232, > 0), 线圈匝数 (turns,
 *   a 0..11 slider) and the winding 绕线法一/绕线法二, stored together
 *   in +264 as ±(turns index + 1);
 *   选择磁铁 (magnet): 磁性强弱 (strength, a 0..11 slider) and 磁铁一/
 *   磁铁二, stored in +272 as ±(strength index + 1).
 * Each radio pair also has two clickable pictures (vleTabLabel,
 * pics obj/xianquan0..1, obj/citie0..1 .bmp) that select the button.
 *
 * Object layout (832 B; NK2Dialog ends at +236):
 *   +236/+240 the slider values      +244/+248 YI_FONT_HEIGHT/WIDTH
 *   +252/+496 the two QButtonGroups (by value)
 *   +740/+744 the group boxes        +748..+776 the eight labels
 *   +780/+784 the sliders            +788 the resistance VLLineEdit
 *   +792..+804 the radio buttons     +808..+820 the picture labels
 *   +824/+828 确定/取消
 * Notes 16 §68. */

#include "nk2dialog.h"
#include "qt2widgets.h"
#include <qbuttongroup.h>

class QGroupBox;
class QLabel;
class QSlider;
class QRadioButton;
class QPushButton;
class VLLineEdit;
class vleTabLabel;

class vleXianQuanCiTie : public NK2Dialog
{
    Q_OBJECT
public:
    vleXianQuanCiTie(QWidget* parent = 0, const char* name = 0);
    ~vleXianQuanCiTie();

public slots:
    void clieckOk();   /* vendor spelling */
    void newValueXianQuan(int v);
    void newValueCiTie(int v);
    void choiceRadioXQ(int id);
    void choiceRadioCT(int id);

private:
    int           m_xq;           /* +236 the turns slider value */
    int           m_ct;           /* +240 the strength slider value */
    int           m_fontH;        /* +244 */
    int           m_fontW;        /* +248 */
    Qt2ButtonGroup  m_xqGroup;      /* +252 绕线法一/二 */
    Qt2ButtonGroup  m_ctGroup;      /* +496 磁铁一/二 */
    QGroupBox*    m_xqBox;        /* +740 选择线圈 */
    QGroupBox*    m_ctBox;        /* +744 选择磁铁 */
    QLabel*       m_resLabel;     /* +748 线圈电阻: */
    QLabel*       m_resUnit;      /* +752 欧姆 */
    QLabel*       m_turnsLabel;   /* +756 线圈匝数: */
    QLabel*       m_turnsLow;     /* +760 少 */
    QLabel*       m_turnsHigh;    /* +764 多 */
    QLabel*       m_strLabel;     /* +768 磁性强弱: */
    QLabel*       m_strLow;       /* +772 弱 */
    QLabel*       m_strHigh;      /* +776 强 */
    Qt2Slider*      m_turns;        /* +780 */
    Qt2Slider*      m_strength;     /* +784 */
    VLLineEdit*   m_res;          /* +788 */
    QRadioButton* m_xq0;          /* +792 绕线法一 */
    QRadioButton* m_xq1;          /* +796 绕线法二 */
    QRadioButton* m_ct0;          /* +800 磁铁一 */
    QRadioButton* m_ct1;          /* +804 磁铁二 */
    vleTabLabel*  m_xqPic0;       /* +808 */
    vleTabLabel*  m_xqPic1;       /* +812 */
    vleTabLabel*  m_ctPic0;       /* +816 */
    vleTabLabel*  m_ctPic1;       /* +820 */
    QPushButton*  m_ok;           /* +824 */
    QPushButton*  m_cancel;       /* +828 */
};

#endif /* VLEXIANQUANCITIE_H */
