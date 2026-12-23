/* CRichText cluster — skeleton bodies (rounds 8ba/8bf).
 * The vendor addresses/sizes are in crichtext.h; the real bodies land
 * with the cluster rounds (the parser, the formatter, the layout). */

#include "crichtext.h"
/* round 8dD — the draw-cluster includes: QColorGroup (cg.text()/
 * highlight()/highlightedText()) + QRegion (the copy/translate/
 * subtract) — QPainter/QWMatrix/PaintDeviceMetrics come via
 * crichtext.h's qpainter.h (8dg) chain */
#include <qpalette.h>
#include <qregion.h>
#include <qdrawutil.h>   /* round 8dF — qDrawPlainRect/qDrawShadePanel (the table draw border rendering) */

/* Qt's static helper (qrichtext.cpp:119; vendor local function @0x4ef550,
 * 40 B: return v / 96.0). Not inlined by the vendor's GCC (static, called
 * from five functions), so the printer scale paths call it. Added
 * 2026-12-18; the inline divisions it replaces had the same value. */
static double scale_factor( double v )
{
    return v/96;
}

/* The vendor's word-break helper — a FREE function (the GLOBAL symbol
 * _Z11isBreakablePK5QCharb). Callers: CRichText::parsePlainText
 * (@0x4f835c) + CRichTextFormatter::makeLineLayout (TWO sites
 * @0x4ffd54/0x500078) — the line-wrap logic. Non-static here to match
 * the vendor's external linkage. */
bool isBreakable( const QChar *c, bool checkNext = FALSE )
{
    /* Qt 2.3's qrichtext.cpp isBreakable, verbatim (2026-12-18). Ghidra's
     * decompile of @0x4f0e90 is this function, and it compiles
     * identically. The hand decode it replaces read the raw QChar bytes
     * and returned FALSE for ' ' (only '\n' broke a line), a behaviour
     * bug. Note: using the QChar inlines here perturbs GCC's unit-wide
     * state; atEndOfLine (2 lines), makeLineLayout (4) and the
     * QMap<QString,QString>::operator[] instance (58) then differ by
     * scheduling/register choice only (accepted). */
    char ch = c->latin1();
    if ( ! ch ) {
        // not latin1, need to do more sophisticated checks for asian fonts
        uchar row = c->row();
        if ( row < 0x11 ) // no asian font
            return FALSE;
        if ( row > 0x2d && row < 0xfb || row == 0x11 ) {
            if ( !checkNext )
                return TRUE;
            else
                return !(c+1)->isPunct();
        }
    } else {
        if ( ch == ' ' || ch == '\n' )
            return TRUE;
    }
    return FALSE;
}

CTextCharFormat::CTextCharFormat(const QFont& f, const QColor& c)
    : m_ref4(1), m_font8( f ), m_color12( c ), m_field24( 3 ), m_pointSize28( f.pointSize() ),
      m_backptr40(0), m_item44( 0 ), linkColor( TRUE )
{
    /* Qt 2.3's QTextCharFormat(font, color) (qrichtext.cpp), 2026-12-18 */
    createKey();
}

CTextCharFormat::~CTextCharFormat()
{
    /* D1 @0x4f99d0 (692 B), completed 2026-12-18: Qt's
     * QTextCharFormat::~QTextCharFormat — release the custom item
     * (QShared count at item+4 = m_flag4) and delete it when the count
     * reaches zero (vptr+4), clearing the pointer. The members then
     * auto-destruct. The dtor is VIRTUAL (round 8cs). */
    if (m_item44 && --m_item44->m_flag4 == 0) {
        delete m_item44;
        m_item44 = 0;
    }
}

void CTextCharFormat::createKey()
{
    /* Qt 2.3's QTextCharFormat::createKey (qrichtext.cpp), 2026-12-18 */
    QTextOStream ts( &m_key20 );
    ts
        << m_font8.pointSize() << "_"
        << m_font8.weight() << "_"
        << (int)m_font8.underline()
        << (int) m_font8.italic()
        << m_str32 << "_"
        << m_str36 << "_"
        << m_color12.pixel()
        << m_font8.family() << "_"
        <<(ulong) m_item44;
}

/* (2026-12-18) The round-8dt mtfColorEq helper, which claimed the
 * vendor's inline QColor equality was weaker than qcolor.h's, is gone:
 * Qt's `color_ != format.color_` with the stock header compiles to the
 * vendor's code exactly (the old decode had the operands swapped). */

CTextCharFormat CTextCharFormat::makeTextFormat( const QStyleSheetItem *style,
                                                   const QMap<QString,QString>& attr,
                                                   CTextCustomItem*  item ) const
{
    /* Qt 2.3's QTextCharFormat::makeTextFormat (qrichtext.cpp),
     * 2026-12-18. Field map: custom m_item44, color_ m_color12, font_
     * m_font8, logicalFontSize m_field24, stdPointSize m_pointSize28,
     * anchor_href/name m_str32/m_str36. */
    CTextCharFormat format(*this);
    format.m_item44 = item;
    bool changed = FALSE;
    if ( style ) {
        if ( style->name() == "font") {

            if ( attr.contains("color") ) {
                format.m_color12.setNamedColor( attr["color"] );
                format.linkColor = FALSE;
            }
            if ( attr.contains("size") ) {
                QString a = attr["size"];
                int n = a.toInt();
                if ( a[0] == '+' || a[0] == '-' )
                    n += format.m_field24;
                format.m_field24 = n;
                format.m_font8.setPointSize( format.m_pointSize28 );
                style->styleSheet()->scaleFont( format.m_font8, format.m_field24 );
            }
            if ( attr.contains("face") ) {
                QString a = attr["face"];
                if ( a.contains(',') )
                    a = a.left( a.find(',') );
                format.m_font8.setFamily( a );
            }
        } else {

            if ( style->isAnchor() ) {
                format.m_str32 = attr["href"];
                format.m_str36 = attr["name"];
                changed = TRUE;
            }

            if ( style->fontWeight() != QStyleSheetItem::Undefined )
                format.m_font8.setWeight( style->fontWeight() );
            if ( style->fontSize() != QStyleSheetItem::Undefined )
                format.m_font8.setPointSize( style->fontSize() );
            else if ( style->logicalFontSize() != QStyleSheetItem::Undefined ) {
                format.m_field24 = style->logicalFontSize();
                format.m_font8.setPointSize( format.m_pointSize28 );
                style->styleSheet()->scaleFont( format.m_font8, format.m_field24 );
            }
            else if ( style->logicalFontSizeStep() ) {
                format.m_field24 += style->logicalFontSizeStep();
                format.m_font8.setPointSize( format.m_pointSize28 );
                style->styleSheet()->scaleFont( format.m_font8, format.m_field24 );
            }
            if ( !style->fontFamily().isEmpty() )
                format.m_font8.setFamily( style->fontFamily() );
            if ( style->color().isValid() )
                format.m_color12 = style->color();
            if ( style->definesFontItalic() )
                format.m_font8.setItalic( style->fontItalic() );
            if ( style->definesFontUnderline() )
                format.m_font8.setUnderline( style->fontUnderline() );
        }
    }

    if ( item || m_font8 != format.m_font8 || changed || m_color12 != format.m_color12) // slight performance improvement
        format.createKey();
    return format;
}

CTextCharFormat::CTextCharFormat()
    : m_ref4(1), m_field24( 3 ), m_pointSize28( 12 ),
      m_item44( 0 ), linkColor( TRUE )
{
    /* Qt 2.3's QTextCharFormat() (qrichtext.cpp), 2026-12-18. The
     * vendor exports it (no caller in VLE). Like Qt it leaves parent
     * (+40) unset. */
}

CTextCharFormat::CTextCharFormat(const CTextCharFormat& format)
    : m_ref4(1), m_font8( format.m_font8 ), m_color12( format.m_color12 ),
      m_key20( format.m_key20 ),
      m_field24( format.m_field24 ),
      m_pointSize28( format.m_pointSize28 ),
      m_str32( format.m_str32 ),
      m_str36( format.m_str36 ),
      m_backptr40(0), m_item44( format.m_item44 ),
      linkColor( format.linkColor )
{
    /* Qt 2.3's QTextCharFormat copy ctor (qrichtext.cpp), 2026-12-18 */
    if ( m_item44 )
        m_item44->ref();
}

CTextParagraph::CTextParagraph(CTextParagraph* parent,
                               CTextFormatCollection* coll,
                               const CTextCharFormat& fmt,
                               const QStyleSheetItem* item)
    : m_parent0(parent), m_dict4(coll), m_fmt8(fmt), m_rich60(m_dict4),
      m_item76(const_cast<QStyleSheetItem*>(item))
{
    /* 2026-12-18: Qt's initializer list (qrichtext.cpp:1612; `text(
     * formats )` reads the member). The assignments below are gone.
     * vendor @0x50a918 (1004 B) — FULLY DECODED (round 8bn),
     * call-flow-level:
     *   [this+0] = parent (@0x50a95c — NO vptr: CTextParagraph is
     *   NOT polymorphic — no _ZTV14CTextParagraph exists, the +0
     *   slot is the parent arg);
     *   [this+4] = coll (@0x50a960 — the CTextFormatCollection* =
     *   the QDict<CTextCharFormat>* setText's teardown deletes);
     *   CTextCharFormat copy ctor → this+8 (@0x50a950-0x50a96c —
     *   the fmt member — OPAQUE in the skeleton (the vendor's
     *   CTextCharFormat size pending; the skeleton's empty type
     *   can't hold it — documented deviation: the copy is inert));
     *   CTextRichString(this+60, coll) (@0x50a978-0x50a984 — the
     *   m_rich60 member init-list entry; the vendor ctor @0x4efc64
     *   is the 20-B trivial coll store — the skeleton's inline
     *   equivalent);
     *   [this+76] = item (@0x50a988-0x50a990 — the 4th arg via the
     *   stack slot);
     *   the +80 map: the inline QMap default-ctor (@0x50a994-0x50aa28
     *   — new(12) QMapPrivate{count=1, node_count=0} + new(24)
     *   header node{leaf, data/key = shared_null refs} + [this+80]
     *   = sh @0x50aa18) — the m_attr80 member's AUTOMATIC
     *   construction is IDENTICAL (QMap() { sh = new QMapPrivate; });
     *   CTextParagraph::init() (@0x50aa2c — the field initializer —
     *   stub).
     * The EH cleanup region @0x50aaa4-0x50acd0 (the dtor cluster:
     * ~CTextRichString/~CTextCharFormat/deleteSelf/delete/QMap
     * Private::clear — unreachable in the normal flow: the only
     * entries are the makeSharedNull retries @0x50aa6c/0x50aa88
     * which rejoin @0x50aa04/0x50a9e8) NOT reproduced. */
    /* ROUND 8eA FIX: the coll store (the machine's [this+4] = coll
     * @0x50a960 — the 8bn map — the skeleton's `= 0` was an
     * approximation that would hand parse's children a NULL coll →
     * the rich-string insert's format registration would null-deref) */
    init();
}

CTextParagraph::CTextParagraph(CTextParagraph* parent,
                               CTextFormatCollection* coll,
                               const CTextCharFormat& fmt,
                               const QStyleSheetItem* item,
                               const QMap<QString, QString>& attr)
    : m_parent0(parent), m_dict4(coll), m_fmt8(fmt), m_rich60(coll),
      m_item76(const_cast<QStyleSheetItem*>(item)), m_attr80(attr)
{
    /* 2026-12-18: Qt's initializer list (qrichtext.cpp:1604) —
     * attributes_(attr) is a shared copy; ours default-constructed the
     * map (two allocations) and then assigned it. */
    /* vendor @0x50b370 (640 B) — the 5-arg variant (+ the QMap
     * attribute map → the +80 member — the map arg replaces the
     * default-ctor) used by the dead 9-arg CRichText ctor @0x515188
     * (no callers — documented not reproduced). SKELETON stub.
     * APPROXIMATE. */
    /* ROUND 8eA FIX: the item + the attr map (the stub dropped BOTH —
     * parse's block branch creates subparagraphs through THIS ctor and
     * immediately reads subparagraph->m_item76->displayMode() — the
     * uninitialized +76 would crash; the 4-arg ctor's pattern: the
     * const_cast store) */
    init();
}

/* The vendor's global paragraph counter — the .bss word @0x647EAC
 * (accessed via the [0x6446FC] data.rel.ro base slot + 32452 —
 * @0x50a2e8-0x50a300). */
static int s_paragraphId;

void CTextParagraph::init()
{
    /* vendor @0x50a2ac (1644 B) — decoded to the field-init + the
     * attribute PATTERNS (round 8bo; the full attribute
     * interpretation pending):
     *  - the global counter: v1 = s_paragraphId; [this+108] = v1;
     *    [this+104] = 1 (byte); s_paragraphId = v1+1
     *    (@0x50a2e8-0x50a300);
     *  - the zeroes: [this+88] = [this+92] = [this+84] = [this+96] =
     *    0 (@0x50a304-0x50a310 — the list pointers + +96); [this+100]
     *    = 0 (the height); [this+105] = 0 (byte @0x50a318);
     *    [this+112] = 0 (@0x50a50c — before the 'clear' leg);
     *  - the flow: [this+120] = 0 then IF (parent) [this+120] =
     *    parent->flow() — the FLOW INHERITANCE (@0x50a31c beqz skip
     *    — the zero in the delay slot @0x50a320; the CRichText root
     *    passes parent = 0);
     *  - [this+116] = -1 — the ALIGNMENT default (@0x50a344/0x50a350);
     *  - the attribute phase (round 8bs INVESTIGATION — the strings
     *    are now IDENTIFIED, the full dispatch is still PENDING):
     *    the string base = 0x5d0000 (= s6 = [gp-32736] = [0x644700];
     *    the SAME base eatCloseTag's format strings use). The six
     *    attribute/value strings:
     *        'align'  = base+2032 = 0x5d07f0
     *        'center' = base+2148 = 0x5d0864
     *        'clear'  = base+1788 = 0x5d06fc
     *        'both'   = base+1796 = 0x5d0704
     *        'left'   = base-12504 = 0x5ccf28   (a DIFFERENT, lower
     *        'right'  = base-12576 = 0x5ccee0    string pool)
     *    — so the 8bo "left/right/justify?" guess was HALF-right:
     *    'left'/'right' DO exist, 'justify' does NOT.
     *    'align' (@0x50a34c): the inlined QMap find (the operator<
     *    node walk @0x50a37c-0x50a3d4) → if found: value.lower()
     *    (@0x50a460) → operator==(QString, char const*) "center"
     *    (@0x50a48c-0x50a498) → **[this+116] = 36** (@0x50a4a8/
     *    0x50a4ac — 0x24); the NOT-center leg → @0x50a790.
     *    The value compares: 'right' @0x50a7a4 (→ the @0x50a7b4
     *    `li v0,2` + @0x50a7bc `sw v0,116` → +116 = 2, then b
     *    @0x50a4b0); 'left' @0x50a724 (→ the @0x50a738 `li v0,1` +
     *    @0x50a73c `sw v0,112` → **+112** = 1 — a DIFFERENT field!);
     *    'both' @0x50a828 (→ the @0x50a83c/0x50a868 `li v0,3`).
     *    The full dispatch is TANGLED (the branches interleave
     *    @0x50a71c/0x50a790/0x50a7d0/0x50a7f8/0x50a828 with the
     *    `li v0,1` beqz-delay-slot traps + the +112-vs-+116 field
     *    split) — a fragment reading is UNRELIABLE, so the exact
     *    value→field mapping (+116 ∈ {-1 default, 36 center, 2, 3};
     *    +112 ← 'left'?) stays PENDING a dedicated full trace.
     *    'clear' (@0x50a508/0x50a690): the find → ... pending (the
     *    +112 zero @0x50a50c precedes it).
     * RESOLVED 2026-12-18: the whole function is Qt 2.3's
     * QTextParagraph::init (qrichtext.cpp:1620) — center = AlignCenter
     * (0x24), right = AlignRight (2), else AlignLeft (1), all into
     * +116; clear: left/right/both|all = 1/2/3 into +112 (default 0).
     * The "+112 = 1 for left" fragment above was the clear leg. */
    m_id108 = s_paragraphId++;
    m_flag104 = 1;
    /* the tree links (8ci — +84/+88/+92 = firstChild/prevSibling/
     * nextSibling); the vendor stores +88, +92, +84 (Qt's chained
     * `child = next = prev = 0`). Written as three statements: the
     * chained form gives the same init but costs parseTable 28 lines
     * of register allocation (2026-12-20) */
    m_prevSibling88 = 0;
    m_nextSibling92 = 0;
    m_firstChild84 = 0;
    m_origin96 = 0;                    /* +96 named 8dc (the Y origin) */
    m_height100 = 0;
    m_flag105 = 0;
    m_flow120 = 0;
    if (m_parent0)
        m_flow120 = m_parent0->flow();
    m_align116 = -1;                   /* QStyleSheetItem::Undefined */

    if (m_attr80.contains("align")) {
        QString s = m_attr80["align"].lower();
        if (s == "center")
            m_align116 = Qt::AlignCenter;
        else if (s == "right")
            m_align116 = Qt::AlignRight;
        else
            m_align116 = Qt::AlignLeft;
    }

    m_clear112 = CTextCustomItem::ClearNone;
    if (m_attr80.contains("clear")) {
        QString s = m_attr80["clear"].lower();
        if (s == "left")
            m_clear112 = CTextCustomItem::ClearLeft;
        else if (s == "right")
            m_clear112 = CTextCustomItem::ClearRight;
        else if (s == "both" || s == "all")
            m_clear112 = CTextCustomItem::ClearBoth;
    }
}

/* The vendor's default item: new(4) QStyleSheetItem((QStyleSheet*)0,
 * QString("")) @0x5175ac-0x5175d8 — the sheet = NULL (the delay-slot
 * `move a1,zero` @0x5175d8), the name = '' (@0x5cf380 via the
 * QString(const char*) ctor). QStyleSheetItem = the 4-B handle
 * (new(4)). */

CRichText::CRichText(const QString& doc, const QFont& font,
                     const QString& context, int margin,
                     const QMimeSourceFactory* factory, const QStyleSheet* sheet)
    : CTextParagraph( 0, new CTextFormatCollection(),
                      CTextCharFormat( font, QColor() ), new QStyleSheetItem(0,"") )
{
    /* Qt 2.3's QRichText ctor (qrichtext.cpp:358), 2026-12-18 */
    m_item132 = (QStyleSheetItem*)m_item76;
    m_context128 = context;

    // for access during parsing only
    m_factory140 = factory? factory : QMimeSourceFactory::defaultFactory();
    // for access during parsing only
    m_ss136 = sheet? sheet : (QStyleSheet*)QStyleSheet::defaultSheet();

    int pos = 0;

    //set up base style

    m_item132->setDisplayMode(QStyleSheetItem::DisplayBlock);
    m_item132->setFontFamily( font.family() );
    m_item132->setFontItalic( font.italic() );
    m_item132->setFontUnderline( font.underline() );
    m_item132->setFontWeight( font.weight() );
    m_item132->setFontSize( font.pointSize() );
    m_item132->setLogicalFontSize( 3 );
    m_item132->setMargin( QStyleSheetItem::MarginAll, margin );

    m_flag148 = TRUE;
    init( doc, pos );

    // clear references that are no longer needed
    m_factory140 = 0;
    m_ss136 = 0;
}

CRichText::CRichText(const QMap<QString, QString>& attr, const QString& source,
                     int& pos, const QStyleSheetItem* basestyle,
                     const CTextCharFormat& fmt, const QString& context,
                     int margin, const QMimeSourceFactory* factory,
                     const QStyleSheet* sheet)
    : CTextParagraph(0, new CTextFormatCollection(),
                     CTextCharFormat(fmt), new QStyleSheetItem(*basestyle), attr)
{
    /* vendor @0x515188 (772 B, 193 inst) — round 8dy, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :395-424 (QRichText's 9-arg ctor — transcribed verbatim; attr/
     * doc/pos/basestyle/fmt/context/margin/factory/sheet; valid →
     * m_flag124 (set by init), contxt → m_context128, base →
     * m_item132, sheet_ → m_ss136, factory_ → m_factory140,
     * keep_going → m_flag148). THE MACHINE MATCHES leg for leg:
     *   - the new(32) CTextFormatCollection @0x5151c4-0x515200;
     *   - the CTextCharFormat(fmt) COPY TEMP @sp+32 @0x515204-0x515218
     *     (the mem-init `QTextCharFormat(fmt)` — the D1 @0x51527c
     *     right after the base-ctor call ≡ the C++ temp lifetime);
     *   - **the new(4) QStyleSheetItem(*basestyle)** @0x515220-0x515248
     *     — the **4 bytes are CORRECT: QStyleSheetItem = the PIMPL
     *     handle {QStyleSheetItemData* d}** (qstylesheet.h — the
     *     class : public Qt, one private member; the copy ctor is
     *     PUBLIC @qstylesheet.h:58; the accessors delegate to d);
     *   - the 5-arg base ctor @0x51525c (the skeleton's STUB — the
     *     chain gate-dead via the cell-ctor stub);
     *   - the m_context128 null-init (the shared_null ref++ dance
     *     @0x51529c-0x5152ac — the skeleton's QString member default
     *     ctor = automatic) + **m_item132 = m_item76** (base =
     *     (QStyleSheetItem*)style — the source's cast is for the
     *     const style member; the skeleton's m_item76 is already
     *     non-const @0x5152b4) + m_context128 = context (the
     *     operator= @0x5152bc);
     *   - the factory_/sheet_ ternaries @0x5152d0-0x5152e0 (the
     *     null legs → the defaultFactory @0x5153a0 / defaultSheet
     *     @0x515384 calls — the const_cast bridges per the 6-arg
     *     ctor's pattern);
     *   - base->setDisplayMode(DisplayBlock = 0) @0x5152e4 +
     *     base->setMargin(MarginAll = 4, margin) @0x5152fc;
     *   - **m_flag148 = FALSE (keep_going)** @0x515310 (the sb zero —
     *     the BYTE store ≡ the char member; the 6-arg ctor sets
     *     TRUE @0x51782c — the init branches: FALSE → the single
     *     parse, TRUE → the recovery loop);
     *   - **init(source, pos) with the params flowing STRAIGHT in**
     *     @0x515314-0x515324 (the 8cy note: the 2nd/3rd params —
     *     NOT a local — unlike the 6-arg ctor's local state);
     *   - m_ss136 = 0 / m_factory140 = 0 @0x515330-34 (the tail —
     *     "clear references that are no longer needed").
     * The EH/unwind region @0x5153c4+ (the ~CTextParagraph D2 + the
     * deletes + the D1s — unreachable in the normal flow) NOT
     * reproduced. THE ONLY CALLER: the cell-ctor @0x51555c (the
     * new(156) — the chain gate-dead via the cell-ctor stub). */
    m_item132 = m_item76;           /* base = (QStyleSheetItem*)style */
    m_context128 = context;         /* contxt = context */

    // for access during parsing only
    m_factory140 = factory? factory : QMimeSourceFactory::defaultFactory();
    // for access during parsing only
    m_ss136 = sheet? sheet : (QStyleSheet*)QStyleSheet::defaultSheet();

    m_item132->setDisplayMode(QStyleSheetItem::DisplayBlock);
    m_item132->setMargin(QStyleSheetItem::MarginAll, margin);

    m_flag148 = FALSE;              /* keep_going = FALSE */
    init(source, pos);

    // clear references that are no longer needed
    m_factory140 = 0;
    m_ss136 = 0;
}

CRichText::~CRichText()
{
    /* vendor @0x5031f4 (396 B) — FULLY DECODED (round 8bp):
     *   if ([this+76] item): ~QStyleSheetItem (D1 @0x503224) +
     *     operator delete (@0x50323c) — the item IS owned here;
     *   if ([this+120] flow): ~CTextFlow (D1 @0x503260) + operator
     *     delete (@0x503278) — the flow IS owned here (the root's
     *     flow — parse creates it; the children INHERIT the pointer
     *     (init @0x50a31c) but are not CRichTexts);
     *   the +128 context QString member dtor (@0x50328c-0x5032cc —
     *   the dead-path family; the skeleton's QString member destroys
     *   automatically);
     *   TAIL CTextParagraph::~CTextParagraph (D2 @0x5032d8 — the 944 B
     *   base chain: pending).
     * NOTE: the +4 collection is NOT deleted here — setText's teardown
     * deletes it separately (@0x4ed654-0x4ed698).
     * ROUND 8dX CONFIRMATION: the machine's [132] leg reads
     * m_item132 — **≡ m_item76 (the SAME pointer — m_item132 =
     * m_item76 in BOTH ctors)** — delete(m_item76) ≡ delete(m_item132)
     * ✓; the ownership PROVEN: the 6-arg's base arg = crNewDefaultItem()
     * (the NEW item) + the 9-arg's = new QStyleSheetItem(*basestyle)
     * → the owned new item in EVERY CRichText (the children's [132]
     * copies are BORROWED (m_rootItem144) — ~CTextParagraph does NOT
     * delete [132] (8bt) → no double-free ✓); the flow: the root's
     * parent0 = 0 → the @627 borrow skipped → the @860 new → owned ✓;
     * the [128] leg = the automatic QString dtor ≡ (the machine's
     * double-leg = the freed-memory-ref artifact); the D2 tail = the
     * automatic base dtor (the 8dW children loop) ✓. ---- */
    /* Qt's ~QRichText (qrichtext.cpp:456), 2026-12-18: the vendor
     * reads +132 (base), not +76 (the same pointer after the ctors);
     * then the +128 context and ~CTextParagraph run automatically */
    delete m_item132;
    delete m_flow120;
}

bool CRichText::space_;   /* the vendor's static char @0x647ec0 (.bss) */

/* Qt 2.3's QRichText::append (qrichtext.cpp:505). Uncalled in VLE. */
void CRichText::append(const QString& txt, const QMimeSourceFactory* factory,
                       const QStyleSheet* sheet)
{
    // for access during parsing only
    m_factory140 = factory? factory : QMimeSourceFactory::defaultFactory();
    // for access during parsing only
    m_ss136 = sheet? sheet : (QStyleSheet*)QStyleSheet::defaultSheet();
    // for access during parsing only
    space_ = FALSE;
    int pos = 0;
    lastChild()->invalidateLayout(); // fix bottom border
    parse(this, m_item76, 0, m_fmt8, txt, pos);
    // clear references that are no longer needed
    m_factory140 = 0;
    m_ss136 = 0;
}

void CRichText::init(const QString& doc, int& pos)
{
    /* Qt 2.3's QRichText::init (qrichtext.cpp:422), 2026-12-18 */
    if ( !m_flow120 )
        m_flow120 = new CTextFlow();

    m_rootItem144 = m_ss136->item("");

    m_flag124 = TRUE;
    // for access during parsing only
    space_ = FALSE;
    if ( !m_flag148 )
        parse(this, m_item76, 0, m_fmt8, doc, pos);
    else  do {
        parse(this, m_item76, 0, m_fmt8, doc, pos);
        // missplaced close tags may kick us out of the parser (auto
        // recover failure), simply jump over the tag and continue
        // until the very end
        int oldpos = pos;
        if ( pos < (int) doc.length()-1
             && (hasPrefix(doc, pos, QChar('<')) ) ) {
            if ( hasPrefix(doc, pos+1, QChar('/')) )
                (void) parseCloseTag( doc, pos );
            else {
                QMap<QString, QString> attr;
                bool emptyTag = FALSE;
                (void) parseOpenTag( doc, pos, attr, emptyTag );
            }
        }
        if ( pos == oldpos )
            pos++;
    } while ( pos < (int) doc.length()-1 );
    m_exit152 = 0;
}

