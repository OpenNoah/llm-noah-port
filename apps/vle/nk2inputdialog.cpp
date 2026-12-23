/* nk2inputdialog.cpp — NK2InputDialog (the input dialog: the caption
 * label + the QWidgetStack of the four input widgets + the 确定/撤销
 * buttons) — round 8eY (§38ei, 2026-12-17). See nk2inputdialog.h for
 * the class map + the full ctor decode. THE §9c RESOLUTIONS (the §38dz
 * GOT→dynsym mapping): the sizeHint/resize pair (slot 0x645214 →
 * dynsym[625] = QDialog::sizeHint() const; slot 0x644e84 → dynsym[397]
 * = QDialog::resize(int,int)) + the icon-copy setIcon (0x646844 →
 * dynsym[2045] = QWidget::setIcon(QPixmap const&) — the 8eS slot). */

#include "nk2inputdialog.h"
#include <qframe.h>
#include <qlabel.h>
#include <qwidgetstack.h>
#include <qspinbox.h>
#include <qcombobox.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qvalidator.h>
#include <qpe/qpeapplication.h>   /* QPEApplication::setInputMethodHint (8at pattern) */
#include <stdlib.h>

/* The unit's file-scope static (2026-12-18), built by its .ctors
 * initialiser 0x445db4: the nk2public picture directory (unused here). */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x647a64 */

#define GBK_OK      "\xc8\xb7\xb6\xa8" /* 确定 @0x5ccd04 */
#define GBK_CANCEL  "\xb3\xb7\xcf\xfa" /* 撤销 @0x5ccd0c */

QPixmap* NK2InputDialog::s_pPixmap;   /* @0x647a60 (.bss — NULL initially) */

