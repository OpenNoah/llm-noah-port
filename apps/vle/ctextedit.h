#ifndef CTEXTEDIT_H
#define CTEXTEDIT_H

/* CTextEdit — dependency-class skeleton (round 8l): the rich-text
 * display area (VLInstructor's +244 member). The vendor compiles a
 * FULL class into VLE (the Qt rich-text-edit prototype lineage:
 * CRichText/CRichTextFormatter/CRichTextCharFormat + the '2timeout()'/
 * 'qt_resizetimer' machinery — init @0x4e5efc builds the engine).
 *
 * ROUND 8ap ARCHITECTURE CORRECTION — the §35a "vtable corruption"
 * was a PHANTOM (a slot-arithmetic slip): C1 @0x4e6564's raw word =
 * lw v0,-28064(gp) → slot 0x645940 → [slot] = 0x643978 =
 * _ZTV9CTextEdit — the vptr IS the correct vtable (0x643980 = _ZTV+8).
 * The full vtable (vptr 0x643980, app-side entries + the .rel.dyn
 * R_MIPS_REL32 relocations for the library slots):
 *   [0]/[1] ~CTextEdit D1/D0; [4]/[5]/[9] metaObject/className/
 *   initMetaObject — **Q_OBJECT**; [50] setGeometry(QRect) (weak
 *   libqte); [55] heightForWidth; [67] keyPressEvent; [69]/[70]
 *   focusIn/OutEvent; [75] resizeEvent; [77] showEvent; [88]
 *   paletteChange; [93]/[94] setWState/setWFlags (weak); [124]-
 *   [128] the viewport*Event overrides; [130] drawContentsOffset;
 *   **[135] the VIRTUAL setText(QString const&, QString const&)
 *   @0x4ed5dc (1164 B)**; [136] text(); [137] context(); [140]/[141]
 *   the _ZThn36_ thunks (the +36 secondary base — the nk2 MI family).
 *   Slot 34 = QWidget::setFocus (the procEnterLab call — relocation-
 *   resolved round 8ap).
 *
 *   Base = QScrollView (verified: C1 @0x4e6564 (156 B) calls
 *   QScrollView::QScrollView(QWidget*, char const*, uint) via the
 *   [0x6460C4] stub — the flags a3 = 0x800000 (lui a3,0x80) — + the
 *   vtable stores incl. the +36 = _ZTV+568 secondary — then
 *   CTextEdit::init() @0x4e5efc (1640 B): the new engine → [this+192]
 *   (0x4e6000), the QColorGroup ctors/copies + the QColor assigns,
 *   '<p></p>' @0x5cfeb0, the QTimer 'qt_resizetimer' @0x5cfeb8 +
 *   the connects '2timeout()'→'1doResize()' @0x5cfec8 +
 *   '1doAutoScroll()' @0x5cfed4.
 *
 *   The CRichText engine ([this+192], the round-8ap field decode):
 *   +8 QMimeSourceFactory* (mimeSourceFactory @0x4e5920 reads it —
 *   defaultFactory() fallback when 0), +12 the QString text
 *   (text() @0x4e5628 copies it), +20 the QString context (context()
 *   @0x4e55e0), +32 the QColorGroup (paper() @0x4e57d4 =
 *   .brush((ColorRole)9); paperColorGroup() @0x4e5304 returns +32
 *   itself), +68 the int format (setTextFormat @0x4e5374 stores it,
 *   then tails the virtual setText(&richText[+12], &richText[+20])).
 *   setText(QString const&) @0x4e52e0 = the TAIL of the virtual
 *   setText(text, QString()) via [vptr+540] = slot 135.
 *   setMimeSourceFactory @0x4e540c = viewport(); [vp+8] = f; tail
 *   vp->update() — the [vp+8]-vs-+8 mismatch + the 0x4e5450 local
 *   twin ([vp+0] = a1) pending the init/createRichText round.
 *
 *   THE CLUSTER SCALE (the dedicated multi-round project): create-
 *   RichText @0x4e858c (4608 B), doSelection @0x4e97f8 (1852 B),
 *   updateLayout @0x4ea420 (828 B), clearSelection @0x4ea030 (852 B),
 *   selectAll @0x4ea794 (540 B), doAutoScroll @0x4e9f34 (252 B),
 *   heightForWidth @0x4e5988 (380 B), paletteChange @0x4e5494
 *   (136 B), focusInEvent @0x4e5398 (108 B), the two ~CTextEdit
 *   (1016/1036 B) + the CRichTextFormatter/CRichTextCharFormat
 *   engine. The skeleton stands until that round.
 *   sizeof = 196 (initUI's new(196) @0x4ddde0).
 *
 *   setText(QString const&) @0x4e52e0 (36 B).
 *   setTextFormat(Qt::TextFormat) @0x4e5374 (28 B) — initUI calls it
 *       with 1 (RichText).
 *   paperColorGroup() @0x4e5304 (12 B) — the vendor addition.
 *   focusInEvent @0x4e5398 (108 B) / focusOutEvent @0x4e5404 (8 B) /
 *   clipboardChanged @0x4e5390 (8 B) /
 *   setMimeSourceFactory @0x4e540c (68 B) /
 *   paletteChange @0x4e5494 (136 B) /
 *   viewportMouseMoveEvent @0x4e5358 (8 B) /
 *   viewportResizeEvent @0x4e533c (8 B).
 *
 * The CRichText cluster (CRichTextFormatter/CRichTextCharFormat/
 * converRichText @0x4e0ee8 4420 B — the vendor's rich-text engine)
 * is its own round. */