bool CRichText::parse(CTextParagraph* par, const QStyleSheetItem* item,
                      CTextParagraph* par2, CTextCharFormat fmt,
                      const QString& source, int& state,
                      QStyleSheetItem::WhiteSpaceMode wsm)
{
    /* vendor @0x5108dc (16040 B, 4010 inst) — round 8eA, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :522-708 (QRichText::parse — the largest function in the
     * cluster; transcribed VERBATIM with the THREE MACROS EXPANDED —
     * the vendor qrichtext.cpp:480-505: ENSURE_ENDTOKEN / CLOSE_TAG /
     * PROVIDE_DUMMY). THE MEMBER MAPPING: valid → m_flag124,
     * current → par, curstyle → item, dummy → par2, doc → source,
     * pos → state, formats → m_dict4, nullstyle → m_rootItem144
     * (the QRichText member @+144 — qrichtext_p.h:664 — AFTER
     * factory_@+140, space_ static), style → m_item76, child →
     * m_firstChild84, next → m_nextSibling92, prev → m_prevSibling88,
     * text → m_rich60, format (the member) → m_fmt8 (the 8eA REAL
     * member — the m_opaque8 cast era OVER), attributes_ →
     * m_attr80, contxt → m_context128, factory_ → *m_factory140,
     * sheet_ → m_ss136, id → m_id108, qt_text_paragraph_id →
     * s_paragraphId (the 8bn file-static — the vendor's .bss @0x647EAC).
     *
     * THE MACHINE MATCHES (the call inventory of the 4010 inst):
     *   - the space_ static ×6 (the _ZN9CRichText6space_E accesses);
     *   - hasPrefix ×10, eatSpace ×8, eatCloseTag ×3 (the CLOSE_TAG
     *     ×2 + the block branch's inline sloppy copy);
     *   - the CTextParagraph 4-arg ctor ×6 (the PROVIDE_DUMMY ×3
     *     expansions + the table/block dummy + the text-branch dummy)
     *     + the 5-arg ctor ×1 (the subparagraph — the 8eA stub fix
     *     lands HERE: the item + attr stores);
     *   - **the parse RECURSION ×2** (the block + container branches)
     *     — **the RETURN IS TESTED: s0 = v0 @0x512a5c + the D1 +
     *     the beqz s0 @0x512a74** — parse RETURNS bool on the
     *     machine (the 8bh "void return" note applied ONLY to the
     *     outer init call sites — which ignore the result);
     *   - whiteSpaceMode ×4 (the 2 recursion ternaries × the
     *     twice-call idiom), isAnchor ×1, selfNesting ×1,
     *     allowedInContext ×1, the item CONST overload ×1
     *     (_ZNK11QStyleSheet4item — the call-site const-cast), ascii
     *     ×2 (the sprintf warning), name ×2, displayMode ×14
     *     (the ENSURE_ENDTOKEN expansions + the block branch),
     *     eq(QString,const char*) ×4 ("br"/"title"/"table" + the
     *     curstyle->name() compare), operator+=(QChar) ×1 (the
     *     title branch's title += source[state]), the CTextLineBreak
     *     ctor ×1, the CTextParagraph D1 ×1 (the DisplayNone
     *     delete), parsePlainText/parseCloseTag/parseOpenTag/
     *     parseTable ×1 each, makeTextFormat (the 8dt impl) + the
     *     **sheet_->tag vtable+60 call @0x510d5c** (the return cast
     *     to CTextCustomItem* — the vendor's app-local class rename
     *     makes the libqte QTextCustomItem* layout-compatible),
     *     the ownLine/placeInline vtable calls on custom, s_paragraphId
     *     (the table branch's reserved_id), the +80 attr write
     *     (attributes_), the +108 id write (dummy->id).
     *
     * THE TYPE BRIDGES (the skeleton's renames vs the Qt headers):
     *   - m_ss136 is NON-const (QStyleSheet*) but the machine binds
     *     the CONST item() overload → the call-site cast (the init's
     *     established pattern);
     *   - QStyleSheet::tag returns QTextCustomItem* (the incomplete
     *     Qt type) → the C-style cast to CTextCustomItem* (the
     *     pointer cast — layout-compatible per the vendor's rename);
     *   - subparagraph->format → subparagraph->m_fmt8 (the +8 fmt
     *     member — 8cf's layout; the 8eA real member);
     *   - makeTextFormat's 3rd arg: the header default (= 0, 8eA) —
     *     the 2-arg form in the table/block/container branches.
     *
     * THE MACROS (expanded inline — the vendor qrichtext.cpp:480-
     * 505): ENSURE_ENDTOKEN = the DisplayBlock/DisplayListItem
     * "\n" append to (dummy?dummy:current)->text; CLOSE_TAG = the
     * eatSpace + the recoverPos + the valid = (hasPrefix('<') &&
     * hasPrefix('/') && eatCloseTag) + the !valid → rewind + valid =
     * TRUE + return TRUE; PROVIDE_DUMMY = the child-tail dummy
     * creation + the sibling-chain append. The block branch's CLOSE_TAG
     * copy is the SLOPPY variant (recover = TRUE instead of return
     * TRUE — the source's own asymmetry). */
    if ( wsm != QStyleSheetItem::WhiteSpacePre && !space_ )
        space_ = !eatSpace(source, state);
    while ( m_flag124 && state < int(source.length()) ) {
        int beforePos = state;
        if (hasPrefix(source, state, QChar('<')) ){
            if (hasPrefix(source, state+1, QChar('/'))) {
                /* ENSURE_ENDTOKEN */
                if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                     || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                }
                if ( item->isAnchor() ) {
                    /* PROVIDE_DUMMY */
                    if ( par->m_firstChild84 && !par2 ) {
                        par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                        CTextParagraph* it = par->m_firstChild84;
                        while ( it->m_nextSibling92 )
                            it = it->m_nextSibling92;
                        it->m_nextSibling92 = par2;
                        par2->m_prevSibling88 = it;
                    }
                    (par2?par2:par)->m_rich60.append( "", fmt );
                }
                return true;
            }
            QMap<QString, QString> attr;
            bool b = false;
            QString tagname = parseOpenTag(source, state, attr, b);

            const QStyleSheetItem* nstyle =
                m_ss136->item(tagname);
            if ( nstyle && !nstyle->selfNesting() && ( tagname == item->name() ) ) {
                state = beforePos;
                /* ENSURE_ENDTOKEN */
                if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                     || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                }
                return false;
            }
            if ( nstyle && !nstyle->allowedInContext( item ) ) {
                QString msg;
                msg.sprintf( "QText Warning: Document not valid ( '%s' not allowed in '%s' #%d)",
                         tagname.ascii(), par->m_item76->name().ascii(), state);
                m_ss136->error( msg );
                state = beforePos;
                /* ENSURE_ENDTOKEN */
                if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                     || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                }
                return false;
            }
            if ( !nstyle ) {
                if ( b )
                    continue;
                nstyle = m_rootItem144;
            }

            CTextCustomItem* custom = (CTextCustomItem*)m_ss136->tag( tagname, attr, m_context128, *m_factory140, b );
            if ( custom || tagname == "br") {
                /* PROVIDE_DUMMY */
                if ( par->m_firstChild84 && !par2 ) {
                    par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                    CTextParagraph* it = par->m_firstChild84;
                    while ( it->m_nextSibling92 )
                        it = it->m_nextSibling92;
                    it->m_nextSibling92 = par2;
                    par2->m_prevSibling88 = it;
                }
                if ( !custom && !attr.isEmpty() )
                    custom = new CTextLineBreak( attr );
                if ( custom ) {
                    (par2?par2:par)->m_rich60.append( "", fmt.makeTextFormat( nstyle, attr, custom ) );
                    if ( custom->ownLine() && custom->placeInline() ) {
                        (par2?par2:par)->m_rich60.append( "\n", fmt );
                        if ( wsm != QStyleSheetItem::WhiteSpacePre )
                            eatSpace(source, state);
                        space_ = false;
                    }
                } else { // br
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                    if ( wsm != QStyleSheetItem::WhiteSpacePre )
                        eatSpace(source, state);
                    space_ = false;
                }
            }
            else if ( tagname == "title" ) {
                QString title;
                while ( state < (int)source.length() ) {
                    if ( hasPrefix( source, state, QChar('<') ) &&
                         hasPrefix( source, state+1, QChar('/') ) &&
                         parseCloseTag( source, state ) == "title" )
                        break;
                    title += source[ state ];
                    ++state;
                }
                attr.replace( "title", title );
                m_attr80 = attr;
            }
            else if ( tagname == "table" ) {
                /* PROVIDE_DUMMY */
                if ( par->m_firstChild84 && !par2 ) {
                    par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                    CTextParagraph* it = par->m_firstChild84;
                    while ( it->m_nextSibling92 )
                        it = it->m_nextSibling92;
                    it->m_nextSibling92 = par2;
                    par2->m_prevSibling88 = it;
                }
                int reserved_id = s_paragraphId++;
                CTextCharFormat nfmt( fmt.makeTextFormat( nstyle, attr ) );
                custom = parseTable( attr, nfmt, source, state );
                (par2?par2:par)->m_rich60.append( "", fmt.makeTextFormat( nstyle, attr, custom ) );
                (par2?par2:par)->m_rich60.append( "\n", fmt );
                if ( custom->placeInline() ) {
                    // inline tables need to be at the end of a paragraph for proper selection handling
                    if ( !par->m_rich60.isEmpty() ){
                        par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                        par2->m_id108 = reserved_id;
                        par2->m_rich60 = par->m_rich60;
                        par->m_rich60.clear();
                        par->m_firstChild84 = par2;
                    }
                    par2 = 0;
                }
                /* CLOSE_TAG */
                (void) eatSpace(source, state);
                int recoverPos = state;
                m_flag124 = (hasPrefix(source, state, QChar('<'))
                         && hasPrefix(source, state+1, QChar('/'))
                         && eatCloseTag(source, state, tagname) );
                if (!m_flag124) {
                    state = recoverPos;
                    m_flag124 = true;
                    return true;
                }
                (void) eatSpace( source, state );
                space_ = false;
            }
            else if (nstyle->displayMode() == QStyleSheetItem::DisplayBlock
                || nstyle->displayMode() == QStyleSheetItem::DisplayListItem
                || nstyle->displayMode() == QStyleSheetItem::DisplayNone
                ) {

                if ( !par->m_rich60.isEmpty() ){
                    par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                    par2->m_rich60 = par->m_rich60;
                    par2->m_rich60.append( "\n", fmt );
                    par->m_rich60.clear();
                    par->m_firstChild84 = par2;
                }

                CTextParagraph* subparagraph = new CTextParagraph( par, m_dict4, fmt.makeTextFormat(nstyle,attr), nstyle, attr );

                if ( par == this && !par->m_firstChild84 && m_rich60.isEmpty() )
                    m_attr80 = attr; // propagate attributes

                bool recover = false;
                space_ = false;
                if (parse( subparagraph, nstyle, 0, subparagraph->m_fmt8, source, state,
                           nstyle->whiteSpaceMode() != QStyleSheetItem::WhiteSpaceNormal?
                           nstyle->whiteSpaceMode() : wsm) ) {
                    (void) eatSpace(source, state);
                    int recoverPos = state;
                    m_flag124 = (hasPrefix(source, state, QChar('<'))
                             && hasPrefix(source, state+1, QChar('/'))
                             && eatCloseTag(source, state, tagname) );
                    // sloppy mode, warning was done in eatCloseTag
                    if (!m_flag124) {
                        state = recoverPos;
                        m_flag124 = true;
                        recover = true;
                    }
                }
                if ( subparagraph->m_item76->displayMode() == QStyleSheetItem::DisplayNone ) {
                    // delete invisible paragraphs
                    delete subparagraph;
                } else {
                    // connect visible paragraphs
                    if ( !par->m_firstChild84 )
                        par->m_firstChild84 = subparagraph;
                    else {
                        CTextParagraph* it = par->m_firstChild84;
                        while ( it->m_nextSibling92 )
                            it = it->m_nextSibling92;
                        it->m_nextSibling92 = subparagraph;
                        subparagraph->m_prevSibling88 = it;
                    }
                    par2 = 0;
                }

                if ( recover ) {
                    /* ENSURE_ENDTOKEN */
                    if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                         || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                        (par2?par2:par)->m_rich60.append( "\n", fmt );
                    }
                    return true; // sloppy, we could return false to abort
                }
                (void) eatSpace(source, state);
                space_ = false;
            }
            else { // containers and empty tags
                if ( parse( par, nstyle, par2, fmt.makeTextFormat(nstyle, attr), source, state,
                            nstyle->whiteSpaceMode() != QStyleSheetItem::WhiteSpaceNormal?
                            nstyle->whiteSpaceMode() : wsm) ) {
                    /* CLOSE_TAG */
                    (void) eatSpace(source, state);
                    int recoverPos = state;
                    m_flag124 = (hasPrefix(source, state, QChar('<'))
                             && hasPrefix(source, state+1, QChar('/'))
                             && eatCloseTag(source, state, tagname) );
                    if (!m_flag124) {
                        state = recoverPos;
                        m_flag124 = true;
                        return true;
                    }
                    if ( par->m_firstChild84 && par->lastChild()->m_item76 == m_rootItem144 )
                        par2 = par->lastChild();
                    else
                        par2 = 0;
                    if ( wsm != QStyleSheetItem::WhiteSpacePre && !space_ )
                        space_ = !eatSpace( source, state ); // start of line, eat space
                }
            }
        }
        else { // plain text
            if ( par->m_firstChild84 && !par2 ) {
                par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                CTextParagraph* it = par->m_firstChild84;
                while ( it->m_nextSibling92 )
                    it = it->m_nextSibling92;
                it->m_nextSibling92 = par2;
                par2->m_prevSibling88 = it;
            }
            QString word = parsePlainText( source, state, wsm, true );
            if (m_flag124){
                (par2?par2:par)->m_rich60.append( word, fmt );
                space_ = word[(int)word.length()-1] != ' ';
            }
        }
    }
    /* ENSURE_ENDTOKEN */
    if ( item->displayMode() == QStyleSheetItem::DisplayBlock
         || item->displayMode() == QStyleSheetItem::DisplayListItem ){
        (par2?par2:par)->m_rich60.append( "\n", fmt );
    }
    return true;
}

QString CRichText::parseOpenTag(const QString& source, int& pos,
                                QMap<QString, QString>& attrs, bool& b)
{
    /* vendor @0x50757c (5168 B, 1288 inst) — round 8dw, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :1218-1290 (QRichText::parseOpenTag — the machine matches the
     * source at every spot-checked leg: the entry's *b = 0 @0x5075e8 +
     * pos = pos+1 @0x5075e4 + the hasPrefix(doc, pos+1, '!') @0x5075cc
     * (the QChar temp {0,33} @sp+48/49); the "--" QString temp @sp+56 +
     * the hasPrefix#2(doc, pos+2, "--") @0x50762c (str@5d085c); the
     * '=' branch: the pos++ @0x5078e4 + **eatSpace(doc, pos, FALSE)**
     * @0x5078e8 (the a3 = zero delay slot @0x5078fc ≡ the source's
     * 2-arg call → the includeNbsp = FALSE default — qrichtext_p.h's
     * `bool eatSpace(const QString&, int&, bool includeNbsp = FALSE)`)
     * + parseWord(doc, pos, TRUE, FALSE) for the value @0x507914 (the
     * stack args [sp+16] = 1 / [sp+20] = 0 @0x507904-0c); the statics:
     * **s_true @0x647ED8 = fromLatin1("true")** (the guard pair
     * @0x508314-0x50838c + the atexit thunk) + **term @0x647EDC =
     * fromLatin1("/>")** (the pair @0x508390-0x508408 — str@5d0714) —
     * the two function-local statics (the source's `static QString
     * term` + `static QString s_true` — declared mid-function after the
     * tag parseWord); the "-->" fromLatin1 @0x508208 (the comment
     * branch's NON-static `QString pref`); the attr.insert INLINED
     * (the QMapPrivateBase::rebalance @0x507f60 + the operator< ×3 +
     * the new(12) node blocks @0x5079bc/0x5079ec/0x507a60 + the
     * insertSingle surgery — the skeleton's attr.insert() = the
     * library call — same behavior); the terminator eats: the
     * eat('/') @0x507d7c + eat('>') @0x507da8 (the emptyTag path) /
     * the eat('>') @0x5081d0 (the normal path); the error-recovery
     * lookAhead('>') scan @0x5084a8 (NO valid check — the source's own).
     *
     * **THE MEMBER MAPPING (the source → the skeleton)**: valid =
     * **m_flag124** (the sticky flag — CORroborated by the eatCloseTag
     * source @qrichtext.cpp:1305-1320 matching the 8bq implementation
     * leg for leg: the warn1/warn2 "QText Warning: Document not valid"
     * messages + the `valid = valid && tag == open` ≡ the skeleton's
     * if/else) + sheet_ = m_ss136. **space_ = the STATIC bool member**
     * (qrichtext_p.h: `static bool space_` — the init's `space_ = FALSE`
     * @0x5149cc writes the byte via got[0x644F90] = **0x647EC0 = the
     * SAME ADDRESS as parseWord's term-static __cxa_guard** (the 8du
     * discovery) — THE ALIASING: the vendor's `space_ = FALSE` (init +
     * parse's `space_ = !eatSpace(...)`) resets parseWord's term guard
     * → the next parseWord re-initializes its term static (the leak +
     * atexit accumulation — the 8du quirk, now EXPLAINED: it is not
     * init-only — EVERY space_ = 0 write re-arms the guard; the
     * skeleton's separate function-local statics do not alias (the
     * documented deviation — the term VALUE stays "/>" either way,
     * unobservable)). The skeleton's `static char space_` = the vendor's
     * `static bool space_` (the byte ops ✓).
     *
     * THE TRANSCRIPTION (the source verbatim, the skeleton's names:
     * doc→source, attr→attrs, emptyTag→b, valid→m_flag124): */
    b = FALSE;
    pos++;
    if ( hasPrefix(source, pos, '!') ) {
        if ( hasPrefix( source, pos+1, "--")) {
            pos += 3;
            // eat comments
            QString pref = QString::fromLatin1("-->");
            while ( m_flag124 && !hasPrefix(source, pos, pref )
                        && pos < int(source.length()) )
                pos++;
            if ( m_flag124 && hasPrefix(source, pos, pref ) ) {
                pos += 3;
                eatSpace(source, pos, TRUE);
            }
            else
                m_flag124 = FALSE;
            b = TRUE;
            return QString();
        }
        else {
            // eat strange internal tags
            while ( m_flag124 && !hasPrefix(source, pos, QChar('>')) && pos < int(source.length()) )
                pos++;
            if ( m_flag124 && hasPrefix(source, pos, QChar('>')) ) {
                pos++;
                eatSpace(source, pos, TRUE);
            }
            else
                m_flag124 = FALSE;
            return QString();
        }
    }

    QString tag = parseWord(source, pos, TRUE, TRUE);
    eatSpace(source, pos, TRUE);
    static QString term = QString::fromLatin1("/>");
    static QString s_true = QString::fromLatin1("true");

    while (m_flag124 && !lookAhead(source, pos, '>')
            && ! (b = hasPrefix(source, pos, term) ))
    {
        QString key = parseWord(source, pos, TRUE, TRUE);
        eatSpace(source, pos, TRUE);
        if ( key.isEmpty()) {
            // error recovery
            while ( pos < int(source.length()) && !lookAhead(source, pos, '>'))
                pos++;
            break;
        }
        QString value;
        if (hasPrefix(source, pos, QChar('=')) ){
            pos++;
            eatSpace(source, pos);
            value = parseWord(source, pos, TRUE, FALSE);
        }
        else
            value = s_true;
        attrs.insert(key, value );
        eatSpace(source, pos, TRUE);
    }

    if (b) {
        eat(source, pos, '/');
        eat(source, pos, '>');
    }
    else
        eat(source, pos, '>');

    return tag;
}

/* ---- round 8dx — the parseTable support (the vendor qrichtext.cpp:
 * 711-719 — the static helper; the machine INLINES it into parseTable
 * as the QGList first/next walk @0x50fbe4/0x50fc58 + the raw cell word
 * reads ([cell+36] row, [cell+40] column, [cell+44] rowspan, [cell+48]
 * colspan — the 8dx accessor map) ---- */

static bool qt_is_cell_in_use( QList<CTextTableCell>& cells, int row, int col )
{
    for ( CTextTableCell* c = cells.first(); c; c = cells.next() ) {
        if ( row >= c->row() && row < c->row() + c->rowspan()
             && col >= c->column() && col < c->column() + c->colspan() )
            return TRUE;
    }
    return FALSE;
}

CTextCustomItem* CRichText::parseTable(const QMap<QString, QString>& attr,
                                       const CTextCharFormat& fmt,
                                       const QString& source, int& pos)
{
    /* vendor @0x50f31c (5568 B, 1392 inst) — round 8dx, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :721-793 (QRichText::parseTable — transcribed verbatim; doc →
     * source, valid → m_flag124, contxt → m_context128, factory_ →
     * m_factory140, sheet_ → m_ss136). THE MACHINE MATCHES at every
     * spot-checked leg:
     *   - the table = new CTextTable(attr) @0x50f358 (the new — the
     *     8cy sizeof-100 map);
     *   - tablebgcolor = attr["bgcolor"] (the const operator[] descent
     *     @0x50f414/0x50f45c + the copy ctor @0x50f484);
     *   - the multicells QList<CTextTableCell> (the QGList() @0x50f4e0
     *     — the Qt2 type-erased QList : QGList (qlist.h:46 — the
     *     template type only casts first()/next() to type* — the
     *     source's QList<QTextTableCell> holds POINTERS: the
     *     append(cell) takes the const type* ✓ the skeleton compiles
     *     the source verbatim);
     *   - (void) eatSpace(doc, pos) @0x50f520 with **a3 = ZERO**
     *     @0x50f534 (the includeNbsp = FALSE default — the 8dw
     *     declaration default);
     *   - the loop: the hasPrefix '<' @0x50f56c / the '/' @0x50f72c /
     *     the parseCloseTag @0x50f758 / the "table" compare (str@
     *     5d0894) @0x50f7e0-7ec → **pos = beforePos + return table**;
     *     the parseOpenTag @0x50f8c0 / the "tr" (str@5d089c) @0x50f944
     *     / the "td" (str@5d08a0) @0x50fbbc / the "th" (str@5d08a4)
     *     @0x510028;
     *   - the qt_is_cell_in_use INLINED: the QGList::first @0x50fbe4 +
     *     the next @0x50fc58 + the raw reads [cell+36] row / [cell+44]
     *     rowspan / [cell+40] column / [cell+48] colspan @0x50fbfc-
     *     0x50fc50 (the 8dx accessor map ≡);
     *   - sheet_->item(tagname) @0x50fc8c — **the CONST overload
     *     (_ZNK11QStyleSheet4itemERK7QString)** — the skeleton's
     *     m_ss136 is NON-const (QStyleSheet*) → the call-site cast to
     *     bind the const overload (the two overloads are behaviorally
     *     identical — qstylesheet.cpp:1140-1152: the name.isNull() →
     *     0 guard + the styles[name] lookup — but the machine's symbol
     *     is the const one);
     *   - the fmt.makeTextFormat(s, attr2, 0) @0x50fedc (the 8dt
     *     implementation — the sret local + the CTextCharFormat D1
     *     @0x50ff68 after the cell-ctor call);
     *   - **the new(68) + the cell-ctor call @0x50ff04-0x50ff48** (the
     *     11-arg mangled ctor — the header's 2091 "li a0,68" note —
     *     the STUB (the chain gate-dead via parse()));
     *   - the colspan<2/rowspan append check (the [cell+48] slti @
     *     0x50ff78-84) + the QGList::append @0x50ff8c + the **col +=
     *     cell->colspan()-1** @0x50ffa0-ffb8 (the [sp+212] col +
     *     [cell+48] - 1);
     *   - the valid byte-load (the lbu [this+124] @0x50f540 — the
     *     sticky-flag loop guard).
     * The DEPENDENCY STUBS: the CTextTable 1-arg ctor (the 8cy
     * field-init — the attr parse pending) + the cell-ctor STUB (the
     * m_rich28 = 0 — the vendor's new(156) + the CRichText 9-arg ctor
     * @0x515188 pending — the parse-family round). The eatSpace
     * includeNbsp=FALSE corner (the NBSP stop — the source's own
     * condition vs the skeleton's consume-while-isSpace + the machine's
     * stale-s3 quirk — the 8bg documented deviation). */
    CTextTable* table = new CTextTable( attr );
    int row = -1;
    int col = -1;

    QString rowbgcolor;
    QString rowalign;
    QString tablebgcolor = attr["bgcolor"];

    QList<CTextTableCell> multicells;

    QString tagname;
    (void) eatSpace(source, pos);
    while ( m_flag124 && pos < int(source.length()) ) {
        int beforePos = pos;
        if (hasPrefix(source, pos, QChar('<')) ){
            if (hasPrefix(source, pos+1, QChar('/'))) {
                tagname = parseCloseTag( source, pos );
                if ( tagname == "table" ) {
                    pos = beforePos;
                    return table;
                }
            } else {
                QMap<QString, QString> attr2;
                bool b = FALSE;
                tagname = parseOpenTag( source, pos, attr2, b );
                if ( tagname == "tr" ) {
                    rowbgcolor = attr2["bgcolor"];
                    rowalign = attr2["align"];
                    row++;
                    col = -1;
                }
                else if ( tagname == "td" || tagname == "th" ) {
                    col++;
                    while ( qt_is_cell_in_use( multicells, row, col ) ) {
                        col++;
                    }

                    if ( row >= 0 && col >= 0 ) {
                        const QStyleSheetItem* s =
                            m_ss136->item(tagname);
                        if ( !attr2.contains("bgcolor") ) {
                            if (!rowbgcolor.isEmpty() )
                                attr2["bgcolor"] = rowbgcolor;
                            else if (!tablebgcolor.isEmpty() )
                                attr2["bgcolor"] = tablebgcolor;
                        }
                        if ( !attr2.contains("align") ) {
                            if (!rowalign.isEmpty() )
                                attr2["align"] = rowalign;
                        }
                        CTextTableCell* cell  = new CTextTableCell( table, row, col,
                              attr2, s,
                              fmt.makeTextFormat( s, attr2, 0 ),
                              m_context128, *m_factory140, m_ss136, source, pos );
                        if ( cell->colspan() > 1 || cell->rowspan() > 1 )
                            multicells.append( cell );
                        col += cell->colspan()-1;
                    }
                }
            }

        } else {
            ++pos;
        }
    }
    return table;
}

QString CRichText::parseCloseTag(const QString& source, int& pos)
{
    /* vendor @0x4f8e3c (292 B) — FULLY DECODED (round 8bk):
     * *pos += 2 (skip "</" — @0x4f8e64-0x4f8e74);
     * QString ret = parseWord(source, pos, true, true) — the sret
     *   PASS-THROUGH (@0x4f8e8c — a0 = own sret, a1 = this, a2 =
     *   source, a3 = pos, [sp+16] = [sp+20] = 1; the result lands
     *   directly in parseCloseTag's return slot);
     * eatSpace(source, pos, true) (@0x4f8ea4 — a3 = 1 via the delay
     *   slot @0x4f8eb0);
     * eat(source, pos, QChar('>')) (@0x4f8ebc — the stack QChar
     *   {rw=0@32, cl=62@33} = QChar(0x003E) = '>' — the QChar
     *   {rw@0, cl@1} layout — the 8bk correction; the 8bh
     *   "byte-reversed" reading was WRONG);
     * return the parseWord result (v0 = s3 = sret @0x4f8edc).
     * The EH pad @0x4f8f00+ ([0x644E18] = _Unwind_Resume — 8bh). */
    pos += 2;
    QString ret = parseWord(source, pos, true, true);
    eatSpace(source, pos, true);
    eat(source, pos, QChar('>'));
    return ret;
}

bool CRichText::eatCloseTag(const QString& doc, int& pos, const QString& open)
{
    /* Qt 2.3's QRichText::eatCloseTag (qrichtext.cpp), 2026-12-18 */
    QString tag = parseCloseTag( doc, pos );
    if (!m_flag124) {
        QString msg;
        msg.sprintf( "QText Warning: Document not valid ( '%s' not closing #%d)", open.ascii(), pos);
        m_ss136->error( msg );
        m_flag124 = TRUE;
    }
    m_flag124 = m_flag124 && tag == open;
    if (!m_flag124) {
        QString msg;
        msg.sprintf( "QText Warning: Document not valid ( '%s' not closed before '%s' #%d)",
                     open.ascii(), tag.ascii(), pos);
        m_ss136->error( msg );
    }
    return m_flag124;
}

QString CRichText::parseWord(const QString& doc, int& pos, bool insideTag, bool lower)
{
    /* Qt 2.3's QRichText::parseWord verbatim (qrichtext.cpp:1124),
     * 2026-12-18 — doc.unicode() at each use, the "/>" static inside
     * the else branch. */
    QString s;

    if ((doc.unicode())[pos] == '"') {
        pos++;
        while ( pos < int(doc.length()) && (doc.unicode())[pos] != '"' ) {
            s += (doc.unicode())[pos];
            pos++;
        }
        eat(doc, pos, '"');
    }
    else {
        static QString term = QString::fromLatin1("/>");
        while( pos < int(doc.length()) &&
               ( !insideTag || ((doc.unicode())[pos] != '>' && !hasPrefix( doc, pos, term)) )
               && (doc.unicode())[pos] != '<'
               && (doc.unicode())[pos] != '='
               && !(doc.unicode())[pos].isSpace())
        {
            if ( (doc.unicode())[pos] == '&')
                s += parseHTMLSpecialChar( doc, pos );
            else {
                s += (doc.unicode())[pos];
                pos++;
            }
        }
        if (lower)
            s = s.lower();
    }
    m_flag124 = m_flag124 && pos <= int(doc.length());

    return s;
}

/* ---- round 8dv — the HTML entity table (the 8bu "container tangle"
 * RESOLVED via the SOURCE: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
 * :812-824 (html_map + qt_cleanup_html_map + map_insert) + 826-1091
 * (htmlMap — the 258-entry table transcribed VERBATIM from the vendor
 * source lines 831-1088: AElig 0x00c6 → zwnj 0x200c). MACHINE-VERIFIED:
 * the insert blocks @0x4f3a50+ match the source order exactly (the
 * `li v0,IMM` = the cl byte — the DECIMAL immediates (the 8dt lesson:
 * 43 = '+', not 'C') + the `sb` rw (0, or 3 for the Greek entries via
 * the hoisted `li s2,3`) ≡ QChar(hex); the name strings @0x5cffc8+ in
 * insertion order). The outlined map_insert @0x4f3208 (453 inst) = the
 * QCString(str) ctor + the QMap::insert DETACH (the ref>=2 copy dance —
 * DEAD for the static map: its ref stays 1) + the tree insert. ---- */

static QMap<QCString, QChar> *html_map = 0;   /* the vendor @0x647EEC (.bss) */

static void qt_cleanup_html_map()
{
    delete html_map;
    html_map = 0;
}

