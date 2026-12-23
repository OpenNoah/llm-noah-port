#ifndef VLNOTEEDIT_H
#define VLNOTEEDIT_H

/* VLNoteEdit: a second 注释编辑 (note editor) dialog (vendor TU
 * 0x469040..0x46BBA0, moc code at 0x5B52E0). It is an older or
 * stand-alone variant of vleNoteEdit (vlenoteedit.h). It edits its own
 * copy of the lines and colour instead of a zhu_shi_s record and has
 * no variable combo box. 确定 stores the lines and colour and accepts;
 * an empty text warns 请填入注释。.
 *
 * Dead code: nothing in VLE constructs it. The vendor binary has both
 * ctors (C1/C2 copies at 0x469A5C/0x469EC8 and 0x46A524/0x46B678), but
 * they are missing from its dynamic symbol table, unlike every other
 * function of the class.
 *
 * Object layout (268 B; NK2Dialog ends at +236):
 *   +236 确定  +240 取消 (QPushButton)   +244 the QMultiLineEdit
 *   +248 the colour vlColorLabel   +252 the QGroupBox
 *   +256 QStringList m_lines       +260 QColor m_color
 *
 * Verification: checked against the disassembly only; never run. */

#include "nk2dialog.h"
#include <qstringlist.h>
#include <qcolor.h>

class QGroupBox;
class QMultiLineEdit;
class QPushButton;
class vlColorLabel;

class VLNoteEdit : public NK2Dialog
{
    Q_OBJECT
public:
    VLNoteEdit(const QStringList& lines, const QColor& color,
               QWidget* parent = 0, const char* name = 0);
    VLNoteEdit(QWidget* parent = 0, const char* name = 0);
    ~VLNoteEdit();

public slots:
    void saveData();

private:
    void initUI();

    QPushButton*    m_ok;          /* +236 */
    QPushButton*    m_cancel;      /* +240 */
    QMultiLineEdit* m_edit;        /* +244 */
    vlColorLabel*   m_colorLabel;  /* +248 */
    QGroupBox*      m_group;       /* +252 */
    QStringList     m_lines;       /* +256 */
    QColor          m_color;       /* +260 */
};

#endif /* VLNOTEEDIT_H */
