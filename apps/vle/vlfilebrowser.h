#ifndef VLFILEBROWSER_H
#define VLFILEBROWSER_H

/* ==================================================================
 * VLFileBrowser — the package file browser (the virtuallab file
 * dialog). Round 6a (2026-12-16): class skeleton + ctor
 * INSTRUCTION-LEVEL; the method bodies are PENDING (decode rounds
 * 6b+). Vendor map (12 methods, ~12.5 KB):
 *
 *   C1(VLPackage*, QWidget*, char const*) @0x4dc2c8 (432 B)
 *       INSTRUCTION-LEVEL (below).
 *   D1 @0x4dbe0c (420 B) / D0 @0x4dbfb0 (396 B)   [skeletons]
 *   initUI()            @0x4da374  (520 B)        [skeleton — 6b]
 *   initIconView()      @0x4d99dc  (568 B)        [skeleton — 6b]
 *   initTitleWidgets()  @0x4d9c14 (1888 B)        [skeleton — 6b]
 *   loadItem(VLNodeItem&) @0x4da8e4 (2656 B)      [structure — 6b:
 *       QGList local + new + QListView::ensureItemVisible +
 *       QGList::locate + QListView::childCount + QDomNode::isNull +
 *       QListView::firstChild walks + verticalScrollBar/setValue +
 *       the QList<T>::clear quirk slot [0x644d9c] + QGList dtors ×3
 *       + QString copy/== ×6/×4 + QListView::currentItem/itemPos +
 *       operator delete — the icon-view rebuild from the XML tree]
 *   procUp()            @0x4db344  (728 B)        [skeleton]
 *   procEnter()         @0x4dbbd4  (136 B)        [skeleton]
 *   keyPressEvent       @0x4db61c   (84 B)        [skeleton]
 *   procTitleButtonClicked() @0x4d9930 (172 B)    [skeleton — slot]
 *   procIconViewItemClicked(QListViewItem*) @0x4db670 (1380 B)
 *                                               [skeleton — slot]
 *   staticMetaObject @0x5c11f8 (520 B), tr @0x5c145c (92 B),
 *   initMetaObject @0x5c14b8 (176 B)             — moc territory.
 *
 * ---- C1 @0x4dc2c8 decoded (INSTRUCTION-LEVEL) ----------------------
 *   NK2Dialog(parent, name, 1, true, 0) — the vendor's mangled form
 *   takes (QWidget*, char const*, char, bool, uint); the reconstruction
 *   NK2Dialog ctor takes (uint flags, ...) — same values.
 *   vtables: [this] = _ZTV13VLFileBrowser+8 (primary),
 *   [this+36] = _ZTV+452 (secondary — the MI pattern of the nk2
 *   classes), [this+168] = _ZTV+496 (a THIRD vtable pointer at +168 —
 *   the NMQDialog/NK2Dialog interface chain; pending the init rounds).
 *   Members (vendor offsets):
 *     +244  VLPackage* m_pkg          (s4 = the ctor's first arg)
 *     +248  QList<VLNodeItem> m_items — QGList::QGList(this+248)
 *            (@0x4dc344) then the QList<VLNodeItem> vtable
 *            (_ZTV5QListI10VLNodeItemE+8) stored @0x4dc360 — the
 *            QList<T>-with-own-vtable pattern (QGList : QCollection,
 *            polymorphic).
 *     +280  VLNodeItem m_root — VLNodeItem::VLNodeItem(this+280)
 *            (@0x4dc364, the DEFAULT ctor — the ""×3 asymmetry).
 *   Then: initUI() (@0x4dc374) and **loadItem(m_root)** (@0x4dc38c —
 *   the ctor loads the root node's children into the list/icon view).
 *
 * ---- Cross-round connections ---------------------------------------
 *   loadItem consumes VLPackage::getItemListByNode (@0x4d4d58 —
 *   structure decoded round 4g: the grade/chapter/section/item tree
 *   walk + the content-doc load) and the parseTagConfig tag list
 *   (@0x4d2fdc structures, round 4g) — the 6b round lights both up.
 *   The +248 list holds the VLNodeItem tree; the icon view (QListView
 *   of initIconView) mirrors it; procIconViewItemClicked/procEnter/
 *   procUp navigate it (VLPkgBrowser/VLMainWnd connect strings).
 * ================================================================== */

#include "vldeps.h"        /* VLNodeItem, VLPackage, NK2Dialog, vleLoadPixmap */
#include "nk2skinbutton.h" /* the up button */

#include <qlist.h>
#include <qlistview.h>
#include <qstring.h>

class QListViewItem;
class QKeyEvent;

class VLFileBrowser : public NK2Dialog
{
    Q_OBJECT
public:
    VLFileBrowser(VLPackage* pkg, QWidget* parent, const char* name = 0);
    ~VLFileBrowser();
              /* vendor D1 @0x4dbe0c (420 B) / D0 @0x4dbfb0 (396 B) —
               * skeletons: the member cleanup list comes with 6b. */

public slots:
    void procIconViewItemClicked(QListViewItem*);
              /* @0x4db670 (1380 B) — the icon-view item activation;
               * skeleton. */
    void procEnter();        /* @0x4dbbd4 (136 B) — skeleton */
    void procUp();           /* @0x4db344 (728 B) — skeleton */
    void procTitleButtonClicked();
              /* @0x4d9930 (172 B) — the titlebar buttons (NK2Dialog's
               * title-button interface); skeleton. */

protected:
    void keyPressEvent(QKeyEvent*);
              /* @0x4db61c (84 B) — skeleton. */

private:
    void initUI();           /* @0x4da374 (520 B) — CALL-FLOW-LEVEL (6b) */
    void initIconView();     /* @0x4d99dc (568 B) — INSTRUCTION-LEVEL (6b) */
    void initTitleWidgets(); /* @0x4d9c14 (1888 B) — CALL-FLOW-LEVEL (6b;
                                the up button + cleanup paths) */
    void loadItem(VLNodeItem& node);
                             /* @0x4da8e4 (2656 B) — structure decoded
                              * (header); body 6b. */

    NK2SkinButton*  m_upButton;   /* vendor +236 — the 向上 (up) button
                                     on customBar(); initTitleWidgets */
    QListView*       m_view;      /* vendor +240 — the icon view
                                     (initUI: new QListView(this, 0)) */
    VLPackage*          m_pkg;    /* vendor +244 */
    QList<VLNodeItem>   m_items;  /* vendor +248 (QGList 32 B + the
                                     QList<VLNodeItem> vtable) */
    VLNodeItem          m_root;   /* vendor +280 — the root node; the
                                     ctor calls loadItem(m_root) */
    /* +36/+168 secondary vtable pointers + the icon-view/title-widget
     * members: with initIconView/initTitleWidgets (6b). */
};

#endif /* VLFILEBROWSER_H */