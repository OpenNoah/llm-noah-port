#ifndef NK2INPUTDIALOG_H
#define NK2INPUTDIALOG_H

#include "nk2dialog.h"
#include <qstring.h>
#include <qlineedit.h>   /* QLineEdit::EchoMode — the getText param */

class QSpinBox;
class QComboBox;
class QWidgetStack;
class QPushButton;
class QFrame;

/* NK2InputDialog — the vendor's input dialog (the caption label + the
 * QWidgetStack of the four input widgets + the 确定/撤销 buttons).
 *
 * ROUND 8eY (§38ei, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (ctor C1 @0x44390c 2944 B, getType-less, setType @0x4434c0 480 B,
 * tryAccept @0x4436a0 188 B, textChanged @0x44375c 432 B, the accessors
 * @0x443240-0x443288 20 B each, getText @0x444e4c 904 B (identical,
 * 2026-12-18), D0 @0x44337c 124 B, D1 @0x4433f8 100 B, the moc
 * @0x5afe90-0x5b04c0, _ZTV @0x63d878 528 B, s_pPixmap @0x647a60).
 *
 * BASE CHAIN: NK2InputDialog : NK2Dialog — the ctor @0x44394c calls
 * NK2Dialog::C2(parent, name, 0, modal, 0) — the ctor's bool param =
 * NK2Dialog's modal; the +168 NMQDialog-iface vptr re-store @0x443998
 * + the +36 QPD (the thunks: 2×+36 + 2×+168 ✓ the NK2Dialog MI).
 * sizeof = 240 (the getText new(240) @0x444e88 — NK2Dialog ends at
 * +236 + the hub pointer).
 *
 * THE HUB (the ctor @0x443a54: new(32) → [this+236]): {+0 QFrame*
 * frame, +4 QLineEdit* lineEdit, +8 QSpinBox* spinBox, +12 QComboBox*
 * comboBox, +16 QComboBox* editableComboBox, +20 QPushButton* okButton,
 * +24 QWidgetStack* stack, +28 int type}. The accessors (all 20 B —
 * const — DECODED COMPLETE) return the hub fields.
 *
 * THE ctor (Qt 2's QInputDialog ctor reshaped; corrected 2026-12-18):
 * NK2Dialog base → clearWFlags(WStyle_ContextHelp) (unconditional) →
 * Qt's icon copy (parent's icon, else qApp->mainWidget()'s) → the hub →
 * new(188) QFrame(this, 0, 0, TRUE) → setCentralWidget(frame)
 * (@0x443acc — NK2Dialog's own) → new(88) QVBoxLayout(frame, 15, 10, 0)
 * → new(228) QLabel(caption, frame, 0, 0) + addWidget → new(208)
 * QWidgetStack(frame, 0) + addWidget → the s_pPixmap-guarded
 * setBackgroundPixmap(frame/stack) + stack->setBackgroundOrigin(1) →
 * new(204) QLineEdit(frame, 0) + setDefInputMethods(31, 8) +
 * QPEApplication::setInputMethodHint(this, 0) + the 16-pt font (its own
 * font — fnt@104) + setFrame(FALSE) (vtable[103]) + setGeometry
 * (18, 32, 218, 25) → new(256) QSpinBox(stack, 0) → new(160)
 * QComboBox(FALSE/TRUE, stack, 0) ×2 → new(88) QHBoxLayout(6, 0) +
 * addLayout(hbox, 2) → new(176) QPushButton(tr("确定"), frame, 0)
 * (hub+20) + ok->setDefault(TRUE) + tr("撤销") → the max-width setFixedSize pair →
 * ok->move(246, 32) (vtable[49] — NOT setGeometry — the 2-arg move!) →
 * cancel->hide() (vtable[42] — literal quirk) → hbox->addStretch(1) +
 * layout->addStretch(1) → the four connects (returnPressed→tryAccept,
 * textChanged(QString&)→textChanged, ok clicked→accept(), cancel
 * clicked→reject()) → resize(QMAX(sizeHint().width(), 400),
 * sizeHint().height()) (QDialog::sizeHint/resize) → setType(type).
 *
 * setType @0x4434c0 (480 B — DECODED COMPLETE): the Type switch
 * (0=Line, 1=Spin, 2=Combo, 3=EditCombo) → QWidgetStack::raiseWidget
 * (hub+24, the widget) + the widget's setFocus (vtable[36]) → store
 * the type at hub+28 (ALL paths converge; out-of-range stores only).
 *
 * tryAccept @0x4436a0 (188 B): lineEdit->text() into a temp (dropped —
 * s1 = len@+12) → if (!empty) accept() (vtable[103] = QDialog::accept).
 *
 * textChanged @0x44375c (432 B): the validator gate — validator() on
 * the lineEdit; WITH: text = lineEdit->text() + cursorPosition →
 * okButton->setEnabled(validate(text, &pos) == Acceptable) (the
 * result^2<1 ≡ Acceptable-only); WITHOUT: okButton->setEnabled
 * (!param.isEmpty()) — the param IS used on this path (the with-
 * validator path drops it).
 *
 * getText @0x444e4c (904 B) — Qt 2's QInputDialog::getText with
 * NK2Dialog::exec(TRUE); s0 is the label argument (a2), which becomes
 * the dialog's first ctor parameter; the caption goes to setCaption.
 * Identical (normalised), 2026-12-18.
 */
class NK2InputDialog : public NK2Dialog
{
    Q_OBJECT
public:
    enum Type { Line, Spin, Combo, EditCombo };   /* 0/1/2/3 — the setType switch */

    NK2InputDialog(const QString& caption, QWidget* parent = 0,
                   const char* name = 0, bool modal = false, Type type = Line);
    ~NK2InputDialog();

    static QPixmap* s_pPixmap;   /* @0x647a60 (.bss 4 B) — the background-pixmap
                                    cache (the ctor's guard — NULL initially) */

    QLineEdit* lineEdit() const;          /* [[this+236]+4] @0x443240 */
    QSpinBox*  spinBox() const;           /* +8  @0x443254 */
    QComboBox* comboBox() const;          /* +12 @0x443268 */
    QComboBox* editableComboBox() const;  /* +16 @0x44327c */

    void setType(Type type);              /* @0x4434c0 */

    static QString getText(const QString& caption, const QString& text,
                           QLineEdit::EchoMode echoMode, const QString& prefill,
                           bool* ok, QWidget* parent = 0,
                           const char* name = 0);
        /* @0x444e4c (904 B) — STUB + blueprint (see the header note) */

private slots:
    void textChanged(const QString&); /* @0x44375c — SLOT("1textChanged(const QString&)") */
    void tryAccept();                 /* @0x4436a0 — SLOT("1tryAccept()") */

private:
    struct Hub {   /* new(32) @+236 — the widget hub */
        QFrame*       frame;            /* +0  — the QFrame container */
        QLineEdit*    lineEdit;         /* +4 */
        QSpinBox*     spinBox;          /* +8 */
        QComboBox*    comboBox;         /* +12 */
        QComboBox*    editableComboBox; /* +16 */
        QPushButton*  okButton;         /* +20 — 确定 */
        QWidgetStack* stack;            /* +24 — the QWidgetStack */
        int           type;             /* +28 — the setType store */
    };
    Hub* m_hub;   /* +236 — the first own member (NK2Dialog ends at +236) */
};

#endif /* NK2INPUTDIALOG_H */