/* "Avoid bloat from excessive inlining." — the vendor comment
 * @qrichtext.cpp:819. */
static void map_insert(QMap<QCString, QChar>* map, const char* str, const QChar& ch)
{
    map->insert(str,ch);
}

QMap<QCString, QChar> *htmlMap();   /* the vendor: _Z7htmlMapv — global T
 * @0x4f391c; the ONLY two callers in the VLE binary = the 0x4f653c /
 * 0x4f671c slot loads = parseHTMLSpecialChar's two htmlMap() calls (the
 * source's find + end) — file-local usage in the skeleton (the same TU) */

// static ####################   (the vendor comment — kept)
QMap<QCString, QChar> *htmlMap()
{
    if ( !html_map ){
        html_map = new QMap<QCString, QChar>;
        qAddPostRoutine( qt_cleanup_html_map );

        map_insert( html_map,  "AElig", 0x00c6 );
        map_insert( html_map,  "Aacute", 0x00c1 );
        map_insert( html_map,  "Acirc", 0x00c2 );
        map_insert( html_map,  "Agrave", 0x00c0 );
        map_insert( html_map,  "Alpha", 0x0391 );
        map_insert( html_map,  "AMP", 38 );
        map_insert( html_map,  "Aring", 0x00c5 );
        map_insert( html_map,  "Atilde", 0x00c3 );
        map_insert( html_map,  "Auml", 0x00c4 );
        map_insert( html_map,  "Beta", 0x0392 );
        map_insert( html_map,  "Ccedil", 0x00c7 );
        map_insert( html_map,  "Chi", 0x03a7 );
        map_insert( html_map,  "Dagger", 0x2021 );
        map_insert( html_map,  "Delta", 0x0394 );
        map_insert( html_map,  "ETH", 0x00d0 );
        map_insert( html_map,  "Eacute", 0x00c9 );
        map_insert( html_map,  "Ecirc", 0x00ca );
        map_insert( html_map,  "Egrave", 0x00c8 );
        map_insert( html_map,  "Epsilon", 0x0395 );
        map_insert( html_map,  "Eta", 0x0397 );
        map_insert( html_map,  "Euml", 0x00cb );
        map_insert( html_map,  "Gamma", 0x0393 );
        map_insert( html_map,  "GT", 62 );
        map_insert( html_map,  "Iacute", 0x00cd );
        map_insert( html_map,  "Icirc", 0x00ce );
        map_insert( html_map,  "Igrave", 0x00cc );
        map_insert( html_map,  "Iota", 0x0399 );
        map_insert( html_map,  "Iuml", 0x00cf );
        map_insert( html_map,  "Kappa", 0x039a );
        map_insert( html_map,  "Lambda", 0x039b );
        map_insert( html_map,  "LT", 60 );
        map_insert( html_map,  "Mu", 0x039c );
        map_insert( html_map,  "Ntilde", 0x00d1 );
        map_insert( html_map,  "Nu", 0x039d );
        map_insert( html_map,  "OElig", 0x0152 );
        map_insert( html_map,  "Oacute", 0x00d3 );
        map_insert( html_map,  "Ocirc", 0x00d4 );
        map_insert( html_map,  "Ograve", 0x00d2 );
        map_insert( html_map,  "Omega", 0x03a9 );
        map_insert( html_map,  "Omicron", 0x039f );
        map_insert( html_map,  "Oslash", 0x00d8 );
        map_insert( html_map,  "Otilde", 0x00d5 );
        map_insert( html_map,  "Ouml", 0x00d6 );
        map_insert( html_map,  "Phi", 0x03a6 );
        map_insert( html_map,  "Pi", 0x03a0 );
        map_insert( html_map,  "Prime", 0x2033 );
        map_insert( html_map,  "Psi", 0x03a8 );
        map_insert( html_map,  "QUOT", 34 );
        map_insert( html_map,  "Rho", 0x03a1 );
        map_insert( html_map,  "Scaron", 0x0160 );
        map_insert( html_map,  "Sigma", 0x03a3 );
        map_insert( html_map,  "THORN", 0x00de );
        map_insert( html_map,  "Tau", 0x03a4 );
        map_insert( html_map,  "Theta", 0x0398 );
        map_insert( html_map,  "Uacute", 0x00da );
        map_insert( html_map,  "Ucirc", 0x00db );
        map_insert( html_map,  "Ugrave", 0x00d9 );
        map_insert( html_map,  "Upsilon", 0x03a5 );
        map_insert( html_map,  "Uuml", 0x00dc );
        map_insert( html_map,  "Xi", 0x039e );
        map_insert( html_map,  "Yacute", 0x00dd );
        map_insert( html_map,  "Yuml", 0x0178 );
        map_insert( html_map,  "Zeta", 0x0396 );
        map_insert( html_map,  "aacute", 0x00e1 );
        map_insert( html_map,  "acirc", 0x00e2 );
        map_insert( html_map,  "acute", 0x00b4 );
        map_insert( html_map,  "aelig", 0x00e6 );
        map_insert( html_map,  "agrave", 0x00e0 );
        map_insert( html_map,  "alefsym", 0x2135 );
        map_insert( html_map,  "alpha", 0x03b1 );
        map_insert( html_map,  "amp", 38 );
        map_insert( html_map,  "and", 0x22a5 );
        map_insert( html_map,  "ang", 0x2220 );
        map_insert( html_map,  "apos", 0x0027 );
        map_insert( html_map,  "aring", 0x00e5 );
        map_insert( html_map,  "asymp", 0x2248 );
        map_insert( html_map,  "atilde", 0x00e3 );
        map_insert( html_map,  "auml", 0x00e4 );
        map_insert( html_map,  "bdquo", 0x201e );
        map_insert( html_map,  "beta", 0x03b2 );
        map_insert( html_map,  "brvbar", 0x00a6 );
        map_insert( html_map,  "bull", 0x2022 );
        map_insert( html_map,  "cap", 0x2229 );
        map_insert( html_map,  "ccedil", 0x00e7 );
        map_insert( html_map,  "cedil", 0x00b8 );
        map_insert( html_map,  "cent", 0x00a2 );
        map_insert( html_map,  "chi", 0x03c7 );
        map_insert( html_map,  "circ", 0x02c6 );
        map_insert( html_map,  "clubs", 0x2663 );
        map_insert( html_map,  "cong", 0x2245 );
        map_insert( html_map,  "copy", 0x00a9 );
        map_insert( html_map,  "crarr", 0x21b5 );
        map_insert( html_map,  "cup", 0x222a );
        map_insert( html_map,  "curren", 0x00a4 );
        map_insert( html_map,  "dArr", 0x21d3 );
        map_insert( html_map,  "dagger", 0x2020 );
        map_insert( html_map,  "darr", 0x2193 );
        map_insert( html_map,  "deg", 0x00b0 );
        map_insert( html_map,  "delta", 0x03b4 );
        map_insert( html_map,  "diams", 0x2666 );
        map_insert( html_map,  "divide", 0x00f7 );
        map_insert( html_map,  "eacute", 0x00e9 );
        map_insert( html_map,  "ecirc", 0x00ea );
        map_insert( html_map,  "egrave", 0x00e8 );
        map_insert( html_map,  "empty", 0x2205 );
        map_insert( html_map,  "emsp", 0x2003 );
        map_insert( html_map,  "ensp", 0x2002 );
        map_insert( html_map,  "epsilon", 0x03b5 );
        map_insert( html_map,  "equiv", 0x2261 );
        map_insert( html_map,  "eta", 0x03b7 );
        map_insert( html_map,  "eth", 0x00f0 );
        map_insert( html_map,  "euml", 0x00eb );
        map_insert( html_map,  "euro", 0x20ac );
        map_insert( html_map,  "exist", 0x2203 );
        map_insert( html_map,  "fnof", 0x0192 );
        map_insert( html_map,  "forall", 0x2200 );
        map_insert( html_map,  "frac12", 0x00bd );
        map_insert( html_map,  "frac14", 0x00bc );
        map_insert( html_map,  "frac34", 0x00be );
        map_insert( html_map,  "frasl", 0x2044 );
        map_insert( html_map,  "gamma", 0x03b3 );
        map_insert( html_map,  "ge", 0x2265 );
        map_insert( html_map,  "gt", 62 );
        map_insert( html_map,  "hArr", 0x21d4 );
        map_insert( html_map,  "harr", 0x2194 );
        map_insert( html_map,  "hearts", 0x2665 );
        map_insert( html_map,  "hellip", 0x2026 );
        map_insert( html_map,  "iacute", 0x00ed );
        map_insert( html_map,  "icirc", 0x00ee );
        map_insert( html_map,  "iexcl", 0x00a1 );
        map_insert( html_map,  "igrave", 0x00ec );
        map_insert( html_map,  "image", 0x2111 );
        map_insert( html_map,  "infin", 0x221e );
        map_insert( html_map,  "int", 0x222b );
        map_insert( html_map,  "iota", 0x03b9 );
        map_insert( html_map,  "iquest", 0x00bf );
        map_insert( html_map,  "isin", 0x2208 );
        map_insert( html_map,  "iuml", 0x00ef );
        map_insert( html_map,  "kappa", 0x03ba );
        map_insert( html_map,  "lArr", 0x21d0 );
        map_insert( html_map,  "lambda", 0x03bb );
        map_insert( html_map,  "lang", 0x2329 );
        map_insert( html_map,  "laquo", 0x00ab );
        map_insert( html_map,  "larr", 0x2190 );
        map_insert( html_map,  "lceil", 0x2308 );
        map_insert( html_map,  "ldquo", 0x201c );
        map_insert( html_map,  "le", 0x2264 );
        map_insert( html_map,  "lfloor", 0x230a );
        map_insert( html_map,  "lowast", 0x2217 );
        map_insert( html_map,  "loz", 0x25ca );
        map_insert( html_map,  "lrm", 0x200e );
        map_insert( html_map,  "lsaquo", 0x2039 );
        map_insert( html_map,  "lsquo", 0x2018 );
        map_insert( html_map,  "lt", 60 );
        map_insert( html_map,  "macr", 0x00af );
        map_insert( html_map,  "mdash", 0x2014 );
        map_insert( html_map,  "micro", 0x00b5 );
        map_insert( html_map,  "middot", 0x00b7 );
        map_insert( html_map,  "minus", 0x2212 );
        map_insert( html_map,  "mu", 0x03bc );
        map_insert( html_map,  "nabla", 0x2207 );
        map_insert( html_map,  "nbsp", 0x00a0 );
        map_insert( html_map,  "ndash", 0x2013 );
        map_insert( html_map,  "ne", 0x2260 );
        map_insert( html_map,  "ni", 0x220b );
        map_insert( html_map,  "not", 0x00ac );
        map_insert( html_map,  "notin", 0x2209 );
        map_insert( html_map,  "nsub", 0x2284 );
        map_insert( html_map,  "ntilde", 0x00f1 );
        map_insert( html_map,  "nu", 0x03bd );
        map_insert( html_map,  "oacute", 0x00f3 );
        map_insert( html_map,  "ocirc", 0x00f4 );
        map_insert( html_map,  "oelig", 0x0153 );
        map_insert( html_map,  "ograve", 0x00f2 );
        map_insert( html_map,  "oline", 0x203e );
        map_insert( html_map,  "omega", 0x03c9 );
        map_insert( html_map,  "omicron", 0x03bf );
        map_insert( html_map,  "oplus", 0x2295 );
        map_insert( html_map,  "or", 0x22a6 );
        map_insert( html_map,  "ordf", 0x00aa );
        map_insert( html_map,  "ordm", 0x00ba );
        map_insert( html_map,  "oslash", 0x00f8 );
        map_insert( html_map,  "otilde", 0x00f5 );
        map_insert( html_map,  "otimes", 0x2297 );
        map_insert( html_map,  "ouml", 0x00f6 );
        map_insert( html_map,  "para", 0x00b6 );
        map_insert( html_map,  "part", 0x2202 );
        map_insert( html_map,  "percnt", 0x0025 );
        map_insert( html_map,  "permil", 0x2030 );
        map_insert( html_map,  "perp", 0x22a5 );
        map_insert( html_map,  "phi", 0x03c6 );
        map_insert( html_map,  "pi", 0x03c0 );
        map_insert( html_map,  "piv", 0x03d6 );
        map_insert( html_map,  "plusmn", 0x00b1 );
        map_insert( html_map,  "pound", 0x00a3 );
        map_insert( html_map,  "prime", 0x2032 );
        map_insert( html_map,  "prod", 0x220f );
        map_insert( html_map,  "prop", 0x221d );
        map_insert( html_map,  "psi", 0x03c8 );
        map_insert( html_map,  "quot", 34 );
        map_insert( html_map,  "rArr", 0x21d2 );
        map_insert( html_map,  "radic", 0x221a );
        map_insert( html_map,  "rang", 0x232a );
        map_insert( html_map,  "raquo", 0x00bb );
        map_insert( html_map,  "rarr", 0x2192 );
        map_insert( html_map,  "rceil", 0x2309 );
        map_insert( html_map,  "rdquo", 0x201d );
        map_insert( html_map,  "real", 0x211c );
        map_insert( html_map,  "reg", 0x00ae );
        map_insert( html_map,  "rfloor", 0x230b );
        map_insert( html_map,  "rho", 0x03c1 );
        map_insert( html_map,  "rlm", 0x200f );
        map_insert( html_map,  "rsaquo", 0x203a );
        map_insert( html_map,  "rsquo", 0x2019 );
        map_insert( html_map,  "sbquo", 0x201a );
        map_insert( html_map,  "scaron", 0x0161 );
        map_insert( html_map,  "sdot", 0x22c5 );
        map_insert( html_map,  "sect", 0x00a7 );
        map_insert( html_map,  "shy", 0x00ad );
        map_insert( html_map,  "sigma", 0x03c3 );
        map_insert( html_map,  "sigmaf", 0x03c2 );
        map_insert( html_map,  "sim", 0x223c );
        map_insert( html_map,  "spades", 0x2660 );
        map_insert( html_map,  "sub", 0x2282 );
        map_insert( html_map,  "sube", 0x2286 );
        map_insert( html_map,  "sum", 0x2211 );
        map_insert( html_map,  "sup1", 0x00b9 );
        map_insert( html_map,  "sup2", 0x00b2 );
        map_insert( html_map,  "sup3", 0x00b3 );
        map_insert( html_map,  "sup", 0x2283 );
        map_insert( html_map,  "supe", 0x2287 );
        map_insert( html_map,  "szlig", 0x00df );
        map_insert( html_map,  "tau", 0x03c4 );
        map_insert( html_map,  "there4", 0x2234 );
        map_insert( html_map,  "theta", 0x03b8 );
        map_insert( html_map,  "thetasym", 0x03d1 );
        map_insert( html_map,  "thinsp", 0x2009 );
        map_insert( html_map,  "thorn", 0x00fe );
        map_insert( html_map,  "tilde", 0x02dc );
        map_insert( html_map,  "times", 0x00d7 );
        map_insert( html_map,  "trade", 0x2122 );
        map_insert( html_map,  "uArr", 0x21d1 );
        map_insert( html_map,  "uacute", 0x00fa );
        map_insert( html_map,  "uarr", 0x2191 );
        map_insert( html_map,  "ucirc", 0x00fb );
        map_insert( html_map,  "ugrave", 0x00f9 );
        map_insert( html_map,  "uml", 0x00a8 );
        map_insert( html_map,  "upsih", 0x03d2 );
        map_insert( html_map,  "upsilon", 0x03c5 );
        map_insert( html_map,  "uuml", 0x00fc );
        map_insert( html_map,  "weierp", 0x2118 );
        map_insert( html_map,  "xi", 0x03be );
        map_insert( html_map,  "yacute", 0x00fd );
        map_insert( html_map,  "yen", 0x00a5 );
        map_insert( html_map,  "yuml", 0x00ff );
        map_insert( html_map,  "zeta", 0x03b6 );
        map_insert( html_map,  "zwj", 0x200d );
        map_insert( html_map,  "zwnj", 0x200c );
    }
    return html_map;
}

QChar CRichText::parseHTMLSpecialChar(const QString& doc, int& pos)
{
    /* vendor @0x4f6334 (1952 B, 488 inst) — round 8dv, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :1093-1124 (QRichText::parseHTMLSpecialChar — the VLE's CRichText
     * build compiles this code; the machine matches the source line for
     * line — the 8bu "container tangle" was the QMap internals, now
     * resolved via the source + the htmlMap table above). THE VERBATIM
     * TRANSCRIPTION + the per-leg machine verification:
     *
     *   QCString s;                  the name builder @sp+32 (the
     *                                QCString = {QCString vptr@0,
     *                                QGArray shd@4} — the shd read
     *                                @sp+36 = the QGArray shd pointer)
     *   pos++;                       0x4f639c — skip the '&' (s3 =
     *                                recoverpos = pos+1)
     *   int recoverpos = pos;        (s3)
     *   while (pos < len && doc.unicode()[pos] != ';' &&
     *          !doc.unicode()[pos].isSpace() &&
     *          pos < recoverpos + 6)   — the FOUR conditions in the
     *          source order = the machine's: the len slt @0x4f63a8
     *          (entry) / the ';' cl==59 check @0x4f63d8 / the isSpace
     *          stub call @0x4f63f8 / the window `pos < recoverpos + 6`
     *          @0x4f6408-0x4f6418 (the s3+6 vs [s2] slt — **the 6-char
     *          name window**); the append `s += doc.unicode()[pos]`
     *          = QCString::operator+=(char) @0x4f6450 (the _ZN8QCString
     *          pLEc stub) via the QChar→char conversion = **latin1() =
     *          `rw ? 0 : cl`** (qstring.h:149) — the machine's rw!=0 →
     *          append '\0' @0x4f643c-0x4f645c / rw==0 → append cl
     *          @0x4f68e8 legs ≡ **the NUL-append quirk for non-ASCII —
     *          automatic via the source form**; the unicode() reads are
     *          the RAW pointer arithmetic (doc.unicode() = `d ? d->unicode
     *          : &QChar::null` — qstring.h:502 — the d==0 legs load
     *          &QChar::null from the loader-filled .got entry 0x64743C;
     *          and the exit check @0x4f6488 re-reads
     *          source[pos] UNGUARDED — the pos==len OOB read is the
     *          source's own (transcribed literally))
     *   if (doc.unicode()[pos] != ';' && !isSpace) { pos = recoverpos;
     *          return '&'; }         0x4f6488-0x4f64a8/0x4f6884 — the
     *                                fail path: [s2] = s3 (pos =
     *                                recoverpos — the 0x4f688c store) +
     *                                sret = '&' (the {0,38} bytes)
     *   pos++;                       0x4f64f0 — consume the terminator
     *                                (';' or the space — the space is
     *                                CONSUMED)
     *   if (s.length() > 1 && s[0] == '#')   — s.length() = the INLINE
     *                                qstrlen(data()) (qcstring.h:280-281)
     *                                ≡ the machine's strlen call
     *                                @0x4f64f4 (the vendor's qcstring.h
     *                                also #defines strlen→qstrlen — the
     *                                QT_GENUINE_STR diff — semantically
     *                                identical for the non-null data);
     *                                s[0] = QArray<char>::operator[](0)
     *                                (vendor qarray.h:96 — the repo
     *                                header is IDENTICAL) → QGArray::at(0)
     *                                → the CHECK_RANGE len==0 →
     *                                msg_index(0) leg @0x4f6514-0x4f651c
     *                                — **DEAD** (strlen >= 2 implies
     *                                len >= 2; the skeleton build has no
     *                                CHECK_RANGE — the same reachable
     *                                behavior); the data[0] == '#' (35)
     *                                check @0x4f6524-0x4f6534
     *       int num = s.mid(1).toInt();   0x4f699c — the QCString::mid(1,
     *                                -1) SRET temp @sp+24 + toInt(0)
     *       if (num == 151) return '-';   0x4f69f0-0x4f6a24 — **the
     *                                "### hack for designer manual"**:
     *                                151 = em-dash (0x97 in cp1252!) —
     *                                num==151 → sret = '-' (the {0,45})
     *       return num;              0x4f69fc-0x4f6a10 — sret = {rw =
     *                                num>>8, cl = num} ≡ QChar((uint)num)
     *                                (the int→QChar conversion — the
     *                                vendor header resolved it; the
     *                                skeleton transcribes `return num;`
     *                                — gcc 4.1.2 accepts it, verified)
     *   QMap<QCString,QChar>::Iterator it = htmlMap()->find(s);
     *   if (it != htmlMap()->end()) return *it;
     *                                — **THE TWO htmlMap() CALLS** = the
     *                                machine's 0x4f653c (find) +
     *                                0x4f671c (end); the non-const
     *                                Iterator find()/end() → the DETACH
     *                                (the ref>=2 copy dance @0x4f654c-
     *                                0x4f6660/0x4f672c-0x4f6840 — DEAD
     *                                for the static map: its ref stays 1
     *                                → the bnez @0x4f6560/0x4f6740 always
     *                                skips the dance); the find descent
     *                                @0x4f6688-0x4f6718 = the QMap
     *                                lower_bound (the strcmp(key,name)
     *                                < 0 → RIGHT @0x4f691c else candidate
     *                                + LEFT — the same !(key(x) < k)
     *                                descent as makeTextFormat's); the
     *                                end() comparison = `beq s5, header#2`
     *                                @0x4f6848 (s5 = the find candidate
     *                                or the header — with ref==1 both
     *                                htmlMap() calls return the SAME map
     *                                → the comparison is correct); the
     *                                found leg @0x4f6850-0x4f6864 = sret
     *                                = the node data (the QChar @node+
     *                                16/17 — the {data@16, key@20} node
     *                                layout, 8dr)
     *   pos = recoverpos; return '&';  — the not-found fail path (the
     *                                machine's fall-through @0x4f6884)
     *
     * The 8du stub warnings OBSOLETE: the pos advance + the '&' return
     * now live — the parseWord/parsePlainText '&' paths terminate. */
    QCString s;
    pos++;
    int recoverpos = pos;
    while ( pos < int(doc.length()) && (doc.unicode())[pos] != ';' &&
            !(doc.unicode())[pos].isSpace() && pos < recoverpos + 6) {
        s += (doc.unicode())[pos];
        pos++;
    }
    if ((doc.unicode())[pos] != ';' && !(doc.unicode())[pos].isSpace()) {
        pos = recoverpos;
        return '&';
    }
    pos++;

    if ( s.length() > 1 && s[0] == '#') {
        int num = s.mid(1).toInt();
        if ( num == 151 ) // ### hack for designer manual
            return '-';
        return num;
    }

    QMap<QCString, QChar>::Iterator it = htmlMap()->find(s);
    if ( it != htmlMap()->end() ) {
        return *it;
    }

    pos = recoverpos;
    return '&';
}

QString CRichText::parsePlainText(const QString& doc, int& pos,
                                  QStyleSheetItem::WhiteSpaceMode wsm, bool justOneWord)
{
    /* Qt 2.3's QRichText::parsePlainText verbatim (qrichtext.cpp:1159),
     * 2026-12-18. isBreakable gets a pointer INTO the string (ours
     * passed a local copy, so the CJK next-character check read past
     * it). */
    QString s;
    while( pos < int(doc.length()) &&
           (doc.unicode())[pos] != '<' ) {
        if (isBreakable( doc.unicode() + pos, pos < int(doc.length()-1) ) && (doc.unicode())[pos] != QChar(0x00a0U) ){

            if ( wsm == QStyleSheetItem::WhiteSpacePre ) {
                if ( (doc.unicode())[pos] == ' ' )
                    s += QChar(0x00a0U);
                else
                    s += (doc.unicode())[pos];
            }
            else { // non-pre mode: collapse whitespace except nbsp
                if( (doc.unicode())[pos].isSpace() ) {
                    while ( pos+1 < int(doc.length() ) &&
                            (doc.unicode())[pos+1].isSpace()  && (doc.unicode())[pos+1] != QChar(0x00a0U) )
                        pos++;
                    if ( wsm == QStyleSheetItem::WhiteSpaceNoWrap )
                        s += QChar(0x00a0U);
                    else
                        s += ' ';
                } else {
                    s += (doc.unicode())[pos];
                }
            }
            pos++;
            if ( justOneWord )
                return s;
        }
        else if ( (doc.unicode())[pos] == '&')
                s += parseHTMLSpecialChar( doc, pos );
        else {
            s += (doc.unicode())[pos];
            pos++;
        }
    }
    m_flag124 = m_flag124 && pos <= int(doc.length());
    return s;
}

CRichTextFormatter::CRichTextFormatter(CRichText& document)
{
    /* Qt 2.3's QRichTextFormatter::QRichTextFormatter (qrichtext.cpp), 2026-12-18 */
    m_rt80 = &document;
    m_rt0 = m_rt80;
    m_x8 = m_yQuery84 = m_x40 = m_x44 = m_x48 = m_x52 = m_x56 = 0;
    m_x12 = m_x8 - 1;
    m_x16 = m_x20 = m_x32 = m_x36 = 0;
    m_leftMargin60 = m_rightMargin64 = 0;
    m_leftBase68 = m_rightBase72 = 0;
    m_ascent24  = m_descent28 = 0;
    m_format88 = 0;
    m_scale96 = m_x104 = 1;
}

CRichTextFormatter::~CRichTextFormatter()
{
}

int CRichTextFormatter::adjustHorizontalMargins(CTextCustomItem::Clear clear)
{
    /* Qt 2.3's QRichTextFormatter::adjustHorizontalMargins (qrichtext.cpp), 2026-12-18 */
    int m = 0;
    m_leftMargin60 = m_flow4->adjustLMargin( m_yQuery84 + m, m_leftBase68, int(4*m_scale96) );
    if ( clear == CTextCustomItem::ClearLeft ||
         clear == CTextCustomItem::ClearBoth ) {
        while ( m_leftMargin60 > m_leftBase68 ) {
            m += int( QMAX( m_scale96, 1 ) );
            m_leftMargin60 = m_flow4->adjustLMargin( m_yQuery84 + m, m_leftBase68, int(4*m_scale96) );
        }
    }
    m_leftMargin60 += m_leftIndent76;
    m_rightMargin64 = m_flow4->adjustRMargin( m_yQuery84 + m, m_rightBase72, int(4*m_scale96) );
    if ( clear == CTextCustomItem::ClearRight ||
         clear == CTextCustomItem::ClearBoth ) {
        while ( m_rightMargin64 > m_rightBase72 ) {
            m += int( QMAX( m_scale96, 1 ) );
            m_rightMargin64 = m_flow4->adjustRMargin( m_yQuery84 + m, m_rightBase72, int(4*m_scale96) );
        }
    }
    return m;
}

bool CRichTextFormatter::pastEndOfLine() const
{
    /* vendor @0x4efdf0 (16 B, const) — round 8bw: return [this+12] <
     * [this+16] (the m_x12 position vs the m_x16 end-of-line
     * threshold). */
    return m_x16 > m_x12;   /* Qt: current > last */
}

bool CRichTextFormatter::atEnd() const
{
    /* vendor @0x4efdb8 (28 B, const) — round 8bw: return [rt+68]-2 <
     * [this+16]. [rt+68] = the rich-string LENGTH: rt = m_rt0
     * (CRichText), m_rich60 spans CRichText +60..75 so +68 =
     * m_rich60+8 = m_len8 (CTextRichString+8 — setLength's
     * `sw a1,8(a0)` @0x4f76c4, PROVEN 8bw; m_rich60 is public). */
    return m_rt0->m_rich60.m_len8 - 2 < m_x16;
}

bool CRichTextFormatter::pastEnd() const
{
    /* vendor @0x4efdd4 (28 B, const) — round 8bw: return [rt+68]-1 <
     * [this+16] = (the rich-string length - 1 vs the m_x16 threshold). */
    return m_rt0->m_rich60.m_len8 - 1 < m_x16;
}

void CRichTextFormatter::initParagraph(QPainter* p, CTextParagraph* b)
{
    /* Qt 2.3's QRichTextFormatter::initParagraph (qrichtext.cpp), 2026-12-18 */
        b->m_origin96 = m_yQuery84;
        b->m_height100 = 0;
        while ( b->m_firstChild84  ) {
            b->m_firstChild84->m_origin96 = b->m_origin96;
            b = b->m_firstChild84;
        }
        gotoParagraph( p, b );
}

/* ---- round 8dC — the draw-cluster support: the CQtTriple operators
 * + CTextOptions::erase/inSelection (the vendor qrichtext.cpp:1378-
 * 1408 + 125-143; the machine: _ZgeRK9CQtTripleS1_ @0x4ef838 +
 * _ZltRK9CQtTripleS1_ @0x4ef7ec + inSelection @0x4ef884) ---- */

bool operator!=( const CQtTriple &t1, const CQtTriple &t2 )
{
    /* the vendor qrichtext.cpp:1384-1386 — the machine @0x4ef7a4
     * (72 B — the 8de map) */
    return (t1.m_a != t2.m_a) || (t1.m_b != t2.m_b) || (t1.m_c != t2.m_c);
}

bool operator<( const CQtTriple &t1, const CQtTriple &t2 )
{
    /* the vendor qrichtext.cpp:1387-1396 — lexicographic a→b→c —
     * the machine @0x4ef7ec (76 B) */
    if ( t1.m_a != t2.m_a )
        return t1.m_a < t2.m_a;
    else if ( t1.m_b != t2.m_b )
        return t1.m_b < t2.m_b;
    else if ( t1.m_c != t2.m_c )
        return t1.m_c < t2.m_c;
    return false;
}

