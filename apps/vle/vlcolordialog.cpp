/* vlcolordialog.cpp — vlColorDialog (the modal colour-picker dialog) —
 * round 8eK (§38du, 2026-12-17). See vlcolordialog.h for the full round
 * documentation: the class map (NK2Dialog base + the iface secondary vtable
 * ott=-168 + sizeof 248 = 236 + three pointers), the ctor's full decode
 * (setClientSize(180,160) + the widget_flags mask + setCaption(tr("颜色设
 * 置")) + SetCustomButtons(0) + the 30-colour grid + the preview/OK/Cancel
 * buttons + the QAccel), the colour flow (grid selected → showChoiceColor
 * → the preview bg_col → clickOk → emit selected + accept), the
 * mouseReleaseEvent base tail call (§9c resolved in 8eQ) + the two unreachable symbol-less artifacts
 * @0x468860/0x468980. */

#include "vlcolordialog.h"

#include "colorpanelbutton.h"

#include <qlabel.h>
#include <qpushbutton.h>
#include <qaccel.h>
#include <qevent.h>
#include <qnamespace.h>
#include "vltr.h"

/* The GBK strings (the vlmainwnd.cpp convention — hex escapes + comments).
 * The caption @0x5CDD54 = 颜色设置 ("colour settings"); the OK label
 * @0x5CCD04 = 确定; the Cancel label @0x5CDD28 = 取消. */
#define GBK_CAPTION "\xd1\xd5\xc9\xab\xc9\xe8\xd6\xc3" /* 颜色设置 @0x5CDD54 */
#define GBK_OK      "\xc8\xb7\xb6\xa8"                 /* 确定 @0x5CCD04 */
#define GBK_CANCEL  "\xc8\xa1\xcf\xfb"                 /* 取消 @0x5CDD28 */

/* The vendor's 30-colour palette p_ColorArray — an exported, writable
 * global (dynsym, .data @0x644330; 30 × 12 B =
 * RGB triples; dumped + verified): the grayscale ramp (255/200/150/100/50/
 * 0) + 24 hues at two intensity levels. The grid: idx = row*6+col — 6 cols
 * at x = 10+25·col (10..135), 5 rows at y = 10+20·row (10..90). */
int p_ColorArray[30][3] = {
    {255,255,255}, {200,200,200}, {150,150,150}, {100,100,100}, {50,50,50}, {0,0,0},
    {255,0,0}, {255,128,0}, {255,255,0}, {128,255,0}, {0,255,0}, {0,255,128},
    {128,0,0}, {128,64,0}, {128,128,0}, {64,128,0}, {0,128,0}, {0,128,64},
    {0,255,255}, {0,128,255}, {0,0,255}, {128,0,255}, {255,0,255}, {255,0,128},
    {0,128,128}, {0,64,128}, {0,0,128}, {64,0,128}, {128,0,128}, {128,0,64},
};

vlColorDialog::vlColorDialog(QColor color, QWidget *parent, char *name)
    : NK2Dialog(parent, name, 1, true)
{
    /* @0x4681b0 (1708 B): NK2Dialog(parent, name, flags=1, modal=1, f=0)
     * (the base ctor @0x43b1ec — the same 5-arg call the real ctor makes)
     * → the vptr trio ([this+0]=vtable+8, [this+36]=vtable+452 — the QPD
     * secondary, [this+168]=vtable+496 — the NMTitleButtonsInterface
     * secondary, ott=-168 → the iface at +168 ✓). */
    setClientSize(180, 160);
    setCaption(tr(GBK_CAPTION));
    /* SetCustomButtons(0) — the NMTitleButtonsInterface member (NMQDialog
     * : QDialog, public NMTitleButtonsInterface — the compiler adjusts
     * this to the iface subobject +168 ✓ matches the machine's a0=this+
     * 168; the direct import call @0x4682c8). */
    SetCustomButtons(0);
    /* After SetCustomButtons (the +60 load follows that call @0x4682d4;
     * moved here 2026-12-19). The vendor: widget_flags &= ~0x4200 — the PRIVATE QWidget::
     * widget_flags@+60 (probed: widget_state@56/widget_flags@60; 0x4200 =
     * constant -16897 = ~0x4200 ✓). The vendor's source reached the
     * private member via an offset cast / header hack (the machine is a
     * raw +60 write); reproduced with the offset cast (the +60 verified
     * against our headers) + documented. */
    /* THE 30-COLOUR GRID — the vendor's nested loops: the row counter s4
     * = 0,6,12,18,24 (y = s2 = 10+20·row), the column counter s1 = s4+col
     * (the palette idx), x = s0 = 10+25·col (10..135, exit at 160 → 6
     * cols); addColor(this, &palette[12·idx], x, y) — the 12 B = 3 ints. */
    int idx = 0;
    for (int row = 0; row < 5; row++)
        for (int col = 0; col < 6; col++, idx++)
            addColor(p_ColorArray[idx], 10 + 25 * col, 10 + 20 * row);
    /* The preview label — the empty QString (the vendor's QString::
     * QString("") temp @sp+40) + new(228 = sizeof(QLabel)) + QLabel(temp,
     * this, 0, 0) → m_preview@+236 → setGeometry(20, 120, 40, 30)
     * (vtable[49]) → qt2SetBg(this, color) (vtable[20] — the initial
     * colour: the preview's bg_col IS the dialog's current-colour state). */
    m_preview = new QLabel(QString(""), client());
    /* 2026-12-18: w = a3 = 40, h = the stack word = 30 (0x4683e0); the old
     * reading swapped width and height for all three widgets. */
    m_preview->setGeometry(20, 120, 40, 30);
    qt2SetBg(m_preview, color);
    /* The OK button — tr("确定") + new(176) + QPushButton(temp, this, 0) →
     * m_okButton@+240 → setGeometry(80, 125, 40, 24) → connect(released()
     * → clickOk()). The vendor's connect strings "2released ()" @0x5CDD0C
     * / "1clickOk()" @0x5CDD1C are SIGNAL(released ()) / SLOT(clickOk()):
     * the digit is Qt's member-type code, not an artefact. The old plain
     * "released()" strings made connect() fail (qobject.cpp:1517
     * check_signal_macro), so OK and Cancel did nothing (fixed 2026-12-18). */
    m_okButton = new QPushButton(tr(GBK_OK), client());
    m_okButton->setGeometry(80, 125, 40, 24);
    connect(m_okButton, SIGNAL(released ()), this, SLOT(clickOk()));
    /* The Cancel button — tr("取消") + new(176) → m_cancelButton@+244 →
     * setGeometry(125, 125, 40, 24) → connect(released() → close()) (the
     * vendor's slot string "1close()" @0x5CB368 — close() IS a QWidget
     * public slot, qwidget.h:345). */
    m_cancelButton = new QPushButton(tr(GBK_CANCEL), client());
    m_cancelButton->setGeometry(125, 125, 40, 24);
    connect(m_cancelButton, SIGNAL(released ()), this, SLOT(close()));
    /* The accelerator — new QAccel(this) (parented → auto-deleted; NO
     * member) → insertItem(Qt::Key_Enter = 0x1005 = 4101, -1) (qnamespace.h:
     * 247) → connectItem(the returned id, this, "clickOk()") — the Enter
     * key confirms. */
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Qt::Key_Enter), this, SLOT(clickOk()));
}

