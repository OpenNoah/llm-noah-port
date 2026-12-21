#ifndef VLPAINTER_H
#define VLPAINTER_H

/* VLPainter — the suite's QPainter subclass: a thin drawing helper with
 * text/rectangle/ellipse/arc convenience methods (the virtuallab suite's
 * 2D canvas API).
 *
 * ROUND 8eE (§38dp, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (@0x462ca0-0x463728). **VLPainter : QPainter** — NO Q_OBJECT, NO own
 * vtable (the vendor emits no _ZTV7VLPainter — every method is NON-virtual),
 * NO data members. The two ctors (@0x4633ec/0x463424) are pure tail-forwards
 * to QPainter() / QPainter(const QPaintDevice*).
 *
 * The +36 secondary vptr question does NOT arise — QPainter is single-
 * inheritance-ish for this purpose (VLPainter adds nothing).
 *
 * IMPLEMENTED (the clean QPainter/QPen/QFont/QFontMetrics/QRect delegations):
 *   setPenWidth(w)   @0x463124 — QPen p(pen()@this+32); p.setWidth(w); setPen(p)
 *   setFontSize(sz)  @0x463650 — QFont f(font()@this+28); f.setPointSize(sz); setFont(f)
 *   TextWidth(s)     @0x463330 — QFontMetrics(font()).width(s, -1)
 *   TextHeight()     @0x4631f8 — QFontMetrics(font()).height()
 *   TextOut(x,y,s)   @0x4632ac — drawText(x, y + TextHeight(), s, -1)  (the
 *                     y+height is the vendor's own — a quirk, reproduced)
 *   Rectangle(x1,y1,x2,y2) @0x46345c — normalize the two corners (swap so
 *                     x1<=x2, y1<=y2), QRect(QPoint,QPoint) [Qt 2.3's QRect
 *                     stores the CORNERS x1,y1,x2,y2 — qrect.h:130-133], then
 *                     drawRect(r.x(), r.y(), r.width()=x2-x1+1, r.height())
 *   Ellipse(x1,y1,x2,y2)   @0x46351c — ditto, drawEllipse
 *
 * The FP arc-geometry trio + vlatan — RECONSTRUCTED (round 8eH, §38dr;
 * reachability CORRECTED post-8eH — see §38dr's correction): Pie/Arc ARE
 * called in the vendor (VLEDraw::Draw_ZLFDJ x2, VLEDraw::Draw_ZLDDJ x2,
 * makeFactImageSymbol, + two symbol-less (VLPainter*, QRect*, QPoint*,
 * QPoint*) wrappers @0x4635dc/0x463728 that have no callers themselves).
 * The original 8eH "dead code" claim was a scanner bug (the GOT-load scan
 * checked lw's rt field instead of its base field). The vendor's
 * dimensional quirks below are live-code quirks, reproduced LITERALLY:
 *   calArc(int,int)  @0x462ca0 (236 B) — low-precision atan2(a2,a1) in
 *                     degrees: a1==0 → 90/0/270 (cardinals); else q = a2/a1
 *                     (INTEGER div), ang = vlatan(q)*180; a1>=0 → ang
 *                     (QUIRK: missing the /pi the a1<0 branch has), a1<0 →
 *                     ang/pi + 180 (the atan2 quadrant fix, in degrees).
 *   Pie(int x8)      @0x462d8c (460 B) — rect normalisation + TWO calArc
 *                     calls (the start + the end angle) → drawPie(x,y,w,h,
 *                     startAngle, span) in 1/16-degree units. QUIRK: the
 *                     center offset is INVERTED vs Arc's (w/2 - minX, added
 *                     to the point — the vendor's copy-paste bug); span =
 *                     (end_deg - startAngle16)*16 (scale mismatch — only
 *                     correct when startAngle == 0).
 *   Arc(int x8)      @0x462f58 (460 B) — the same shape with the CORRECT
 *                     center offset (minX + w/2; the angle = calArc of
 *                     (px - cx, py - cy) — the standard center-to-point
 *                     vector) → drawArc.
 *   vlatan(double)   @0x4620b0 (216 B) — the atan wrapper (sign handling +
 *                     the |x|>1 range reduction) → vlatan2; vlatan2 @0x461ab0
 *                     (1536 B) — the piecewise atan core. Both GLOBAL and
 *                     literal (2026-12-18), including the x_sign global
 *                     (0x647ae0, shared with the vlasin/vltan2 family).
 * The (int) casts in Pie/Arc compile to the vendor's exact codegen: the
 * toolchain's trunc.w.d macro expansion (cfc1 / ori at,v0,3 / xori at,at,2 /
 * ctc1 / cvt.w.d / ctc1) — verified instruction-identical (420 occurrences
 * vendor-wide; our gcc+binutils emit the same sequence for (int)double). */

#include "qt2compat.h"
#include <qstring.h>
#include <qrect.h>
#include <qpoint.h>
#include <qfontmetrics.h>
#include <qpen.h>
#include <qfont.h>

class VLPainter : public QPainter2
{
public:
    VLPainter();                              /* → QPainter() */
    VLPainter(QPaintDevice *d);         /* → QPainter(const QPaintDevice*) */

    /* --- implemented (round 8eE) --- */
    void setPenWidth(int w);
    void setFontSize(int sz);
    int  TextWidth(const QString &s);
    int  TextHeight();
    void TextOut(int x, int y, const QString &s);
    void Rectangle(int x1, int y1, int x2, int y2);
    void Ellipse(int x1, int y1, int x2, int y2);

    /* --- implemented (round 8eH — the FP arc geometry). NOTE (corrected
     * post-8eH): the trio IS reachable in the vendor — Pie is called by
     * VLEDraw::Draw_ZLFDJ (x2), VLEDraw::Draw_ZLDDJ (x2) + a symbol-less
     * wrapper @0x463728; Arc by makeFactImageSymbol + a wrapper @0x4635dc
     * (the wrappers take (VLPainter*, QRect*, QPoint*, QPoint*) and have no
     * callers themselves — refactoring leftovers). The original 8eH note's
     * "dead code" claim was a SCANNER BUG (the GOT-load scan checked the rt
     * field instead of the base field of lw rt,off(gp)) — corrected here +
     * in note §38dr. The vendor's dimensional quirks below are real
     * live-code quirks, reproduced LITERALLY; whether they manifest depends
     * on the caller args (VLEDraw round). --- */
    /* calArc @0x462ca0 — low-precision atan2(a2, a1) in degrees. */
    double calArc(int a1, int a2);
    /* Pie @0x462d8c / Arc @0x462f58 — rect + two points → drawPie/drawArc.
     * NOTE: Pie's center-offset sign is INVERTED vs Arc's (the vendor's
     * copy-paste bug — Arc has the correct geometry); both literal. */
    void   Pie(int x1, int y1, int x2, int y2,
               int px1, int py1, int px2, int py2);
    void   Arc(int x1, int y1, int x2, int y2,
               int px1, int py1, int px2, int py2);
};

/* vlatan (used by calArc) and the rest of the vendor's math library. */
#include "vlmath.h"

#endif /* VLPAINTER_H */