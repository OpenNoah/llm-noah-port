#ifndef CRICHTEXT_H
#define CRICHTEXT_H

/* CRichText cluster — SKELETON (round 8ba) + the ctor chain (8bf).
 *
 * The vendor's rich-text engine (a Qt-3-era rich-text-edit prototype
 * lineage compiled into VLE). The FULL method map (dynsym):
 *   CRichText: parse @0x5108dc (16040), parseOpenTag @0x50757c (5168),
 *     parseHTMLSpecialChar @0x4f6334 (1952), parseWord @0x4f87dc
 *     (1632), parsePlainText @0x4f82a4 (1336), init(QString,int&)
 *     @0x5148ec (2204), 9-arg ctor @0x515188 (772 — NOT dead — called by the CTextTableCell ctor @0x51555c
 *     — 8cy CORRECTION), 6-arg ctor @0x5174e8 (1444),
 *     ~CRichText @0x5031f4 (396), append @0x514784 (360), eatCloseTag
 *     @0x4f8f60 (980), eatSpace @0x4f0c34 (344), eat @0x4ef58c (124),
 *     lookAhead @0x4ef608 (84), hasPrefix @0x4ef65c (96)/@0x4ef6bc
 *     (156), doLayout @0x500598 (256), draw @0x50e2d0 (584), space_
 *     (.bss char @0x647ec0)
 *   CTextParagraph: 4-arg ctor @0x50a918 (1004), 5-arg ctor (+QMap)
 *     @0x50b370 (640), dtors @0x502a94/@0x502e44 (944 each), init
 *     @0x50a2ac (1644), listStyle @0x50b8e4 (1852),
 *     numberOfSubParagraph @0x50b5f0 (756), invalidateLayout
 *     @0x4ef954 (104), flow @0x4efc44 (12), the margin family,
 *     lastChild/nextInDocument/prevInDocument
 *   CTextFlow: ctor @0x4f3020 (244), dtor @0x4f2db8 (308),
 *     initialize(int) @0x4efff8 (84), adjustFlow @0x4efef8 (172),
 *     adjustLMargin @0x4f0448 (216)/adjustRMargin @0x4f0364 (228),
 *     drawFloatingItems @0x4f01bc (424), registerFloatingItem
 *     @0x4f0b8c (168)
 *   CRichTextFormatter: ctor(CRichText&) @0x4efd24 (132),
 *     makeLineLayout @0x4ff8f4 (2912), gotoNextItem @0x4ff518 (988),
 *     drawLabel @0x50c020 (2332), rightOneItem @0x500ad4 (336),
 *     lazyRightOneItem @0x4fb13c (220), initParagraph @0x4fb218
 *     (76), update @0x5015f0 (256), pastEnd @0x4efdd4 (28),
 *     updateLayout(QPainter*,int) @0x4fa... (the doResize leg)
 *   CTextCharFormat: ctor(QFont const&, QColor const&) @0x4f9f38
 *     (732), copy ctor @0x4fa4f0 (520), dtor @0x4f9708 (712),
 *     createKey @0x4f938c (892), makeTextFormat @0x4fb578 (4968)
 *   CTextFormatCollection: ctor @0x4f196c (96), registerFormat
 *     @0x4fa6f8 (560), unregisterFormat @0x4f182c (320)
 *   CRichTextIterator: goTo @0x50227c (960); CTextTable:
 *     verticalBreak @0x4f09f8 (404); QDict<CTextCharFormat>:
 *     count/deleteItem/clear/~QDict @0x4edc10-0x4edddc (template
 *     instantiations); QList<CRichTextIterator::Item> family.
 *
 * This skeleton models ONLY the offsets PROVEN by the decoded callers
 * (CTextEdit::setText @0x4ed5dc, createRichText @0x4e858c,
 * CTextParagraph::flow @0x4efc44 = [this+120], the CRichText 6-arg
 * ctor @0x5174e8). The bodies are documented stubs — the full classes
 * are the cluster rounds.
 *
 * Inheritance: CRichText derives from CTextParagraph (PROVEN: setText
 * passes richText() — a CRichText* — to CTextParagraph::invalidateLayout
 * and CTextParagraph::flow; the 6-arg ctor calls the CTextParagraph
 * 4-arg base ctor). sizeof(CRichText) = 156 (the vendor's new(156)
 * @0x4e8694); CRichText adds NO members beyond the base's 156 B (the
 * +128..+155 fields are written through the CRichText this but the
 * sizes force them into the base's span — base-vs-derived attribution
 * PENDING the base ctor/init decode). */

#include <qstring.h>
#include <qmap.h>
#include <qdict.h>
#include <qfont.h>
#include <qfontmetrics.h>  /* QFontMetrics — labelMargin (round 8cl) */
#include <qcolor.h>
#include <qstylesheet.h>   /* QStyleSheetItem — PUBLIC (include/qstylesheet.h:54) */
#include <qmime.h>
#include <qpoint.h>        /* round 8dI — QPoint (the CRichTextIterator::
                         * goTo(const QPoint&) param) */
#include <qlist.h>         /* QList<T> : public QGList (qlist.h:46 — the
                            * PUBLIC ctor/dtor/clear re-exposing the
                            * protected QGList ones) */
#include <string.h>      /* memset — the skeleton zero-init */
#include <stddef.h>      /* offsetof — the round-8cs layout checks */
#include <qshared.h>     /* QShared — the QStringData base (qshared.h:46:
                          * `uint count@+0`, ref()/deref()) */
#include <qlayout.h>     /* round 8cy — QLayoutItem (the CTextTableCell
                          * base — qabstractlayout.h:90 via qlayout.h:42)
                          * + QGridLayout (the CTextTable +24 member —
                          * the COMPLETE type for the faithful D0 delete
                          * @0x4f2b4c-60; the incomplete-type delete
                          * would skip the dtor — gcc note) + QSize/
                          * QRect/QSizePolicy transitively */
#include <qbrush.h>      /* round 8cy — QBrush (the CTextTableCell +32
                          * owned background brush — the complete type
                          * for the ~QBrush + delete @0x503540-503568) */
#include <qpixmap.h>     /* round 8cz — QPixmap (the CTextImage +28
                          * EMBEDDED member — sizeof(QPixmap) == 16
                          * COMPILE-VERIFIED (the negative-array probe)
                          * — it fills +28..+43, leaving NO gap before
                          * the +44 placement) */
#include <qpainter.h>      /* round 8dg — QPainter (updateCharFormat—s
                          * p→setFont/p→fontMetrics calls @0x4f207c/0x4f20ac
                          * need the COMPLETE type) */
#include <qpaintdevicemetrics.h> /* round 8dp — QPaintDeviceMetrics (the
                          * DPI-scale family @0x4EF550: logicalDpiX()/
                          * logicalDpiY() = pdev->metric(PdmDpiX = 7/
                          * PdmDpiY = 8) — the PUBLIC API for the
                          * vendor's raw vtable+24 calls — the QWS
                          * vtable: D1/D0/scanLine/bytesPerLine/
                          * graphicsContext/cmd/metric → metric @+24;
                          * QPainter is NOT polymorphic → pdev @+4 =
                          * the vendor's [p+4] device read = the
                          * public device()) */
#include <qtextstream.h>    /* round 8ds — QTextStream (createKey's
                          * in-place key serializer @0x4f938c — the
                          * ctor QTextStream(QString*, int mode) +
                          * the operator<< set: int / uint / unsigned
                          * long / char const* / QString const&) */

class QMimeSourceFactory;
class QStyleSheet;
class QPainter;
class CRichText;
class CTextFormatCollection;   /* fwd — the CTextCharFormat back-ptr field (8cs) */
class CTextCustomItem;          /* fwd — the CTextCharFormat +44
                                * field (8dg: the field44 "int" reading
                                * CORRECTED — updateCharFormat—s virtual
                                * calls prove it—s the item ptr) */
class QRegion;                 /* fwd — CTextCustomItem::draw's QRegion& param (8cx) */
class QColorGroup;             /* fwd — draw's QColorGroup const& (qpalette.h:50) */
/* ---- round 8dC — CQtTriple + CTextOptions (the vendor's OWN types,
 * NOT Qt — qrichtext_p.h:78-92 (QtTriple — **renamed CQtTriple in the
 * app build**: the machine's symbols _ZgeRK9CQtTripleS1_ @0x4ef838 +
 * _ZltRK9CQtTripleS1_ @0x4ef7ec + _ZNK12CTextOptions11inSelection
 * ERK9CQtTriple @0x4ef884) + qrichtext_p.h:151-168 (QTextOptions →
 * CTextOptions). The 8dC round completes the model: the full class
 * (the 8dC-earlier "never instantiated" note OBSOLETE — erase/
 * inSelection now live; the construction sites = the CTextEdit
 * cluster, pending). THE LAYOUT (the machine's inSelection reads):
 * paper@+0 (const QBrush*), linkColor@+4 (QColor 8 B → 4..11),
 * linkUnderline@+12, offsetx@+16, offsety@+20, selstart@+24 (a@24,
 * b@28, c@32), selend@+36 (a@36, b@40, c@44) — sizeof 48. ---- */

/* the 8de struct MOVED here (8dC — CTextOptions needs it BEFORE this
 * point) + EXTENDED with the vendor's default ctor (qrichtext_p.h:80:
 * `QtTriple() : a(-1), b(-1), c(-1) {}` — so CTextOptions's
 * selstart/selend default-init to {-1,-1,-1} ≡ the vendor's member
 * ctors; the 8de position()'s `CQtTriple t;` + member assigns stay
 * compatible). The old definition site (pre-CRichTextFormatter) keeps
 * a pointer comment. */
struct CQtTriple
{
    CQtTriple() : m_a(-1), m_b(-1), m_c(-1) {}
    CQtTriple(int a, int b, int c) : m_a(a), m_b(b), m_c(c) {}   /* Qt's */
    int m_a;   /* +0 — = [[rt+108] (the paragraph ID) in position() */
    int m_b;   /* +4 — = [f+16] (m_x16) in position() */
    int m_c;   /* +8 — = [f+32] in position() */
};
/* the comparison operators (the vendor qrichtext.cpp:1378-1408 —
 * lexicographic a→b→c; the MACHINE family (the 8de map): operator!=
 * @0x4ef7a4 (72 B) / operator< @0x4ef7ec (76 B) / operator>= @0x4ef838
 * (76 B) — the ==/> inlined/eliminated (no machine symbols) — the
 * skeleton defines the three machine-verified ones EXTERNALLY (the
 * mangled-name match: _ZneRK9CQtTripleS1_ / _ZltRK9CQtTripleS1_ /
 * _ZgeRK9CQtTripleS1_) */
bool operator!=( const CQtTriple &t1, const CQtTriple &t2 );
bool operator<( const CQtTriple &t1, const CQtTriple &t2 );
bool operator>=( const CQtTriple &t1, const CQtTriple &t2 );

class CTextOptions {
public:
    CTextOptions( const QBrush* p = 0, QColor lc = Qt::blue, bool lu = true )
	:paper( p ), linkColor( lc ), linkUnderline( lu ), offsetx( 0 ), offsety( 0 )
    {
    };
        /* the vendor's ctor (qrichtext_p.h:154-157) — selstart/selend
         * NOT in the init list — they get their OWN default ctors
         * ({-1,-1,-1} — qrichtext_p.h:80 — the 8dC struct extension
         * above) — NOT garbage (the earlier note corrected) */
    const QBrush* paper;
    QColor linkColor;
    bool linkUnderline;
    int offsetx;
    int offsety;
    void erase( QPainter* p, const QRect& r ) const;
        /* vendor @qrichtext.cpp:125-137 — IMPLEMENTED (8dC — the
         * devType() == Printer check via the 8dp devFlags byte-cast
         * idiom ((devBytes[8]|devBytes[9]<<8)&0xf) == 3 → return) */
    bool inSelection( const CQtTriple& ) const;
        /* vendor @0x4ef884 (_ZNK12CTextOptions11inSelectionERK9CQtTriple)
         * — IMPLEMENTED (8dC — the source qrichtext.cpp:139-143:
         * t = selstart; t.c = 0; return (pos >= t) && (pos < selend) —
         * the machine's stack-build of t ([this+24]/[this+28]/0) +
         * the operator>= then operator< calls ≡) */
    CQtTriple selstart;
    CQtTriple selend;
};

/* An unused declaration, kept: it used to reach QString::shared_null
 * through an asm label (now gone; nothing referenced it). Removing the
 * declaration altogether changes GCC's internal numbering in every TU
 * that includes this header, and VLEMainWindow::initTitleWidgets loses
 * identity (6 -> 208), 2026-12-20. */
extern QStringData* nk2_qte_shared_null;

/* The char format — skeleton (full class = cluster round: the
 * (QFont,QColor) ctor 732 B, the copy ctor 520 B, the dtor 712 B,
 * createKey 892 B, makeTextFormat 4968 B). Only the ctor/dtor are
 * needed by the decoded callers; the complete type serves the
 * QDict<CTextCharFormat> instantiation (deleteItem deletes items —
 * the vendor instantiates it @0x4edc1c, 56 B).
 *
 * **THE DEFINITIVE 52-B LAYOUT MAP** (round 8cr — the offsets from the
 * ctor @0x4f9f38 / copy ctor @0x4fa4f0 / createKey @0x4f938c decodes
 * 8cf/8cg; sizeof(QFont) = 4 CONFIRMED — `QFontData *d` is QFont's only
 * member, qfont.h:234 — so the fields sum EXACTLY to 52 = the
 * CTextParagraph m_opaque8[52] span):
 *   +0  vptr          (4 — _ZTV15CTextCharFormat+8 = 0x63cc00; the
 *                      vtable = {D1 @0x4f99d0, D0 @0x4f9708} — a
 *                      VIRTUAL dtor, NOT abstract (the pure virtual is
 *                      CTextCustomItem's slot 2, a different class);
 *                      the ctor stores it @0x4f9f84 `sw v0,0(a0)`)
 *   +4  refcount      (4 — int; init 1, `sw v1,4(a0)` @0x4f9f80; the
 *                      registerFormat/unregisterFormat deref target)
 *   +8  font          (4 — QFont = {QFontData* d}; the ctor @obj+8
 *                      `addiu s4,a0,8`)
 *   +12 color         (8 — QColor = {uint pix@0, QRgb rgbVal@4},
 *                      qcolor.h:146-147; the ctor @obj+12 `addiu
 *                      a0,s1,12`)
 *   +20 key           (4 — QString = {QStringData* d}; createKey's
 *                      QTextStream output target, `addiu a1,s3,20`)
 *   +24 field24       (4 — int; init 3, `li v1,3` + `sw v1,24(s1)`
 *                      @0x4f9fe4)
 *   +28 pointSize     (4 — int; QFont::pointSize() @0x4f9fe8-ff4 →
 *                      `sw v0,28(s1)` @0x4fa008)
 *   +32 str32         (4 — QString; shared_null ref++ @0x4fa00c-01c;
 *                      a createKey key component)
 *   +36 str36         (4 — QString; shared_null ref++ @0x4fa028-034;
 *                      a createKey key component + the createKey a1)
 *   +40 backptr       (4 — CTextFormatCollection*; init 0, `sw zero,
 *                      40(s1)` @0x4fa03c; the registerFormat/unreg-
 *                      isterFormat [format+40]==this check; the copy
 *                      ctor ZEROES it)
 *   +44 field44       (4 — int/unsigned; createKey prints it as
 *                      unsigned long @0x4f95c0; a key component)
 *   +48 flags         (4 — int; init |= 1, `ori v1,v1,0x1` + `sw
 *                      v1,48(s1)` @0x4fa040-044)
 *   TOTAL = 52 B — EXACTLY the CTextParagraph m_opaque8[52] fmt span
 *   (+8..+59). The implementation path (make CTextCharFormat a real
 *   class + model QGDict in CTextFormatCollection → the real
 *   registerFormat/unregisterFormat/insert bodies) is UNBLOCKED by
 *   this map — PENDING (a large structural round). */
class CTextCharFormat
{
public:
    CTextCharFormat();
    CTextCharFormat(const QFont& f, const QColor& c);
        /* vendor @0x4f9f38 (732 B) — SKELETON stub. The PROLOGUE
         * (round 8cf) decoded the layout PREFIX: `[obj+0] =
         * _ZTV15CTextCharFormat+8` (@0x4f9f68-74/0x4f9f84 — the vptr =
         * 0x63cc00; the vtable = {D1 @0x4f99d0, D0 @0x4f9708} —
         * CTextCharFormat is POLYMORPHIC with a virtual dtor), `[obj+4]
         * = 1` (@0x4f9f80 — the REFCOUNT, init 1), the QFont member
         * **@+8** (the QFont ctor @0x4f9f88-90, a0 = obj+8 — `addiu
         * s4,a0,8`), the QColor member **@+12** (the QColor ctor
         * @0x4f9fa0-08, a0 = obj+12 — the delay slot `addiu a0,s1,12`
         * @0x4f9fac). The ctor then: shared_null → key@+20 (ref++
         * @0x4f9fc0-7e0), `[obj+24] = 3` (@0x4f9fe4), QFont::
         * pointSize() → `[obj+28]` (@0x4f9fe8-ff4/0x4fa008),
         * shared_null → +32 (ref++ @0x4fa00c-01c) and +36 (ref++
         * @0x4fa028-034) — the THREE QString members are **+20 (key) /
         * +32 / +36**; `[obj+40] = 0` (@0x4fa03c — the collection
         * back-ptr, UNREGISTERED); `[obj+48] |= 1` (@0x4fa040-044 — a
         * FLAG); `[obj+44] = 0` (@0x4fa048); then **createKey()**
         * (@0x4fa050 — a0 = obj, a1 = obj+36 — `addiu s0,s1,36`
         * @0x4fa05c). The makeSharedNull ×3 @0x4fa088/0a4/0c0 = the
         * null-fallback detours (jump back to 0x4f9fd0/0x4fa028/
         * 0x4fa00c). */
    virtual ~CTextCharFormat();
        /* vendor D1 @0x4f99d0 (692 B, the COMPLETE dtor — vtable slot
         * 0) + D0 @0x4f9708 (712 B, the DELETING dtor — vtable slot 1
         * = {D1; operator delete}) — the dtor is VIRTUAL (round 8cs:
         * the skeleton's `virtual ~CTextCharFormat()` gives the
         * compiler D1+D0 = the {D1, D0} vtable). The BODY stays a
         * stub — the members (QFont/QColor/QString) auto-destruct; the
         * vendor D1 does more (the refcount checks) — pending. (The 8cb
         * note's "~CTextCharFormat @0x4f9708" was D0 — round 8cf.) */
    CTextCharFormat(const CTextCharFormat& other);
        /* vendor @0x4fa4f0 (520 B) — SKELETON stub (the 9-arg CRichText
         * ctor uses it — that ctor is dead (no callers) but the copy
         * ctor stays for the QDict surface).
         *
         * The STRUCTURE (round 8cb, decoded from this copy ctor; the
         * offsets NOW MAPPED round 8cf — see the ctor comment): it
         * copies a **font** (QFont ctor @0x4fa520 → member @+8), a
         * **color** (QColor ctor @0x4fa554 → member @+12), **three
         * QStrings** (the key **+20** among them + **+32/+36** —
         * QString ctor ×3 @0x4fa56c/594/5ac), the plain-word fields
         * **+24 (the 3) / +28 (pointSize) / +44 / +48 (the flags)**,
         * and **ZEROES +40** (`sw zero,40(s0)` — the collection
         * BACK-POINTER; a fresh copy is unregistered → corroborates
         * registerFormat's [format+40]==this check, 8bz).
         * CTextCharFormat is ≥ 52 B (fills the CTextParagraph
         * m_opaque8 [+8..+59] fmt member; the 8bn "16 B" note confirmed
         * off). */

    /* createKey() — vendor @0x4f938c (892 B, 186 inst) — investigated
     * (round 8cg; STUB — the skeleton's CTextCharFormat is opaque; the
     * key format DECODED): it opens an IN-PLACE QTextStream over the
     * **key member @+20** (`addiu a1,s3,20` @0x4f93d4; the QTextStream
     * ctor @0x4f93c4 with filemode = **2** — the write direction; the
     * stream object lives at sp+28 with the QTextOStream vptr
     * _ZTV12QTextOStream+8 @0x4f93e4-0x4f93ec; setEncoding(RawUnicode)
     * — qtextstream.cpp:500-512) and serializes:
     *
     *   << font.pointSize()        (QFont member @+8 — @0x4f93f0-3fc)
     *   << '_'                     (the 0x5d079c literal)
     *   << font.weight()           (@0x4f943c-448)
     *   << '_'
     *   << font.underline()        (@0x4f9484-490)
     *   << font.italic()           (@0x4f94b4-4c0 — NO '_' between!)
     *   << **[this+32]** (the 2nd QString — @0x4f94e4-4f0)
     *   << '_'
     *   << **[this+36]** (the 3rd QString — @0x4f9514-520)
     *   << '_'
     *   << color: if (color.rgbVal@+4 >= 0) << color.pix@+0 (uint)
     *      ELSE QColor::alloc() first (@0x4f9664-66c — the colormap
     *      allocation) then << the pixel (@0x4f953c-568 — the QColor
     *      member @+12; {pix@0, rgbVal@4} — qcolor.h:146-147)
     *   << font.family()           (the QString temp @sp+24, released
     *      inline @0x4f95d0-4f9618 — @0x4f9578-59c)
     *   << '_'
     *   << **[this+44]** (as unsigned long — @0x4f95c0-5cc)
     *
     * then ~QTextStream (D2 @0x4f9620). So the KEY =
     * "pointSize_weight_underlineitalic[+32]_[+36]_color_family_[+44]".
     * **The +32/+36 QStrings + the +44 word are PART OF THE KEY** —
     * they are format-identity fields (which reframes the
     * unregisterFormat [[format+32]+12] gate, 8cf: +32 is a key
     * component, not an incidental member). createKey IMPLEMENTED
     * (round 8ds — the key-building now live; the ctor still leaves
     * the key shared_null until createKey/registerFormat runs). */
    void createKey();
        /* vendor @0x4f938c (892 B, _ZN15CTextCharFormat9createKeyEv)
         * — round 8ds, IMPLEMENTED (the full decode in crichtext.cpp
         * — the 8cg investigation comment above IS the decode; the
         * sequence: QTextStream(&m_key20, 2) + the 13 operator<< calls
         * + the QColor::pixel() ≡ the dirty→alloc sequence + the
         * family() temp release + the ~QTextStream). */

    CTextCharFormat makeTextFormat(const QStyleSheetItem* ssItem,
                                   const QMap<QString,QString>& attr,
                                   CTextCustomItem* it = 0) const;
        /* round 8eA: the item default (qrichtext_p.h:105-106
         * `QTextCustomItem* item = 0`) — parse's table/block/
         * container branches call the 2-arg form. */
        /* vendor @0x4fb578 (4968 B, 1242 inst — _ZNK15CTextCharFormat
         * 14makeTextFormatEPK15QStyleSheetItemRK4QMapI7QStringS4_
         * EP15CTextCustomItem) — round 8dt, IMPLEMENTED (the full
         * decode + the leg map in crichtext.cpp). THE SHAPE (8dr/8ds):
         * RETURNS CTextCharFormat BY VALUE (SRET — the entry
         * copy-constructs the return from *this @0x4fb5b4; the o32
         * 5th-arg slot [sp+152] = it). [sret+44] = it UNCONDITIONALLY
         * (the 0x4fb5d4 beqz DELAY SLOT @0x4fb5d8 — THE m_item44
         * WRITER). The body: ssItem==0 → the tail; name()=="font" →
         * the attrMap color/size/face legs (each: the contains-gate
         * descent + the found-leg re-search — the value legs); else
         * isAnchor → the href/name legs (sret->m_str32/m_str36 =
         * attr["href"]/attr["name"] — UNCONDITIONAL: the const
         * operator[] @qmap.h:535-536 = find(k).data() + Priv::find's
         * header return @qmap.h:403-405 ≡ the vendor's not-found →
         * [header+16] = the EMPTY QString) + forceKey; then the
         * SHARED property chain (fontWeight / fontSize |
         * logicalFontSize | logicalFontSizeStep+scaleFont /
         * fontFamily / color / italic / underline); the tail
         * @0x4fb914/0x4fbbf4: it!=0 → createKey; else the
         * font!=/forceKey/color!= checks → createKey. The color
         * comparison = the INLINED QColor::operator== with the
         * VENDOR's qcolor.h variant — the second disjunct tests
         * rgbVal & RGB_DIRECT ONLY (the 0x4fbc70 ANDs ((ra|rb)&
         * DIRECT) with ra = the absorption ra&DIRECT), NOT the repo
         * header's (rgbVal & c.rgbVal & RGB_DIRECT) @qcolor.h:182-
         * 189 — the raw rgbVal/pix words have no public accessor
         * (rgb() destroys the DIRECT bit, pixel() ALLOCATES) → the
         * memcpy-overlay helpers in crichtext.cpp (mtfColorEq). */

    /* ---- round 8dD: the char-format accessors (the vendor
     * qrichtext_p.h:678-700 + 111-118 — ALL INLINE — drawLine's
     * per-char pen/highlight selection; the member map: color_ →
     * m_color12, font_ → m_font8, anchor_href → m_str32, anchor_name
     * → m_str36, custom → m_item44, linkColor:1 → m_flags48 bit 0
     * (the 8dt color leg's `&= -2` CLEARS linkColor — the bitfield
     * semantics now identified) ---- */
    QColor color() const { return m_color12; }
    QFont font() const { return m_font8; }
    QString anchorHref() const { return m_str32; }
    void ref() { m_ref4++; }   /* QShared::ref (Qt: QTextCharFormat : public QShared) */
    bool deref() { return !--m_ref4; }   /* QShared::deref */
    bool isAnchor() const { return !m_str32.isEmpty()  || !m_str32.isEmpty(); }   /* Qt's (sic) */
    QString anchorName() const { return m_str36; }
    bool useLinkColor() const { return linkColor; }
    CTextCustomItem* customItem() const { return m_item44; }

