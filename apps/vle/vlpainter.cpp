/* VLPainter — round 8eE (§38dp): the real decode (a QPainter subclass, no
 * Q_OBJECT, no own vtable, no members; the seven clean delegations + the two
 * forwarding ctors; the FP arc-geometry trio stubbed — it needs vlatan).
 * Dead behind the integrity gate. See vlpainter.h + notes/16-vle.md §38dp. */

#include "vlpainter.h"

/* The two ctors are pure tail-forwards to the QPainter ctors (the vendor
 * @0x463424 / @0x4633ec — `jr` to QPainter::QPainter / QPainter::QPainter
 * (const QPaintDevice*) — no members, no extra init). */
VLPainter::VLPainter() : QPainter2()
{
}

VLPainter::VLPainter(QPaintDevice *d) : QPainter2(d)
{
}

/* setPenWidth @0x463124: QPen p(pen()); p.setWidth(w); setPen(p); ~p.
 * (The vendor copies the painter's pen member @this+32, sets the width, and
 * re-sets the pen — preserving the other pen attributes.) */
void VLPainter::setPenWidth(int w)
{
    QPen p(pen());
    p.setWidth(w);
    setPen(p);
}

/* setFontSize @0x463650: QFont f(font()); f.setPointSize(sz); setFont(f); ~f. */
void VLPainter::setFontSize(int sz)
{
    if (sz > 0) {          /* the vendor ignores sizes <= 0 (2026-12-18) */
        QFont f(font());
        qt2SetPointSize(f, sz);
        setFont(f);
    }
}

/* TextWidth @0x463330: QFontMetrics(font()).width(s, -1) (the -1 = the whole
 * string; the vendor: li a2,-1). */
int VLPainter::TextWidth(const QString &s)
{
    QFontMetrics fm(font());
    return fm.horizontalAdvance(s);
}

/* TextHeight @0x4631f8: QFontMetrics(font()).height(). */
int VLPainter::TextHeight()
{
    QFontMetrics fm(font());
    return fm.height();
}

/* TextOut @0x4632ac: drawText(x, y + TextHeight(), s). (The y+height is
 * the vendor's OWN — `addu a2, v0(TextHeight), s1(y)` — a quirk reproduced
 * faithfully; the -1 = the whole-string length.) */
void VLPainter::TextOut(int x, int y, const QString &s)
{
    drawText(x, y + TextHeight(), s);
}

/* Rectangle @0x46345c: normalise the two corners (the vendor swaps so
 * x1<=x2, y1<=y2), build the QRect (Qt 2.3's QRect stores the CORNERS
 * x1,y1,x2,y2 — qrect.h:130-133), then drawRect(x1, y1, x2-x1+1, y2-y1+1)
 * (= r.x(), r.y(), r.width(), r.height() — width()=x2-x1+1, qrect.h). */
void VLPainter::Rectangle(int x1, int y1, int x2, int y2)
{
    int t;
    if (x2 < x1) { t = x1; x1 = x2; x2 = t; }   /* normalise */
    if (y2 < y1) { t = y1; y1 = y2; y2 = t; }
    QRect r(QPoint(x1, y1), QPoint(x2, y2));
    drawRect(r.x(), r.y(), r.width(), r.height());
}

/* Ellipse @0x46351c: ditto, drawEllipse(x1, y1, x2-x1+1, y2-y1+1). */
void VLPainter::Ellipse(int x1, int y1, int x2, int y2)
{
    int t;
    if (x2 < x1) { t = x1; x1 = x2; x2 = t; }   /* normalise */
    if (y2 < y1) { t = y1; y1 = y2; y2 = t; }
    QRect r(QPoint(x1, y1), QPoint(x2, y2));
    drawEllipse(r.x(), r.y(), r.width(), r.height());
}

/* --- the FP arc-geometry trio + vlatan (round 8eH, §38dr) ---
 *
 * REACHABILITY (CORRECTED post-8eH — the original "dead code" claim was a
 * scanner bug: the GOT-load scan checked lw's rt field instead of its base
 * field): the trio IS reachable — Pie is called by VLEDraw::Draw_ZLFDJ
 * (x2), VLEDraw::Draw_ZLDDJ (x2) + a symbol-less wrapper @0x463728; Arc by
 * makeFactImageSymbol + a wrapper @0x4635dc. The wrappers take
 * (VLPainter*, QRect*, QPoint*, QPoint*) — forwarding a0 unchanged and
 * expanding rect+points to the 8 ints — and have no callers themselves
 * (refactoring leftovers; only .eh_frame/.pdr reference them). calArc's
 * only callers are Pie/Arc; vlatan's only caller is calArc; vlatan2's only
 * caller is vlatan. Whether the vendor's dimensional quirks below MANIFEST
 * depends on the caller args (VLEDraw round); the literal form is
 * preserved regardless. Everything is reproduced LITERALLY (quirks + the
 * Pie copy-paste bug included); the gate never executes any of it.
 *
 * vlatan/vlatan2: the vendor's atan pair (both GLOBAL: _Z6vlatand /
 * _Z7vlatan2d). vlatan @0x4620b0 (216 B) = the wrapper: odd-function sign
 * handling (x<0 → store -1 to the shared sign flag, negate x, negate the
 * result) + the |x|>1 range reduction atan(x) = ±(pi/2 - atan(1/x))
 * (constants 1.0 @0x5CD3B0, pi/2 @0x5CD1E8) → calls vlatan2. vlatan2
 * @0x461ab0 (1536 B) = a piecewise/binary-search atan approximation
 * (repeated c.lt.d threshold comparisons over .rodata intervals). The sign
 * flag lives in a shared .bss slot reached via the pointer slot at
 * GOT-0x646704 → 0x647ae0 — shared with the vendor's vlasin/vltan2 trig
 * family (5 slot refs, all inside that family; no other readers) — dead
 * state an implementation artifact of their hand-written odd-function
 * symmetry. (The earlier intent-level libm atan was replaced by the
 * literal approximation on 2026-12-18.) */
