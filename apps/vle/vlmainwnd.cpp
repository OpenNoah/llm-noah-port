/* VLMainWnd — round 3b reconstruction. Decoded from the vendor bin/VLE
 * (vendor addresses in comments; gp = 0x64c6e0). The vendor's trace
 * lines name its own source file: ../vlpublic/pkgbrowser/vlmainwnd.cpp
 * (lines 160/171/178 for the three button procs — reproduced verbatim).
 *
 * FIDELITY: every body is INSTRUCTION-LEVEL as of round 4 — ctors,
 * dtor, closeEvent, the four proc* handlers, loadRecent,
 * procRecentClicked (item field roles [caption, pkg, labfile], the
 * pkg-join + rejoin structure) and initUI (the three-state button
 * pixmaps, the vtable-resolved widget configuration sequence, the
 * SIGNAL/SLOT macro strings, the setFocusPolicy pointer quirk). The
 * deferred procDirectLoadFile connection lives in ctor2's
 * QTimer::singleShot(0).
 *
 * GBK string literals are byte-exact from the vendor .rodata (the app
 * is GBK throughout; tr() receives the raw bytes like the vendor's). */

#include "vlmainwnd.h"
#include "vldeps.h"
#include "vlfilebrowser.h"  /* round 6a: VLFileBrowser class */
#include "vlpkgbrowser.h"   /* round 8a: VLPkgBrowser class */

#include <qnamespace.h>   /* Qt 2.3: qDebug/qWarning */
#include <qfile.h>
#include <qlistview.h>
#include <qheader.h>      /* QListView::header()->hide() */
#include <qapplication.h>
#include <qtextcodec.h>
#include <qtimer.h>       /* ctor2's deferred procDirectLoadFile */

/* vlfile.cpp layer (round 2) — app-internal free symbols, no header. */
extern QString VLE_DEFAULT_DIR;
extern QString gs_Caption;
extern QString gs_flashHelp;
extern QString CONFIG_PATH;
void losetuploop();

/* the vendor's trace macro (button procs):
 * qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlmainwnd.cpp", LINE, FUNC) */
#define VL_TRACE(line) \
    qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlmainwnd.cpp", line, __func__)

/* GBK literals (vendor .rodata addresses in comments) */
#define GBK_NEWLAB   "\xb4\xb4\xbd\xa8\xd0\xc2\xca\xb5\xd1\xe9"            /* 创建新实验 @0x5cf734 */
#define GBK_OPENEX   "\xb4\xf2\xbf\xaa\xca\xb5\xd1\xe9\xb7\xb6\xc0\xfd"    /* 打开实验范例 @0x5cf740 */
#define GBK_GUIDE    "\xd1\xa7\xcf\xb0\xd6\xb8\xd2\xfd"                    /* 学习指引   @0x5cf750 */
#define GBK_NOFILE   "\xca\xd4\xd1\xe9\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda" /* 试验文件不存在 @0x5cf624 */
#define GBK_NOPKG    "\xca\xfd\xbe\xdd\xb0\xfc\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda" /* 数据包文件不存在 @0x5cf610 */
#define GBK_NOHELP   "\xd1\xa7\xcf\xb0\xd6\xb8\xd2\xfd\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda!" /* 学习指引文件不存在! @0x5cf5d4 */

/* ------------------------------------------------------------------ */
/* construction / destruction */
/* ------------------------------------------------------------------ */

/* vendor @0x4ca29c (368 B): NK2DialogC2(this, parent, name, 1, 1, 0)
 * → flags=1 (taskbar hidden), modal=1, f=0; m_path = null then
 * operator=(const char*, "") (@0x4ca328); initUI() (@0x4ca348).
 * NO singleShot (m_path = "" folds the ctor2 condition away) and NO
 * explicit m_pkgBrowser = 0 (initUI zeroes +252 @0x4c8f70). */