#include <qscrollview.h>
#include <qstring.h>
#include <qbrush.h>
#include <qpalette.h>    /* QColorGroup — the engine's +24/+32 (8 B) */
#include <qcolor.h>      /* QColor — the engine's +40/+48 */
#include <qevent.h>      /* QFocusEvent/QMouseEvent/QResizeEvent — the
                          * empty event overrides */
#include "crichtext.h"   /* CRichText/CTextParagraph/CTextFlow — the
                          * cluster skeleton (round 8ba) */

class QTimer;             /* the +60/+64 resize/autoscroll timers */
/* forward-declared (moc 2.3's grammar chokes on elaborated
 * `class X*` member declarations — use the bare name): */
class QMimeSourceFactory;
class QStyleSheet;

/* The vendor's raw new(124) engine @0x4e5f34 (NO ctor — the +0/+4/+8
 * are left UNINITIALIZED by the vendor, a latent bug masked by the
 * allocator; this struct value-initializes them so richText()'s
 * [engine+4]==0 lazy check works). The field offsets are VERIFIED
 * against init()/the accessors: +4 the lazy CRichText*, +8 the
 * QMimeSourceFactory*, +12 text, +16 a QString (shared_null in
 * init), +20 context, +24/+32 the two QColorGroups (8 B each —
 * QColorGroup = {QBrush* br; QColorGroupPrivate* d}, qpalette.h:50),
 * +40..+123 the opaque tail (the +40-52/+76-80 ints, the +68 format,
 * the +84/96/108 color groups + the -1 sentinels — modeled opaque;
 * the accessors read only +8/+12/+20/+32). */
struct CRichTextEngine
{
    /* no user ctor — Qt's QTextViewData has none; init() sets every
     * field (2026-12-18: the "+0/+4/+8 left uninitialized" reading
     * was wrong — init() zeroes doc_/sheet_/factory_). */
    QStyleSheet*        m_styleSheet; /* +0 — styleSheet() @0x4e5954
                                       * reads it (?: defaultSheet);
                                       * init zeroes it @0x4e60ec */
    CRichText*          m_richText;   /* +4  (lazy — createRichText) */
    QMimeSourceFactory* m_factory;    /* +8 */
    QString             m_text;       /* +12 */
    QString             m_q16;        /* +16 — the parse SOURCE; init
                                       * sets it '<p></p>' @0x4e6118 */
    QString             m_context;    /* +20 */
    QColorGroup         m_cg24;       /* +24 (8 B) */
    QColorGroup         m_paper;      /* +32 (8 B) — paperColorGroup */
    QColor              m_color40;    /* +40 (8 B) — init: Qt::blue
                                       * (@0x4e6050-0x4e6064) */
    QColor              m_color48;    /* +48 (8 B) — init: = m_color40
                                       * (@0x4e606c-0x4e607c) */
    bool                m_flag56;     /* +56 — Qt's linkunderline (bool, not char: a
                                       * char store aliases d) */
    QTimer*             m_timer60;    /* +60 — the 'qt_resizetimer'
                                       * (init @0x4e6280 stores it) */
    QTimer*             m_timer64;    /* +64 — the autoscroll timer
                                       * (init @0x4e62e4 stores it) */
    int                 m_format;     /* +68 — setTextFormat @0x4e5374
                                       * stores it; setText @0x4ed704
                                       * reads it (0=plain, 1=rich,
                                       * 2=auto/sniff). init() DEFAULTS
                                       * IT TO 2 (@0x4e616c) */
    CRichTextFormatter* m_formatter72;/* +72 — **the formatter**
                                       * (named 8dJ — **THE MACHINE
                                       * PROVES IT**: updateLayout
                                       * @0x4ea558-594: new(112) (==
                                       * sizeof(CRichTextFormatter) —
                                       * crFmtSizeChk) + the ctor +
                                       * `sw s1,72(s3)`; doResize
                                       * @0x4ec5f0 reads it as the
                                       * updateLayout `this`;
                                       * updateLayout @0x4ea504-540
                                       * deletes the old one (~D1 +
                                       * operator delete). init
                                       * zeroes it (@0x4e6094). */
    QPoint              m_cachePt76;  /* +76..83 — **the cached
                                       * selection point** (named 8dK
                                       * as the m_cacheX76/Y80 int pair
                                       * — **8dP: the QPoint form** —
                                       * the machine's goTo(&cache76)
                                       * passes +76 as a **QPoint***
                                       * (the QPoint-form slot -31544
                                       * @0x4ec1d0/0x4e9ae0 — the x@76/
                                       * y@80 layout ≡ QPoint) + the
                                       * press store (the same
                                       * contentsY formula — x =
                                       * contentsY()+p.x(), y =
                                       * contentsY()+p.y() @0x4ec198-
                                       * 4ec1ac — **the discarded
                                       * contentsX() @0x4ec168 — the
                                       * doSelection formula bug,
                                       * CONSISTENT**) + doSelection's
                                       * comparison/store. init zeroes
                                       * it (0x4e5ff8/ffc). */
    CQtTriple           m_anchorA84;  /* +84..95 — **anchor A** (named
                                       * 8dK — **THE SOURCE PROVES IT**:
                                       * doSelection compares
                                       * it1.position() < A via
                                       * operator<(CQtTriple,CQtTriple)
                                       * @0x4e9a48-5c (a1 = engine+84)
                                       * + the C ← A copy @0x4e9aa4-98
                                       * + the B ← A rotation
                                       * @0x4e9d84-4e9da0). The init's
                                       * nine -1 words ≡ the three
                                       * CQtTriple default ctors
                                       * ({-1,-1,-1}). */
    CQtTriple           m_anchorB96;  /* +96..107 — **anchor B** (the
                                       * position() != B gate
                                       * @0x4e98f8-4e990c (a1 =
                                       * engine+96) + the position save
                                       * @0x4e9a9c-4e9aa0). */
    CQtTriple           m_anchorC108; /* +108..119 — **anchor C** (the
                                       * position() != C gate
                                       * @0x4e9a10-24 (a1 =
                                       * engine+108) + the A → C copy
                                       * @0x4e9aa4-98). The former
                                       * m_sent84[9]. */
    /* +120: Qt's QTextViewData bitfields (2026-12-18) */
    uint selection :1;
    uint dirty :1;
    uint dragselection :1;
    uint ownpalette : 1;
                                      /* (was int m_flag120) the flag word: init's
                                       * choreography |= 2, &= ~1,
                                       * &= ~5, &= ~9 (@0x4e6170-
                                       * 0x4e61c0); setText clears
                                       * bit 0 (@0x4ed6ac); showEvent
                                       * gates on bit 1; paletteChange
                                       * gates on bit 3 */
};                                  /* sizeof == 124 */

