/* CTextEdit — the rich-text display area (VLInstructor's +244 member).
 * The vendor map is in the header; the CRichText parser/formatter
 * cluster (createRichText/doSelection/drawContentsOffset/the virtual
 * setText/the two resize-timer connects) lands with the cluster
 * rounds. Round 8ax: the engine struct + the CTextEdit foundation
 * (C1/init/the engine field) + the well-understood accessors. */

#include "ctextedit.h"
#include <qmime.h>        /* QMimeSourceFactory — mimeSourceFactory */
#include <qtimer.h>       /* QTimer — the init() resize machinery */
#include <qcursor.h>       /* QCursor::pos — doAutoScroll (round 8dJ) */
#include <qsize.h>         /* QSize — viewportSize (round 8dJ) */
#include <qregexp.h>       /* QRegExp — copy (round 8dR) */
#include <qapplication.h>  /* QApplication::clipboard — copy (round 8dR) */
#include <qclipboard.h>    /* QClipboard — copy (round 8dR) */
#include <qdragobject.h>  /* QImageDrag::decode — createRichText */
#include <qstylesheet.h>  /* QStyleSheet — styleSheet/setText sources */
#include <string.h>       /* memset — the engine's opaque tail */

CTextEdit::CTextEdit(QWidget* parent, const char* name)
    : QScrollView(parent, name, 0x800000)
{
    /* vendor C1 @0x4e6564 (156 B): the QScrollView(parent, name,
     * 0x800000) base via the [0x6460C4] stub (the flags a3 = 0x800000
     * — lui a3,0x80) + the vptr stores (the +0 = _ZTV9CTextEdit+8 and
     * the +36 = _ZTV+568 secondary — the nk2 MI-family artifact, the
     * conforming single inheritance here) + init() @0x4e65a0. */
    init();
}

void CTextEdit::init()
{
    /* Qt 2.3's QTextView::init (qtextview.cpp), 2026-12-18, with
     * QT_NO_DRAGANDDROP (no dragTimer). d = m_engine: sheet_
     * m_styleSheet, doc_ m_richText, factory_ m_factory, txt m_q16,
     * mypapcolgrp m_cg24, papcolgrp m_paper, mylinkcol m_color40,
     * paplinkcol m_color48, linkunderline m_flag56, textformat
     * m_format, fcresize m_formatter72; m_flag120 bits: selection 1,
     * dirty 2, dragselection 4, ownpalette 8. */
    m_engine = new CRichTextEngine;
    m_engine->m_cg24 = palette().active();
    m_engine->m_paper = m_engine->m_cg24;
    m_engine->m_color40 = blue;
    m_engine->m_color48 = m_engine->m_color40;
    m_engine->m_flag56 = TRUE;
    m_engine->m_formatter72 = 0;

    setKeyCompression( TRUE );
    setVScrollBarMode( QScrollView::Auto );
    setHScrollBarMode( QScrollView::Auto );

    m_engine->m_richText = 0;
    m_engine->m_styleSheet = 0;
    m_engine->m_factory = 0;
    m_engine->m_q16 = QString::fromLatin1("<p></p>");
    m_engine->m_format = AutoText;
    m_engine->dirty = TRUE;          /* dirty = TRUE */
    m_engine->selection = FALSE;         /* selection = FALSE */
    m_engine->dragselection = FALSE;         /* dragselection = FALSE */
    m_engine->ownpalette = FALSE;         /* ownpalette = FALSE */

    viewport()->setBackgroundMode( PaletteBase );
    viewport()->setFocusProxy( this );
    viewport()->setFocusPolicy( WheelFocus );

    m_engine->m_timer60 = new QTimer( this, "qt_resizetimer" );
    connect( m_engine->m_timer60, SIGNAL( timeout() ), this, SLOT( doResize() ));
    m_engine->m_timer64 = new QTimer( this );
    connect( m_engine->m_timer64, SIGNAL( timeout() ), this, SLOT( doAutoScroll() ));
}

CTextEdit::~CTextEdit()
{
    /* vendor ~CTextEdit @0x4e5b04 (1016 B) / @0x4e8180 (1036 B),
     * completed 2026-12-18 — Qt 2.3's ~QTextView (qtextview.cpp:200):
     * the formatter, then the rich text with its format dict taken
     * first (neither destructor owns the dict), then the engine (its
     * implicit dtor: the two QColorGroups and three QStrings). */
    delete m_engine->m_formatter72;
    CTextFormatCollection* formats =
        m_engine->m_richText ? m_engine->m_richText->m_dict4 : 0;
    delete m_engine->m_richText;
    delete formats;
    delete m_engine;
}

void CTextEdit::setText(const QString& text)
{
    /* vendor @0x4e52e0 (36 B): the TAIL of the virtual
     * setText(text, QString()) via [vptr+540] = slot 135 — the
     * context arg = [0x6451bc] = &QString() (a GOT slot,
     * runtime-verified via the gdb probe to resolve to libqte VA
     * 0x5432d4 = QString() — the file value 0 is just the static
     * content; the loader fills it). */
    setText(text, QString());
}

void CTextEdit::setText(const QString& text, const QString& context)
{
    /* Qt 2.3's QTextView::setText (qtextview.cpp), 2026-12-18 */
    CTextFormatCollection* formats = m_engine->m_richText?m_engine->m_richText->m_dict4:0;
    delete m_engine->m_richText;
    delete formats; //#### fix inheritance structure in rich text
    m_engine->m_richText = 0;
    m_engine->selection = FALSE;         /* selection = FALSE */

    m_engine->m_text = text;
    m_engine->m_context = context;

    if ( text.isEmpty() )
        m_engine->m_q16 = QString::fromLatin1("<p></p>");
    else if ( m_engine->m_format == AutoText ) {
        if ( QStyleSheet::mightBeRichText( text ) )
            m_engine->m_q16 = text;
        else
            m_engine->m_q16 = QStyleSheet::convertFromPlainText( text );
    }
    else if ( m_engine->m_format == PlainText )
        m_engine->m_q16 = QStyleSheet::convertFromPlainText( text );
    else // rich text
        m_engine->m_q16 = text;


    setContentsPos( 0, 0 );
    richText()->invalidateLayout();
    richText()->flow()->initialize( visibleWidth() );
    updateLayout();
    viewport()->update();
}

QString CTextEdit::text() const
{
    /* vendor @0x4e5628 (72 B): returns engine->m_text (the +12
     * QString — the copy-ctor @0x4e5644 reads [this+192]+12). */
    return m_engine->m_text;
}

QString CTextEdit::context() const
{
    /* vendor @0x4e55e0 (72 B): returns engine->m_context (the +20
     * QString — the copy-ctor @0x4e55fc reads [this+192]+20). */
    return m_engine->m_context;
}