    /* ---- the REAL 52-B field layout (round 8cs — the 8cr map made
     * concrete). The virtual dtor puts the vptr @+0; the declaration
     * order + the 4-B alignment (QFont=4, QColor=8, QString=4, all
     * 4-aligned — no padding) give the exact vendor offsets. ---- */
    uint m_ref4;                         /* +4  QShared::count (init 1 @0x4f9f80) */
    QFont m_font8;                       /* +8  font (QFont = {QFontData* d}, 4 B) */
    QColor m_color12;                    /* +12 color (QColor = {pix, rgbVal}, 8 B) */
    QString m_key20;                     /* +20 key (createKey's QTextStream target; init shared_null) */
    int m_field24;                       /* +24 (init 3 @0x4f9fe4) */
    int m_pointSize28;                   /* +28 pointSize (QFont::pointSize() @0x4f9fe8) */
    QString m_str32;                     /* +32 (init shared_null; a createKey key component) */
    QString m_str36;                     /* +36 (init shared_null; a key component + the createKey a1) */
    CTextFormatCollection* m_backptr40;  /* +40 back-ptr (init 0 @0x4fa03c; the copy ctor ZEROES it) */
    CTextCustomItem* m_item44;            /* +44 **the floating-item ptr** (8dg CORRECTION: the
                             * 8cr/8cs "int/unsigned" reading WRONG —
                             * updateCharFormat @0x4f1f80 does the four virtual
                             * calls on it @0x4f214c-0x4f2200: the vtable +12
                             * realize(painter) (when [item+16] = m_w16 < 0),
                             * +32 expandsHorizontally(), +16 placement(), +40
                             * resize(painter, ([f+40]−[f+60]−[f+64])
                             * − metrics.width(' ')) — the 8cx
                             * CTextCustomItem vtable slots EXACTLY. The ctor
                             * ZEROES it (`sw zero,44(s1)` @0x4fa048) —
                             * NULL; the copy ctor copies it (@0x4fa5c8);
                             * createKey prints it as unsigned long @0x4f95c0
                             * (the ptr VALUE in the key — the "family"
                             * component). BORROWED (the flow lists own the
                             * items — the format dtor does NOT delete it).
                             * The writer PROVEN (the 8dr investigation):
                             * makeTextFormat @0x4fb578 =
                             * _ZNK15CTextCharFormat14makeTextFormatEPK15
                             * QStyleSheetItemRK4QMapI7QStringS4_EP15
                             * CTextCustomItem — RETURNS CTextCharFormat
                             * BY VALUE (SRET!) — the entry copy-constructs
                             * the return from *this (the copy ctor
                             * @0x4fb5b4, a1 = this) and [sret+44] = the
                             * item arg — UNCONDITIONAL (the 0x4fb5d4 beqz
                             * delay slot @0x4fb5d8 — the ssItem == 0 path
                             * gets the store too). The attrMap lookups =
                             * the QMap red-black-tree lower_bound descent
                             * (the node {left@0, right@4, parent@8,
                             * color@12, data@16, key@20} — qmap.h:47-82;
                             * [sh+8] = the header sentinel, [header+8] =
                             * the root; node-key < search-key → RIGHT,
                             * else candidate + LEFT; the VALUE =
                             * [node+16] = node->data). The value-
                             * application legs = the remaining PENDING
                             * (the 8ds round). */
    uint linkColor : 1;                  /* +48 Qt's bitfield (was int m_flags48) */
};

/* ---- the round-8cs COMPILE-TIME layout verification (C++98 — gcc 4.1.2
 * has no static_assert; a NEGATIVE array size = a compile error on
 * mismatch). The vendor CTextCharFormat is 52 B (the CTextParagraph
 * m_opaque8[52] span); the real class + the member sizes must match:
 * sizeof(QFont)=4 (QFontData* d — qfont.h:234), sizeof(QColor)=8
 * ({pix, rgbVal} — qcolor.h:146-147), sizeof(QString)=4 (QStringData* d)
 * → the vptr + the 11 fields sum to EXACTLY 52. ---- */
typedef char crQFontSzChk[(sizeof(QFont) == 4) ? 1 : -1];
typedef char crQColorSzChk[(sizeof(QColor) == 8) ? 1 : -1];
typedef char crQStringSzChk[(sizeof(QString) == 4) ? 1 : -1];
typedef char crCTextCharFormatSzChk[(sizeof(CTextCharFormat) == 52) ? 1 : -1];
/* the field-offset checks (offsetof — GCC accepts it on the non-POD
 * members; -w silences the -Winvalid-offsetof warning): */
typedef char crOffKeyChk[(offsetof(CTextCharFormat, m_key20) == 20) ? 1 : -1];
typedef char crOffBackChk[(offsetof(CTextCharFormat, m_backptr40) == 40) ? 1 : -1];


/* The format collection — SKELETON (full class = cluster round).
 * DECODED (round 8bp): the ctor @0x4f196c (96 B) = QGDict::QGDict
 * (199, StringKey, TRUE, FALSE) (the base ctor @0x4f1988 — a1 = 199
 * the bucket count, a2 = 0 = StringKey, a3 = 1 = case-sensitive,
 * [sp+16] = 0 = copyk) + [s0+16] = 0 (numItems) + **the vptr =
 * _ZTV5QDictI15CTextCharFormatE+8** (@0x4f19ac-0x4f19b8) — CONFIRMING
 * CTextFormatCollection : QDict<CTextCharFormat> with NO own virtuals
 * (no _ZTV9CTextFormatCollection — shares the QDict's vtable; the
 * 8bn inference proven).
 * registerFormat(CTextCharFormat const&) @0x4fa6f8 (560 B, 126 inst) —
 * investigated (round 8bz; STUB): the format INTERN —
 *   - `[format+40]` = a COLLECTION BACK-POINTER; if == this → the
 *     already-registered early path (@0x4fa728 beq → 0x4fa854);
 *   - compares the format's QString KEY @+20 vs an existing entry's
 *     key (`[collection+28]+20`, operator==(QString,QString) @0x4fa740)
 *     + QGDict::look_string(key, ...) (@0x4fa7c8/0x4fa8bc);
 *   - if absent: `new` + the CTextCharFormat COPY ctor (@0x4fa790/
 *     0x4fa8a4) + the QDict insert; returns the format handle (the
 *     CTextCharFormat* stored at the rich-string element+8 — 8by).
 * **CTextCharFormat structure — NOW MAPPED (round 8cf, from the ctor
 * @0x4f9f38 prologue — see the class comment above)**: vptr@+0
 * (_ZTV15CTextCharFormat+8 = 0x63cc00; the vtable = {D1 @0x4f99d0, D0
 * @0x4f9708} — POLYMORPHIC, virtual dtor), refcount@+4 (init 1),
 * QFont@+8, QColor@+12, key QString@+20, field@+24 (= 3), pointSize@+28,
 * QString@+32, QString@+36, collection back-ptr@+40 (init 0), +44,
 * flags@+48 (|= 1). ≥ 52 B — fills the CTextParagraph m_opaque8
 * [+8..+59] fmt member (the 8bn "16 B" note off).
 * unregisterFormat @0x4f182c (320 B) — investigated (round 8cf; the
 * decode in the declaration comment below). Round 8ct: the skeleton's
 * CTextFormatCollection is now a REAL QDict<CTextCharFormat> base (the
 * m_opaque[32] span replaced by the QGDict fields + the QDict vtable).
 * Round 8cu: + the **+28 "current format" cache member** (m_current28
 * — BEYOND the 28-B QGDict, so CTextFormatCollection-SPECIFIC; the
 * vendor's new(32) == QGDict's 28 + this 4-B ptr; the ctor inits it 0
 * @0x4f19a8). sizeof == 32 + offsetof(m_current28) == 28 verified. */
/* (2026-12-18) The QDict is a MEMBER at +0, not a base (Qt 2.3's
 * QTextFormatCollection shape): the class is non-polymorphic, so
 * `delete coll` runs its implicit dtor with the member's ~QDict inlined
 * (vptr store + QGDict::clear + ~QGDict + operator delete) — the
 * vendor's teardown in ~CTextEdit, setText and ~CTextTableCell. A base
 * would make it a virtual D0 call. */
class CTextFormatCollection
{
public:
    CTextFormatCollection();   /* @0x4f196c (96 B, out of line): the
                                * dict (199, TRUE); m_current28 = 0 */
        /* vendor @0x4f196c (96 B) — the QDict base ctor: the vendor runs
         * QGDict(199, StringKey, TRUE, FALSE) (@0x4f1988 — 199 buckets,
         * STRING keys, case-sensitive, no copy; 8bp/8cr). QDict's ctor
         * `QDict(size=17, caseSensitive=TRUE) : QGDict(size, StringKey,
         * caseSensitive, FALSE)` (qdict.h:49-50) → QDict<CTextCharFormat>
         * (199, TRUE) = the SAME QGDict(199, StringKey, TRUE, FALSE).
         * Round 8ct: the collection is now a REAL QDict<CTextCharFormat>
         * base (the m_opaque[32] span is replaced by the QGDict fields +
         * the QDict vtable). The CRichText ctor's `new CTextFormatCollection`
         * now runs the real QGDict init. */
    void unregisterFormat(const CTextCharFormat& format);
        /* vendor @0x4f182c (320 B) — IMPLEMENTED (round 8cw; CTextRichString::
         * clear @0x4f7bb0 calls it per active element — the vendor passes
         * [elem+8] verbatim, no null check). The BODY is the mirror of
         * registerFormat (the 8cf decode in crichtext.cpp): the
         * [[format+32]+12] gate (= m_str32.length(), the SAME as
         * registerFormat's path 3) selects:
         *   - the GATE (@0x4f1850-60): v1 = [format+32] (the SECOND
         *     QString member); v0 = [[format+32]+12] (the QStringData
         *     field @+12 — len per qstring.h:337-353); if (v0 != 0) →
         *     PATH A, else PATH B. The gate's MEANING pending (why a
         *     non-empty +32-string takes the dict-free path?).
         *   - PATH A (@0x4f1864-0x4f18ac — format NOT dict-managed):
         *     ref = [format+4] (the refcount); [format+4] = ref-1; if
         *     (ref-1 != 0) return; else if (format == [this+28])
         *     [this+28] = 0 (@0x4f195c-60 — the "current format" cache);
         *     TAIL format->vtable[1]() = **D0 — the DELETING dtor**
         *     (@0x4f188c-0x4f18ac — [format+0] = the vptr; +4 = slot 1
         *     = D0 @0x4f9708).
         *   - PATH B (@0x4f18b0-0x4f1938 — the dict path): if
         *     ([format+40] == this) entry = format (@0x4f1954-58 —
         *     registered in THIS collection); else entry =
         *     QGDict::look_string(key@+20, 0, 0) (@0x4f18bc-0x4f18cc);
         *     if (!entry) return; ref = [entry+4]; [entry+4] = ref-1;
         *     if (ref-1 != 0) return; else if (entry == [this+28])
         *     [this+28] = 0 (@0x4f1964-68); QGDict::remove_string
         *     (key@+20, 0) (@0x4f1900-0x4f1910); TAIL
         *     entry->vtable[1]() = D0 (@0x4f1914-0x4f1938).
         *   - **[this+28]** = the collection's "current format" cache
         *     (zeroed before the D0 in both paths) — the same +28 the
         *     registerFormat key-compare reads ([collection+28]+20,
         *     8bz) — the +28 member = m_current28 (8cu).
         *   - IMPLEMENTED (round 8cw) — the gate CHECK (m_str32.length
         *     () != 0) is all the impl needs; the +28 member is m_current28
         *     (8cu). The [format+32] MEANING (what makes +32 non-empty —
         *     makeTextFormat for style-derived formats?) is the only
         *     pending piece. */
    CTextCharFormat* registerFormat(const CTextCharFormat& format);
        /* vendor @0x4fa6f8 (560 B) — IMPLEMENTED (round 8cv; the 8cu/
         * 38bt decode; the body in crichtext.cpp). The format INTERN —
         * the 5 paths: (1) backptr==this → m_current28=format,
         * format.m_ref4++, return format; (2) m_current28 key-match →
         * m_current28->m_ref4++, return m_current28; (3) the
         * [[format+32]+12] gate (= m_str32.length()) NON-EMPTY →
         * new(52) copy, m_current28=new, return new (NOT dict-managed);
         * (4) +32 EMPTY, find(key) HIT → m_current28=entry,
         * entry->m_ref4++, return entry; (5) +32 EMPTY, MISS →
         * new(52) copy, new->m_backptr40=this, insert(key,new),
         * m_current28=new, return new. The gate is the SAME as
         * unregisterFormat's (8cf) — the [format+32] MEANING pending. */
    QDict<CTextCharFormat> m_dict;     /* +0..+27 — the format dict */
    /* the m_opaque[32] span is REPLACED by the QDict<CTextCharFormat>
     * member (round 8ct; base → member 2026-12-18) — the QGDict fields (28 B: vptr + del_item +
     * vec/vlen/numItems/bitfields/iterators — qgdict.h:148-155) + the
     * QDict vtable — PLUS the +28 cache member below (round 8cu). */
    CTextCharFormat* m_current28;      /* +28 — the "CURRENT FORMAT" cache
                                        * (round 8cu — BEYOND the 28-B QGDict,
                                        * so a CTextFormatCollection-SPECIFIC
                                        * member; the vendor's new(32) == the
                                        * QGDict's 28 + this 4-B ptr). init 0
                                        * (the ctor `sw zero,28(s0)` @0x4f19a8).
                                        * registerFormat @0x4fa730/0x4fa7a4/
                                        * 0x4fa858 + unregisterFormat @0x4f187c/
                                        * 0x4f18f0 read/write it: registerFormat
                                        * compares the new format's key@+20 vs
                                        * [m_current28]+20 (operator== @0x4fa740
                                        * — the cache fast-path) and stores the
                                        * registered handle here; unregisterFormat
                                        * ZEROES it before the D0 (both paths).
                                        * The QGDict<CTextCharFormat> + this =
                                        * 32 B == the vendor's new(32). */
};

/* ---- the round-8cu layout verification: the vendor CTextFormatCollection
 * is new(32) (QGDict's 28 + the +28 cache ptr). C++98 negative-array
 * checks (gcc 4.1.2 — no static_assert): sizeof == 32, m_current28 @ +28. ---- */
typedef char crCTFCSizeChk[(sizeof(CTextFormatCollection) == 32) ? 1 : -1];
typedef char crCTFCOff28Chk[(offsetof(CTextFormatCollection, m_current28) == 28) ? 1 : -1];

/* The custom item — REAL BASE CLASS (round 8cx). The TYPE is needed
 * here — the CTextFlow +16/+48 QList members' parameter.
 *
 * **CTextCustomItem is an ABSTRACT POLYMORPHIC BASE** — its vtable
 * (_ZTV15CTextCustomItem @0x63cd78, 56 B = 2 header words + 12 slots;
 * the vptr = _ZTV+8 = 0x63cd80 — the D1 @0x518200-210 stores exactly
 * that):
 *   +0  D1  (~CTextCustomItem complete dtor @0x5181f4, 32 B — the vptr
 *       reset ONLY; NO data destruction — the members are POD)
 *   +4  D0  (deleting dtor @0x5181d4, 32 B — the vptr reset + the TAIL
 *       operator delete(_ZdlPv @0x5181e4))
 *   +8  **draw** — the PURE virtual (slot 2 = 0 in the base vtable —
 *       the 8cp "__cxa_pure_virtual" reading was a placeholder; the
 *       DERIVED classes implement it: mangled
 *       _ZN10CTextTable4drawEP8QPainteriiiiiiiiR7QRegionRK11QColor
 *       GroupRK12CTextOptions = draw(QPainter*, int x8, int, int, int,
 *       int, int, int, int, QRegion&, QColorGroup const&, CTextOptions
 *       const&) — 8 ints; CTextTable::draw @0x50e9c0 (2396 B),
 *       CTextImage::draw @0x4f1ac0 (1216 B), CTextLineBreak::draw
 *       @0x5180f4 (EMPTY — `jr ra; nop`), CTextHorizontalLine::draw
 *       @0x4f125c)
 *   +12 realize(QPainter*)      @0x518030 (8 B — **NOT empty**: the
 *       DELAY SLOT `sw zero,16(a0)` stores 0 into m_w16 — the base
 *       resets the width on (re-)realize; the 8cp "empty default"
 *       reading MISSED the delay slot)
 *   +16 placement()             @0x518038 (8 B — `jr ra; move v0,zero`
 *       — the base returns 0; the DERIVED override: CTextTable reads
 *       [this+96] @0x518118, CTextImage reads [this+44] @0x5180fc —
 *       the placement value 2 = RIGHT (PROVEN: the sole caller
 *       makeLineLayout @0x4fff10 passes (item->placement() == 2) as
 *       the bool — the vtable+16 call + `xori v0,v0,2` + `sltiu a2,
 *       v0,1` @0x4fff04-1c))
 *   +20 breakLine()             @0x518040 (56 B — DELEGATES: the vtable
 *       +36 slot call = ownLine() — `lw t9,36(v0); jalr t9` @0x518054-
 *       5c; CTextLineBreak overrides → 1 @0x5180e0)
 *   +24 clearBehind()           @0x518078 (8 B — return 0; CTextLine
 *       Break overrides → **[this+24]** @0x5180e8 — a DERIVED-specific
 *       int field at +24 (the "clear level"; the Clear enum values
 *       feed adjustHorizontalMargins))
 *   +28 noErase()               @0x518080 (8 B — return 0; CTextTable
 *       overrides → 1 @0x518108)
 *   +32 expandsHorizontally()   @0x518088 (8 B — return 0; CTextTable
 *       → 1 @0x518110, CTextHorizontalLine → 1 @0x5180d8)
 *   +36 ownLine()               @0x518090 (56 B — DELEGATES to the
 *       vtable +32 slot = expandsHorizontally() @0x5180a4)
 *   +40 resize(QPainter*, int)  @0x5180c8 (8 B — **NOT empty**: the
 *       DELAY SLOT `sw a2,16(a0)` stores the int arg into m_w16 — the
 *       8cp "EMPTY" reading MISSED the delay slot; CTextTable overrides
 *       @0x4f15cc (608 B))
 *   +44 isTable()               @0x5180d0 (8 B — return 0; CTextTable
 *       overrides → 1 @0x518124)
 *
 * **THE GEOMETRY QUAD LIVES IN THE BASE (round 8cx — CORRECTS 8cq's
 * "BASE is VPTR-ONLY / geometry lives ENTIRELY in the DERIVED")**: the
 * base's OWN out-of-line methods write [this+16] (realize → 0, resize
 * → the arg) — a vptr-only base could not legally emit those stores, so
 * the base DECLARES the member. The full quad (x@+8, y@+12, w@+16,
 * h@+20) is proven by the consumers: CTextFlow::drawFloatingItems
 * @0x4f01bc passes [item+8]/[item+12] as the draw() x/y args (@0x4f0248-
 * 4c) — x/y are DRAW COORDINATES; adjustLMargin @0x4f0448 computes
 * [item+8]+[item+16]+extra (x+w = the right edge — the left-margin
 * candidate); adjustRMargin @0x4f0364 computes m_width0-[item+8]-extra
 * (the right-margin candidate); both gate on [item+12] <= arg1 <
 * [item+12]+[item+20] (the y..y+h vertical span). D1/D0 destroy
 * NOTHING — the quad is POD (the 8cq "no data destruction" observation
 * stands; the "no data MEMBERS" conclusion was WRONG).
 *
 * **the derived family** (each stores its OWN vtable @+0 — CTextTable
 * ctor @0x4fcf7c `sw v0,0(a0)` = _ZTV10CTextTable; ALL FOUR D1/D0s are
 * the base pattern — vptr → _ZTV15CTextCustomItem+8 (the compiler
 * merged the derived dtor into the base reset) + D0 tails operator
 * delete — so NO derived class destroys data either; CTextLineBreak/
 * CTextHorizontalLine verified @0x4f23a4-0x4f2440):
 *   - **CTextTable**    (_ZTV10CTextTable @0x63cc58, 56 B; ctor
 *     @0x4fcf38, 4848 B — parseTable @0x50f384 calls it; overrides:
 *     draw/realize/placement([+96])/noErase(1)/expandsHorizontally(1)/
 *     resize/isTable(1); + addCell @0x4f0130 (140 B — called by the
 *     CTextTableCell ctor @0x515df4 + 0x516ca0), adjustCells(int,int)
 *     @0x4f084c (428 B), verticalBreak
 *     (int, CTextFlow*) @0x4f09f8 (404 B); placement@+96 → sizeof >=
 *     100; the cells = a QList<CTextTableCell> (_ZTV5QListI14CText
 *     TableCellE @0x63cd48) — the FULL layout is the next round's
 *     decode (the 4848-B ctor))
 *   - **CTextImage**    (_ZTV10CTextImage @0x63cd00, 56 B; overrides:
 *     draw/realize @0x4f0f68 (360 B)/placement([+44]); D1 @0x5089ac
 *     (3064 B!) / D0 @0x503970 (3340 B!) — the BIG dtors (an owned
 *     resource — QImage? QString? — the layout decode pending)
 *   - **CTextLineBreak** (_ZTV14CTextLineBreak... _ZTV @0x63cc90, 56 B;
 *     overrides: draw (EMPTY)/breakLine(1)/clearBehind([+24]); D1
 *     @0x4f23a4 / D0 @0x4f2444 — the base pattern; the +24 int field
 *     (the "clear level"))
 *   - **CTextHorizontalLine** (_ZTV @0x63ccc8, 56 B; overrides: draw
 *     @0x4f125c/realize @0x4f19cc/expandsHorizontally(1); D1 @0x4f2404
 *     / D0 @0x4f23e4 — the base pattern)
 *   - CTextTableCell is SEPARATE (_ZTV14CTextTableCell @0x63cc08, 76 B
 *     = 2 header words + 11 slots + 6 pad: D1/D0 + the QLayoutItem-
 *     shaped accessors sizeHint @0x4f11d4/minimumSize @0x4f1148/
 *     maximumSize @0x4f1248/expanding @0x4effa4/setGeometry(QRect
 *     const&) @0x500a0c/geometry() @0x4effb4/isEmpty @0x4effac/
 *     hasHeightForWidth @0x4effdc/heightForWidth(int) @0x500954; the
 *     ctor @0x51548c (3756 B — 10 params: (CTextTable*, int, int,
 *     QMap<QString,QString> const&, QStyleSheetItem const&,
 *     CTextCharFormat const&, CTextCharFormat const&,
 *     QMimeSourceFactory const&, QStyleSheet const*&, int&) — parseTable
 *     @0x50ff48 calls it))
 *
 * **QList<CTextCustomItem>::deleteItem @0x51812c (56 B)**: if
 * ([list+4] the del_item flag != 0) and (item != 0) → TAIL the virtual
 * **D0** (item->vtable[1] @0x518144-54); else return — EXACTLY the
 * Qt 2.3 template `QList<type>::deleteItem { if (del_item) delete
 * (type*)d; }` (qlist.h:104-107) with the virtual D0 = the deleting
 * dtor. The skeleton's QList<CTextCustomItem> members model this
 * (QGList is NODE-based — QLNode {data,prev,next} (qglist.h:46-58) —
 * so the polymorphic base is list-safe).
 *
 * The derived-class DECLARATIONS (the layouts) are the NEXT round —
 * nothing in the skeleton instantiates them yet (parseTable is a
 * stub); the base + the CTextFlow floating-item family (implemented
 * below) are self-contained. */
class CTextCustomItem
{
public:
    /* The nested "clear level" enum — the mangled adjustHorizontal
     * Margins(CTextCustomItem::Clear) proves the type; the VENDOR's
     * enumerator NAMES are unknowable from the binary (the mangled
     * name carries only the type) — the names below are the
     * skeleton's. The VALUES are DOUBLE-PROVEN:
     *  (1) CRichTextFormatter::adjustHorizontalMargins @0x4f0520's
     *      tests: clear == 1 or 3 → the L-margin FIXPOINT pre-check
     *      (@0x4f05cc-d4); clear == 2 or 3 → the R-margin fixpoint
     *      (@0x4f064c-58: (clear-2) < 2 unsigned).
     *  (2) round 8da — the CTextLineBreak ctor @0x4f6dbc's 'clear'
     *      attribute mapping (the value lower()'d @0x4f6ff8 then
     *      QString::operator==(char const*)-compared): **'left' → 1**
     *      (@0x4f7070-74), **'right' → 2** (@0x4f7110-18), **'both'
     *      → 3** (@0x4f7148-50), **'all' → 3** (@0x4f7174-7c), no
     *      match → the +24 field stays 0. CTextLineBreak::clearBehind
     *      returns its +24 field (the Clear value). The semantics
     *      CONFIRM (1): clear LEFT(1)/BOTH(3) → the L fixpoint;
     *      clear RIGHT(2)/BOTH(3) → the R fixpoint — the HTML
     *      <br clear=...> flow-around logic. */
    enum Placement { PlaceInline = 0, PlaceLeft, PlaceRight };  /* Qt's */
    enum Clear {
        ClearNone  = 0,   /* no 'clear' attr / no match — the 0
                           * default (@0x4f6e1c) */
        ClearLeft  = 1,   /* 'left' (@0x4f7070-74) */
        ClearRight = 2,   /* 'right' (@0x4f7110-18) */
        ClearBoth  = 3    /* 'both' (@0x4f7148-50) or 'all'
                           * (@0x4f7174-7c) */
    };

    CTextCustomItem()
        : m_flag4(1), m_x8(0), m_y12(0), m_w16(-1), m_h20(0)
    {}   /* Qt's: QShared count = 1, xpos(0), ypos(0), width(-1), height(0) */
    virtual ~CTextCustomItem() { }
        /* INLINE (2026-12-18): the vendor has D1 @0x5181f4 / D0 but no
         * D2 — the derived dtors inline the base vptr store */
        /* vendor D1 @0x5181f4 (32 B): the vptr reset ONLY — no data
         * destruction (the quad is POD). The empty body == D1; D0 =
         * the implicit { vptr reset; operator delete } == the vendor's
         * @0x5181d4. */

    virtual void draw(QPainter*, int, int, int, int, int, int, int, int,
                      QRegion&, QColorGroup const&, CTextOptions const&) = 0;
        /* vendor vtable slot 2 = 0 (PURE) — the mangled derived
         * impls prove the signature: draw(QPainter*, 8 ints, QRegion&,
         * QColorGroup const&, CTextOptions const&). The 8 ints =
         * (item x, item y, the 6 forwarded args) — drawFloatingItems
         * @0x4f0240-0x4f0280. */

    virtual void realize(QPainter*);
        /* vendor @0x518030 (8 B): m_w16 = 0 (the delay-slot store
         * `sw zero,16(a0)`). */

    virtual int placement() const;
        /* vendor @0x518038 (8 B): return 0. Derived: CTextTable
         * [this+96], CTextImage [this+44]; 2 = RIGHT (the makeLine
         * Layout caller test). */

    virtual bool breakLine() const;
        /* vendor @0x518040 (56 B): return ownLine() (the vtable +36
         * slot call). CTextLineBreak overrides → 1. */

    virtual int clearBehind() const;
        /* vendor @0x518078 (8 B): return 0. CTextLineBreak overrides
         * → its +24 field. */

    virtual bool noErase() const;
        /* vendor @0x518080 (8 B): return 0. CTextTable → 1. */

    virtual bool expandsHorizontally() const;
        /* vendor @0x518088 (8 B): return 0. CTextTable/CTextHorizontal
         * Line → 1. */

    virtual bool ownLine() const;
        /* vendor @0x518090 (56 B): return expandsHorizontally() (the
         * vtable +32 slot call). */

    bool placeInline() { return placement() == 0; }
        /* round 8eA — the vendor qrichtext_p.h:183-185: `enum
         * Placement { PlaceInline = 0, PlaceLeft, PlaceRight };` +
         * `bool placeInline() { return placement() == PlaceInline; }`
         * — the parse's custom-item checks (custom->ownLine() &&
         * custom->placeInline() + the inline-table leg). */

    virtual void resize(QPainter*, int);
        /* vendor @0x5180c8 (8 B): m_w16 = the arg (the delay-slot
         * store `sw a2,16(a0)`). CTextTable overrides @0x4f15cc. */

    virtual bool isTable() const;
        /* vendor @0x5180d0 (8 B): return 0. CTextTable → 1. */

