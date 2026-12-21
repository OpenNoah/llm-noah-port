#ifndef VLENOTEEDIT_H
#define VLENOTEEDIT_H

/* vleNoteEdit: the 注释编辑 (note editor) dialog (vendor TU
 * 0x49D980..0x4A05E0 plus its moc code at 0x5BB040). It edits note
 * zhu_shi_s[just_obj_no] (56-byte records): the text lines (the
 * QStringList at +48) and the font colour (+24). The combo box inserts
 * "{variable}" at the cursor. 确定 stores the lines, the size and the
 * colour and accepts; an empty text warns 请填入注释。 instead.
 * VLNoteEdit (vlnoteedit.h) is an unused variant that edits its own
 * copy of the lines and colour.
 *
 * Object layout (260 B; NK2Dialog ends at +236):
 *   +236/+240 确定/取消   +244 the QGroupBox   +248 the QMultiLineEdit
 *   +252 the colour vlColorLabel              +256 the variable QComboBox
 * Notes 16 §66. */

#include "nk2dialog.h"

class QGroupBox;
class QMultiLineEdit;
class QComboBox;
class QPushButton;
class vlColorLabel;

class vleNoteEdit : public NK2Dialog
{
    Q_OBJECT
public:
    vleNoteEdit(QWidget* parent = 0, const char* name = 0);
    ~vleNoteEdit();

    void createData();    /* fill the editor from the note */

public slots:
    void saveData();
    void procVariantSelected(int i);

private:
    QPushButton*    m_ok;       /* +236 */
    QPushButton*    m_cancel;   /* +240 */
    QGroupBox*      m_group;    /* +244 */
    QMultiLineEdit* m_edit;     /* +248 */
    vlColorLabel*   m_color;    /* +252 */
    QComboBox*      m_combo;    /* +256 */
};

#endif /* VLENOTEEDIT_H */
