#ifndef VLCOLORDIALOG_H
#define VLCOLORDIALOG_H

#include "nk2dialog.h"

#include <qcolor.h>

class QLabel;
class QPushButton;
class QMouseEvent;

/* vlColorDialog — the modal colour-picker dialog of the colour-dialog
 * family (LIVE: the ctor is loaded at vlColorLabel::mouseReleaseEvent
 * @0x466ba8 — stubbed pending this class — + VLEMainWindow::
 * procBackgroundColor @0x51c5c8 — both stack-allocate + exec()).
 *
 * ROUND 8eK (§38du, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (@0x46708c-0x46885C + the moc @0x5b45a8-0x5b52a0 + the vtable @0x63f348,
 * 528 B). **vlColorDialog : NK2Dialog** — the vtable embeds NK2Dialog's
 * titlebar surface (setCaption/hide/keyPressEvent/resizeEvent/closeEvent/
 * the GetButton-* overrides + ButtonClicked + the 5 thunks — all
 * reconstructed §3a/8eF) +
 * the NMTitleButtonsInterface secondary vtable @word 120 (**ott = -168** —
 * the iface subobject at +168 in NMQDialog : QDialog, public
 * NMTitleButtonsInterface) + the QWidget::setGeometry(QRect)/setWState/
 * setWFlags LOCAL trio (the vendor link artifact — behaviourally identical
 * to our libqt imports).
 *
 * sizeof = 248 = NK2Dialog(236 — m_caption@+232, QString = 4 B) + THREE own
 * members: QLabel* m_preview @+236, QPushButton* m_okButton @+240,
 * QPushButton* m_cancelButton @+244.
 *
 * THE DIALOG (the ctor @0x4681b0, 1708 B — fully decoded): NK2Dialog
 * (parent, name, flags=1, modal=1, f=0) → setFixedSize(180, 160) →
 * widget_flags &= ~(WStyle_Minimize|WStyle_ContextHelp) (the vendor's raw
 * write to the PRIVATE widget_flags@+60 — probed; reproduced with the
 * offset cast + documented) → setCaption(tr("颜色设置")) →
 * SetCustomButtons(0) (the iface member — the compiler adjusts this to
 * +168 ✓ matches the machine) → **the 30-colour grid** (the .data palette
 * @0x644330 = 30 RGB triples — 6 cols × 5 rows at x=10+25·col, y=10+
 * 20·row, idx = row·6+col — each a ColorPanelButton via addColor) → the
 * preview QLabel (empty text, (20,120) 30×40, the initial colour) → the
 * OK button tr("确定") ((80,125) 24×40, released → clickOk) → the Cancel
 * button tr("取消") ((125,125) 24×40, released → close) → QAccel(this):
 * Key_Enter (0x1005) → clickOk.
 *
 * THE COLOUR FLOW: a grid button's selected(m_color) → showChoiceColor →
 * the preview's setBackgroundColor (the preview's bg_col IS the dialog's
 * current colour) → clickOk → emit selected(preview bg_col) + accept().
 *
 * §9c RESOLVED (round 8eQ — §38dz): mouseReleaseEvent = ONE tail call —
 * slot 0x64651C → dynsym[1843] = QWidget::mouseReleaseEvent (the chain
 * NK2Dialog → NK2Widget → NMQWidget : QWidget — no intermediate override
 * — the qualified protected call compiles) → REPRODUCED (the body = the
 * base call — the 28-B surface, ours 28 ✓). The two symbol-less
 * functions @0x468860/0x468980 (NK2Dialog base ctor + vtable + a QColor
 * copy from a global GOT entry (0 in the file, bound at load; not NULL) + a
 * stack-dialog ctor/dtor) are UNREACHABLE
 * dead artifacts (no slot, no baked reference, no caller — crash-if-run
 * anyway) — documented, not reconstructed.
 */
class vlColorDialog : public NK2Dialog
{
    Q_OBJECT
public:
    /* @0x4681b0 — QColor BY VALUE (the E-mangled
     * _ZN13vlColorDialogC1E6QColorP7QWidgetPc — the non-trivial-class
     * hidden-pointer ABI §38ds). The initial colour = the preview's
     * background (the dialog's current-colour state lives in the preview
     * widget's bg_col). */
    vlColorDialog(QColor color, QWidget *parent = 0, char *name = 0);
    ~vlColorDialog();

    /* @0x4670ac (72 B) — sret copy of the preview's bg_col (the vendor's
     * raw +92 read — reproduced via the public backgroundColor()
     * accessor, the §38ds pattern). */
    QColor getColor();

protected:
    void mouseReleaseEvent(QMouseEvent *);   /* @0x4670f4 — tail call to QWidget::mouseReleaseEvent */

public slots:
    /* @0x46708c (32 B) — the grid buttons' selected → the preview's
     * setBackgroundColor (the connect: "selected(const QColor&)" →
     * "showChoiceColor(const QColor&)" — addColor @0x467788). */
    void showChoiceColor(const QColor &color);
    /* @0x4674d4 (80 B) — emit selected(preview bg_col) + accept() (the
     * OK button's released + the QAccel's Key_Enter). */
    void clickOk();

signals:
    /* The moc signature string @0x5D36E4 = 'selected(const QColor&)' —
     * the SAME signal signature as ColorPanelButton's + vlColorLabel's
     * dialog connect (the family's shared "2selected (const QColor &)"
     * @0x5CDCD0 string). */
    void selected(const QColor &color);

private:
    /* @0x4676f8 (280 B) — one grid button: QColor c(rgb[0..2]) (the
     * inline 3-int ctor → the library setRgb — matches the machine) +
     * new ColorPanelButton(c, x, y, this, 0, false) + the selected →
     * showChoiceColor connect. */
    void addColor(const int *rgb, int x, int y);

    QLabel      *m_preview;       /* +236 — the colour preview swatch */
    QPushButton *m_okButton;      /* +240 — tr("确定") */
    QPushButton *m_cancelButton;  /* +244 — tr("取消") */
};

#endif /* VLCOLORDIALOG_H */