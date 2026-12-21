#ifndef VLEOUTWIN_H
#define VLEOUTWIN_H

/* vleOutWin: the output device settings dialog for lamps, signal lamps
 * and bells (vendor TU 0x4806C0..0x4865B0 plus its moc code at
 * 0x5B77A0). It edits fact_two_obj[just_obj_no] in two tabs:
 *   基本属性: up to five rows built from m_labelText/m_unitText (filled
 *     per type by createStr): the name, two or three values, and the
 *     显示参数 checkbox (+12);
 *   变量列表: an NK2Table of the name.u/.i/.p variables.
 *   电灯 (0):   额定电压 V, 额定功率 W, 最大电流 A → +232 = +272 = V²/W,
 *               +256 = W, +248 = A;
 *   信号灯 (1): 电阻值 Ω, 起亮电流 A, 发光颜色 → +232 = R, +256 = I,
 *               +264 = colour index + 1;
 *   电铃 (2):   电铃电阻 Ω, 起震电流 A → +232 = R, +256 = I.
 *
 * Object layout (416 B; NK2Dialog ends at +236):
 *   +236 the OUT_TYPE   +240/+244 YI_FONT_HEIGHT/WIDTH
 *   +248 m_labelText[5]  +268 m_unitText[5]  +288 the name when opened
 *   +296/+304/+312 the parsed values   +320 the QTabWidget
 *   +324/+328 the tab pages   +332 the name QLineEdit
 *   +336 m_label[5]  +356 m_unit[5]  +376 m_edit[5] ([0] unused)
 *   +396 the colour QComboBox  +400 显示参数  +404 the NK2Table
 *   +408/+412 确定/取消
 * Notes 16 §71. */

#include "nk2dialog.h"

class QTabWidget;
class QVBox;
class QLabel;
class QCheckBox;
class QLineEdit;
class QComboBox;
class QPushButton;
class VLLineEdit;
class NK2Table;

/* The enumerator names are ours; the values follow the captions. */
enum OUT_TYPE {
    OUT_DIANDENG = 0,       /* 电灯参数设置 */
    OUT_XINHAODENG,         /* 信号灯参数设置 */
    OUT_DIANLING            /* 电铃参数设置 */
};

class vleOutWin : public NK2Dialog
{
    Q_OBJECT
public:
    vleOutWin(OUT_TYPE type, QWidget* parent = 0, const char* name = 0);
    ~vleOutWin();

    void   createStr();
    void   createValue();
    void   createAttr();
    void   setCaptionIni();
    double getValue(VLLineEdit* e, QString msg);
    void   createData();

public slots:
    void clieckOk();   /* vendor spelling */
    void nameChanged(const QString& s);

private:
    OUT_TYPE     m_type;            /* +236 */
    int          m_fontH;           /* +240 */
    int          m_fontW;           /* +244 */
    QString      m_labelText[5];    /* +248 */
    QString      m_unitText[5];     /* +268 */
    QString      m_oldName;         /* +288 */
    double       m_val[3];          /* +296 */
    QTabWidget*  m_tab;             /* +320 */
    QVBox*       m_attrPage;        /* +324 基本属性 */
    QVBox*       m_varPage;         /* +328 变量列表 */
    QLineEdit*   m_name;            /* +332 */
    QLabel*      m_label[5];        /* +336 */
    QLabel*      m_unit[5];         /* +356 */
    VLLineEdit*  m_edit[5];         /* +376 */
    QComboBox*   m_color;           /* +396 */
    QCheckBox*   m_show;            /* +400 */
    NK2Table*    m_table;           /* +404 */
    QPushButton* m_ok;              /* +408 */
    QPushButton* m_cancel;          /* +412 */
};

#endif /* VLEOUTWIN_H */
