#ifndef VLINSTRUCTOR_H
#define VLINSTRUCTOR_H

/* ==================================================================
 * VLInstructor — the experiment ("lab") instructor window: the app's
 * core view — opened when the user activates a package item
 * (VLFileBrowser::procIconViewItemClicked's ITEM path, objectName
 * "vlinstructor" @0x5cfd7c). Round 7a (2026-12-16): class skeleton +
 * ctor CALL-FLOW-LEVEL; the method bodies are PENDING (decode rounds
 * 7b+).
 *
 * ---- Vendor map (10 exports, ~12.9 KB) ------------------------------
 *   C1(QString&, bool, VLPackage*, QWidget*, char const*)
 *       @0x4e2468 (1960 B) — CALL-FLOW-LEVEL (below)
 *   D1 @0x4e33b8 (2068 B) / D0 @0x4e3bcc (2048 B)   [skeletons]
 *   initTabBar()   @0x4dcb80  (408 B)               [skeleton — 7b]
 *   initUI()       @0x4ddb54 (2280 B)               [identical]
 *   procEnterLab() @0x4de43c (3540 B)               [skeleton — 7b;
 *                           the biggest method — the lab entry action]
 *   procSelectTab(int) @0x4e202c (328 B)            [skeleton — 7b]
 *   staticMetaObject @0x5c18c8 (380 B), tr @0x5c1aa0 (92 B),
 *   initMetaObject @0x5c1afc (176 B)                — moc territory.
 *
 * ---- C1 @0x4e2468 decoded fragments (round 7a) ----------------------
 *   Base: NK2Dialog(parent, name, 1, true, 0) — the [0x647648] slot =
 *   NK2Dialog::C1 @0x43b1ec (verified: file value 0x43b1ec); the same
 *   (QWidget*, char const*, char, bool, uint) form as VLFileBrowser's.
 *   vtable stores: primary + secondary (the nk2 MI pattern).
 *   Members (fragment-level):
 *     - QString member = the first arg (QString::operator= @0x4e2528)
 *       — the LAB PATH;
 *     - QString member = path + ".xml" (@0x4e2548-0x4e2580: copy +
 *       fromLatin1(".xml") @0x5cf4e8 + operator+=) — the XML path;
 *     - SIX QString members = "" (@0x4e25f4-0x4e2654 —
 *       QString::operator=(const char*) with "" @0x5cf380, ×6);
 *     - a byte flag = 1 (@0x4e266c [s2+24]) + a QList clear via the
 *       [0x644d9c] quirk slot (@0x4e2670-678, a0 = s2+16) — s2's
 *       object PENDING (a +16-QList/+24-byte-flag structure);
 *     - &QString::shared_null loaded (@0x4e24c4 [0x6467d4]) for the
 *       member null-inits;
 *     - **initUI(this)** (@0x4e2690 — the [0x6462B8] slot = 0x4ddb54,
 *       file value verified);
 *     - QGList dtors ×2 (@0x4e27d4/0x4e2bdc — temporary lists, likely
 *       the tag/content scratch) + QString cleanup tails.
 *   The bool arg (s4 = a1... the 2nd param) and the VLPackage* (s1 =
 *   a3) storage sites: PENDING (the ctor's mid-section).
 *
 * ---- Cross-round connections ---------------------------------------
 *   The ITEM path of VLFileBrowser::procIconViewItemClicked builds
 *   mountDir + " -o loop " + "/" and opens this class with objectName
 *   "vlinstructor" — the ITEM-path round wires the construction call.
 * ================================================================== */

#include "vldeps.h"        /* NK2Dialog, VLPackage, tagRubric */
#include "nk2tabbar.h"     /* round 8k: the +304 tab bar */
#include "ctextedit.h"     /* round 8l: the +244 rich-text area */

#include <qstring.h>

class VLInstructor : public NK2Dialog
{
    Q_OBJECT
public:
    VLInstructor(QString& path, bool b, VLPackage* pkg,
                 QWidget* parent = 0, const char* name = 0);
    ~VLInstructor();
              /* vendor D1 @0x4e33b8 (2068 B) / D0 @0x4e3bcc (2048 B)
               * — SCANNED (8p): vtable resets + rubric-list clears +
               * QString/QGList teardown + operator delete — pure
               * RAII; no non-RAII action (the cpp documents). */

private slots:
    void procEnterLab();
              /* @0x4de43c (3540 B) — CALL-FLOW-LEVEL (8n): the .vle
               * check + the recent-list add + showMainWindow(GBK path).
               * initUI's connect target (verified 8l). */
    void procSelectTab(int);
              /* @0x4e202c (328 B) — INSTRUCTION-LEVEL (8m): the tab
               * selection — m_textEdit->setText(converRichText(…)).
               * initUI's connect target (verified 8l). */

private:
    void initUI();         /* @0x4ddb54 (2280 B) — CALL-FLOW-LEVEL
                              (8l; the content-load tail pending) */
    void initTabBar();     /* @0x4dcb80 (408 B) — INSTRUCTION-LEVEL
                              (8m): the rubric→registry→tab-bar walk */

    /* ---- the member map (round 8k — the 7a "six '' members + s2
     * structure" resolved):
     *   +236 m_path   — the lab path (ctor arg 1; the manual d-store
     *                   + refcount++ @0x4e2508, the redundant
     *                   operator= @0x4e2530; the null-path guard
     *                   @0x4e24f4 → QString::makeSharedNull @0x4e2700
     *                   = the null-safe copy our QString assignment
     *                   covers natively)
     *   +240 m_b      — ctor arg 2 (the BYTE store sb @0x4e2540)
     *   +248 m_rubric — the tagRubric member (ctor @0x4e4dcc; the
     *                   7a "s2 object": its +16 = the FIFTH QString
     *                   (the reset path's "" ×5 = str1..str5), its
     *                   +20 = the embedded QGList (the 7a "QList
     *                   clear via [0x644d9c]" = QGList::clear — the
     *                   slot runtime-probed = libqte 0x1371ec), its
     *                   +24 = the QGList's del_item byte (= 1 in the
     *                   reset path))
     *   +300 m_pkg    — ctor arg 3 (@0x4e253c)
     *   +304 m_tabBar — the NK2TabBar* (initTabBar's appendItem
     *                   target; initUI creates it — pending)
     * The 7a "path + .xml member" was WRONG: the ".xml" string
     * (@0x4e2548-0x4e2588: m_path copy + fromLatin1(".xml") +
     * operator+) is a TEMPORARY (sp+36) fed to parseRubric and
     * released in the cleanup tail @0x4e2698 — no member. */
    QString     m_path;     /* +236 */
    bool        m_b;        /* +240 (the vendor's byte) */
    CTextEdit*  m_textEdit; /* +244 — initUI's new(196) CTextEdit */
    tagRubric   m_rubric;   /* +248 — str4 @+260 = the initUI caption
                               base (the lab title, parseRubric-filled) */
    VLPackage*  m_pkg;      /* +300 */
    NK2TabBar*  m_tabBar;   /* +304 */
};

#endif /* VLINSTRUCTOR_H */