    void ref() { m_flag4++; }   /* QShared::ref (Qt: QTextCustomItem : public QShared) */
    int m_flag4;  /* +4  — CTextTable's ctor writes **1** here FIRST
                  * (@0x4fcf74-78 `li v0,1; sw v0,4(a0)` — before the
                  * vptr store @0x4fcf8c). The MEANING IS PENDING: no
                  * read/write of [item+4] appears in any decoded
                  * function (registerFloatingItem/drawFloatingItems/
                  * adjustLM-RMargin/realize/resize/addCell all skip
                  * it); the other derived ctors are inlined in the
                  * parse family (not yet decoded). NOT QLayoutItem's
                  * `align` (qabstractlayout.h:93) — CTextCustomItem
                  * is NOT a QLayoutItem (different vtable; the CELL
                  * class is the QLayoutItem — next round). It exists
                  * to place the geometry quad at +8..+20 (the
                  * base's realize/resize prove +16 is a base member;
                  * the quad's +8 start proves a 4-B field at +4). */
    int m_x8;    /* +8  — x (drawFloatingItems → draw's x arg;
                  * adjustLMargin's x+w; adjustRMargin's width-x;
                  * CTextTable's ctor zeroes it @0x4fcf90) */
    int m_y12;   /* +12 — y (drawFloatingItems → draw's y arg; the
                  * margin gate's span start; the ctor zeroes it
                  * @0x4fcf94) */
    int m_w16;   /* +16 — w (realize → 0; resize → arg; adjustLMargin
                  * reads x+w; CTextTable's ctor sets **-1** @0x4fcf80
                  * `li v1,-1; sw v1,16(a0)` — the "unset/auto"
                  * sentinel) */
    int m_h20;   /* +20 — h (the margin gate's span: y..y+h; the ctor
                  * zeroes it @0x4fcf98) */
};

/* ---- the round-8cx layout verification: the +4 flag + the geometry
 * quad (x@+8/y@+12/w@+16/h@+20 — the base's realize/resize write +16;
 * drawFloatingItems reads +8/+12; the margin functions read all four;
 * CTextTable's ctor @0x4fcf78-98 initializes +4=1/+8=0/+12=0/+16=-1/
 * +20=0). C++98 negative-array checks (gcc 4.1.2 — no static_assert).
 * ---- */
typedef char crCTCIOff4Chk[(offsetof(CTextCustomItem, m_flag4) == 4) ? 1 : -1];
typedef char crCTCIOff8Chk[(offsetof(CTextCustomItem, m_x8) == 8) ? 1 : -1];
typedef char crCTCIOff12Chk[(offsetof(CTextCustomItem, m_y12) == 12) ? 1 : -1];
typedef char crCTCIOff16Chk[(offsetof(CTextCustomItem, m_w16) == 16) ? 1 : -1];
typedef char crCTCIOff20Chk[(offsetof(CTextCustomItem, m_h20) == 20) ? 1 : -1];

/* The text flow — the layout container (the floating-item family
 * adjustLMargin/adjustRMargin/registerFloatingItem/drawFloatingItems
 * IMPLEMENTED round 8cx; adjustFlow IMPLEMENTED round 8dc — the
 * "div-zero trap" SKIP decision CORRECTED: the `break 0x7` @0x4eff3c
 * is DEAD — the `blez a2` @0x4eff24 (m_x12 <= 0 → skip) makes
 * the div/break unreachable). The +16/+48 members are
 * the **QList<CTextCustomItem>** lists (PROVEN round 8bm: the ctor
 * runs QGList::QGList() (libqte 0x136440 — the runtime GOT probe) +
 * the vptr stores (_ZTV5QListI15CTextCustomItemE+8); initialize()
 * calls **QGList::clear()** (libqte 0x1371EC — the same probe) on
 * both; the dtor = ~QList()'s { clear(); } + ~QGList — EXACTLY the
 * QList<T> shape (qlist.h:46-72: the public ctor/dtor/clear
 * re-exposing the protected QGList ones; ~QList() { clear(); } @51,
 * clear() @72). sizeof(QList<CTextCustomItem>) = sizeof(QGList) =
 * 32 (verified). sizeof(CTextFlow) = 80 — the vendor's new(80)
 * @0x514e18. */
/* One CTextRichString array element — 16 B (decoded round 8by from
 * insert @0x4fa928; the array = m_array0 + i*16 with the 4-B capacity
 * header at m_array0-4 — 8bx/8cc). The vendor treats these as raw
 * 16-B blocks; the struct only NAMES the layout. */
struct CTextRichStringElement
{
    int m_x0;                     /* +0 — PENDING (copied verbatim by
                                   * insert's shift; never read decoded) */
    int m_ref4;                   /* +4 — the REFCOUNT/flags (insert:
                                   * `|= 0x3fffffff` @0x4fa9dc — a
                                   * shared/detached refcount; clear/
                                   * setLength-shrink do NOT touch it) */
    CTextCharFormat* m_format8;   /* +8 — the format handle = the
                                   * registerFormat result (8bz) */
    QStringData* m_text12;        /* +12 — the text (a QStringData*;
                                   * released with the inlined-~QString
                                   * pattern — clear/insert-replace/
                                   * setLength-shrink) */
};

/* Qt's QTextRichString::Item layout, for code transcribed from Qt
 * (2026-12-18): the same 16 bytes as CTextRichStringElement, with
 * +4 as Qt's `signed int width : 30; uint newline : 1;`. The
 * CTextRichString array is of these (m_array0). */
struct CTextRichStringItem
{
    CTextRichStringItem()
    : width(-1),newline(0),format(0)
    {
    };
    ~CTextRichStringItem() {
    };
    int base;
    signed int width : 30;
    uint newline : 1;
    CTextCharFormat* format;
    QString c;
};

/* The rich string — skeleton (full class = cluster round: ctor
 * (CTextFormatCollection*) @0x4efc64 (20 B — TRIVIAL: stores the
 * collection), dtor @0x4f7fc0 (28 B), operator= @0x4f7cd8 (744 B),
 * insert(int, QString const&, CTextCharFormat const&) @0x4fa928
 * (436 B), clear @0x4f7bb0 (296 B), setLength(int) @0x4f7674
 * (896 B), length()...). EMBEDDED at CTextParagraph+60 (16 B —
 * +60..75; the base ctor constructs it @0x50a978-0x50a984 with the
 * coll @+4). */
class CTextRichString
{
public:
    CTextRichString(CTextFormatCollection* coll);
        /* round 8dW — MOVED OUT-OF-LINE (the vendor T _ZN15CTextRich
         * StringC1EP21CTextFormatCollection — the source qrichtext
         * .cpp:1720 out-of-line — the body unchanged, in the cpp). */
        /* vendor @0x4efc64 (20 B) — CTextRichString::CTextRichString
         * (CTextFormatCollection*) — FULLY DECODED (round 8bw — CORRECTS
         * 8bn): `sw a1,12(a0)` @0x4efc64 stores the collection at
         * **+12** (NOT +0 — the 8bn "trivial coll store @+0" model was
         * WRONG); `sw zero,4/0/8(a0)` @0x4efc68-74 zeroes +0/+4/+8. The
         * caller (the CTextParagraph 4-arg ctor @0x50a978) passes
         * a1 = [this+4] = the m_dict4 collection. */
    ~CTextRichString();
        /* round 8dW — MOVED OUT-OF-LINE (the vendor T D1 — the source
         * qrichtext.cpp:1728 = clear() — the body unchanged). */
        /* vendor @0x4f7fc0 (28 B) — FULLY DECODED (round 8cc): a TAIL
         * CALL to clear() (@0x4f7fcc `lw t9,-22136(gp)` — the slot
         * annotated _ZN15CTextRichString5clearEv; `jr t9`). The
         * skeleton dtor = {clear();} — equivalent. */
    void clear();
        /* vendor @0x4f7bb0 (296 B) — IMPLEMENTED (round 8cc; the decode
         * in crichtext.cpp). Two release phases + the free:
         *  1. for i in [0, m_len8): m_coll->unregisterFormat(
         *     *element[i].m_format8) — NO null check (the vendor
         *     @0x4f7bf0 passes [elem+8] verbatim);
         *  2. for the WHOLE CAPACITY (backwards, elem = m_array0 +
         *     i*16, i from cap-1 down to 0): the inlined ~QString
         *     release of element[i].m_text12 (deref; if the data ==
         *     QString::shared_null → shared_null = 0; deleteSelf);
         *  3. operator delete[](m_array0 - 4) (the alloc with the 4-B
         *     capacity header @m_array0-4 — the grow's `v1 = alloc+4`,
         *     `sw s3,-4(v1)` @0x4f7734); then m_cap4 = 0, m_array0 = 0,
         *     m_len8 = 0 (+12 m_coll KEPT — not owned).
         * The same release idiom repeats in setLength's SHRINK path
         * @0x4f78ac-0x4f7930 (the truncated elements' texts). */
    void setLength(int length);
        /* vendor @0x4f7674 (896 B) — IMPLEMENTED (round 8cd; the decode
         * in crichtext.cpp):
         *  - EARLY EXIT (cap >= length): m_len8 = length; return
         *    (@0x4f76b0-6f4 — the arg is saved at 76(sp) in the blez
         *    delay slot @0x4f76c0 and reloaded @0x4f76f8).
         *  - GROW: newCap = max(length*2, **40**) (`sll s3,v0,0x1` +
         *    `slti v0,s3,40` → `li s3,40` @0x4f7934-7938); m_cap4 =
         *    newCap (@0x4f7718 — BEFORE the alloc); alloc =
         *    operator new[](newCap*16+4) (_Znaj @0x4f7710); header
         *    [alloc+0] = newCap (@0x4f7734); m_array0 = alloc+4.
         *  - INIT loop (newCap-1 iterations — elements 0..newCap-2; the
         *    LAST element newCap-1 is left UNINITIALIZED — benign: the
         *    vendor never reads/writes it): flags = (garbage|
         *    0x3fffffff)&0xbfffffff (@0x4f7788-798); +8 = 0 (the delay
         *    slot @0x4f77a0); +12 = shared_null with ref++ (the
         *    makeSharedNull fallback @0x4f77a4-7b0 when shared_null == 0
         *    — reached via a default-constructed QString, qstring.h:645).
         *  - COPY loop (i < the OLD m_len8): +0 copied; +4 = the
         *    TWO-STAGE flags merge (the first store @0x4f7834 is DEAD —
         *    overwritten @0x4f784c: final = (old & 0x40000000) |
         *    (old & 0x3fffffff)); +8 = the old format VERBATIM (no
         *    registerFormat refcount); +12 via QString::operator=
         *    (_ZN7QStringaSERKS_ @0x4f7854 — replaces the init's
         *    shared_null, releasing it).
         *  - OLD-ARRAY RELEASE (if m_array0 != 0): the whole OLD
         *    capacity backwards — the inlined-~QString text release +
         *    operator delete[](old m_array0 - 4) (@0x4f7880-4f7914).
         *  - m_len8 = length (@0x4f7920); m_array0 = the new alloc+4
         *    (@0x4f7928). */
    CTextRichString& operator=(const CTextRichString& src);
        /* vendor @0x4f7cd8 (744 B, _ZN15CTextRichStringaSERKS_) —
         * IMPLEMENTED (round 8ce; the decode in crichtext.cpp):
         * clear() (@0x4f7d14) + **m_coll = src.m_coll** (@0x4f7d34 —
         * the collection ptr is COPIED — shared, not owned) + m_len8 =
         * src.m_len8 (@0x4f7d38) + a fresh alloc of EXACTLY src.m_len8
         * elements (@0x4f7d80-7d98 — NO *2, NO min-40 — unlike
         * setLength's grow) + the same init loop (newCap-1 iterations —
         * the last element uninitialized) + the copy loop with the
         * per-element **format refcount++** (@0x4f7ee4-f8 — the
         * setLength grow has NO such increment: a PROVEN divergence) +
         * the text via QString::operator= (@0x4f7ec4). The vendor's
         * SRC-array release walk (@0x4f7f18-0x4f7f94) is **UNREACHABLE
         * DEAD CODE** (no branch targets it; the copy loop exits via
         * `b` @0x4f7f10 to the epilogue) — the src array's texts are
         * NEVER released (a leak; reproduced literally). Returns this
         * (@0x4f7f0c move v0,s4). */
    void insert(int position, const QString& text,
                const CTextCharFormat& format);
    /* ---- round 8eA: the parse-needed accessors (the vendor
     * qrichtext_p.h:713-720 — INLINE: append = insert(length(), c,
     * fmt); isEmpty = len == 0; length = the len member) ---- */
    int length() const { return m_len8; }
    bool isEmpty() const { return m_len8 == 0; }
    void append(const QString& c, const CTextCharFormat& fmt)
    { insert(m_len8, c, fmt); }
    /* ---- round 8dD: the item readers (the vendor qrichtext_p.h:
     * 750-767 + 743-746 — INLINE: charAt = items[index].c, formatAt
     * = items[index].format, haveSameFormat = the format-pointer
     * equality; the element +12 slot = the QString OBJECT (insert's
     * `*(QString*)(e+12) = text` pattern — the m_text12 "QStringData*"
     * view reads the same 4 bytes) + **widthAt** = the skeleton
     * helper for the vendor's items[i].width — the 30-BIT SIGNED
     * bitfield (Item {base@0, width:30 @bits 0-29, newline:1 @bit 30,
     * format@8, c@12} — qrichtext_p.h:239-250; the extraction
     * (word << 2) >> 2 ≡ the 8ch insert's shift-copy bit math) ---- */
    QString charAt(int index) const
    { return *(QString*)((char*)m_array0 + index*16 + 12); }
    CTextCharFormat* formatAt(int index) const
    { return ((CTextRichStringElement*)((char*)m_array0 + index*16))->m_format8; }
    bool haveSameFormat(int index1, int index2) const
    { return formatAt(index1) == formatAt(index2); }
    int widthAt(int index) const
    { return (((CTextRichStringElement*)((char*)m_array0 + index*16))->m_ref4 << 2) >> 2; }
        /* vendor @0x4fa928 (436 B, _ZN15CTextRichString6insertEiRK7
         * QStringRK15CTextCharFormat) — IMPLEMENTED (round 8ch; the
         * decode in crichtext.cpp):
         *  1. handle = m_coll->registerFormat(format) (@0x4fa968-78 —
         *     BEFORE the setLength; a1 = the format arg a3);
         *  2. if (position >= m_len8) setLength(position+1)
         *     (@0x4fa988-0x4fa9a4 — the `slt` + the delay-slot
         *     m_len8+1) else setLength(m_len8+1) (@0x4faa1c-28) + the
         *     SHIFT loop: elements [position..len-2] move UP to
         *     [position+1..len-1] (dst = m_array0 + (len-1)*16 down;
         *     the +0 copy + the TWO-STAGE flags merge — final = (dst &
         *     0x80000000) | (src & 0x7fffffff) — the +8 format VERBATIM
         *     (NO refcount++, unlike operator='s copy!) + the +12 text
         *     via QString::operator=; the loop guard `position < s1`
         *     pre-checked @0x4faa38 + re-checked @0x4faac4);
         *  3. element[position]: +12 text = text (operator= @0x4fa9b8-
         *     7c4 — releases the old); +4 |= 0x3fffffff (@0x4fa9d4-7e4
         *     — OR ONLY, no mask); +8 = handle (@0x4fa9e8). +0 (m_x0)
         *     UNTOUCHED. Returns void. */
     CTextRichStringItem* m_array0;   /* Qt's items (was int) */                   /* +0 — the ELEMENT-ARRAY allocation
                                     * pointer (zeroed by the ctor
                                     * @0x4efc6c; setLength's GROW stores
                                     * alloc+4 @0x4f7928 `sw v0,0(s5)` —
                                     * the 8bx note's "0x4f78c4" was the
                                     * shrink walk's REFCOUNT store, not
                                     * this). The alloc =
                                     * `operator new[](capacity*16 + 4)`
                                     * (_Znaj @0x4f7710): a 4-BYTE
                                     * CAPACITY HEADER at alloc+0
                                     * (`sw s3,-4(v1)` @0x4f7734) + the
                                     * 16-BYTE ELEMENTS at alloc+4
                                     * (`sll a0,s3,0x4` @0x4f7714 — 16
                                     * B/element; m_array0 = alloc+4). */
    int m_cap4;                     /* +4 — the CAPACITY (element count).
                                     * setLength: `lw v0,4(a0)` + `slt
                                     * v0,v0,len` @0x4f76b0-6b8 (grow when
                                     * capacity < length); the grow sets
                                     * capacity = length*2 (`sll s3,v0,0x1`
                                     * @0x4f7700 + `sw s3,4(s5)` @0x4f7718).
                                     * Zeroed by the ctor @0x4efc68. */
    int m_len8;                     /* +8 — the LENGTH (setLength's arg:
                                     * `sw a1,8(a0)` @0x4f76c4 / `sw v1,8
                                     * (s5)` @0x4f7920 — PROVEN 8bw; zeroed
                                     * by the ctor @0x4efc74). The formatter's
                                     * atEnd/pastEnd read [rt+68] =
                                     * m_rich60+8 = THIS (the CRichText +68;
                                     * m_rich60 spans +60..75). */
    CTextFormatCollection* m_coll;  /* +12 — the collection (the ctor's
                                     * arg @0x4efc64 `sw a1,12(a0)` —
                                     * CORRECTS 8bn's m_coll@0) */
};
/* setLength(int) @0x4f7674 (896 B) — the resize (investigated 8bx,
 * STUB): if (m_cap4 >= length) { m_len8 = length; return } else GROW —
 * newCap = length*2; alloc = new(newCap*16 + 4) (the 4-B capacity header
 * + the 16-B elements); [alloc+0] = newCap; copy the old elements; the
 * old alloc → operator delete[] (_ZdaPv); m_array0 = alloc; m_cap4 =
 * newCap; m_len8 = length.
 *
 * The ELEMENT (16 B each — decoded round 8by from insert @0x4fa928):
 *   +4  = the REFCOUNT/flags (`|= 0x3fffffff` @0x4fa9dc; the shift
 *        path manipulates with 0x3fffffff/0xbfffffff/0xc000/0x40000000
 *        masks — a shared/detached refcount);
 *   +8  = the FORMAT — a CTextCharFormat* = the result of
 *        CTextFormatCollection::registerFormat(format) (`sw s7,8(s0)`
 *        @0x4fa9e8 — registerFormat @0x4fa6f8, 560 B);
 *   +12 = the TEXT — a QStringData* (the OLD one → QStringData::
 *        deleteSelf @0x4fa9c0 on replace; clear's deleteSelf walk);
 *   +0  = pending (copied verbatim by the shift).
 * So CTextRichString = an ARRAY of formatted text-runs {text, format},
 * NOT a plain string.
 *
 * insert(int position, QString const& text, CTextCharFormat const&
 * format) @0x4fa928 (436 B) — investigated (STUB; needs registerFormat):
 *   1. coll->registerFormat(format) → the format handle (s7);
 *   2. if (position >= m_len8): setLength(position+1) (grow to fit);
 *      else: setLength(m_len8+1) (grow by 1) + SHIFT the elements
 *      [position..len) up by one (the 16-B copy with the refcount
 *      mask dance @0x4faa2c+);
 *   3. element[position]: deleteSelf(old text@+12); +4 |= 0x3fffffff;
 *      +8 = the format handle (the new text store pending confirmation).
 * clear @0x4f7bb0 (296 B): per element unregisterFormat(coll, format@+8)
 * + QStringData::deleteSelf(text@+12) + operator delete[] the array,
 * then zero +0/+4/+8. */

class CTextFlow
{
public:
    CTextFlow();
        /* round 8dW — MOVED OUT-OF-LINE (the vendor T _ZN9CTextFlow
         * C1Ev — the source qrichtext.cpp:2730 — the body unchanged;
         * the machine's 244 B = the two QList member ctors (the
         * QGList::QGList stub calls) + the field inits — the
         * skeleton's implicit member ctors ≡). */
        /* vendor @0x4f3020 (244 B): the two QList ctors (QGList()
         * + the vptr stores @0x4f3058-0x4f3080) + [this+0/4/8/12] = 0
         * (@0x4f3084-0x4f3090). */
    ~CTextFlow();
        /* round 8dW — MOVED OUT-OF-LINE (the vendor T D1Ev — the
         * source's empty body — the machine's 308 B = the two QList
         * member dtors — the skeleton's implicit member dtors ≡). */
        /* vendor @0x4f2db8 (308 B): per list (+48 first, then +16 —
         * the tail @0x4f2e5c): the vptr switch + QGList::clear() +
         * QGList::~QGList (D2) = exactly ~QList() { clear(); } +
         * the base dtor. The member destructors cover it. */
    void initialize(int width);
        /* vendor @0x4efff8 (84 B): [this+0] = width, [this+4] = 0,
         * [this+8] = 0 (@0x4f001c-0x4f0024), then **QGList::clear()**
         * on both lists (+16 @0x4f0028, +48 @0x4f0038 — the tail
         * jump) — "re-init = width + clear both custom-item lists"
         * (the 8ba "constructing sub-objects" reading was WRONG —
         * the slots resolve to QGList::clear(), 8bm). */
    void adjustFlow(int& y, int limit, int diff, bool b = true);   /* Qt: pages = TRUE */
        /* vendor @0x4efef8 (172 B, _ZN9CTextFlow10adjustFlowERiiib =
         * (int&, int, int, bool)) — IMPLEMENTED (round 8dc; the full
         * decode in crichtext.cpp). The y-grid snap + the x4/x8
         * accumulation: t1 = diff (the entry delay-slot move @0x4f000c);
         * if (m_x4 < limit) m_x4 = limit (@0x4f0010); if (b && m_x12 >
         * 0): rem = y % m_x12 (the div+mfhi @0x4eff38-40 — the
         * div-zero `break 0x7` @0x4eff3c DEAD — the blez guard);
         * rem < 3 → y = (y %rem) + 2 (@0x4eff98); else if (m_x12
         * − 2 < t1 + rem) → y = (m_x12 − rem) + (y + 2)
         * (@0x4eff60-68); then m_x8 = max(m_x8, t1 + y) (@0x4f0078-8c).
         * The caller gotoNextLine @0x4f2588 passes (&yQuery84, [f+44],
         * s3, TRUE) on the margin-collapse path. */

    int adjustLMargin(int y, int margin, int extra);
        /* vendor @0x4f0448 (216 B, _ZN9CTextFlow13adjustLMarginEiii) —
         * IMPLEMENTED (round 8cx; the bodies in crichtext.cpp). The
         * LEFT-margin fixpoint input: walks **m_items16** (the
         * left-placed floating items — registerFloatingItem routes
         * placement==0 here), gating each on the VERTICAL span
         * (m_y12 <= y < m_y12+m_h20), and accumulates
         * margin = max(margin, m_x8 + m_w16 + extra) — the widest
         * (item right edge + extra gap) wins. The vendor walks via the
         * UNTYPED QGList::first()/next() stubs (-20568/-25348(gp));
         * the skeleton uses the typed QList<T> wrappers (qlist.h:88-91
         * — identical casts). The caller adjustHorizontalMargins
         * @0x4f0520 passes (y = [f+84]+s1, margin = [f+68], extra =
         * (int)((double)[f+96]*4.0)). */
    int adjustRMargin(int y, int margin, int extra);
        /* vendor @0x4f0364 (228 B, _ZN9CTextFlow13adjustRMarginEiii) —
         * IMPLEMENTED (round 8cx). The MIRROR: walks **m_items48**
         * (the right-placed items), the same y-span gate, accumulating
         * margin = max(margin, m_width0 - m_x8 - extra) — for a
         * right-placed item only its LEFT edge matters (the item runs
         * to the page edge); extra SUBTRACTS (vs adjustLMargin's
         * add). */
    void registerFloatingItem(CTextCustomItem* item, bool right);
        /* vendor @0x4f0b8c (168 B, _ZN9CTextFlow20registerFloatingItem
         * EP15CTextCustomItemb) — IMPLEMENTED (round 8cx). The
         * registration: `and a2,a2,0xff` (the bool ABI hygiene) → if
         * (right) dedupe+append to **m_items48**, else **m_items16**
         * (QGList::contains -22896(gp) then append -25588(gp); the
         * contains-false path TAILS append @0x4f0c2c). The SOLE caller
         * makeLineLayout @0x4fff10 passes **(item->placement() == 2)**
         * (the vtable+16 placement call @0x4ffef8 + `xori v0,v0,2`
         * @0x4fff04 + `sltiu a2,v0,1` @0x4fff1c) — placement 2 =
         * RIGHT. */
    void drawFloatingItems(QPainter* p, int i2, int i3, int i4, int i5,
                           int i6, int i7, QRegion& r, QColorGroup const& cg,
                           CTextOptions const& opts);
        /* vendor @0x4f01bc (424 B, _ZN9CTextFlow17drawFloatingItems
         * EP8QPainteriiiiiiR7QRegionRK11QColorGroupRK12CTextOptions) —
         * IMPLEMENTED (round 8cx). TWO passes (m_items16 @0x4f01f8
         * first, then m_items48 @0x4f02b0 — s0 = this+48), each: for
         * every item, the vtable +8 slot = **draw** (@0x4f0274
         * `lw t9,8(v0)`), called as draw(p, item->m_x8, item->m_y12,
         * i2, i3, i4, i5, i6, r, cg, opts) — the item's OWN x/y become
         * draw's first two ints (@0x4f0248-4c), the six forwarded args
         * follow (the outgoing stack 16..36(sp) = v1/s8/s7/s6/s5/s4
         * @0x4f0250-68; the refs at 40/44/48 = s3/s2/s1). The callers:
         * CRichText::draw @0x50e4bc + CTextEdit::drawContentsOffset
         * @0x4ecafc. */
    int  m_width0;   /* +0  — the width (initialize's arg; adjustRMargin
                      * reads it — the page width) */
    int  m_x4;       /* +4  — 0 after initialize */
    int  m_x8;       /* +8  — 0 after initialize */
    int  m_x12;      /* +12 — the ctor zeroes it; initialize leaves it */
    QList<CTextCustomItem> m_items16; /* +16 */
    QList<CTextCustomItem> m_items48; /* +48 */
};                                   /* sizeof == 80 == the vendor's new(80) */

/* The paragraph — full class = cluster round (init 1644 B, the ctors
 * 1004/640 B). The skeleton models the proven offsets:
 *   +4   the QDict<CTextCharFormat>* (setText's teardown deletes it
 *        explicitly AFTER ~CRichText — so neither destructor owns it)
 *   +76  the QStyleSheetItem* (the base ctor's item arg — PROVEN: the
 *        6-arg CRichText ctor copies [this+76] → +132 @0x51766c/0x517680
 *        and drives the item setters through +132)
 *   +80  the QMap<QString,QString> attribute map (createRichText
 *        copies it — the QShared ref++ on the QMapPrivate — and walks
 *        its QMapNode tree: left@+0/right@+4, key@+20, the QString
 *        data@+16; qmap.h:47-79 + the QShared count@0)
 *   +120 the CTextFlow* (flow() @0x4efc44 = `lw v0,120(a0); jr ra`)
 *   +128 the QString context (the 6-arg ctor: [this+128] = shared_null
 *        .d ref++ then operator=(context) @0x517668-0x517690)
 *   +132 the QStyleSheetItem* (the +76 copy — the setters' receiver)
 *   +136 the QStyleSheet* (the 6-arg ctor: ss ?: defaultSheet; ZEROED
 *        after init @0x517848)
 *   +140 the QMimeSourceFactory* (factory ?: defaultFactory; ZEROED
 *        after init @0x51784c)
 *   +148 the byte flag = 1 (the 6-arg ctor @0x51782c `sb v0,148`)
 * sizeof padded so sizeof(CRichText) = 156 (the vendor's new(156)). */