VLMainWnd::VLMainWnd(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{
    m_path = "";                   /* +256 — operator=(const char*) */
    initUI();
}

/* vendor @0x4c9d1c (704 B): mangled C1EPKcP7QWidgetS1_ with S1_ = PKc
 * (the vendor's gcc substitutes the first param) → the signature is
 * (const char* path, QWidget* parent, const char* name). Same
 * NK2DialogC2(this, parent, name, 1, 1, 0); m_path =
 * codecForName("GBK")->toUnicode(param1) — path arrives GBK-encoded;
 * param3 = the dialog objectName. (An earlier notes §12a claim of a
 * "type-confused QWidget* name slot" was WRONG — corrected in §12h.) */
VLMainWnd::VLMainWnd(const char *path, QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{
    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    m_path = gbk->toUnicode(path); /* +256 @0x4c9dd8-0x4c9df8 */
    initUI();                      /* @0x4c9e44 */
    /* The deferred direct-load (@0x4c9e9c): a 0-ms timer fires
     * procDirectLoadFile() on the next event-loop pass — THAT is how
     * the slot connects (no QObject::connect exists for it; the
     * "1procDirectLoadFile()" string @0x5cf6ec is referenced only
     * here — and in the vendor's C2 mirror @0x4ca164). */
    if (m_path != "")
        QTimer::singleShot(0, this, SLOT(procDirectLoadFile()));
}

/* vendor D0 @0x4c61d4 / D1 @0x4c6344 / D2 @0x4c64a0 (identical):
 * virtual-delete m_pkgBrowser (+252), release m_path (compiler),
 * NK2Dialog dtor. */
VLMainWnd::~VLMainWnd()
{
    if (m_pkgBrowser) {
        delete m_pkgBrowser;
        m_pkgBrowser = 0;
    }
}

/* ------------------------------------------------------------------ */
/* closeEvent @0x4c58a0 (28 B) — pure tail-call NK2Dialog::closeEvent */
/* ------------------------------------------------------------------ */

void VLMainWnd::closeEvent(QCloseEvent *e)
{
    NK2Dialog::closeEvent(e);
}

/* ------------------------------------------------------------------ */
/* procDirectLoadFile @0x4c58bc (924 B) — INSTRUCTION-LEVEL.
 * A moc SLOT (shared meta-string table @0x5d3cdc+: connected as the
 * listview's returnPressed target — see initUI). */
/* ------------------------------------------------------------------ */

void VLMainWnd::procDirectLoadFile()
{
    VLPackage *pkg = new VLPackage(m_path);
    int err = pkg->isValidPkg();
    if (err != 0) {
        /* message("", tr(VLPKG_ERROR_MSG[err]), QString(), 0, 0) */
        NK2MessageBox::message(QString(""),
                               tr(VLPKG_ERROR_MSG[err]),
                               QString(), 0, 0);
        delete pkg;
        return;
    }
    VLFileBrowser *b = new VLFileBrowser(pkg, this, "vlfilebrowser"); /* @0x5cf59c */
    b->exec(true);              /* NK2Dialog::exec(devirtualised target) */
    delete b;
    delete pkg;
    losetuploop();              /* vlfile.cpp: detach /dev/loop0..7 */
}

/* ------------------------------------------------------------------ */
/* procFlashHelpClick @0x4c5c58 (1404 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

void VLMainWnd::procFlashHelpClick()
{
    VL_TRACE(178);
    QString s = VLE_DEFAULT_DIR;
    s += gs_flashHelp;                 /* 电学帮助.nwf */
    QFile f(s);
    if (!f.exists()) {
        /* vendor dead code: t is always "", so this warns and returns;
         * the s = t fallback never runs */
        QString t("");
        if (t == "") {
            NK2MessageBox::warning(this, QString(""), tr(GBK_NOHELP),
                                   QString(), QString(),
                                   QString(), 0, -1);
            return;
        }
        s = t;
    }
    execNEPlayer(QTextCodec::codecForName("GBK", 0)->fromUnicode(s).data());
}

/* ------------------------------------------------------------------ */
/* procNewClick @0x4ca57c (120 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

void VLMainWnd::procNewClick()
{
    VL_TRACE(171);
    showMainWindow(0);
    loadRecent();
}

/* ------------------------------------------------------------------ */
/* procOpenAllClick @0x4ca5f4 (312 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

void VLMainWnd::procOpenAllClick()
{
    VL_TRACE(160);
    if (!m_pkgBrowser)
        m_pkgBrowser = new VLPkgBrowser(this, "vlpkgbrowser"); /* @0x5cf704 */
    m_pkgBrowser->exec(true);
    loadRecent();
    if (m_pkgBrowser) {
        delete m_pkgBrowser;
        m_pkgBrowser = 0;
    }
}

