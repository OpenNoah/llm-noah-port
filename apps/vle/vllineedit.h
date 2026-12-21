#ifndef VLLINEEDIT_H
#define VLLINEEDIT_H

/* VLLineEdit: a numeric NK2LineEdit with the on-screen keypad (vendor
 * TU 0x4C12D0..0x4C2698 plus its moc code at 0x5BFF20). Every instance
 * shares one VLKeyboardPanel, created by the first and deleted with the
 * last; losing focus hides it. Text changes keep at most one 'e' and
 * one '.', and a lone "." becomes "0.". Max length 16; input methods
 * 29/16. Adds no members (NK2LineEdit's size).
 *
 * showKbPanel and recoverTaskBar are empty in the vendor, so nothing
 * ever shows the panel or restores the taskbar state it records.
 * Notes 16 §55. */

#include "nk2lineedit.h"

class VLKeyboardPanel;

class VLLineEdit : public NK2LineEdit
{
    Q_OBJECT
public:
    VLLineEdit(QWidget* parent = 0, const char* name = 0);
    VLLineEdit(const QString& text, QWidget* parent = 0, const char* name = 0);
    VLLineEdit(int value, QWidget* parent = 0, const char* name = 0);   /* unused */
    VLLineEdit(double value, QWidget* parent = 0, const char* name = 0);
    ~VLLineEdit();

    static VLKeyboardPanel* s_pKbPanel;
    static int  s_iKbPanelCount;
    static bool s_bTaskTarVisible;

protected:
    void focusOutEvent(QFocusEvent*);
    void focusInEvent(QFocusEvent*);

private slots:
    void showKbPanel();
    void recoverTaskBar();
    void procTextChanged(const QString&);

private:
    void init();

    /* +204..+223: the vendor object is 224 B (every `new VLLineEdit`
     * allocates 224, sizeof(QLineEdit) is 204) but no vendor code touches
     * these bytes. Their real types are unknown; notes 16 §61. */
    int m_unused[5];
};

#endif /* VLLINEEDIT_H */
