#ifndef VLEYIBIAO_H
#define VLEYIBIAO_H

/* vleYiBiao: the meter settings dialog (vendor TU 0x473D70..0x47C2D0
 * plus its moc code at 0x5B6A80). The YIBIAO_TYPE is the one used by
 * vleYiBiaoPan (vleyibiaopan.h).
 *   安培表 (0), 伏特表 (1): the name only. It is stored in
 *     fact_06_3abiao / fact_3_15vbiao (144-byte records, name at +0).
 *   灵敏电流计 (2): 内部电阻 Ω and 灵敏度 (X 0.01 .. X 1000) →
 *     fact_two_obj +232 = R, +256 = 10^(item+1) × 0.001.
 *   微安表 (3): a multi-purpose meter. The radio buttons 使用 微安表盘 /
 *     伏特表盘 / 欧姆表盘 pick the mode:
 *       mode 0: +240 = 0, +256 = 1, +232 = 内阻 (row 1);
 *       mode 1: +240 = 0, +256 = 2, +232 = 内阻 (row 2);
 *       mode 2: +256 = 3, +240 = 1, +232 = 22.523.
 *     Each mode renames the object 微安表N / 毫伏表N / 欧姆表N
 *     (radioChoice). 使用默认值 fills 100 and 1e+08.
 *   数字安培表/伏特表/欧姆表 (4..6): createShuZi, the name and a
 *     variable table with no tab widget.
 * Types 0..3 have the tabs 基本属性 and 变量列表 (name.u/.i/.p).
 *
 * Object layout (588 B; NK2Dialog ends at +236):
 *   +236 the YIBIAO_TYPE   +240/+244 YI_FONT_HEIGHT/WIDTH
 *   +248/+252 the picture directory/extension (set, never read)
 *   +256 the name when opened   +260 the QTabWidget   +264 unused
 *   +268/+272 the tab pages   +276 m_label[3] ([0] 名称:)
 *   +288 m_unit[3] ([2] unused)   +300 the name QLineEdit
 *   +304 m_edit[2]   +312 m_radio[3]   +324 the QButtonGroup (by value)
 *   +568 the 灵敏度 QComboBox   +572 使用默认值   +576 the NK2Table
 *   +580/+584 确定/取消
 * Notes 16 §72. */

#include "nk2dialog.h"
#include "qt2widgets.h"
#include "vleyibiaopan.h"   /* YIBIAO_TYPE */
#include <qbuttongroup.h>

class QTabWidget;
class QVBox;
class QLabel;
class QLineEdit;
class QComboBox;
class QRadioButton;
class QPushButton;
class VLLineEdit;
class NK2Table;

class vleYiBiao : public NK2Dialog
{
    Q_OBJECT
public:
    vleYiBiao(YIBIAO_TYPE type, QWidget* parent = 0, const char* name = 0);
    ~vleYiBiao();

    void createAttr();
    void setCaptionIni();
    void createShuZi();
    void createValue();
    void createData();

public slots:
    void clieckOk();   /* vendor spelling */
    void radioChoice(int id);
    void defaultValue();
    void nameChanged(const QString& s);

protected:
    void keyPressEvent(QKeyEvent* e);

private:
    YIBIAO_TYPE   m_type;       /* +236 */
    int           m_fontH;      /* +240 */
    int           m_fontW;      /* +244 */
    QString       m_dir;        /* +248 PICS_PATH "obj/" (unused) */
    QString       m_ext;        /* +252 ".bmp" (unused) */
    QString       m_oldName;    /* +256 */
    QTabWidget*   m_tab;        /* +260 */
    void*         m_unused264;  /* +264 never touched */
    QVBox*        m_attrPage;   /* +268 */
    QVBox*        m_varPage;    /* +272 */
    QLabel*       m_label[3];   /* +276 名称:, row 1, row 2 */
    QLabel*       m_unit[3];    /* +288 the 欧姆 units ([2] unused) */
    QLineEdit*    m_nameEdit;   /* +300 */
    VLLineEdit*   m_edit[2];    /* +304 */
    QRadioButton* m_radio[3];   /* +312 */
    Qt2ButtonGroup  m_group;      /* +324 */
    QComboBox*    m_combo;      /* +568 */
    QPushButton*  m_default;    /* +572 */
    NK2Table*     m_table;      /* +576 */
    QPushButton*  m_ok;         /* +580 */
    QPushButton*  m_cancel;     /* +584 */
};

#endif /* VLEYIBIAO_H */