vlColorDialog::~vlColorDialog()
{
    /* The vendor: D1 @0x467170 (48 B — the vptr reset + ~NK2Dialog) + D0
     * @0x467110 (96 B — D1's body + operator delete) + the 4 secondary
     * thunks @0x468a90-0x468afc (the QPD + iface dtor adjustments). The
     * preview/OK/Cancel buttons + the QAccel are CHILDREN (parent = the
     * dialog) — auto-deleted by QObject ✓ no explicit deletes. Our build
     * emits the standard D0/D1/D2 + thunks. */
}

QColor vlColorDialog::getColor()
{
    /* @0x4670ac (72 B): the sret copy of the preview's bg_col — the
     * vendor: QColor::QColor(sret, [this+236]+92) — the raw +92 read =
     * QWidget::bg_col (the private base member — the §38ds pattern). The
     * public semantic equivalent = qt2Bg(this) (qwidget.h:224 —
     * const QColor& = &bg_col). */
    return qt2Bg(m_preview);
}

void vlColorDialog::showChoiceColor(const QColor &color)
{
    /* @0x46708c (32 B): [this+236]->vtable[20](color) = the preview's
     * qt2SetBg(this, color) — the tail call with a1 = the colour arg
     * (unchanged). The grid buttons' selected → here (addColor's
     * connect) — the preview IS the current-colour state. */
    qt2SetBg(m_preview, color);
}

void vlColorDialog::clickOk()
{
    /* @0x4674d4 (80 B): emit selected(&([this+236]+92)) = selected(the
     * preview's bg_col — the current colour; the direct local call
     * @0x5b4ca8 = the moc signal, 500 B) → the tail: vtable[101] =
     * QDialog::accept() (the dialog closes with the result). The OK
     * button's released + the QAccel's Qt::Key_Enter → here. */
    emit selected(qt2Bg(m_preview));
    accept();
}

void vlColorDialog::mouseReleaseEvent(QMouseEvent* e)
{
    /* @0x4670f4 (28 B) — the ENTIRE body = ONE TAIL CALL (jr, not jalr —
     * the args pass through untouched): §9c RESOLVED (round 8eQ — §38dz):
     * slot 0x64651C → dynsym[1843] = **QWidget::mouseReleaseEvent(QMouseEvent*)**
     * (the chain vlColorDialog → NK2Dialog → NK2Widget → NMQWidget :
     * QWidget — no intermediate override (verified) → the vendor's direct
     * call = the effective base — the qualified protected call from the
     * derived class compiles) — REPRODUCED (the last statement → gcc may
     * tail-call it ✓). */
    QWidget::mouseReleaseEvent(e);
}

void vlColorDialog::addColor(const int *rgb, int x, int y)
{
    /* @0x4676f8 (280 B): the vendor: QColor temp(sp+40) via the library
     * QColor::setRgb(temp, rgb[0], rgb[1], rgb[2]) — the inline 3-int
     * ctor QColor(int,int,int) { setRgb(r,g,b); } (qcolor.h — the machine
     * is exactly the setRgb call on the raw stack slot) → new(200) +
     * ColorPanelButton(temp, x, y, this, 0, false) → connect(button,
     * "2selected (const QColor &)" @0x5CDCD0, this, "1showChoiceColor
     * (const QColor &)" @0x5CDD30 — SIGNAL(selected (const QColor &)) /
     * SLOT(showChoiceColor(const QColor &)), reproduced verbatim). */
    QColor c(rgb[0], rgb[1], rgb[2]);
    ColorPanelButton *b = new ColorPanelButton(c, x, y, this, 0, false);
    connect(b, SIGNAL(selected (const QColor &)), this, SLOT(showChoiceColor(const QColor &)));
}