/* ------------------------------------------------------------------ */
/* initUI @0x4c8f28 (3572 B) — INSTRUCTION-LEVEL (fully decoded round 4;
 * the vendor's C2 mirror of ctor2 carries a duplicated singleShot exit
 * @0x4ca15c — no extra semantics).
 *
 * Decoded sequence:
 *  - m_pkgBrowser = 0 (+252 @0x4c8f70); setCaption(gs_Caption) —
 *    QWidget::setCaption is VIRTUAL in this Qt (vtable[30], verified
 *    via the vendor libqte _ZTV7QWidget relocations); the window
 *    background: setBackgroundPixmap(vleLoadPixmap("mainwndbackground"))
 *    (vtable[21] @0x4c9008 — also virtual here).
 *  - three function-scope null QStrings (base/clk/gry — shared-null
 *    data ref ×3 @0x4c8f84-0x4c8fc8), destroyed after loadRecent.
 *  - button loop (3 iterations; the vendor's counter s7 = 40/95/150,
 *    stride 55, exit at 205): name from the static table
 *    {createnew, openall, flashhelp} @0x63c5b4 (operator=(const
 *    char*)), clk = gry = base, then — guarded by a vendor defensive
 *    isEmpty() check (@0x4c90f8) — clk += "_clk" (@0x5ccf34),
 *    gry += "_gry" (@0x5ccf40); the three-state pixmaps
 *    vleLoadPixmap(base/clk/gry) @0x4c9200-0x4c9244 (NO ".png" here —
 *    vleLoadPixmap appends it); new(280) NK2SkinLabel(this, pm_norm,
 *    pm_clk, pm_gry, tr(text), 0) @0x4c928c — texts from the static
 *    table {创建新实验, 打开实验范例, 学习指引} @0x63c5c0 — stored to
 *    +236+4i (@0x4c92b0); setGeometry(15, 40+55i, 123, 35) via
 *    vtable[49] (QWidget::setGeometry — VIRTUAL in this Qt).
 *  - connects (SIGNAL/SLOT macros — the "2"/"1" prefixes in the
 *    vendor strings @0x5cb764/0x5cf648-6c are Qt 2.3's macro codes,
 *    qobjectdefs.h: SIGNAL(a)="2"a, SLOT(a)="1"a):
 *      btn0 clicked()      → procNewClick()
 *      btn1 clicked()      → procOpenAllClick()
 *      btn2 clicked()      → procFlashHelpClick()
 *  - m_recentView = new(196) QListView(this, 0) — name = 0! (@0x4c93e0;
 *    "mainwndbackground" is the BACKGROUND PIXMAP, not the object name);
 *    setGeometry(160, 72, 130, 100) via vtable[49];
 *    header()->hide() (QHeader vtable[40] = QWidget::hide @0x4c9460);
 *    addColumn("icon", -1) (@0x5cb64c) + addColumn("name", -1)
 *    (@0x5cf684) via vtable[140]; setAllColumnsShowFocus(1) [152];
 *    setHScrollBarMode(1) [114] + setVScrollBarMode(1) [113] —
 *    ScrollBarMode {Auto=0, AlwaysOff=1, AlwaysOn=2} → BOTH **AlwaysOff**;
 *    setColumnWidth(0, 10) + setColumnWidth(1, 100) [144] — icon column
 *    10 px, name column 100 px; setSelectionMode(Single) (direct call,
 *    NOT virtual, @0x4c9618); setSorting(-1, 1) [155]; setItemMargin(1)
 *    [153]; setFrameStyle(0) [100] (QFrame::NoFrame);
 *    setBackgroundPixmap(vleLoadPixmap("mainwndbackground")) again —
 *    the VIEW gets the same background @0x4c96d8.
 *  - VENDOR QUIRK @0x4c974c: setFocusPolicy(vtable[37]) is called with
 *    the VIEW POINTER ([this+248]) as its FocusPolicy argument — not
 *    clean C++; reproduced with the cast (runtime value = heap address,
 *    bit-masked by the focus machinery; dead-gated, unobservable).
 *  - connects: clicked(QListViewItem *) → procRecentClicked(QListViewItem *)
 *    AND returnPressed(QListViewItem *) → procRecentClicked — BOTH to
 *    procRecentClicked (@0x4c9764/0x4c9784 — the earlier §12g claim
 *    "returnPressed → procDirectLoadFile" was WRONG: procDirectLoadFile
 *    fires via ctor2's QTimer::singleShot(0) instead). The signal
 *    strings carry the source's spaces ("clicked(QListViewItem *)").
 *  - loadRecent() (@0x4c97a0). */
