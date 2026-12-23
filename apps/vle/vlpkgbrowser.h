#ifndef VLPKG_BROWSER_H
#define VLPKG_BROWSER_H

/* ==================================================================
 * VLPkgBrowser — the package browser (the "open all" dialog:
 * procOpenAllClick creates it lazily with objectName "all", 280-byte
 * object). Round 8a (2026-12-16): class skeleton + C1
 * INSTRUCTION-LEVEL; the method bodies are PENDING (decode rounds
 * 8b+).
 *
 * ---- Vendor map (17 exports, ~17 KB) --------------------------------
 *   C1(QWidget*, char const*) @0x4cd738 (248 B)   INSTRUCTION-LEVEL
 *   D0 @0x4cbb44 (240 B) / D1 @0x4cbc34 (216 B)   [skeletons]
 *   showFileBrowser()   @0x4cb9d8  (192 B)        CALL-FLOW-LEVEL
 *   procTitleButtonClicked() @0x4cba98 (172 B)    fragments (below)
 *   showEvent(QShowEvent*) @0x4cbde4 (260 B)      [skeleton]
 *   addPackageToView(QString const&) @0x4cbee8 (368 B) [skeleton]
 *   initIconView()      @0x4cc34c  (916 B)        [skeleton]
 *   procSearchPkg()     @0x4cc6e0 (1564 B)        done 8g
 *   initTitleWidgets()  @0x4cccfc (1924 B)        [skeleton]
 *   initUI()            @0x4cd480  (696 B)        [skeleton — 8b]
 *   loadPkgFromConfig() @0x4cd928 (1520 B)        [skeleton — NK2Config]
 *   procLoadPkg()       @0x4cdf18  (240 B)        [skeleton]
 *   addOnePackage(QString const&) @0x4ce008 (1220 B) [skeleton]
 *   toProcSearchPkg()   @0x4ce4cc (3584 B)        [skeleton — biggest]
 *   procIconViewItemClicked(QIconViewItem*)
 *       @0x4cf2cc (3216 B)                        [skeleton — note the
 *                           QIconViewItem* (NOT QListViewItem*) — the
 *                           icon-view family + PKGIconViewItem
 *                           @0x4d01a4 (1148 B)]
 *   staticMetaObject @0x5c0a48 (740 B), tr @0x5c0d88, initMetaObject
 *   @0x5c0de4                                          — moc territory.
 *
 * ---- C1 @0x4cd738 decoded (INSTRUCTION-LEVEL) -----------------------
 *   NK2Dialog(parent, name, 1, true, 0) — the same 5-arg form as
 *   VLFileBrowser's ([0x644??] slot = NK2Dialog::C1).
 *   vtable stores: [this] = _ZTV12VLPkgBrowser+8, [this+36] = _ZTV+452
 *   (secondary), [this+168] = _ZTV+496 — the nk2 MI pattern.
 *   Members (vendor offsets):
 *     +236  the own button (procTitleButtonClicked compares [this+32]
 *           against it — the up/load button)
 *     +244  **NK2Config m_config** — NK2Config::C1 @0x4463e4
 *           constructed at this+244 (@0x4cd784/0x4cd7a0)
 *     +272  the nested dialog pointer (showFileBrowser execs it)
 *   Then initUI() (@0x4cd7b0).
 *
 * ---- showFileBrowser @0x4cb9d8 (192 B) CALL-FLOW-LEVEL --------------
 *   v0 = ((NK2Dialog*)[this+272])->exec(true)   (@0x4cb9f8 — the
 *                                                NK2Dialog::exec(bool)
 *                                                @0x43a778)
 *   if (v0 == 1) → 0x4cba74 (the accept path — pending)
 *   else: vtable[101](this) = QDialog::accept (@0x4cba20 — the
 *         VLE _ZTV12VLPkgBrowser reloc @0x64347c; 8i correction);
 *         if ([this+272]) → its vtable[1] = D0 (@0x4cba40) — the
 *         nested dialog is DELETED; [this+272] = 0 (@0x4cba5c)
 *   tail: losetuploop()  (@0x4cb960... — vlfile.cpp's round-2
 *         function @0x4c26b8 — detach loop devices 0..7)
 *
 * ---- procTitleButtonClicked @0x4cba98 (172 B) fragments -------------
 *   qDebug("%s", "procTitleButtonClicked" @0x5cf9cc);
 *   if ([this+32] == [this+236]) → the {func,X} pair dispatcher
 *   @0x63CBB8 (the VLFileBrowser pattern — X = 0 → direct tail; the
 *   pair's func pending the initTitleWidgets round).
 * ================================================================== */