void CTextEdit::createRichText()
{
    /* vendor @0x4e858c (4608 B): Qt 2.3's QTextView::createRichText
     * (qtextview.cpp). Field mapping: m_cg24 = mypapcolgrp, m_paper =
     * papcolgrp, m_color40 = mylinkcol, m_color48 = paplinkcol,
     * m_q16 = txt, m_context = contxt, m_richText = doc_,
     * m_cachePt76 = cursor. The only change from Qt is the warning text
     * ("CTextImage" for "QTextImage"). Until now this was a skeleton
     * without the attribute handling, and with the margin reversed
     * (8 below 240 px). Checked against the disassembly only; never
     * run. */
    if (m_engine->m_cg24 != m_engine->m_paper)
        viewport()->setBackgroundColor(m_engine->m_cg24.base());
    m_engine->m_paper = m_engine->m_cg24;
    m_engine->m_color48 = m_engine->m_color40;

    int offset = 8;
    if (width() < 240)
        offset = 4;
    m_engine->m_richText = new CRichText(m_engine->m_q16, viewport()->font(),
                                         m_engine->m_context, offset,
                                         mimeSourceFactory(), styleSheet());
    if (m_engine->m_richText->attributes().contains("bgcolor")) {
        QColor col(m_engine->m_richText->attributes()["bgcolor"].toLatin1().constData());
        if (col.isValid()) {
            m_engine->m_paper.setColor(QColorGroup::Base, col);
            viewport()->setBackgroundColor(col);
        }
    }
    if (m_engine->m_richText->attributes().contains("link")) {
        QColor col(m_engine->m_richText->attributes()["link"].toLatin1().constData());
        if (col.isValid())
            m_engine->m_color48 = col;
    }
    if (m_engine->m_richText->attributes().contains("text")) {
        QColor col(m_engine->m_richText->attributes()["text"].toLatin1().constData());
        if (col.isValid())
            m_engine->m_paper.setColor(QColorGroup::Text, col);
    }
    if (m_engine->m_richText->attributes().contains("background")) {
        QString imageName = m_engine->m_richText->attributes()["background"];
        QPixmap pm;
        const QMimeSource* m =
            context().isNull()
                ? mimeSourceFactory()->data(imageName)
                : mimeSourceFactory()->data(imageName, context());
        if (m) {
            if (!QImageDrag::decode(m, pm)) {
                qWarning("CTextImage: cannot load %s", imageName.toLatin1().constData());
            }
        }
        if (!pm.isNull())
            m_engine->m_paper.setBrush(QColorGroup::Base,
                                       QBrush(m_engine->m_paper.base(), pm));
    }
    m_engine->m_cachePt76 = QPoint(0, 0);
}

QStyleSheet* CTextEdit::styleSheet() const
{
    /* vendor @0x4e5954 (52 B): v0 = [eng+0]; return v0 ? v0 :
     * QStyleSheet::defaultSheet() (the tail @0x4e5980 — the beqz
     * @0x4e5970). */
    return m_engine->m_styleSheet ? m_engine->m_styleSheet
                                  : QStyleSheet::defaultSheet();
}

QMimeSourceFactory* CTextEdit::mimeSourceFactory() const
{
    /* vendor @0x4e5920 (52 B): v0 = engine->m_factory (the +8);
     * return v0 ? v0 : QMimeSourceFactory::defaultFactory() (the
     * beqz @0x4e593c → the defaultFactory tail @0x4e594c). */
    return m_engine->m_factory ? m_engine->m_factory
                               : QMimeSourceFactory::defaultFactory();
}

void CTextEdit::setMimeSourceFactory(QMimeSourceFactory* f)
{
    /* vendor @0x4e540c (68 B) — FULLY DECODED (round 8bi — the
     * 8ax "[vp+8] mismatch" was a DELAY-SLOT MISREAD): v0 = eng
     * (@0x4e5424); the `sw a1,8(v0)` @0x4e5434 is the viewport()
     * JALR's DELAY SLOT — it runs BEFORE the callee, with v0 still
     * = ENGINE (the viewport() result hasn't overwritten it) →
     * **[engine+8] = f** — the CORRECT mimeSourceFactory field (no
     * quirk — the same trap family as resizeEvent's oldW save and
     * setText's flow save). Then the TAIL @0x4e5438-0x4e544c:
     * viewport()->update(). The twin @0x4e5450 ([engine+0] = a1 —
     * the m_styleSheet field — + update, the same delay-slot store)
     * has NO dynsym symbol and NO callers — dead, documented not
     * reproduced. */
    m_engine->m_factory = f;
    viewport()->update();
}

void CTextEdit::setPaper(const QBrush& b)
{
    /* vendor @0x4e5854 (204 B) — FULLY DECODED (round 8bi — the
     * 8ay "[vp+8] quirk" was a DELAY-SLOT MISREAD): engine+24.
     * setBrush(Base=9, b) (@0x4e588c — the role 9 = `li a1,9`) AND
     * engine+32.setBrush(Base=9, b) (@0x4e58a8) — BOTH color groups
     * take the paper brush; THEN @0x4e58b0-0x4e58cc: **flag120 |= 8**
     * (the `ori v0,v0,8` + the delay-slot store [eng+120] — the
     * paletteChange bit-3 "custom colors" flag — THE SEMANTICS:
     * setPaper marks the colors custom so paletteChange stops
     * syncing); THEN @0x4e58d0-0x4e58e4: **viewport()->
     * setBackgroundColor(b.color())** — the viewport vtable slot 20
     * @0x52e300 (libqte _ZTV7QWidget) = QWidget::setBackgroundColor
     * (QColor const&), a1 = [s1]+8 = &QBrushData::color (QBrush =
     * {data@0} — the pointer wrapper; color() = data->color —
     * qbrush.h:61 — the same address); THEN the TAIL @0x4e58f0-
     * 0x4e5918: viewport()->update(). */
    m_engine->m_cg24.setBrush(QColorGroup::Base, b);
    m_engine->m_paper.setBrush(QColorGroup::Base, b);
    m_engine->ownpalette = TRUE;
    viewport()->setBackgroundColor(b.color());
    viewport()->update();
}

const QColorGroup& CTextEdit::paperColorGroup() const
{
    /* vendor @0x4e5304 (12 B): return engine+32 (the paper color
     * group — `lw v0,192(a0); addiu v0,v0,32; jr ra`). */
    return m_engine->m_paper;
}

int CTextEdit::heightForWidth(int width) const
{
    /* vendor @0x4e5988 (380 B) — FULLY DECODED (round 8bj):
     * **CRichText rt — a STACK local @sp+44 (156 B — the vendor
     * elides the new; the 6-arg ctor call @0x4e5a40 with a0 = s1 =
     * sp+44)**:
     *   source = eng+16 (s4 — the delay-slot save @0x4e59cc: v0 =
     *   eng BEFORE viewport() overwrites it — the trap family again;
     *   a1 = s4 @0x4e5a30);
     *   font = viewport()->font() (the [vp+104] = fnt copy ctor
     *   @0x4e59d8 — a1 = v0+104 with v0 = vp post-call);
     *   context = &eng+20 (s2 @0x4e59f4);
     *   margin = **8 HARDWIRED** (the `li v1,8` @0x4e5a1c → [sp+16]
     *   — NOT the crect check!);
     *   factory = mimeSourceFactory() (s0 @0x4e5a04); ss = styleSheet()
     *   (v0);
     *   ~QFont right after the ctor (@0x4e5a50 — the natural
     *   temporary's lifetime).
     * rt.doLayout(NULL, width) (@0x4e5a6c — a1 = 0 via the delay slot
     * @0x4e5a78, a2 = s5 = the width arg);
     * **return rt+100** ([sp+144] = sp+44+100 @0x4e5a80 — the height
     * field doLayout writes — the m_height100 field);
     * ~CRichText (@0x4e5a84 — the 396 B real teardown — skeleton).
     * The EH cleanup path @0x4e5ac8: ~QFont + [_Unwind_Resume via
     * the [0x644E18] slot — 8bh-confirmed] + ~CRichText — the
     * landing pad (exceptions ON). */
    CRichText rt(m_engine->m_q16, viewport()->font(), m_engine->m_context,
                 8, mimeSourceFactory(), styleSheet());
    rt.doLayout(0, width);
    return rt.m_height100;
}