/* vlatan/vlatan2 and x_sign now live in vlmath.cpp, the vendor's
 * ../vlpublic/vlmath.cpp TU (np1501 notes 16 §49). */
#include <math.h>

/* calArc @0x462ca0 (236 B) — a low-precision atan2(a2, a1) in degrees
 * (a0/this UNUSED — a pure function). Machine: a1==0 → the cardinal
 * constants (90.0 @0x5CDA40 / 0.0 @0x5CDA38 / 270.0 @0x5CDA48); else
 * q = a2/a1 (INTEGER div — `div rs=a2, rt=a1`, trunc toward zero),
 * ang = vlatan((double)q) * 180.0 (180.0 @0x5CDA50); a1>=0 → return ang;
 * a1<0 → return ang/pi + 180.0 (pi @0x5CD1F0).
 *
 * THE FP QUIRK (reproduced literally): the a1>=0 path returns atan(q)*180
 * — MISSING the /pi the a1<0 path has (radians*180, i.e. degrees*pi, not
 * degrees; calArc(1,1) → 141.37 instead of 45). The a1<0 path IS the
 * correct atan2 quadrant fix in degrees. Dimensionally inconsistent — a
 * vendor bug in live code (reached via Pie/Arc ← VLEDraw etc.). */
double VLPainter::calArc(int a1, int a2)
{
    if (a1 == 0) {
        if (a2 > 0)
            return 90.0;
        if (a2 == 0)
            return 0.0;
        return 270.0;
    }
    int q = a2 / a1;                       /* integer division (a1 != 0) */
    double ang = vlatan((double)q) * 180.0;
    if (a1 >= 0)
        return ang;                        /* the vendor's missing-/pi quirk */
    return ang / M_PI + 180.0;             /* the atan2 quadrant fix, degrees */
}

/* Pie @0x462d8c (460 B, int x8) — the rect (x1,y1)-(x2,y2) normalised to
 * (minX, minY, w, h) [the 8eE Rectangle/Ellipse corner-swap pattern], then
 * TWO calArc calls → QPainter::drawPie(minX, minY, w, h, startAngle, span)
 * in 1/16-degree units (the x16.0 @0x5CDA58 + the cfc1-dance cvt.w.d —
 * the toolchain's trunc.w.d macro, verified instruction-identical to ours).
 *
 * QUIRK 1 (the vendor's copy-paste bug — reproduced literally): the center
 * offset is computed as (w/2 - minX) and ADDED to the point coords, where
 * Arc's (correct) shape is (minX + w/2) SUBTRACTED — so Pie measures the
 * angle from (minX - w/2, minY - h/2) instead of the rect's center.
 * QUIRK 2: span = (int)((end_deg - startAngle16) * 16.0) — a scale
 * mismatch (1/16-degree units subtracted from degrees); correct only when
 * startAngle == 0. Both are live-code vendor bugs (reached via VLEDraw
 * etc. — see the reachability correction above). */
void VLPainter::Pie(int x1, int y1, int x2, int y2,
                    int px1, int py1, int px2, int py2)
{
    int minX = (x1 < x2) ? x1 : x2;
    int minY = (y1 < y2) ? y1 : y2;
    int w = x1 - x2; if (w < 0) w = -w;
    int h = y1 - y2; if (h < 0) h = -h;
    int ox = w/2 - minX;                   /* the vendor's inverted offset */
    int oy = h/2 - minY;
    int startAngle = (int)(calArc(px1 + ox, py1 + oy) * 16.0);
    int span = (int)((calArc(px2 + ox, py2 + oy) - startAngle) * 16.0);
    drawPie(minX, minY, w, h, startAngle, span);
}

/* Arc @0x462f58 (460 B, int x8) — the same shape as Pie with the CORRECT
 * center offset: cx = minX + w/2, cy = minY + h/2, and the angle = calArc
 * of (px - cx, py - cy) — the standard center-to-point vector →
 * QPainter::drawArc (the tail call). Same two quirks as Pie for the span
 * formula; the geometry itself is right (Pie's inversion is the bug). */
void VLPainter::Arc(int x1, int y1, int x2, int y2,
                    int px1, int py1, int px2, int py2)
{
    int minX = (x1 < x2) ? x1 : x2;
    int minY = (y1 < y2) ? y1 : y2;
    int w = x1 - x2; if (w < 0) w = -w;
    int h = y1 - y2; if (h < 0) h = -h;
    int cx = minX + w/2, cy = minY + h/2;
    int startAngle = (int)(calArc(px1 - cx, py1 - cy) * 16.0);
    int span = (int)((calArc(px2 - cx, py2 - cy) - startAngle) * 16.0);
    drawArc(minX, minY, w, h, startAngle, span);
}