class CTextParagraph
{
public:
    CTextParagraph(CTextParagraph* parent, CTextFormatCollection* coll,
                   const CTextCharFormat& fmt, const QStyleSheetItem* item);
        /* vendor @0x50a918 (1004 B) — FULLY DECODED (round 8bn),
         * call-flow-level (the cpp documents the sequence):
         * [this+0] = parent; [this+4] = coll; CTextCharFormat copy
         * ctor → +8; CTextRichString(this+60, coll); [this+76] =
         * item; the +80 map default-ctor (inline new(12)+new(24)+
         * shared_null — the member's automatic construction is
         * identical); CTextParagraph::init() @0x50aa2c. The EH
         * cleanup region @0x50aaa4-0x50acd0 (the dtor cluster —
         * unreachable in the normal flow) NOT reproduced. */
    CTextParagraph(CTextParagraph* parent, CTextFormatCollection* coll,
                   const CTextCharFormat& fmt, const QStyleSheetItem* item,
                   const QMap<QString, QString>& attr);
        /* vendor @0x50b370 (640 B) — the 5-arg variant (+ the QMap
         * attribute map → the +80 member) used by the dead 9-arg
         * CRichText ctor. SKELETON stub. */
    ~CTextParagraph();
        /* round 8dW — MOVED OUT-OF-LINE + **THE CHILD LOOP
         * IMPLEMENTED** (the machine's D1 @0x502a94 leg 1: while
         * (child) { next = child->next; child = next; ~D1(child);
         * operator delete(child) } — the RECURSIVE tree teardown —
         * **the 8bt "no children exist anyway (parse is a stub)"
         * note OBSOLETE — parse IS implemented (the children heap
         * @994/1043/1083/1098 — the DisplayNone deletes @1157 happen
         * BEFORE the linking → NO double-free — verified)** — legs
         * 2/3/5 (m_attr80/m_rich60/m_context128) = the automatic
         * member dtors ≡; leg 4 (fmt+8 — OPAQUE m_opaque8[52]) —
         * the documented gap; the ~CRichText flow(+120)/[+132] legs —
         * **RESOLVED (8dX: the 8bp dtor @797 ALREADY HAD them — the
         * 8dW "PENDING" note was a head-truncated-grep ERROR —
         * delete(m_item76) ≡ delete(m_item132) — the SAME pointer
         * (m_item132 = m_item76 in both ctors) — the ownership PROVEN:
         * the 6-arg's crNewDefaultItem() / the 9-arg's new
         * QStyleSheetItem(*basestyle) → the owned new item; the flow:
         * the root's parent0 = 0 → the @627 borrow skipped → the @860
         * new → owned ✓).**
         * the vendor's real dtors (944 B x2 @0x502a94 D1 /0x502e44
         * D2) — round 8bt INVESTIGATION (the teardown IDENTIFIED; the
         * full control flow PENDING — it is ambiguous + the skeleton
         * can't reproduce the opaque legs):
         *   D1 == D2 — IDENTICAL (the same instructions from the
         *   entry; the compiler emitted both for the non-polymorphic
         *   class — a vendor build artifact). NON-VIRTUAL (8bn): NO
         *   _ZTV14CTextParagraph/_ZTV9CRichText/_ZTV9CTextFlow in the
         *   dynsym; the base ctor stores the parent at +0 (@0x50a95c);
         *   every call site is direct.
         *   The teardown (D2 @0x502e44):
         *     1. the [this+84] child teardown — a LOOP
         *        (@0x502e70-0x502eb4 — D1's @0x502ac0-0x502b04 is the
         *        same: s0 = [this+84] = the FIRST CHILD (8ci); while
         *        (s0) { v0 = [s0+92] = the NEXT sibling; [this+84] = v0
         *        (unlink); ~CTextParagraph D1(s0) (the RECURSIVE child
         *        dtor, the -30716(gp) slot) + operator delete(s0)
         *        (@0x502aec — the D0 equivalent inlined); s0 = [this+84]
         *        → loop }) — walks the firstChild's sibling chain = ALL
         *        direct children; the paragraph TREE teardown.
         *     2. QMapPrivate<QString,QString>::clear (@0x502ee4 —
         *        the m_attr80 +80 map) + the node deletes.
         *     3. ~CTextRichString D1 (@0x502fd8 — the m_rich60 +60).
         *     4. ~CTextCharFormat D1 (@0x502ff0 — the +8 fmt — OPAQUE
         *        in the skeleton: m_opaque8[52], NOT a typed member).
         *     5. QStringData::deleteSelf (@0x502f48/0x502f90 — the
         *        m_context128 +128 QString) + the operator deletes.
         *   The teardown sequence appears TWICE in the 944 B (the
         *   @0x502ec0-0x502ff0 + @0x503018-0x503160 legs) — the exact
         *   reason (two paths / EH pad / the D1-D2 merge) PENDING.
         * OWNERSHIP (proven by what the dtor does NOT touch):
         *   ~CTextParagraph destroys fmt(+8)/m_rich60(+60)/m_attr80
         *   (+80)/m_context128(+128) + the [this+84] children; it does
         *   NOT touch the flow(+120) / item(+76) — those are ~CRichText's
         *   (8bp: ~CRichText D1 deletes them then tails D2 here) — nor
         *   the dict4(+4) collection — setText's teardown owns it.
         * The skeleton's empty dtor is the practical max: the TYPED
         * members (m_rich60/m_attr80/m_context128) auto-destroy
         * (== legs 2/3/5); the fmt(+8) + [this+84] children are OPAQUE
         * (legs 1/4) — and no children exist anyway (parse is a stub).
         * No behavior change; the gate is unaffected. */

    void init();
        /* vendor @0x50a2ac (1644 B) — the FIELD initializer (called
         * by the base ctor @0x50aa2c — initializes the +84/+88/+92
         * list pointers, the +100 height, the +120 flow, ...).
         * Cluster-dependent STUB. */

    void invalidateLayout();
        /* vendor @0x4ef954 (104 B) — cluster-dependent stub. */
    CTextFlow* flow() const;
        /* vendor @0x4efc44 (12 B): return [this+120]. ROUND 8dW —
         * MOVED OUT-OF-LINE (the vendor T _ZNK14CTextParagraph4flow
         * Ev — the source qrichtext_p.h:323 declares + the cpp
         * defines — the 8?? inline form emitted no symbol). */

    inline int alignment() const
    {   /* Qt's inline (2026-12-18): no parent → AlignLeft (1); ours
         * returned -1. The vendor's out-of-line copy @0x5184fc is GCC's
         * recursive-inline expansion. */
        if (m_align116 != QStyleSheetItem::Undefined)
            return m_align116;
        if (m_item76->alignment() != QStyleSheetItem::Undefined)
            return m_item76->alignment();
        return m_parent0 ? m_parent0->alignment() : (int)QStyleSheetItem::AlignLeft;
    }
        /* vendor @0x5184fc (636 B, const) — IMPLEMENTED (round 8ck;
         * the decode in crichtext.cpp): the effective alignment —
         * m_align116 if != -1 (@0x51851c-24); else m_item76->
         * alignment() if != -1 (@0x518544-58); else the +0 parent
         * chain (the same two checks per ancestor — the vendor UNROLLS
         * 10 levels @0x51857c-0x518754 + TAIL-self-recurses
         * alignment(parent) @0x51876c for deeper chains); else -1
         * (@0x51852c/0x518584). */

    int labelMargin() const;

    int margin(QStyleSheetItem::Margin m) const
        /* round 8dD — the vendor qrichtext_p.h:325-330 inline:
         * style->margin(m) != Undefined ? style->margin(m) : 0 —
         * drawLine's label-margin walk (it->margin(MarginLeft)) */
    {
	if (m_item76->margin(m) != QStyleSheetItem::Undefined)
	    return m_item76->margin(m);
	return 0;
    }

    /* ---- round 8dE: the list-style trio (the drawLabel deps — the
     * vendor sources qrichtext_p.h:310-313 + qrichtext.cpp:1563-1602;
     * the machines: listStyle @0x50b8e4 (1852 B — the QMap::
     * operator[] on the TEMPORARY map confirmed @0x50b94c) +
     * numberOfSubParagraph @0x50b5f0 (756 B)) ---- */
    inline QMap<QString, QString> attributes()  const
    {
	return m_attr80;
    }
        /* the vendor qrichtext_p.h:310-313 — RETURNS BY VALUE (the
         * temporary absorbs listStyle's operator[] insert-if-missing
         * — the real map untouched; the machine's a0 = sp+28
         * temporary ✓) */

    QStyleSheetItem::ListStyle listStyle();
        /* vendor @0x50b8e4 (1852 B) — round 8dE, IMPLEMENTED (the
         * source qrichtext.cpp:1563-1587 in the cpp — the
         * attributes()["type"] gate + the "1"/"a"/"A" exact + the
         * lower()'d square/disc/circle + the style->listStyle()
         * fallback ×2) */

    int numberOfSubParagraph(CTextParagraph* subparagraph, bool onlyListItems);
        /* vendor @0x50b5f0 (756 B) — round 8dE, IMPLEMENTED (the
         * source qrichtext.cpp:1589-1602 in the cpp — the child walk
         * counting the list items (or all) up to subparagraph, with
         * the attributes_["start"] initial value) */
        /* vendor @0x4f7ff8 (508 B, const) — IMPLEMENTED (round 8cl;
         * the decode in crichtext.cpp): the LIST-LABEL margin — 0
         * unless m_item76->displayMode() == DisplayListItem(2)
         * (qstylesheet.h:68-73); else the width of the placeholder
         * label "123. " (str@5d070c) in the paragraph FORMAT's font
         * (QFontMetrics::width — qfontmetrics.h:71). The font read is
         * the RAW this+16 (= the fmt member @+8's font @+8 — 8cf; the
         * skeleton's m_opaque8[52] is opaque/unconstructed — the raw
         * read mirrors the vendor's memory model). */

    inline int totalLabelMargin() const
    {   /* Qt's inline (2026-12-18) */
        int tlm = m_parent0 ? m_parent0->totalLabelMargin() : 0;
        tlm += labelMargin();
        return tlm;
    }
        /* vendor @0x519688 (528 B, const) — IMPLEMENTED (round 8cm;
         * the decode in crichtext.cpp): **labelMargin(this) + the sum
         * of labelMargin over the WHOLE +0 parent chain** (the list
         * label indent accumulated over all nesting levels). The
         * vendor UNROLLS 8 parent levels (@0x5196c8-0x519740 — s2..s0
         * = P1..P8) + TAIL-recurses totalLabelMargin([s0+0] = P9) for
         * longer chains (@0x519758-6c; the delay-slot `move s8,zero`
         * @0x519754 init s8 on both paths) + accumulates labelMargin
         * per level (@0x519770-0x519838 — the null exits @0x519878-94
         * jump into the accumulation with s0 = 0). The skeleton: the
         * equivalent while-loop. */

    inline int totalMargin(QStyleSheetItem::Margin m) const
    {   /* Qt's inline (2026-12-18) */
        int tm = m_parent0 ? m_parent0->totalMargin(m) : 0;
        if (m_item76->margin(m) != QStyleSheetItem::Undefined)
            tm += m_item76->margin(m);
        return tm;
    }
        /* vendor @0x518bc4 (940 B, const) — IMPLEMENTED (round 8co;
         * the decode in crichtext.cpp): **the sum of item->margin(m)
         * over this + the WHOLE +0 parent chain** (the Margin-
         * parameterized totalLabelMargin); the -1 (UNSET) margins
         * contribute 0. The vendor UNROLLS 8 parent levels
         * (@0x518c04-0x518c84 — s3..s1 = P1..P8) + TAIL-recurses
         * totalMargin([P8+0] = P9, m) for deeper chains
         * (@0x518c94-0x518ca8 — the result seeds the 24(sp)
         * accumulator) + accumulates margin per level (the `beq v0,-1`
         * skip @0x518cbc-7cc4 etc.); **this is added LAST** (@0x518eac
         * — the 72(sp) reload). The null exits @0x518f28-0x518f6c jump
         * into the accumulation with the accumulator = 0. The skeleton:
         * the equivalent while-loop (the sum is commutative). */

    inline int bottomMargin() const
    {   /* Qt's inline (2026-12-18) */
        int m = margin(QStyleSheetItem::MarginBottom);
        if (!m_nextSibling92 && m_parent0)
            m += m_parent0->bottomMargin();
        return m;
    }
        /* vendor @0x4edfbc (1100 B, const) — IMPLEMENTED (round 8dd
         * — the full trace COMPLETES 8cn's stub; the body in
         * crichtext.cpp). The source-level semantics (the vendor's
         * 18-level UNROLLED parent-chain walk + the TAIL-self-recursion
         * bottomMargin([s0+0]) @0x4ee3ec = the compiler's unroll of
         * the loop):
         *   s1 = own margin(MarginBottom=3), -1 (UNSET) → 0;
         *   if (own has a nextSibling) return s1;
         *   for each ancestor up the +0 parent chain:
         *       s2 = the ancestor's margin(MarginBottom=3), -1 → 0;
         *       if (the ancestor has a nextSibling):
         *           s1 += s2; return s1;      (the accumulate-and-stop
         *               @0x4ee0dc-0x4ee0e0)
         *       else: skip it, climb          (the LAST-child skip)
         *   return s1.
         * The 8cn HYPOTHESIS REFINED: the walk STOPS at the first
         * ancestor WITH a nextSibling (adding its margin); last-child
         * ancestors contribute NOTHING. The Margin enum (qstylesheet.h
         * :117-125): MarginLeft=0, MarginRight=1, MarginTop=2,
         * **MarginBottom=3**, MarginAll=4, MarginVertical=5,
         * MarginHorizontal=6. The callers: gotoNextLine @0x4f2814/
         * 0x4f27d8 (the 8dc margin-collapse legs). */
    inline int topMargin() const
    {   /* Qt's inline (2026-12-18): the parent's margin only for the
         * first child (no prev, +88 — ours tested +92, the next) */
        int m = margin(QStyleSheetItem::MarginTop);
        if (!m_prevSibling88 && m_parent0)
            m += m_parent0->topMargin();
        return m;
    }
        /* vendor @0x518778 (1100 B, const) — IMPLEMENTED (round 8dd
         * — the bottomMargin MIRROR CONFIRMED: the same 18 margin()
         * call sites, ALL `li a1,2` (MarginTop=2), the same
         * sibling-branching + accumulate-and-stop/last-child-skip
         * pattern, the TAIL-self-recursion topMargin([s0+0])
         * @0x518ba8). The caller: gotoNextLine @0x4f27d8. */

    /* ---- the document-order navigation (round 8ca — control flow
     * DECODED; the +84/+88/+92 tree-link semantics RESOLVED round 8ci:
     * +0 = parent, +84 = firstChild, +88 = prevSibling, +92 =
     * nextSibling — see the field comments; nextInDocument = the
     * inorder SUCCESSOR, prevInDocument = the inorder PREDECESSOR,
     * lastChild = the deepest last descendant. IMPLEMENTED round 8cj
     * — unused in the gate (parse is a stub)) ---- */
    CTextParagraph* lastChild() const;
        /* vendor @0x4efbf0 (84 B, const): a0 = [this+84]; if (a0 == 0)
         * return this; while ([a0+92] != 0) a0 = [a0+92]; return
         * lastChild(a0) — the TAIL recursion (@0x4efc2c/-29036(gp) =
         * lastChild itself). Descends the +92 chain then recurses into
         * a0's subtree. */
    CTextParagraph* nextInDocument() const;
        /* vendor @0x4ef9bc (96 B, const): v0 = [this+92]; if (v0 != 0)
         * { while ([v0+84] != 0) v0 = [v0+84]; return v0; } (@0x4ef9e4
         * descends the +84 chain); else if ([this+0] the parent) return
         * nextInDocument(parent) — the TAIL recursion (@0x4efa0c/-28228
         * (gp) = nextInDocument); else return 0. */
    CTextParagraph* prevInDocument() const;
        /* vendor @0x4efa1c (128 B, const): v0 = [this+88]; if (v0 == 0)
         * → the parent path; else v1 = [v0+84]; if (v1 == 0) return v0;
         * the loop (@0x4efa48-64) descends the +92/+84 chains; the
         * parent path (@0x4efa74): if ([this+0]) return
         * prevInDocument(parent) (tail, -23264(gp)); else return v0. */

    CTextParagraph* m_parent0;         /* +0 — the parent (the first
                                        * arg — PROVEN round 8bn: the
                                        * base ctor stores a1 at +0
                                        * @0x50a95c; prevInDocument
                                        * falls back to [this+0]
                                        * @0x4efa74) */
    CTextFormatCollection* m_dict4;    /* +4 — the SECOND arg: the
                                        * CTextFormatCollection*
                                        * (@0x50a960 — CTextFormatCollection
                                        * derives QDict<CTextCharFormat>
                                        * with NO own vtable — shares
                                        * the QDict's; setText's teardown
                                        * deletes it as QDict<CTextCharFormat>*) */
    CTextCharFormat m_fmt8;            /* +8..+59 — the CTextCharFormat
                                        * member (the third arg's copy
                                        * ctor → this+8 @0x50a950-
                                        * 0x50a96c). ROUND 8eA: the REAL
                                        * member (was char m_opaque8[52]
                                        * — the "size pending" comment
                                        * predated 8cs; the inert-copy
                                        * deviation is OVER — parse's
                                        * recursion reads subparagraph->
                                        * m_fmt8 + init copies it — the
                                        * garbage-fmt hazard closed; the
                                        * automatic construction/destruction
                                        * = the vendor's copy-ctor call
                                        * @0x50a950 + the dtor's D1) */
    CTextRichString m_rich60;          /* +60..75 — the rich-string
                                        * member (constructed from the
                                        * coll @0x50a978-0x50a984) */
    QStyleSheetItem* m_item76;         /* +76 — the fourth arg (item)
                                        * (@0x50a990) */
    QMap<QString, QString> m_attr80;   /* +80 — the style-attribute map
                                        * (the base ctor's inline
                                        * default-ctor @0x50a994-0x50aa28:
                                        * new(12) QMapPrivate{count=1,
                                        * node_count=0} + new(24) header
                                        * node{leaf, data/key = shared_null
                                        * refs} + [this+80] = sh @0x50aa18
                                        * — the member's automatic
                                        * construction is IDENTICAL) */
    CTextParagraph* m_firstChild84;    /* +84 — the FIRST CHILD (tree link,
                                        * round 8ci — the semantics RESOLVED
                                        * from the readers + the writer): the
                                        * paragraph tree = a FIRST-CHILD /
                                        * NEXT-SIBLING representation with a
                                        * parent back-pointer: **+0 = parent,
                                        * +84 = firstChild, +88 = prevSibling,
                                        * +92 = nextSibling**. Proof:
                                        * nextInDocument @0x4ef9bc = the
                                        * inorder SUCCESSOR (nextSibling →
                                        * its leftmost descendant via +84;
                                        * else climb the +0 parent);
                                        * prevInDocument @0x4efa1c = the
                                        * inorder PREDECESSOR (prevSibling →
                                        * its rightmost descendant);
                                        * lastChild @0x4efbf0 = the deepest
                                        * last descendant; ~CTextParagraph
                                        * D1 @0x502ac0-0x502b04 walks the
                                        * firstChild's +92 sibling chain
                                        * (= ALL direct children) destroying
                                        * each (D1 + operator delete). The
                                        * WRITER: CRichText::parse @0x511110-
                                        * 511138 — the append-to-sibling-chain
                                        * idiom (v1 = [a0+84]; while ([v1+92])
                                        * v1 = [v1+92]; [s6+88] = v1;
                                        * [v1+92] = s6). */
    CTextParagraph* m_prevSibling88;   /* +88 — the PREVIOUS sibling (the
                                        * prevInDocument entry @0x4efa28;
                                        * the parse writer @0x511130
                                        * `sw v1,88(s6)`) */
    CTextParagraph* m_nextSibling92;   /* +92 — the NEXT sibling (the
                                        * nextInDocument entry @0x4ef9c8;
                                        * the dtor's walk @0x502ad0; the
                                        * parse writer @0x511138
                                        * `sw s6,92(v1)`) */
    int m_origin96;                    /* +96..+99 — **the Y origin**
                                        * (named 8dc: gotoNextLine's atEnd
                                        * path computes m_height100 =
                                        * yQuery84 − m_origin96
                                        * (@0x4f2680-0x4f2690); initParagraph
                                        * propagates [par+96] DOWN the
                                        * [par+84] child chain (8bv) —
                                        * the 8db-era "never touched" note
                                        * CORRECTED) */
    int m_height100;                   /* +100 — the HEIGHT field:
                                        * doLayout writes it;
                                        * heightForWidth returns it
                                        * ([sp+144] = rt+100 @0x4e5a80) */
    bool m_flag104;                    /* +104 (bool — Qt's `dirty`; the vendor reads it with lbu) — the byte flag = 1
                                        * (init @0x50a2fc — pairs with
                                        * the +108 id) */
    bool m_flag105;                    /* +105 (bool — Qt's `selected`) — init zeroes the byte
                                        * (@0x50a318) */
    char m_pad106[2];                  /* +106..+107 */
    int m_id108;                       /* +108 — the paragraph ID: the
                                        * global .bss counter @0x647EAC
                                        * (accessed via the [0x6446FC]
                                        * data.rel.ro base + 32452 —
                                        * @0x50a2e8-0x50a300) */
    int m_clear112;                        /* +112 — **the paragraph's
                                        * Clear level** (named 8dh:
                                        * gotoParagraph passes it to
                                        * adjustHorizontalMargins
                                        * (@0x4faeb0 `lw a1,112(s0)`) —
                                        * the 8da <br clear=> semantics
                                        * CONFIRMED — the parse
                                        * family's writer target; init
                                        * zeroes it (@0x50a50c) */
    int m_align116;                    /* +116 — the ALIGNMENT: default
                                        * -1 (@0x50a344/0x50a350); the
                                        * 'align' attribute (@0x5d07f0):
                                        * value.lower() == "center"
                                        * (@0x5d0864) → **36**
                                        * (@0x50a4a8/0x50a4ac); the
                                        * other compares (@0x50a790 —
                                        * left/right/justify?) pending */
    CTextFlow* m_flow120;              /* +120 — the FLOW: init ZEROES
                                        * it then INHERITS: if (parent)
                                        * [this+120] = parent->flow()
                                        * (@0x50a31c beqz skip — the
                                        * CRichText root passes parent =
                                        * 0); CTextEdit::init: new
                                        * CTextFlow (new(80)) when 0
                                        * @0x514e0c */
};                                   /* sizeof == 124 == the vendor's new(124) (2026-12-18: the +124.. fields are CRichText's) */

/* The formatter — SKELETON (full class = the formatter round: ctor
 * (CRichText&) @0x4efd24 (132 B), makeLineLayout @0x4ff8f4 (2912 B),
 * gotoNextItem @0x4ff518 (988 B), drawLabel @0x50c020 (2332 B),
 * rightOneItem @0x500ad4 (336 B), lazyRightOneItem @0x4fb13c (220 B),
 * initParagraph @0x4fb218 (76 B), update @0x5015f0 (256 B), pastEnd
 * @0x4efdd4 (28 B), updateLayout(QPainter*, int) — the doResize/doLayout
 * driver). doLayout @0x500598 constructs it as a STACK local @sp+24
 * and drives it. */
/* The round-8de CQtTriple — the VLE's OWN 12-B position triple (NOT
 * a Qt type — absent from the vendor's qt-2.3.10 headers; the
 * family: operator< @0x4ef7ec (76 B) / operator>= @0x4ef838 (76 B) /
 * operator!= @0x4ef7a4 (72 B) / CTextOptions::inSelection(CQtTriple
 * const&) @0x4ef884 (140 B) / CRichTextIterator::goTo(CQtTriple
 * const&) @0x501e1c (300 B)). The formatter's position() @0x4efe48
 * RETURNS it by value (the 12-B sret: {[[rt+108] = the paragraph
 * m_id108, [f+16] = m_x16, [f+32] = the opaque +32}). The members are
 * OPAQUE here (the names/semantics pending the iterator/selection
 * cluster — the skeleton defines the minimal 3-int shape for the
 * by-value returns). */
/* the CQtTriple struct MOVED UP to the CTextOptions block (8dC —
 * with the vendor's {-1,-1,-1} default ctor added) */

class CRichTextFormatter
{
public:
    CRichTextFormatter(CRichText& rt);
    ~CRichTextFormatter();   /* @0x4efdb0 (8 B): empty, out of line,
                              * non-virtual (D1 only) — 2026-12-18 */
        /* vendor @0x4efd24 (132 B) — FULLY DECODED (round 8bv),
         * implemented: [this+0] = [this+80] = &rt; [this+12] = -1;
         * the float consts $f0 = 0.0 (@0x5CD3B0) / $f1 = 1.875
         * (@0x5CD3B4) → [this+96] = [this+104] = 0.0, [this+100] =
         * [this+108] = 1.875; zeroes +8, +16..+72, +84, +88. The
         * vendor leaves +4/+76/+92 UNINITIALIZED (a latent bug masked
         * by the allocator) — the skeleton ZEROES them (the defensive
         * deviation, documented). */
    void initParagraph(QPainter* p, CTextParagraph* par);
        /* vendor @0x4fb218 (76 B) — decoded (round 8bv): propagates
         * [par+96] DOWN the [par+84] child chain (each child's +96 =
         * the parent's; [par+100] = 0) then TAILS gotoParagraph(p,
         * par) (@0x4fb254 — the -19728(gp) slot). STUB (the child
         * +96/+84 fields are opaque + gotoParagraph pending). */
    bool updateLayout(QPainter* p = 0, int ymax = -1);
        /* round 8dJ — RETURN TYPE FIXED: void ' ' **bool** (the
         * source qrichtext_p.h:434 `bool updateLayout( QPainter* p
         * = 0, int ymax = -1 );` + the machine's `sltiu v0,s0,1`
         * @0x50056c = (b == 0) ' ' the source's `return b == 0`
         * (qrichtext.cpp:2698); doResize @0x4ec620 TESTS the return
         * (beqz v0 ' ' the timer re-arm). The default args added per
         * the source. */
        /* vendor @0x500454 (324 B) — IMPLEMENTED (round 8df; the
         * full decode in crichtext.cpp). doLayout calls it (p,
         * **-1** — the `li a2,-1` delay slot @0x50065c). The
         * paragraph-tree walk: gotoParagraph(p, m_rt0) FIRST; if
         * (m_rt0 == 0) return; then per paragraph: if (width >= 0 &&
         * width < m_yQuery84) return (@0x5004ac-b8); if
         * (par->m_flag104): the LAYOUT loop { makeLineLayout(p);
         * gotoNextLine(p) — repeat while non-zero (@0x500530-64) };
         * else: m_yQuery84 = par->m_origin96 + par->m_height100
         * (@0x5004d0-e0 — **the +100 height-write family** — the
         * 8bl note resolved: yQuery RESET from the paragraph's
         * origin+height); next = par->nextInDocument(); if (0) return;
         * par = next; if (par->m_flag104) initParagraph(p, par) else
         * gotoParagraph(p, par) (@0x500508-0x500594 — the cold
         * path a0 = s1 via the 0x500594 delay); LOOP. */