CRichText* CTextEdit::richText() const
{
    /* vendor @0x4e978c (108 B): v1 = eng; v0 = [eng+4]; if (v0)
     * return [eng+4] (the reload @0x4e97c0); else createRichText()
     * (@0x4e97d4) and return [eng+4] (@0x4e97dc-0x4e97e4). The
     * vendor's richText() is CONST (_ZNK...) while createRichText()
     * is not — the const_cast reproduces that (the vendor's source
     * must have done the same). */
    if (!m_engine->m_richText)
        const_cast<CTextEdit*>(this)->createRichText();
    return m_engine->m_richText;
}

const QBrush& CTextEdit::paper()
{
    /* vendor @0x4e57d4 (32 B): the TAIL (engine+32).brush(Base=9)
     * — the paper color group's Base brush. */
    return m_engine->m_paper.brush(QColorGroup::Base);
}

/* ---- round 8dV: CTextEdit::drawContentsOffset — IMPLEMENTED
 * (**THE 8dU BLUEPRINT REALIZED** — the DRAW entry, vtable slot
 * [130]). The o32 arg convention (the 8dU empirical find): the first
 * stack arg at [entry_sp+16] → cx/cy/cw/ch = the 4 stack args —
 * passed through to drawLine/drawFloatingItems VERBATIM. THE
 * [sp+228] = fmt.m_yQuery84 via the frame offset (the formatter
 * @sp+144 — 144+84 = 228 — the compiler's direct-member shortcut —
 * the skeleton reads fmt.m_yQuery84 — identical semantics).
 * THE PREP deviations (documented): (1) the machine's prep paper()
 * call — **the result DISCARDED** (the 4th discarded-call artifact —
 * the skeleton omits the call — no observable effect); (2) the TWO
 * QColor copies of m_color48 (copy1 @sp+60 — the intermediate;
 * copy2 @sp+100 = **linkColor**) — the skeleton's single assignment
 * ≡; (3) the paper slot [sp+96] = &paper(): `move s2,v0` at 0x4ec78c is
 * the delay slot of the QColor copy-ctor call, so v0 is paper()'s
 * return (corrected 2026-12-18; the old note read it as the copy-ctor's
 * return and kept paper = 0);
 * (4) the selstart/selend UNINITIALIZED when flag120&1 clear (the
 * machine's stack garbage — the skeleton's C++ default: the members
 * uninitialized ≡ — the inSelection garbage-read equivalence
 * documented); (5) the **QFontMetrics dead construction** (built
 * @sp+68, &fm @sp+260, NEVER read in the loop — only the ~QFontMetrics
 * teardowns — kept literal: the skeleton constructs it (the import
 * call survives) + (void)fm). THE GATES: the paragraph exit (cy+ch <
 * fmt.m_yQuery84 — the clip bottom above the line y); the paragraph
 * draw gate (cy < fmt.m_yQuery84 + cur->m_height100); **THE LINE
 * GATE ANOMALY: (cy < geom.height()) && (geom.y() < cy+ch)** — gate
 * 1 = (cy < m_x48) — NOT (cy < geom.y()+geom.h()) — LITERAL. THE
 * EXIT: selstart ← selend + flow->drawFloatingItems + setClipRegion +
 * **the background: paper().pixmap() (the machine's [[brush+0]+16] =
 * QBrushData.pixmap@16 — qbrush.h — the skeleton's paper().pixmap()
 * accessor ≡ — the machine's paper() tail-returns &QBrush (the
 * by-value/reference mismatch — the skeleton's by-value QBrush +
 * .pixmap() ≡) → drawTiledPixmap(0,0,vw,vh,pixmap,ox,oy) else
 * fillRect(0,0,vw,vh,paper())** + setClipping(FALSE). THE TEARDOWNS:
 * the automatic dtors (fmt/clip/fm — the machine's manual ~formatter/
 * ~QRegion/~QFontMetrics ≡). ---- */

void CTextEdit::drawContentsOffset(QPainter* p, int ox, int oy,
                                   int cx, int cy, int cw, int ch)
{
    /* Qt 2.3's QTextView::drawContentsOffset (qtextview.cpp),
     * 2026-12-18. The old decode tested lineGeometry().height() > cy
     * where Qt and the vendor test bottom() > cy. */
    if ( !m_engine->ownpalette && m_engine->m_cg24 == m_engine->m_paper ) {
        m_engine->m_cg24 = colorGroup();
        m_engine->m_paper = m_engine->m_cg24;
    }
    CTextOptions to(&paper(), m_engine->m_color48, m_engine->m_flag56 );
    to.offsetx = ox;
    to.offsety = oy;
    if ( m_engine->selection ) {
        to.selstart = m_engine->m_anchorB96;
        to.selend = m_engine->m_anchorC108;
    }

    QRegion r(cx-ox, cy-oy, cw, ch);

    CRichTextFormatter tc( *richText() );
    tc.gotoParagraph( p, richText()->getParBefore( cy ) );
    CTextParagraph* b = tc.m_rt0;

    QFontMetrics fm( p->fontMetrics() );
    while ( b && tc.y() <= cy + ch ) {

        if ( b && b->m_flag104 ) //ensure the paragraph is laid out
            tc.updateLayout( p, cy + ch );

        tc.gotoParagraph( p, b );

        if ( tc.y() + tc.m_rt0->m_height100 > cy ) {
            do {
                tc.makeLineLayout( p );
                QRect geom( tc.lineGeometry() );
                if ( geom.bottom() > cy && geom.top() < cy+ch )
                    tc.drawLine( p, ox, oy, cx, cy, cw, ch, r, paperColorGroup(), to );
            }
            while ( tc.gotoNextLine( p ) );
        }
        b = b->nextInDocument();
    }

    to.selstart = CQtTriple();
    to.selstart = to.selend;
    richText()->flow()->drawFloatingItems( p, ox, oy, cx, cy, cw, ch, r, paperColorGroup(), to );

    p->setClipRegion(r);

    if ( paper().pixmap() )
        p->drawTiledPixmap(0, 0, visibleWidth(), visibleHeight(),
                           *paper().pixmap(), ox, oy);
    else
        p->fillRect(0, 0, visibleWidth(), visibleHeight(), paper() );

    p->setClipping( FALSE );
}

void CTextEdit::viewportResizeEvent(QResizeEvent*)
{
    /* Qt's (empty) — out of line, at Qt's position, as in the vendor */
}

void CTextEdit::doResize()
{
    /* Qt 2.3's QTextView::doResize (qtextview.cpp), 2026-12-18 */
    if ( !m_engine->m_formatter72->updateLayout( 0, m_engine->m_formatter72->y() + m_engine->m_formatter72->m_rt0->m_height100 + 1000 ) )
        m_engine->m_timer60->start( 0, TRUE );
    CTextFlow* flow = richText()->flow();
    resizeContents( QMAX( flow->m_x4-1, visibleWidth() ), flow->m_x8 );
}