bool operator>=( const CQtTriple &t1, const CQtTriple &t2 )
{
    /* the vendor qrichtext.cpp:1398-1408 — lexicographic a→b→c —
     * the machine @0x4ef838 (76 B) */
    if ( t1.m_a != t2.m_a )
        return t1.m_a > t2.m_a;
    else if ( t1.m_b != t2.m_b )
        return t1.m_b > t2.m_b;
    else if ( t1.m_c != t2.m_c )
        return t1.m_c > t2.m_c;
    return true;
}

void CTextOptions::erase( QPainter* p, const QRect& r ) const
{
    /* vendor @qrichtext.cpp:125-137 — IMPLEMENTED (8dC). The source:
     *   if ( !paper ) return;
     *   if ( p->device()->devType() == QInternal::Printer ) return;
     *   if ( paper->pixmap() )
     *       p->drawTiledPixmap( r, *paper->pixmap(),
     *                           QPoint(r.x()+offsetx, r.y()+offsety) );
     *   else
     *       p->fillRect(r, *paper );
     * The devType() == Printer check: QInternal::Printer = 0x03 (the
     * src qnamespace.h:626 PaintDeviceFlags enum — NOT in the public
     * include tree) → the 8dp/8dq/8dB devFlags byte-cast idiom
     * ((devBytes[8] | devBytes[9]<<8) & 0xf) == 3. QBrush::pixmap() =
     * the public inline (qbrush.h:63 — the data->pixmap word — 0 for
     * non-pixmap brushes). drawTiledPixmap(QRect, QPixmap, QPoint) =
     * qpainter.h:215; fillRect(QRect, QBrush) ✓. */
    if ( !paper )
        return;
    QPaintDevice* dev = p->device();
    if (dev->devType() == QInternal::Printer)
        return;
    if ( paper->pixmap() )
        p->drawTiledPixmap( r, *paper->pixmap(),
                            QPoint(r.x()+offsetx, r.y()+offsety) );
    else
        p->fillRect(r, *paper );
}

bool CTextOptions::inSelection( const CQtTriple& pos ) const
{
    /* vendor @0x4ef884 (_ZNK12CTextOptions11inSelectionERK9CQtTriple)
     * — IMPLEMENTED (8dC — the source qrichtext.cpp:139-143: t =
     * selstart; t.c = 0; return (pos >= t) && (pos < selend)). THE
     * MACHINE: the stack-build of t ([this+24] a, [this+28] b, the
     * `sw zero,32(sp)` delay = c := 0 — the selstart COPY + the c
     * zeroing) + the operator>= call (a0 = pos, a1 = &t — the
     * _ZgeRK9CQtTripleS1_ slot @0x4ef8ac) + the beqz v0 short-circuit
     * (the v1 = 0 delay @0x4ef8e4) + the operator< call (a0 = pos,
     * a1 = this+36 = &selend — the _ZltRK9CQtTripleS1_ slot
     * @0x4ef8d8) ≡ the source. The selstart/selend default-init:
     * {-1,-1,-1} (the vendor's QtTriple() member ctor — qrichtext_p.h
     * :80 — the 8dC struct extension) — NOT garbage (the earlier
     * header note corrected). */
    CQtTriple t = selstart; t.m_c = 0;
    return (pos >= t )  && (pos < selend);
}

void CRichText::draw(QPainter* p, int x, int y,
                     int ox, int oy, int cx, int cy, int cw, int ch,
                     QRegion& backgroundRegion, const QColorGroup& cg,
                     const CTextOptions& to)
{
    /* vendor @0x50e2d0 (584 B, 146 inst) — round 8dC, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src qrichtext.cpp:1321-1340
     * (QRichText::draw — transcribed verbatim; contxt... the member
     * map: paragraph → m_rt0 (the formatter's current-paragraph
     * member @+0 — 8dh). THE MACHINE MATCHES call-for-call: the
     * CRichTextFormatter ctor @0x50e310 + gotoParagraph @0x50e358 +
     * makeLineLayout @0x50e390 + lineGeometry @0x50e3a8 (const) +
     * the geom.bottom()+y > cy && geom.top()+y < cy+ch clip test +
     * drawLine @0x50e41c (ox-x, oy-y, cx-x, cy-y, cw, ch, region, cg,
     * to) + gotoNextLine @0x50e374 (the do-while) + nextInDocument
     * @0x50e440 (const — the b walk) + flow() @0x50e45c (const —
     * _ZNK14CTextParagraph4flowEv) + drawFloatingItems @0x50e4bc
     * (the floating-item tail — the 8dk implementation). The drawLine
     * callee = the 8dC STUB (the 8dD round). */
    CRichTextFormatter tc( *this );
    CTextParagraph* b = this;
    while ( b ) {
        tc.gotoParagraph( p, b );
        do {
            tc.makeLineLayout( p );
            QRect geom( tc.lineGeometry() );
            if ( geom.bottom()+y > cy && geom.top()+y < cy+ch )
                tc.drawLine( p, ox-x, oy-y, cx-x, cy-y, cw, ch, backgroundRegion, cg, to );
        }
        while ( tc.gotoNextLine( p ) );
        b = tc.m_rt0->nextInDocument();
    }
    flow()->drawFloatingItems( p, ox-x, oy-y, cx-x, cy-y, cw, ch, backgroundRegion, cg, to );
}

/* CRichTextFormatter::format(): inline in crichtext.h (Qt's inline; the
 * vendor has no out-of-line copy) — 2026-12-18 */

void CRichTextFormatter::drawLine(QPainter* p, int ox, int oy,
                                  int cx, int cy, int cw, int ch,
                                  QRegion& backgroundRegion,
                                  const QColorGroup& cg, const CTextOptions& to)
{
    /* vendor @0x50c93c (6548 B, 1637 inst) — round 8dD, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src qrichtext.cpp:2120-2312
     * (QRichTextFormatter::drawLine — transcribed verbatim; the
     * inactive #ifdef blocks (QT_KEYPAD_MODE / _WS_X11_ / _WS_WIN32_)
     * KEPT with the skeleton names — never active). THE MEMBER MAP
     * (the formatter + the custom-item + the RichString — all 8dD):
     * paragraph → m_rt0, first → m_x8, last → m_x12, current → m_x16,
     * currentx → m_x20, width → m_x40, widthUsed → m_x44, height →
     * m_x48, base → m_x52, lmargin → m_leftMargin60, rmargin →
     * m_rightMargin64, y() → m_yQuery84 (8dD), format() →
     * m_rich60.formatAt(m_x16) (8dD), position() ✓ (8de),
     * gotoLineStart/gotoNextItem ✓ (8dk/8dj), pastEndOfLine ✓ (8bw),
     * items[current].width → m_rich60.widthAt(m_x16) (the 30-bit
     * signed bitfield — 8ch's shift math), charAt/haveSameFormat →
     * 8dD, the char-format accessors (anchorHref/useLinkColor/
     * font/color/customItem) → 8dD, **the custom-item members:
     * xpos → m_x8, ypos → m_y12, width → m_w16, height → m_h20**
     * (the 8cy map — **m_flag4@+4 = the QShared count** — the
     * machine's table-ctor `li v0,1; sw v0,4(a0)` @0x4fcf74 ≡ the
     * source's QShared() {count = 1} — the 8cy "MEANING IS PENDING"
     * RESOLVED; the layout {vptr@0, count@4, xpos@8, ypos@12,
     * width@16, height@20} — the machine's table-ctor stores +8=0/
     * +12=0/+16=-1/+20=0 ≡ xpos(0)/ypos(0)/width(-1)/height(0) +
     * count=1 — qrichtext_p.h:172-174). THE MACHINE SPOT-CHECKS:
     * gotoLineStart @0x50c978 + pastEndOfLine @0x50c998 + the
     * [f+16] current read @0x50c9ec + the QStyleSheetItem::displayMode
     * ×3 + **margin(Margin) @0x50cb50** (the label-margin walk) +
     * the QPaintDeviceMetrics ctor + the **metric(6) = depth** call
     * (@0x50ccec — `lw t9,24(v0)` = the device vtable metric slot +
     * the li a1,6 — the PdmDepth=6 family — 8dp's DpiX=7/DpiY=8
     * CORROBORATED) + the slti <2 (depth > 1) + setPen(QColor) +
     * the QColor copy ctor @0x50cdf0 (a1 = fmt+12 = color_ ✓) +
     * gotoNextItem @0x50ce70. The isPrint devType check: the 8dp
     * devFlags byte-cast idiom (== 3 = QInternal::Printer). */
    gotoLineStart( p );
    if ( pastEndOfLine() )
        return;

    int gx = 0;
    int gy = y();
    int realWidth = QMAX( m_x40, m_x44 );
    QRect r(gx-ox+m_leftMargin60, gy-oy, realWidth-m_leftMargin60-m_rightMargin64, m_x48);
    bool clipMode = format()->customItem() && format()->customItem()->noErase();

    /* the isPrint devType: devType() == QInternal::Printer (0x03) —
     * the 8dp devFlags byte-cast idiom (QInternal NOT in the public
     * include tree) */
    bool isPrint = p->device()->devType() == QInternal::Printer;

    if (!clipMode )
        to.erase( p, r );

    if ( m_x8 == 0 ) {   /* first == 0 */
        //#### TODO cache existence of label
        CTextParagraph* it = m_rt0;   /* paragraph */
        int m = 0;
        while ( it &&
                ( it->m_item76->displayMode() == QStyleSheetItem::DisplayListItem
                  || it->m_prevSibling88 == 0 ) ) {
            int itm = it->labelMargin();
            m += itm;
            drawLabel( p, it, gx+m_leftMargin60-m, gy, itm, m_x48, ox, oy, backgroundRegion, cg, to );
            m += it->margin( QStyleSheetItem::MarginLeft );
            if ( it->m_item76->displayMode() == QStyleSheetItem::DisplayListItem && it->m_prevSibling88 )
                it = 0;
            else
                it = it->m_parent0;
        }
    }

    QString c;
    QString printString;
    int printX = 0;
    int printY = 0;
    CTextCharFormat *fmt  = 0;
    bool forceHighLight = false;
    while ( m_x16 <= m_x12 && ( fmt = format() ) ) {   /* current <= last */
#ifdef QT_KEYPAD_MODE
        forceHighLight = false;   /* the skeleton never defines it */
#endif
	if ( !fmt->anchorHref().isEmpty() && fmt->useLinkColor() ) {
	    if ( QPaintDeviceMetrics(p->device()).depth() > 1 ||
                 p->device()->devType() == QInternal::Printer)
                p->setPen( to.linkColor );
            else
                p->setPen( cg.text() );
#ifdef QT_KEYPAD_MODE
	    if ( m_rt80->selectedAnchorStartPos() ... )   /* the CTextEdit
	                                                * selection API —
	                                                * pending */
	        forceHighLight = true;
#endif
            if ( to.linkUnderline ) {
                QFont f = fmt->font();
                f.setUnderline( true );
                p->setFont( f );
            }
        } else {
            if ( fmt->color().isValid() && ( QPaintDeviceMetrics(p->device()).depth() > 1 ||
                p->device()->devType() == QInternal::Printer ) )
                p->setPen( fmt->color() );
            else
                p->setPen( cg.text() );
        }
        bool selected = !clipMode && to.inSelection( position() );
        QRect highlight;
        bool only_partially_highlighted = false;
        CTextCustomItem* custom = fmt->customItem();
        if ( selected || forceHighLight ) {
            CQtTriple pos = position();
            int offsetx = 0;
            int w = m_rt0->m_rich60.widthAt( m_x16 );
            if ( to.selstart.m_c && to.selstart.m_a == pos.m_a && to.selstart.m_b == pos.m_b ) {
                QFontMetrics fm( p->fontMetrics() );
                c = m_rt0->m_rich60.charAt( m_x16 );
                offsetx = fm.width( c.left( to.selstart.m_c ) );
                only_partially_highlighted = true;
            }
            if ( to.selend.m_c && to.selend.m_a == pos.m_a && to.selend.m_b == pos.m_b ) {
                QFontMetrics fm( p->fontMetrics() );
                c = m_rt0->m_rich60.charAt( m_x16 );
                w -= fm.width( c.mid( to.selend.m_c ) );
                only_partially_highlighted = true;
            }
	    if ( custom && custom->placeInline() ) {
		if ( custom->m_w16 < 0 )
		    custom->realize( p );
		w = custom->m_w16;
	    }
            highlight.setRect( gx-ox+m_x20+offsetx, gy-oy+1, w- offsetx, m_x48 );
            p->fillRect( highlight, cg.highlight() );
            if ( !only_partially_highlighted )
                p->setPen( cg.highlightedText() );
        }

        if ( custom ) {
            int h = custom->m_h20;
            if ( custom->placeInline() ) {
                custom->m_x8 = gx + m_x20;
                /* VENDOR CHANGE (0x50db58-0x50db80, 2026-12-18): the
                 * item is centred on the baseline (gy + (base-h)/2)
                 * instead of Qt's sitting on it (gy + base - h) */
                custom->m_y12 = gy + (m_x52 - h)/2;
                custom->draw(p, custom->m_x8, custom->m_y12, ox, oy,
                             cx, cy, cw, ch, backgroundRegion, cg, to );
            }
        } else {
            c = m_rt0->m_rich60.charAt( m_x16 );
            int l = c.length();
            while ( l>0 && ( c[l-1]=='\n' || c[l-1]=='\r' ) )
                --l;

#ifdef _WS_X11_
            //### workaround for broken courier fonts on X11
            for ( int i2 = 0; i2 < l; i2++ ) {
                if ( c[i2] == QChar(0x00a0U) )
                    c[i2] = ' ';
            }
#endif
#ifdef _WS_WIN32_
            //### workaround for black squares
            for ( int i = 0; i < l; i++ ) {
                if ( c[i] == '\n' || c[i] == '\r' )
                    c[i] = ' ';
            }
#endif
            if ( l ) {
                if ( isPrint ) {
                    if ( printString.isEmpty() ) {
                        printString = c;
                        printX = gx + m_x20 - ox;
                        printY = gy-oy+m_x52;
                    }  else {
                        printString += c.left(l);
                    }
                } else {
                    /* VENDOR CHANGE (0x50dd74-0x50ddf0, 2026-12-18): the
                     * text is centred on the font height and raised 2 px
                     * instead of Qt's baseline y (gy-oy+base) */
                    int fh = p->fontMetrics().height();
                    p->drawText(gx+m_x20-ox, gy-oy+fh+(m_x52-fh)/2-2, c, l );
                }
            }
            if ( only_partially_highlighted ) {
		QRegion rg = highlight;
#ifndef QT_NO_TRANSFORMATIONS
		QWMatrix wm = p->worldMatrix();
		rg.translate( int(wm.dx()), int(wm.dy()) );
#endif
                p->setClipRegion( rg );
                p->setPen( cg.highlightedText() );
                /* VENDOR CHANGE (0x50d740-0x50d7c4): the same centring,
                 * without the 2 px raise; the height is read before the
                 * length test */
                int fh = p->fontMetrics().height();
                if ( l )
                    p->drawText(gx+m_x20-ox, gy-oy+fh+(m_x52-fh)/2, c, l );
                p->setClipping( false );
            }

        }
        if ( selected )
            p->setPen( ( isPrint || QPaintDeviceMetrics(p->device()).depth() > 1) ? fmt->color() : cg.text() );

        if ( isPrint && !printString.isEmpty() && !m_rt0->m_rich60.haveSameFormat( m_x16, m_x16 + 1) ) {
            p->drawText( printX, printY, printString );
            printString = QString();
        }
        gotoNextItem( p );
        gy = y();
    }
    if ( isPrint && !printString.isEmpty() ) {
        p->drawText( printX, printY, printString );
        printString = QString();
    }

    if (clipMode && !isPrint ) {
	QRegion rg = backgroundRegion;
#ifndef QT_NO_TRANSFORMATIONS
	QWMatrix wm = p->worldMatrix();
	rg.translate( int(wm.dx()), int(wm.dy()) );
#endif
        p->setClipRegion( rg );
        to.erase( p, r);
        p->setClipping( false );
    }
    backgroundRegion = backgroundRegion.subtract(r);
}

QStyleSheetItem::ListStyle CTextParagraph::listStyle()
{
    /* vendor @0x50b8e4 (1852 B) — round 8dE, IMPLEMENTED. THE SOURCE:
     * qrichtext.cpp:1563-1587 — transcribed verbatim. THE MACHINE:
     * the 'type' QString temp (str@5cfaec) @0x50b930 + **the QMap::
     * operator[] on the TEMPORARY map** (_ZN4QMapI7QStringS0_EixERKS0_
     * @0x50b94c — a0 = sp+28 — the non-const operator[] = the
     * detach + insert-if-missing ON THE TEMPORARY (the attributes()
     * by-value return absorbs it — the real m_attr80 untouched) +
     * the QString::operator! (qstring.h:512/668) gate + the latin1()/
     * QCString compare chain + the style->listStyle() fallbacks ×2. */
    QString s =  attributes()["type"];

    if ( !s )
        return m_item76->listStyle();   /* style */
    else {
        QCString sl = s.toLatin1().constData();
        if ( sl == "1" )
            return QStyleSheetItem::ListDecimal;
        else if ( sl == "a" )
            return QStyleSheetItem::ListLowerAlpha;
        else if ( sl == "A" )
            return QStyleSheetItem::ListUpperAlpha;
        sl = sl.lower();
        if ( sl == "square" )
            return QStyleSheetItem::ListSquare;
        else if ( sl == "disc" )
                return QStyleSheetItem::ListDisc;
        else if ( sl == "circle" )
            return QStyleSheetItem::ListCircle;
    }
    return m_item76->listStyle();   /* style */
}

int CTextParagraph::numberOfSubParagraph(CTextParagraph* subparagraph, bool onlyListItems)
{
    /* vendor @0x50b5f0 (756 B) — round 8dE, IMPLEMENTED. THE SOURCE:
     * qrichtext.cpp:1589-1602 — transcribed (child → m_firstChild84,
     * next → m_nextSibling92, attributes_ → m_attr80, style →
     * m_item76). */
    CTextParagraph* it = m_firstChild84;   /* child */
    int i = 1;
    if ( m_attr80.contains( "start" ) )   /* attributes_ */
        i = m_attr80["start"].toInt();

    while ( it && it != subparagraph ) {
        if ( !onlyListItems || it->m_item76->displayMode() == QStyleSheetItem::DisplayListItem )
            ++i;
        it = it->m_nextSibling92;   /* next */
    }
    return i;
}

void CRichTextFormatter::drawLabel(QPainter* p, CTextParagraph* par, int x, int y,
                                   int w, int h, int ox, int oy,
                                   QRegion& backgroundRegion,
                                   const QColorGroup& cg, const CTextOptions& to)
{
    /* vendor @0x50c020 (2332 B) — round 8dE, IMPLEMENTED. THE SOURCE:
     * qrichtext.cpp:2044-2118 (QRichTextFormatter::drawLabel — the
     * list-item label renderer — transcribed verbatim; par → par,
     * the member map: parent → m_parent0, style → m_item76, format
     * → m_fmt8 (8dD's font() accessor), **xscale → m_scale96** (the
     * +96 double — the 8db "double 1.0" identification — the vendor's
     * `size > 12 * xscale` cap is DOUBLE math ✓), **base → m_x52**
     * (the +52 line-ascent+leading/2 — 8ck), listStyle() +
     * numberOfSubParagraph() → the 8dE paragraph methods, the
     * ListStyle enum (qstylesheet.h:130-137: ListDisc=0/ListCircle/
     * ListSquare/ListDecimal/ListLowerAlpha/ListUpperAlpha), to.erase
     * → 8dC, cg.brush(QColorGroup::Foreground) → qpalette.h (8dD's
     * include). The source's switch fallthrough (the LowerAlpha n<27
     * leg FALLS INTO UpperAlpha — the vendor's own bug/quirk when
     * n >= 27 — transcribed literally) + the labelMargin walk's
     * drawLabel call from drawLine (8dD). */
    if ( !par->m_parent0 )   /* parent */
        return;
    if ( par->m_item76->displayMode() != QStyleSheetItem::DisplayListItem )
        return;

    QRect r (x - ox, y-oy, w, h ); ///#### label width?
    to.erase( p, r );
    backgroundRegion = backgroundRegion.subtract( r );
    QStyleSheetItem::ListStyle s = par->m_parent0->listStyle();

    QFont font = p->font();
    p->setFont( par->m_parent0->m_fmt8.font() );
    QFontMetrics fm( p->fontMetrics() );
    int size = fm.lineSpacing() / 3;
    if ( size > 12 * m_scale96 )
        size = int(12 * m_scale96);

    switch ( s ) {
    case QStyleSheetItem::ListDecimal:
    case QStyleSheetItem::ListLowerAlpha:
    case QStyleSheetItem::ListUpperAlpha:
        {
            int n = par->m_parent0->numberOfSubParagraph( par, true );
            QString l;
            switch ( s ) {
            case QStyleSheetItem::ListLowerAlpha:
                if ( n < 27 ) {
                    l = QChar( ('a' + (char) (n-1)));
                    break;
                }
            case QStyleSheetItem::ListUpperAlpha:
                if ( n < 27 ) {
                    l = QChar( ('A' + (char) (n-1)));
                    break;
                }
                break;
            default:  //QStyleSheetItem::ListDecimal:
                l.setNum( n );
                break;
            }
            l += QString::fromLatin1(". ");
            p->drawText( r.right() - fm.width( l ), r.top() + m_x52, l );
        }
        break;
    case QStyleSheetItem::ListSquare:
        {
            QRect er( r.right() - size * 2, r.top() + fm.height() / 2 - size / 2, size, size );
            p->fillRect( er , cg.brush( QColorGroup::Foreground ) );
        }
        break;
    case QStyleSheetItem::ListCircle:
        {
            QRect er( r.right()-size*2, r.top() + fm.height() / 2 - size / 2, size, size);
            p->drawEllipse( er );
        }
        break;
    case QStyleSheetItem::ListDisc:
    default:
        {
            p->setBrush( cg.brush( QColorGroup::Foreground ));
            QRect er( r.right()-size*2, r.top() + fm.height() / 2 - size / 2, size, size);
            p->drawEllipse( er );
            p->setBrush( Qt::NoBrush );
        }
        break;
    }

    p->setFont( font );
}

void CRichText::doLayout(QPainter* p, int width)
{
    /* vendor @0x500598 (256 B) — FULLY DECODED (round 8bl),
     * call-flow-level (the formatter = the documented stubs):
     *   CRichTextFormatter fmt — the STACK local @sp+24, ctor
     *   (CRichText&) (@0x5005c4-0x5005d8 — a0 = the local, a1 = this);
     *   invalidateLayout() (@0x5005e8 — CTextParagraph::invalidate
     *   Layout(this));
     *   flow()->initialize(width) (@0x500600-0x500624 — flow() =
     *   [this+120]; initialize(flow, width) — a1 = s2 = the width
     *   via the delay slot);
     *   fmt.initParagraph(p, this) (@0x500634 — a2 = s0 = this via
     *   the delay slot @0x500640);
     *   fmt.updateLayout(p, **-1**) (@0x500650 — a1 = s3 = the
     *   painter, a2 = -1 via the `li a2,-1` delay slot @0x50065c —
     *   NOT the width!);
     *   void return (no v0 setup — the epilogue @0x500660-0x500678).
     * The +100 height write (heightForWidth's return field) happens
     * inside the formatter's updateLayout/initParagraph — PENDING the
     * formatter round. */
    /* Qt's form (2026-12-18): flow()->initialize */
    CRichTextFormatter fmt(*this);
    invalidateLayout();
    flow()->initialize(width);
    fmt.initParagraph(p, this);
    fmt.updateLayout(p, -1);
}

bool CRichText::eat(const QString& doc, int& pos, QChar c)
{
    /* Qt 2.3's QRichText::eat (qrichtext.cpp), 2026-12-18 */
    m_flag124 = m_flag124 && (bool) ((doc.unicode())[pos] == c);
    if (m_flag124)
        pos++;
    return m_flag124;
}

bool CRichText::lookAhead(const QString& doc, int& pos, QChar c)
{
    /* Qt 2.3's QRichText::lookAhead (qrichtext.cpp), 2026-12-18 */
    return ((doc.unicode())[pos] == c);
}

bool CRichText::hasPrefix(const QString& source, int pos, QChar c)
{
    /* vendor @0x4ef65c (96 B) — FULLY DECODED (round 8bg):
     * (pos < source.len — the SIGNED slt @0x4ef66c) && [this+124]
     * != 0 (@0x4ef678 — the sticky flag: 0 → return 0 WITHOUT
     * comparing) && source[pos] == c (the byte-wise compare
     * @0x4ef69c-0x4ef6b8). The && short-circuit order matches. */
    /* Qt's form (2026-12-18) */
    if (pos >= (int)source.length())
        return FALSE;
    return m_flag124 && (source.unicode())[pos] == c;
}

bool CRichText::hasPrefix(const QString& source, int pos, const QString& s)
{
    /* vendor @0x4ef6bc (156 B) — FULLY DECODED (round 8bg; the 8bk
     * QChar correction): (pos + s.len) < source.len — the UNSIGNED
     * sltu @0x4ef6d8/dc (QUIRK: the STRICT < — a prefix ending
     * exactly at the source's end is REJECTED) → out of range → 0;
     * s.len <= 0 → 1 (@0x4ef6e8 blez → @0x4ef750 li v0,1); else the
     * bytewise loop (@0x4ef700-0x4ef744 — **QChar = {rw@0, cl@1}**:
     * byte@1 (= cl, the LOW byte) compared first @0x4ef734/0x4ef740,
     * then byte@0 (= rw) @0x4ef700 — all match → 1 at i == s.len,
     * mismatch → 0). NO sticky-flag check (unlike the QChar
     * variant). The QChar == is equivalent to the byte compares. */
    /* Qt's form (2026-12-18) */
    if (pos + s.length() >= source.length())
        return FALSE;
    for (int i = 0; i < int(s.length()); i++) {
        if ((source.unicode())[pos + i] != s[i])
            return FALSE;
    }
    return TRUE;
}

bool CRichText::eatSpace(const QString& source, int& pos, bool b)
{
    /* vendor @0x4f0c34 (344 B) — Qt 2.3's QRichText::eatSpace
     * (qrichtext.cpp:791). Corrected 2026-12-18: the old notes called
     * `li s3,160` at 0x4f0c88 dead and s3 a stale register, but that
     * instruction is the delay slot of the `b 0x4f0cdc` at 0x4f0c84
     * and always runs. Spaces are eaten; NBSP (0xA0) only when b
     * (includeNbsp). Returns whether anything was eaten. Identical. */
    int old_pos = pos;
    while (pos < int(source.length()) && (source.unicode())[pos].isSpace()
           && (b || (source.unicode())[pos] != QChar(0x00a0U)))
        pos++;
    return old_pos < pos;
}

void CTextParagraph::invalidateLayout()
{
    /* vendor @0x4ef954 (104 B) — Qt's QTextParagraph::invalidateLayout
     * (qrichtext.cpp; implemented 2026-12-18): dirty (+104) on this and
     * every child, recursively. */
    m_flag104 = TRUE;
    CTextParagraph* b = m_firstChild84;
    while (b) {
        b->m_flag104 = TRUE;
        b->invalidateLayout();
        b = b->m_nextSibling92;
    }
}

CTextParagraph* CTextParagraph::lastChild() const
{
    /* vendor @0x4efbf0 (84 B, const) — round 8ca (the control flow) +
     * 8ci (the tree model: +84 = firstChild, +92 = nextSibling, +0 =
     * parent) — IMPLEMENTED. The deepest last descendant: a0 =
     * firstChild; if none → this; else walk the +92 (nextSibling)
     * chain to the LAST sibling (@0x4efc1c-24 — the loop; the delay-
     * slot `b 4efc3c` @0x4efc10 serves the a0 == 0 fall-through →
     * return this) and TAIL-recurse lastChild(a0) (@0x4efc2c-34, the
     * -29036(gp) slot = lastChild itself). */
    CTextParagraph* a0 = m_firstChild84;
    if (a0 == 0)
        return (CTextParagraph*)this;
    while (a0->m_nextSibling92 != 0)
        a0 = a0->m_nextSibling92;
    return a0->lastChild();
}

CTextParagraph* CTextParagraph::nextInDocument() const
{
    /* vendor @0x4ef9bc (96 B, const) — round 8ca + 8ci — IMPLEMENTED.
     * The inorder SUCCESSOR: v0 = nextSibling (@0x4ef9c8); if present
     * → descend the +84 (firstChild) chain to the LEFTMOST descendant
     * (@0x4ef9e4) and return it; else if (parent) TAIL
     * nextInDocument(parent) (@0x4efa0c, the -28228(gp) slot); else 0
     * (@0x4ef9f4). */
    CTextParagraph* v0 = m_nextSibling92;
    if (v0 != 0) {
        while (v0->m_firstChild84 != 0)
            v0 = v0->m_firstChild84;
        return v0;
    }
    if (m_parent0 != 0)
        return m_parent0->nextInDocument();
    return 0;
}