    bool rightOneItem(QPainter* p = 0);   /* round 8dI — the default arg
                                       * (= 0) added per the source
                                       * (qrichtext_p.h:460) + the
                                       * iterator's f->rightOneItem()
                                       * call site */
        /* vendor @0x500ad4 (336 B) — IMPLEMENTED (round 8df): if
         * (atEnd()): next = m_rt0->nextInDocument(); if (!next) return
         * false; if (next->m_flag104) updateLayout(p, **-1**)
         * (@0x500be0-0x500c20 — the `li a2,-1` delay @0x500bf0);
         * gotoParagraph(p, next); makeLineLayout(p); gotoLineStart(p);
         * return true. else: if (m_x16 < m_x12): gotoNextLine(p);
         * return true (@0x500b98-b4); gotoNextItem(p);
         * makeLineLayout(p); gotoLineStart(p); return true
         * (@0x500b3c-0x500b94). */

    bool lazyRightOneItem();   /* round 8dI — SIGNATURE FIXED: the
                                    * param REMOVED (the source:
                                    * qrichtext_p.h:461 `bool
                                    * lazyRightOneItem();` + the
                                    * machine _ZN18CRichTextFormatter
                                    * 16lazyRightOneItem**Ev** —
                                    * the 8df (QPainter*) form was a
                                    * mangled-name MISMATCH; the body
                                    * never used p) */
        /* vendor @0x4fb13c (220 B) — IMPLEMENTED (round 8df): if
         * (atEnd()): next = m_rt0->nextInDocument(); if (!next) return
         * false; gotoParagraph(**NULL**, next) (@0x4fb1a8
         * `move a1,zero` — the LAZY variant passes a NULL painter
         * — the p arg is UNUSED); return true. else: if (pastEnd())
         * return true (@0x4fb1d8-0x4fb1e8); m_x32 = 0; m_x16 += 1;
         * m_x36 = 0 (@0x4fb1ec-0x4f0200); return true. */

    void gotoParagraph(QPainter* p, CTextParagraph* par);
        /* vendor @0x4faadc (1632 B) — IMPLEMENTED (round 8dh; the
         * full decode in crichtext.cpp). The paragraph positioning
         * hub: the [f+88]==0 && painter && device-type-3 DPI path
         * (NOT reproduced — documented: the metric(7)/metric(8)
         * vtable calls / 96.0 → m_scale96/m_x104); the
         * firstChild descent to the DEEPEST FIRST CHILD; m_rt0 = par
         * + **m_flow4 = par→>flow() (the +4 WRITER)**; the
         * EMPTY-paragraph " " insert (at m_len8, format = par+8);
         * the reset block (+84/+56/+52/+48/+44/+40/+8 = 0, +12 = −1,
         * then yQuery = par→>m_origin96); BLOCK A (the top
         * margin + the no-prevSibling parent topMargin() +
         * adjustFlow(&yQuery, m_x44, s4, TRUE) + yQuery += s4);
         * BLOCKS B/C (the L/R margin bases = (int)((totalMargin +
         * item margin) × scale96) — parent != 0 ONLY);
         * BLOCK D (the label margins → m_leftIndent76); the
         * ALIGN CASCADE (m_align116 → the item's alignment()
         * → the parent's alignment() → the default 1
         * → m_align92 + m_x40 = flow width +
         * **adjustHorizontalMargins(par→>m_clear112)** —
         * the fixpoint res → the second adjustFlow(s4+res)
         * + yQuery += s0b); the tail (m_x20 = m_leftMargin60;
         * m_x16/m_x32/m_x36 = 0; updateCharFormat(p)). The callers:
         * update @0x501618 / updateLayout @0x500480/0x50058c /
         * lazyRightOneItem @0x4fb1a0 (NULL painter) / rightOneItem
         * @0x500bf4 / initParagraph's tail @0x4fb254. */

    void makeLineLayout(QPainter*);
        /* vendor @0x4ff8f4 (2912 B) — IMPLEMENTED (round 8dl; the
         * full decode in crichtext.cpp — the line-layout engine: the
         * elem[x16] dispatch (item placement/isTable/ownLine/breakLine/
         * clearBehind vs the plain-text last-char QChar), the ascent/
         * descent accumulate cascade, the line-full/breakPending/
         * isBreakable save-snapshot logic, the exit region (the line
         * height → m_x48/m_x52; the align branches → m_x56; the m_x16/
         * m_x44 rewind; the adjustHorizontalMargins + the MARGIN
         * ROLLBACK; adjustFlow #2) + the floating-item WALK (y12/x8
         * placement + registerFloatingItem). The m_op52 → m_x52 RETYPE
         * (+52 = the exit's a2). The callers: update @0x50163c /
         * updateLayout @0x500530 / rightOneItem @0x500b50/0x500c08-
         * path. */

    void gotoNextItem(QPainter*);
        /* vendor @0x4ff518 (988 B) — IMPLEMENTED (round 8dj; the
         * full decode in crichtext.cpp). The item advance: pastEnd
         * → return; the format-change check (elem[x16]'s
         * format vs m_format88 → updateCharFormat); the
         * THREE paths on format→>m_item44: FLOATING (placement()
         * != 0: x16++ only) / NON-FLOATING (m_x20 += item→>m_w16;
         * x16++; x36 = x32 = 0) / PLAIN (the m_format88 font + the
         * **width cache**: (flags<<2) < 0 → elem→>m_ref4 =
         * (flags & 0xc0000000) | (width(text,' '1) & 0x3fffffff);
         * m_x20 += signext(flags)); the shared formatCheck
         * (elem[new].format vs elem[old].format →
         * updateCharFormat). **the element m_ref4 MECHANISM
         * RESOLVED**: top-2-bit flags + bottom-30-bit PIXEL-WIDTH
         * CACHE. The caller: rightOneItem @0x500b3c. */

    void right(QPainter*);
        /* vendor @0x501238 (952 B) — IMPLEMENTED (round 8dj; the
         * full decode in crichtext.cpp). The right advance: !pastEnd
         * → rightOneItem(p); pastEndOfLine →
         * rightOneItem(p); else the LAST-ELEMENT case: text =
         * elem[m_x16].m_text12 (the copy); if (m_x32 < len' ' 1):
         * font/metrics from elem's format (@+8) + the painter's
         * metrics overwrite; **m_x32++; m_x36 =
         * metrics.width(text, m_x32)** (the CONSUMED-PREFIX width
         * → the width(QString, int len = ' '1) overload
         * qfontmetrics.h:71); else rightOneItem(p). **the 8df update()
         * spin HAZARD RESOLVED** (right() advances m_x32). The
         * caller: update @0x5016b0. */

    void left(QPainter*);
        /* vendor @0x500c24 (1556 B) — IMPLEMENTED (round 8dk; the
         * full decode in crichtext.cpp). The left advance (backspace)
         * — FOUR paths: PATH 1 (m_x32 > 0: right()'s font-path
         * MIRROR → **m_x32−= m_x32−1; m_x36 =
         * metrics.width(text, m_x32)** → the CONSUMED-PREFIX
         * width); PATH 3 (x32 <= 0 && x16 == 0: the paragraph-back
         * → prevInDocument() null-check + the twice-call
         * gotoParagraph + makeLineLayout + gotoLineStart + **while
         * (!atEnd()) rightOneItem(p)**); PATH 4 (x32 <= 0 && x16 ==
         * m_x8: the REFRESH → gotoParagraph(m_rt0) +
         * makeLineLayout + fall into PATH 2); PATH 2 + shared
         * (gotoLineStart; **while (m_x16 < x16orig − 1)
         * rightOneItem(p)** → the re-advance to the PREVIOUS
         * element; then len >= 2 (UNSIGNED) → m_x32 = len− 1 +
         * m_x36 = width(text, m_x32)). The callers: goTo
         * @0x502164/0x502260. */

    bool goTo(QPainter* p, int x, int y);
        /* vendor @0x50204c (560 B, _ZN18CRichTextFormatter4goToEP8QPainterii)
         * — IMPLEMENTED (round 8di; the full decode in crichtext.cpp).
         * The coordinate jump: s1 = m_rt80→>getParBefore(y); if
         * (!s1): left(p), return 0; the LOOP_P descent (gotoParagraph
         * (p, s1); next = m_rt0→>nextInDocument(); 0 → break;
         * s1 = next; y >= yQuery84 + m_rt0→>m_height100 → break);
         * the LINE LOOP (makeLineLayout(p); rect = lineGeometry();
         * rect.bottom() >= y → break; gotoNextLine(p) → continue;
         * 0 → (s1 → LOOP_P else left(p), return 0)); the TAIL
         * (@0x502180): gotoLineStart(p); in = rect.contains(QPoint(x,y),
         * FALSE); if (y < rect.top()) return in; the final
         * (x20 + x36 + rect.left()) vs x logic: atEndOfLine →
         * (x < computed → left(p)); return in; else while
         * (computed < x) right(p); (x < computed → left(p));
         * return in. */

    /* ---- round 8dD: the y()/format() accessors (the vendor
     * qrichtext_p.h:451 + 748-751 — INLINE: y() = y_ (@+84 =
     * m_yQuery84); format() = **paragraph->text.formatAt(current)**
     * — NOT formatinuse (the 8dD discovery — the +88 member is
     * drawLabel's/other rounds' business) ---- */
    int x() const { return m_x20 + m_x36; }   /* Qt: currentx + currentoffsetx */
    int y() const { return m_yQuery84; }
    CTextCharFormat* format() const
    { return m_rt0->m_rich60.formatAt(m_x16); }
        /* Qt's inline (qrichtext_p.h:748): paragraph->text.formatAt(
         * current) — no out-of-line copy in the vendor (2026-12-18) */

    /* ---- the small predicates (round 8bw — FULLY DECODED) ---- */
    bool pastEndOfLine() const;
        /* vendor @0x4efdf0 (16 B, const): return [this+12] < [this+16]
         * (the m_x12 position vs the m_x16 end-of-line threshold). */
    bool atEnd() const;
        /* vendor @0x4efdb8 (28 B, const): return [rt+68]-2 < [this+16]
         * = (m_rt0->m_rich60.m_len8 - 2 < m_x16) — the rich-string
         * LENGTH (CTextRichString+8, 8bw) minus 2 vs the threshold. */
    bool pastEnd() const;
        /* vendor @0x4efdd4 (28 B, const): return [rt+68]-1 < [this+16]
         * = (m_rt0->m_rich60.m_len8 - 1 < m_x16). */

    int adjustHorizontalMargins(CTextCustomItem::Clear clear);
        /* vendor @0x4f0520 (812 B, _ZN18CRichTextFormatter
         * 23adjustHorizontalMarginsEN15CTextCustomItem5ClearE) —
         * IMPLEMENTED (round 8db; the full 8cx decode + the 8db member
         * remodel; the body in crichtext.cpp). The margin fixpoint:
         *   Phase 1: extra = (int)(m_scale96 * 4.0); L = flow—
         *     adjustLMargin(m_yQuery84, m_leftBase68, extra);
         *     m_leftMargin60 = L.
         *   clear → {1,3} (@ClearLeft/@ClearBoth): if (m_leftBase68 <
         *     L) → the **L FIXPOINT** (LOOP_L2 @0x4f06bc): step =
         *     (m_scale96 > 1.0) ? (int)m_scale96 : 1; m_leftMargin60 =
         *     flow—adjustLMargin(m_yQuery84 + s1, m_leftBase68,
         *     (int)(m_scale96*4.0)) with s1 += step per iteration,
         *     while (m_leftBase68 < result) — the stable s1 carries
         *     into Phase L (no reset — the 0x4f0768 → 0x4f05e0
         *     jump).
         *   Phase L (@0x4f05e0): m_leftMargin60 += m_leftIndent76
         *     (BEFORE the R call @0x4f063c); m_rightMargin64 = flow—
         *     adjustRMargin(s1 + m_yQuery84, m_rightBase72, extra).
         *   clear → {2,3} ((clear-2) < 2 unsigned @0x4f064c-58): if
         *     (m_rightBase72 < m_rightMargin64) → the **R FIXPOINT**
         *     (LOOP_R2 @0x4f0798): the same step/accumulate pattern on
         *     adjustRMargin, while (m_rightBase72 < result).
         *   return s1. The callers: gotoParagraph @0x4faeac +
         *   makeLineLayout @0x4ffe5c/0x5002ac (the Clear arg from the
         *   line's items — CTextLineBreak::clearBehind's +24 field
         *   family — the 8da mapping). */

    bool gotoNextLine(QPainter*);
        /* vendor @0x4f2464 (972 B, _ZN18CRichTextFormatter12gotoNextLine
         * EP8QPainter) — IMPLEMENTED (round 8dc; the full decode in
         * crichtext.cpp). The line advance — TWO paths on atEnd():
         *   atEnd TRUE (@0x4f24b4): the yQuery update ([f+84] =
         *     [f+48]+[f+84]+1, [f+16] = pos+1); s3 = the own item's
         *     margin(MarginBottom=3) (-1 → 0); if (!m_nextSibling92)
         *     s3 += m_parent0->bottomMargin() (@0x4f2804-0x4f282c —
         *     the 8cn margin-collapsing family); next =
         *     nextInDocument(); if (next): s2 = next's item's
         *     margin(MarginTop=2) (-1 → 0); if (!next->
         *     m_prevSibling88) s2 += next->m_parent0->topMargin()
         *     (@0x4f27c8-0x4f27e8); s3 -= s2; if (s3 > 0):
         *     flow->adjustFlow(yQuery84, m_x44, s3, TRUE) then yQuery84
         *     += s3; the L/R pair → m_x40 = L, m_leftMargin60
         *     = L + m_leftIndent76 (the delay store), m_rightMargin64
         *     = R; m_height100 = yQuery84 − m_origin96; m_flag104 =
         *     0; return 0.
         *   atEnd FALSE (@0x4f269c): the yQuery update; the L/R pair
         *     (same stores); m_x20 = m_leftMargin60; m_x16 += 1;
         *     m_x48 = 0; updateCharFormat(painter); return 1. */

    void updateCharFormat(QPainter*);
        /* vendor @0x4f1f80 (828 B) — STUB (round 8dc; the char-format
         * update — gotoNextLine's !atEnd path calls it @0x4f2790;
         * the full decode is the formatter round's next). */

    void gotoLineStart(QPainter*);
        /* vendor @0x4f22bc (52 B, _ZN18CRichTextFormatter13gotoLineStart
         * EP8QPainter) — IMPLEMENTED (round 8de): m_x20 =
         * m_leftMargin60 + m_x56 (@0x4f22c8-0x4f22dc); m_x16 = m_x8
         * (@0x4f22d0/0x4f22e0 — the 8bw note CONFIRMED); m_x36 = 0
         * (@0x4f22e4); m_x32 = 0 (the delay @0x4f22ec); TAIL
         * updateCharFormat(painter) (@0x4f22e8 — a1 = the painter
         * from entry). The callers: rightOneItem @0x500b68 / left
         * @0x500e54/0x5010b8 / update @0x501654 / goTo @0x502180 /
         * drawLine @0x50c978. */

    QRect lineGeometry() const;

    void drawLine(QPainter* p, int ox, int oy,
                  int cx, int cy, int cw, int ch,
                  QRegion& backgroundRegion,
                  const QColorGroup& cg, const CTextOptions& to);
        /* vendor @0x50c93c (6548 B — _ZN18CRichTextFormatter8drawLine
         * EP8QPainteriiiiiiR7QRegionRK11QColorGroupRK12CTextOptions) —
         * round 8dC: DECLARED + STUB (**THE SOURCE FOUND**:
         * qrichtext.cpp:2120-2400+ — the line renderer: the gotoLineStart
         * + pastEndOfLine gate, the clip rect (lmargin/rmargin/height),
         * the format()->customItem()->noErase() clip mode, the isPrint
         * devType check, to.erase, the first==0 label-margin walk
         * (drawLabel chain + labelMargin + margin(MarginLeft)), the
         * per-char loop (current <= last && (fmt = format())) with the
         * anchor/link-color pen selection (depth() > 1 || Printer),
         * the selection highlight (to.inSelection(position()) + the
         * selstart.c/selend.c partial-highlight widths + the custom
         * placeInline realize/width), the custom-item draws (xpos/ypos
         * = gx+currentx / gy+base-h), the char draws... — the FULL
         * decode is the 8dD round (the formatter cursor members +
         * position() + the RichString item access). */

    void drawLabel(QPainter* p, CTextParagraph* par, int x, int y,
                   int w, int h, int ox, int oy,
                   QRegion& backgroundRegion,
                   const QColorGroup& cg, const CTextOptions& to);
        /* vendor @0x50c020 (2332 B — _ZN18CRichTextFormatter9drawLabel
         * EP8QPainterP14CTextParagraphiiiiiiiR7QRegionRK11QColorGroup
         * RK12CTextOptions) — round 8dE, IMPLEMENTED (**THE SOURCE
         * FOUND**: qrichtext.cpp:2044-2118 — the list-item label
         * renderer: the parent/DisplayListItem gates, to.erase +
         * backgroundRegion.subtract, the listStyle() switch (the
         * decimal/lower-alpha/upper-alpha number labels — numberOfSub-
         * Paragraph(par, TRUE) + setNum/fromLatin1(". ") — the SQUARE/
         * CIRCLE/DISC bullets — size = lineSpacing()/3 capped at 12*
         * xscale (m_scale96 — the 8db double), base = m_x52), the font
         * swap (parent->format.font() → m_parent0->m_fmt8.font()).
         * The full transcription in the cpp. */
        /* vendor @0x4efe00 (72 B, const) — IMPLEMENTED (round 8de):
         * the QRect sret = {x1 = 0, y1 = m_yQuery84, x2 =
         * max(m_x40, m_x44) − 1, y2 = m_yQuery84 + m_x48
         * − 1} (@0x4efe04-0x4efe44: the slt/max @0x4efe0c-18, the
         * x2 −1 @0x4efe24, the y2 = yQuery+[f+48]−1 @0x4efe1c-
         * 2c). The callers: CTextEdit::drawContentsOffset @0x4eca38 /
         * CRichTextIterator::lineGeometry @0x5017e4/0x501840 / goTo
         * @0x50211c / CRichTextIterator::goTo(QPoint) @0x502384 /
         * CRichText::draw @0x50e3a8. */

    CQtTriple position() const;
        /* vendor @0x4efe48 (36 B, const) — IMPLEMENTED (round 8de):
         * the 12-B CQtTriple sret = {[[this+0]->m_id108 ([rt+108]
         * @0x4efe50), m_x16 ([f+16]), m_x32 ([f+32])} (@0x4efe48-
         * 0x4f0068). The callers: CRichTextIterator::position
         * @0x4efea8/0x4efed0 / drawLine @0x50d260/0x50d298. */

    bool atEndOfLine() const;
        /* vendor @0x501f48 (260 B, const) — IMPLEMENTED (round 8df):
         * if (m_x12 < m_x16) return true; if (m_x16 != m_x12) return
         * false; else the ELEMENT check: the vendor copies
         * rich.m_array0[m_x16].m_text12 (the QString copy ctor
         * @0x51fc0) then releases it (the inlined ~QString @0x51fd0-
         * 0x50230) — a NET NO-OP (ref++/ref%; the deleteSelf leg
         * unreachable — shared_null's self-ref keeps ref > 0) —
         * the observable effect: return !(m_x32 <S (int)len − 1)
         * where len = element[m_x16].m_text12->len (the SIGNED slt
         * @0x51fe4 — len = 0 → (int)len − 1 = −1 → the
         * comparison is false → TRUE returned). */

    void update(QPainter* p = 0);   /* round 8dI — the default arg (= 0)
                                       * added per the source
                                       * (qrichtext_p.h:416) + the
                                       * iterator's fc.update() call
                                       * site */
        /* vendor @0x5015f0 (256 B) — IMPLEMENTED (round 8df): the
         * re-layout driver — s2 = m_x16 / s3 = m_x32 captured
         * FIRST (@0x501624/0x501628); gotoParagraph(p, m_rt0);
         * makeLineLayout(p); gotoLineStart(p); then
         * while (m_x16 < s2) { if (!rightOneItem(p)) break; }
         * (@0x501684-98); then while (m_x32 < s3) right(p)
         * (@0x50169c-0x5006d0). HAZARD (documented): the right()
         * STUB does nothing — the second loop SPINS if update()
         * is invoked with m_x32 < s3 — update is unreachable in
         * the skeleton (the layout path is statically dead in the
         * gate — 8dc's real gotoNextLine already proves it). */

public:    /* round 8db: the member block went PUBLIC (the file-scope
             * offsetof checks need access; the skeleton convention
             * elsewhere — CTextParagraph/CTextFlow members are
             * public; access specifiers do not affect layout/ABI) */
    /* The vendor's formatter state — the ctor @0x4efd24 writes +0..
     * +108 (sizeof 112; doLayout's 160-B stack frame @0x5005a4 fits
     * it). Round 8db REMODEL: the adjustHorizontalMargins @0x4f0520
     * decode names +4/+60/+64/+68/+72/+76/+84/+96 — the typed model
     * below; the remaining gaps (+8/+92 — the vendor's ctor leaves
     * +4/+76/+92 UNINITIALIZED — the latent bug masked by the
     * allocator) stay zeroed (the defensive deviation).
     *
     * **the +96 DOUBLE CORRECTION (8db — resolves the 8bv note)**:
     * the ctor's four FLOAT stores ($f0 = 0.0f @[0x5CD3B0] — +96/+104;
     * $f1 = 1.875f @[0x5CD3B4] — +100/+108 — @0x4efd38-48/0x4efd9c-
     * a4 swc1) are the BIT-COPY of **two DOUBLE 1.0 values** (the
     * compiler moves the 8-B constants through the FPU as two 32-B
     * float transfers): [f+96..103] = double 1.0 (0x3FF00000_
     * 00000000) + [f+104..111] = double 1.0. The 8cx adjustHorizontal
     * Margins reads +96 as a DOUBLE (lwc1 $f0,96 + lwc1 $f1,100 +
     * mul.d) — the model: `double m_scale96` (+96) + `double m_x104`
     * (+104). The 8bv float model was BYTE-identical but could not
     * express the double math. */
    CTextParagraph* m_rt0;   /* +0  — **the current paragraph**
                             * (retyped 8dh: gotoParagraph OVERWRITES
                             * +0 with the deepest first-child
                             * CTextParagraph* (@0x4fab4c) — +0
                             * is a CTextParagraph*, not a CRichText*;
                             * the ctor stores &rt (a kind of
                             * CTextParagraph); all readers touch
                             * CTextParagraph members (m_rich60/
                             * m_id108/m_origin96/...) */
    CTextFlow* m_flow4;      /* +4  — **the flow** (named 8db: adjustHorizontal
                             * Margins' a0 source — `lw a0,4(s0)` @0x4f057c/
                             * 0x4f0718/0x4f07f4 — flow→adjustLMargin/
                             * adjustRMargin). The vendor's ctor leaves +4
                             * UNINITIALIZED (the latent bug) — the skeleton
                             * ZEROES it (defensive). */
    int        m_x8;         /* +8 — zeroed by the ctor; **gotoLineStart
                             * copies it into m_x16** (@0x4f22d0/0x4f22e0
                             * [f+16] = [f+8] — the 8bw "gotoLineStart
                             * sets it from +8" note CONFIRMED); the
                             * WRITER pending (the makeLineLayout family) */
    int        m_x12;        /* +12 — = -1 (the ctor); pastEndOfLine reads it */
    int        m_x16;        /* +16 — the END-OF-LINE threshold (named 8bw:
                             * gotoLineStart sets it from +8; all three
                             * predicates compare against it) */
    int        m_x20;         /* +20 — written = m_leftMargin60 by
                             * gotoNextLine's !atEnd path (@0x4f2770/
                             * 0x4f277c [f+20] = [f+60]) — the reader
                             * pending (the lineGeometry/gotoLineStart
                             * family) */
    int        m_ascent24;   /* +24 — **the ascent** (named 8dg:
                             * updateCharFormat writes [f+24] =
                             * metrics.ascent() @0x4f2108, then the
                             * item override [f+24] = item→>m_h20
                             * @0x4f219c when placement() == 0) */
    int        m_descent28;  /* +28 — **the descent** (named 8dg:
                             * updateCharFormat writes [f+28] =
                             * metrics.descent() @0x4f2128) */
    int        m_x32;        /* +32 — **currentoffset** (named 8dI —
                             * **THE SOURCE FOUND**: qrichtext_p.h:427
                             * + position() = QtTriple(paragraph->id,
                             * current, currentoffset) (qrichtext.cpp
                             * :2725-2728 — the third triple member,
                             * @0x4efe54/0x4f0068 [f+32] ≡ the 8de
                             * CQtTriple m_c map); gotoLineStart ZEROES
                             * it (@0x4f22ec the delay `sw zero,32(a0)`)
                             * + lazyRightOneItem zeroes it together
                             * with currentoffsetx (qrichtext.cpp:2352) */
    int        m_x36;        /* +36 — **currentoffsetx** (named 8dI —
                             * **THE SOURCE FOUND**: the gotoLineStart
                             * (:2008) + lazyRightOneItem (:2352) pair-
                             * zero `currentoffset = currentoffsetx = 0`
                             * + the 8dt writer `m_x36 = metrics.width
                             * (text, m_x32)` = the PIXEL offset of
                             * currentoffset; gotoLineStart ZEROES it
                             * (@0x4f22e4)) */
    int        m_x40; /* +40 — **the line right-boundary
                             * state** (named 8dh: TWO writers —
                             * gotoParagraph stores flow→>m_width0
                             * (@0x4faeb4) + the reset zeroes it;
                             * gotoNextLine stores the adjustLMargin
                             * result (@0x4f2614/0x4f2708); readers:
                             * lineGeometry (max(m_x40, m_x44)−1)
                             * + updateCharFormat's resize math) */
    int        m_x44;        /* +44 — gotoNextLine's adjustFlow a2
                             * (@0x4f2590); **makeLineLayout (8dl)**:
                             * ZEROED at the entry (@0x4ffaac); the
                             * exit rewind stores s8+m_x64 (@0x4ffe38);
                             * adjustFlow #2's limit arg — the meaning
                             * PENDING */
    int        m_x48;        /* +48 — the line-height component of
                             * the yQuery update ([f+84] = [f+48]+[f+84]
                             * +1 @0x4f24b8-0x4f24d8); ZEROED by
                             * gotoNextLine's !atEnd path (@0x4f278c);
                             * **makeLineLayout (8dl) WRITES it**: the
                             * exit's line height = max(savedAscDesc,
                             * maxAsc+maxDesc+leading+1) (@0x4ffe00);
                             * the adjustHorizontalMargins block may
                             * overwrite it with the second-call result
                             * (@0x4ffe88) */
    int        m_x52;        /* +52 — **the line ascent+leading/2
                             * component** (named 8dl: makeLineLayout's
                             * exit stores a2 = savedAsc + halved-
                             * leading1 @0x4ffe04 [the m_op52 RETYPE —
                             * the typed model resolved]; the ctor +
                             * the gotoParagraph reset zero it; the
                             * reader pending) */
    int        m_x56;        /* +56 — **gotoLineStart reads it**:
                             * m_x20 = m_leftMargin60 + m_x56 (@0x4f22cc/
                             * 0x4f22d4 [f+60]+[f+56] — the line-start
                             * X); **the writer = makeLineLayout's exit
                             * (8dl)**: the align branch — align2 →
                             * (m_x40−m_x64)−s8 (@0x5002c8); align36 →
                             * the halved form (@0x5002d8); else 0;
                             * + the (m_x40 < m_x44) zeroing */
    int        m_leftMargin60;  /* +60 — **the L-margin accumulator** (named
                             * 8db: adjustHorizontalMargins writes [f+60] = L
                             * @0x4f05c4/0x4f0758, then += [f+76] @0x4f05f0-
                             * 600/0x4f063c) */
    int        m_rightMargin64; /* +64 — **the R-margin accumulator** (named
                             * 8db: [f+64] = R @0x4f065c delay/0x4f0834) */
    int        m_leftBase68;    /* +68 — **the L margin base** (named 8db:
                             * adjustLMargin's margin arg @0x4f05ac/0x4f0750;
                             * the fixpoint loop condition [f+68] < L) */
    int        m_rightBase72;   /* +72 — **the R margin base** (named 8db:
                             * adjustRMargin's margin arg @0x4f0634/0x4f082c;
                             * the R fixpoint condition [f+72] < R) */
    int        m_leftIndent76;  /* +76 — **the L indent** (named 8db: Phase L
                             * adds it: [f+60] += [f+76] @0x4f05f8/0x4f0600.
                             * The vendor's ctor leaves +76 UNINITIALIZED —
                             * the skeleton ZEROES it (defensive). */
    CRichText* m_rt80;       /* +80 — the CRichText& (the second store) */
    int        m_yQuery84;      /* +84 — **the y query** (named 8db:
                             * adjustLMargin/adjustRMargin's a1 (the line's Y
                             * position — the item-span gate coordinate);
                             * zeroed by the ctor @0x4efd68 */
    CTextCharFormat* m_format88; /* +88 — **the current char format**
                             * (named 8dg: updateCharFormat stores
                             * [f+88] = elem[x16].m_format8 @0x4f21a4
                             * after the ascent/descent/item processing;
                             * the reader pending) */
    int        m_align92;   /* +92 —**the effective alignment**
                             * (named 8dh: gotoParagraph stores the
                             * align-cascade result here @0x4faea4
                             * (par→>m_align116 → the item's
                             * alignment() → the parent's
                             * alignment() → the default 1);
                             * the ctor leaves +92 UNINITIALIZED —
                             * the 8de-era pad reading CORRECTED) */
    double     m_scale96;    /* +96  — **the scale double = 1.0** (the 8db
                             * correction — the ctor's float-pair stores =
                             * the double 1.0 bit-copy; adjustHorizontal
                             * Margins: extra = (int)(scale * 4.0) @0x4f055c-
                             * 5a0, the fixpoint step = (scale > 1.0) ?
                             * (int)scale : 1 @0x4f06cc-704) */
    double     m_x104;       /* +104 — the second double = 1.0 (the ctor's
                             * other float pair — NO decoded reader —
                             * PENDING the layout engine) */
};                                   /* sizeof == 112 (unchanged) */