void CTextEdit::resizeEvent(QResizeEvent* e)
{
    /* Qt 2.3's QTextView::resizeEvent (qtextview.cpp), 2026-12-18 */
    if ( e->size().width() == e->oldSize().width() ) {
        int vw = visibleWidth();
        QScrollView::resizeEvent( e );
        if ( vw == visibleWidth() )
            return;
    } else {
        setUpdatesEnabled( FALSE );
        QScrollView::resizeEvent( e );
        setUpdatesEnabled( TRUE);
    }
    richText()->invalidateLayout();
    richText()->flow()->initialize( visibleWidth() );
    updateLayout();
}
/* ---- round 8dO: CTextEdit::clearSelection + viewportMouseRelease
 * Event — IMPLEMENTED (the full decodes). Vendor clearSelection
 * @0x4ea030 (852 B / 213 inst): the flag120&1 GATE (selection
 * inactive → the early return @0x4ea070-094) + **flag120 &= ~1**
 * (@0x4ea098-a0a8 — the li -2 / and / sw) + it = CRichTextIterator
 * (*richText()) @sp+104 + **it.goTo(m_anchorC108)** (@0x4ea0cc-d4 —
 * the engine+108 leg) + g1 = it.lineGeometry() (@sp+68) +
 * **it.goTo(m_anchorB96)** (@004ea0fc-4ea10c — the engine+96 leg) +
 * g2 = it.lineGeometry() (@sp+52) + **s1 = g1.height() - g2.y()**
 * (@0x4ea104 lw s1,80(sp) = g1.h; @0x4ea12c lw v0,56(sp) = g2.y;
 * @0x4ea134 subu) vs visibleHeight() (@0x4ea140 slt): **the scroll
 * path** (g1.h-g2.y < vh @0x4ea1ec): g3 = it.lineGeometry() (@sp+84)
 * + **the walk loop: while (it.position() < m_anchorC108) { if
 * (!it.right(TRUE)) break; g3 = g3.unite(it.lineGeometry()); }**
 * (@0x4ea20c-4ea2a0 — **right(TRUE)** — doFormat = 1 — unlike
 * doAutoScroll's right(FALSE); the unite @0x4ea23c-270 with the
 * [sp+264] SRET copy-back) + **updateContents(g3)** (@0x4ea2a8-b8);
 * **the else path** (>= vh): **viewport()->update()** (@0x4ea150-
 * 4ea174). THE TEARDOWN: the vendor's [sp+224] QList vtable store +
 * QGList::clear() through .got [0x644d9c] (@0x4ea184-4ea190; the
 * inlined ~QList, not a crash slot — see doSelection's audit note) +
 * QGListD2 + ~fc(@sp+112 = it.fc) = the automatic destructor. Vendor
 * viewportMouseReleaseEvent @0x4ea384 (156 B): **ev->button() !=
 * LeftButton → return** ([ev+28] = b — **QEvent::posted@8 shifts the
 * QMouseEvent layout: t@4, posted@8, p@12, g@20, b@28, s@32** — the
 * 8dO identification; LeftButton = 0x0001 qnamespace.h:75) +
 * **m_timer64->stop()** (@0x4ea3c4-3d0 — the autoscroll stop on
 * release) + **the flag120 bit-2 gate**: bit 2 set → **flag120 &=
 * ~4** + return (the suppressor CONSUMED — the setter: viewportMouse
 * Press @0x4ec254 `ori v1,v1,0x4` — press→release PRESERVES the
 * selection); bit 2 clear → **the clearSelection() TAIL** (@0x4ea418
 * jr t9). ---- */

/* ---- round 8dP: CTextEdit::viewportMousePressEvent — IMPLEMENTED
 * (**the full decode**). Vendor @0x4ec100 (808 B / 202 inst):
 *   1. **the LeftButton gate** (@0x4ec12c-158): [ev+28] = b != 1 →
 *      return (the 8dO QMouseEvent layout).
 *   2. **THE CACHE POINT STORE** (@0x4ec160-4ec1ac): **contentsX()
 *      — the result DISCARDED** (@0x4ec168 — v0 overwritten by the
 *      contentsY call @0x4ec180 — **the doSelection formula bug,
 *      CONSISTENT**: x = contentsY() + p.x(), y = contentsY() +
 *      p.y() — the pos() legs [ev+12]/[ev+16] = p.x()/p.y() — the
 *      8dO layout: p@12) → **[engine+76] = x, [engine+80] = y — the
 *      m_cachePt76 QPoint** (the 8dP conversion).
 *   3. it = CRichTextIterator(*richText()) @sp+48 + **it.goTo
 *      (&m_cachePt76)** — **the QPoint form** (the slot -31544
 *      @0x4ec1d0 ≡ doSelection's it2.goTo(&cache76)) → **s1 = the
 *      within result**.
 *   4. **THE flag120&1 BRANCH** (@0x4ec1e8-f4): **ACTIVE (bit 0
 *      set)** → @0x4ec2e8: pos = it.position() (@sp+36) + **operator
 *      >= (pos, m_anchorB96)** (@0x4ec304-310 — the engine+96 leg) +
 *      if false → the clearSelection path; if true: pos2 =
 *      it.position() (@sp+24 — **the SECOND position call** —
 *      literal) + **operator< (pos2, m_anchorC108)** (@0x4ec33c-348
 *      — the engine+108 leg) + if false → the clear path; if true:
 *      **if (within) → the selection PRESERVED** (@0x4ec358 bnez s1
 *      → the teardown @0x4ec274 + return — **no clearSelection, no
 *      flag write**); else → the clear path. **INACTIVE** → the
 *      clear path.
 *   5. **THE CLEAR PATH** (@0x4ec1fc): **clearSelection()** +
 *      pos = it.position() (@sp+208 — **AFTER** the clear) +
 *      **A ← pos** (@0x4ec238-240 — [84]/[88]/[92]) + **flag120 |= 4
 *      ** (@0x4ec254 — **the 8dO bit-2 suppressor SETTER** — press→
 *      release PRESERVES the selection) + **C ← A** (@0x4ec25c-264 —
 *      [108]/[112]/[116]) + **B ← A** (@0x4ec268-270 — [96]/[100]/
 *      [104]) — **all three anchors ← the press position**.
 *   6. THE TEARDOWN (@0x4ec274-4ec2c0): the [sp+168] QList vtable
 *      store + QGList::clear() via .got [0x644d9c] (the inlined
 *      ~QList) + QGListD2 + ~fc(@sp+56 = it.fc) = the automatic
 *      destructor. ---- */

void CTextEdit::viewportMousePressEvent(QMouseEvent* e)
{
    /* Qt 2.3's QTextView::viewportMousePressEvent (qtextview.cpp), 2026-12-18 */
    if ( e->button() != LeftButton )
        return;
    m_engine->m_cachePt76 = e->pos() + QPoint( contentsX(), contentsY() );
    CRichTextIterator it( *richText() );
    bool within = it.goTo( m_engine->m_cachePt76 );
    bool sel = m_engine->selection && it.position() >= m_engine->m_anchorB96 && it.position() < m_engine->m_anchorC108;
    if ( !sel || !within ) {
        clearSelection();
        m_engine->m_anchorA84 = it.position();
        m_engine->m_anchorB96 = m_engine->m_anchorA84;
        m_engine->m_anchorC108 = m_engine->m_anchorB96;
        m_engine->dragselection = TRUE;      /* d->dragselection = TRUE */
    }
}

void CTextEdit::viewportMouseReleaseEvent(QMouseEvent* ev)
{
    if (ev->button() != Qt::LeftButton)
        return;                         /* [ev+28] = b — the +28 layout */
    m_engine->m_timer64->stop();        /* the autoscroll stop */
    if (m_engine->dragselection) {
        m_engine->dragselection = FALSE;      /* the press-suppressor consumed */
        return;                         /* — the selection PRESERVED */
    }
    clearSelection();                   /* the tail (jr t9) */
}

