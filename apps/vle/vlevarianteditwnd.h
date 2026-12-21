#ifndef VLEVARIANTEDITWND_H
#define VLEVARIANTEDITWND_H

/* VLEVariantEditWnd: the 新增变量/修改变量 dialog, vendor TU
 * 0x4ACDE0..0x4AEFD0 plus its moc code at 0x5BC4E0. It edits one bl
 * (名称/初始值/说明). add()/edit() return true when 确定 saved valid
 * input into *b. The destructor is the implicit one (inlined in
 * add/edit; the vendor's out-of-line copies sit with the moc code).
 *
 * Object layout (NK2Dialog ends at +236):
 *   +236 the bl*           +252 "new" flag (index == -1)
 *   +240/+244/+248 the 名称/初始值/说明 QLineEdits
 *   +256 the myallbl index, or -1
 * Notes 16 §54. */

#include "nk2dialog.h"
#include "vlallbl.h"     /* bl */

class QLineEdit;

class VLEVariantEditWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLEVariantEditWnd(int index, bl* b, QWidget* parent = 0, const char* name = 0);

    static bool add(int index, bl* b, QWidget* parent);
    static bool edit(int index, bl* b, QWidget* parent);

public slots:
    void procOkClicked();
    void procCancelClicked();

private:
    void initUI();
    void loadData();
    bool saveData();

    bl*        m_bl;      /* +236 */
    QLineEdit* m_name;    /* +240 */
    QLineEdit* m_value;   /* +244 */
    QLineEdit* m_note;    /* +248 */
    char       m_isNew;   /* +252 */
    int        m_index;   /* +256 */
};

#endif /* VLEVARIANTEDITWND_H */
