#ifndef VLEHEIHEZI_H
#define VLEHEIHEZI_H

/* vleHeiHeZi: the 黑盒子设置 (black box settings) dialog (vendor TU
 * 0x49A7C0..0x49C190 plus its moc code at 0x5BA420). It edits the
 * colour and the 开盒密码 (open password) of heihezi[just_obj_no].
 * OK (or Enter) stores both and accepts; 取消 (or Escape) rejects.
 *
 * Object layout (268 B; NK2Dialog ends at +236):
 *   +236/+240 YI_FONT_HEIGHT/WIDTH   +252 the vlColorLabel
 *   +244 the 颜色: label             +256 the password QLineEdit
 *   +248 the 开盒密码: label         +260/+264 确定/取消
 * Notes 16 §60. */

#include "nk2dialog.h"

class QLabel;
class QLineEdit;
class QPushButton;
class vlColorLabel;

class vleHeiHeZi : public NK2Dialog
{
    Q_OBJECT
public:
    vleHeiHeZi(QWidget* parent = 0, const char* name = 0);
    ~vleHeiHeZi();

public slots:
    void clieckOk();   /* vendor spelling */

private:
    int           m_fontH;        /* +236 */
    int           m_fontW;        /* +240 */
    QLabel*       m_colorLabel;   /* +244 */
    QLabel*       m_pwdLabel;     /* +248 */
    vlColorLabel* m_color;        /* +252 */
    QLineEdit*    m_pwd;          /* +256 */
    QPushButton*  m_ok;           /* +260 */
    QPushButton*  m_cancel;       /* +264 */
};

#endif /* VLEHEIHEZI_H */