QString CTextEdit::selectedText() const
{
    /* Qt 2.3's QTextView::selectedText (qtextview.cpp), 2026-12-18 */
    if ( !m_engine->selection )
        return QString();

    CRichTextIterator it( *richText() );
    it.goTo( m_engine->m_anchorB96 );

    if ( m_engine->m_anchorB96.m_a == m_engine->m_anchorC108.m_a && m_engine->m_anchorB96.m_b == m_engine->m_anchorC108.m_b )
        return it.text().mid( m_engine->m_anchorB96.m_c, m_engine->m_anchorC108.m_c - m_engine->m_anchorB96.m_c );

    int column = 0;
    QString txt;
    QString s = it.text().mid( m_engine->m_anchorB96.m_c );
    while ( it.position() < m_engine->m_anchorC108 ) {
        if ( !s.isEmpty() ) {
            if ( column + s.length() > 79 &&
                it.outmostParagraph()->m_item76->whiteSpaceMode() == QStyleSheetItem::WhiteSpaceNormal ) {
                txt += '\n';
                column = 0;
            }
            if ( s[(int)s.length()-1]== '\n' )
                column = 0;
            txt += s;
            column += s.length();
        }
        int oldpar = it.position().m_a;
        if ( !it.right( FALSE ) )
            break;
        if ( it.position().m_a != oldpar ) {
            txt += '\n';
            column = 0;
        }
        s = it.text();
        if ( it.position().m_a == m_engine->m_anchorC108.m_a && it.position().m_b == m_engine->m_anchorC108.m_b )
            s = s.left( m_engine->m_anchorC108.m_c );
    }
    return txt;
}

void CTextEdit::copy()
{
    /* Qt 2.3's QTextView::copy (qtextview.cpp), 2026-12-18 */
    QString t = selectedText();
    QRegExp nbsp(QChar(0x00a0U));
    t.replace( nbsp, " " );
    QApplication::clipboard()->setText( t );
}

/* ---- round 8dR: CTextEdit::selectedText + copy — IMPLEMENTED
 * (**the full decodes**). Vendor selectedText @0x4eb2d8 (const —
 * a0 = the SRET return buffer (s7), a1 = this (s2)):
 *   1. **the flag120&1 GATE** (@0x4eb310-324): selection inactive →
 *      return the empty QString (the static-empty copy ctor
 *      @0x4eb32c-340).
 *   2. it = CRichTextIterator(*richText()) @sp+112 (@0x4eb370-394) +
 *      **it.goTo(m_anchorB96)** (@0x4eb39c-3ac).
 *   3. **THE B==C SAME-ELEMENT SPECIAL CASE** (@0x4eb3b8-3c4 →
 *      @0x4eb840-88c): if (B.a == C.a && B.b == C.b) → **return
 *      it.text().mid(B.c, C.c - B.c)** — the direct substring
 *      (the SRET write @0x4eb88c) + the teardown.
 *   4. THE GENERAL WALK: result @sp+40 = the empty init (the
 *      shared-null data ref++ @0x4eb3cc-3f4 ≡ QString()) +
 *      **mid = it.text().mid(B.c)** (@0x4eb400-428 — from B.c =
 *      the currentoffset to the element end; the temp teardown) +
 *      acc = 0 (@0x4eb46c — the 80-cap accumulator). THE LOOP:
 *      while (it.position() < m_anchorC108) (@0x4eb474-4a0):
 *        - mid.len == 0 → the advance (@0x4eb4b8 → 4eb528)
 *        - **mid.len + acc >= 80 → THE CAP** (@0x4eb4bc-c4 →
 *          @0x4eb6c8): **wsm = it.m_fc8.m_rt0->m_item76->
 *          whiteSpaceMode()** — the CURRENT PARAGRAPH's style
 *          ([sp+120] = fc.m_rt0 = the paragraph — the 8dR
 *          re-read; whiteSpaceMode on paragraph->m_item76 —
 *          **WhiteSpaceNormal (0)** → result += '\n' + acc = 0
 *          (@0x4eb730-74c); else nothing (@0x4eb6e4-ec));
 *        - **THE 2-BYTE APPEND SCAN** (@0x4eb4cc-4dc → @0x4eb6f4-
 *          720 — EVERY append): v0 = mid.d->unicode + 1 — reads
 *          [v0] = **u0.high** and [v0+1] = **u1.low** (the
 *          QStringData layout: unicode@4 — qstring.h:337-352 —
 *          {ref@0, unicode@4, ascii@8, len@12, maxl/dirty@16}):
 *          if (u1.low == '\n'): u0.high != 0 → the append (acc
 *          unchanged); u0.high == 0 → **acc = 0** + the append —
 *          ALL paths append mid; the scan only resets the cap
 *          accumulator. **The len==1 over-read** (the machine
 *          reads unicode+2 unconditionally when len != 0 — the
 *          guard (len >= 2) = the intended semantics — the
 *          QChar::null precedent) + the DEAD len==0 leg (@0x4eb4e0
 *          — &QChar::null via the loader-filled .got entry 64743c —
 *          never taken (len != 0 guaranteed).
 *        - result += mid (@0x4eb500-510) + acc += mid.len
 *          (@0x4eb514-524).
 *      THE ADVANCE (@0x4eb528): posA = it.position().m_a (@sp+84) +
 *      **if (!it.right(FALSE)) → the exit** (@0x4eb540-554) +
 *      pos2 = it.position() (@sp+72) + **if (posA != pos2.m_a) —
 *      the PARAGRAPH CHANGE — result += '\n' (@0x4eb57c-588 —
 *      operator+=(char)) + acc = 0** (@0x4eb590) +
 *      **mid = it.text()** (@0x4eb594-5bc — the re-fetch via @sp+28
 *      + operator= + the old-temp teardown) + **THE C-REACHED
 *      CHECK** (@0x4eb604-664): pos3 = it.position(); if (pos3.m_a
 *      == C.m_a && pos3.m_b == C.m_b) → **mid = mid.left(C.m_c)**
 *      (the endpoint truncation @0x4eb650-464 — the machine's
 *      double position call — one suffices (position() is pure
 *      between the calls — documented)).
 *   5. THE EXIT (@0x4eb750): **return result** (the SRET copy
 *      @0x4eb750-75c) + the mid/result teardowns + **the iterator
 *      teardown** ([sp+232] QList vtable + QGList::clear() via .got
 *      [0x644d9c] (@0x4eb7f4) + QGListD2 + ~fc(@sp+120) = the
 *      automatic dtor).
 * Vendor copy @0x4ebb98 (820 B): **selected = selectedText()**
 * (the SRET @sp+36) + **pattern = QString(QChar(0x00A0))** —
 * **NBSP** (@0x4ebbd4-4ebec — the li -96 / sb 25 / sb zero 24 /
 * the by-REFERENCE QChar passing — **gcc 4.1.2 emits the IDENTICAL
 * pattern** (verified: the qctest compile) + libqte's ctor
 * dereferences a1 (lbu 0(s1)/1(s1) — the by-ref convention —
 * consistent) + @sp+32) + **QRegExp rx(pattern, 1, 0)**
 * (@0x4ebc00-4e c10 — caseSensitive=1, unicode=0 — @sp+40) +
 * **replacement = QString(" ")** (@0x4ebc60-78 — str@5d0710 = ' ')
 * + **selected.replace(rx, replacement)** (@0x4ebc80-94 — the
 * NBSP→space conversion for the clipboard!) +
 * **QApplication::clipboard()->setText(selected)** (@0x4ebce4-
 * 4ebd08) + the rx/QString teardowns (automatic in the skeleton). ---- */