CTextParagraph* CTextParagraph::prevInDocument() const
{
    /* vendor @0x4efa1c (128 B, const) — round 8ca + 8ci — IMPLEMENTED.
     * The inorder PREDECESSOR: v0 = prevSibling (@0x4efa28); if none →
     * the parent path: if (parent) TAIL prevInDocument(parent)
     * (@0x4efa84-8c, the -23264(gp) slot) else return v0 (0)
     * (@0x4efa94). Else (v0 = prevSibling): v1 = [v0+84] (its
     * firstChild); if none → return v0 (@0x4efa40 → 0x4efa94); else
     * the RIGHTMOST-descendant loop (@0x4efa48-64): v0 = v1; while
     * ([v0+92]) v0 = [v0+92] (walk to the last sibling); if ([v0+84])
     * v0 = [v0+84] (descend) and repeat; return v0. */
    /* Qt 2.3's QTextParagraph::prevInDocument (2026-12-18) */
    if ( m_prevSibling88 ){
        CTextParagraph* b = m_prevSibling88;
        while ( b->m_firstChild84 ) {
            b = b->m_firstChild84;
            while ( b->m_nextSibling92 )
                b = b->m_nextSibling92;
        }
        return b;
    }
    if ( m_parent0 ) {
        return m_parent0->prevInDocument();
    }
    return 0;
}

/* alignment(): inline in crichtext.h (Qt form, 2026-12-18) */

int CTextParagraph::labelMargin() const
{
    /* vendor @0x4f7ff8 (508 B, const) — round 8cl, IMPLEMENTED. The
     * LIST-LABEL margin:
     *
     * - if (m_item76->displayMode() != DisplayListItem) return 0
     *   (@0x4f801c-0x4f8044 — the QStyleSheetItem::displayMode() call
     *   + `li v1,2` + `beq v0,v1,4f8060`; the DisplayMode enum
     *   qstylesheet.h:68-73: DisplayBlock=0, DisplayInline=1,
     *   DisplayListItem=2, DisplayNone=3 — the label margin applies
     *   ONLY to list items).
     * - else: the placeholder label **"123. "** (str@5d070c — the list
     *   numbering example) measured in the paragraph FORMAT's font:
     *   - tmp = QFont(fmt.font) (@0x4f8060-68 — the a1 = this+16 =
     *     the fmt member @+8's font @+8 — 8cf; the stack tmp @sp+28);
     *   - fm = QFontMetrics(tmp) (@0x4f8078-84 — the stack @sp+32);
     *   - ~tmp font (@0x4f8090-98 — QFontMetrics copied it);
     *   - return fm.width(QString::fromLatin1("123. ", -1))
     *     (@0x4f80a4-0xd0 — qfontmetrics.h:71 `int width(const
     *     QString&, int len = -1) const`);
     * - the QString temp release (@0x4f80e0-0x4f811c — the inlined
     *   ~QString idiom) + ~QFontMetrics (@0x4f8124-0x4f8130); return
     *   the width (@0x4f8134 move v0,s0). The exception landing pad
     *   @0x4f815c+ = the EH cleanup machinery (not modeled).
     *
     * The skeleton's fmt member (m_opaque8[52]) is OPAQUE/unconstructed
     * (the ctor stub ignores the fmt arg) — the font read is the RAW
     * this+16, mirroring the vendor's memory model (the vendor
     * copy-constructs the CTextCharFormat at +8 in the real ctor). */
    /* Qt's form (2026-12-18): format.font() returns a copy */
    if (m_item76->displayMode() != QStyleSheetItem::DisplayListItem)
        return 0;
    QFontMetrics fm(m_fmt8.font());
    return fm.width(QString::fromLatin1("123. "));
}

/* totalLabelMargin(): inline in crichtext.h (Qt form, 2026-12-18) */

/* totalMargin(): inline in crichtext.h (Qt form, 2026-12-18) */

/* bottomMargin(): inline in crichtext.h (Qt form, 2026-12-18) */

/* topMargin(): inline in crichtext.h (Qt form, 2026-12-18) */

/* ---- round 8dW: the OUT-OF-LINE ctor/dtor/flow moves (the symbol
 * matches: the vendor exports _ZN15CTextRichStringC1EP21CTextFormat
 * Collection + D1, _ZN9CTextFlowC1Ev + D1, _ZNK14CTextParagraph4flow
 * Ev + _ZN14CTextParagraphD1Ev as T — the skeleton's inline forms
 * emitted none (or weak) — the source structure: qrichtext.cpp
 * :1720/1728 (rich-string), :2730 (flow), qrichtext_p.h:323 (flow()
 * decl). **~CTextParagraph: THE CHILD LOOP** (the machine's D1 leg 1
 * — the recursive tree teardown — the 8bt "no children" note obsolete
 * (parse implemented — the children heap @994+ — the DisplayNone
 * deletes @1157 happen BEFORE the linking → no double-free —
 * verified). The ~CRichText flow/+132 legs: PENDING (the ownership
 * ambiguity — @627 borrow vs @866 new). ---- */

CTextRichString::CTextRichString(CTextFormatCollection* coll)
{ m_array0 = 0; m_len8 = 0; m_coll = coll; m_cap4 = 0; }

CTextRichString::~CTextRichString() { clear(); }

CTextFlow::CTextFlow()
{
    /* Qt 2.3's QTextFlow ctor (2026-12-18) */
    m_width0 = m_x4 = m_x8 = m_x12 = 0;
}

CTextFlow::~CTextFlow() {}

CTextFlow* CTextParagraph::flow() const { return m_flow120; }

CTextParagraph::~CTextParagraph()
{
    /* the machine's D1 leg 1 (@0x502ac0-502b08): the child teardown
     * loop — the recursive tree deletion (the source qrichtext.cpp
     * :1656-1662: while (child) { tmp = child; child = child->next;
     * delete tmp; } — the machine: s0 = [this+84]; loop { v0 =
     * [s0+92]; [this+84] = v0; ~D1(s0); operator delete(s0) }).
     * Legs 2/3/5 (m_attr80/m_rich60/m_context128) = the automatic
     * member dtors; leg 4 (fmt+8 — opaque) — the documented gap. */
    while (m_firstChild84) {
        CTextParagraph* tmp = m_firstChild84;
        m_firstChild84 = tmp->m_nextSibling92;
        delete tmp;
    }
}

void CTextFlow::initialize(int w)
{
    /* vendor @0x4efff8 (84 B): [this+0] = width, [this+4] = 0,
     * [this+8] = 0 (@0x4f001c-0x4f0024), then **QGList::clear()**
     * (libqte 0x1371EC — runtime-GOT-probe-resolved, 8bm) on both
     * lists (+16 @0x4f0028, +48 @0x4f0038 — the tail jump) —
     * "re-init = width + clear both custom-item lists" (the 8ba
     * "constructing sub-objects" reading was WRONG). */
    /* Qt 2.3's QTextFlow::initialize (2026-12-18) */
    m_x8 = 0;
    m_width0 = w;
    m_x4 = 0;

    m_items16.clear();
    m_items48.clear();
}

/* ---- round 8cx: CTextCustomItem — the REAL abstract base (the 8cp/
 * 8cq investigation rounds' "vptr-only" reading CORRECTED: the base's
 * OWN realize/resize write [this+16], so the base DECLARES the
 * geometry quad x@+8/y@+12/w@+16/h@+20 — POD, no dtor teardown) +
 * the CTextFlow floating-item family (adjustLMargin/adjustRMargin/
 * registerFloatingItem/drawFloatingItems). The vtable slot order
 * (D1/D0/draw-pure/realize/placement/breakLine/clearBehind/noErase/
 * expandsHorizontally/ownLine/resize/isTable) == the declaration
 * order → the compiler's vtable matches _ZTV15CTextCustomItem
 * @0x63cd78 slot-for-slot. ---- */

/* ~CTextCustomItem is inline in the class (vendor D1 @0x5181f4 (32 B):
 * the vptr reset only; D0 @0x5181d4; no D2 — the derived dtors inline
 * it). */

void CTextCustomItem::realize(QPainter*)
{
    /* vendor @0x518030 (8 B): `jr ra` + the DELAY SLOT `sw zero,16
     * (a0)` — m_w16 = 0 (the (re-)realize resets the width; the 8cp
     * "empty default" reading MISSED the delay slot). */
    m_w16 = 0;
}

int CTextCustomItem::placement() const
{
    /* vendor @0x518038 (8 B): `jr ra; move v0,zero` — return 0. The
     * DERIVED overrides: CTextTable [this+96] @0x518118, CTextImage
     * [this+44] @0x5180fc; placement 2 = RIGHT (the makeLineLayout
     * caller @0x4fff04-1c tests == 2 for the registerFloatingItem
     * bool). */
    return 0;
}

bool CTextCustomItem::breakLine() const
{
    /* vendor @0x518040 (56 B): the vtable +36 slot call = ownLine()
     * (`lw v0,0(a0); lw t9,36(v0); jalr t9` @0x51804c-5c) — a VIRTUAL
     * delegate. CTextLineBreak overrides → 1 @0x5180e0. */
    return ownLine();
}

int CTextCustomItem::clearBehind() const
{
    /* vendor @0x518078 (8 B): `jr ra; move v0,zero` — return 0.
     * CTextLineBreak overrides → its +24 field @0x5180e8 (`lw v0,
     * 24(a0)`) — a Clear value. */
    return 0;
}

bool CTextCustomItem::noErase() const
{
    /* vendor @0x518080 (8 B): return 0. CTextTable overrides → 1
     * @0x518108. */
    return 0;
}

bool CTextCustomItem::expandsHorizontally() const
{
    /* vendor @0x518088 (8 B): return 0. CTextTable → 1 @0x518110;
     * CTextHorizontalLine → 1 @0x5180d8. */
    return 0;
}

bool CTextCustomItem::ownLine() const
{
    /* vendor @0x518090 (56 B): the vtable +32 slot call =
     * expandsHorizontally() (`lw t9,32(v0); jalr t9` @0x51809c-ac) —
     * a VIRTUAL delegate (the 8cq "ownLine→expandsHorizontally"
     * reading CONFIRMED with the slot arithmetic: +36/4 = 9 = ownLine
     * from the vptr, +32/4 = 8 = expandsHorizontally). */
    return expandsHorizontally();
}

void CTextCustomItem::resize(QPainter*, int w)
{
    /* vendor @0x5180c8 (8 B): `jr ra` + the DELAY SLOT `sw a2,16(a0)`
     * — m_w16 = w (the 8cp "EMPTY" reading MISSED the delay slot).
     * CTextTable overrides @0x4f15cc (608 B). */
    m_w16 = w;
}

bool CTextCustomItem::isTable() const
{
    /* vendor @0x5180d0 (8 B): `jr ra; move v0,zero` — return 0.
     * CTextTable overrides → 1 @0x518124. */
    return 0;
}

void CTextFlow::adjustFlow(int& yp, int w, int h, bool pages)
{
    /* Qt 2.3's QTextFlow::adjustFlow (qrichtext.cpp), 2026-12-18 */
    if ( w > m_x4 )
        m_x4 = w;


    if ( pages && m_x12 > 0 ) { // check pages
        int ty = yp;
        int yinpage = ty % m_x12;
        if ( yinpage <= 2 )
            yp += 2 - yinpage;
        else
            if ( yinpage + h > m_x12 - 2 )
            yp += ( m_x12 - yinpage ) + 2;
    }

    if ( yp + h > m_x8 )
        m_x8 = yp + h;

}
int CTextFlow::adjustLMargin(int y, int margin, int extra)
{
    /* vendor @0x4f0448 (216 B, _ZN9CTextFlow13adjustLMarginEiii) —
     * round 8cx, IMPLEMENTED. The left-margin walk over **m_items16**
     * (s1 = a0+16 @0x4f0474; the QGList::first() -20568(gp) @0x4f0470
     * + next() -25348(gp) @0x4f04a0 — the UNTYPED stubs; the typed
     * QList<T> wrappers are identical casts, qlist.h:88-91):
     *   gate (@0x4f049c-0c4): v1 = [item+12]; if (y < v1) skip;
     *     v0 = v1 + [item+20]; if (!(y < v0)) skip — the item's
     *     VERTICAL span [m_y12, m_y12+m_h20) must contain y;
     *   accumulate (@0x4f04c8-0e8): v1 = [item+8] + [item+16] + extra
     *     (x + w + extra — the item's RIGHT edge + the gap); if
     *     (margin < v1) margin = v1 — the widest wins;
     *   return margin (@0x4f0500 — s0).
     * The caller adjustHorizontalMargins @0x4f0574/0x4f0714 passes
     * (flow=[f+4], y=[f+84]+s1, margin=[f+68], extra=(int)((double)
     * [f+96]*4.0) — the rodata double 4.0 @0x5CFF70). */
    for (CTextCustomItem* item = m_items16.first(); item != 0;
         item = m_items16.next()) {
        if (y < item->m_y12)
            continue;
        if (y >= item->m_y12 + item->m_h20)
            continue;
        int v = item->m_x8 + item->m_w16 + extra;
        if (margin < v)
            margin = v;
    }
    return margin;
}

int CTextFlow::adjustRMargin(int y, int margin, int extra)
{
    /* vendor @0x4f0364 (228 B, _ZN9CTextFlow13adjustRMarginEiii) —
     * round 8cx, IMPLEMENTED. The MIRROR over **m_items48** (s1 =
     * a0+48 @0x4f0394; first() @0x4f0390 / next() @0x4f03c4):
     *   gate (@0x4f03c0-3e4): the SAME y-span test on [item+12]/
     *     [item+20];
     *   accumulate (@0x4f03ec-40c): v1 = [this+0] - [item+8] - extra
     *     (m_width0 - x - extra — a right-placed item runs to the
     *     page edge, so only its LEFT edge + the gap matter); if
     *     (margin < v1) margin = v1.
     * The callers adjustHorizontalMargins @0x4f0604/0x4f07f0 +
     * gotoNextLine @0x4f2630/0x4f2720. */
    for (CTextCustomItem* item = m_items48.first(); item != 0;
         item = m_items48.next()) {
        if (y < item->m_y12)
            continue;
        if (y >= item->m_y12 + item->m_h20)
            continue;
        int v = m_width0 - item->m_x8 - extra;
        if (margin < v)
            margin = v;
    }
    return margin;
}

void CTextFlow::registerFloatingItem(CTextCustomItem* item, bool right)
{
    /* vendor @0x4f0b8c (168 B, _ZN9CTextFlow20registerFloatingItem
     * EP15CTextCustomItemb) — round 8cx, IMPLEMENTED. The
     * registration with the placement route + the dedupe:
     *   `and a2,a2,0xff` @0x4f0bb4 (the bool ABI hygiene);
     *   right (!= 0): contains(m_items48, item) (@0x4f0bcc — the
     *     -22896(gp) stub) → if found, return (@0x4f0be0 beqz→
     *     @0x4f0c1c is the NOT-found TAIL append); else TAIL
     *     append(m_items48, item) (@0x4f0c2c `jr t9`);
     *   left (== 0, @0x4f0c00): the same on **m_items16** (contains
     *     then the TAIL append @0x4f0c1c-30).
     * The SOLE caller makeLineLayout @0x4fff10 passes
     * (item->placement() == 2) — the vtable +16 placement call
     * @0x4ffef8 + `xori v0,v0,2` @0x4fff04 + `sltiu a2,v0,1`
     * @0x4fff1c — placement 2 = RIGHT → m_items48. */
    /* Qt's form (2026-12-18): two append sites */
    if (right) {
        if (!m_items48.contains(item))
            m_items48.append(item);
    }
    else if (!m_items16.contains(item))
        m_items16.append(item);
}

void CTextFlow::drawFloatingItems(QPainter* p, int i2, int i3, int i4,
                                  int i5, int i6, int i7, QRegion& r,
                                  QColorGroup const& cg,
                                  CTextOptions const& opts)
{
    /* vendor @0x4f01bc (424 B, _ZN9CTextFlow17drawFloatingItems
     * EP8QPainteriiiiiiR7QRegionRK11QColorGroupRK12CTextOptions) —
     * round 8cx, IMPLEMENTED. TWO passes — m_items16 (s0 = a0+16
     * @0x4f01fc; first() @0x4f01f8) THEN m_items48 (s0 = this+48
     * @0x4f02b0; first() @0x4f02ac) — the SAME body (@0x4f0240-02a4
     * and @0x4f02cc-0330, duplicated by the compiler):
     *   per item: the vtable +8 slot = **draw** (@0x4f0274 `lw t9,
     *     8(v0)` where v0 = [item+0] — slot 2 from the vptr: D1/+0,
     *     D0/+4, draw/+8 ✓); called as draw(p, [item+8], [item+12],
     *     i2, i3, i4, i5, i6, i7, r, cg, opts) — the item's OWN x/y
     *     (@0x4f0248-4c `lw a2,8(a0); lw a3,12(a0)`) become draw's
     *     first two ints; the six forwarded ints via the outgoing
     *     stack 16..36(sp) = v1/s8/s7/s6/s5/s4 (@0x4f0250-68); the
     *     three refs via 40/44/48(sp) = s3/s2/s1 (@0x4f026c-70).
     *   the next() stub (-25348(gp)) loops while non-null
     *     (@0x4f02a0/0x4f032c).
     * The callers: CRichText::draw @0x50e4bc + CTextEdit::
     * drawContentsOffset @0x4ecafc. */
    CTextCustomItem* item;
    for (item = m_items16.first(); item != 0; item = m_items16.next())
        item->draw(p, item->m_x8, item->m_y12, i2, i3, i4, i5, i6, i7,
                   r, cg, opts);
    for (item = m_items48.first(); item != 0; item = m_items48.next())
        item->draw(p, item->m_x8, item->m_y12, i2, i3, i4, i5, i6, i7,
                   r, cg, opts);
}

/* ---- round 8cc: CTextFormatCollection::unregisterFormat (declared) +
 * CTextRichString::clear IMPLEMENTED. (The former shared_null asm-label
 * alias in crichtext.h is gone; see the note there; nothing here
 * needed it.) ---- */

CTextFormatCollection::CTextFormatCollection()
    : m_dict(199, TRUE)
{
    m_current28 = 0;   /* `sw zero,28(s0)` @0x4f19a8 */
}

void CTextFormatCollection::unregisterFormat(const CTextCharFormat& format)
{
    /* Qt 2.3's QTextFormatCollection::unregisterFormat (qrichtext.cpp), 2026-12-18 */
    CTextCharFormat* f;

    if ( format.isAnchor() ) {
        // fancy speed optimization: do _not_ share any anchors to keep the map smaller
        // see registerFormat()
        f = (CTextCharFormat*)&format;
        if ( f->deref() ) {
            if ( f == m_current28 )
                m_current28 = 0;
            delete f;
        }
        return;
    }

    if ( format.m_backptr40 == this )
        f = ( CTextCharFormat*)&format;
    else
        f = m_dict[ format.m_key20 ];

    if ( f ) {
        if ( f->deref() ) {
            if ( f == m_current28 )
                m_current28 = 0;
            m_dict.remove( format.m_key20 );
            delete f;
        }
    }
}

void CTextRichString::clear()
{
    /* Qt 2.3's QTextRichString::clear (qrichtext.cpp), 2026-12-18 */
    for (int i = 0; i < m_len8; ++i )
        m_coll->unregisterFormat( *m_array0[i].format );
    if ( m_array0 )
        delete [] m_array0;
    m_array0 = 0;
    m_len8 = 0;
    m_cap4 = 0;
}

void CTextRichString::setLength(int l)
{
    /* Qt 2.3's QTextRichString::setLength (qrichtext.cpp), 2026-12-18 */
    if ( l <= m_cap4 ) {
        m_len8 = l; // TODO shrinking
        return;
    } else {
        m_cap4 = QMAX( l*2, 40 );
        CTextRichStringItem* newitems = new CTextRichStringItem[m_cap4];
        for (int i = 0; i < m_len8; ++i )
            newitems[i] = m_array0[i];
        if ( m_array0 )
            delete [] m_array0;
        m_array0 = newitems;
        m_len8 = l;
    }
}


CTextRichString& CTextRichString::operator=(const CTextRichString& other)
{
    /* Qt 2.3's QTextRichString::operator= (qrichtext.cpp), 2026-12-18 */
    clear();
    m_coll = other.m_coll;
    m_len8 = other.m_len8;
    m_array0 = 0;
    m_cap4 = 0;
    if ( m_len8 ) {
        m_array0 = new CTextRichStringItem[ m_len8 ];
        m_cap4 = m_len8;
        for (int i = 0; i < m_len8; ++i ) {
            m_array0[i] = other.m_array0[i];
            m_array0[i].format->ref();
        }
    }
    return *this;
}


CTextCharFormat* CTextFormatCollection::registerFormat(const CTextCharFormat& format)
{
    /* Qt 2.3's QTextFormatCollection::registerFormat (qrichtext.cpp), 2026-12-18 */
    if ( format.m_backptr40 == this ) {
        CTextCharFormat* f = ( CTextCharFormat*) &format;
        f->ref();
        m_current28 = f;
        return f;
    }

    if ( m_current28 ) {
        if ( format.m_key20 == m_current28->m_key20 ) {
            m_current28->ref();
            return m_current28;
        }
    }

    if ( format.isAnchor() ) {
        // fancy speed optimization: do _not_ share any anchors to keep the map smaller
        // see unregisterFormat()
        m_current28 =  new CTextCharFormat( format );
        return m_current28;
    }

    CTextCharFormat *fc = m_dict[ format.m_key20 ];
    if ( fc ) {
        fc->ref();
        m_current28 = fc;
        return fc;
    } else {
        CTextCharFormat *f = new CTextCharFormat( format );
        f->m_backptr40 = this;
        m_dict.insert( f->m_key20, f );
        m_current28 = f;
        return f;
    }
}

void CTextRichString::insert(int index, const QString& c,
                             const CTextCharFormat& form)
{
    /* Qt 2.3's QTextRichString::insert (qrichtext.cpp), 2026-12-18 */
    CTextCharFormat* f = m_coll->registerFormat( form );

    if ( index >= m_len8 ) {                    // insert after end
        setLength( index+1 );
    } else {                                    // normal insert
        int nlen = m_len8 + 1;
        setLength( nlen );
        for (int i = m_len8-1; i > index; --i)
            m_array0[i] = m_array0[i-1];
    }

    m_array0[index].c = c;
    m_array0[index].format = f;
    m_array0[index].width = -1;
}

/* ---- round 8cy: the table cluster — CTextTableCell (the QLayoutItem
 * subclass, 68 B) + CTextTable (the CTextCustomItem subclass, 100 B).
 * The full decode + the vtable/ownership proofs are in the header's
 * 8cy block comment. ---- */

CTextTableCell::CTextTableCell(CTextTable* table, int row, int column,
                               const QMap<QString, QString>& attr,
                               const QStyleSheetItem* style,
                               const CTextCharFormat& fmt,
                               const QString& context,
                               const QMimeSourceFactory& factory,
                               const QStyleSheet* sheet,
                               const QString& doc,
                               int& pos)
{
    /* Qt 2.3's QTextTableCell ctor (qrichtext.cpp), 2026-12-18. Field
     * map: maxw m_w56, minw m_w60, parent m_table24, row_/col_
     * m_row36/m_col40, stretch_ m_pct52, richtext m_rich28, rowspan_/
     * colspan_ m_rowSpan44/m_colSpan48, background m_brush32,
     * hasFixedWidth m_flag64. */
    m_w56 = QWIDGETSIZE_MAX;
    m_w60 = 0;

    m_table24 = table;
    m_row36 = row;
    m_col40 = column;
    m_pct52 = 0;
    m_rich28 = new CRichText( attr, doc, pos, style,
                              fmt, context, m_table24->m_margin72, &factory, sheet );
    m_rowSpan44 = 1;
    m_colSpan48 = 1;
    if ( attr.contains("colspan") )
        m_colSpan48 = attr["colspan"].toInt();
    if ( attr.contains("rowspan") )
        m_rowSpan44 = attr["rowspan"].toInt();

    m_brush32 = 0;
    if ( attr.contains("bgcolor") ) {
        m_brush32 = new QBrush(QColor( attr["bgcolor"] ));
    }

    m_flag64 = FALSE;
    if ( attr.contains("width") ) {
        bool b;
        QString s( attr["width"] );
        int w = s.toInt( &b );
        if ( b ) {
            m_w56 = w;
            m_w60 = m_w56;
            m_flag64 = TRUE;
        } else {
            s = s.trimmed();
            if ( s.length() > 1 && s[ (int)s.length()-1 ] == '%' )
                m_pct52 = s.left( s.length()-1).toInt();
        }
    }

    m_table24->addCell( this );
}

CTextTableCell::~CTextTableCell()
{
    /* vendor D1 @0x503504 (368 B) — IMPLEMENTED. The sequence:
     *   1. the vptr = _ZTV14CTextTableCell+8 (@0x503528-3c — automatic);
     *   2. s0 = [cell+32] (the brush); if (s0): ~QBrush (D1 @0x503540)
     *      + operator delete (@0x503558);
     *   3. [cell+32] = 0 (@0x503578, the beqz delay slot — both paths);
     *      s0 = [cell+28] (the rich); if (s0): s1 = [cr+4] (the DICT — loaded BEFORE
     *      ~CRichText @0x503580); ~CRichText D1 (@0x503584 — the
     *      -24692(gp) slot) + operator delete (@0x503594); if (s1):
     *      the vptr → _ZTV5QDictI15CTextCharFormatE+8 (@0x5035b0-bc) +
     *      QGDict::clear (@0x5035b4-c4) + QGDict::D2 (@0x5035d0-dc) +
     *      operator delete (@0x5035e8-f4) — == `delete s1` since
     *      QGDict::~QGDict clears first (qgdict.cpp:260-262);
     *   4. the TAIL QLayoutItem::D2 (@0x503600-1c) — automatic (the
     *      base dtor).
     * The [cr+4] dict ownership: NEITHER ~CRichText NOR ~CTextParagraph
     * owns it (the skeleton's 8bp note family) — the CELL does. */
    /* Qt 2.3's ~QTextTableCell (qrichtext.cpp:3052), matched
     * 2026-12-18: the brush pointer is cleared on both paths (the
     * 0x503578 delay slot) and the rich-text pointer is NOT cleared. */
    delete m_brush32;
    m_brush32 = 0;
    CTextFormatCollection* formats = m_rich28 ? m_rich28->m_dict4 : 0;
    delete m_rich28;
    delete formats;
}

QSize CTextTableCell::sizeHint() const
{
    /* Qt 2.3's QTextTableCell::sizeHint (qrichtext.cpp), 2026-12-18 */
    //### see QLabel::sizeHint()
    return QSize(m_w56,0).expandedTo( minimumSize() );
}

QSize CTextTableCell::minimumSize() const
{
    /* Qt 2.3's QTextTableCell::minimumSize (qrichtext.cpp), 2026-12-18 */
    if ( m_pct52 )
        return QSize( QMAX( m_w60, m_table24->m_w16 * m_pct52 / 100 - 2*m_table24->m_cellspacing76), 0);
    return QSize(m_w60,0);
}

QSize CTextTableCell::maximumSize() const
{
    /* vendor @0x4f1248 (20 B, const) — IMPLEMENTED: `li v1,32767` +
     * the two stores ([sret+4] in the delay @0x4f1250, [sret+0]
     * @0x4f1258) — QSize(32767, 32767). */
    return QSize(32767, 32767);
}

QSizePolicy::ExpandData CTextTableCell::expanding() const
{
    /* vendor @0x4effa4 (8 B, const): `jr ra; li v0,3` — **3 =
     * QSizePolicy::BothDirections** (qsizepolicy.h:58-61:
     * BothDirections = Horizontal|Vertical = 1|2). */
    return QSizePolicy::BothDirections;
}

void CTextTableCell::setGeometry(const QRect& r)
{
    /* vendor @0x500a0c (200 B) — IMPLEMENTED. The sequence:
     *   width = [r+8] - [r+0] + 1 (r.x2 - r.x1 + 1 — the raw member
     *   reads @0x500a34-44 + the `addiu s1,v0,1` @0x500a58);
     *   s3 = [this+28] (the rich); flow = rich->flow() (the
     *   _ZNK14CTextParagraph4flowEv slot @0x500a40 — CRichText
     *   INHERITS flow() (the skeleton: CRichText : CTextParagraph));
     *   if (flow->m_width0 != width): painter() ([table+60] — the
     *   _ZNK14CTextTableCell7painterEv slot @0x500a68) + rich-
     *   >doLayout(painter, width) (the _ZN9CRichText8doLayoutEP8QPainter
     *   i slot @0x500a84 — the skeleton's 8bl call-flow impl);
     *   THEN the quad store (@0x500a98-af4): +8 = [r+0] (x1), +12 =
     *   [r+4] (y1), +16 = [r+8] (x2), +20 = [r+12] (y2) — the raw
     *   member copy == `m_rect8 = r`. */
    int width = r.right() - r.left() + 1;
    CRichText* cr = m_rich28;
    CTextFlow* flow = cr->flow();
    if (flow->m_width0 != width)
        cr->doLayout(painter(), width);
    m_rect8 = r;
}

QRect CTextTableCell::geometry() const
{
    /* vendor @0x4effb4 (40 B, const): the raw 4-word copy — [sret+0..
     * 12] = [this+8..20] (@0x4effb8-d8 — t0/v1/a2/a3) — the cell's
     * quad IS the QRect at +8 (the member order x1/y1/x2/y2 matches
     * qrect.h:128-133) → == returning m_rect8. */
    return m_rect8;
}

bool CTextTableCell::isEmpty() const
{
    /* vendor @0x4effac (8 B, const): `jr ra; move v0,zero` — false.
     * The vendor NEVER reports a cell empty. */
    return false;
}