#include "vldeps.h"        /* NK2Dialog, NK2Config */

class QIconViewItem;
class QIconView;
class QShowEvent;

class VLPkgBrowser : public NK2Dialog
{
    Q_OBJECT
public:
    VLPkgBrowser(QWidget* parent, const char* name = 0);
    ~VLPkgBrowser();
              /* vendor D0 @0x4cbb44 (240 B) / D1 @0x4cbc34 (216 B) —
               * INSTRUCTION-LEVEL (8j): losetuploop() + the member/
               * base dtor chain. */

public slots:
    void procTitleButtonClicked();
              /* @0x4cba98 (172 B) — INSTRUCTION-LEVEL (8j): the 刷新
               * button tails procSearchPkg via the {func,X} pair
               * @0x63CA88 = {procSearchPkg, 0}. */
    void procSearchPkg();  /* @0x4cc6e0 (1564 B) — INSTRUCTION-LEVEL (8g) */

private slots:
    void procLoadPkg();
              /* @0x4cdf18 (240 B) — skeleton. A SLOT — showEvent's
               * singleShot(50, this, "1procLoadPkg()") (the empty-view
               * auto-populate) targets it. */
    void procIconViewItemClicked(QIconViewItem*);
              /* @0x4cf2cc (3216 B) — INSTRUCTION-LEVEL (8i). */
    void addOnePackage(const QString&);
              /* @0x4ce008 (1220 B) — INSTRUCTION-LEVEL (8e). A SLOT —
               * toProcSearchPkg's connect(dlg, SIGNAL(oneFileHaveFound
               * (const QString&)), this, "1addOnePackage(const QString
               * &)") @0x4ce554 targets it through the meta-object
               * (the vendor string's " &" spacing normalizes away —
               * qt_rmWS). */
    void showFileBrowser();
              /* @0x4cb9d8 (192 B) — CALL-FLOW-LEVEL (below). A SLOT —
               * showEvent's singleShot(0, this, "1showFileBrowser()")
               * targets it through the meta-object. */
    void toProcSearchPkg();
              /* @0x4ce4cc (3584 B) — CALL-FLOW-LEVEL (8h). A SLOT —
               * procSearchPkg's singleShot(10, this,
               * "1toProcSearchPkg()") targets it. */

protected:
    void showEvent(QShowEvent*);
              /* @0x4cbde4 (260 B) — skeleton, 8b. */

private:
    void initUI();         /* @0x4cd480 (696 B) — skeleton, 8b */
    void initIconView();   /* @0x4cc34c (916 B) — INSTRUCTION-LEVEL (8f) */
    void initTitleWidgets();/* @0x4cccfc (1924 B) — INSTRUCTION-LEVEL (8j) */
    int  addPackageToView(const QString&);
                           /* @0x4cbee8 (368 B) — INSTRUCTION-LEVEL
                            * (8e): 1 = added, 0 = invalid pkg. */
    void loadPkgFromConfig();
                           /* @0x4cd928 (1520 B) — INSTRUCTION-LEVEL
                            * (8f): clear + PACK_NUM loop. */

    QWidget*    m_ownButton;  /* vendor +236 — procTitleButtonClicked's
                                 comparison target */
    QIconView*  m_iconView;   /* vendor +240 — initUI: new(196)
                                 QIconView(this, 0, 0), move(0,0),
                                 setFixedSize(320, 214) */
    NK2Config   m_config;     /* vendor +244 — C1 constructs it (declared
                                 after m_iconView; the order was swapped,
                                 2026-12-18) */
    NK2Dialog*  m_nested;     /* vendor +272 — showFileBrowser execs it,
                                 D0s it on non-accept, clears it */
    unsigned char m_flag276;  /* vendor +276 — initUI zeroes it
                                 (sb zero,276 @0x4cd4c0); the setter's
                                 pending */
};

#endif /* VLPKG_BROWSER_H */