/* ---- round 8dL — THE CTextEdit GAP INVENTORY (the vendor-vs-
 * skeleton symbol diff — 10 functions in the vendor, MISSING here):
 * keyPressEvent(QKeyEvent*) / setTextFormat(Qt::TextFormat) (the
 * 8dL signature fix — the body exists) / clearSelection() @0x4ea030
 * (852 B) / clipboardChanged() (the vendor exports T — the skeleton's
 * inline {} emits none) / drawContentsOffset(QPainter*, int x6) —
 * **the DRAW entry** / viewportMousePressEvent @0x4ec100 /
 * viewportMouseReleaseEvent @0x4ea384 / copy() / paper() / selectAll
 * @0x4ea794 (540 B). The 8dL state: the signature fixed + the
 * inventory documented; the 9 remaining implementations = the future
 * CTextEdit event/draw cluster rounds. The weak-symbol matches
 * (focusOutEvent/viewportResizeEvent/viewportMouseMoveEvent — the
 * skeleton's inline {}s emit W, the vendor T — behavior-equivalent
 * empties. **THE 8dM VERIFICATION**: all four ARE empty on the
 * vendor (viewportResizeEvent @0x4e533c / viewportMouseMoveEvent
 * @0x4e5358 / clipboardChanged @0x4e5390 / focusOutEvent @0x4e5404 —
 * each `jr ra; nop` 8 B — the 8?? "EMPTY event overrides" comment
 * CONFIRMED; the 8dL-era "REAL calls" suspicion was a RANGE-DUMP
 * BLEED — the calls (QColorGroup::= etc.) belong to the LOCAL helper
 * functions interleaved in the gaps: **@0x4e5344: engine = [a0+192];
 * return [engine+120] & 1 — the flag120 bit-0 (selection-active)
 * reader — the doSelection companion (local, NOT dynsym-exported)**
 * and @0x4e5360+ (the QColorGroup::= family — local). The symbol-
 * type diff (W vs T) is cosmetic — the vtable behavior matches).
 *
 * **ROUND 8dN UPDATES**: paper() **FIXED** (the const REMOVED — the
 * vendor _ZN9CTextEdit5paperEv NON-const — the 8?? const form was a
 * MISMATCH — the decl+def fixed, the body unchanged — the tail
 * (engine+32).brush(Base=9) — the 8dL list shrinks to 8).
 * **drawContentsOffset @0x4ec6f4 — THE PARTIAL DECODE (the 950-inst
 * region; the function = 0x4ec6f4..~0x4ecc64 + the 4ecc68 entry-sync
 * block; the LOCAL helpers follow at 0x4eccd0+ — the range-dump
 * bleed pattern again)**:
 *   - THE ARG MAPPING: a0 = this (s5), a1 = **the painter** (s3 —
 *     the fillRect a0 leg @0x4ecd24), a2 = ox ([sp+312]), a3 = oy
 *     ([sp+316]), the stack args cx/cy/cw/ch (the s8/s4/s7 + the
 *     [sp+328] reads — the frame shuffle).
 *   - THE ENTRY GATE (@0x4ec73c-758): **flag120 & 8** (bit 3 — the
 *     beqz → 4ecc68): bit 3 set → SKIP the sync (the manual-paper
 *     protection); clear → 4ecc68: **QColorGroup::operator==
 *     (engine+24 = m_cg24, engine+32 = m_paper)** (@0x4ecc68-74 —
 *     a0 = engine, a1 = engine+32); if EQUAL → the prep @4ec760;
 *     else **m_cg24 = this->colorGroup(); m_paper = m_cg24**
 *     (@0x4ecc84-4eccc0 — the two QColorGroup::operator= legs) →
 *     the prep @4ec760. BOTH paths reach the prep.
 *   - THE PREP (@0x4ec760-4ec82c): paper() + **the TWO QColor copy
 *     ctors of engine->m_color48** (@0x4ec778/4ec798 — the +48 member
 *     — the copies @sp+60/@sp+100) + **s1 = [engine+56] = m_flag56
 *     → [sp+108] (the byte)** + the ox/oy stores ([sp+112]/[sp+116])
 *     + **the flag120 & 1 gate (@0x4ec7e4-7f0 — the selection-active
 *     bit — the doSelection companion!)**: if set → **the anchors
 *     B+C stack save** ([sp+120..140] ← engine+96..119 — the 8dK
 *     m_anchorB96/C108 pair!); → v0 = sp+56 (the common).
 *   - THE QRegion (@0x4ec83c): QRegion(sp+56, cx-ox?, cy-oy?, ..., 0)
 *     (the subu legs — the arg mapping TBD) + richText() + **the
 *     CRichTextFormatter ctor @sp+144** (the STACK formatter — the
 *     8bl doLayout pattern) + **richText()->getParBefore(cy?)**
 *     (@0x4ec8ac — _ZNK9CRichText12getParBeforeEi) + **the formatter
 *     gotoParagraph(painter, getParBefore-result)** (@0x4ec8c8) +
 *     **QPainter::fontMetrics()** (@0x4ec8e4 — the sp+68 QFontMetrics
 *     SRET — the [sp+260] store) + ... the draw loop (TBD).
 *   - **THE EARLY EXIT @0x4ecd00-4ecd34**: visibleWidth()/
 *     visibleHeight() + paper() + **QPainter::fillRect(0, 0, vw, vh,
 *     paper)** (the paper-colored background fill — a3 = s2 = vw??
 *     the arg legs TBD) → b 4ecbd4 (the loop entry?).
 * **ROUND 8dU — THE COMPLETE DECODE (the implementation blueprint —
 * the function is NOT declared/defined in the skeleton yet — the vtable
 * slot [130] = the QScrollView base — the IMPLEMENTATION = a future
 * round; this blueprint makes it mechanical)**:
 *
 * **THE o32 STACK-ARG CONVENTION (THE KEY — verified empirically:
 * the gcc 4.1.2 test — callee(int,int,int,int,int,int) reads p3 from
 * [sp+16] + the caller writes [sp+16] — **the FIRST stack arg is at
 * [entry_sp+16]**, NOT [entry_sp+4]): the args = a0 = this (s5),
 * a1 = the painter (s3), a2 = ox ([sp+312]), a3 = oy ([sp+316]),
 * **cx = s8 = [sp+320], cy = s4 = [sp+324], cw = [sp+328],
 * ch = s7 = [sp+332]** — the clip rect (cx,cy,cw,ch) passes through
 * to drawLine/drawFloatingItems VERBATIM.
 *
 * **THE [sp+228] MYSTERY SOLVED**: NEVER WRITTEN in the function —
 * **[sp+228] = formatter+84 = m_yQuery84 accessed via the FRAME
 * OFFSET** (the formatter object lives at sp+144 — 144+84 = 228 —
 * the compiler's direct-member-access shortcut!) — the gates are
 * SEMANTIC: exit when (cy+ch < formatter.y) = the clip bottom above
 * the current line y; draw the paragraph when (cy < y +
 * par->m_height100).
 *
 * THE STRUCTURE:
 *   1. ENTRY/SYNC (the 8dN block): flag120&8 → the m_cg24/m_paper
 *      operator== sync → the prep.
 *   2. THE PREP (@0x4ec760): **paper() — the result DISCARDED** (yet
 *      another vendor artifact — the 4th discarded call!) + **the TWO
 *      QColor copy ctors of engine->m_color48** (copy1 @sp+60,
 *      copy2 @sp+100 — [sp+96] = &copy1) + m_flag56 → [sp+108] +
 *      ox/oy → [sp+112]/[sp+116] + **the flag120&1 gate → the anchors
 *      B+C → [sp+120..140]**.
 *   3. **THE CTextOptions @sp+96** (sizeof 48 — the 8dC model):
 *      paper@0 = **&QColor copy1** (the m_color48 copy), linkColor@4
 *      = **QColor copy2** (by value), linkUnderline@12 = m_flag56
 *      (byte), offsetx@16 = ox, offsety@20 = oy, selstart@24 =
 *      **anchorB96**, selend@36 = **anchorC108** (the selection rect
 *      for the drawLine selection rendering!) — **the field types
 *      (paper = QColor*?) need the 8dC CTextOptions verification at
 *      implementation time**.
 *   4. **THE QRegion @sp+56** = QRegion(**cx-ox, cy-oy, cw, ch, 0**)
 *      (@0x4ec83c — the subu legs — the clip in OFFSET coords) +
 *      [sp+256] = &QRegion.
 *   5. **THE FORMATTER** @sp+144 = CRichTextFormatter(*richText()) +
 *      **getParBefore(cy)** (@0x4ec8ac — a1 = s4 = cy) +
 *      **gotoParagraph(p, getParBefore-result)** + **QPainter::
 *      fontMetrics()** (SRET @sp+68; [sp+260] = &fm — the ~QFontMetrics
 *      @0x4ecbf0 — hmm: the fm USE in the loop = TBD/pending).
 *   6. **THE PARAGRAPH LOOP** (@0x4ec8fc): s0 = formatter.m_rt0
 *      ([sp+144] — @0x4ec8e8); !s0 → the exit; **the gate (cy+ch <
 *      formatter.y) → the exit**; s6 = &CTextOptions (sp+96);
 *      @0x4ec950: **if (par->m_flag104) updateLayout(p, cy+ch)**
 *      (@0x4ec950-96c — the dirty-flag branch); **gotoParagraph(p,
 *      par)**; THE LINE LOOP (@0x4eca20): makeLineLayout(p) +
 *      geom = lineGeometry() (@sp+80) + **the gates: (cy < geom.h)
 *      && (geom.y < cy+ch)** (@0x4eca48-68 — **gate 1 = (cy < m_x48)
 *      — NOT (cy < geom.y+geom.h) — the anomaly — LITERAL**) →
 *      @0x4ec9b4: **drawLine(p, ox, oy, cx, cy, cw, ch, QRegion&,
 *      paperColorGroup(), CTextOptions&)** (the 10-arg form — the
 *      stack args [sp+16..40] = cx/cy/cw/ch/&QRegion/&cg/&options)
 *      → **gotoNextLine(p)** (@0x4eca04 — true → the next line;
 *      false → nextInDocument @0x4ec920 → s0 = next → the gates →
 *      the next paragraph or the exit).
 *   7. **THE EXIT** (@0x4eca78): **selstart ← selend** ([sp+132..140]
 *      → [sp+120..128] — the CTextOptions field copy);
 *      flow = richText()->flow(); **flow->drawFloatingItems(p, ox, oy,
 *      cx, cy, cw, ch, QRegion&, paperColorGroup(), CTextOptions&)**
 *      (@0x4ecaf8 — the 8dC flow method!); **painter->setClipRegion
 *      (QRegion&)** (@0x4ecb14); **THE BACKGROUND**: paper() → the
 *      brush → [[brush+0]+16] = the pixmap handle (@0x4ecb40-48 —
 *      the QBrush layout mapping pending) — **if (pixmap)
 *      drawTiledPixmap(p, 0, 0, visibleWidth(), visibleHeight(),
 *      pixmap, ox, oy)** (@0x4ecb58-4ebd0 — the 2nd paper() call +
 *      the a3 = visibleWidth + [sp+16] = visibleHeight + [sp+20] =
 *      pixmap + [sp+24]/[sp+28] = ox/oy) **else fillRect(p, 0, 0,
 *      visibleWidth(), visibleHeight(), paper())** (@0x4eccd0-4ecd34);
 *      **painter->setClipping(FALSE)** (@0x4ecbd8); ~QFontMetrics
 *      ([sp+260]); ~CRichTextFormatter (s1 = sp+144); ~QRegion
 *      ([sp+256]) (@0x4ecc20); the epilogue (@0x4ecc38).
 *   8. THE SYNC BLOCK (@0x4ecc68 — the 8dN block) + THE EARLY-EXIT
 *      LEGS (@0x4ecd00 — the fillRect path → b 4ecbd4 — the setClipping
 *      tail).
 * **WHY STILL A STUB**: the CTextOptions field types (paper = QColor*
 * vs the 8dC QBrush* model), the QBrush pixmap extraction
 * ([[brush+0]+16] — the layout mapping), the fontMetrics in-loop use
 * (TBD), + the drawLine CTextOptions consumption (the selection
 * rendering — the 8dD drawLine skeleton) — the implementation = the
 * future round (the blueprint above = the map). ---- */