bool CTextTableCell::hasHeightForWidth() const
{
    /* vendor @0x4effdc (8 B, const): `jr ra; li v0,1` — true. */
    return true;
}

int CTextTableCell::heightForWidth(int w) const
{
    /* vendor @0x500954 (184 B, const) — IMPLEMENTED. The sequence:
     *   s1 = [this+60]; if (s1 < w) s1 = w (@0x500978-8c — wMax =
     *   max(m_w60, w));
     *   s0 = [this+28] (the rich); flow = rich->flow() (@0x50097c/
     *   0x500994 — the inherited flow());
     *   if (flow->m_width0 ([flow+0] @0x50099c) != wMax): painter()
     *   (@0x5009a8) + rich->doLayout(painter, wMax) (@0x5009c4 — the
     *   a2 = s1 @0x5009d0);
     *   return **flow->m_x8** (@0x5009ec `lw v0,8(v0)` — the flow's
     *   laid-out HEIGHT field after doLayout — the 8ba/8bm +8 member;
     *   the `beq v1,s1,5009dc` @0x5009ac skips doLayout when the
     *   width already matches). */
    /* Qt's form (2026-12-18): flow() is re-read after the layout */
    w = QMAX(m_w60, w);
    if (m_rich28->flow()->m_width0 != w)
        m_rich28->doLayout(painter(), w);
    return m_rich28->flow()->m_x8;
}

QPainter* CTextTableCell::painter() const
{
    /* vendor @0x4effe4 (20 B, const, NON-virtual — not a vtable slot):
     * `lw v1,24(a0)` (the table back-ptr) + `lw v0,60(v1)` — return
     * [table+60] = m_table24->m_painter60 (the table's current painter
     * — set during the draw pass). */
    return m_table24->m_painter60;
}

void CTextTableCell::realize()
{
    /* vendor @0x500698 (216 B, NON-virtual) — round 8do, IMPLEMENTED
     * (the full decode). The cell's width realization — the caller:
     * CTextTable::realize @0x500908 (the direct non-virtual call).
     *
     * ENTRY (@0x5006b8): **if (m_flag64 != 0) → RETURN** (the numeric
     * 'width' parsed — the computed widths must NOT overwrite it;
     * the lbu + bnez). Else:
     * - **m_rich28→>doLayout(painter(), 32767)** (@0x5006c8-0x5006e8
     *   — the UNCONSTRAINED pass; 32767 = the "no width" sentinel —
     *   the m_w56 default).
     * - **m_w56 = m_rich28→>flow()→>m_x4 + 6** (@0x5006f0-0x500714 —
     *   the natural width from the unconstrained layout (the flow's
     *   m_x4 = the width tracker) + the 6 constant (the cell
     *   margin/padding — the source-level meaning PENDING); the
     *   [cell+56] store).
     * - **m_rich28→>doLayout(painter(), 0)** (@0x500724-0x500734 —
     *   the SECOND pass, width 0 — the minimal/natural-width query).
     * - **m_w60 = m_rich28→>flow()→>m_x4** (@0x50073c-0x500758 — the
     *   flow() re-called (the twice-call idiom) AFTER the second
     *   layout; the [cell+60] store). The semantics: m_w56 = the
     *   PREFERRED width (sizeHint's max base), m_w60 = the MINIMUM
     *   width (minimumSize's cap) — the 8cy member map confirmed.
     *
     * The painter() re-call @0x500710 (the twice-call idiom — the
     * skeleton re-calls per doLayout site). The flow() re-call after
     * the second layout (the pointer = [cr+120] — doLayout doesn't
     * re-point it; the m_x4 re-read is the point). */
    /* Qt 2.3's QTextTableCell::realize (2026-12-18) */

    if ( m_flag64 )
        return;

    m_rich28->doLayout(painter(), QWIDGETSIZE_MAX );
    m_w56 = m_rich28->flow()->m_x4 + 6;
    m_rich28->doLayout(painter(), 0 );
    m_w60 = m_rich28->flow()->m_x4;
}

void CTextTableCell::draw(int x, int y, int ox, int oy, int cx, int cy,
                          int cw, int ch,
                          QRegion& backgroundRegion, const QColorGroup& cg,
                          const CTextOptions& to)
{
    /* vendor @0x50e518 (1192 B, NON-virtual — NOT a vtable slot) —
     * round 8dF, IMPLEMENTED. **THE SOURCE FOUND**: qrichtext.cpp
     * :3133-3158 (QTextTableCell::draw — the QPainter-LESS form: the
     * painter comes from painter() = [table+60] (the 8cy mapping —
     * IMPLEMENTED: m_table24->m_painter60)). The member map:
     * richtext -> m_rich28 (the 8dz cell-ctor's owned CRichText),
     * geom -> m_rect8, background -> m_brush32. THE SOURCE:
     *   if ( richtext->flow()->width != geom.width() )
     *       richtext->doLayout(painter(), geom.width());
     *   QTextOptions o(to);              **the OPTIONS COPY** (the
     *                                    implicit memberwise copy —
     *                                    the vendor's QTextOptions has
     *                                    NO explicit copy ctor)
     *   if ( background ) o.paper = background;   **the bgcolor
     *                                    override on the COPY** (the
     *                                    8dB m_brush32 — the cell's
     *                                    'bgcolor' brush)
     *   QRect r(x-ox+geom.x(), y-oy+geom.y(), geom.width(), geom.height());
     *   richtext->draw(painter(), x+geom.x(), y+geom.y(), ox, oy, cx,
     *                  cy, cw, ch, backgroundRegion, cg, o);   **the
     *                  8dC CRichText::draw recursion into the cell's
     *                  rich text**
     *   if ( devType != Printer ) { the region copy + the worldMatrix
     *                  translate + setClipRegion + o.erase(painter(), r) }
     *   backgroundRegion = backgroundRegion.subtract(r);
     * The flow()->width = m_rich28->flow()->m_width0 (the CTextFlow
     * +0 member). doLayout = the 8bl call-flow implementation. The
     * devType != Printer check: the 8dp byte-cast idiom (!= 3). */
    if ( m_rich28->flow()->m_width0 != m_rect8.width() )
        m_rich28->doLayout(painter(), m_rect8.width());

    CTextOptions o(to);
    if ( m_brush32 )
        o.paper = m_brush32;

    QRect r(x-ox+m_rect8.x(), y-oy+m_rect8.y(), m_rect8.width(), m_rect8.height());
    m_rich28->draw(painter(), x+m_rect8.x(), y+m_rect8.y(), ox, oy, cx, cy, cw, ch, backgroundRegion, cg, o );

    QPaintDevice* devC = painter()->device();
    if (devC->devType() != QInternal::Printer) {
        QRegion rg = backgroundRegion;
#ifndef QT_NO_TRANSFORMATIONS
        QWMatrix wm = painter()->worldMatrix();
        rg.translate( int(wm.dx()), int(wm.dy()) );
#endif
        painter()->setClipRegion( rg );
        o.erase( painter(), r );
    }
    backgroundRegion = backgroundRegion.subtract( r );
}

CTextTable::CTextTable(const QMap<QString, QString>& attr)
{
    /* (2026-12-18) No member-init list, as in Qt and the vendor: the
     * painter (+60) stays unset until draw(). */
    /* vendor @0x4fcf38 (4848 B) — round 8dB, IMPLEMENTED (**THE
     * SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :2812-2857 (QTextTable's ctor — transcribed verbatim; the
     * member map: cellspacing→m_cellspacing76, cellpadding→
     * **m_margin72** (the 8dz +72 identification CONFIRMED), border→
     * m_border80, innerborder→**m_x92** (default 1), outerborder→
     * **m_x84** (= the ADJUSTED cellspacing + border — the 8cy
     * "[76]+[80] on the border path" CONFIRMED + it is UNCONDITIONAL
     * in the source), layout→m_grid24, fixwidth→**m_x68**, stretch→
     * **m_x88**, place→m_placement96 (PlaceInline=0 / PlaceLeft=1
     * ("left") / PlaceRight=2 ("right") — **the 8cy "1 = LEFT??"
     * question RESOLVED**), cachewidth→**m_x64** (the LAST store = 0;
     * the 8cy "+64 = 0 (the align==1 path)" note SUPERSEDED — it is
     * cachewidth, set last)). THE MACHINE (the 8cy map): 'cellspacing'
     * scan @0x4fcfe4 → toInt → +76 @0x4fd174; 'border' x3 (the 'true'
     * → 1 @0x4fdae4 / toInt → +80 @0x4fdeb0); 'align' x2 (→ +96 = 1
     * @0x4fd87c / 2 @0x4fdc64); 'width' x2 (the toInt + the '%'
     * stretch path — the +68/+88 stores); 'cellpadding' x2 (→ +72);
     * the grid: new(84) @0x4fd4cc-d8 + QGridLayout(1, 1, **[this+76]**,
     * 0) @0x4fd4ec-4fc — **the 3rd arg reads the ADJUSTED +76** (the
     * border-path += 2 @0x4fd4b4-c0 lands BEFORE the grid ctor ≡ the
     * source order); the machine REORDERS the attribute parses through
     * the sp+40..88 locals (the stores land at the same points —
     * behaviorally identical; the source order transcribed). The base/
     * custom-item inits (the 8cy machine-proven stores): m_flag4 = 1
     * @0x4fcf74-78, m_x8 = 0, m_y12 = 0, m_w16 = -1 (the "auto width"
     * sentinel @0x4fcf80-88), m_h20 = 0; the cells list: the skeleton's
     * member ctor automatic (the machine's QGList ctor + the
     * _ZTV5QListI14CTextTableCellE+8 vptr store @0x4fcfa8-fb/0x4fcfc0-d0
     * ≡). The m_x84 defensive zero: the machine writes +84 ONLY on the
     * border path (8cy) — the source's UNCONDITIONAL store covers it
     * (the border==0 case: the source gives 0 — the machine's garbage
     * — the skeleton's 0 = the defensive choice, documented). */

    /* ---- the source transcription (qrichtext.cpp:2817-2856) ---- */
    m_cellspacing76 = 2;
    if ( attr.contains("cellspacing") )
        m_cellspacing76 = attr["cellspacing"].toInt();
    m_margin72 = 1;
    if ( attr.contains("cellpadding") )
        m_margin72 = attr["cellpadding"].toInt();
    m_border80 = 0;
    m_x92 = 1;
    if ( attr.contains("border" ) ) {
        QString s( attr["border"] );
        if ( s == "true" )
            m_border80 = 1;
        else
            m_border80 = attr["border"].toInt();
    }

    if ( m_border80 )
        m_cellspacing76 += 2;
    m_x84 = m_cellspacing76 + m_border80;
    m_grid24 = new QGridLayout( 1, 1, m_cellspacing76 );

    m_x68 = 0;
    m_x88 = 0;
    if ( attr.contains("width") ) {
        bool b;
        QString s( attr["width"] );
        int w = s.toInt( &b );
        if ( b ) {
            m_x68 = w;
        } else {
            s = s.trimmed();
            if ( s.length() > 1 && s[ (int)s.length()-1 ] == '%' )
                m_x88 = s.left( s.length()-1).toInt();
        }
    }

    m_placement96 = 0;
    if ( attr["align"] == "left" )
        m_placement96 = 1;
    else if ( attr["align"] == "right" )
        m_placement96 = 2;
    m_x64 = 0;
}

CTextTable::~CTextTable()
{
    /* vendor D1 @0x4f2b10 (340 B) — the sequence:
     *   1. the vptr = _ZTV10CTextTable+8 (@0x4f2b34-48 — automatic);
     *   2. a0 = [this+24] (the grid); if (a0): the **virtual D0** call
     *      (the vtable+4 slot @0x4f2b4c-5c — the deleting dtor) ==
     *      `delete m_grid24` (the COMPLETE type via qlayout.h — the
     *      incomplete-type delete would skip the dtor);
     *   3. the +28 list teardown (@0x4f2b6c-a4: the vptr →
     *      _ZTV5QListI14CTextTableCellE+8 + the loader-filled slot
     *      (gp 0x644d9c) + QGList::D2 — == ~QList() { clear(); } +
     *      ~QGList — the member's automatic destruction; the list
     *      OWNS the cells via the del_item gate —
     *      QList<CTextTableCell>::deleteItem @0x518164);
     *   4. the base vptr reset (@0x4f2bac-b8 — automatic).
     * D0 @0x4f29bc (340 B) = the deleting variant (the same + the
     * operator delete tail). */
    if (m_grid24 != 0)
        delete m_grid24;
}

void CTextTable::addCell(CTextTableCell* cell)
{
    /* vendor @0x4f0130 (140 B) — IMPLEMENTED (round 8cy). The
     * sequence: QGList::append(&m_cells28, cell) (@0x4f0150-60 — the
     * a0 = this+28 list, the untyped stub -25588(gp); the typed
     * QList<T>::append == the same cast, qlist.h:60); then the grid
     * registration (@0x4f0164-9c): a0 = [this+24] (the grid); the
     * args from the CELL: a2 = [c+36] (row), a3 = [c+36]+[c+44]-1
     * (toRow — the `addu a3,a2,a3` @0x4f0180 + the `addiu a3,a3,-1`
     * delay @0x4f01a0), 16(sp) = [c+40] (col), 20(sp) = [c+40]+[c+48]
     * -1 (toCol — @0x4f0164-68/78/84/8c), 24(sp) = **0** (align);
     * QGridLayout::addMultiCell(QLayoutItem*, fromRow, toRow, fromCol,
     * toCol, align) (qlayout.h:87-88 — the mangled ...EP11QLayoutItem
     * iiiii = the 5-int form). The cell ctor SELF-CALLS this
     * (@0x515df4/0x516ca0). */
    m_cells28.append(cell);
    m_grid24->addMultiCell(cell,
                           cell->m_row36,
                           cell->m_row36 + cell->m_rowSpan44 - 1,
                           cell->m_col40,
                           cell->m_col40 + cell->m_colSpan48 - 1,
                           0);
}

void CTextTable::adjustCells(int y, int shift)
{
    /* vendor @0x4f084c (428 B, _ZN10CTextTable11adjustCellsEii)
     * — round 8dn, IMPLEMENTED (the full decode). The vertical-break
     * cell adjust — the caller: verticalBreak @0x4f0afc (the
     * adjustCells(rect.top(), the adjustFlow delta)). NON-virtual
     * (the mangled name carries no return type; the epilogue sets no
     * v0 — void; the callers unread).
     *
     * THE CELL LOOP (the QGListIterator over m_cells28 @0x4f0884 —
     * the protected-ctor caveat, the same as verticalBreak; the
     * skeleton uses the QList first()/next() — the identical
     * processing order; the vendor advances BEFORE the processing).
     * Per cell:
     * - **rect = cell→>geometry()** (@0x4f08dc-0x4f08f0 — the vtable
     *   +28 = the QLayoutItem slot 7 — the sret {x1,y1,x2,y2} at
     *   sp+32).
     * - **rect.top() >= top** (@0x4f08fc slt + the 0x4f0900 beqz →
     *   0x4f0998): **rect.moveBy(0, delta)** (@0x4f0998-0x4f09a4 —
     *   a1 = 0, a2 = delta — the in-place member fn, qrect.h:96) +
     *   **cell→>setGeometry(rect)** (@0x4f09b0-0x4f09bc — the vtable
     *   +24) + s2 = 1 (the changed flag — set via the 0x4f093c bnez
     *   DELAY SLOT — every changed cell sets it, mid-loop included).
     * - else **rect.bottom() >= top** (@0x4f0910 slt + the 0x4f0914
     *   bnez → the loop head — SKIP): **rect.y2 = delta + rect.y2**
     *   (@0x4f0918-0x4f0920 — the direct [sret+12] write — the
     *   skeleton's setBottom(delta + bottom()): the vendor Qt's
     *   setBottom = `y2 = (QCOORD)pos` qrect.h:209) + setGeometry +
     *   s2 = 1.
     * - else (the cell ENTIRELY above the line — bottom < top): the
     *   skip, s2 untouched.
     *
     * POST-LOOP (@0x4f0944): **if (s2): [table+20] += delta**
     * (@0x4f094c-0x4f0958 — **m_h20 absorbs the delta** — the table's
     * height grows by the grid-snap amount). The teardown: the
     * QGListIterator D2 @0x4f095c — automatic; the EH region
     * @0x4f09c8-0x4f09f0 NOT reproduced.
     *
     * NOTE: the two branches are behaviorally IDENTICAL (moveBy(0,
     * delta) = y2 += delta — the top unchanged); the vendor uses the
     * different source forms for the cells entirely BELOW the line
     * (the moveBy) vs STRADDLING it (the direct y2 write). */
    /* Qt's form (2026-12-18): a QListIterator over the cells */
    QListIterator<CTextTableCell> it(m_cells28);
    CTextTableCell* cell;
    bool enlarge = FALSE;
    while ((cell = it.current())) {
        ++it;
        QRect r = cell->geometry();
        if (y <= r.top()) {
            r.moveBy(0, shift);
            cell->setGeometry(r);
            enlarge = TRUE;
        } else if (y <= r.bottom()) {
            r.rBottom() += shift;
            cell->setGeometry(r);
            enlarge = TRUE;
        }
    }
    if (enlarge)
        m_h20 += shift;
}

void CTextTable::verticalBreak(int yt, CTextFlow* flow)
{
    /* vendor @0x4f09f8 (404 B, _ZN10CTextTable13verticalBreakEiP9CTextFlow)
     * — round 8dm, IMPLEMENTED (the full decode). The table's
     * line-break handling against a flow — the callers: makeLineLayout's
     * table branch (@0x500208: item→>verticalBreak(m_yQuery84, m_flow4))
     * + the floating-item walk (@0x4fff78: item→>verticalBreak(item→>
     * m_y12, m_flow4)) — the return UNUSED at both.
     *
     * ENTRY (@0x4f0a2c): v0 = flow→>m_x12 (the adjustFlow GRID —
     * CTextFlow+12); **blez → RETURN** (@0x4f0a38 — no grid, no
     * break). The vendor's return value = GARBAGE (the blez path
     * returns the grid value; the normal path the QGListIterator-D2
     * result — the callers ignore it; the skeleton returns 0 — the
     * int type UNVERIFIED but the callers discard).
     *
     * THE CELL LOOP: the vendor's QGListIterator over m_cells28
     * (@0x4f0a40 — a1 = &m_cells28; NOTE: QGListIterator's ctor is
     * PROTECTED in qglist.h:216 — the vendor's build evidently had it
     * accessible; the skeleton uses the QList first()/next() pattern
     * (drawFloatingItems' — the identical processing order: the
     * vendor captures node→>data BEFORE the advance, the skeleton's
     * first()/next() AFTER — equivalent as long as the body doesn't
     * restructure the list; adjustCells = the width redistribution).
     * s5 = 1 (the loop-constant — hoisted to the 0x4f0a5c delay slot;
     * the adjustFlow 5th arg). Per cell:
     * - **rect = cell→>geometry()** (@0x4f0a80-0x4f0a94 — the vtable
     *   +28 = the QLayoutItem slot 7 (qabstractlayout.h:100) =
     *   geometry() const — the sret {x1,y1,x2,y2}; only **rect.top()**
     *   (= y1, [sret+4]) is used).
     * - **cf = cell→>m_rich28→>flow()** (@0x4f0a98/0x4f0aa8 —
     *   CTextParagraph::flow() @0x4efc44 = `lw v0,120(a0); jr ra` —
     *   VALID: CRichText IS-A CTextParagraph (the skeleton's class!)
     *   → m_flow120. NOTE: the skeleton's cell ctor is a STUB
     *   (m_rich28 = 0 — the vendor's new(156) + the 9-arg ctor NOT
     *   constructed) → the call would NULL-deref on a skeleton-built
     *   cell — the path is reachable only via the statically-dead
     *   makeLineLayout; reproduced literally, no guard (the vendor
     *   has none).
     * - **sum = y + m_x84 + rect.top()** (@0x4f0aa4-0x4f0ab4 — the
     *   local [sp+32]; m_x84 = the table's border-path value).
     * - **flow→>adjustFlow(sum, m_w16, m_cellspacing76*2 + cf→>m_x8,
     *   true)** (@0x4f0ac8-0x4f0ae0 — the 5th arg (bool) on the
     *   stack @16(sp) = s5 = 1; cf→>m_x8 = [cf+8]; sum UPDATES IN
     *   PLACE (the int& y)).
     * - **adjustCells(rect.top(), sum_after − sum_pre)** (@0x4f0ae4-
     *   0x4f0b08 — the vendor's a1 = ((y + m_x84 + y1) − m_x84) − y =
     *   y1 (the redundant double-subtraction — the result reproduced);
     *   a2 = the adjustFlow delta).
     *
     * TEARDOWN: the QGListIterator D2 (@0x4f0b20) — automatic in the
     * skeleton (the scope exit). The EH region @0x4f0b5c-0x4f0b90
     * (the D2 leg + operator delete) — NOT reproduced. */
    /* Qt's form (2026-12-18; void — the vendor sets no return value) */
    if (flow->m_x12 <= 0)
        return;
    QListIterator<CTextTableCell> it(m_cells28);
    CTextTableCell* cell;
    while ((cell = it.current())) {
        ++it;
        int y = yt + m_x84 + cell->geometry().y();
        int oldy = y;
        flow->adjustFlow(y, m_w16, cell->m_rich28->flow()->m_x8 + 2*m_cellspacing76, true);
        int shift = y - oldy;
        adjustCells(oldy - m_x84 - yt, shift);
    }
}

void CTextTable::draw(QPainter* p, int x, int y,
                      int ox, int oy, int cx, int cy, int cw, int ch,
                      QRegion& backgroundRegion, const QColorGroup& cg,
                      const CTextOptions& to)
{
    /* vendor @0x50e9c0 (2396 B) — round 8dF, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:2919-2964 (QTextTable::draw —
     * transcribed verbatim; the member map: painter → m_painter60
     * (the FIRST store — painter = p), cells → m_cells28, outerborder
     * → m_x84, cellspacing → m_cellspacing76, border → m_border80,
     * innerborder → m_x92 (all the 8dB identifications), width →
     * m_w16, height → m_h20). The structure: the cell walk (the
     * QGList first/next — the drawFloatingItems convention) with the
     * Y-clip gate (y+outerborder+top-cellspacing < cy+ch && ...
     * +2*cellspacing+bottom >= cy) → cell->draw (the 8dF QPainter-
     * LESS form) + the per-cell border rect (the geometry ± innerborder
     * + 2*innerborder) with the **Printer → qDrawPlainRect(p, r,
     * cg.text(), innerborder)** / **else the 4 fillRect strips
     * (cg.button()) + qDrawShadePanel(p, r, cg, TRUE, innerborder)**
     * (the s = QMAX(cellspacing-2*innerborder, 0) gap strips); the
     * table-outer border block (the same dual path with border +
     * **qDrawShadePanel(p, r, cg, FALSE, border)** — sunken=FALSE
     * here vs TRUE per-cell) + **backgroundRegion.subtract(r)**.
     * The qDraw helpers: qdrawutil.h (the include added — qDrawPlain
     * Rect(QPainter*, const QRect&, const QColor&, int) + qDrawShade
     * Panel(QPainter*, const QRect&, const QColorGroup&, bool, int)).
     * The devType: the 8dp byte-cast idiom (== 3). */
    m_painter60 = p;
    for (CTextTableCell* cell = m_cells28.first(); cell; cell = m_cells28.next() ) {
	if ( y + m_x84 + cell->geometry().top() - m_cellspacing76 < cy+ch
	     && y + m_x84 + 2*m_cellspacing76 + cell->geometry().bottom() >= cy ) {
	    cell->draw( x+m_x84, y+m_x84, ox, oy, cx, cy, cw, ch, backgroundRegion, cg, to );
	    if ( m_border80 ) {
		QRect r( x+m_x84+cell->geometry().x()-m_x92-ox,
			 y+m_x84+cell->geometry().y()-m_x92-oy,
			 cell->geometry().width()+2*m_x92,
			 cell->geometry().height()+2*m_x92);
		if ( p->device()->devType() == QInternal::Printer ) {
		    qDrawPlainRect( p, r, cg.text(), m_x92 );
		} else {
		    int s = QMAX( m_cellspacing76-2*m_x92, 0);
		    if ( s ) {
			p->fillRect( r.left()-s, r.top(), s+1, r.height(), cg.button() );
			p->fillRect( r.right(), r.top(), s+1, r.height(), cg.button() );
			p->fillRect( r.left()-s, r.top()-s, r.width()+2*s, s, cg.button() );
			p->fillRect( r.left()-s, r.bottom(), r.width()+2*s, s, cg.button() );
		    }
		    qDrawShadePanel( p, r, cg, TRUE, m_x92 );
		}
	    }
	}
    }
    if ( m_border80 ) {
	QRect r ( x-ox, y-oy, m_w16, m_h20 );
	if ( p->device()->devType() == QInternal::Printer ) {
	    qDrawPlainRect( p, QRect(r.x()+1, r.y()+1, r.width()-2, r.height()-2), cg.text(), m_border80 );
	} else {
	    int s = m_border80+QMAX( m_cellspacing76-2*m_x92, 0);
	    if ( s ) {
		p->fillRect( r.left(), r.top(), s, r.height(), cg.button() );
		p->fillRect( r.right()-s, r.top(), s, r.height(), cg.button() );
		p->fillRect( r.left(), r.top(), r.width(), s, cg.button() );
		p->fillRect( r.left(), r.bottom()-s, r.width(), s, cg.button() );
	    }
	    qDrawShadePanel( p, r, cg, FALSE, m_border80 );
	}
	backgroundRegion = backgroundRegion.subtract( r );
    }
}

void CTextTable::realize(QPainter* p)
{
    /* vendor @0x500770 (484 B, _ZN10CTextTable7realizeEP8QPainter)
     * — round 8dn, IMPLEMENTED (the full decode MINUS the DPI-scale
     * block — NOT reproduced, the same cluster dependency as
     * gotoParagraph 8dh).
     *
     * ENTRY (@0x500790): **if (p == 0) → the cell loop directly**
     * (@0x500794 beqz → 0x5008e8). Else:
     * - **[table+60] = p** (@0x500798 — **the m_painter60 WRITER** —
     *   the 8cy "vendor-uninitialized" RESOLVED: realize stores the
     *   painter; the cells' painter() = [table+60] reads it back).
     * - **THE DPI-SCALE BLOCK** (@0x50079c-0x5008e4 — IMPLEMENTED
     *   round 8dB (the source qrichtext.cpp:3266-3274);
     *   the SAME family as CTextImage::realize @0x4f0f68 + gotoParagraph
     *   8dh): device = [p+4]; **if ((lhu[device+8] & 0xf) != 3)**:
     *   QPaintDeviceMetrics(device); the device's vtable+24 slot
     *   called with a1 = **7** (the H-DPI metric) → mtc1/cvt.d.w →
     *   the **0x4EF550 helper** (= the div.d by the rodata 96.0
     *   @0x5CFF68 — the SAME helper as 8dh; reached via the
     *   gp-slot[644730] = 0x4f0000 then the addiu −0xAB0) → scale =
     *   metric(7)/96.0; then the FOUR round-to-nearest double
     *   multiplies (@0x500804-0x5008cc — the cfc1/ctc1 rounding
     *   dance + cvt.w.d): **[76] = (int)(scale * [76])** (the
     *   cellspacing), **[80] = (int)(scale * [80])** (the border),
     *   **[92] = (int)(scale * [92])** (the +92 field — the table
     *   ctor's attribute mapping PENDING), **[84] = (int)(scale *
     *   [84])** (m_x84). NOTE: only ONE metric call (the 7 H-DPI —
     *   NO 8/V call here — unlike gotoParagraph's 7+8 pair). The
     *   skeleton's fields stay UNSCALED (the device-type path is
     *   gate-unreachable).
     *
     * THE CELL LOOP (@0x5008e8 — the QGList::first/next over
     * m_cells28 — NOT an iterator this time): **cell→>realize()**
     * (@0x500908 — _ZN14CTextTableCell7realizeEv — the NON-virtual
     * direct call, a0 = cell; the cell's realize @0x500698 = the
     * skeleton STUB).
     *
     * THE TAIL (@0x50093c — BOTH paths merge): **[table+16] = 0** —
     * **m_w16 = 0** (the table's width ZEROED after the cells'
     * realize — the 8cy stub comment's "overrides the base's m_w16 =
     * 0 with the table's cell-width accumulation" CORRECTED: realize
     * zeroes m_w16; the accumulation would be the cells'-realize's
     * business — PENDING). Return: void. */
    /* Qt 2.3's QTextTable::realize (2026-12-18). The painter is
     * stored even when p is null (ours stored it only for non-null).
     * Qt scales on NON-printer devices (sic), as does the vendor. */
    m_painter60 = p;
    if ( p && p->device()->devType() != QInternal::Printer ) {
        QPaintDeviceMetrics metrics(p->device());
        double xscale = scale_factor( metrics.logicalDpiX() );
        m_cellspacing76 = int(m_cellspacing76 * xscale);
        m_border80 = int(m_border80 * xscale);
        m_x92 = int(m_x92 * xscale);
        m_x84 = int(m_x84 * xscale);
    }
    for (CTextTableCell* cell = m_cells28.first(); cell; cell = m_cells28.next() )
        cell->realize();

    m_w16 = 0;
}