/* ---- round 8dT: CTextEdit::selectAll — IMPLEMENTED (**the full
 * decode — trivially small**: 95 inst, the 0x4ea794..0x4ea90c extent
 * — the 0x4ea9b0+ locals are a different function). Vendor:
 *   it = CRichTextIterator(*richText())        (@sp+24 — @0x4ea7bc-7e0)
 *   pos = it.position()                        (@sp+184 — @0x4ea7ec-7fc)
 *   **m_anchorB96 ← pos** ([96]/[100]/[104] ← a/b/c — @0x4ea800-818 —
 *      the COMPLETE B write — the doc START: the fresh iterator's
 *      ctor gotoParagraph(0, &doc) positions at the start)
 *   **while (it.right(FALSE)) { }**            (@0x4ea81c-834 — the
 *      doFormat=FALSE walk to the DOCUMENT END — the bnez loop)
 *   pos = it.position()                        (the FINAL position —
 *      @0x4ea838-844 — the same @sp+184 buffer)
 *   **m_anchorC108 ← pos** ([108]/[112]/[116] — @0x4ea848-860 — the
 *      COMPLETE C write — the doc END)
 *   **viewport()->update()**                   (@0x4ea864-888)
 *   **flag120 |= 1**                           (@0x4ea890-4ea8a4 —
 *      the selection-active bit — the same bit doSelection sets)
 *   THE TEARDOWN (@0x4ea8a8-4ea8ec): the [sp+144] (= it+120 = the
 *   stack member) QList vtable + QGList::clear() via .got [0x644d9c]
 *   + QGListD2 + ~fc(@sp+32 = it+8) = the automatic dtor.
 * **NOTE: anchor A UNTOUCHED** (the stale value survives — literal) —
 * after selectAll: B = start, C = end, A = stale → selectedText's
 * general walk runs B→C = the whole document ✓. ---- */

void CTextEdit::selectAll()
{
    CRichTextIterator it(*richText());
    m_engine->m_anchorB96 = it.position();   /* the doc START */
    while (it.right(FALSE)) { }              /* the walk to the END */
    m_engine->m_anchorC108 = it.position();  /* the doc END */
    viewport()->update();
    m_engine->selection = TRUE;                /* the selection-active bit */
}

void CTextEdit::viewportMouseMoveEvent(QMouseEvent*)
{
    /* VENDOR CHANGE: empty (8 B @0x4e5358). Qt's body drags the
     * selection (doSelection + ensureVisible while dragselection). */
}

/* ---- round 8dQ: CTextEdit::keyPressEvent — IMPLEMENTED (**the full
 * decode**) + copy() — the STUB (the 820 B decode pending).
 * Vendor keyPressEvent @0x4ebecc (564 B / 141 inst): key = [ev+16]
 * (the QKeyEvent **k@16 ushort** — the 8dQ layout: QEvent {vptr@0,
 * t@4, posted@8} + **txt@12 (QString), k@16, s@18, a@20**, the
 * bitfields/c — qevent.h QKeyEvent + the machine's lhu [ev+16] +
 * the lhu [ev+18] & 0x10 = **s & ControlButton** legs). THE DISPATCH
 * (the machine's branch order — behaviorally a switch, no overlaps):
 *   Key_Up (0x1013)      → scrollBy(0, -10)      (@0x4ebf98)
 *   key < 0x1014:
 *     Key_Home (0x1010)  → **setContentsPos(0, 0)** (@0x4ec04c —
 *                          **vtable slot 117 = QScrollView::
 *                          setContentsPos(int,int)** — the 0x643b54
 *                          reloc verified; the a2 = 0 via the 4ebf64
 *                          delay `move a2,zero`)
 *     key < 0x1011:
 *       'C' (67) + (s & ControlButton) → **copy()** (@0x4ebff4 — the
 *                          TAIL jr t9); 'C' WITHOUT Ctrl → the BARE
 *                          return (@0x4ebf48 — **no state clear**);
 *       other → the fallthrough
 *     Key_End (0x1011)   → **contentsHeight() DISCARDED** +
 *                          **setContentsPos(0, visibleHeight() -
 *                          visibleHeight()) ≡ (0,0)** (@0x4ec098-
 *                          4ec0dc — **THE DEAD SUBTRACTION — the
 *                          machine's s0 = v0 = visibleHeight then
 *                          subu a2,s0,v0 = 0 — the vendor bug** —
 *                          the contentsHeight result is lost @0x4ec0a8)
 *     Key_Left (0x1012)  → scrollBy(-10, 0)      (@0x4ebf8c — the
 *                          a1 = -10 via the 4ebf94 delay, a2 = 0 via
 *                          the 4ebf64 delay)
 *     other → the fallthrough
 *   Key_Prior (0x1016)   → scrollBy(0, -visibleHeight()) (@0x4ec010
 *                          — the negu a2,v0 @0x4ec03c — Page Up)
 *   key >= 0x1017:
 *     (the dead beq key,0 @0x4ebfbc — never taken)
 *     **Key_F16 (0x103F)** → **copy()** (@0x4ebfc4-4ebfd0 → 4ebff4 —
 *                          qnamespace.h:283 Key_F16 = 0x103f)
 *     other → the fallthrough
 *   Key_Right (0x1014)   → scrollBy(10, 0)       (@0x4ec0e0 — the
 *                          a1 = 10 li + the a2 = 0 delay)
 *   Key_Down (0x1015)    → scrollBy(0, 10)       (@0x4ec0f0)
 *   **Key_Next/PageDown (0x1017) — NOT HANDLED** (falls to the
 *   fallthrough — **the quirk**: the >= 0x1017 branch only checks
 *   0x103F)
 *   THE FALLTHROUGH (@0x4ebf38): **the raw [ev+20] &= ~0x100 write**
 *   (the lw/li -257/and/sw — the QKeyEvent state region — the
 *   accpt/ignore() intent vs the padding no-op — **layout-dependent**
 *   (gcc 4.1.2 may place the bitfields at @24) — the raw write is
 *   machine-byte-faithful; documented) + return. ---- */

void CTextEdit::keyPressEvent(QKeyEvent* e)
{
    /* Qt 2.3's QTextView::keyPressEvent (qtextview.cpp), 2026-12-18 */
    int unknown = 0;
    switch (e->key()) {
    case Key_Right:
        scrollBy( 10, 0 );
        break;
    case Key_Left:
        scrollBy( -10, 0 );
        break;
    case Key_Up:
        scrollBy( 0, -10 );
        break;
    case Key_Down:
        scrollBy( 0, 10 );
        break;
    case Key_Home:
        setContentsPos(0,0);
        break;
    case Key_End:
        setContentsPos(0,contentsHeight()-visibleHeight());
        break;
    case Key_PageUp:
        scrollBy( 0, -visibleHeight() );
        break;
    case Key_PageDown:
        scrollBy( 0, visibleHeight() );
        break;
    case Key_F16: // Copy key on Sun keyboards
        copy();
        break;
    case Key_C:
        if ( e->state() & ControlButton )
            copy();
        break;
    default:
        unknown++;
    }
    if ( unknown )                              // unknown key
        e->ignore();
}