class CTextEdit : public QScrollView
{
    Q_OBJECT
public:
    CTextEdit(QWidget* parent = 0, const char* name = 0);
        /* vendor @0x4e6564 (156 B): QScrollView(parent, name,
         * 0x800000) + init() — round 8ax */
    ~CTextEdit();

    void setText(const QString& text);
        /* vendor @0x4e52e0 (36 B): the TAIL of the virtual
         * setText(text, QString()) via vtable slot 135 — the
         * context arg = [0x6451bc] = &QString() (GOT slot,
         * runtime-verified: resolves to libqte QString()
         * @0x5432d4) — implemented (round 8ba) */
    virtual void setText(const QString& text, const QString& context);
        /* vendor @0x4ed5dc (1164 B) — vtable slot 135 ([vptr+540],
         * statically linked 0x643b9c = 0x4ed5dc) — implemented
         * (round 8ba): the old rich-text teardown, the +120 bit-0
         * clear, text/context stores, the source-string selection
         * ('<p></p>' / mightBeRichText / convertFromPlainText), the
         * common layout tail */
    void setTextFormat(Qt::TextFormat fmt);
        /* round 8dL — SIGNATURE FIXED: int ' ' **Qt::TextFormat**
         * (the vendor mangles _ZN9CTextEdit13setTextFormat
         * **EN2Qt10TextFormatE** — the 8?? (int) form was a
         * mangled-name MISMATCH; the body unchanged — the enum is
         * int-sized and m_engine->m_format stays int). */
        /* vendor @0x4e5374 (28 B): [engine+68] = fmt then the TAIL
         * the virtual setText(&text, &context) — implemented (8ba) */
    QStyleSheet* styleSheet() const;
        /* vendor @0x4e5954 (52 B): engine+0 ?: QStyleSheet::
         * defaultSheet() (tail) — implemented (round 8ba) */
    CRichText* richText() const;
        /* vendor @0x4e978c (108 B): if (!engine+4) createRichText();
         * return engine+4 — implemented (round 8ba) */
    void setPaper(const QBrush& b);
        /* vendor @0x4e5854 (204 B) — engine+24 AND engine+32
         * .setBrush(role, b) + the viewport repaint — future round */
    virtual QString text() const;      /* virtual in the vendor (vtable +552; 2026-12-18) */
        /* vendor @0x4e5628 (72 B) — returns engine->m_text (+12) */
    virtual QString context() const;   /* virtual in the vendor (vtable +556) */
        /* vendor @0x4e55e0 (72 B) — returns engine->m_context (+20) */
    const QColorGroup& paperColorGroup() const;
        /* vendor @0x4e5304 (12 B) — returns engine+32 */
    const QBrush& paper();   /* returns a reference, as in Qt (vendor 32 B) */
        /* round 8dN — SIGNATURE FIXED: const REMOVED (the vendor
         * mangles _ZN9CTextEdit5paperEv — **NON-const** — the 8??
         * const form was a mangled-name MISMATCH; paperColorGroup()
         * stays const (the vendor _ZNK...15paperColorGroupEv ✓)).
         * The body unchanged (the tail (engine+32).brush(Base=9)). */
        /* vendor @0x4e57d4 (32 B) — engine+32 .brush(Base=9) */
    QMimeSourceFactory* mimeSourceFactory() const;
        /* vendor @0x4e5920 (52 B) — engine->m_factory (+8) ?:
         * QMimeSourceFactory::defaultFactory() */
    void setMimeSourceFactory(QMimeSourceFactory* f);
        /* vendor @0x4e540c (68 B) — [engine+8] = f + viewport->
         * update() — the 8ax "[vp+8] mismatch" was a DELAY-SLOT
         * MISREAD (round 8bi) */
    int heightForWidth(int width) const;
        /* vendor @0x4e5988 (380 B) — public (QWidget:371), const
         * (slot 55) — FULLY DECODED (round 8bj): the STACK-local
         * CRichText (margin 8 hardwired) + doLayout(NULL, width) +
         * return rt+100 (the m_height100 field) */

protected:
    void init();
        /* vendor @0x4e5efc (1640 B) — rounds 8ax/8az/8ba/8bc: FULLY
         * DECODED — the engine new + the field init + the color-group
         * init (eng+24 = pal.data->active; eng+32 = eng+24) + the
         * QColor legs (Qt::blue) + the +56 flag + setKeyCompression +
         * the scroll-bar modes + '<p></p>' + the format=2 default +
         * the flag120 choreography + the viewport config
         * (setBackgroundMode(PaletteBase)/setFocusProxy/
         * setFocusPolicy) + the two 'qt_resizetimer' QTimer connects. */
    void createRichText();
        /* vendor @0x4e858c (4608 B): Qt 2.3's
         * QTextView::createRichText; fdiff-identical (see the cpp). */
    void updateLayout();
        /* vendor @0x4ea420 (828 B) — the layout driver (the
         * CRichTextFormatter machinery) — round 8dJ, IMPLEMENTED
         * (the full decode in the cpp: the [this+56]&4 gate ' ' the
         * flag120 |= 2 deferral (the showEvent @0x4ea75c consumer —
         * 8bb), the formatter create/delete, the ymax = contentsY +
         * viewportSize(cH,cH).h + 1 double pass, the flow->
         * initialize + resizeContents(QMAX) + the timer60 re-arm +
         * the flag120 &= ~2 tail). */
    /* selectAll() — declared under public slots (moc, 2026-12-18) */
        /* vendor @0x4ea794 (380 B / 95 inst — the 0x4ea794..0x4ea90c
         * extent; the 0x4ea9b0+ locals follow), _ZN9CTextEdit9
         * selectAllEv) — round 8dT, IMPLEMENTED (the trivial decode
         * in the cpp: **B ← it.position() (the doc start) + the
         * while (it.right(FALSE)) walk to the end + C ← the final
         * position + viewport()->update() + flag120 |= 1** — A
         * UNTOUCHED (the stale value survives — literal); the
         * teardown = the automatic dtor (QGList::clear via
         * [0x644d9c] = the inlined ~QList). */
    QString selectedText() const;
        /* vendor @0x4eb2d8 (~2240 B region, _ZNK9CTextEdit12
         * selectedTextEv — const, returns QString by SRET) — round
         * 8dR, IMPLEMENTED (the full decode in the cpp: the
         * flag120&1 gate + goTo(anchorB) + **the B==C same-element
         * special case (text.mid(B.c, C.c-B.c))** + the general walk
         * (mid = text().mid(B.c); the while pos<C loop: the 80-char
         * cap with the paragraph-style whiteSpaceMode() == 0 →
         * result += '\n' + acc=0; **the 2-byte append scan
         * (u0.high==0 && u1.low=='\n' → acc=0)**; result += mid;
         * acc += len) + the advance (right(FALSE) + the paragraph-
         * change '\n' + acc=0 + mid = text() + **the C-reached
         * mid.left(C.c) truncation**)). The iterator teardown = the
         * automatic dtor (QGList::clear via [0x644d9c]). */
    /* copy() — declared under public slots (moc, 2026-12-18) */
        /* vendor @0x4ebb98 (820 B, _ZN9CTextEdit4copyEv) — round
         * 8dR, IMPLEMENTED (selectedText → **the NBSP→space QRegExp
         * replace** → QApplication::clipboard()->setText — the full
         * decode in the cpp). */
    void clearSelection();
        /* vendor @0x4ea030 (852 B, _ZN9CTextEdit14clearSelectionEv) —
         * round 8dO, IMPLEMENTED (the full decode in the cpp: the
         * flag120&1 gate + &= ~1 + the iterator goTo(anchorC)/
         * lineGeometry + goTo(anchorB)/lineGeometry + the
         * g1.h-g2.y vs visibleHeight decision: the scroll path
         * (walk B→C while pos < anchorC with right(TRUE) + the
         * unite accumulation + updateContents(g3)) vs viewport()->
         * update()). The iterator teardown (QGList::clear via
         * [0x644d9c], the inlined ~QList) = the automatic
         * destructor. */
    void doSelection(const QPoint&);
        /* vendor @0x4e97f8 (1852 B — _ZN9CTextEdit11doSelection
         * ERK6QPoint) — round 8dS, IMPLEMENTED (the 8dK decode
         * realized — the full doc in the cpp: the formula bug + the
         * discarded contentsX LITERAL, the flag120 |= 1, the
         * pos!=B/!=C gates + the pos<A branch (B←pos, C←A) vs the
         * 4e9d84 rotation (B←A, C.a/C.c←pos — C.b STALE), the walk
         * (it2.goTo(&cache) + the two unite loops + the cache store +
         * repaintContents), the edge checks (point.y) + **the s1-
         * CLOBBER quirk: the walk path ALWAYS timer64->start(100)** —
         * the automatic dtors = the vendor's teardowns (QGList::clear
         * via [0x644d9c]) — originally: STUB (round 8dJ
         * — the selection cluster PENDING; declared for the doAutoScroll
         * call — the 1852 B
         * decode is a future round). */