void CTextTable::resize(QPainter* p, int nwidth)
{
    /* vendor @0x4f15cc (608 B) — round 8dF, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:2966-2996 (QTextTable::resize —
     * transcribed verbatim; the member map: cachewidth → m_x64 (the
     * 8dB identification — the GATE), stretch → m_x88 (the 8dB %
     * path), width → m_w16, outerborder → m_x84, layout → m_grid24,
     * fixwidth → m_x68 (the 8dB width-b path), height → m_h20). The
     * "play it again, Sam" double-pass (the vendor comment — the
     * second invalidate/minimumSize pass fixes the stretches) +
     * layout->heightForWidth/setGeometry/geometry. */
    if ( nwidth == m_x64 )   /* cachewidth */
        return;
    m_x64 = nwidth;
    m_painter60 = p;   /* painter */

    if ( m_x88 )   /* stretch */
        nwidth = nwidth * m_x88 / 100;

    m_w16 = nwidth + 2*m_x84;   /* width */
    m_grid24->invalidate();   /* layout */
    int shw = m_grid24->sizeHint().width() + 2*m_x84;
    int mw = m_grid24->minimumSize().width() + 2*m_x84;
    if ( m_x88 )
        m_w16 = QMAX( mw, nwidth );
    else
        m_w16 = QMAX( mw, QMIN( nwidth, shw ) );

    if ( m_x68 )   /* fixwidth */
        m_w16 = m_x68;

    // play it again, Sam, to fix the stretches
    m_grid24->invalidate();
    mw = m_grid24->minimumSize().width() + 2*m_x84;
    m_w16 = QMAX( m_w16, mw );

    int h = m_grid24->heightForWidth( m_w16-2*m_x84 );
    m_grid24->setGeometry( QRect(0, 0, m_w16-2*m_x84, h) );
    m_h20 = m_grid24->geometry().height()+2*m_x84;   /* height */
}

/* ---- the image cache (qrichtext.cpp:144-151): the vendor's file
 * static is the .bss word 0x647ef0 (no symbol), read by ~CTextImage
 * and the inlined image ctors. QPixmapInt is the vendor's name (the
 * QMapPrivate<QString, QPixmapInt> instantiations). */
struct QPixmapInt
{
    QPixmapInt() : ref( 0 ) {}
    QPixmap pm;
    int     ref;
};

static QMap<QString, QPixmapInt> *pixmap_map = 0;

/* D1 @0x5089ac (3064 B) — Qt's ~QTextImage (qrichtext.cpp:238). */
CTextImage::~CTextImage()
{
    if ( pixmap_map && pixmap_map->contains( m_src52 ) ) {
        QPixmapInt& pmi = pixmap_map->operator[](m_src52);
        pmi.ref--;
        if ( !pmi.ref ) {
            pixmap_map->remove( m_src52 );
            if ( pixmap_map->isEmpty() ) {
                delete pixmap_map;
                pixmap_map = 0;
            }
        }
    }
}

/* ---- round 8cz: CTextImage — the draw/realize stubs (the field map +
 * the ctor/D1 proofs are in the header's 8cz block). ---- */

void CTextImage::draw(QPainter* p, int x, int y, int ox, int oy,
                      int, int, int, int,
                      QRegion& backgroundRegion, const QColorGroup& cg,
                      const CTextOptions&)
{
    /* vendor @0x4f1ac0 (1216 B) — round 8dG, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:263-297 (QTextImage::draw —
     * transcribed verbatim; the source's four UNNAMED trailing ints
     * (cx..ch UNUSED) + the commented-out `to` param kept). The
     * member map: **pm → m_pixmap28** (the +28 embedded QPixmap —
     * 16 B), **width/height → m_w16/m_h20** (the base members — the
     * source's width = m_w16 ✓ the 8cy map), **reg → (QRegion*)
     * m_entry24** (the +24 member — **NOW IDENTIFIED: the vendor's
     * `QRegion* reg`** (qrichtext_p.h:402) — **ALWAYS 0 in the
     * source** (the ctor's `reg = 0` — the only write; the `if (reg)`
     * leg is DEAD in the source but transcribed literally — the
     * machine reads the same word)). THE STRUCTURE:
     *   if ( pm.isNull() ) { p->fillRect(x-ox, y-oy, width, height,
     *                  cg.dark()); return; }   **the null-pixmap
     *                  placeholder (cg.dark())**
     *   if ( devType == Printer ) {              **the == 3 direction
     *       saveWorldMatrix();                    (image family: the
     *       metrics(logicalDpiY());               printer-only path —
     *       translate(x-ox, y-oy);                the 8dp realize's
     *       scale(scale_factor(logicalDpiY()),    == 3 ✓)**
     *               scale_factor(logicalDpiY())); **THE Y×2 QUIRK —
     *       drawPixmap(0, 0, pm);                 the source scales
     *       restoreWorldMatrix();                 BOTH axes by the
     *       return;                              logicalDpiY (NOT X
     *   }                                        for the width — the
     *                                            vendor's own bug,
     *   QRect r(x-ox, y-oy, pm.width(), pm.height());  transcribed
     *   backgroundRegion.subtract(r);            literally)
     *   if ( reg ) { the region copy + translate + unite }
     *   p->drawPixmap(x-ox, y-oy, pm);
     * scale_factor = v/96 (qrichtext.cpp:119-122 — the 8dp helper).
     * The 8cz "reads NO field >= +40" note SUPERSEDED: draw reads
     * m_entry24 (+24, the reg word) + m_pixmap28 (+28) + m_w16/m_h20.
     * The devType: the 8dp byte-cast idiom (== 3). */
    if ( m_pixmap28.isNull() ) {
        p->fillRect( x-ox , y-oy, m_w16, m_h20,  cg.dark() );
        return;
    }

    QPaintDevice* devI = p->device();
    if (devI->devType() == QInternal::Printer) {
#ifndef QT_NO_TRANSFORMATIONS
        p->saveWorldMatrix();
        QPaintDeviceMetrics metrics(p->device());
        p->translate( x-ox, y-oy );
        p->scale( scale_factor(metrics.logicalDpiY()),
                  scale_factor(metrics.logicalDpiY()) );
        p->drawPixmap( 0, 0, m_pixmap28 );
        p->restoreWorldMatrix();
#else
        p->drawPixmap( x-ox, y-oy, m_pixmap28 );
#endif
        return;
    }

    QRect r( x-ox, y-oy, m_pixmap28.width(), m_pixmap28.height() );
    backgroundRegion = backgroundRegion.subtract( r );

    QRegion* reg = (QRegion*)m_entry24;
    if ( reg ){
        QRegion tmp( *reg );
        tmp.translate( x-ox, y-oy );
        backgroundRegion = backgroundRegion.unite( tmp );
    }
    p->drawPixmap( x-ox , y-oy, m_pixmap28 );
}

void CTextImage::realize(QPainter* p)
{
    /* Qt 2.3's QTextImage::realize (qrichtext.cpp), 2026-12-18 */
    m_w16 = m_w48;
    if ( !p || p->device()->devType() != QInternal::Printer )
        return;
    QPaintDeviceMetrics metrics(p->device());
    m_w16 = int( m_w16 * scale_factor( metrics.logicalDpiX() ) );
    m_h20 = int( m_h20 * scale_factor( metrics.logicalDpiY() ) );
}

/* ---- round 8da: CTextHorizontalLine — the draw/realize stubs (the
 * h = 8 thickness default + the field proofs are in the header's 8da
 * block). CTextLineBreak is fully inline (the empty draw + the
 * breakLine/clearBehind overrides + the ctor stub below). ---- */

CTextLineBreak::CTextLineBreak(const QMap<QString, QString>& attr)
    : m_clear24(0)
{
    /* vendor @0x4f6dbc (1116 B) — round 8dG, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:335-347 (QTextLineBreak's ctor —
     * transcribed verbatim; clr → m_clear24 — the 8da mapping
     * CONFIRMED: 'left' → 1, 'right' → 2, 'both'/'all' → 3, no match
     * → 0 = ClearNone ≡ the machine's @0x4f7070/0x4f7110/0x4f7148/
     * 0x4f7174 stores). The Clear enum: CTextCustomItem::Clear
     * (ClearNone=0/ClearLeft/ClearRight/ClearBoth — the skeleton's
     * 8cx enum). attr["clear"].lower() — the const operator[] + the
     * QString::lower. The base inits (the machine's inlined
     * CTextCustomItem ctor — the 8da-proven stores): +4 = 1 (the
     * QShared count), +16 = -1 (width), +8/+12/+20 = 0 (xpos/ypos/
     * height). */

    m_clear24 = 0;   /* clr = ClearNone */
    if ( attr.contains("clear") ) {
        QString s = attr["clear"].lower();
        if ( s  == "left" )
            m_clear24 = 1;   /* ClearLeft */
        else if ( s == "right" )
            m_clear24 = 2;   /* ClearRight */
        else if ( s == "both" || s == "all")
            m_clear24 = 3;   /* ClearBoth */
    }
}

void CTextHorizontalLine::draw(QPainter* p, int x, int y,
                               int ox, int oy, int, int, int, int,
                               QRegion&, const QColorGroup& cg,
                               const CTextOptions& to)
{
    /* vendor @0x4f125c (632 B) — round 8dG, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:318-334 (QTextHorizontalLine::
     * draw — transcribed verbatim; the source's own commented-out
     * first param line + the four unnamed ints kept). The member
     * map: width → m_w16, height → m_h20 (the +20 thickness — the
     * 8cy default 8... hmm — the source's CTOR: height = 8 (the
     * 8da "default 8" ✓ — the skeleton's hline ctor). THE STRUCTURE:
     *   QRect r(x-ox, y-oy, width, height);
     *   to.erase(p, r);                          **the 8dC erase**
     *   if (devType == Printer) {                 **the == 3 direction
     *       QPen oldPen = p->pen();               (the hline family:
     *       p->setPen(QPen(cg.text(), height/8));  realize DURING
     *       p->drawLine(r.left()-1, y-oy+height/2,   printer only —
     *                    r.right()+1, y-oy+height/2);  the 8dq realize
     *       p->setPen(oldPen);                    scales ONLY for the
     *   } else {                                 printer — the source
     *       qDrawShadeLine(p, r.left()-1, y-oy+height/2,   confirms the
     *                    r.right()+1, y-oy+height/2, cg,  8dq == 3
     *                    TRUE, height/8);         direction)**
     *   }
     * qDrawShadeLine(QPainter*, int, int, int, int, const QColorGroup&,
     * bool sunken = TRUE, int lineWidth = 1, int midLineWidth = 0) —
     * qdrawutil.h:53-55 ✓ (the include: 8dF). */
    QRect r( x-ox, y-oy, m_w16, m_h20);
    to.erase( p, r );
    QPaintDevice* devH = p->device();
    if (devH->devType() == QInternal::Printer) {
        QPen oldPen = p->pen();
        p->setPen( QPen( cg.text(), m_h20/8 ) );
        p->drawLine( r.left()-1, y-oy+m_h20/2, r.right()+1, y-oy+m_h20/2 );
        p->setPen( oldPen );
    } else {
        qDrawShadeLine( p, r.left()-1, y-oy+m_h20/2, r.right()+1, y-oy+m_h20/2, cg, true, m_h20/8 );
    }
}

void CTextHorizontalLine::realize(QPainter* p)
{
    /* Qt 2.3's QTextHorizontalLine::realize (qrichtext.cpp), 2026-12-18 */
    if ( !p || p->device()->devType() != QInternal::Printer )
        return;
    QPaintDeviceMetrics metrics(p->device());
    m_h20 = int( m_h20 * scale_factor( metrics.logicalDpiY() ) );
}

bool CRichTextFormatter::gotoNextLine(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::gotoNextLine (qrichtext.cpp), 2026-12-18 */
    m_x16 = m_x12;
    if ( atEnd() ) {
        m_x16++;
        m_yQuery84 += m_x48 + 1; // first pixel below us
        int m = m_rt0->bottomMargin();
        CTextParagraph* nid = m_rt0->nextInDocument();
        if ( nid )
            m -= nid->topMargin();
        if ( m > 0 ) {
            m_flow4->adjustFlow( m_yQuery84, m_x44, m ) ;
            m_yQuery84 += m;
        }
        m_x40 = m_flow4->m_width0;
        m_leftMargin60 = m_flow4->adjustLMargin( m_yQuery84, m_leftBase68, int(4*m_scale96) );
        m_leftMargin60 += m_leftIndent76;
        m_rightMargin64 = m_flow4->adjustRMargin( m_yQuery84, m_rightBase72, int(4*m_scale96) );
        m_rt0->m_height100 = y() - m_rt0->m_origin96; //####
        m_rt0->m_flag104 = FALSE;
        return FALSE;
    }
    m_yQuery84 += m_x48 + 1;
    m_x40 = m_flow4->m_width0;
    m_leftMargin60 = m_flow4->adjustLMargin( m_yQuery84, m_leftBase68, int(4*m_scale96) );
    m_leftMargin60 += m_leftIndent76;
    m_rightMargin64 = m_flow4->adjustRMargin( m_yQuery84, m_rightBase72, int(4*m_scale96) );
    m_x16++;
    m_x20 = m_leftMargin60;

    m_x48 = 0;
    updateCharFormat( p );
    return TRUE;
}

void CRichTextFormatter::updateCharFormat(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::updateCharFormat (qrichtext.cpp), 2026-12-18 */
    if ( pastEnd() )
        return;
    CTextCharFormat* fmt = format();
    QFontMetrics fm( fmt->font() );
    if ( p ) {
        p->setFont( fmt->font() );
        fm = p->fontMetrics();
    }
    m_ascent24 = fm.ascent();
    m_descent28 = fm.descent();
    CTextCustomItem* custom = fmt->customItem();
    if ( custom ) {
        if ( custom->m_w16 < 0 ) {
            custom->realize( p );
        }
        if ( m_x40 >= 0 && custom->expandsHorizontally() ) {
            custom->resize( p, m_x40 - m_leftMargin60 - m_rightMargin64 - fm.width(' ' ) );
        }
        if ( custom->placeInline() )
            m_ascent24 = custom->m_h20;
    }
    m_format88 = fmt;
}

/* ---- round 8de: the formatter's small trio — gotoLineStart /
 * lineGeometry / position (the CQtTriple return). ---- */

void CRichTextFormatter::gotoLineStart(QPainter* p)
{
    /* vendor @0x4f22bc (52 B, _ZN18CRichTextFormatter13gotoLineStart
     * EP8QPainter) — round 8de, IMPLEMENTED. The sequence:
     *   v1 = [f+60] + [f+56]  (@0x4f22c8-0x4f22d4: m_leftMargin60 +
     *     m_x56); [f+20] = v1 (@0x4f22dc: m_x20 = the line-start X);
     *   [f+16] = [f+8]        (@0x4f22d0/0x4f22e0: m_x16 = m_x8 —
     *     the 8bw "gotoLineStart sets it from +8" note CONFIRMED);
     *   [f+36] = 0 (@0x4f22e4); [f+32] = 0 (the delay @0x4f22ec);
     *   TAIL updateCharFormat(painter) (@0x4f22e8 `jr t9` — a0 =
     *     this, a1 = the painter from entry).
     * The callers: rightOneItem @0x500b68 / left @0x500e54/0x5010b8 /
     * update @0x501654 / goTo @0x502180 / drawLine @0x50c978. */
    /* Qt 2.3's QRichTextFormatter::gotoLineStart (2026-12-18) */
    m_x16 = m_x8;
    m_x32 = m_x36 = 0;
    m_x20 = m_leftMargin60 + m_x56;
    updateCharFormat( p );
}

QRect CRichTextFormatter::lineGeometry() const
{
    /* vendor @0x4efe00 (72 B, const) — round 8de, IMPLEMENTED. The
     * QRect sret (a0) = this (a1): x1 = 0 (@0x4f003c `sw zero,0(a3)`);
     * y1 = m_yQuery84 (@0x4efe20/0x4f0044 [f+84]); x2 = max
     * (m_x40, m_x44) − 1 (@0x4efe00-0x4f0018: the slt/
     * max swap + the −1 @0x4efe24); y2 = m_yQuery84 + m_x48 − 1
     * (@0x4efe1c-0x4f002c: [f+84]+[f+48]−1). The C++ setCoords
     * writes the same four members (the vendor's Qt QRect = {x1,y1,
     * x2,y2} — qrect.h:128-133).
     * The callers: CTextEdit::drawContentsOffset @0x4eca38 /
     * CRichTextIterator::lineGeometry @0x5017e4/0x501840 / goTo
     * @0x50211c / CRichTextIterator::goTo(QPoint) @0x502384 /
     * CRichText::draw @0x50e3a8. */
    /* Qt's form (2026-12-18): QRect(0, y, max(width, widthUsed),
     * height) — the inline QRect(x,y,w,h) ctor */
    int realWidth = QMAX(m_x40, m_x44);
    return QRect(0, m_yQuery84, realWidth, m_x48);
}

CQtTriple CRichTextFormatter::position() const
{
    /* Qt 2.3's QRichTextFormatter::position (qrichtext.cpp), 2026-12-18 */
    return CQtTriple( m_rt0->m_id108, m_x16, m_x32 );
}

/* ---- round 8df: the formatter's mover family — atEndOfLine /
 * update / updateLayout / rightOneItem / lazyRightOneItem (the decls
 * + the caller maps are in the header's 8df blocks) + the callee
 * stubs (gotoParagraph/makeLineLayout/gotoNextItem/right). ---- */

bool CRichTextFormatter::atEndOfLine() const
{
    /* vendor @0x501f48 (260 B, const) — round 8df, IMPLEMENTED. The
     * sequence:
     *   if (m_x12 < m_x16) return true;      (@0x501f70-0x4f0078: the
     *     slt + the bnez with the li s0,1 delay)
     *   if (m_x16 != m_x12) return false;    (@0x501f7c beq + the
     *     move s0,zero delay @0x501f80)
     *   ELSE (m_x16 == m_x12) the ELEMENT check (@0x501fac):
     *     the vendor copies rich.m_array0[m_x16].m_text12 — the
     *     QString copy ctor (@0x51fc0: a1 = array + x16*16 + 12) —
     *     then releases it (the inlined ~QString @0x51fd0-0x50230:
     *     len = [d+12], ref-- [d+0], the shared_null invalidate +
     *     deleteSelf when ref hits 0) — a NET NO-OP on the data
     *     (ref++/ref%; the deleteSelf leg unreachable — shared_null's
     *     self-ref keeps ref > 0; the qstring.h:651-658 idiom family).
     *     The observable effect: return !(m_x32 <S (int)len - 1)
     *     (@0x501fd8-0x4f0028: the SIGNED slt — len = 0 → (int)len-1
     *     = -1 → the comparison false → TRUE returned). The skeleton
     *     reads len directly (the documented no-op equivalence). */
    /* Qt's form (2026-12-18): charAt returns a QString copy, which
     * is the vendor's copy-and-release. m_x16 = current, m_x12 = last,
     * m_x32 = currentoffset. */
    return m_x16 > m_x12 || (m_x16 == m_x12 &&
        m_x32 >= int(m_rt0->m_rich60.charAt(m_x16).length()) - 1);
}

void CRichTextFormatter::update(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::update (qrichtext.cpp), 2026-12-18 */
    int i = m_x16;
    int io = m_x32;
    gotoParagraph( p, m_rt0 );
    makeLineLayout( p );
    gotoLineStart( p );
    while ( m_x16 < i  && rightOneItem( p ) ) { }
    while ( m_x32 < io )
        right( p );
}

bool CRichTextFormatter::updateLayout(QPainter* p, int ymax)
{
    /* Qt 2.3's QRichTextFormatter::updateLayout (qrichtext.cpp), 2026-12-18 */
    CTextParagraph* b = m_rt0;
    gotoParagraph( p, b );
    while ( b && ( ymax < 0 || m_yQuery84 <= ymax ) ) {

        if ( !b->m_flag104 )
            m_yQuery84 = b->m_origin96 + b->m_height100;
        else do {
                makeLineLayout( p );
        } while ( gotoNextLine( p ) );

        b = b->nextInDocument();
        if ( b ) {
            if ( b->m_flag104 ) {
                initParagraph( p, b );
            } else {
                gotoParagraph( p, b );
            }
        }
    }
    return b == 0;
}

bool CRichTextFormatter::rightOneItem(QPainter* p)
{
    /* vendor @0x500ad4 (336 B) — round 8df, IMPLEMENTED. The
     * sequence:
     *   if (atEnd()) {                    (@0x500af8-0x4f00b14)
     *     next = m_rt0->nextInDocument() (@0x500bc0-0x4f00bc4: a0 =
     *       [s0+0]);
     *     if (next == 0) return false;   (@0x500bd4 beqz + the
     *       move v0,zero delay @0x500bd8);
     *     if (next->m_flag104)           (@0x500bdc lbu 104)
     *       updateLayout(p, -1);         (@0x500be0-0x500c20: the
     *         `li a2,-1` delay @0x500bf0 + the cold jump @0x500c1c);
     *     gotoParagraph(p, next);        (@0x500bf4-0x4f00c08);
     *     makeLineLayout(p); gotoLineStart(p);   (@0x500c08 b
     *       @0x500b48 → the shared tail);
     *     return true;                   (@0x500b7c li v0,1);
     *   }
     *   if (m_x16 < m_x12) {             (@0x500b1c-0x4f00b34: the
     *     gotoNextLine(p); return true;  slt + the bnez @0x500b98
     *     (the shared epilogue).        }
     *   gotoNextItem(p);                 (@0x500b3c-0x4f00b40);
     *   makeLineLayout(p); gotoLineStart(p);
     *   return true. */
    /* Qt 2.3's QRichTextFormatter::rightOneItem (2026-12-18) */
    /* The old decode had the two branches swapped (gotoNextLine when
     * current < last, gotoNextItem + a new line layout otherwise). */
    if ( atEnd() ) {
        CTextParagraph* next = m_rt0->nextInDocument();
        if ( next ) {
            if ( next->m_flag104 )
                updateLayout( p );
            gotoParagraph( p, next );
            makeLineLayout( p );
            gotoLineStart( p );
        } else
            return FALSE;
    }
    else if ( m_x16 >= m_x12 ) {
        (void) gotoNextLine( p );
        makeLineLayout( p );
        gotoLineStart( p );
    }
    else
        gotoNextItem( p );
    return TRUE;
}

bool CRichTextFormatter::lazyRightOneItem()
{
    /* vendor @0x4fb13c (220 B) — round 8df, IMPLEMENTED. ROUND 8dI:
     * the signature FIXED — the param REMOVED (the source: qrichtext_p
     * .h:461 `bool lazyRightOneItem();` + the machine _ZN18CRichText
     * Formatter16lazyRightOneItem**Ev** — the 8df (QPainter*) form was
     * a mangled-name MISMATCH; the body never used p). The
     * sequence:
     *   if (atEnd()) {                   (@0x4fb158-0x4f00180)
     *     next = m_rt0->nextInDocument(); (@0x4fb188-0x4f00190)
     *     if (next == 0) return false;   (@0x4fb1ac beqz + the
     *       move v1,zero delay @0x4fb1b0);
     *     gotoParagraph(NULL, next);     (@0x4fb1a0-0x4f001b4: a1 =
     *       ZERO @0x4fb1a8 @EM@ the LAZY variant passes a NULL
     *       painter @EM@ the p arg is UNUSED);
     *     return true;                   (@0x4fb1c0 li v1,1);
     *   }
     *   if (pastEnd()) return true;      (@0x4fb1d8-0x4f001e8: the
     *     jalr pastEnd + the bnez with the li v1,1 delay);
     *   m_x32 = 0;                       (@0x4fb1f0);
     *   m_x16 = m_x16 + 1;               (@0x4fb1ec-0x4f00f8);
     *   m_x36 = 0;                       (@0x4fb1fc);
     *   return true. */
    /* Qt 2.3's QRichTextFormatter::lazyRightOneItem (2026-12-18) */
    if ( atEnd() ) {
        CTextParagraph* next = m_rt0->nextInDocument();
        if ( next )
            gotoParagraph( 0, next );
        else
            return FALSE;
    }
    else if ( !pastEnd() ) {
        m_x16++;
        m_x32 = m_x36 = 0;
    }
    return TRUE;
}

void CRichTextFormatter::makeLineLayout(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::makeLineLayout transcribed
     * (qrichtext.cpp:2529), 2026-12-18; replaces the goto-structured
     * hand decode. Field map: paragraph m_rt0, flow m_flow4, first m_x8,
     * last m_x12, current m_x16, currentx m_x20, currentasc/desc
     * m_ascent24/m_descent28, width m_x40, widthUsed m_x44, height
     * m_x48, base m_x52, fill m_x56, lmargin/rmargin m_leftMargin60/
     * m_rightMargin64, y_ m_yQuery84, alignment m_align92. Item::c is
     * the QString at element+12. */
    m_x8 = m_x16;

    if ( pastEnd() )
        return;

    m_x12 = m_x8;
    int rh = 0;
    int rasc = 0;
    int rdesc = 0;

    // do word wrap
    int lastSpace = m_x16;
    int lastHeight = rh;
    int lastWidth = m_x20;
    int lastAsc = rasc;
    int lastDesc = rdesc;
    bool noSpaceFound = TRUE;

    CTextCharFormat* fmt = format();
    int fmt_current = m_x16;
    QFontMetrics fm( fmt->font() );
    if ( p ) {
        p->setFont( fmt->font() );
        fm = p->fontMetrics();
    }
    int leading = fm.leading();

    m_x44 = 0;

    QList<CTextCustomItem> floatingItems;

    bool isTableRow = FALSE;
    CTextCustomItem::Clear clear = CTextCustomItem::ClearNone;
    while ( !pastEnd() ) {

        if ( !m_rt0->m_rich60.haveSameFormat( fmt_current, m_x16 ) ) {
            fmt = format();
            fmt_current = m_x16;
            if ( p )
                p->setFont( fmt->font() );
            else
                fm = QFontMetrics( fmt->font() );
            if ( fm.leading() > leading )
                leading = fm.leading();
        }

        QChar lastc;
        CTextRichStringElement* item =
            (CTextRichStringElement*)((char*)m_rt0->m_rich60.m_array0 + m_x16 * 16);
        const QString& itemc = *(const QString*)&item->m_text12;
        CTextCustomItem* custom = item->m_format8->customItem();

        if ( custom ) {
            if (!custom->placeInline() )
                floatingItems.append( custom );
            else if ( m_x16 == m_x8 && custom->isTable() ) {
                isTableRow = TRUE;
                ( (CTextTable*)custom)->verticalBreak( m_yQuery84, m_flow4 );
                m_ascent24 = custom->m_h20;
            }
        } else if ( !itemc.isEmpty() ) {
            lastc = itemc[ (int) itemc.length()-1];
        }

        bool custombreak = custom && custom->ownLine() && custom->placeInline();

        if ( custombreak && m_x16 > m_x8 ) {
            // break _before_ a custom expander
            noSpaceFound = TRUE;
            lastc = '\n'; // fake newline
        } else {
            if ( m_ascent24 + m_descent28 > rh )
                rh = m_ascent24 + m_descent28;
            if ( m_ascent24 > rasc )
                rasc = m_ascent24;
            if ( m_descent28 > rdesc )
                rdesc = m_descent28;

            gotoNextItem( p );
            if ( custombreak || (custom && custom->breakLine() ) ) {
                // also break _behind_ a custom expander
                ++m_x16;
                lastc = '\n';
                clear = (CTextCustomItem::Clear)custom->clearBehind();
            }
        }
        if ( m_x20 > m_x40 - m_rightMargin64 && !noSpaceFound && lastc != '\n' ) {
            break;
        }

        if ( noSpaceFound || isBreakable(&lastc) || lastc == '\n' || m_x16 == m_rt0->m_rich60.length() ){
            lastSpace = m_x16 - 1;
            lastHeight = rh;
            lastAsc = rasc;
            lastDesc = rdesc;
            lastWidth = m_x20;
            if ( isBreakable(&lastc) )
                noSpaceFound = FALSE;
        }
        if ( lastc == '\n' )
            break;
    }

    m_x12 = lastSpace;
    rh = lastHeight;
    rasc = lastAsc + leading/2;
    rdesc = lastDesc + leading/2;

    m_x48 = QMAX(rh, rasc+rdesc+1);
    m_x52 = rasc;

    m_x56 = 0;
    switch ( m_align92 ) {
    case Qt::AlignLeft:
        m_x56 = 0;
        break;
    case Qt::AlignCenter:
        m_x56 = (m_x40 - m_rightMargin64 - lastWidth) / 2;
        break;
    case Qt::AlignRight:
        m_x56 = m_x40 - m_rightMargin64 - lastWidth;
        break;
    }

    m_x16 = lastSpace;
    int min = lastWidth ;
    if ( min + m_rightMargin64 > m_x44 )
        m_x44 = min + m_rightMargin64;
    if ( m_x44 > m_x40 )
        m_x56 = 0; // fall back to left alignment if there isn't sufficient space

    if ( clear != CTextCustomItem::ClearNone ) {
        int lm = m_leftMargin60;
        int rm = m_rightMargin64;
        m_x48 = QMAX( m_x48, adjustHorizontalMargins( clear ) );
        m_leftMargin60 = lm;
        m_rightMargin64 = rm;
    }

    m_flow4->adjustFlow( m_yQuery84, m_x44, m_x48, !isTableRow ) ;

    int fl = m_leftMargin60;
    int fr = m_x40 - m_rightMargin64;
    for ( CTextCustomItem* item = floatingItems.first(); item; item = floatingItems.next() ) {
        item->m_y12 = m_yQuery84 + m_x48 + 1;
        if ( item->isTable() )
            ( (CTextTable*)item)->verticalBreak( item->m_y12, m_flow4 );
        m_flow4->adjustFlow( item->m_y12, item->m_w16, item->m_h20,
                             !item->isTable() );
        if ( item->placement() == CTextCustomItem::PlaceRight ) {
            fr -= item->m_w16;
            item->m_x8 = fr;
        } else {
            item->m_x8 = fl;
            fl += item->m_w16;
        }
        m_flow4->registerFloatingItem( item, item->placement() == CTextCustomItem::PlaceRight );
    }
}