/* ------------------------------------------------------------------ */

void VLMainWnd::initUI()
{
    m_pkgBrowser = 0;                       /* +252 @0x4c8f70 */
    setCaption(gs_Caption);                 /* 电学实验室 — vtable[30] */
    /* the vendor's three function-scope null QStrings (base/clk/gry —
     * shared-null ref ×3, constructed here @0x4c8f84, before the
     * background pixmap), reassigned per iteration, destroyed after
     * loadRecent (@0x4c97b0-0x4c9884) */
    QString base, clk, gry;
    setBackgroundPixmap(vleLoadPixmap(QString("mainwndbackground")));

    /* static tables: .data.rel.ro 0x63c5b4 (names) / 0x63c5c0 (texts) */
    static const char *names[3] = { "createnew", "openall", "flashhelp" };
    static const char *texts[3] = { GBK_NEWLAB, GBK_OPENEX, GBK_GUIDE };

    for (int i = 0; i < 3; i++) {
        base = clk = gry = names[i];        /* vendor: one chained assignment
                                             * (gry first, from the const char*) */
        if (!base.isEmpty()) {              /* vendor guard @0x4c90f8 */
            clk += QString("_clk");   /* @0x5ccf34 */
            gry += QString("_gry");   /* @0x5ccf40 */
        }
        m_btn[i] = new NK2SkinLabel(this,
                        vleLoadPixmap(base), vleLoadPixmap(clk),
                        vleLoadPixmap(gry), tr(texts[i]), 0);
        m_btn[i]->setGeometry(15, 40 + 55 * i, 123, 35);   /* vtable[49] */
    }

    connect(m_btn[0], SIGNAL(clicked()), this, SLOT(procNewClick()));
    connect(m_btn[1], SIGNAL(clicked()), this, SLOT(procOpenAllClick()));
    connect(m_btn[2], SIGNAL(clicked()), this, SLOT(procFlashHelpClick()));

    m_recentView = new QListView(this, 0);  /* 196 B — name = 0! */
    m_recentView->setGeometry(160, 72, 130, 100);
    m_recentView->header()->hide();
    m_recentView->addColumn(QString("icon"), -1);
    m_recentView->addColumn(QString("name"), -1);
    m_recentView->setAllColumnsShowFocus(1);
    m_recentView->setHScrollBarMode(QScrollView::AlwaysOff);   /* 1 */
    m_recentView->setVScrollBarMode(QScrollView::AlwaysOff);   /* 1 */
    m_recentView->setColumnWidth(0, 10);    /* icon column */
    m_recentView->setColumnWidth(1, 100);   /* name column */
    m_recentView->setSelectionMode(QListView::Single);
    m_recentView->setSorting(-1, 1);
    m_recentView->setItemMargin(1);
    m_recentView->setFrameStyle(0);         /* QFrame::NoFrame */
    m_recentView->setBackgroundPixmap(
        vleLoadPixmap(QString("mainwndbackground")));

    /* vendor @0x4c9744: lw t9,148(vptr) = QWidget::setFocusProxy in the
     * vendor's _ZTV9VLMainWnd (+144 is setFocusPolicy). Corrected
     * 2026-12-20: it read setFocusPolicy((FocusPolicy)m_recentView). */
    setFocusProxy(m_recentView);

    connect(m_recentView, SIGNAL(clicked(QListViewItem *)),
            this, SLOT(procRecentClicked(QListViewItem *)));
    connect(m_recentView, SIGNAL(returnPressed(QListViewItem *)),
            this, SLOT(procRecentClicked(QListViewItem *)));

    loadRecent();
}