/* The rich text — the parser + the document root (a CTextParagraph).
 * Full class = the cluster rounds. */
class CRichText : public CTextParagraph
{
public:
    CRichText(const QString& source, const QFont& font,
              const QString& context, int margin,
              const QMimeSourceFactory* factory, const QStyleSheet* ss);
        /* vendor @0x5174e8 (1444 B) — FULLY DECODED (round 8bf),
         * implemented at call-flow level (the cpp documents the
         * sequence: the new(32) collection + the (QFont,QColor())
         * char format + the new(4) QStyleSheetItem(NULL, "") + the
         * 4-arg base ctor + the item setters (DisplayBlock, the font
         * properties, setLogicalFontSize(3), setMargin(MarginAll,
         * margin)) + the +128 context + the +136/+140 ss/factory
         * (zeroed after init) + the +148 flag + CRichText::init.
         * The dead teardown region @0x51790c-0x517a8c (~CTextParagraph
         * + collection delete + dtors — unreachable in the ctor) is
         * NOT reproduced. The 9-arg ctor @0x515188 (772 B) — CORRECTED
         * round 8cy: NOT dead — the **CTextTableCell ctor @0x51555c
         * calls it** (the cell—rich-text construction; the live path
         * is parseTable— cell ctor— this). The true signature
         * (c++filt): CRichText(QMap<QString,QString> const& map1,
         * QString const& source, int& state, QStyleSheetItem const*,
         * CTextCharFormat const& fmt, QString const& context, int
         * margin, QMimeSourceFactory const*, QStyleSheet const*) —
         * the tail calls **CRichText::init(source, state)** (@0x515314—p
         * 1c `move a1,s7; move a2,s8` — the 2nd/3rd params flow
         * STRAIGHT into init). The body: new(32) CTextFormatCollection
         * (@0x5151c4-1f8) + the base ctor + the item setters + init +
         * [this+136]/[this+140] zeroed (@0x515330-34). ROUND 8dy:
         * **DECLARED + IMPLEMENTED** (the source-driven round — see the
         * declaration below). */
    CRichText(const QMap<QString, QString>& attr, const QString& source,
              int& pos, const QStyleSheetItem* basestyle,
              const CTextCharFormat& fmt, const QString& context,
              int margin, const QMimeSourceFactory* factory,
              const QStyleSheet* sheet);
        /* vendor @0x515188 (772 B, 193 inst — _ZN9CRichTextC1ERK
         * 4QMapI7QStringS1_ERKS1_RiPK15QStyleSheetItemRK15CTextChar
         * FormatS6_iPK18QMimeSourceFactoryPK11QStyleSheet) — round
         * 8dy, IMPLEMENTED. **THE SOURCE FOUND**: vendor-src
         * qrichtext.cpp:395-424 (QRichText's 9-arg ctor — the
         * machine matches the source leg for leg: the new(32)
         * collection + the CTextCharFormat(fmt) temp + the
         * **new(4) QStyleSheetItem(*basestyle)** (QStyleSheetItem
         * = the PIMPL {QStyleSheetItemData* d} — qstylesheet.h:
         * 4-byte — the new(4) is CORRECT) + the 5-arg base ctor
         * @0x51525c + the temp D1 @0x51527c + the m_context128
         * null-init + **m_item132 = m_item76 (base = style)**
         * @0x5152b4 + the contxt = context + the factory_/sheet_
         * ternaries (the defaultFactory/defaultSheet legs
         * @0x5153a0/515384) + the setDisplayMode(DisplayBlock=0)
         * + setMargin(MarginAll=4, margin) + **m_flag148 = FALSE
         * (keep_going — the 6-arg ctor sets TRUE, the 9-arg
         * FALSE @0x515310)** + init(source, pos) with the params
         * flowing STRAIGHT in (@0x515314) + the [this+136/140]
         * zeroing @0x515330-34. The ONLY caller: the cell-ctor
         * @0x51555c (the new(156) rich text — the chain gate-dead
         * via the cell-ctor stub). */
    void draw(QPainter* p, int x, int y,
              int ox, int oy, int cx, int cy, int cw, int ch,
              QRegion& backgroundRegion, const QColorGroup& cg,
              const CTextOptions& to);
        /* vendor @0x50e2d0 (584 B, 146 inst — _ZN9CRichText4drawEP8
         * QPainteriiiiiiiiR7QRegionRK11QColorGroupRK12CTextOptions) —
         * round 8dC, IMPLEMENTED (**THE SOURCE FOUND**: qrichtext.cpp
         * :1321-1340 — NON-virtual; the machine matches the source
         * call-for-call: the CRichTextFormatter ctor @0x50e310 +
         * gotoParagraph @0x50e358 + makeLineLayout @0x50e390 +
         * lineGeometry @0x50e3a8 + the geom clip test + drawLine
         * @0x50e41c + gotoNextLine @0x50e374 + nextInDocument
         * @0x50e440 + flow() @0x50e45c (_ZNK const) + drawFloatingItems
         * @0x50e4bc). The drawLine callee = the 8dC stub. */

    ~CRichText();
        /* vendor @0x5031f4 (396 B) — the real teardown: pending. The
         * setText caller deletes [rt+4] separately (not owned here).
         * NON-virtual (round 8bn: CTextParagraph is not polymorphic
         * — no _ZTV9CRichText; setText calls ~CRichText D1 directly). */

    void append(const QString& txt, const QMimeSourceFactory* factory = 0,
                const QStyleSheet* sheet = 0);
        /* vendor @0x514784 (360 B): Qt 2.3's QRichText::append
         * (qrichtext.cpp:505). Nothing in VLE calls it. */

    void init(const QString& source, int& state);
        /* vendor @0x5148ec (2204 B) — the parser init — FULLY DECODED
         * (round 8bh), call-flow-level implementation (the parse family
         * are the documented stubs below). */

    /* ---- the parser family (skeleton stubs — the cluster rounds) ---- */
    static bool space_;   /* Qt's (the vendor loads it with lbu) */
        /* the vendor's CRichText::space_ — the static char @0x647ec0
          * (.bss); init zeroes it (@0x5149cc). ROUND 8du CORRECTION:
          * 0x647EC0 is the **__cxa_guard object** of parseWord's
          * FUNCTION-LOCAL `static QString = QString::fromLatin1("/>")`
          * @0x647EC8 (the guard check @0x4f8884 + the init path
          * @0x4f8c04-0x4f8d20 = acquire + fromLatin1 + release + the
          * atexit destructor registration). init() @0x5149cc zeroes the
          * guard (got[0x644F90] = 0x647EC0 — statically resolved) → the
          * static re-initializes per init() (the old QString leaks +
          * another atexit entry — unobservable; the value stays "/>").
          * The skeleton's parseWord uses a function-local static with its
          * own compiler guard — the space_ reset cannot reach it
          * (documented deviation); space_ = 0 in init mirrors the
          * vendor's memory op. */

    bool parse(CTextParagraph* par, const QStyleSheetItem* item,
               CTextParagraph* par2, CTextCharFormat fmt,   /* by value, as Qt and the vendor */
               const QString& source, int& state,
               QStyleSheetItem::WhiteSpaceMode wsm = QStyleSheetItem::WhiteSpaceNormal);
        /* vendor @0x5108dc (16040 B) — the parser body. NO sret (a0 =
         * this @0x514a14 — void return; the result is unused at the
         * call site) — 7 declared args: this/par/item/par2 in
         * a0-a3, fmt/source/state/wsm on the stack ([sp+16..28] — the
         * fmt slot carries the ADDRESS @0x5149fc (the by-value
         * mangling quirk family — the reference declaration matches
         * the data flow)). The call @0x4a1c: parse(this, this,
         * m_item76, 0, fmt, source, state, WhiteSpaceNormal=0). */

    CTextCustomItem* parseTable(const QMap<QString, QString>& attr,
                                const CTextCharFormat& fmt,
                                const QString& source, int& pos);
        /* vendor @0x50f31c (5568 B, 1392 inst — _ZN9CRichText
         * 10parseTableERK4QMapI7QStringS1_ERK15CTextCharFormatRKS1_Ri)
         * — round 8dx, IMPLEMENTED (**THE SOURCE FOUND**:
         * vendor-src qrichtext.cpp:721-793 — transcribed verbatim;
         * the machine matches at every spot-checked leg: the
         * attr["bgcolor"] descent, the eatSpace(doc,pos) with the
         * a3 = zero delay slot @0x50f534 (includeNbsp = FALSE), the
         * hasPrefix '<'/'/' checks, the parseCloseTag + the "table"
         * compare (str@5d0894) + the pos = beforePos rewind, the
         * parseOpenTag @0x50f8c0, the "tr"/"td"/"th" compares, the
         * qt_is_cell_in_use INLINED (the QGList first/next walk
         * @0x50fbe4/50fc58 + the raw [cell+36/40/44/48] reads), the
         * sheet_->item CONST overload @0x50fc8c (_ZNK — the
         * skeleton's m_ss136 is non-const → the call-site cast),
         * the makeTextFormat call @50fedc (8dt), the new(68) + the
         * cell-ctor call @0x50ff48, the colspan<2/rowspan append
         * check + the QGList::append @0x50ff8c, and the col +=
         * colspan-1 @0x50ffa0-ffb8). The DEPENDENCIES: the CTextTable
         * 1-arg ctor (the 8cy field-init stub) + the cell-ctor STUB
         * (the chain stays gate-dead via parse()). */
    QString parseOpenTag(const QString& source, int& pos,
                         QMap<QString, QString>& attrs, bool& b);
        /* vendor @0x50757c (5168 B) — RETURNS QString (the hidden
         * sret a0 @0x514bc0 = init's local @sp+48; this = a1; source
         * = a2; pos = a3 — read + written back @0x5075e4; attrs =
         * [sp+136] (the QMap detach inlined @0x507990); b = [sp+140]
         * — *b = 0 at entry @0x5075e8). IMPLEMENTED (round 8dw —
         * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/
         * qrichtext.cpp:1218-1290 (QRichText::parseOpenTag — the
         * machine matches the source at every spot-checked leg; the
         * transcription + the leg verifications in crichtext.cpp: the
         * comment/internal-tag paths, the attr loop (key/value parseWord +
         * the eatSpace FALSE default for the value + the inlined
         * attr.insert), the term/s_true function-local statics (s_true
         * @0x647ED8 = "true", term @0x647EDC = "/>"), and the
         * emptyTag/normal terminator eats. **valid = m_flag124** (the
         * eatCloseTag source cross-corroborates the 8bq implementation);
         * **space_ = the STATIC bool member @0x647EC0 = parseWord's term
         * guard — the aliasing explains the 8du re-init quirk** (every
         * space_ = 0 write re-arms the guard). */
    QString parseCloseTag(const QString& source, int& pos);
        /* vendor @0x4f8e3c (292 B) — RETURNS QString (the hidden sret
         * a0 @0x514d24 = init's local @sp+52; this = a1 (the delay-
         * slot pre-set @0x514b08); source = a2; pos = a3) — FULLY
         * DECODED (round 8bk), implemented. */

    bool eatCloseTag(const QString& source, int& pos,
                    const QString& name);
        /* vendor @0x4f8f60 (980 B) — CRichText::eatCloseTag(QString
         * const&, int&, QString const&) — FULLY DECODED (round 8bq),
         * call-flow-level: parseCloseTag + the m_flag124 state
         * machine + the two "QText Warning: Document not valid"
         * reports via QStyleSheet::error (vtable slot 17 — the
         * libqte reloc @0x52d9d4) + returns the match flag. LIVE —
         * called from parse() @0x5124d0/0x512d58/0x512fb4 (the GOT
         * slot -25312(gp)); the caller tests the return (beqz v0 →
         * the mismatch/skip path @0x513d4c). */

    QString parseWord(const QString& source, int& pos, bool b1, bool b2);
        /* vendor @0x4f87dc (1632 B) — RETURNS QString (the hidden
         * sret: parseCloseTag passes ITS OWN sret straight through
         * @0x4f8e8c — a0 = sret, a1 = this, a2 = source, a3 = pos,
         * [sp+16]/[sp+20] = the two bools; the prologue saves s3 = a0
         * (sret), s5 = a1 (this), s1 = a2 (source), s4/s6 = the
         * bools @0x4f8828/0x4f882c). IMPLEMENTED (round 8du — the
         * full decode in crichtext.cpp: the quote path (the '"'
         * value scan + the closing eat — the b2 lower SKIPPED), the
         * normal word loop (b1: the '>' + the "/>" hasPrefix gates;
         * '<'/'='/isSpace breaks; the '&' → parseHTMLSpecialChar),
         * the b2 lower(), the sticky-flag tail, and the
         * FUNCTION-LOCAL STATIC QString::fromLatin1("/>") —
         * space_ @0x647EC0 is its __cxa_guard (the 8bh
         * identification corrected), the static @0x647EC8, init()
         * @0x5149cc zeroes the guard → re-init per init (the
         * unobservable quirk). */

    QChar parseHTMLSpecialChar(const QString& source, int& pos);
        /* vendor @0x4f6334 (1952 B) — RETURNS **QChar** (NOT QString!)
         * via the hidden sret (a0 = the caller's 2-byte buffer) —
         * PROVEN round 8bu: BOTH callers feed the sret buffer straight
         * to QString::operator+=(QChar) (parseWord @0x4f8ae8 a1=s2 =
         * the sret @0x4f8ac4 `addiu s2,sp,26`; parsePlainText
         * @0x4f85cc a1=s1 = the sret @0x4f85a8) — so the decoded
         * entity is ONE QChar (QChar is non-trivial — the user-defined
         * copy ctor → the sret/invisible-ref ABI). The HTML entity
         * parser (&name; / &#NNN;): builds an internal
         * QMap<QCString,QChar> entity table (the QGArray +
         * QMapPrivate<QString,QChar>::copy + strcmp + QCString::toInt
         * for the numeric form) + isSpace/strlen/mid. IMPLEMENTED (round
         * 8dv — **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/
         * kernel/qrichtext.cpp:1093-1124 (QRichText::parseHTMLSpecialChar
         * — the machine matches the source line for line; the
         * transcription + the per-leg verification in crichtext.cpp).
         * THE htmlMap() entity table (258 entries, AElig → zwnj) +
         * map_insert + qt_cleanup_html_map transcribed verbatim from
         * qrichtext.cpp:812-1091 into crichtext.cpp. The 8du stub
         * warning OBSOLETE (the pos advance + the '&' return now live). */
    QString parsePlainText(const QString& source, int& pos,
                           QStyleSheetItem::WhiteSpaceMode wsm, bool b);
        /* vendor @0x4f82a4 (1336 B) — RETURNS **QString** via the
         * hidden sret — PROVEN round 8bu: the sret is init'd to a NULL
         * QString (@0x4f8308 `sw v1,0(s3)` = shared_null.d) then the
         * chars append. The plain-text parser: loops source[pos..],
         * stops at '<' (@0x4f834c), handles NBSP (160, @0x4f8390),
         * isSpace, the WhiteSpaceMode (s5=[sp+96]) + bool (s4=
         * [sp+100]) cases, dispatches '&' (38, @0x4f8510) to
         * parseHTMLSpecialChar, uses isBreakable (@0x4f8364 — round
         * 8br), appends via operator+=(QChar/char), writes m_flag124
         * (@0x4f8598). IMPLEMENTED (round 8du — the full decode in
         * crichtext.cpp: the '<' stop + the sticky-flag update, the
         * isBreakable dispatch, the pure-NBSP → '&' path, the
         * WhiteSpacePre ' '→NBSP conversion, the whitespace-run
         * collapse (the NBSP-aware run scan + the NoWrap NBSP /
         * Normal ' ' separator), the '&' → parseHTMLSpecialChar
         * dispatch, and the b gate on the isBreakable-true append
         * paths ONLY — the vendor's asymmetry). */

    void doLayout(QPainter* p, int width);
        /* vendor @0x500598 (256 B) — CRichText::doLayout(QPainter*,
         * int) — FULLY DECODED (round 8bl), call-flow-level: the
         * formatter local + invalidateLayout + flow()->initialize
         * (width) + fmt.initParagraph(p, this) + fmt.updateLayout
         * (p, **-1**) — the formatter = stubs. */

    CTextParagraph* getParBefore(int y) const;
        /* vendor @0x4efa9c (340 B, const) — IMPLEMENTED (round
         * 8di; the full decode in crichtext.cpp). The paragraph
         * before y: the entry = (m_flag104 != 0 || m_exit152 == 0) ?
         * this-descend-to-the-deepest-first-child : the m_exit152
         * CACHE; then the prev walk (while (y < origin96):
         * prevInDocument(); 0 → the span check); then the span
         * check (origin96 + height100 < y → the next walk:
         * nextInDocument() → **m_exit152 = s0 cached on every
         * next-walk exit** (@0x4efb74/0x4efbc4); the first span-check
         * exit returns UNCACHED (@0x4efbc8). The caller: goTo
         * @0x50207c (on m_rt80). */

    /* ---- the parser primitives (round 8bg — FULLY DECODED) ---- */
    bool eat(const QString& source, int& pos, QChar c);
        /* vendor @0x4ef58c (124 B) */
    bool lookAhead(const QString& source, int& pos, QChar c);
        /* vendor @0x4ef608 (84 B) */
    bool hasPrefix(const QString& source, int pos, QChar c);
        /* vendor @0x4ef65c (96 B) */
    bool hasPrefix(const QString& source, int pos, const QString& s);
        /* vendor @0x4ef6bc (156 B) */
    bool eatSpace(const QString& source, int& pos, bool b = FALSE);
        /* the vendor's default (qrichtext_p.h: `bool includeNbsp =
         * FALSE`) — round 8dw: parseOpenTag's '=' branch calls the
         * 2-arg form (the machine's a3 = zero delay slot @0x5078fc) */
        /* vendor @0x4f0c34 (344 B) */
public:
    /* (2026-12-18) moved from CTextParagraph: Qt 2.3's QRichText members
     * (valid, contxt, base, sheet_, factory_, nullstyle, keep_going,
     * b_cache). The vendor's CTextParagraph is new(124) and its D1 never
     * touches +124..; ~CRichText destroys the +128 context. */
    bool m_flag124;                    /* +124 (bool — Qt's `valid`) — the STICKY eat flag:
                                        * eat @0x4ef58c sets it (1 =
                                        * matched, 0 = failed) and a
                                        * 0 makes eat/hasPrefix#1 fail
                                        * WITHOUT comparing (the
                                        * failure sticks across the
                                        * chain); init sets it 1
                                        * (@0x5149c8) */
    char m_pad125[3];                  /* +125..+127 */
    QString m_context128;              /* +128 — the context */
    QStyleSheetItem* m_item132;        /* +132 — the +76 copy */
    const QStyleSheet* m_ss136;   /* Qt: const QStyleSheet* sheet_ */              /* +136 — zeroed after init;
                                        * init: item = ss->item("")
                                        * (the CONST overload) */
    const QMimeSourceFactory* m_factory140;   /* Qt: const */  /* +140 — zeroed after init */
    const QStyleSheetItem* m_rootItem144; /* +144 — init: the root item
                                        * from ss->item("") @0x514978
                                        * (the CONST overload) */
    bool m_flag148;                    /* +148 (bool — Qt's `keep_going`) — the byte flag (= 1 —
                                        * the 6-arg ctor @0x51782c;
                                        * init branches on it) */
    char m_pad149[3];                  /* +149..+151 */
    mutable CTextParagraph* m_exit152; /* +152 — **the getParBefore
                                        * cache** (8di: getParBefore writes
                                        * [this+152] = the found paragraph
                                        * (@0x4efb74/0x4efbc4) INSIDE the
                                        * CONST method — the vendor's
                                        * source needed mutable — the
                                        * skeleton matches; init zeroes it at
                                        * every exit (@0x514a7c /
                                        * @0x514e00) */
};                                   /* sizeof == 156 == the vendor's new(156) */