void CRichTextFormatter::gotoParagraph(QPainter* p, CTextParagraph* b)
{
    /* Qt 2.3's QRichTextFormatter::gotoParagraph (qrichtext.cpp), 2026-12-18 */
    if ( !m_format88 ) { // ### a bit hacky
        if ( p && p->device()->devType() == QInternal::Printer ) {
            QPaintDeviceMetrics metrics(p->device());
            m_scale96 = scale_factor( metrics.logicalDpiX() );
            m_x104 = scale_factor( metrics.logicalDpiY() );
        }
    }

    if ( !b )
        return;
    while ( b->m_firstChild84 ) {
        b = b->m_firstChild84;
    }

    m_rt0 = b;
    m_flow4 = m_rt0->flow();
    if ( m_rt0->m_rich60.isEmpty() )
        m_rt0->m_rich60.append( " ", m_rt0->m_fmt8 );

    m_x8 = m_yQuery84 = m_x40 = m_x44 = m_x48 = m_x52 = m_x56 = 0;
    m_x12 = m_x8 - 1;


    m_yQuery84 =  b->m_origin96;
    int m =  int(b->topMargin() * m_x104);
    m_flow4->adjustFlow( m_yQuery84, m_x44, m ) ;

    m_yQuery84 += m;

    m_leftBase68 = int(m_rt0->totalMargin( QStyleSheetItem::MarginLeft ) * m_scale96);
    m_rightBase72 = int(m_rt0->totalMargin( QStyleSheetItem::MarginRight ) * m_scale96);
    m_leftIndent76 = int(m_rt0->totalLabelMargin() * m_scale96);

    m_align92 = m_rt0->alignment();

    m_x40 = m_flow4->m_width0;

    int mm = adjustHorizontalMargins( (CTextCustomItem::Clear)m_rt0->m_clear112 );
    if ( mm ) {
        m_flow4->adjustFlow( m_yQuery84, m_x44, mm + m ) ;
        m_yQuery84 += mm + m;
    }

    m_x16 = 0;

    m_x20 = m_leftMargin60;
    m_x32 = 0;
    m_x36 = 0;
    updateCharFormat( p );

}/* ---- round 8di: getParBefore + goTo + the left() stub. ---- */

CTextParagraph* CRichText::getParBefore(int y) const
{
    /* vendor @0x4efa9c (340 B, const, _ZNK9CRichText12getParBeforeEi)
     * — round 8di, IMPLEMENTED (the full decode). The paragraph
     * before y:
     *   ENTRY (@0x4efac0): if (m_flag104 != 0) s0 = this; else
     *     s0 = m_exit152 (the CACHE); if (s0 == 0) s0 = this; then
     *     **the descend happens when (m_flag104 != 0 || m_exit152
     *     == 0)** (@0x4efad8 bnez → the cache hit SKIPS the descend):
     *     while (s0->m_firstChild84 != 0) s0 = s0->m_firstChild84
     *     (@0x4efaec-0x4efaf8 — the deepest first child);
     *   THE PREV WALK (@0x4efb10): while (y < s0->m_origin96):
     *     prev = s0->prevInDocument() (the TWICE-CALL idiom
     *     @0x4efb1c/0x4efb34 — no CSE on the opaque call; one call
     *     suffices); if (prev == 0) → the span check with the
     *     unchanged s0 (@0x4efbe4); s0 = prev;
     *   THE SPAN CHECK (@0x4efb58): if (s0->m_origin96 +
     *     s0->m_height100 < y) → the NEXT WALK; else return s0
     *     **UNCACHED** (@0x4efb70 b @0x4efbc8);
     *   THE NEXT WALK (@0x4efba0): loop: next = s0->nextInDocument()
     *     (the twice-call @0x4efba8/0x4efb78... @0x4efba8 + the
     *     reload); if (next == 0) { m_exit152 = s0 (the CACHE WRITE
     *     @0x4efbc4); return s0; } s0 = next; if the new s0's span
     *     still ends below y → loop; else { m_exit152 = s0
     *     (@0x4efb74); return s0; }
     * The m_exit152 writes happen INSIDE the const method → the
     * skeleton's member is **mutable** (the vendor's source needed
     * it too). The caller: goTo @0x50207c (on m_rt80). */
    /* Qt's QRichText::getParBefore (qrichtext.cpp:1361), 2026-12-18:
     * the cache (+152) is written on every path (ours skipped it when
     * no move was needed); prev/nextInDocument are evaluated twice per
     * step as in Qt. */
    CTextParagraph* b = m_flag104 ? 0 : m_exit152;
    if (!b) {
        b = (CTextParagraph*)this;
        while (b->m_firstChild84)
            b = b->m_firstChild84;
    }
    while (b->m_origin96 > y && b->prevInDocument())
        b = b->prevInDocument();
    while (b->m_origin96 + b->m_height100 < y && b->nextInDocument())
        b = b->nextInDocument();
    m_exit152 = b;
    return b;
}

bool CRichTextFormatter::goTo(QPainter* p, int xpos, int ypos)
{
    /* Qt 2.3's QRichTextFormatter::goTo (qrichtext.cpp), 2026-12-18 */

    CTextParagraph* b = m_rt80->getParBefore( ypos );
    while ( b ) {
        gotoParagraph( p, b );
        b = m_rt0;
        b = b->nextInDocument();
        //??? update dirty stuff here?
        if ( !b || y() + m_rt0->m_height100  > ypos ) {
            do {
                makeLineLayout( p );
                QRect geom( lineGeometry() );
                if ( ypos <= geom.bottom()  ) {
                    gotoLineStart( p );
                    bool within = geom.contains(QPoint(xpos,ypos));
                    if ( ypos >= geom.top() ) {
                        while ( !atEndOfLine() && geom.left() + x() < xpos )
                            right( p );
                        if ( geom.left() + x() > xpos )
                            left( p ); //####necesssary? TODO
                        else
                            within = FALSE;
                    }
                    return within;
                }
            }
            while ( gotoNextLine( p ) );
        }
    }
    left( p );
    return FALSE;
}



/* ---- round 8dj: right() + gotoNextItem() — the mover family's last
 * two stubs. The element m_ref4 MECHANISM RESOLVED (8dj): the +4
 * field = the top-2-BIT FLAGS + the BOTTOM-30-BIT PIXEL-WIDTH CACHE
 * (gotoNextItem computes metrics.width(text, −1) when (flags<<2) < 0
 * and merges (flags & 0xc0000000) | (width & 0x3fffffff) back into
 * elem->m_ref4 @0x4ff7f4-0x4f0018; the 8ch insert `|= 0x3fffffff` +
 * the 8cd setLength `(garbage|0x3fffffff)&0xbfffffff` now make sense
 * as the width-cache invalidation family). ---- */

void CRichTextFormatter::right(QPainter* p)
{
    /* vendor @0x501238 (952 B) — round 8dj, IMPLEMENTED (the full
     * decode). The right advance:
     *   if (!pastEnd()): rightOneItem(p); return (@0x501268-0x4f0094);
     *   if (pastEndOfLine()): rightOneItem(p); return
     *     (@0x5012bc-0x4f00d0 — the pastEnd && !pastEndOfLine pair);
     *   ELSE (the pastEnd && !pastEndOfLine — the LAST-ELEMENT case):
     *     text = elem[m_x16].m_text12 (the QString copy @0x5012ec-
     *       0x4f00f8 — the SAME element access as atEndOfLine);
     *     if (m_x32 < (int)text.len − 1) (@0x501300-0x4f0014: [d+12]
     *       = len; the SIGNED slt — more chars left in the element):
     *       format = elem[m_x16].m_format8;   (@0x4f0078 [elem+8])
     *       QFont font(format->m_font8) local copy (@0x4f0080-8c:
     *         s3 = format+8);
     *       QFontMetrics metrics(font) (@0x4f009c-0x4f00a8);
     *       ~QFont(font);                     (@0x4f00b4-0x4f00c0)
     *       if (p != 0):                      (@0x5013c8 beqz)
     *         font2 copy → p->setFont(font2) → ~font2
     *           (@0x4f00d0-0x4f0010);
     *         metrics = p->fontMetrics() (@0x4f0020-0x4f005c — the
     *           painter's metrics OVERWRITE (the sret + operator= +
     *           the ~QFontMetrics));
     *       m_x32 = m_x32 + 1;                (@0x501464-0x4f0070)
     *       **m_x36 = metrics.width(text, m_x32)** (@0x501474-0x4f0088
     *         — the width(const QString&, int len = -1) overload
     *         qfontmetrics.h:71 — **the width of the first m_x32
     *         chars = the CONSUMED-PREFIX width** (m_x32 = the chars
     *         consumed in this element this line);
     *       ~metrics + ~text (automatic).
     *     ELSE (x32 >= len−1 — the element exhausted): ~text +
     *       rightOneItem(p) (@0x50131c-0x4f0060 → @0x4f0084).
     * The caller: update @0x5016b0 (the second loop — the 8df HAZARD
     * RESOLVED: right() now advances m_x32 on the last-element case).
     */
    /* Qt's QRichTextFormatter::right (2026-12-18). Ours had the
     * pastEnd test inverted (it jumped to the next item while still
     * inside one) and never set the painter's font. */
    if (!pastEnd() && !pastEndOfLine()) {
        QString c = m_rt0->m_rich60.charAt(m_x16);
        if (m_x32 < int(c.length()) - 1) {
            CTextCharFormat* fmt = format();
            QFontMetrics fm(fmt->font());
            if (p) {
                p->setFont(fmt->font());
                fm = p->fontMetrics();
            }
            m_x32++;
            m_x36 = fm.width(c, m_x32);
            return;
        }
    }
    (void) rightOneItem(p);
}

void CRichTextFormatter::gotoNextItem(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::gotoNextItem (qrichtext.cpp), 2026-12-18 */
    if ( pastEnd() )
        return;
    // tabulators belong here
    CTextRichStringItem* item =
        (CTextRichStringItem*)((char*)m_rt0->m_rich60.m_array0 + m_x16 * 16);
    CTextCustomItem* custom = item->format->customItem();
    if ( format() != m_format88 ) // the document may have changed
        updateCharFormat( p );
    if ( custom ) {
        if ( custom->placeInline() )
            m_x20 += custom->m_w16;
    }
    else {
        QString c = item->c;
        QFontMetrics fm( m_format88->font() );
        if ( p )
            fm = p->fontMetrics();
        if ( item->width < 0 )
            item->width = fm.width( c );
        m_x20 += item->width;
    }
    m_x16++;
    m_x32 = m_x36 = 0;

    if ( m_x16 < m_rt0->m_rich60.length() && !m_rt0->m_rich60.haveSameFormat( m_x16-1, m_x16 ) )
        updateCharFormat( p );
}

void CRichTextFormatter::left(QPainter* p)
{
    /* vendor @0x500c24 (1556 B) — round 8dk, IMPLEMENTED (the full
     * decode). The left advance (backspace) — FOUR paths:
     *
     *  PATH 1 (m_x32 > 0 @0x500c54 — chars left in the element):
     *    the EXACT MIRROR of right()'s font path (@0x501238):
     *    text = elem[m_x16].m_text12 (the QString copy @0x500c78-
     *      0x4f0088); format = elem[m_x16].m_format8 (@0x500c8c-
     *      0x4f00a0); QFont font(format->m_font8) local + the
     *      QFontMetrics(font) (@0x500cb0-0x4f00d4); ~QFont; if
     *      (p != 0): font2 copy ->setFont → ~font2 → metrics
     *      = p->fontMetrics() (@0x500cf4-0x4f00e4 — the painter's
     *      metrics OVERWRITE);
     *    **m_x32 = m_x32 - 1** (@0x500d90-0x4f009c);
     *    **m_x36 = metrics.width(text, m_x32)** (@0x500da0-0x4f00b4
     *      — the CONSUMED-PREFIX width, right()'s mirror);
     *    ~metrics + ~text (automatic); return.
     *
     *  PATH 3 (m_x32 <= 0 && m_x16 == 0 @0x500e34/0x500e3c — the
     *    first element: go back a PARAGRAPH):
     *    if (m_rt0->prevInDocument() == 0) return (@0x501054-
     *      0x4f0068 — the first call = the null check);
     *    gotoParagraph(p, m_rt0->prevInDocument()) (@0x501070-
     *      0x4f0094 — the SECOND call = the twice-call idiom);
     *    makeLineLayout(p) (@0x5010a0); gotoLineStart(p) (@0x5010b8);
     *    **while (!atEnd()) rightOneItem(p)** (@0x5010ec-0x4f00108
     *      — the drain loop); return.
     *
     *  PATH 4 (m_x32 <= 0 && m_x16 == m_x8 @0x500e44/0x500e4c — at
     *    the line start: REFRESH):
     *    gotoParagraph(p, m_rt0) (@0x501110-0x4f0018 — re-position
     *      the CURRENT paragraph); makeLineLayout(p) (@0x501128);
     *    → fall into the shared section (@0x500e54).
     *
     *  PATH 2 + the shared section (0 < m_x16 != m_x8 @0x500e54):
     *    gotoLineStart(p) (@0x500e54 — x16 = x8, the line start);
     *    **while (m_x16 < x16orig - 1) rightOneItem(p)** (@0x500e64-
     *      0x4f0098 — the re-advance to the PREVIOUS element; x16orig
     *      = the entry m_x16 @0x500e34, kept in s0 throughout);
     *    text = elem[m_x16].m_text12 (the copy @0x500ea0-0x4f00c0
     *      — the re-advanced element);
     *    if (text.len >= 2) (@0x500ecc-0x4f00d8 — the sltiu len,2
     *      UNSIGNED): format = elem[m_x16].m_format8;
     *      **m_x32 = (int)len - 1** (@0x500ef8/0x4f0004 — the END of
     *      the element); the font/metrics + the painter overwrite
     *      (@0x500f08-0x4f00e4); **m_x36 = metrics.width(text,
     *      m_x32)** (@0x500fe8-0x501000);
     *    ~text (automatic); return.
     *
     * The EH cleanup region @0x501144-0x501238 (the QFont/QFontMetrics
     * destructor legs + the QString releases + the operator delete) —
     * unreachable, NOT reproduced. The callers: goTo @0x502164/
     * @0x502260. */
    /* Qt's QRichTextFormatter::left (2026-12-18; ours never set the
     * painter's font) */
    if (m_x32 > 0) {
        QString c = m_rt0->m_rich60.charAt(m_x16);
        CTextCharFormat* fmt = format();
        QFontMetrics fm(fmt->font());
        if (p) {
            p->setFont(fmt->font());
            fm = p->fontMetrics();
        }
        m_x32--;
        m_x36 = fm.width(c, m_x32);
    }
    else if (m_x16 == 0) {
        if (m_rt0->prevInDocument()) {
            gotoParagraph(p, m_rt0->prevInDocument());
            makeLineLayout(p);
            gotoLineStart(p);
            while (!atEnd())
                (void) rightOneItem(p);
        }
    }
    else {
        int i = m_x16;
        if (m_x16 == m_x8) {
            gotoParagraph(p, m_rt0);
            makeLineLayout(p);
        }
        gotoLineStart(p);
        while (m_x16 < i - 1)
            (void) rightOneItem(p);
        QString c = m_rt0->m_rich60.charAt(m_x16);
        if (c.length() > 1) {
            m_x32 = c.length() - 1;
            CTextCharFormat* fmt = format();
            QFontMetrics fm(fmt->font());
            if (p) {
                p->setFont(fmt->font());
                fm = p->fontMetrics();
            }
            m_x36 = fm.width(c, m_x32);
        }
    }
}


/* ---- round 8dI: CRichTextIterator — IMPLEMENTED (**THE SOURCE
 * FOUND**: vendor-src qt-2.3.10/src/kernel/qrichtext.cpp:1409-1560 —
 * QRichTextIterator renamed CRichTextIterator in the app build; all
 * nine methods transcribed verbatim with the member map). The member
 * map (the 8dD/8dE/8dB identifications): doc → m_doc0, fc → m_fc8,
 * stack → m_stack120, dirty → m_dirty152; Item::fc → fc, Item::it →
 * it. Formatter: paragraph → m_rt0, current → m_x16, currentx →
 * m_x20, currentoffset → m_x32 (the 8dI naming), base → m_x52,
 * richText → CTextRichString m_rich60 (length()/charAt() — 8dA/8dD).
 * Table: cells → m_cells28 (QList<CTextTableCell> — the 8dB map),
 * outerborder → m_x84, height → m_h20. Cell: geometry() → m_rect8
 * (the 8cy accessor), richText → m_rich28 (the 8dz owned CRichText —
 * CRichText : public CTextParagraph (crichtext.h:2060) so
 * gotoParagraph(0, cell->m_rich28) binds). CQtTriple: m_a/m_b/m_c
 * (the 8de map; m_c = [f+32] = currentoffset — the 8dI naming).
 * formatter::format() = paragraph->text.formatAt(current) (8dD);
 * rightOneItem(QPainter* p = 0) / update(QPainter* p = 0) — the 8dI
 * default args; lazyRightOneItem() — the 8dI signature fix.
 * The machine layout (the ctor dump) — EXACTLY reproduced: doc@0 +
 * pad@4 + fc@8 (112 B) + stack@120 (QList<Item> = 32 B — the QGList
 * {vptr, del_item, firstNode, lastNode, curNode, curIndex, numNodes,
 * iterators} — qcollection.h + qglist.h:138-144) + dirty@152 — the
 * checked via crIterStackChk/crIterDirtyChk.
 * The vendor's free operator>(iterator, iterator) — NOT exported by
 * the machine → NOT reproduced. */

CRichTextIterator::CRichTextIterator(CRichText& document)
    : m_doc0(document), m_fc8(document)
{
    /* vendor @0x4fb264 (the ctor dump): the doc reference store
     * (`sw a1,0(s0)` @0x4fb2a4) + the formatter ctor call (a0 =
     * this+8 @0x4fb29c-2a8) + the QGList ctor + the _ZTV...4ItemEE+8
     * vtable store @0x4fb2d0-dc + `li s2,1` / `sb s2,124(s0)` (the
     * **del_item** BYTE store @0x4fb2d4 — the INLINED setAutoDelete
     * (QCollection::setAutoDelete → del_item at QList+4) + the
     * gotoParagraph(0, &document) call (a0 = this+8, a1 = zero, a2 =
     * &doc @0x4fb2e0-f0) + **`sb s2,152(s0)` @0x4fb2fc (the dirty=
     * TRUE BYTE store — AFTER gotoParagraph, at the epilogue)**.
     * The source: : doc(document), fc(document) { stack.setAuto
     * Delete(TRUE); fc.gotoParagraph(0, &document); dirty = TRUE; } */
    m_stack120.setAutoDelete( TRUE );
    m_fc8.gotoParagraph( 0, &document );
    m_dirty152 = TRUE;
}

CQtTriple CRichTextIterator::position() const
{
    /* vendor @0x4efe6c (the machine's position) — qrichtext.cpp:1417-
     * 1420: return (stack.getLast()?stack.getLast()->fc: fc).position
     * () — the TOP-of-stack formatter's position, else the main
     * formatter's. The formatter position() = CQtTriple(paragraph->id,
     * current, currentoffset) (qrichtext.cpp:2725-2728 — the 8dI m_x32
     * confirmation; the skeleton's formatter position() @5565). */
    return (m_stack120.getLast()?m_stack120.getLast()->fc: m_fc8).position();
}

bool CRichTextIterator::right(bool doFormat)
{
    /* vendor @0x5019f4 — qrichtext.cpp:1422-1458: the dirty management
     * (!doFormat → dirty = TRUE; else if dirty → update()) + the f
     * selection (the top-of-stack fc, else fc) + **the INLINE-TABLE
     * DESCENT** (c && c->isTable() && c->placeInline() → the table
     * with cells → new Item(*f, table->cells) + stack.append + the
     * cell formatter init + gotoParagraph → return TRUE) + the
     * rightOneItem/lazyRightOneItem step + **the STACK-POP loop**
     * (!ok && !stack.isEmpty() → ++item->it → the next cell? → init +
     * ok = TRUE : stack.removeLast() → the parent formatter → retry).
     * The 8dI signature fixes feed in here: f->rightOneItem() (the
     * default arg) + f->lazyRightOneItem() (the no-param form). */
    if ( !doFormat )
        m_dirty152 = TRUE;
    else if ( m_dirty152 )
        update();
    CRichTextFormatter* f = m_stack120.getLast()?&m_stack120.getLast()->fc: &m_fc8;

    CTextCustomItem* c = f->format()->customItem();
    if ( c && c->isTable() && c->placeInline() ) {
        CTextTable* table = (CTextTable*) c;
        if ( !table->m_cells28.isEmpty() ) {
            Item* item = new Item( *f, table->m_cells28 );
            m_stack120.append( item );
            CTextTableCell* cell = item->it.current();
            item->fc = CRichTextFormatter( *cell->m_rich28 );
            item->fc.gotoParagraph( 0, cell->m_rich28 );
            return TRUE;
        }
    }
    bool ok = doFormat?f->rightOneItem():f->lazyRightOneItem();
    while ( !ok && !m_stack120.isEmpty() ) {
        Item* item = m_stack120.getLast();
        ++item->it;
        if ( item->it.current() ) {
            CTextTableCell* cell = item->it.current();
            item->fc = CRichTextFormatter( *cell->m_rich28 );
            item->fc.gotoParagraph( 0, cell->m_rich28 );
            ok = TRUE;
            break;
        }
        m_stack120.removeLast();
        f = m_stack120.getLast()?&m_stack120.getLast()->fc: &m_fc8;
        ok = doFormat?f->rightOneItem():f->lazyRightOneItem();
    }
    return ok;
}

QString CRichTextIterator::text() const
{
    /* vendor @0x4f22f0 — qrichtext.cpp:1460-1466: the top-of-stack
     * formatter's current char (paragraph->text.charAt(current)) or
     * QString() when current >= the length. The member map:
     * paragraph → m_rt0, text → m_rich60 (the CTextRichString —
     * length()/charAt() — 8dA/8dD), current → m_x16. */
    const CRichTextFormatter& f = m_stack120.getLast()?m_stack120.getLast()->fc:m_fc8;
    if ( f.m_x16 < f.m_rt0->m_rich60.length() )
        return f.m_rt0->m_rich60.charAt( f.m_x16 );
    return QString();
}

/* Out of line in the vendor (exported GLOBAL; the vendor emits them
 * right after CRichTextIterator::text): CTextLineBreak D1 @0x4f23a4 /
 * D0 @0x4f2444, CTextHorizontalLine D0 @0x4f23e4 / D1 @0x4f2404. Empty
 * bodies; only the vptr reset to the base. Defined here (after text())
 * this TU also compiles makeLineLayout identically. */
CTextLineBreak::~CTextLineBreak()
{
}

CTextHorizontalLine::~CTextHorizontalLine()
{
}

CTextCharFormat* CRichTextIterator::format() const
{
    /* vendor @0x4ef910 — qrichtext.cpp:1468-1472: the top-of-stack
     * formatter's format() (= paragraph->text.formatAt(current) —
     * the 8dD identification). */
    const CRichTextFormatter& f = m_stack120.getLast()?m_stack120.getLast()->fc:m_fc8;
    return f.format();
}

QRect CRichTextIterator::lineGeometry() const
{
    /* vendor @0x501798 — qrichtext.cpp:1474-1496: the dirty check
     * (the const-cast `that->update()` idiom) + the fc.lineGeometry()
     * base + **the stack walk** (QListIterator<Item> — the machine's
     * QGListIterator family) with the geometry accumulation:
     * geom.setRect(geom.x() + currentx + outerborder + r.x() +
     * cell->geometry().x(), geom.y() + base - height + outerborder +
     * r.y() + cell->geometry().y(), r.width(), r.height()). The
     * member map: currentx → m_x20, base → m_x52, outerborder →
     * m_x84, height → m_h20 (the 8dB table map), geometry() →
     * m_rect8 (the 8cy accessor). NOTE: the table cast is from
     * f->format()->customItem() EACH iteration (the f advances to
     * &item->fc at the tail). */
    if ( m_dirty152 ) {
        CRichTextIterator* that = (CRichTextIterator*) this;
        that->update();
    }
    QRect geom( m_fc8.lineGeometry() );
    const CRichTextFormatter* f = &m_fc8;
    QListIterator<Item> it( m_stack120 );
    while ( it.current() ) {
        Item* item = it.current();
        ++it;
        CTextTable* table = (CTextTable*)f->format()->customItem();
        CTextTableCell* cell = item->it.current();
        QRect r( item->fc.lineGeometry() );
        geom.setRect( geom.x() + f->m_x20 + table->m_x84 + r.x() + cell->geometry().x(),
                      geom.y() + f->m_x52 - table->m_h20 + table->m_x84 + r.y() + cell->geometry().y(),
                      r.width(), r.height() );
        f = &item->fc;
    }
    return geom;
}

bool CRichTextIterator::goTo(const QPoint& pos)
{
    /* vendor @0x50227c — qrichtext.cpp:1498-1532: dirty = FALSE +
     * stack.clear() + **the fc.goTo(0, x, y)** (the 8e-formatter
     * goTo — the int return → bool) + **the INLINE-TABLE DESCENT
     * loop** (while c && isTable && placeInline: the cells-empty →
     * return FALSE gate; the coord transform x -= geom.x()+currentx,
     * y -= geom.y()+base-height; the Item push + the cell scan
     * (while !atLast: the p = (x-outerborder, y-outerborder) contains
     * test → break; ++it) + the cell formatter init + the coord
     * transform x/y -= outerborder + cell geometry + the nested
     * goTo + the f/c advance). The member map: currentx → m_x20,
     * base → m_x52, outerborder → m_x84, height → m_h20, geometry()
     * → m_rect8, richText → m_rich28. */
    m_dirty152 = FALSE;
    m_stack120.clear();
    int x = pos.x();
    int y = pos.y();
    bool within = m_fc8.goTo( 0, x, y );
    CRichTextFormatter* f = &m_fc8;
    CTextCustomItem* c = f->format()->customItem();
    while ( c && c->isTable() && c->placeInline() ) {
        CTextTable* table = (CTextTable*) c;
        if ( table->m_cells28.isEmpty() )
            return FALSE;
        QRect geom( f->lineGeometry() );
        x -= geom.x() + f->m_x20;
        y -= geom.y() + f->m_x52 - table->m_h20;
        Item* item = new Item( *f, table->m_cells28 );
        m_stack120.append( item );
        while ( !item->it.atLast() ) {
            QPoint p( x - table->m_x84, y - table->m_x84 );
            QRect r( item->it.current()->geometry() );
            if ( r.contains( p ) )
                break;
            ++item->it;
        }
        CTextTableCell* cell = item->it.current();
        item->fc = CRichTextFormatter( *cell->m_rich28 );
        x -= table->m_x84 + cell->geometry().x();
        y -= table->m_x84 + cell->geometry().y();
        within = item->fc.goTo( 0, x, y );
        f = &item->fc;
        c = f->format()->customItem();
    }
    return within;
}

void CRichTextIterator::goTo(const CQtTriple& pos)
{
    /* vendor @0x501e1c — qrichtext.cpp:1534-1542: **the TRIPLE form**
     * (the CTextEdit selection companion — the 8de CQtTriple family):
     * rawpos = pos with c zeroed + stack.clear() + gotoParagraph(0,
     * &doc) + **the walk loop** (while position() < rawpos && right
     * (FALSE)) — the CQtTriple operator< (@0x4ef7ec — the 8de external
     * definition) + the currentoffset restore (f.currentoffset =
     * pos.c → **f.m_x32 = pos.m_c** — the 8dI currentoffset naming;
     * the top-of-stack formatter, else fc). */
    CQtTriple rawpos = pos; rawpos.m_c = 0;
    m_stack120.clear();
    m_fc8.gotoParagraph( 0, &m_doc0 );
    while ( position() < rawpos && right( FALSE ) ) { }
    CRichTextFormatter& f = m_stack120.getLast()?m_stack120.getLast()->fc: m_fc8;
    f.m_x32 = pos.m_c;
}

void CRichTextIterator::update()
{
    /* vendor @0x5016f0 — qrichtext.cpp:1544-1550: fc.update() (the
     * 8dI default arg — the machine's _ZN18CRichTextFormatter6update
     * EP8QPainter @0x5015f0; the a0 = this+8 store @0x501720) + the
     * stack walk (the QGList first/next family — the loop @0x501740-
     * 78 with the Item's fc.update() at Item+0) + **`sb zero,152
     * (s1)` @0x501780 (the dirty=FALSE BYTE store)**. */
    m_fc8.update();
    for ( Item* i = m_stack120.first(); i; i = m_stack120.next() )
        i->fc.update();
    m_dirty152 = FALSE;
}