/* ------------------------------------------------------------------ */
/* loadRecent @0x4c65fc (5692 B) */
/* ------------------------------------------------------------------ */

QStringList* getRecentList();   /* vlfile.cpp */

void VLMainWnd::loadRecent()
{
    /* Fills the recent view from the recent list (3 strings per item:
     * [caption, package path, lab-file path]). An item is checked on
     * its package path if it has one, else on its lab-file path: on
     * an SD path ("/mnt/mmc") with no card, or when the file does not
     * exist, the item's three strings are REMOVED from the list
     * (saveRecentToFile later writes the shorter list). Otherwise a
     * VLRecentListItem(labfile, pkg, caption, view) is added. Then the
     * first item is made current (skipped when the list is empty).
     * Each (*recent)[k] and at(k) detaches the shared list, as in the
     * vendor (the inlined new(12) copy loops). */
    m_recentView->clear();

    QStringList* recent = getRecentList();
    int count = recent->count() / 3;
    if (count > 0) {
        int sd = isExistsSDCard();
        for (int i = 0; i < count; i++) {
            QString caption = (*recent)[i * 3];
            QString pkg = (*recent)[i * 3 + 1];
            QString labfile = (*recent)[i * 3 + 2];
            bool ok;
            if (pkg != "") {
                if (!sd && pkg.contains("/mnt/mmc", true) > 0)
                    goto drop;
                QFile f(pkg);
                ok = f.exists();
            } else {
                if (!sd && labfile.contains("/mnt/mmc", true) > 0)
                    goto drop;
                QFile f(labfile);
                ok = f.exists();
            }
            if (!ok)
                goto drop;
            new VLRecentListItem(labfile, pkg, caption, m_recentView);
            continue;
        drop:
            recent->remove(recent->at(i * 3));
            recent->remove(recent->at(i * 3));
            recent->remove(recent->at(i * 3));
            i--;
            count--;
        }
        m_recentView->setCurrentItem(m_recentView->firstChild());
    }
}

/* ------------------------------------------------------------------ */
/* procRecentClicked @0x4c7c38 (4848 B) — INSTRUCTION-LEVEL (fully
 * decoded 2026-12-16, round 4).
 *
 * The recent-item click handler — opens the clicked lab. Role analysis
 * (cross-referencing the ctor, addRecentItemToList's identity re-append
 * and VLPackage's construction source): the three item fields are
 *   item+36 = m_str1 = 试验文件 lab-file path (list field [i*3+2])
 *   item+40 = m_str2 = 数据包 package path     (list field [i*3+1])
 *   item+44 = m_str3 = caption                 (list field [i*3])
 * so the recent.cfg item layout is [caption, pkg, labfile] and the
 * re-append (addRecentItemToList(p1,p2,p3) storing [p3,p2,p1]) is
 * field-IDENTITY when called with (m_str1, m_str2, m_str3) — as the
 * vendor does (@0x4c8468 copies item+36/+40/+44 into the three
 * by-value temporaries).
 *
 * Decoded flow:
 *  - qDebug trace literal @0x5cf5e8; !item → plain return (@0x4c7c90).
 *  - three member copies (@0x4c7c98-0x4c7cdc); sd = isExistsSDCard()
 *    (@0x4c7ce8).
 *  - pkg != "" branch (@0x4c7d1c → 0x4c7fb4):
 *      * !sd && pkg.contains("/mnt/mmc", true) (@0x4c7fc0) →
 *        message(tr(数据包文件不存在)) + loadRecent + return;
 *      * !QFile(pkg).exists() (@0x4c80e0) → same message + loadRecent;
 *      * pkg = new VLPackage(pkg) (@0x4c8210, 76 B); err =
 *        isValidPkg() (@0x4c8244); err != 0 → message(tr
 *        (VLPKG_ERROR_MSG[err])) + delete + return — **NO loadRecent**
 *        (@0x4c8380 → 0x4c7e94 skips the call — corrects §12g);
 *      * success (@0x4c8698): labfile = pkg->m_strMountDir (vendor
 *        member +52) + "/" + labfile (@0x4c869c-0x4c8780 — copy L1 =
 *        pkg+52, L2 = L1, L3 = L2, L3 += fromLatin1("/"), L3 +=
 *        labfile, labfile = L3), then the vendor destroys QFile(pkg)
 *        and REJOINS the shared check at 0x4c7d34 (delay-slot s8 =
 *        sp+120) — the joined path gets the labfile existence check.
 *  - pkg == "" branch (@0x4c7d24): !sd && labfile.contains
 *    ("/mnt/mmc", true) (@0x4c8388) → message(tr(试验文件不存在)) +
 *    loadRecent; else fall into the shared check.
 *  - shared QFile(labfile).exists() (@0x4c7d30/0x4c7d34): !exists →
 *    delete pkg first (@0x4c7d70 beqz s2 — pkg-path cleanup) +
 *    message(tr(试验文件不存在)) + loadRecent + return.
 *  - success (@0x4c8468): addRecentItemToList(m_str1, m_str2, m_str3)
 *    (the ORIGINAL members — identity re-append); shared tail
 *    (@0x4c85a0): gbk = codecForName("GBK", 0);
 *    showMainWindow(gbk->fromUnicode(labfile).data()) — the MODAL
 *    call that opens the lab (the joined path for pkg items);
 *    loadRecent(); if (pkg) delete pkg (@0x4c8630); losetuploop()
 *    (@0x4c8668 = 0x4c26b8, 140 B — the loop-mount teardown).
 *
 * VENDOR QUIRKS reproduced: the isValidPkg error path skips
 * loadRecent; VLPKG_ERROR_MSG[err] is indexed WITHOUT bounds check
 * (sll err*4 — err > 3 reads past the 5-entry table); the tr() calls
 * go through the vendor's own VLMainWnd::tr symbol (@0x5c05d4, 92 B —
 * the same QObject::tr machinery our inherited static uses); message's
 * third arg = the shared-null QString slot [0x6451bc]. */
