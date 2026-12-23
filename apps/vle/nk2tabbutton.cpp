/* nk2tabbutton.cpp -- NK2TabButton (vendor TU 0x45D180..0x45DF40). The
 * class map is in nk2tabbar.h; see nk2tabbar.cpp for the unit split. */

#include "nk2tabbar.h"
#include <qevent.h>
#include <qpainter.h>
#include <qfont.h>

extern QPixmap nk2LoadPixmap(const QString&);
    /* nk2messagebox.cpp @0x5222f0-family: PICS_PATH + name + ".png" */

NK2TabButton::NK2TabButton(const QString& normal, const QString& clickedName,
                           const QString& gray, QWidget* parent,
                           const char* name)
    : QButton(parent, name, 0)
{
    /* vendor @0x45d27c (1116 B) — round 8al. The QButton base
     * (parent, name, 0 — the flags a3 = 0 @0x45d2d0). The vptr + the
     * second vtable at +36 = _ZTV12NK2TabButton+464 @0x45d2e4-0x45d2f8
     * (the MI quirk — not reproduced). The three QImage default ctors
     * @0x45d2e8-0x45d330 (+172/+176/+180 — QImage = the 4-B pointer
     * in Qt2). The +184 QString null init (the shared_null ref++
     * @0x45d33c-0x45d360, the lazy makeSharedNull @0x45d578).
     * setFocusPolicy(NoFocus=0) via the [0x64735c] slot @0x45d364
     * (probe: QWidget::setFocusPolicy — a direct PLT call — the tab
     * buttons are not focusable). setBackgroundOrigin(1 = ParentOrigin)
     * @0x45d380. Then the per-name loads — the null tests are the
     * operator==(QString, QString()) (the [0x6451bc] slot — the
     * isNull semantics: a GENUINE null skips the load; the literal
     * names from initUI are never null):
     *   clickedName != null → m_imgClicked = nk2LoadPixmap(clickedName)
     *     (0x45d4e0)
     *   normal != null → m_imgNormal = nk2LoadPixmap(normal)
     *     (0x45d52c)
     *   gray ALWAYS → m_imgGray = nk2LoadPixmap(gray) (0x45d464 — the
     *     QImage::operator=(QPixmap const&) @0x45d484, qimage.h:90).
     * The vendor's null-branch empty-temp assignments (0x45d3b0-
     * 0x45d3f8) = the already-default images (no-ops). The exception
     * path 0x45d594+ (the QImage D1 ×3 + QButton D2 + rethrow) — the
     * landing pads, not reproduced. */
    setFocusPolicy(NoFocus);
    setBackgroundOrigin(ParentOrigin);
    /* Ghidra (2026-12-18): a null name assigns an empty QImage. */
    if (clickedName == QString())
        m_imgClicked = QImage();
    else
        m_imgClicked = nk2LoadPixmap(clickedName);
    if (normal == QString())
        m_imgNormal = QImage();
    else
        m_imgNormal = nk2LoadPixmap(normal);
    m_imgGray = nk2LoadPixmap(gray);
}

NK2TabButton::~NK2TabButton()
{
    /* vendor D1 @0x45dbfc (408 B) — round 8ao DECODED: the vtable
     * reset; the QString@184 release (the refcount chain
     * @0x45dc1c-0x45dc54); the QImage D1 ×3 @0x45dc78-0x45dcb0;
     * QButton D2 @0x45dcc0; operator delete @0x45dcd8. ALL
     * automatic in C++ (the members + the base) — the empty body
     * stands. */
}

void NK2TabButton::drawButton(QPainter* p)
{
    /* x = 0, y = 2 (a1 = 0, a2 = 2 at each drawImage; ours had x/y
     * swapped, 2026-12-18) */
    /* vendor @0x45d180 (252 B) — round 8al. The field decodes:
     * [+56]&2 = widget_state & WState_Disabled (qnamespace.h:119 —
     * +56 = widget_state: the QWidget layout winid@52, widget_state@56,
     * widget_flags@60, bitfields@64, fpos@68 — the geometry-round
     * anchor) = **!isEnabled()** (the inline testWState — qwidget.h:673
     * — the exact local bit test); [+164]&4 = the QButton bitfield
     * word (btext@156, bpixmap@160, bitfields@164, d@168 — the
     * toggleTyp:2/buttonDown:1 layout) = **isDown()** (qbutton.h:183 —
     * `return buttonDown`); [img.data+32] = QImageData::bits
     * (qimage.h:200-208: QShared ref@0, w@4, h@8, d@12, ncols@16,
     * nbytes@20, bitordr@24, ctbl@28, **bits@32**) = **!isNull()**
     * (qimage.h:99 — `data->bits == 0` — the exact check). The three
     * drawImage calls: (2, 0, img, 0, 0, -1, -1) — the dx=2 set
     * pre-branch @0x45d1ac, the dy=0 + the x1/y1/w/h stack args
     * @0x45d1ec-0x45d1fc/0x45d24c-0x45d258. The GRAY path is
     * UNCONDITIONAL (no bits check, no base fallback — 0x45d24c →
     * the epilogue); the clicked/normal paths fall back to the TAIL
     * QButton::drawButton on the null image (0x45d240). */
    if (!isEnabled())
        p->drawImage(0, 2, m_imgGray, 0, 0, -1, -1);
    else if (isDown()) {
        if (!m_imgClicked.isNull())
            p->drawImage(0, 2, m_imgClicked, 0, 0, -1, -1);
        else
            QButton::drawButton(p);
    } else {
        if (!m_imgNormal.isNull())
            p->drawImage(0, 2, m_imgNormal, 0, 0, -1, -1);
        else
            QButton::drawButton(p);
    }
}
