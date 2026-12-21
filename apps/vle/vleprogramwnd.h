#ifndef VLEPROGRAMWND_H
#define VLEPROGRAMWND_H

/* VLEProgramWnd: the program editor dialog (程序编辑器), vendor TU
 * 0x4AEFD0..0x4B1C10 plus its moc code at 0x5BCC50. It edits one
 * program of myallcx as text: three combo boxes insert math functions,
 * 功能函数 and statement templates, and the title button inserts a
 * variable name picked with VLEVariantWnd::select.
 *
 * Object layout (280 B; NK2Dialog ends at +236):
 *   +236 the title button 插入变量   +260 the QMultiLineEdit
 *   +240 确定                       +264 the program index
 *   +244 取消                       +268 the error line, or -1
 *   +248/+252/+256 the combos      +272 the QGroupBox around the edit
 *   (math, 功能函数, 常规句型)       +276 the modified flag
 *
 * The slots are all public (the moc's access table holds 2 for each);
 * their order is the moc's. Notes 16 §53. */

#include "nk2dialog.h"

class NK2SkinButton;
class QPushButton;
class QComboBox;
class QMultiLineEdit;
class QGroupBox;

class VLEProgramWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLEProgramWnd(int prog, int line, QWidget* parent = 0, const char* name = 0);
    ~VLEProgramWnd();

    /* Modal runs. error() opens program `prog` with line `line`
     * (0-based) named in the caption; edit() opens it without. Both
     * return exec()'s result. */
    static int error(int prog, int line, QWidget* parent);
    static int edit(int prog, QWidget* parent);

public slots:
    void procOkClicked();
    void procCancelClicked();
    void procAddClicked();
    void procMathSelected(int);
    void procInnerSelected(int);
    void procSentenceSelected(int);

private slots:   /* the vendor moc table gives these two access 0 (private) */
    void procTitleButtonClicked();
    void procTextChanged();

protected:
    void closeEvent(QCloseEvent*);
    void resizeEvent(QResizeEvent*);

private:
    void initUI();
    void initTitleWidgets();
    void loadData();
    void saveData();

    NK2SkinButton*  m_addButton;      /* +236 */
    QPushButton*    m_okButton;       /* +240 */
    QPushButton*    m_cancelButton;   /* +244 */
    QComboBox*      m_mathCombo;      /* +248 */
    QComboBox*      m_innerCombo;     /* +252 */
    QComboBox*      m_sentenceCombo;  /* +256 */
    QMultiLineEdit* m_edit;           /* +260 */
    int             m_prog;           /* +264 */
    int             m_line;           /* +268 */
    QGroupBox*      m_group;          /* +272 */
    int             m_modified;       /* +276 */
};

#endif /* VLEPROGRAMWND_H */