NK2InputDialog::NK2InputDialog(const QString& caption, QWidget* parent,
                                const char* name, bool modal, Type type)
    : NK2Dialog(parent, name, 0, modal, 0)   /* @0x44394c — (parent, name,
                                                flags 0, modal, f 0) */
{
    /* @0x443974-0x4439a0: widget_flags &= ~0x4000 (li -16385), stored
     * in the beqz delay slot, so unconditional. Corrected 2026-12-18
     * (was ~0x4001 under the parent guard). */
    clearWFlags(WStyle_ContextHelp);

    /* @0x44399c-0x443a4c + 0x444250-0x444298: Qt 2's QInputDialog icon
     * copy — the parent's icon, else qApp->mainWidget()'s (the
     * mainWidget arm was missing before 2026-12-18). isNull() is the
     * vendor-patched [data+4] test. */
    if (parent && parent->icon() && !parent->icon()->isNull())
        setIcon(*parent->icon());
    else if (qApp->mainWidget() && qApp->mainWidget()->icon() && !qApp->mainWidget()->icon()->isNull())
        setIcon(*qApp->mainWidget()->icon());

    m_hub = new Hub;                       /* @0x443a54 — new(32) */
    m_hub->lineEdit = 0;                   /* only +4/+8/+12 are zeroed @0x443a6c, */
    m_hub->spinBox = 0;                    /* as in Qt's QInputDialog */
    m_hub->comboBox = 0;

    m_hub->frame = new QFrame(this, 0, 0, TRUE);         /* @0x443a7c — new(188), hub+0 */
    setCentralWidget(m_hub->frame);                      /* @0x443acc — NK2Dialog::setCentralWidget @0x439e94 */
    QFrame* frame = m_hub->frame;                        /* @0x443ae0 */

    QVBoxLayout* layout = new QVBoxLayout(frame, 15, 10, 0);  /* @0x443adc — new(88) */
    QLabel* label = new QLabel(caption, frame, 0, 0);         /* @0x443b18 — new(228) */
    layout->addWidget(label, 0, 0);                          /* @0x443b54 */

    /* From here on the widgets are reached through m_hub, as Qt's
     * QInputDialog uses d->X (the vendor reloads [this+236] for each
     * use; 2026-12-19). */
    m_hub->stack = new QWidgetStack(frame, 0);               /* @0x443b70 — new(208), hub+24 */
    layout->addWidget(m_hub->stack, 0, 0);                   /* @0x443bb0 */

    if (s_pPixmap) {
        /* @0x443bcc-0x443c34 */
        frame->setBackgroundPixmap(*s_pPixmap);              /* @0x443bf4 */
        m_hub->stack->setBackgroundOrigin((QWidget::BackgroundOrigin)1); /* @0x443c0c */
        m_hub->stack->setBackgroundPixmap(*s_pPixmap);       /* @0x443c34 */
    }

    m_hub->lineEdit = new QLineEdit(frame, 0);               /* @0x443c44 — new(204), hub+4 */
    m_hub->lineEdit->setDefInputMethods(31, 8);              /* @0x443c84 */
    QPEApplication::setInputMethodHint(this,
                                       (QPEApplication::InputMethodHint)0);
    /* @0x443c9c — a0 = THIS (literal; the hint 0) */
    QFont f(m_hub->lineEdit->font());                        /* @0x443cac */
    f.setPointSize(16);                                      /* @0x443cd4 */
    m_hub->lineEdit->setFont(f);                             /* @0x443d04 */
    m_hub->lineEdit->setFrame(FALSE);                        /* @0x443d2c */
    m_hub->lineEdit->setGeometry(18, 32, 218, 25);           /* @0x443d34-0x443d58 */

    m_hub->spinBox = new QSpinBox(m_hub->stack, 0);                 /* @0x443d64 — new(256) */
    m_hub->comboBox = new QComboBox(FALSE, m_hub->stack, 0);        /* @0x443da4 — new(160) */
    m_hub->editableComboBox = new QComboBox(TRUE, m_hub->stack, 0); /* @0x443dd8 — new(160) */

    QHBoxLayout* hbox = new QHBoxLayout(6, 0);               /* @0x443e14 — new(88) */
    layout->addLayout(hbox, 2);                              /* @0x443e48 */

    m_hub->okButton = new QPushButton(tr(GBK_OK), frame, 0);         /* @0x443e80 — 确定, hub+20 */
    m_hub->okButton->setDefault(TRUE);                               /* @0x443f10 */
    QPushButton* cancel = new QPushButton(tr(GBK_CANCEL), frame, 0); /* @0x443f44 — 撤销 */

    QSize bs(m_hub->okButton->sizeHint());                   /* @0x443fdc */
    if (cancel->sizeHint().width() > bs.width())
        bs.setWidth(cancel->sizeHint().width());             /* sizeHint called again, as in Qt */
    m_hub->okButton->setFixedSize(bs);      /* @0x444044 */
    cancel->setFixedSize(bs);               /* @0x44405c */
    m_hub->okButton->move(246, 32);         /* @0x444084 — QWidget::move(int,int) */
    cancel->hide();                         /* @0x44408c — the literal quirk (hidden — the reject connect stays dead) */
    hbox->addStretch(1);                    /* @0x4440ac */
    layout->addStretch(1);                  /* @0x4440c4 */

    connect(m_hub->lineEdit, SIGNAL(returnPressed()), this, SLOT(tryAccept()));       /* @0x4440f8 */
    connect(m_hub->lineEdit, SIGNAL(textChanged(const QString&)),
            this, SLOT(textChanged(const QString&)));                                 /* @0x444124 */
    connect(m_hub->okButton, SIGNAL(clicked()), this, SLOT(accept()));                /* @0x444148 */
    connect(cancel, SIGNAL(clicked()), this, SLOT(reject()));                         /* @0x444170 */

    /* @0x444180-0x4441c8 (+0x444230): Qt's QMAX(width, 400) — the resize
     * always happens (before 2026-12-18 ours skipped it when the hint was
     * wider than 400). QDialog::sizeHint/resize are the import targets. */
    resize(QMAX(sizeHint().width(), 400), sizeHint().height());

    setType(type);                          /* @0x4441d8 — the direct local call */
}

QLineEdit* NK2InputDialog::lineEdit() const
{
    return m_hub->lineEdit;      /* @0x443240 (20 B) — [[this+236]+4] */
}

QSpinBox* NK2InputDialog::spinBox() const
{
    return m_hub->spinBox;       /* @0x443254 — +8 */
}

QComboBox* NK2InputDialog::comboBox() const
{
    return m_hub->comboBox;      /* @0x443268 — +12 */
}

QComboBox* NK2InputDialog::editableComboBox() const
{
    return m_hub->editableComboBox;   /* @0x44327c — +16 */
}