void CTextEdit::paletteChange(const QPalette& p)
{
    /* vendor @0x4e5494 (136 B): FIRST the base — QWidget::
     * paletteChange(p) via the DIRECT call @0x4e54b8 (the
     * devirtualized qualified base call — the GOT slot 0x646c7c
     * runtime-verified to resolve to libqte VA 0x2e7668 = QWidget::
     * paletteChange, 8 B). Then: if (([eng+120] & 8) == 0) — bit 3
     * CLEAR (no custom colors): QColorGroup::operator=(&eng+24,
     * &pal.data->active) (@0x4e54ec — a0 = eng+24 set in the BEQZ's
     * delay slot @0x4e54d8; a1 = [this+100] = pal.data — QPalette =
     * {QPalData* data} 4 B, offsetof-verified; QPalData : QShared
     * {count@0, normal@4, disabled@12, ACTIVE@20, ser_no@28,
     * inactive@32} (qpalette.h:152-158) — so +20 = active;
     * pal.data->active == palette().active()). Then the TAIL
     * QColorGroup::operator=(&eng+32, &eng+24) (@0x4e54fc-0x4e5510).
     * Bit 3 SET → early return (the custom colors — setPaper etc. —
     * survive the palette change). The vendor reads its OWN pal
     * member ([this+100]), not the arg — palette() reproduces it
     * (the inline `return pal`). */
    QWidget::paletteChange(p);
    if (!m_engine->ownpalette) {
        m_engine->m_cg24 = palette().active();
        m_engine->m_paper = m_engine->m_cg24;
    }
}

void CTextEdit::setTextFormat(Qt::TextFormat fmt)
{
    /* vendor @0x4e5374 (28 B): [eng+68] = fmt (@0x4e5380 `sw a1,68`),
     * then the TAIL jump to the virtual setText via [vptr+540] with
     * a1 = eng+12, a2 = eng+20 (the delay-slot addiu's @0x4e5384/
     * 0x4e538c) — i.e. setText(m_text, m_context). */
    m_engine->m_format = fmt;
    setText(m_engine->m_text, m_engine->m_context);
}

void CTextEdit::updateLayout()
{
    /* Qt 2.3's QTextView::updateLayout (qtextview.cpp), 2026-12-18 */
    if ( !isVisible() ) {
        m_engine->dirty = TRUE;      /* d->dirty = TRUE */
        return;
    }

    QSize cs( viewportSize( contentsWidth(), contentsHeight() ) );
    int ymax = contentsY() + cs.height() + 1;

    delete m_engine->m_formatter72;
    m_engine->m_formatter72 = new CRichTextFormatter( *richText() );
    m_engine->m_formatter72->initParagraph( 0, richText() );
    m_engine->m_formatter72->updateLayout( 0, ymax );

    CTextFlow* flow = richText()->flow();
    QSize vs( viewportSize( flow->m_x4, flow->m_x8 ) );

    flow->initialize( vs.width() );
    richText()->invalidateLayout();
    m_engine->m_formatter72->gotoParagraph( 0, richText() );
    m_engine->m_formatter72->updateLayout( 0, ymax );

    resizeContents( QMAX( flow->m_x4-1, vs.width() ), flow->m_x8 );
    m_engine->m_timer60->start( 0, TRUE );
    m_engine->dirty = FALSE;         /* d->dirty = FALSE */
}

void CTextEdit::showEvent(QShowEvent*)
{
    /* vendor @0x4ea75c (56 B): v1 = eng; v0 = [eng+120] & 2; if
     * (v0) TAIL updateLayout() (@0x4ea8c `jr t9`), else return. The
     * QWidget::showEvent base is SUPPRESSED (no base call). */
    if (m_engine->dirty)
        updateLayout();
}

void CTextEdit::clearSelection()
{
    /* Qt 2.3's QTextView::clearSelection (qtextview.cpp), 2026-12-18 */
    if ( !m_engine->selection )
        return; // nothing to do
    m_engine->selection = FALSE;
    CRichTextIterator it( *richText() );
    it.goTo( m_engine->m_anchorC108 );
    int y = it.lineGeometry().bottom();
    it.goTo( m_engine->m_anchorB96 );
    if ( y - it.lineGeometry().top()  >= visibleHeight() )
        viewport()->update();
    else {
        QRect r = it.lineGeometry();
        while ( it.position() < m_engine->m_anchorC108 && it.right() ) {
            r = r.unite( it.lineGeometry() );
        }
        updateContents( r );
    }
}

void CTextEdit::doAutoScroll()
{
    /* Qt 2.3's QTextView::doAutoScroll (qtextview.cpp), 2026-12-18 */
    QPoint pos = viewport()->mapFromGlobal( QCursor::pos() );
    if ( pos.y() < 0 )
        scrollBy( 0, -32 );
    else if (pos.y() > visibleHeight() )
        scrollBy( 0, 32 );
    doSelection( pos );
}