    /* the EMPTY event overrides (@0x4e533c-0x4e5404 — each just
     * `jr ra`): the vendor SUPPRESSES the QScrollView/QWidget base
     * behavior (a quirk — reproduced so the vtable matches). */
    void focusOutEvent(QFocusEvent*);
    /* clipboardChanged() — a private slot (moc, 2026-12-18) */
        /* round 8dU — MOVED OUT-OF-LINE: the vendor exports the T
         * symbol (the 8 B `jr ra; nop` empty — @0x4e5390) — the
         * skeleton's inline {} emitted NO symbol — the out-of-line
         * empty def in the cpp matches (_ZN9CTextEdit16clipboard
         * ChangedEv — the vtable behavior identical either way). */
    void viewportMouseMoveEvent(QMouseEvent*);
    void viewportResizeEvent(QResizeEvent*);

    void drawContentsOffset(QPainter* p, int ox, int oy,
                            int cx, int cy, int cw, int ch);
        /* vendor @0x4ec6f4 (~1344 inst incl. the out-of-line blocks —
         * the vtable slot [130]) — round 8dV, IMPLEMENTED (**THE
         * 8dU BLUEPRINT REALIZED** — the full doc in the cpp: the
         * o32 [entry_sp+16] arg convention, [sp+228] =
         * fmt.m_yQuery84 via the frame offset, the CTextOptions prep
         * (linkColor = m_color48, linkUnderline = m_flag56, offsets =
         * ox/oy, selstart/selend = the anchors B+C under flag120&1,
         * **paper = m_color48.pix — the copy-ctor v0 artifact — the
         * skeleton's paper = 0 ≡ (pix lazily 0 — documented)**), the
         * QRegion(cx-ox, cy-oy, cw, ch), the stack formatter +
         * getParBefore(cy), the paragraph/line loops (the m_flag104
         * → updateLayout(p, cy+ch) branch + the (cy < geom.height())
         * anomaly gate + drawLine 10-arg + gotoNextLine), the exit
         * (selstart ← selend + drawFloatingItems + setClipRegion +
         * the drawTiledPixmap/fillRect background + setClipping
         * (FALSE)) — the fmt/fontMetrics dead construction kept
         * literal. */
    void keyPressEvent(QKeyEvent*);
        /* vendor @0x4ebecc (564 B, _ZN9CTextEdit13keyPressEvent
         * EP9QKeyEvent) — round 8dQ, IMPLEMENTED (the full decode in
         * the cpp: the key dispatch — Home/End → setContentsPos
         * (vtable slot 117 = QScrollView::setContentsPos — the
         * 0x643b54 reloc; End's dead subtraction ≡ (0,0) — the vendor
         * bug), Left/Up/Right/Down → scrollBy(±10), Prior →
         * scrollBy(0, -visibleHeight()), 'C'+Ctrl → copy(), Key_F16
         * (0x103F) → copy(); **PageDown (0x1017) NOT handled** — the
         * quirk; the fallthrough = the raw [ev+20] &= ~0x100 write
         * (the QKeyEvent state region — accpt/ignore intent vs
         * padding no-op — layout-dependent)). */
    void viewportMousePressEvent(QMouseEvent*);
        /* vendor @0x4ec100 (808 B, _ZN9CTextEdit23viewportMouse
         * PressEventEP11QMouseEvent) — round 8dP, IMPLEMENTED (the
         * full decode in the cpp: the LeftButton gate + **the cache
         * point store (the doSelection formula — contentsX DISCARDED)**
         * + it.goTo(&cache) + the flag120&1 branch: the ACTIVE path's
         * [B, C) range check (operator>=/operator< — the CQtTriple
         * operators) + the goTo-within condition → **the selection
         * PRESERVED** (teardown + return); else **clearSelection() +
         * the anchor reset (A ← pos; B ← A; C ← A; flag120 |= 4 —
         * the 8dO bit-2 suppressor SETTER)**). */
    void viewportMouseReleaseEvent(QMouseEvent*);
        /* vendor @0x4ea384 (156 B, _ZN9CTextEdit25viewportMouse
         * ReleaseEventEP11QMouseEvent) — round 8dO, IMPLEMENTED
         * (NOT empty — out-of-line: the button() != LeftButton gate
         * ([ev+28] = b — QEvent::posted@8 shifts the layout — b@28;
         * LeftButton = 0x0001 per qnamespace.h:75) + timer64->stop()
         * + the flag120 bit-2 gate: set → &= ~4 + return (the
         * viewportMousePress @0x4ec254 ori-4 suppressor consumed);
         * clear → the clearSelection() TAIL). */

