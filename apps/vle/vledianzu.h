#ifndef VLEDIANZU_H
#define VLEDIANZU_H

/* vleDianZu: the resistor settings dialog (vendor TU 0x4A05E0..0x4A8A78
 * plus its moc code at 0x5BB690). Tabs 基本属性 and 变量列表.
 *   普通电阻 (0):   电阻值 → fact_two_obj +232.
 *   滑动变阻器 (1): 总电阻 R and 滑片位置 p% → fact_hdbzq (224-byte
 *                   records): +12 = 1, +24 = R, +40 = p/100, +48 = +56 = 0,
 *                   +64 = R·p, +72 = R·(1 − p); name +0, 显示参数 +16.
 *   电阻丝 (2):     电阻率 ρ, 长度 l and 截面积 S → +256/+264/+272 and
 *                   +232 = ρl/S (计算阻值 shows it).
 *   变阻箱 (3):     the vleXiangLabel dials → +232 = getZuZhi().
 * The 显示参数 checkbox goes to +12 of fact_two_obj (or +16 of
 * fact_hdbzq).
 *
 * Object layout (384 B; NK2Dialog ends at +236):
 *   +236 the DIANZU_TYPE   +240/+244 YI_FONT_HEIGHT/WIDTH
 *   +248 the name when opened   +252 the QTabWidget   +256/+260 the pages
 *   +264 m_label[6] (名称:, the row labels, [4] the 电阻丝 formula
 *        picture, [5] its result)   +288 m_unit[3] ([2] unused)
 *   +300 显示参数   +304 the name   +308 电阻值/总电阻   +312/+316 unused
 *   +320 滑片位置   +324/+328/+332 电阻率/长度/截面积   +336 计算阻值
 *   +340 the vleXiangLabel   +344 the NK2Table   +348/+352 确定/取消
 *   +360/+368/+376 the parsed ρ, l, S
 * Notes 16 §73. */

#include "nk2dialog.h"

class QTabWidget;
class QVBox;
class QLabel;
class QCheckBox;
class QLineEdit;
class QPushButton;
class VLLineEdit;
class NK2Table;
class vleXiangLabel;

/* The enumerator names are ours; the values follow the captions. */
enum DIANZU_TYPE {
    DZ_PUTONG = 0,      /* 普通电阻 */
    DZ_HUADONG,         /* 滑动变阻器 */
    DZ_SI,              /* 电阻丝 */
    DZ_XIANG            /* 变阻箱 */
};

class vleDianZu : public NK2Dialog
{
    Q_OBJECT
public:
    vleDianZu(DIANZU_TYPE type, QWidget* parent = 0, const char* name = 0, uint fl = 0);
    ~vleDianZu();

    void setCaptionIni();
    void createAttrWin();
    void createValueWin();
    void createPuTong(QWidget* w);
    void createHuaDong(QWidget* w);
    void createSi(QWidget* w);
    void createXiang(QWidget* w);
    bool valueJudgeDianZuSi();

public slots:
    void clieckOk();   /* vendor spelling */
    void nameChanged(const QString& s);
    void accountZuZhi();
    void showZuZhi(double z);

protected:
    void keyPressEvent(QKeyEvent* e);

private:
    DIANZU_TYPE    m_type;       /* +236 */
    int            m_fontH;      /* +240 */
    int            m_fontW;      /* +244 */
    QString        m_oldName;    /* +248 */
    QTabWidget*    m_tab;        /* +252 */
    QVBox*         m_attrPage;   /* +256 */
    QVBox*         m_varPage;    /* +260 */
    QLabel*        m_label[6];   /* +264 */
    QLabel*        m_unit[3];    /* +288 */
    QCheckBox*     m_show;       /* +300 */
    QLineEdit*     m_name;       /* +304 */
    VLLineEdit*    m_r;          /* +308 */
    VLLineEdit*    m_unused312;  /* +312 never touched */
    VLLineEdit*    m_unused316;  /* +316 never touched */
    VLLineEdit*    m_pos;        /* +320 */
    VLLineEdit*    m_rho;        /* +324 */
    VLLineEdit*    m_len;        /* +328 */
    VLLineEdit*    m_area;       /* +332 */
    QPushButton*   m_calc;       /* +336 */
    vleXiangLabel* m_xiang;      /* +340 */
    NK2Table*      m_table;      /* +344 */
    QPushButton*   m_ok;         /* +348 */
    QPushButton*   m_cancel;     /* +352 */
    double         m_rhoV;       /* +360 */
    double         m_lenV;       /* +368 */
    double         m_areaV;      /* +376 */
};

#endif /* VLEDIANZU_H */
