#ifndef VLECELLSET_H
#define VLECELLSET_H

/* vleCellSet: the battery / power source settings dialog (vendor TU
 * 0x46E2A0..0x473D70 plus its moc code at 0x5B6430). It edits
 * fact_two_obj[just_obj_no] in two tabs:
 *   基本属性 (basic): the object name (renamed through changeBlName),
 *     the voltage (fixed per type, editable for 无限电源), the internal
 *     resistance, the cell count for the groups, and 显示参数 (+12);
 *   变量列表 (variables): an NK2Table of the name.u/.i/.p variables.
 * Records: name QString +0, total internal resistance +232, EMF +240,
 * cell count +256, per-cell resistance +264.
 *
 * Object layout (324 B; NK2Dialog ends at +236):
 *   +236 the CELLTYPE   +240/+244 YI_FONT_HEIGHT/WIDTH
 *   +248 the name when the dialog opened   +252 the QTabWidget
 *   +256/+260 the two tab pages (QVBox)    +264..+288 the seven labels
 *   +292 显示参数   +296 the name   +300 the resistance
 *   +304 the voltage (无限电源 only)   +308 the cell count
 *   +312 the NK2Table   +316/+320 确定/取消
 * Notes 16 §70. */

#include "nk2dialog.h"

class QTabWidget;
class QVBox;
class QLabel;
class QCheckBox;
class QLineEdit;
class QPushButton;
class VLLineEdit;
class NK2Table;

/* The enumerator names are ours; the values follow the vendor
 * captions. 0..3 are single cells (initCellOne), 4/5 groups
 * (initCellGroup). */
enum CELLTYPE {
    CELL_GAN_1V5 = 0,       /* 1.5V 干电池 */
    CELL_XU,                /* 蓄电池 (2 V) */
    CELL_9V,                /* 9V 电池 */
    CELL_WUXIAN,            /* 无限电源 (the voltage is editable) */
    CELL_GAN_GROUP,         /* 干电池组 (1.5 V per cell) */
    CELL_XU_GROUP           /* 蓄电池组 (2 V per cell) */
};

class vleCellSet : public NK2Dialog
{
    Q_OBJECT
public:
    vleCellSet(CELLTYPE type, QWidget* parent = 0, const char* name = 0);
    ~vleCellSet();

    void setCaptionIni();
    void initCellOne();
    void initCellGroup();
    void initValue();
    void createData();

public slots:
    void clieckOk();   /* vendor spelling */
    void nameChanged(const QString& s);

protected:
    void keyPressEvent(QKeyEvent* e);

private:
    CELLTYPE     m_type;        /* +236 */
    int          m_fontH;       /* +240 */
    int          m_fontW;       /* +244 */
    QString      m_oldName;     /* +248 */
    QTabWidget*  m_tab;         /* +252 */
    QVBox*       m_basePage;    /* +256 基本属性 */
    QVBox*       m_varPage;     /* +260 变量列表 */
    QLabel*      m_nameLabel;   /* +264 名称: */
    QLabel*      m_vLabel;      /* +268 电压值: / 单节电压值: */
    QLabel*      m_rLabel;      /* +272 内阻: / 单节内阻 */
    QLabel*      m_nLabel;      /* +276 电池节数 / 蓄电池节数 */
    QLabel*      m_vUnit;       /* +280 the voltage text or (伏特) */
    QLabel*      m_rUnit;       /* +284 (欧姆) */
    QLabel*      m_nUnit;       /* +288 (节) */
    QCheckBox*   m_show;        /* +292 显示参数 */
    QLineEdit*   m_name;        /* +296 */
    VLLineEdit*  m_r;           /* +300 */
    VLLineEdit*  m_v;           /* +304 */
    VLLineEdit*  m_n;           /* +308 */
    NK2Table*    m_table;       /* +312 */
    QPushButton* m_ok;          /* +316 */
    QPushButton* m_cancel;      /* +320 */
};

#endif /* VLECELLSET_H */