/* ---- the round-8cy table cluster: CTextTableCell + CTextTable ----
 *
 * **CTextTableCell IS a QLayoutItem** (PROVEN three ways): (1) the
 * vtable _ZTV14CTextTableCell @0x63cc08 is 76 B = 2 header words +
 * **17 slots == QLayoutItem's exact virtual count** (D1/D0 + sizeHint +
 * minimumSize + maximumSize + expanding + setGeometry + geometry +
 * isEmpty + hasHeightForWidth + heightForWidth + invalidate + widget +
 * iterator + layout + spacerItem + setAlignment — qabstractlayout.h:
 * 90-116); (2) slots 2-12 match QLayoutItem's order slot-for-slot
 * (the cell impls: D1 @0x503504 / D0 @0x503380 / sizeHint @0x4f11d4 /
 * minimumSize @0x4f1148 / maximumSize @0x4f1248 / expanding @0x4effa4
 * / setGeometry @0x500a0c / geometry @0x4effb4 / isEmpty @0x4effac /
 * hasHeightForWidth @0x4effdc / heightForWidth @0x500954); (3)
 * CTextTable::addCell @0x4f0130 passes the cell pointer to
 * **QGridLayout::addMultiCell(QLayoutItem*, ...)** — the call needs
 * the implicit upcast. The vendor's slots 13-18 (the six NON-overridden
 * QLayoutItem methods) are ZERO in the file with placeholder REL32
 * relocs against the linker pseudo-symbols (_gp/_end/_ZTV6QGList/
 * _DYNAMIC_LINKING/__RLD_MAP — the vendor's custom-linker scheme
 * fingerprint — .rld_map @0x6446e0) — i.e. GARBAGE at runtime, never
 * called (the tables draw via CTextTable::draw + size; the six methods
 * are dead). The skeleton inherits them from libqte (the REAL impls —
 * strictly better, never called — no behavioral difference).
 *
 * **the cell layout — sizeof == 68 == the vendor's new(68)
 * (parseTable @0x50ff08 `li a0,68`)**:
 *   +0  vptr (_ZTV14CTextTableCell+8 @0x5154d0)
 *   +4  QLayoutItem::align = 0 (the ctor's `sw zero,4(s4)` @0x5154dc —
 *       the QLayoutItem(0) default ctor)
 *   +8  **m_rect8 — a QRect MEMBER** (the vendor's Qt 2.3.10 QRect =
 *       {x1,y1,x2,y2} — qrect.h:128-133!): the ctor inits it to the
 *       DEFAULT QRect (0/0/—1/—1 = `QRect() { x1 = y1 = 0; x2 = y2 =
 *       -1; }` qrect.h:53 — the ctor's four stores @0x5154e4-ec/+f0);
 *       setGeometry stores r's members; geometry() returns the raw
 *       4-word copy (QRect IS the quad)
 *   +24 CTextTable* m_table24 (the ctor's a1 @0x5154e0 — the back-ptr;
 *       painter() reads [table+60] through it)
 *   +28 CRichText* m_rich28 (OWNED — the ctor: new(156) + the CRichText
 *       9-arg ctor @0x515508-51557c — (attr, source2, state, ssItem,
 *       fmt1, context, **[table+72]** as the margin, factory, ss); the
 *       dtor: ~CRichText + delete + the MANUAL [cr+4] QDict<
 *       CTextCharFormat>* teardown)
 *   +32 QBrush* m_brush32 (OWNED — 0 at @0x515960; the 'bgcolor'
 *       attribute path @0x515b40; the dtor: ~QBrush + delete @0x503540-
 *       503568, then re-zeroed @0x503578)
 *   +36 int m_row36 (the ctor's a2 @0x5154f8 — addCell's fromRow)
 *   +40 int m_col40 (the ctor's a3 @0x5154fc — addCell's fromCol)
 *   +44 int m_rowSpan44 (= 1 @0x515584; the 'rowspan' toInt overwrite
 *       @0x515910 — addCell's toRow = row + rowSpan — 1)
 *   +48 int m_colSpan48 (= 1 @0x515580; the 'colspan' toInt overwrite
 *       @0x515724 — addCell's toCol = col + colSpan — 1)
 *   +52 int m_pct52 (0 @0x515504; the 'width' %-suffix path: the value
 *       ending in '%' (— the 37-byte check @0x515fe0-ff reading the
 *       last QChar pair) — toInt(value.left(len-1)) @0x516004-3c)
 *   +56 int m_w56 (**32767** = 0x7FFF "no width" sentinel @0x5154f4;
 *       the numeric 'width' path sets +56 = +60 = the value @0x515dac;
 *       sizeHint's max base)
 *   +60 int m_w60 (0 @0x515500; the numeric 'width' path @0x515da4;
 *       minimumSize/heightForWidth's width)
 *   +64 char m_flag64 (0 @0x515b88; **1** when the numeric 'width'
 *       parsed ok (— the `lbu v0,48(sp)` toInt-ok check @0x515d90-98
 *       + `li v0,1` + `sb v0,64(s4)` @0x515d9c-da8))
 *   (68 = 64 + 1 + 3 pad — the vendor's new(68) CONFIRMS the padding)
 *
 * **the cell ctor @0x51548c (3756 B)** — c++filt:
 *   CTextTableCell(CTextTable*, int row, int col,
 *                  QMap<QString,QString> const& attr,
 *                  QStyleSheetItem const*, CTextCharFormat const& fmt1,
 *                  QString const& context, QMimeSourceFactory const&,
 *                  QStyleSheet const*, QString const& source2, int&
 *                  state)
 * — the attribute scan reads **'colspan'** (@0x515594 str@5d08a8 —
 * toInt — +48), **'rowspan'** (@0x515594+ str@5d08b0 — toInt — +44),
 * **'bgcolor'** (str@5cff28 — the QBrush path — +32), **'width'**
 * (str@5d07e8 — the %/numeric paths — +52/+56/+60/+64). The ctor
 * SELF-REGISTERS: it calls CTextTable::addCell(this) (@0x515df4 +
 * 0x516ca0 — the table's +28 list append + the grid addMultiCell).
 *
 * **the cell dtor D1 @0x503504 (368 B)**: the +32 brush (~QBrush +
 * delete), the +28 re-zero, then the +28 rich (the [cr+4] dict loaded
 * into s1 BEFORE ~CRichText @0x503580; ~CRichText D1 @0x503584 +
 * delete @0x503594; then if s1: the vptr — _ZTV5QDictI15CTextChar
 * FormatE+8 + QGDict::clear + QGDict::D2 + delete — == `delete s1`
 * since QGDict::~QGDict clears (qgdict.cpp:260-262)), then the TAIL
 * **QLayoutItem::D2** @0x503600 — the base is real. The +4 dict
 * teardown = the "setText's teardown deletes it explicitly AFTER
 * ~CRichText" note family — NEITHER ~CRichText NOR ~CTextParagraph
 * owns it; the CELL does.
 *
 * **the cell virtuals (ALL DECODED — implemented in crichtext.cpp)**:
 *   expanding() @0x4effa4 — **3 = QSizePolicy::BothDirections**
 *     (qsizepolicy.h:58-61: Horizontal|Vertical)
 *   isEmpty() @0x4effac — false (the vendor NEVER returns true)
 *   hasHeightForWidth() @0x4effdc — true
 *   maximumSize() @0x4f1248 — QSize(32767, 32767) (the `li v1,32767`
 *     pair @0x4f1248-58)
 *   geometry() @0x4effb4 — the raw +8..+20 4-word copy — == returning
 *     m_rect8
 *   sizeHint() @0x4f11d4 — the vtable+12 **minimumSize()** call
 *     (@0x4f11f0 `lw t9,12(v0)`); w = max(m_w56, min.w) (@0x4f1210-1c);
 *     h = (min.h < 0) ? 0 : min.h (@0x4f120c-20 `bltz` + the `move
 *     v0,zero` delay)
 *   minimumSize() @0x4f1148 — if (m_pct52): computed =
 *     (m_pct52 * **[table+16]** — the TABLE's quad w) / 100 — **[table
 *     +76]** — the cellspacing (the 0x51eb851f magic-div sequence
 *     @0x4f116c-98); w = min(computed, m_w60) (@0x4f119c-cc); else w =
 *     m_w60; h = 0 always
 *   setGeometry(QRect const&) @0x500a0c — width = r.x2 — r.x1 + 1
 *     (the raw [r+8]—[r+0]+1 @0x500a38-44/58); if (flow-—m_width0 !=
 *     width) cr-—doLayout(painter(), width) (@0x500a5c-94); THEN the
 *     quad store: +8 = r.x1, +12 = r.y1, +16 = r.x2, +20 = r.y2
 *     (@0x500a98-af4 — the raw member copy)
 *   heightForWidth(int w) const @0x500954 — wMax = max(m_w60, w)
 *     (@0x500978-8c); if (flow-—m_width0 != wMax) cr-—doLayout
 *     (painter(), wMax) (@0x50099c-9d4); return **flow-—m_x8**
 *     (@0x5009ec `lw v0,8(v0)` — the flow's laid-out HEIGHT field —
 *     the 8ba/8bm +8 member)
 *   painter() @0x4effe4 (NON-virtual — not a vtable slot) — return
 *     **[this+24]+60** = m_table24-—m_painter60 (the table's current
 *     painter — set during the draw pass)
 *   realize() @0x500698 (216 B, NON-virtual) — STUB (the decode
 *     pending — it interacts with the rich-text realize)
 *   draw(int x8 ints..., QRegion&, QColorGroup const&, CTextOptions
 *     const&) @0x50e518 (1192 B, NON-virtual — NOT a vtable slot!) —
 *     STUB (the draw cluster). NOTE the signature: **NO QPainter*
 *     param** (_ZN14CTextTableCell4drawEiiiiiiiiR7QRegion...) — the
 *     painter comes from painter() = [table+60].
 *
 * **CTextTable — sizeof == 100 == the vendor's new(100) (parseTable
 * @0x50f364 `li a0,100`)** — CTextCustomItem (24 B) + the fields:
 *   +24 QGridLayout* m_grid24 (the ctor: **new(84)** @0x4fd4cc-d8 —
 *     sizeof(QGridLayout) == 84 + QGridLayout(1, 1, **[this+76]**, 0)
 *     @0x4fd4ec-4fc — the 4-arg (nRows, nCols, space, name) ctor
 *     (qlayout.h:59); stored @0x4fd50c. The dtor D1 @0x4f2b10: if
 *     (grid): the **virtual D0** call (vtable+4 @0x4f2b4c-5c) — ==
 *     `delete m_grid24` with the complete type (the incomplete-type
 *     delete would SKIP the dtor — gcc's note — hence the qlayout.h
 *     include))
 *   +28 QList<CTextTableCell> m_cells28 (the ctor: QGList::QGList() +
 *     the _ZTV5QListI14CTextTableCellE+8 vptr store @0x4fcfa8-fb/
 *     0x4fcfc0-d0; the dtor: the vptr switch + the loader-filled slot +
 *     QGList::D2 — == ~QList() { clear(); } + ~QGList — the member's
 *     automatic destruction; the list OWNS the cells —
 *     QList<CTextTableCell>::deleteItem @0x518164 exists (the del_item
 *     gate — the 8cp pattern))
 *   +60 QPainter* m_painter60 (NO ctor init — the vendor leaves it
 *     UNINITIALIZED; written during the draw pass; read by the cells'
 *     painter() — the skeleton ZEROES it (the defensive deviation,
 *     documented — the 8bv formatter-ctor pattern))
 *   +64 int m_x64 (0 @0x4fd880 — on the align==1 path)
 *   +68 int m_x68 (0 @0x4fd510; a conditional value @0x4fd72c — the
 *     `lbu v0,32(sp)` guard — PENDING)
 *   +72 int m_margin72 (**1** @0x4fd1c8; a toInt overwrite @0x4fd368 —
 *     PENDING the attribute — **passed to the cells' CRichText as the
 *     margin** (@0x515528... the cell ctor's `lw a3... 28(sp)=[table+
 *     72]`) — the table's per-cell text margin)
 *   +76 int m_cellspacing76 (**2** @0x4fcfd4 — the HTML-default-ish
 *     vendor default; the 'cellspacing' toInt overwrite @0x4fd174;
 *     **+= 2 on the border path** @0x4fd4b4-c0 (when m_border80 != 0);
 *     **the QGridLayout's space arg** (@0x4fd4e0); minimumSize subtracts
 *     it from the percent width)
 *   +80 int m_border80 (0 @0x4fd3c0; the 'true' comparison path — 1
 *     (@0x4fdae4 str@5cfa1c 'true'); a toInt path @0x4fdeb0 — the
 *     BORDER flag — PENDING the full attribute mapping)
 *   +84 int m_x84 (NO zero-init found — written ONLY on the border
 *     path: = [76] + [80] (@0x4fd4c4-c8) — the skeleton ZEROES it
 *     (defensive))
 *   +88 int m_x88 (0 @0x4fd514; a toInt overwrite @0x4fdda4 — PENDING
 *     the attribute)
 *   +92 int m_x92 (**1** @0x4fd3bc)
 *   +96 int m_placement96 (0 @0x4fd77c; the **'align' attribute** — 1
 *     (@0x4fd87c) or 2 (@0x4fdc64) — placement() returns it; 2 = RIGHT
 *     (the 8cx registerFloatingItem bool test); 1 = LEFT?? PENDING the
 *     align value mapping)
 *   The ctor @0x4fcf38 (4848 B): the field-init map above + the
 *   attribute scans ('cellspacing' @0x4fcfe4, 'cellpadding' @?, 'border'
 *   x3, 'width' x2, 'align' x2) + the QGridLayout construction + the EH
 *   cleanup region @0x4fdf80-0x4fe228 (the QString temp releases + the
 *   list teardown + the base vptr reset + operator delete(this) —
 *   unreachable in the normal flow — NOT reproduced). The attribute%
 *   field mapping is PARTIAL — the control flow reorders the parses
 *   (the locals at sp+40..88 feed the second-phase field writes) — the
 *   full mapping is PENDING.
 *   The dtor D1 @0x4f2b10 (340 B): the grid D0 + the list teardown +
 *   the base vptr reset (all covered by the member destructions + the
 *   explicit grid delete). D0 @0x4f29bc (340 B) = the deleting variant.
 *   The methods: addCell @0x4f0130 (140 B — DECODED + implemented:
 *   QGList::append(&cells28, cell) + QGridLayout::addMultiCell(cell,
 *   row, row+rowSpan-1, col, col+colSpan-1, **0** align)); adjustCells
 *   (int,int) @0x4f084c (428 B — STUB, the return type unverified);
 *   verticalBreak(int, CTextFlow*) @0x4f09f8 (404 B — STUB, the return
 *   type unverified); draw @0x50e9c0 (2396 B — STUB); realize
 *   @0x500770 (484 B — STUB); resize @0x4f15cc (608 B — STUB — it
 *   overrides the base's m_w16 = arg); the trivial overrides:
 *   placement — [96], noErase — 1, expandsHorizontally — 1, isTable —
 *   1 (the 8cx vtable map). */
class CTextTable;   /* fwd — the cell's +24 back-ptr */

class CTextTableCell : public QLayoutItem
{
public:
    CTextTableCell(CTextTable* table, int row, int col,
                   const QMap<QString, QString>& attr,
                   const QStyleSheetItem* ssItem,
                   const CTextCharFormat& fmt1,
                   const QString& context,
                   const QMimeSourceFactory& factory,
                   const QStyleSheet* ss,
                   const QString& source2,
                   int& state);
        /* vendor @0x51548c (3756 B, 941 inst) — round 8dz,
         * IMPLEMENTED (**THE SOURCE FOUND**: vendor-src qrichtext.cpp:
         * 3005-3053 — transcribed verbatim; the full decode + the
         * member map in crichtext.cpp: the new(156) + the 9-arg CRichText
         * ctor (8dy) with **the margin arg = [table+72] = cellpadding**
         * (the QTextTable member map @qrichtext.cpp:96-118 — the
         * skeleton's m_margin72 IS cellpadding); the colspan/rowspan
         * attr overwrites (str@5d08a8/b0); the bgcolor → new
         * QBrush(QColor(name)); the width parse (the toInt(&b) fixed
         * path vs the stripWhiteSpace + '%' stretch path); the
         * parent→addCell(this) @0x515df4 (the 8cy implementation).
         * **sizeof == 68 == the machine's new(68)** (the align@+4
         * QLayoutItem member + the geom QRect() {0,0,-1,-1} —
         * qrect.h:53). */

    ~CTextTableCell();
        /* vendor D1 @0x503504 (368 B) — IMPLEMENTED (the ownership:
         * the +32 brush, the +28 rich + the MANUAL [cr+4] dict, then
         * the TAIL QLayoutItem::D2 — automatic). */

    virtual QSize sizeHint() const;
    virtual QSize minimumSize() const;
    virtual QSize maximumSize() const;
    virtual QSizePolicy::ExpandData expanding() const;
    virtual void setGeometry(const QRect&);
    virtual QRect geometry() const;
    virtual bool isEmpty() const;
    virtual bool hasHeightForWidth() const;
    virtual int heightForWidth(int) const;
        /* the nine QLayoutItem overrides — ALL DECODED (the 8cy block
         * above) + implemented. The declaration order is IRRELEVANT to
         * the vtable (the inherited slots keep their positions — the
         * compiler overrides in place — the vendor's slots 2-12 match). */

    /* ---- round 8dx: the cell accessors (the vendor qrichtext_p.h:
     * 511-514 — PUBLIC inline; the parseTable's qt_is_cell_in_use
     * uses them; the machine INLINES them to the raw word reads
     * ([cell+36] row, [cell+40] column, [cell+44] rowspan, [cell+48]
     * colspan @0x50fbfc-50fc50 — the skeleton's field map matches) */
    int row() const { return m_row36; }
    int column() const { return m_col40; }
    int rowspan() const { return m_rowSpan44; }
    int colspan() const { return m_colSpan48; }

    QPainter* painter() const;
        /* vendor @0x4effe4 (20 B, const, NON-virtual): return
         * [this+24]+60 = m_table24-—m_painter60. */

    void realize();
        /* vendor @0x500698 (216 B, NON-virtual) — IMPLEMENTED (round
         * 8do; the full decode in crichtext.cpp — the m_flag64 gate;
         * the two doLayout passes (32767 unconstrained → m_w56 =
         * flow->m_x4 + 6; 0 → m_w60 = flow->m_x4 — the preferred vs
         * minimum width pair). The caller: CTextTable::realize
         * @0x500908. */

    void draw(int, int, int, int, int, int, int, int,
              QRegion&, QColorGroup const&, CTextOptions const&);
        /* vendor @0x50e518 (1192 B, NON-virtual — NOT a vtable slot) —
         * round 8dF, IMPLEMENTED (**THE SOURCE FOUND**: qrichtext.cpp
         * :3133-3158 — the QPainter-LESS form (the painter from
         * painter() = [table+60]); the flow-width gate + doLayout,
         * the CTextOptions COPY + the bgcolor paper override, the
         * CRichText::draw recursion (8dC), the erase-under-clip leg.
         * The full decode in the cpp). */

    QRect   m_rect8;      /* +8  — the geometry IS a QRect (x1/y1/x2/y2
                           * — the vendor's Qt QRect member order —
                           * the ctor's default-constructed empty rect
                           * 0/0/—1/—1) */
    CTextTable* m_table24;   /* +24 — the back-ptr (the ctor's a1) */
    CRichText*  m_rich28;    /* +28 — the owned rich text (new(156) +
                              * the CRichText 9-arg ctor; the dtor
                              * teardown + the manual [cr+4] dict) */
    QBrush* m_brush32;       /* +32 — the owned 'bgcolor' brush */
    int m_row36;             /* +36 — addCell's fromRow */
    int m_col40;             /* +40 — addCell's fromCol */
    int m_rowSpan44;         /* +44 — = 1 default; 'rowspan' overwrite */
    int m_colSpan48;         /* +48 — = 1 default; 'colspan' overwrite */
    int m_pct52;             /* +52 — the 'width%' percent (0 = none) */
    int m_w56;               /* +56 — 32767 = "no width"; sizeHint's max
                              * base; the numeric 'width' path */
    int m_w60;               /* +60 — the numeric 'width'; minimumSize's
                              * cap + heightForWidth's base */
    bool m_flag64;           /* +64 Qt's bool hasFixedWidth; — 1 when the numeric 'width' parsed
                              * ok */
};                                   /* sizeof == 68 == the vendor's new(68) */

class CTextTable : public CTextCustomItem
{
public:
    CTextTable(const QMap<QString, QString>& attr);
        /* vendor @0x4fcf38 (4848 B) — round 8dB, IMPLEMENTED
         * (**THE SOURCE FOUND**: vendor-src qrichtext.cpp:2812-2857
         * — transcribed verbatim; the full decode + the member
         * identifications (cellpadding@+72, innerborder@+92, outerborder
         * @+84, stretch@+88, fixwidth@+68, cachewidth@+64, place@+96
         * 1=LEFT/2=RIGHT) in the cpp). */

    ~CTextTable();
        /* vendor D1 @0x4f2b10 (340 B) — the grid delete (the virtual
         * D0 @0x4f2b4c-5c) + the automatic list/base teardown. */

    virtual void draw(QPainter*, int, int, int, int, int, int, int, int,
                      QRegion&, QColorGroup const&, CTextOptions const&);
        /* vendor @0x50e9c0 (2396 B) — round 8dF, IMPLEMENTED
         * (qrichtext.cpp:2919-2964 — the cell walk + the border
         * rendering (qDrawPlainRect/qDrawShadePanel) — the full
         * decode in the cpp). */

    virtual void realize(QPainter*);
        /* vendor @0x500770 (484 B) — IMPLEMENTED (round 8dn; the full
         * decode in crichtext.cpp — the painter store (the m_painter60
         * WRITER — the 8cy "vendor-uninitialized" RESOLVED) + the
         * DPI-scale block (NOT reproduced — the same QPaintDeviceMetrics
         * family as gotoParagraph 8dh / CTextImage::realize) + the
         * per-cell cell→>realize() loop + **m_w16 = 0** (the 8cy
         * "cell-width accumulation" comment CORRECTED). */

    virtual int placement() const { return m_placement96; }
        /* vendor @0x518118 (12 B): return [this+96]. */

    virtual bool noErase() const { return 1; }
        /* vendor @0x518108 (8 B): 1. */

    virtual bool expandsHorizontally() const { return 1; }
        /* vendor @0x518110 (8 B): 1. */

        virtual void resize(QPainter*, int);
        /* vendor @0x4f15cc (608 B) — round 8dF, IMPLEMENTED
         * (qrichtext.cpp:2966-2996 — the stretch/fixwidth width
         * computation + the "play it again, Sam" double layout pass
         * — the full decode in the cpp). */

    virtual bool isTable() const { return 1; }
        /* vendor @0x518124 (8 B): 1. */

    void addCell(CTextTableCell* cell);
        /* vendor @0x4f0130 (140 B) — DECODED + IMPLEMENTED:
         * QGList::append(&m_cells28, cell) (@0x4f0150-60) +
         * QGridLayout::addMultiCell(cell, [c+36], [c+36]+[c+44]-1,
         * [c+40], [c+40]+[c+48]-1, **0**) (@0x4f0164-9c — the 5-int
         * form qlayout.h:87-88 (fromRow, toRow, fromCol, toCol,
         * align=0)). The cell ctor SELF-CALLS it (@0x515df4/0x516ca0).
         */

    void adjustCells(int, int);
        /* vendor @0x4f084c (428 B) — IMPLEMENTED (round 8dn; the full
         * decode in crichtext.cpp — the vertical-break cell adjust:
         * per cell — top() >= y → moveBy(0, delta); else bottom() >=
         * y → setBottom(delta + bottom()); setGeometry; if ANY cell
         * changed → m_h20 += delta). The caller: verticalBreak
         * @0x4f0afc. */

    void verticalBreak(int, CTextFlow*);
        /* vendor @0x4f09f8 (404 B) — IMPLEMENTED (round 8dm; the full
         * decode in crichtext.cpp — the table's line-break against a
         * flow: the grid gate (flow->m_x12 <= 0 → return); the cell
         * loop (geometry().top(); cell->m_rich28->flow() — CRichText
         * IS-A CTextParagraph; sum = y + m_x84 + top; adjustFlow(sum,
         * m_w16, cellspacing*2 + flow->m_x8, true); adjustCells(top,
         * the delta)). The callers: makeLineLayout's table branch
         * @0x500208 + the floating-item walk @0x4fff78 (the return
         * UNUSED — the vendor's is garbage). */

    QGridLayout* m_grid24;      /* +24 — the owned layout (new(84)) */
    QList<CTextTableCell> m_cells28; /* +28 — the owned cells (32 B) */
    QPainter* m_painter60;      /* +60 — the current painter (the cells'
                                 * painter() reads it; NO ctor init in
                                 * the vendor — zeroed defensively) */
    int m_x64;                  /* +64 — **cachewidth** (8dB: the
                                 * source qrichtext.cpp:2855 — the
                                 * LAST store = 0; the 8cy "align==1"
                                 * note SUPERSEDED) */
    int m_x68;                  /* +68 — **fixwidth** (8dB: the
                                 * source — the width attr's toInt(&b)
                                 * b-path; the cell ctor's maxw twin) */
    int m_margin72;             /* +72 — **cellpadding** (8dz/8dB:
                                 * the source qrichtext.cpp:2812-2857 —
                                 * default 1, 'cellpadding' toInt; **the
                                 * cells' CRichText margin** (the cell
                                 * ctor passes it as [table+72]) */
    int m_cellspacing76;        /* +76 — 2 default; 'cellspacing' toInt;
                                 * += 2 on the border path; the grid's
                                 * space arg; minimumSize subtracts it */
    int m_border80;             /* +80 — **border** (8dB: the source
                                 * — 'true' → 1 / toInt; the DPI
                                 * scale in realize — 8dB) */
    int m_x84;                  /* +84 — **outerborder** (8dB: the
                                 * source — = the ADJUSTED cellspacing
                                 * + border, UNCONDITIONAL; the machine
                                 * writes +84 ONLY on the border path
                                 * (8cy) — the skeleton's defensive zero
                                 * + the source's unconditional store
                                 * cover it) */
    int m_x88;                  /* +88 — **stretch** (8dB: the
                                 * source — the width attr's % path
                                 * (stripWhiteSpace + left().toInt())) */
    int m_x92;                  /* +92 — **innerborder** (8dB: the
                                 * source — default 1, NO attr scan;
                                 * the DPI scale in realize — 8dB) */
    int m_placement96;          /* +96 — **place** (8dB: the source —
                                 * PlaceInline=0 / PlaceLeft=1 ("align"
                                 * == "left") / PlaceRight=2 ("right")
                                 * — **the 8cy "1 = LEFT??" RESOLVED**;
                                 * placement() returns it) */
};                                   /* sizeof == 100 == the vendor's new(100) */

/* ---- the round-8cz CTextImage — the fields PROVEN by the inlined
 * ctors + the D1/D0 teardowns + realize/placement/draw; the ctor's
 * TRUE signature and the allocation site are NOT statically discoverable
 * (the three ctor functions @0x50467c / 0x505dfc / ~0x5095b0 are LOCAL,
 * called via the vendor's rld-filled GOT slots (file value 0 — no
 * jal/branch/data/GOT reference exists — scanned exhaustively) —
 * the parse family round).
 *
 * **the layout — sizeof == 56 INFERRED** (the largest proven field is
 * the +52 QString; NO field beyond +52 appears in any decoded function;
 * the vendor's new(N) for the image was NOT statically found — the
 * check below marks the inference):
 *   +0  vptr (_ZTV10CTextImage+8 @0x63cd00 — the ctor stores @0x5046c0-
 *       cc/0x505e40-4c; D1 resets @0x5089f4 — the base _ZTV+8 @0x508b0c)
 *   +4  m_flag4 = 1 (the ctor's FIRST store @0x5046b8-bc — the SAME
 *       pattern as CTextTable's @0x4fcf74-78)
 *   +8  m_x8 = 0 / +12 m_y12 = 0 / **—+16 m_w16 = -1** (@0x5046d4 —
 *       the "auto width" sentinel — the SAME as CTextTable) / +20
 *       m_h20 = 0 (@0x5046d8-e0); +16/+20 REWRITTEN by the ctor's a2/a3
 *       args (a2 —5 stores — +16, a3 —4 — +20) + the 'height'
 *       attribute (str@5d07f8 x2)
 *   +24 **the owned cache-entry pointer** (0 @0x504b04; set on the
 *       global-map hit @0x505310 after the QRegion::subtract @0x5052fc
 *       call; the D1 teardown: ~QPixmap(entry+16) + delete entry — the
 *       ENTRY object carries a QPixmap at +16). The global map: the
 *       .bss QMap (via [0x640000+32496] = [0x647EF0] — the SAME walk
 *       in D1 @0x5089e8 and the 3rd ctor ~0x5095e0) keyed by the +52
 *       src string (— the map walk compares [node+36] vs a0+52 —
 *       _ZltRK7QStringS1_); D1 REMOVES its entry (QMapPrivateBase::
 *       removeAndRebalance). The entry's type/fields = PENDING (the
 *       image-cache cluster); the skeleton models it as an opaque
 *       char* (never set — the ctor stub).
 *   +28 **QPixmap m_pixmap28 — EMBEDDED (16 B)** — the ctor calls
 *       QPixmap::QPixmap() with a0 = this+28 IN PLACE (@0x5046f8-0x504704
 *       — no new — sizeof(QPixmap) == 16 COMPILE-VERIFIED — it
 *       fills +28..+43 with NO gap before the +44 placement); D1: the
 *       ~QPixmap(s5+28) @0x508af0/0x509460 (x2 — the member dtor —
 *       the skeleton's automatic member destruction == it)
 *   +44 **m_placement44** (0 @0x504c58; the 'align' attribute: 'left'/
 *       'right' (str@5ccf28/5ccee0) — 1 (@0x504d50) or 2 (@0x504fc0 —
 *       2 = RIGHT — the 8cx registerFloatingItem bool test; the exact
 *       left/right-to-value mapping PENDING); placement() @0x5180fc
 *       returns it (`lw v0,44(a0)`)
 *   +48 **m_w48 — the width copy** (the ONLY store: = [this+16]
 *       (@0x504d54-60) ON BOTH placement paths — **NO head init —
 *       the vendor leaves it UNINITIALIZED when no placement path runs**
 *       — the skeleton ZEROES it (defensive, documented); realize(p):
 *       if (p) **w = [this+48]** (@0x4f0f90-9c the delay-slot store) —
 *       realize reads it back)
 *   +52 **QString m_src52** (the head: the shared_null acquire — the
 *       [gp-24332] = slot 0x6467d4 = &QString::shared_null ref++ pattern
 *       (@0x504710-3c — `sw v1,52(s4)`); the 'src' (str@5d0800) /
 *       'source' (str@5d0804) attributes — the QString::operator=
 *       path; D1: the inline ~QString (the deleteSelf/shared_null
 *       idiom — QStringData::deleteSelf x6 + makeSharedNull x4 in D1))
 *
 * **the ctor functions**: 0x50467c (the main — ~6.3 KB: the field
 * init + the QPixmap + the QString + the global-map walk + the
 * 'align'/'height'/'src'/'source' parses + the QMimeSourceFactory load
 * — the debug strings 'CTextImage: no mimesource for ' (str@5d0818
 * @0x5057e0) / 'CTextImage: cannot decode ' (str@5d083c @0x505790)
 * + the '%1,%2,%3' format (str@5d080c)); 0x505dfc (the near-identical
 * variant — the same head); ~0x5095b0 (the 3rd variant — the
 * global-map walk FIRST (@0x5095e0 — the style-sheet path?) — it
 * loads [0x6446fc+32496] = the .bss map global). The a2/a3 register
 * args = the width/height (spilled to 160/164(sp) for the inner calls).
 *
 * **the vtable** (_ZTV10CTextImage @0x63cd00 — the 8cx map): the
 * overrides = draw @0x4f1ac0 (1216 B) / realize @0x4f0f68 (360 B) /
 * placement @0x5180fc ([+44]); D1 @0x5089ac (3064 B) / D0 @0x503970
 * (3340 B) — everything else = the BASE slots (breakLine/clearBehind/
 * noErase/expandsHorizontally/ownLine/resize/isTable — the 8cx base
 * impls). **realize(QPainter*) @0x4f0f68 (360 B) partially decoded**:
 * if (p != 0): [this+16] = [this+48] (the w restore); QPaintDeviceMetrics
 * ctor on the painter's device; the device-type check (([?+8] & 0xf) ==
 * 3 @0x4f0fa8-b8); then the double-precision scaling math (cvt.d.w/mul.d
 * on [this+16]/[this+20] + the gp-slot[644730] call family) — STUB
 * (the layout/draw cluster). **draw @0x4f1ac0 (1216 B)** — STUB (the
 * draw cluster — it reads NO field >= +40 — the +28 pixmap via
 * the virtual/inline path + the quad). */