void NK2InputDialog::setType(Type type)
{
    /* @0x4434c0 (480 B — DECODED COMPLETE): the switch — each type
     * raises its widget on the stack + setFocus (vtable[36]); ALL paths
     * converge at the store @0x443514 (hub+28); the out-of-range types
     * store only. */
    switch (type) {
    case Line:
        m_hub->stack->raiseWidget(m_hub->lineEdit);
        m_hub->lineEdit->setFocus();
        break;
    case Spin:
        m_hub->stack->raiseWidget(m_hub->spinBox);
        m_hub->spinBox->setFocus();
        break;
    case Combo:
        m_hub->stack->raiseWidget(m_hub->comboBox);
        m_hub->comboBox->setFocus();
        break;
    case EditCombo:
        m_hub->stack->raiseWidget(m_hub->editableComboBox);
        m_hub->editableComboBox->setFocus();
        break;
    }
    m_hub->type = type;
}

void NK2InputDialog::tryAccept()
{
    /* @0x4436a0 (188 B): lineEdit->text() into a QString temp —
     * DROPPED (the read-and-drop quirk) — s1 = [temp+12] = len; if
     * (len != 0) → accept() (the vtable[103] tail = QDialog::accept). */
    if (!m_hub->lineEdit->text().isEmpty())
        accept();
}

void NK2InputDialog::textChanged(const QString& text)
{
    /* @0x44375c (432 B): the validator gate — validator() on the
     * lineEdit; WITH: text = lineEdit->text() (the temp — the PARAM is
     * dropped) + cursorPosition → okButton->setEnabled(
     * validate(text, &pos) == Acceptable) (the machine: result^2 < 1 ≡
     * Acceptable-only — QValidator::State: Invalid=0/Intermediate=1/
     * Acceptable=2); WITHOUT (@0x443890): okButton->setEnabled
     * (!param.isEmpty()) — the param IS used on this path. */
    /* Qt 2's QInputDialog::textChanged form (validator() is called twice;
     * the temp dies before setEnabled), without Qt's type != LineEdit
     * test on the else arm. */
    bool on;
    if (m_hub->lineEdit->validator()) {
        QString str = m_hub->lineEdit->text();
        int index = m_hub->lineEdit->cursorPosition();
        on = (m_hub->lineEdit->validator()->validate(str, index) == QValidator::Acceptable);
    } else {
        on = !text.isEmpty();
    }
    m_hub->okButton->setEnabled(on);
}

QString NK2InputDialog::getText(const QString& caption, const QString& text,
                                QLineEdit::EchoMode echoMode,
                                const QString& prefill, bool* ok,
                                QWidget* parent, const char* name)
{
    /* @0x444e4c (904 B), decoded 2026-12-18: Qt 2's
     * QInputDialog::getText with NK2Dialog::exec(TRUE). The dialog is
     * built with the LABEL argument (a2) as its first parameter, modal,
     * Line; the caption goes to setCaption (vptr+120); setText (+424) and
     * setEchoMode (+408) on the line edit; selectAll when the text is not
     * empty; deleting dtor (+4). */
    NK2InputDialog *dlg = new NK2InputDialog(text, parent, name, TRUE, Line);
    dlg->setCaption(caption);
    dlg->lineEdit()->setText(prefill);
    dlg->lineEdit()->setEchoMode(echoMode);
    if (!prefill.isEmpty())
        dlg->lineEdit()->selectAll();

    bool ok_ = FALSE;
    QString result;
    ok_ = dlg->exec(TRUE) == QDialog::Accepted;
    if (ok)
        *ok = ok_;
    if (ok_)
        result = dlg->lineEdit()->text();

    delete dlg;
    return result;
}

NK2InputDialog::~NK2InputDialog()
{
    /* The vendor: D1 @0x4433f8 (100 B) + D0 @0x44337c (124 B) + the
     * QPD/NMQDialog thunks (2×36 + 2×36) — the standard set (the hub
     * + the widgets: the widgets are QObject children (frame/stack);
     * the hub: D1 frees it with a plain operator delete at 0x443420,
     * added 2026-12-18). */
    delete m_hub;
}

/* round 8eY — the .moc include (MOCGROUPS): the 2 slots (tryAccept/
 * textChanged) + no signals → className @0x5afe90 (24 B),
 * staticMetaObject @0x5afea8 (380 B), initMetaObject @0x5b00dc (176 B),
 * metaObject @0x5b04c0 (28 B), tr @0x5b0080 (92 B — the 确定/撤销
 * calls) + metaObjE + s_pPixmap — the identical surface. */