    void showEvent(QShowEvent*);
        /* vendor @0x4ea75c (56 B): if ([eng+120] & 2) updateLayout()
         * (the TAIL) — the base is SUPPRESSED — implemented (8bb) */
    void focusInEvent(QFocusEvent*);
        /* vendor @0x4e5398 (108 B): setMicroFocusHint over crect —
         * the base is SUPPRESSED — implemented (8bb) */
    void paletteChange(const QPalette&);
        /* vendor @0x4e5494 (136 B): the base QWidget::paletteChange
         * + the conditional palette→engine color-group sync —
         * implemented (8bb) */
    void resizeEvent(QResizeEvent*);
        /* vendor @0x4ec428 (408 B): the height/width-change relayout
         * driver (the setUpdatesEnabled bracket + the flow re-init) —
         * implemented (8bb) */

public slots:
    /* Qt's slots, in Qt's order: the vendor's moc table is copy,
     * selectAll, doResize, clipboardChanged, doAutoScroll (2 public)
     * (2026-12-18). */
    void copy();
    void selectAll();

private slots:
    void doResize();
        /* vendor @0x4ec5c0 (308 B) — the 'qt_resizetimer' timeout
         * slot (connected in init @0x4e628c: timer1 '2timeout()' →
         * this '1doResize()'; the strings '1doResize()' @0x5cfec8,
         * the bare moc name @0x613ea4). The body is cluster-dependent
         * (the layout/CRichText machinery) — stub until the cluster
         * core round. */
    void clipboardChanged();
    void doAutoScroll();
        /* vendor @0x4e9f34 (252 B) — the autoscroll timeout slot
         * (connected in init @0x4e62ec: timer2 '2timeout()' → this
         * '1doAutoScroll()'; '1doAutoScroll()' @0x5cfed4, the bare
         * moc name @0x613ec4). Cluster-dependent — stub. */

    CRichTextEngine* m_engine;   /* +192 — the engine (sizeof 196) */
};

#endif /* CTEXTEDIT_H */