class CTextImage : public CTextCustomItem
{
public:
    CTextImage()
        : m_entry24(0), m_pixmap28(), m_placement44(0), m_w48(0),
          m_src52()
    {
        /* the vendor's ctors are INLINED in the local parse helpers
         * (0x50467c/0x505dfc/~0x5095b0 — the true signature UNKNOWN
         * — the a2/a3 args = width/height). This default ctor applies
         * the PROVEN field values: +4 = 1 (@0x5046b8), the quad 0/0/-1/0
         * (@0x5046cc-e0); the +24 entry = 0 (@0x504b04); the +28 QPixmap
         * default-ctor (@0x5046f8 — the member init); the +44
         * placement = 0 (@0x504c58); the +52 QString = shared_null
         * (@0x504710-3c — the member init). The +48 width copy: the
         * vendor has NO init — zeroed defensively. The base fields
         * come from CTextCustomItem's (Qt's) ctor. */
    }

    ~CTextImage();
        /* vendor D1 @0x5089ac (3064 B) / D0 @0x503970 — Qt 2.3's
         * ~QTextImage (2026-12-18; crichtext.cpp): release the
         * pixmap_map entry for m_src52 (imgId). The "+24 cache entry"
         * reading was wrong: the deleted objects are the map's
         * QMapNode<QString,QPixmapInt> (pm at +16, key at +36) from the
         * inlined QMap::remove; +24 is QRegion* reg (see draw). */

    virtual void draw(QPainter*, int, int, int, int, int, int, int, int,
                      QRegion&, QColorGroup const&, CTextOptions const&);
        /* vendor @0x4f1ac0 (1216 B) — round 8dG, IMPLEMENTED
         * (qrichtext.cpp:263-297 — the null-pixmap cg.dark()
         * placeholder + the Printer-only world-matrix blit (**the
         * logicalDpiY×2 scale quirk**) + the screen blit with
         * the region subtract + the reg unite leg — **reg =
         * (QRegion*)m_entry24 — the +24 member IDENTIFIED: the
         * vendor's QRegion* reg (always 0 in the source — the
         * dead leg transcribed literally)**). The full decode in the
         * cpp. */

    virtual void realize(QPainter*);
        /* vendor @0x4f0f68 (360 B) — IMPLEMENTED (round 8dp; the full
         * decode in crichtext.cpp — the m_w16 = m_w48 restore (the
         * UNCONDITIONAL delay-slot store) + the DPI-scale block
         * REPRODUCED (the 8dp dependency resolution: device() = the
         * [p+4] read — QPainter is NOT polymorphic → pdev@+4; the
         * (lhu[dev+8] & 0xf) == 3 devFlags check via the byte-cast;
         * logicalDpiX/Y = metric(7/8); the /96.0 helper = the double
         * division; the == 3 → scale direction = gotoParagraph's, the
         * OPPOSITE of CTextTable::realize's). */

    virtual int placement() const { return m_placement44; }
        /* vendor @0x5180fc (12 B): `lw v0,44(a0); jr ra` — return
         * [this+44]. */

    char*   m_entry24;     /* +24 — the owned cache-entry pointer (the
                            * global-map hit @0x505310; D1: ~QPixmap
                            * (entry+16) + delete; the type PENDING —
                            * opaque, never set) */
    QPixmap m_pixmap28;    /* +28 — the EMBEDDED pixmap (16 B —
                            * sizeof COMPILE-VERIFIED; the ctor: the
                            * in-place QPixmap() @0x5046f8; D1: the
                            * ~QPixmap(s5+28) @0x508af0 — automatic) */
    int     m_placement44; /* +44 — the 'align' placement (0/1/2; 2 =
                            * RIGHT; placement() returns it) */
    int     m_w48;         /* +48 — the width copy (= [this+16] on the
                            * placement paths; realize restores w from
                            * it; the vendor leaves it UNINITIALIZED w/o
                            * placement — zeroed defensively) */
    QString m_src52;       /* +52 — the 'src'/'source' (the default =
                            * shared_null acquire @0x504710-3c; the
                            * global-map key) */
};                                   /* sizeof == 56 INFERRED (the +52
                                      * QString is the largest proven
                                      * field; the new(N) site not
                                      * statically found) */

/* ---- the round-8cz layout verification: the CTextImage fields + the
 * inferred sizeof (56) + the QPixmap 16 B. ---- */
typedef char crImgSizeChk[(sizeof(CTextImage) == 56) ? 1 : -1];
typedef char crImgPixmapSizeChk[(sizeof(QPixmap) == 16) ? 1 : -1];
typedef char crImgEntryChk[(offsetof(CTextImage, m_entry24) == 24) ? 1 : -1];
typedef char crImgPixmapChk[(offsetof(CTextImage, m_pixmap28) == 28) ? 1 : -1];
typedef char crImgPlaceChk[(offsetof(CTextImage, m_placement44) == 44) ? 1 : -1];
typedef char crImgW48Chk[(offsetof(CTextImage, m_w48) == 48) ? 1 : -1];
typedef char crImgSrcChk[(offsetof(CTextImage, m_src52) == 52) ? 1 : -1];

/* ---- the round-8cy layout verification: the cell 68 B + the table
 * 100 B (the vendor's new() sizes from parseTable @0x50ff08/0x50f364)
 * + the field offsets + QLayoutItem's 8 B. C++98 negative-array checks
 * (gcc 4.1.2 — no static_assert). ---- */
typedef char crLayItemSizeChk[(sizeof(QLayoutItem) == 8) ? 1 : -1];
typedef char crCellSizeChk[(sizeof(CTextTableCell) == 68) ? 1 : -1];
typedef char crCellRectChk[(offsetof(CTextTableCell, m_rect8) == 8) ? 1 : -1];
typedef char crCellTableChk[(offsetof(CTextTableCell, m_table24) == 24) ? 1 : -1];
typedef char crOffParaFmtChk[(offsetof(CTextParagraph, m_fmt8) == 8) ? 1 : -1];
typedef char crParaSizeChk[(sizeof(CTextParagraph) == 124) ? 1 : -1];
typedef char crRtSizeChk[(sizeof(CRichText) == 156) ? 1 : -1];
typedef char crRtCtxChk[(offsetof(CRichText, m_context128) == 128) ? 1 : -1];
typedef char crRtExitChk[(offsetof(CRichText, m_exit152) == 152) ? 1 : -1];
typedef char crCellRichChk[(offsetof(CTextTableCell, m_rich28) == 28) ? 1 : -1];
typedef char crCellBrushChk[(offsetof(CTextTableCell, m_brush32) == 32) ? 1 : -1];
typedef char crCellRowChk[(offsetof(CTextTableCell, m_row36) == 36) ? 1 : -1];
typedef char crCellColChk[(offsetof(CTextTableCell, m_col40) == 40) ? 1 : -1];
typedef char crCellRSChk[(offsetof(CTextTableCell, m_rowSpan44) == 44) ? 1 : -1];
typedef char crCellCSChk[(offsetof(CTextTableCell, m_colSpan48) == 48) ? 1 : -1];
typedef char crCellPctChk[(offsetof(CTextTableCell, m_pct52) == 52) ? 1 : -1];
typedef char crCellW56Chk[(offsetof(CTextTableCell, m_w56) == 56) ? 1 : -1];
typedef char crCellW60Chk[(offsetof(CTextTableCell, m_w60) == 60) ? 1 : -1];
typedef char crCellFlagChk[(offsetof(CTextTableCell, m_flag64) == 64) ? 1 : -1];
typedef char crTblSizeChk[(sizeof(CTextTable) == 100) ? 1 : -1];
typedef char crTblGridChk[(offsetof(CTextTable, m_grid24) == 24) ? 1 : -1];
typedef char crTblCellsChk[(offsetof(CTextTable, m_cells28) == 28) ? 1 : -1];
typedef char crTblPainterChk[(offsetof(CTextTable, m_painter60) == 60) ? 1 : -1];
typedef char crTblSpaceChk[(offsetof(CTextTable, m_cellspacing76) == 76) ? 1 : -1];
typedef char crTblPlaceChk[(offsetof(CTextTable, m_placement96) == 96) ? 1 : -1];

/* ---- the round-8da remaining derived classes: CTextLineBreak +
 * CTextHorizontalLine %s the CTextCustomItem family is now COMPLETE
 * (base + all four derived: CTextTable/CTextImage/CTextLineBreak/
 * CTextHorizontalLine).
 *
 * **CTextLineBreak** %s the exported ctor
 * _ZN14CTextLineBreakC1ERK4QMapI7QStringS1_E @0x4f6dbc (1116 B) %s
 * CTextLineBreak(QMap<QString,QString> const& attr):
 *   +0  vptr (_ZTV14CTextLineBreak+8 @0x63cc90 %s @0x4f6df8-0c)
 *   +4  m_flag4 = 1 (FIRST @0x4f6df0-f4 %s the table/image pattern)
 *   +8  x = 0 / +12 y = 0 / +16 w = -1 (@0x4f6e00-08 — the "auto"
 *       sentinel) / +20 h = 0 (@0x4f6e10-18)
 *   +24 **m_clear24 = 0** (@0x4f6e1c %s the Clear level %s clearBehind()
 *       returns it)
 *   then the 'clear' attribute (str@5d06fc x2 — the TWO map walks:
 *   the find + the value-node access, the vendor's inlined QMap find
 *   idiom): the value's **lower()** (@0x4f6ff8) then the
 *   QString::operator==(char const*) chain: **'left' %s +24 = 1**
 *   (@0x4f7054-74), **'right' %s 2** (@0x4f70f4-7118), **'both' %s 3**
 *   (@0x4f712c-50), **'all' %s 3** (@0x4f7154-7c); no match %s +24
 *   stays 0. The mapping PROVES the Clear enum (the CTextCustomItem
 *   block above). sizeof == 28 INFERRED (the +24 int is the last
 *   proven field; no ctor/D1 write beyond it; the new(N) site is an
 *   rld-slot local %s not statically found).
 *   The overrides (the 8cx vtable map): draw @0x5180f4 (EMPTY %s
 *   `jr ra; nop`), breakLine @0x5180e0 (%s 1), clearBehind @0x5180e8
 *   (%s [this+24]); D1 @0x4f23a4 / D0 @0x4f2444 = the base pattern
 *   (32 B each %s no owned data).
 *
 * **CTextHorizontalLine** %s NO exported ctor %s TWO IDENTICAL local
 * variants @0x4f10d0 / 0x4f110c (~60 B each %s the vendor artifact
 * family): the body = **+20 h = 8** (`li v0,8` — the LINE THICKNESS
 * default!), +4 = 1, +16 = -1, vptr (_ZTV19CTextHorizontalLine+8
 * @0x63ccc8), +8 = 0, +12 = 0, `jr ra` %s **NO fields beyond the
 * base quad** %s sizeof == 24 INFERRED (the base size; no ctor/D1
 * write beyond +20; D1 @0x4f2404 / D0 @0x4f23e4 = the base pattern
 * 32 B). The overrides: realize @0x4f19cc (244 B %s the SAME
 * QPaintDeviceMetrics family as CTextImage::realize %s it reads
 * **[this+20] (the h thickness)** into the double math (@0x4f1a3c
 * `lwc1 $f0,20(s0)`) with the vtable+24 a1 = 8 call @0x4f1a44 %s
 * STUB), draw @0x4f125c (632 B %s STUB, the draw cluster),
 * expandsHorizontally @0x5180d8 (%s 1); everything else = the BASE
 * slots. The h = 8 default is the ONLY class-specific data %s the
 * <hr> line draws 8 px thick by default. */
class CTextLineBreak : public CTextCustomItem
{
public:
    CTextLineBreak(const QMap<QString, QString>& attr);
        /* vendor @0x4f6dbc (1116 B) — round 8dG, IMPLEMENTED
         * (**THE SOURCE FOUND**: qrichtext.cpp:335-347 — the
         * 'clear' attr parse: lower(value) 'left'/'right'/'both'/'
         * all' → m_clear24 = 1/2/3/3 — **the 8da machine
         * mapping CONFIRMED**; the base inits kept (the machine's
         * inlined CTextCustomItem ctor: +4 = 1, quad 0/0/-1/0)). */

    ~CTextLineBreak();    /* out of line (GLOBAL) as in the vendor */
        /* vendor D1 @0x4f23a4 (32 B) = the base pattern (the vptr
         * reset only %s no owned data). */

    virtual void draw(QPainter*, int, int, int, int, int, int, int, int,
                      QRegion&, QColorGroup const&, CTextOptions const&)
    { }
        /* vendor @0x5180f4 (8 B): EMPTY (`jr ra; nop`) %s the <br>
         * draws NOTHING (it only affects the flow %s breakLine/clear
         * Behind). */

    virtual bool breakLine() const { return 1; }
        /* vendor @0x5180e0 (8 B): 1 %s the line break ALWAYS breaks
         * the line (the base breakLine delegates to ownLine() %s
         * expandsHorizontally() = 0 %s the override makes <br> a real
         * break). */

    virtual int clearBehind() const { return m_clear24; }
        /* vendor @0x5180e8 (12 B): return [this+24] %s the Clear level
         * (the formatter's adjustHorizontalMargins input %s the 8cx
         * decode). */

    int m_clear24;   /* +24 %s the Clear level (0 = ClearNone default;
                      * 'left'/'right'/'both'/'all' %s 1/2/3/3) */
};                                   /* sizeof == 28 INFERRED (the +24
                                      * int is the last proven field) */

class CTextHorizontalLine : public CTextCustomItem
{
public:
    CTextHorizontalLine()
    {
        /* the vendor's ctors: the TWO IDENTICAL local variants
         * @0x4f10d0/0x4f110c (~60 B %s no exported ctor; the true
         * signature UNKNOWN %s no observable param use). The PROVEN
         * inits: +4 = 1, **+20 h = 8** (the line-thickness default %s
         * the ONLY class-specific data), +16 = -1, +8 = 0, +12 = 0
         * (the base fields from CTextCustomItem's ctor). */
        m_h20 = 8;
    }

    ~CTextHorizontalLine();    /* out of line (GLOBAL) as in the vendor */
        /* vendor D1 @0x4f2404 (32 B) = the base pattern (no owned
         * data). */

    virtual void draw(QPainter*, int, int, int, int, int, int, int, int,
                      QRegion&, QColorGroup const&, CTextOptions const&);
        /* vendor @0x4f125c (632 B) — round 8dG, IMPLEMENTED
         * (qrichtext.cpp:318-334 — to.erase + the Printer/
         * screen dual path: the QPen(cg.text(), height/8) drawLine
         * vs qDrawShadeLine(…, TRUE, height/8) — the == 3
         * direction confirming the 8dq realize). The full decode in
         * the cpp. */

    virtual void realize(QPainter*);
        /* vendor @0x4f19cc (244 B) — IMPLEMENTED (round 8dq; the full
         * decode in crichtext.cpp — THE DPI-FAMILY FOURTH member: the
         * devFlags == 3 check + the metric(8) V-DPI-ONLY scale of
         * m_h20 (the thickness) via logicalDpiY()/96.0 — the
         * 8dp technique). */

    virtual bool expandsHorizontally() const { return 1; }
        /* vendor @0x5180d8 (8 B): 1 %s the <hr> spans the full width
         * (the base expandsHorizontally = 0). */
};                                   /* sizeof == 24 INFERRED (== the
                                      * base %s NO fields beyond the
                                      * quad) */

/* ---- the round-8da layout verification: the CTextLineBreak 28 B
 * (inferred) + the m_clear24 @+24; the CTextHorizontalLine 24 B
 * (inferred %s == the base). ---- */
typedef char crLBSizeChk[(sizeof(CTextLineBreak) == 28) ? 1 : -1];
typedef char crLBClearChk[(offsetof(CTextLineBreak, m_clear24) == 24) ? 1 : -1];
typedef char crHLSizeChk[(sizeof(CTextHorizontalLine) == 24) ? 1 : -1];

/* ---- the round-8db layout verification: the remodeled formatter
 * members (the 8db block) + sizeof == 112 (unchanged). ---- */
typedef char crFmtSizeChk[(sizeof(CRichTextFormatter) == 112) ? 1 : -1];
typedef char crFmtFlowChk[(offsetof(CRichTextFormatter, m_flow4) == 4) ? 1 : -1];
typedef char crFmtL60Chk[(offsetof(CRichTextFormatter, m_leftMargin60) == 60) ? 1 : -1];
typedef char crFmtR64Chk[(offsetof(CRichTextFormatter, m_rightMargin64) == 64) ? 1 : -1];
typedef char crFmtL68Chk[(offsetof(CRichTextFormatter, m_leftBase68) == 68) ? 1 : -1];
typedef char crFmtR72Chk[(offsetof(CRichTextFormatter, m_rightBase72) == 72) ? 1 : -1];
typedef char crFmtI76Chk[(offsetof(CRichTextFormatter, m_leftIndent76) == 76) ? 1 : -1];
typedef char crFmtY84Chk[(offsetof(CRichTextFormatter, m_yQuery84) == 84) ? 1 : -1];
typedef char crFmtX20Chk[(offsetof(CRichTextFormatter, m_x20) == 20) ? 1 : -1];
typedef char crFmtX40Chk[(offsetof(CRichTextFormatter, m_x40) == 40) ? 1 : -1];
typedef char crFmtX44Chk[(offsetof(CRichTextFormatter, m_x44) == 44) ? 1 : -1];
typedef char crFmtX48Chk[(offsetof(CRichTextFormatter, m_x48) == 48) ? 1 : -1];
typedef char crFmtX8Chk[(offsetof(CRichTextFormatter, m_x8) == 8) ? 1 : -1];
typedef char crFmtX32Chk[(offsetof(CRichTextFormatter, m_x32) == 32) ? 1 : -1];
typedef char crFmtAscChk[(offsetof(CRichTextFormatter, m_ascent24) == 24) ? 1 : -1];
typedef char crFmtDesChk[(offsetof(CRichTextFormatter, m_descent28) == 28) ? 1 : -1];
typedef char crFmtF88Chk[(offsetof(CRichTextFormatter, m_format88) == 88) ? 1 : -1];
typedef char crFmtAlign92Chk[(offsetof(CRichTextFormatter, m_align92) == 92) ? 1 : -1];
typedef char crFmtX36Chk[(offsetof(CRichTextFormatter, m_x36) == 36) ? 1 : -1];
typedef char crFmtX56Chk[(offsetof(CRichTextFormatter, m_x56) == 56) ? 1 : -1];
typedef char crTripleSizeChk[(sizeof(CQtTriple) == 12) ? 1 : -1];
typedef char crFmtS96Chk[(offsetof(CRichTextFormatter, m_scale96) == 96) ? 1 : -1];
typedef char crFmtX104Chk[(offsetof(CRichTextFormatter, m_x104) == 104) ? 1 : -1];


/* ---- the round-8de DISCOVERY: **CRichTextIterator** — the rich-text
 * cursor cluster (NOT yet modeled — the iterator/selection rounds).
 * The exported family: ctor(CRichText&) @0x4fb264 (320 B) / position()
 * const @0x4efe6c (140 B — calls the formatter's position TWICE
 * @0x4efea8/0x4efed0 — the second with `addiu a1,v1,8` @0x4efedc
 * (a1 = sret+8?! — the iterator's own sret juggling)) / format()
 * const @0x4ef910 (68 B) / text() const @0x4f22f0 (180 B) / update()
 * @0x5016f0 (168 B) / lineGeometry() const @0x501798 (604 B — calls
 * the formatter's lineGeometry @0x5017e4/0x501840) / right(bool)
 * @0x5019f4 (1064 B) / goTo(QPoint const&) @0x50227c (960 B — calls
 * the formatter's lineGeometry @0x502384) / goTo(CQtTriple const&)
 * @0x501e1c (300 B). The nested **CRichTextIterator::Item** type +
 * its QList: _ZTV5QListIN17CRichTextIterator4ItemEE @0x63cb98 (44 B);
 * the list ops: D1 @0x4edc70 (140 B) / D0 @0x4edf18 (164 B) / clear
 * @0x4edc54 (28 B) / count @0x4ede68 (12 B) / **deleteItem @0x4edcfc
 * (196 B — the BIGGEST deleteItem in the binary — the Item
 * teardown is non-trivial)**. The CQtTriple link: goTo(CQtTriple
 * const&) + CTextOptions::inSelection(CQtTriple const&) @0x4ef884 +
 * the operator family (< @0x4ef7ec / >= @0x4ef838 / != @0x4ef7a4).
 * The iterator is the CTextEdit selection/draw cluster's companion
 * — round 8dI: **DECLARED + IMPLEMENTED** (see the class below the
 * 8de block). */

/* ---- round 8dI — **CRichTextIterator** — declared + implemented
 * (**THE SOURCE FOUND**: vendor-src qrichtext.cpp:1409-1560 —
 * QRichTextIterator renamed CRichTextIterator in the app build; ALL
 * NINE method symbols match the machine byte-for-byte (ctor
 * _ZN17CRichTextIteratorC1ER9CRichText @0x4fb264 / position
 * @0x4efe6c / right @0x5019f4 / text @0x4f22f0 / format @0x4ef910 /
 * lineGeometry @0x501798 / goTo(QPoint) @0x50227c / goTo(CQtTriple)
 * @0x501e1c / update @0x5016f0) + the QList<CRichTextIterator::Item>
 * family (the vtable _ZTV...4ItemEE @0x63cb98 — the 8de discovery).
 * THE MACHINE LAYOUT (the ctor + method dumps) — **EXACTLY REPRODUCED
 * by the skeleton's declaration order (doc, fc, stack, dirty)**:
 * doc@0 (the reference store `sw a1,0(s0)` @0x4fb2a4) + **4 B
 * PADDING** (the formatter's doubles need 8-alignment) + fc@8 (the
 * formatter ctor called with a0 = this+8 @0x4fb29c; sizeof = 112 —
 * crFmtSizeChk) + stack@120 (**QList<Item> = 32 B** — QGList =
 * qcollection.h {vptr@0, del_item@4} + qglist.h:138-144 {firstNode
 * @8, lastNode@12, curNode@16, **curIndex@20**, numNodes@24,
 * **iterators@28**} → vptr@120 (the _ZTV...4ItemEE+8 store
 * @0x4fb2d0-dc) + del_item@124 (the inlined setAutoDelete `sb s2,
 * 124(s0)` @0x4fb2d4) + firstNode@128 + **lastNode@132** (the
 * format() getLast() leg reads [this+132] @0x4ef910 — 120+12 ≡) +
 * curNode@136 + curIndex@140 + numNodes@144 + iterators@148 — the
 * @144/@148 pair is touched ONLY via the QGList library methods
 * (hence the machine's weak QList<Item> count/deleteItem/clear
 * symbols) + **dirty@152** (the ctor `sb s2,152(s0)` @0x4fb2fc
 * AFTER gotoParagraph + update's `sb zero,152(s1)` @0x501780 +
 * right's `sb v0,152(a0)` @0x501a38 + lineGeometry's `lbu v0,152
 * (a1)` @0x5017d4 — the BYTE accesses throughout). The checks below
 * PROVE the skeleton lands on the same offsets. The vendor's free
 * `bool operator>(const QRichTextIterator&, const QRichTextIterator&)`
 * (qrichtext_p.h:569) — NOT exported by the machine → dead vendor
 * code, NOT reproduced. */
class CRichTextIterator
{
public:
    CRichTextIterator(CRichText& document);

    CQtTriple position() const;
    QString text() const;
    QRect lineGeometry() const;
    CTextCharFormat* format() const;
    CTextParagraph* outmostParagraph() const { return m_fc8.m_rt0; }

    bool goTo(const QPoint& pos);
    void goTo(const CQtTriple& position);
    bool right(bool doFormat = TRUE);

/* round 8dI note: the source declares Item + the data members
 * PRIVATE (qrichtext_p.h:556-567) — the skeleton makes them PUBLIC
 * (the house style: every other skeleton class has public members —
 * the cross-object accesses (m_table24->m_painter60 in 8dF etc.)
 * require it; the offsetof layout checks below also require public
 * access under gcc 4.1.2). */
public:
    struct Item {
        Item(const CRichTextFormatter& cur, QList<CTextTableCell>& cells)
            : fc(cur), it(cells)
        {}
        CRichTextFormatter fc;
        QListIterator<CTextTableCell> it;
    };
    CRichText& m_doc0;              /* +0 — the document reference */
    CRichTextFormatter m_fc8;       /* +8 — the MAIN formatter (the
                                     * +4 gap = the alignment padding) */
    QList<Item> m_stack120;         /* +120 — the table-descent stack
                                     * (setAutoDelete(TRUE)) */
    bool m_dirty152;                /* +152 — the layout-dirty flag
                                     * (the machine: the BYTE accesses
                                     * @0x4fb2fc/0x501780/0x501a38/
                                     * 0x5017d4 — EXACT — the checked
                                     * below) */
    void update();
};

typedef char crIterStackChk[(offsetof(CRichTextIterator, m_stack120) == 120) ? 1 : -1];
typedef char crIterDirtyChk[(offsetof(CRichTextIterator, m_dirty152) == 152) ? 1 : -1];
#endif /* CRICHTEXT_H */