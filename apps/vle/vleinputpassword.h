#ifndef VLEINPUTPASSWORD_H
#define VLEINPUTPASSWORD_H

/* vleInputPassword: the 输入开盒密码 dialog (vendor TU
 * 0x49C190..0x49D980 plus its moc code at 0x5BAA30). It asks for the
 * password of heihezi[just_obj_no]. On a match the box is removed
 * (flag cleared, deal_heihezi_data) and the dialog accepts. Otherwise
 * it warns 您输入的密码不正确 and clears the field.
 *
 * Object layout (260 B; NK2Dialog ends at +236):
 *   +236/+240 YI_FONT_HEIGHT/WIDTH   +248 the password QLineEdit
 *   +244 the 请输入开盒密码: label    +252/+256 确定/取消
 * Notes 16 §60. */

#include "nk2dialog.h"

class QLabel;
class QLineEdit;
class QPushButton;

class vleInputPassword : public NK2Dialog
{
    Q_OBJECT
public:
    vleInputPassword(QWidget* parent = 0, const char* name = 0);
    ~vleInputPassword();

public slots:
    void clieckOk();   /* vendor spelling */

private:
    int          m_fontH;    /* +236 */
    int          m_fontW;    /* +240 */
    QLabel*      m_label;    /* +244 */
    QLineEdit*   m_pwd;      /* +248 */
    QPushButton* m_ok;       /* +252 */
    QPushButton* m_cancel;   /* +256 */
};

#endif /* VLEINPUTPASSWORD_H */