/* ------------------------------------------------------------------ */

void VLMainWnd::procRecentClicked(QListViewItem *item)
{
    qDebug("procRecentClicked(QListViewItem *pItem)");
    if (!item)
        return;

    VLRecentListItem *ri = (VLRecentListItem *)item;
    QString labfile = ri->m_str1;        /* lab file (item+36) */
    QString pkgPath = ri->m_str2;        /* package  (item+40) */
    QString caption = ri->m_str3;        /* caption  (item+44) */

    int sd = isExistsSDCard();
    VLPackage *pkg = 0;

    if (pkgPath != "") {
        if (!sd && pkgPath.contains("/mnt/mmc", true) > 0) {
            NK2MessageBox::message(QString(""), tr(GBK_NOPKG),
                                   QString(), 0, 0);
            loadRecent();
            return;
        }
        QFile f(pkgPath);
        if (!f.exists()) {
            NK2MessageBox::message(QString(""), tr(GBK_NOPKG),
                                   QString(), 0, 0);
            loadRecent();
            return;
        }
        pkg = new VLPackage(pkgPath);
        int err = pkg->isValidPkg();
        if (err != 0) {
            NK2MessageBox::message(QString(""), tr(VLPKG_ERROR_MSG[err]),
                                   QString(), 0, 0);
            delete pkg;              /* vendor: NO loadRecent on this path */
            return;
        }
        /* the lab file is relative to the package's mount dir */
        labfile = pkg->mountDir() + "/" + labfile;
    } else if (!sd && labfile.contains("/mnt/mmc", true) > 0) {
        NK2MessageBox::message(QString(""), tr(GBK_NOFILE),
                               QString(), 0, 0);
        loadRecent();
        return;
    }

    /* shared lab-file existence check (both paths rejoin here) */
    QFile f(labfile);
    if (!f.exists()) {
        delete pkg;                  /* @0x4c7d70, before the message */
        NK2MessageBox::message(QString(""), tr(GBK_NOFILE),
                               QString(), 0, 0);
        loadRecent();
        return;
    }

    /* success: re-promote the clicked item (the item's own strings) */
    addRecentItemToList(ri->m_str1, ri->m_str2, ri->m_str3);
    showMainWindow(QTextCodec::codecForName("GBK", 0)->fromUnicode(labfile).data());
    loadRecent();
    delete pkg;                                 /* @0x4c8630 */
    losetuploop();
}