/* ---- round 8dK: CTextEdit::doSelection — **THE FULL STRUCTURAL
 * DECODE (investigation round — the implementation PENDING)**.
 * Vendor @0x4e97f8 (1852 B / 463 inst, _ZN9CTextEdit11doSelection
 * ERK6QPoint — the ONLY caller: doAutoScroll @0x4e9fec; no direct
 * calls). THE ALGORITHM (the machine, block by block):
 *
 *   1. PROLOGUE (@0x4e9830-4e9880): contentsX() — **result DISCARDED**
 *      (the vendor artifact — the second call); x = contentsY() +
 *      point.x(); y = contentsY() + point.y() — **THE FORMULA BUG**
 *      (BOTH use contentsY — the contentsX result is never used —
 *      transcribe-literal target for the future impl). The cache
 *      check: if (x == [eng+76] && y == [eng+80]) — **the m_cacheX76/
 *      m_cacheY80 pair (the 8dK identification)** — the same-point
 *      path (step 5).
 *   2. THE ITERATOR SETUP (@0x4e9884-4e98d8): it1 = CRichTextIterator
 *      (*richText()) — the STACK local @sp+184 (the 8dI layout:
 *      doc@184, fc@192, stack@304, dirty@328); it1.goTo(QPoint(x,y)
 *      @sp+24); **flag120 |= 1** (bit 0 — the selection-active flag —
 *      @0x4e98cc-d8).
 *   3. THE ANCHOR GATES (@0x4e98dc-4e9a24): pos = it1.position()
 *      (SRET @sp+104); **if (pos != m_anchorB96) { pos2 =
 *      position(); if (pos2 == m_anchorC108) → the teardown+edge-
 *      timer path (step 6); if (!(pos3 < m_anchorA84)) → 4e9d84;
 *      m_anchorB96 = pos3; m_anchorC108 = m_anchorA84 (the C ← A
 *      copy) → the walk section (step 4) } — the three CQtTriple
 *      anchors (the 8dK m_anchorA84/B96/C108 identification — the
 *      operator!=/< gates @0x4e98f8/4e9a10/4e9a48 with the a1 =
 *      engine+96/+108/+84 addiu legs). The 4e9d84 variant (pos >=
 *      A): **m_anchorB96 = m_anchorA84 (the rotation) + position()
 *      again → b 4e9aac (the walk section)**.
 *   4. THE WALK SECTION (@0x4e9aac-4e9ce0): it2 = CRichTextIterator
 *      (*richText()) — @sp+344 (fc@352, stack@464); **it2.goTo
 *      (&m_cacheX76) — the CACHED point as the QPoint** (@0x4e9ae4 —
 *      the anchor-point iterator); accum (QRect @sp+164) =
 *      it2.lineGeometry(); accum = accum.unite(it1.lineGeometry());
 *      **loop 1**: while (it1.position() < it2.position()) { if
 *      (!it1.right(FALSE)) break-to-check; accum = accum.
 *      unite(it1.lineGeometry()); } — **loop 2**: while (it2.
 *      position() < it1.position()) { if (!it2.right(FALSE)) → tail;
 *      accum = accum.unite(it2.lineGeometry()); } — **the bidirectional
 *      selection-span walk** (the two iterators converge; the united
 *      line geometries = the selection rect). THE TAIL:
 *      m_cacheY80 = y; m_cacheX76 = x (@0x4e9cec-f0); **repaintContents
 *      (accum, FALSE)** (@0x4e9cf8-4e9d04 — the a2 = zero delay).
 *   5. THE SAME-POINT PATH (@0x4e996c-4e99d4): if (point.y < 0 ||
 *      visibleHeight() < point.y) → **m_timer64->start(100)** (the
 *      autoscroll edge timer — @0x4e9994-4e99a4 — the a1 = 100 li +
 *      the a2 = zero delay); else → 4e9d64: **m_timer64->stop()**
 *      (@0x4e9d64-4e9d74) → the epilogue return.
 *   6. THE TEARDOWN BLOCKS (@0x4e9914-4e9960 + @0x4e9d0c-4e9d5c):
 *      ~it1/~it2 inlined — **[stack] = _ZTV5QListIN17CRichText
 *      Iterator4ItemEE+8 + the call [gp-slot 0x644d9c] + QGListD2 +
 *      ~CRichTextFormatter(&fc)** — [AUDIT 2026-12-18: SUPERSEDED —
 *      0x644d9c is a loader-bound global .got entry = QGList::clear(),
 *      i.e. the inlined ~QList<T>() { clear(); } — NO crash; our
 *      automatic ~QList does the same.] **THE (former) ANOMALY: the 0x644d9c slot
 *      = 0 in the file with NO .rel.dyn entry (verified: the raw
 *      .rel.dyn scan — 6040 entries — none at 0x644d9c/0x644da8) →
 *      the jalr jumps to 0 = CRASH — the same unresolved slot appears
 *      in QList<QObject>::D0 @0x460014 (D0 never runs — no heap
 *      QList<QObject> deletes — the dead-code escape) — **the vendor
 *      binary's own latent crash — NOT reproducible**; the walk path
 *      (step 4's tail) ALSO passes through both teardowns → the
 *      vendor's completed doSelection would crash → **the walk path
 *      is evidently never reached in the field** (doAutoScroll's
 *      garbage-this input — the 8dJ anomaly — makes the positions
 *      unpredictable; the anchor gates likely divert to step 5/6).
 *   7. THE s1-CLOBBER QUIRK: the edge-timer check (4e996c) uses s1 —
 *      point.y on the early-teardown paths, but **the it2 POINTER
 *      (sp+344) on the walk path** (s1 = it2 since @0x4e9ac0) →
 *      (visibleHeight < sp+344) always true → **the walk path always
 *      re-arms timer64->start(100)** (the register-reuse quirk —
 *      documented, NOT "fixed").
 *
 * **WHY THE STUB (the investigation-round decision)**: the crash slot
 * (not reproducible), the formula bug + the discarded contentsX
 * (literal-transcribe targets), the s1-clobber quirk, the two walk
 * variants + the three-anchor rotation (the exact A/B/C semantics
 * still fuzzy — the 4e9d84 rotation path's C handling unread in
 * full), and the DEAD-in-gate status (the only caller doAutoScroll
 * is timer-driven; the gate never fires timers) — per the project
 * doctrine ("comment-only investigation rounds acceptable when a
 * function is too tangled to implement safely"), the implementation
 * is DEFERRED. The 8dJ/8dK identifications (m_cacheX76/Y80 +
 * m_anchorA84/B96/C108 + flag120 bit 0) are the durable value. ---- */

/* ROUND 8dS — IMPLEMENTED (the 8dK decode realized). The deviations
 * per the precedent: (1) the formula bug LITERAL (x = contentsY() +
 * point.x() — the discarded contentsX() as a bare statement); (2) the
 * iterator teardowns = the AUTOMATIC destructors (the vendor's
 * QGList::clear() via .got [0x644d9c] is the inlined ~QList; the
 * machine's teardown ORDER (it2 → it1 → edge) vs the skeleton's
 * (it2 dtor → edge → it1 dtor) — order-irrelevant: the destructors
 * touch no timer/flag state); (3) the s1-CLOBBER quirk LITERAL: the
 * walk path's edge check uses the it2 POINTER on the machine →
 * (visibleHeight < sp+344) always true → **the walk path ALWAYS
 * timer64->start(100)** — transcribed as the unconditional start
 * (deterministic machine behavior — NOT "fixed"; the early paths
 * (same-point + pos==B/C) use point.y per the machine); (4) the
 * machine's FOUR position() calls in the gates — position() is PURE
 * between them (no iterator mutation) → ONE call ≡ (documented);
 * (5) the 4e9d84 path's C.b: the machine writes C.a/C.c but NOT C.b
 * (the stale value survives — LITERAL member-wise writes). */
void CTextEdit::doSelection(const QPoint& pos)
{
    /* Qt 2.3's QTextView::doSelection (qtextview.cpp:1144), 2026-12-18.
     * Replaces a hand decode that added contentsY() (not contentsX()) to
     * x, skipped selend's middle word, and restarted the scroll timer
     * on every call. d->cursor = m_cachePt76, selorigin/selstart/selend
     * = m_anchorA84/B96/C108, d->selection = bit 0 of m_flag120. */
    QPoint to( pos + QPoint( contentsX(), contentsY()  ) );
    if ( to != m_engine->m_cachePt76 ) {
        CRichTextIterator it( *richText() );
        it.goTo( to );
        m_engine->selection = TRUE;
        if ( (it.position() != m_engine->m_anchorB96) && (it.position()  != m_engine->m_anchorC108) ) {
            if ( it.position() < m_engine->m_anchorA84 ) {
                m_engine->m_anchorB96 = it.position();
                m_engine->m_anchorC108 = m_engine->m_anchorA84;
            } else {
                m_engine->m_anchorB96 = m_engine->m_anchorA84;
                m_engine->m_anchorC108 = it.position();
            }
            CRichTextIterator it2( *richText() );
            it2.goTo( m_engine->m_cachePt76 );
            QRect r = it2.lineGeometry();
            r = r.unite( it.lineGeometry() );
            while ( it.position() < it2.position() && it.right( FALSE ) )
                r = r.unite( it.lineGeometry() );
            while ( it2.position() < it.position() && it2.right( FALSE ) )
                r = r.unite( it2.lineGeometry() );
            m_engine->m_cachePt76 = to;
            repaintContents( r, FALSE );
        }
    }

    if ( pos.y() < 0 || pos.y() > visibleHeight() )
        m_engine->m_timer64->start( 100, FALSE );
    else
        m_engine->m_timer64->stop();
}

/* ---- round 8dU: clipboardChanged — the OUT-OF-LINE empty (the
 * vendor's 8 B `jr ra; nop` @0x4e5390 — the T symbol match; the
 * skeleton's former inline {} emitted none). ---- */

void CTextEdit::clipboardChanged()
{
}

void CTextEdit::focusInEvent(QFocusEvent*)
{
    /* Qt 2.3's QTextView::focusInEvent (qtextview.cpp), 2026-12-18 */
    setMicroFocusHint(width()/2, 0, 1, height(), FALSE);
}

void CTextEdit::focusOutEvent(QFocusEvent*)
{
    /* Qt's (empty) */
}

