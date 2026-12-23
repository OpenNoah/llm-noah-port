/* VLPkgBrowser — reconstruction (round 8a, 2026-12-16).
 *
 * Class skeleton + C1 INSTRUCTION-LEVEL + showFileBrowser
 * CALL-FLOW-LEVEL; the bodies land in rounds 8b+ (full vendor map +
 * C1/showFileBrowser/procTitleButtonClicked decodings in
 * vlpkgbrowser.h).
 */

#include "vlpkgbrowser.h"

#include <qnamespace.h>   /* qDebug */
#include <qiconview.h>    /* QIconView */
#include <qtimer.h>       /* QTimer::singleShot */
#include <qfontmetrics.h> /* QFontMetrics */
#include <qtextcodec.h>   /* QTextCodec */
#include <qstringlist.h>  /* QStringList — toProcSearchPkg */
#include <qfile.h>        /* QFile — procIconViewItemClicked */
#include <qregexp.h>      /* QRegExp — procIconViewItemClicked */
#include "nk2searchfiledialog.h" /* round 8h: the search dialog */
#include "vlfilebrowser.h" /* round 8i: the package's file browser */
#include "nk2skinbutton.h" /* round 8j: the 刷新 title button */

void losetuploop();   /* vlfile.cpp @0x4c26b8 — detach loop devices 0..7 */
extern QString gs_PackageExt; /* vlfile.cpp @0x647e34 = ".dtb" */

/* GBK literal (vendor .rodata): 没有发现数据包,请登录以下网站下载\n
 * www.noahedu.com @0x5cf910 (the ASCII ',' + real 0x0A verified in
 * the vendor bytes) */
#define GBK_NOPKGFOUND     "\xc3\xbb\xd3\xd0\xb7\xa2\xcf\xd6\xca\xfd\xbe\xdd\xb0\xfc," \
    "\xc7\xeb\xb5\xc7\xc2\xbc\xd2\xd4\xcf\xc2\xcd\xf8\xd5\xbe" \
    "\xcf\xc2\xd4\xd8\nwww.noahedu.com"

/* round 8i GBK literals (vendor .rodata addresses in comments) */
#define GBK_LOCALDISK  "\xb1\xbe\xb5\xd8\xb4\xc5\xc5\xcc:"               /* 本地磁盘: @0x5ccdf4 */
#define GBK_MEMCARD    "\xb4\xe6\xb4\xa2\xbf\xa8:"                     /* 存储卡:   @0x5cce00 */
#define GBK_QUOTE_L    "\xa1\xb0"                                     /* “       @0x5cf980 */
#define GBK_QUOTE_RNF  "\xa1\xb1\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda" /* ”文件不存在 @0x5cf984 */
#define GBK_REFRESH   "\xcb\xa2\xd0\xc2"                        /* 刷新 @0x5cf8b4 */

/* the vendor's trace macro (procSearchPkg @line 180; the same scheme
 * as vlmainwnd.cpp's VL_TRACE) */
#define VL_TRACE(line) \
    qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlpkgbrowser.cpp", line, __func__)
extern QString CONFIG_PATH;      /* vlfile.cpp @0x648490 = "/mnt/Settings/VLE/" */
extern QString PACK_CONFIG_NAME; /* vlfile.cpp @0x647e14 = "package.cfg" */

/* C1 @0x4cd738 (248 B) — INSTRUCTION-LEVEL (header documents the
 * vendor sequence):
 *   NK2Dialog(parent, name, 1, true, 0)   (@0x4cd75c — the NK2Dialog
 *                                          C1 slot; the same 5-arg
 *                                          form as VLFileBrowser's)
 *   vtable stores ([this] = _ZTV+8, [this+36] = _ZTV+452,
 *   [this+168] = _ZTV+496) — compiler-generated for the conforming
 *   single-inheritance form (the nk2 MI pattern documented, not
 *   reproduced)
 *   m_config — the NK2Config member (vendor: NK2Config::C1 @0x4463e4
 *   constructed at this+244, @0x4cd784/0x4cd7a0 — the C++ member
 *   default-init is the equivalent)
 *   initUI()                             (@0x4cd7b0) */
VLPkgBrowser::VLPkgBrowser(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    /* No member stores: initUI writes m_nested/m_flag276/m_iconView and
     * initTitleWidgets m_ownButton before any read; the vendor ctor is
     * NK2Dialog + the NK2Config member + initUI (2026-12-18). */
    initUI();
}

/* D0 @0x4cbb44 (240 B) / D1 @0x4cbc34 (216 B) — PENDING [skeleton]:
 * the member cleanup lists (the nested dialog, the icon-view items,
 * the title widgets) come with 8b. m_config/m_nested are
 * compiler-managed here. */
/* D0 @0x4cbb44 (240 B) / D1 @0x4cbc34 (216 B) — INSTRUCTION-LEVEL
 * (round 8j); both = the same sequence minus the delete tail:
 *   [this] = _ZTV+8; [this+36] = _ZTV+452;   (@0x4cbb68-0x4cbb7c —
 *                                             the MI vtable-reset
 *                                             pattern — compiler
 *                                             machinery for the
 *                                             conforming form, not
 *                                             reproduced)
 *   losetuploop();                            (@0x4cbb88/0x4cbc78 —
 *                                             THE DESTRUCTOR DETACHES
 *                                             THE LOOP DEVICES — the
 *                                             [0x647434] slot; the
 *                                             [this+168] = _ZTV+496
 *                                             store is the call's
 *                                             delay slot)
 *   ~NK2Config(&m_config);                    (@0x4cbba0/0x4cbc90 —
 *                                             C++ member dtor)
 *   ~NK2Dialog(this);                         (@0x4cbbb8/0x4cbcb0 —
 *                                             C++ base dtor)
 *   D0 tail: operator delete(this)            (@0x4cbbd8 jr — the
 *                                             [0x6446E0]... the
 *                                             -32160 stub)
 * m_iconView (+240) is a child widget — Qt's parent-child cleanup;
 * m_nested (+272) is NOT deleted here (showFileBrowser's cleanup owns
 * it — a live nested dialog at destruction leaks, vendor behavior). */
VLPkgBrowser::~VLPkgBrowser()
{
    losetuploop();
}

/* showFileBrowser @0x4cb9d8 (192 B) — INSTRUCTION-LEVEL (round 8a
 * skeleton; the accept path + the slot-101 correction land in 8i):
 *   v0 = m_nested->exec(true)                (@0x4cb9fc-0x4cba00 —
 *                                             NK2Dialog::exec(bool)
 *                                             @0x43a778 via the
 *                                             [0x644A38] slot — NO
 *                                             null guard in the
 *                                             vendor; every call site
 *                                             guarantees m_nested != 0:
 *                                             showEvent's singleShot is
 *                                             inside the m_nested gate,
 *                                             procIconViewItemClicked
 *                                             creates it first)
 *   if (v0 == 1)  → the accept path @0x4cba74: cleanup only
 *   else          → accept() (@0x4cba20 — vtable[101] = QDialog::
 *                   accept via the VLE _ZTV12VLPkgBrowser reloc
 *                   @0x64347c — the round-8a "focusNextPrevChild"
 *                   note was WRONG; focusNextPrevChild is slot 97)
 *                   then the same cleanup
 *   cleanup: if (m_nested) { delete m_nested; m_nested = 0; }
 *                                             (@0x4cba30-0x4cba5c —
 *                                              vtable[1] = D0)
 *   tail: losetuploop()                       (@0x4cba60-0x4cba90 —
 *                                              the round-2 vlfile.cpp
 *                                              function: detach loop
 *                                              devices 0..7; the
 *                                              ret==1/null path tails
 *                                              it directly @0x4cba84) */
void VLPkgBrowser::showFileBrowser()
{
    if (m_nested->exec(true) != 1) {
        accept();
        if (m_nested) {
            delete m_nested;
            m_nested = 0;
        }
    } else {
        if (m_nested) {
            delete m_nested;
            m_nested = 0;
        }
    }
    losetuploop();
}

/* procTitleButtonClicked @0x4cba98 (172 B) — fragments (header):
 *   qDebug("%s", "procTitleButtonClicked");
 *   if ([this+32] == [this+236]) → the {func,X} pair dispatcher
 *   @0x63CBB8 (the VLFileBrowser pattern — X = 0 → direct tail; the
 *   pair's func pending initTitleWidgets, 8b).
 * PENDING body. */
/* procTitleButtonClicked @0x4cba98 (172 B) — INSTRUCTION-LEVEL
 * (round 8j):
 *   qDebug("%s", "procTitleButtonClicked")    (@0x4cbac8 — "%s"
 *                                              @0x5cff5c + the string
 *                                              @0x5cf9cc)
 *   if (m_titleClicked == m_ownButton)        (@0x4cbad4-0x4cbae4 —
 *                                              [this+32] vs [this+236])
 *       tail procSearchPkg();                 (via the {func,X} pair
 *                                              dispatcher: a1 =
 *                                              [0x6446FC] = 0x640000
 *                                              (the -32740(gp) slot —
 *                                              the round-5a page
 *                                              anchor, NOT 0x440000);
 *                                              a0 = 0x640000-13688 =
 *                                              0x63CA88 = {0x4CC6E0 =
 *                                              VLPkgBrowser::
 *                                              procSearchPkg, X = 0};
 *                                              X&1 == 0 → the vendor's
 *                                              generic tail = proc-
 *                                              SearchPkg — the 刷新
 *                                              (refresh) button WIPES
 *                                              the config + enters
 *                                              search mode. The
 *                                              m_titleClicked setter
 *                                              still pending with the
 *                                              NK2Dialog title-button
 *                                              mechanism round.)
 *   else: plain return. */
void VLPkgBrowser::procTitleButtonClicked()
{
    qDebug("%s", "procTitleButtonClicked");
    /* vendor [this+32] = QObject::sigSender: the inline sender()
     * (2026-12-18; was a never-set m_titleClicked, so this never fired) */
    /* The vendor calls through a pointer-to-member-function held in
     * .data.rel.ro (8 B, no symbol: {&VLPkgBrowser::procSearchPkg, 0}) and tests its
     * virtual bit at run time; a function-local static const PMF gives
     * that (2026-12-18). The vendor branches to a shared epilogue where
     * ours duplicates it (block layout only). */
    static void (VLPkgBrowser::* const fn)() = &VLPkgBrowser::procSearchPkg;
    if (sender() == (QObject*)m_ownButton)
        (this->*fn)();
}

/* initUI @0x4cd480 (696 B) — CALL-FLOW-LEVEL (round 8b), decoded:
 *   [this+272] = 0; [this+276] = 0 (byte)   (@0x4cd4bc/0x4cd4c0 —
 *                                            the nested-dialog pointer
 *                                            + the flag byte)
 *   setCaption(tr("实验范例浏览"))            (@0x5cf8bc — the SAME
 *                                            caption as VLFileBrowser;
 *                                            via vtable[30])
 *   setFixedSize(320, 240)                   (@0x4cd52c — the same box
 *                                            size as VLFileBrowser)
 *   initTitleWidgets()                       (@0x4cd548 — the [0x64514C]
 *                                            slot = 0x4cccfc)
 *   m_config.load(CONFIG_PATH + PACK_CONFIG_NAME)
 *                                           (@0x4cd560-0x4cd59c — the
 *                                            two .bss QString globals
 *                                            probed at runtime:
 *                                            0x648490 = "/mnt/Settings/
 *                                            VLE/" (= CONFIG_PATH,
 *                                            vlfile.cpp) + 0x647e14 =
 *                                            "package.cfg" (=
 *                                            PACK_CONFIG_NAME,
 *                                            vlfile.cpp); the load slot
 *                                            [0x6472D8] = 0x4471d4 =
 *                                            NK2Config::load — body
 *                                            pending the config round)
 *   m_iconView = new QIconView(this, 0, 0)   (@0x4cd5ec — new(196) =
 *                                            sizeof(QIconView) +
 *                                            QIconView(parent, name, uint))
 *   m_iconView->move(0, 0)                   (@0x4cd61c — vtable[47] =
 *                                            QWidget::move(int,int) —
 *                                            the same placement as
 *                                            VLFileBrowser's view)
 *   [this+240] = m_iconView                  (@0x4cd628)
 *   m_iconView->setFixedSize(320, 214)       (@0x4cd63c — the same view
 *                                            size as VLFileBrowser's)
 *   initIconView()                           (@0x4cd660 — the [0x645D14]
 *                                            slot = 0x4cc34c) */
void VLPkgBrowser::initUI()
{
    m_nested = 0;
    m_flag276 = 0;
    setCaption(tr("\xca\xb5\xd1\xe9\xb7\xb6\xc0\xfd\xe4\xaf\xc0\xc0"));  /* GBK "实验范例浏览" */
    setFixedSize(320, 240);
    initTitleWidgets();
    m_config.load(CONFIG_PATH + PACK_CONFIG_NAME);
    m_iconView = new QIconView(this, 0, 0);
    m_iconView->move(0, 0);
    m_iconView->setFixedSize(320, 214);
    initIconView();
}

/* PENDING [skeletons] — vendor addresses/sizes:
 *   showEvent             @0x4cbde4  (260 B)
 *   addPackageToView      @0x4cbee8  (368 B)
 *   initIconView          @0x4cc34c  (916 B)
 *   procSearchPkg         @0x4cc6e0 (1564 B)
 *   initTitleWidgets      @0x4cccfc (1924 B)
 *   loadPkgFromConfig     @0x4cd928 (1520 B)
 *   addOnePackage         @0x4ce008 (1220 B)
 *   toProcSearchPkg       @0x4ce4cc (3584 B)
 *   procIconViewItemClicked @0x4cf2cc (3216 B) */

/* initIconView @0x4cc34c (916 B) — PENDING [skeleton]: the QIconView
 * setup (initUI's tail call). */
/* initIconView @0x4cc34c (916 B) — INSTRUCTION-LEVEL (round 8f).
 * The first call is on THIS, not the view: [[this]+148] = QWidget
 * vtable slot 37 (verified via the libqte _ZTV7QWidget reloc table;
 * VLPkgBrowser has no override) → setFocusProxy(m_iconView).
 * The rest are m_iconView-> calls; every vtable slot resolved via
 * the libqte _ZTV9QIconView reloc table:
 *   [37→148] this->setFocusProxy(m_iconView)   (@0x4cc380)
 *   [100→400] setFrameStyle(0 = NoFrame)       (@0x4cc3a0)
 *   Each call's a1 is set in its own jalr delay slot (corrected
 *   2026-12-19: the earlier transcription gave every call the
 *   argument of the call before it):
 *   [155→620] setShowToolTips(FALSE)           (@0x4cc3c0, a1 @0x4cc3c4)
 *   [38→152] setUpdatesEnabled(TRUE)           (@0x4cc3e0, @0x4cc3e4)
 *   [156→624] setItemsMovable(FALSE)           (@0x4cc400, @0x4cc404)
 *   [154→616] setAutoArrange(TRUE)             (@0x4cc420, @0x4cc424)
 *   [139→556] setSelectionMode(Single = 0)     (@0x4cc440, @0x4cc444)
 *   [102→408] setMargin(0)                     (@0x4cc460, @0x4cc464)
 *   [147→588] setSpacing(8)                    (@0x4cc480, @0x4cc484)
 *   setSorting(FALSE, TRUE)                    (@0x4cc498, a1 @0x4cc49c,
 *            a2 = 1 @0x4cc494)
 *   [157→628] setWordWrapIconText(TRUE)        (@0x4cc4b8, @0x4cc4bc)
 *   QFontMetrics fm(m_iconView->font())        (@0x4cc4d0 — QFont
 *            copy-ctor from view+104 = the inlined QWidget::font()
 *            `return fnt` (qwidget.h:732; fnt = the direct member,
 *            qwidget.h:585); the QFont temp dies @0x4cc500 = end of
 *            the fm init full-expression ✓)
 *   w = fm.width(QTextCodec::codecForName("GBK")->toUnicode("\xb9\xfa"))
 *                                              (@0x4cc514 codecForName
 *                                               ("GBK" @0x5ccdf0,
 *                                               accuracy = 0 — the
 *                                               2-param signature
 *                                               (hint, accuracy=0));
 *                                               @0x4cc538 toUnicode —
 *                                               the 1-param
 *                                               _ZNK10QTextCodec9to
 *                                               UnicodeEPKc overload;
 *                                               the literal bytes
 *                                               @0x5cf80c = B9 FA =
 *                                               GBK "国"; @0x4cc55c
 *                                               width(QString, -1))
 *   [152→608] setMaxItemWidth(w * 5)           (@0x4cc5c0 — sll a1,
 *            s1,2 + addu a1,a1,s1 = *5)
 *   connect(m_iconView, "2clicked(QIconViewItem *)", this,
 *           "1procIconViewItemClicked(QIconViewItem *)")
 *                                              (@0x4cc5e4 — signal
 *                                               @0x5cf810, slot
 *                                               @0x5cf82c)
 *   connect(m_iconView, "2returnPressed(QIconViewItem *)", this,
 *           "1procIconViewItemClicked(QIconViewItem *)")
 *                                              (@0x4cc604 — signal
 *                                               @0x5cf858)
 *   ~QFontMetrics                               (@0x4cc614 — after
 *            the connects; the fm scope covers them) */
void VLPkgBrowser::initIconView()
{
    setFocusProxy(m_iconView);
    m_iconView->setFrameStyle(0);              /* NoFrame */
    m_iconView->setShowToolTips(FALSE);
    m_iconView->setUpdatesEnabled(TRUE);
    m_iconView->setItemsMovable(FALSE);
    m_iconView->setAutoArrange(TRUE);
    m_iconView->setSelectionMode(QIconView::Single);
    m_iconView->setMargin(0);
    m_iconView->setSpacing(8);
    m_iconView->setSorting(FALSE, TRUE);
    m_iconView->setWordWrapIconText(TRUE);
    QFontMetrics fm(m_iconView->font());
    int w = fm.width(QTextCodec::codecForName("GBK")
                         ->toUnicode("\xb9\xfa"),  /* GBK "国" */
                     -1);
    m_iconView->setMaxItemWidth(w * 5);
    connect(m_iconView, "2clicked(QIconViewItem *)",
            this, "1procIconViewItemClicked(QIconViewItem *)");
    connect(m_iconView, "2returnPressed(QIconViewItem *)",
            this, "1procIconViewItemClicked(QIconViewItem *)");
}

/* initTitleWidgets @0x4cccfc (1924 B) — INSTRUCTION-LEVEL (round
 * 8j): the 刷新 (refresh) title button:
 *   base = "fresh"                            (@0x4ccd7c operator=
 *                                              from the "fresh"
 *                                              literal @0x5cf8ac —
 *                                              the vendor's opening
 *                                              shared-null refcount
 *                                              dance @0x4ccd38-0x4ccd70
 *                                              = the three null
 *                                              QString temps; the
 *                                              [data+12] len check
 *                                              @0x4ccdc4 guards the
 *                                              suffix builds — dead
 *                                              for the literal)
 *   m_ownButton = new NK2SkinButton(256 B)    (@0x4ccf30 — the
 *                                              [0x6458DC] stub =
 *                                              NK2SkinButton::C1;
 *                                              a1 = customBar()
 *                                              (@0x4cceb8 — the
 *                                              [0x646EE4] slot =
 *                                              0x439e88); the pixmaps
 *                                              via vleLoadPixmap
 *                                              (@0x64611C): "fresh"
 *                                              → a2, "fresh"+ "_clk"
 *                                              (@0x5ccf34, the
 *                                              operator+ @0x4cce00) →
 *                                              a3, "fresh"+ "_gry"
 *                                              (@0x5ccf40, @0x4cce78)
 *                                              → [16]; caption =
 *                                              tr("刷新") @0x5cf8b4
 *                                              → [20]; [24] = 0, [28]
 *                                              = 0 = the ctor's
 *                                              defaulted b/name
 *                                              materialized (the 7-param
 *                                              form — nk2skinbutton.h)
 *   [this+236] = button                       (@0x4ccf7c — m_ownButton)
 *   ~QPixmap ×3 + ~QString temps              (@0x4ccfb4-0x4ccfec)
 *   connect(m_ownButton, SIGNAL(clicked()),   (@0x4cd010 — "2clicked()"
 *           this, SLOT(procTitleButtonClicked()))
 *                                              @0x5cb764 + "1procTitle-
 *                                              ButtonClicked()" @0x5cecc0)
 * Source shape (2026-12-19, identical): three strings chain-assigned
 * "fresh", then "_clk"/"_gry" appended when the name is not empty, as
 * in VLFileBrowser/VLMainWnd's initTitleWidgets. */
void VLPkgBrowser::initTitleWidgets()
{
    QString normal;
    QString clicked;
    QString gray;
    normal = clicked = gray = "fresh";
    if (!normal.isEmpty()) {
        clicked += QString("_clk");
        gray += QString("_gry");
    }
    m_ownButton = new NK2SkinButton(customBar(),
                                    vleLoadPixmap(normal),
                                    vleLoadPixmap(clicked),
                                    vleLoadPixmap(gray),
                                    tr(GBK_REFRESH));
    connect(m_ownButton, SIGNAL(clicked()),
            this, SLOT(procTitleButtonClicked()));
}

/* addPackageToView @0x4cbee8 (368 B) — INSTRUCTION-LEVEL (round 8e):
 *   pkg = new VLPackage(path)              (@0x4cbf0c — new(76) =
 *                                          sizeof(VLPackage) ✓ +
 *                                          VLPackage::C1)
 *   if (pkg->isValidPkg() != 0) {          (@0x4cbf44 — the error-code
 *       delete pkg; return 0;              semantics: 0 = OK)
 *                                          }
 *   item = new PKGIconViewItem(pkg, m_iconView)
 *                                          (@0x4cbfb0 — new(116) =
 *                                          sizeof(PKGIconViewItem);
 *                                          the QIconViewItem ctor ADDS
 *                                          the item to the view)
 *   m_iconView->ensureItemVisible(item);   (@0x4cbfe4)
 *   return 1; */
int VLPkgBrowser::addPackageToView(const QString& path)
{
    VLPackage* pkg = new VLPackage(path);
    if (pkg->isValidPkg() != 0) {
        delete pkg;
        return 0;
    }
    PKGIconViewItem* item = new PKGIconViewItem(pkg, m_iconView);
    m_iconView->ensureItemVisible(item);
    return 1;
}

/* addOnePackage @0x4ce008 (1220 B) — INSTRUCTION-LEVEL (round 8e):
 * the config-write side (the loadPkgFromConfig counterpart):
 *   if (!addPackageToView(path)) return;   (@0x4ce034 — the [0x644DEC]
 *                                           slot = 0x4cbee8 =
 *                                           addPackageToView; 0 =
 *                                           invalid → return)
 *   count = m_iconView->count();           (@0x4ce070 — INCLUDES the
 *                                           just-added item)
 *   key = QString("PACK%1").arg(count-1, 0, 10)
 *                                          (@0x5cf7b0 — "PACK%1";
 *                                           QString::arg(ulong,
 *                                           fieldwidth = 0, base = 10)
 *                                           — qstring.h:388; the
 *                                           vendor's ulong cast +
 *                                           a3 = 0 + [16] = 10)
 *   m_config.writeEntry(key, path);        (@0x4ce118 — a0 = this+244,
 *                                           a2 = s3 = the path arg)
 *   m_config.writeEntry("PACK_NUM",        (@0x5cf8a0)
 *       QString("%1").arg(count, 0, 10));  (@0x5cf7b4 — "%1"; a2 = s4 =
 *                                           count, NO -1)
 * The three QString temps' cleanup @0x4ce0c4-0x4ce2dc. */
void VLPkgBrowser::addOnePackage(const QString& path)
{
    if (!addPackageToView(path))
        return;
    int count = m_iconView->count();
    QString key = QString("PACK%1").arg((unsigned long)(count - 1), 0, 10);
    m_config.writeEntry(key, path);
    m_config.writeEntry(QString("PACK_NUM"),
                        QString("%1").arg((unsigned long)count, 0, 10));
}

/* loadPkgFromConfig @0x4cd928 (1520 B) — INSTRUCTION-LEVEL (round 8f):
 *   m_iconView->clear();                       (@0x4cd980 — vtable[144]
 *                                               = QIconView::clear via
 *                                               the libqte reloc table)
 *   bool ok;
 *   int num = m_config.readEntry("PACK_NUM", QString())
 *                 .toInt(&ok, 10);             (@0x4cd9ac readEntry —
 *                                               [0x6457D0] stub; "PACK
 *                                               _NUM" @0x5cf8a0; @0x4cd
 *                                               a10 toInt(bool*, int))
 *   if (ok && num > 0) {                       (@0x4cda48-0x4cda58)
 *       for (int i = 0; i < num; i++) {
 *           QString key = QString("PACK%1").arg((long)i, 0, 10);
 *                                          (@0x4cda7c ctor "PACK%1"
 *                                           @0x5cf7b0; @0x4cda9c arg
 *                                           — _ZNK7QString3argElii =
 *                                           arg(LONG, 0, 10) — note:
 *                                           addOnePackage used the
 *                                           ulong overload; vendor
 *                                           inconsistency, same values)
 *           QString path = m_config.readEntry(key);
 *                                          (@0x4cdb5c)
 *           if (!path.isEmpty())               (@0x4cdbd8 — [path.data
 *                                               +12] = len; isEmpty()
 *                                               = length() == 0, the
 *                                               compiler-inlined form)
 *               addPackageToView(path);        (@0x4cdbf0 — [0x644DEC]
 *                                               slot = 0x4cbee8; NOT
 *                                               addOnePackage — this is
 *                                               the READ side, no
 *                                               config writes)
 *       }
 *   }
 * Vendor quirk: the key temp is pre-initialized to QString("") @0x4cda
 * 34 so the epilogue releases (sp+56/sp+52/sp+40 @0x4cdc10-0x4cdcf8)
 * are unconditional even when the loop never runs. */
void VLPkgBrowser::loadPkgFromConfig()
{
    m_iconView->clear();
    /* Ghidra (2026-12-18): the value string is reused for each entry;
     * ok pre-set TRUE; one key string ("") reused by the loop. */
    QString value = m_config.readEntry(QString("PACK_NUM")); /* one arg: the const overload */
    bool ok = TRUE;
    int num = value.toInt(&ok, 10);
    QString key("");
    if (ok && num > 0) {
        for (int i = 0; i < num; i++) {
            key = QString("PACK%1").arg((long)i, 0, 10);
            value = m_config.readEntry(key);
            if (!value.isEmpty())
                addPackageToView(value);
        }
    }
}

/* procSearchPkg @0x4cc6e0 (1564 B) — INSTRUCTION-LEVEL (round 8g):
 * the "wipe the package list, go to search mode" action (procLoadPkg
 * tails here when the config is empty):
 *   VL_TRACE(180)                               (@0x4cc73c — "[%s:%d]%s"
 *                                                @0x5ce508, file
 *                                                @0x5cf878, line 180 =
 *                                                0xb4, "procSearchPkg"
 *                                                @0x5cf9bc)
 *   m_iconView->clear();                        (@0x4cc75c vtable[144])
 *   bool ok;
 *   uint num = m_config.readEntry("PACK_NUM", QString())
 *                  .toUInt(&ok, 10);            (@0x4cc78c readEntry;
 *                                                @0x4cc7fc toUInt
 *                                                (bool*, int) — UINT
 *                                                here, toInt in
 *                                                loadPkgFromConfig)
 *   if (ok) {                                   (@0x4cc828-0x4cc838 —
 *                                                !ok jumps PAST the
 *                                                PACK_NUM removal
 *                                                straight to the write)
 *       for (uint i = 0; i < num; i++) {
 *           QString key = QString("PACK%1").arg((ulong)i, 0, 10);
 *           m_config.removeEntry(key);          (@0x4cc864 — the [GP-
 *                                                30496] stub = Config::
 *                                                removeEntry(QString
 *                                                const&))
 *       }
 *       m_config.removeEntry(QString("PACK_NUM"));
 *   }                                           (@0x4cc964-0x4cc988)
 *   m_config.write(QString());              (@0x4cc9e4 — [0x645CF8]
 *                                                = 0x4467c8 = NK2Config
 *                                                ::write — the a1 =
 *                                                [0x6451bc] = QString::
 *                                                null reference; null →
 *                                                keep the current
 *                                                filename, persist +
 *                                                system("sync"))
 *   QTimer::singleShot(10, this, SLOT(toProcSearchPkg()));
 *       (@0x4cca00 — VENDOR UB QUIRK: NO a0 (msec) setup exists —
 *        the register passes through NK2Config::write, which clobbers
 *        a0 (its last call = system("sync")) → the vendor's msec is
 *        the libc residual, run-dependent. The compiler's dead
 *        `li a0,10` in the call's delay slot (@0x4cca04) is the
 *        strongest intent signal → reproduced as 10. The slot string
 *        "1toProcSearchPkg()" @0x5cf7b8 = SLOT(toProcSearchPkg())
 *        exactly (qobjectdefs.h:102 — SLOT(a) = "1"a; the leading
 *        digit is the type code, NOT an arg count). */
void VLPkgBrowser::procSearchPkg()
{
    VL_TRACE(180);
    m_iconView->clear();
    /* Ghidra (2026-12-18): one value string, ok pre-set TRUE, one key
     * string ("") reused by the loop. */
    QString value = m_config.readEntry(QString("PACK_NUM")); /* one arg: the const overload */
    bool ok = TRUE;
    uint num = value.toUInt(&ok, 10);
    QString key("");
    if (ok) {
        for (uint i = 0; i < num; i++) {
            key = QString("PACK%1").arg((ulong)i, 0, 10);
            m_config.removeEntry(key);
        }
        m_config.removeEntry(QString("PACK_NUM"));
    }
    m_config.write(QString());
    QTimer::singleShot(10, this, SLOT(toProcSearchPkg()));
}

/* toProcSearchPkg @0x4ce4cc (3584 B) — CALL-FLOW-LEVEL (round 8h):
 * the search-mode action (procSearchPkg's 10ms tail):
 *   dlg = new NK2SearchFileDialog(this, 0)   (@0x4ce508 — new(208) =
 *                                            vendor sizeof ✓; C1
 *                                            @0x450170 — the
 *                                            [0x646C74] slot)
 *   connect(dlg, SIGNAL(oneFileHaveFound(const QString&)), this,
 *           SLOT(addOnePackage(const QString&)))
 *                                           (@0x4ce554 — signal
 *                                            @0x5cf8cc "2oneFileHave
 *                                            Found(const QString &)",
 *                                            slot @0x5cf8f0 "1
 *                                            addOnePackage(const
 *                                            QString &)" — every
 *                                            found ".dtb" becomes a
 *                                            package)
 *   QStringList paths; paths.append("/mnt/mmc"); paths.append
 *   ("/mnt/UsrDisk");  (@0x4ce5e4/0x4ce88c — the literals @0x5cf9a0/
 *                       0x5cf9ac; the vendor's ~10 new(12) + 6
 *                       QString-copy blocks @0x4ce590-0x4ceb2c are
 *                       the INLINED QValueList/QStringList append +
 *                       copy mechanics — 12-B nodes {prev, next,
 *                       QString@8}, circular insert, count field; the
 *                       container content is the 2-element list)
 *   dlg->start(paths, gs_PackageExt)        (@0x4ceb38 — [0x647228] =
 *                                            0x44f96c = NK2Search
 *                                            FileDialog::start(QString
 *                                            List const&, QString
 *                                            const&); the a2 =
 *                                            [0x645C7C] = 0x647e34 =
 *                                            &gs_PackageExt ".dtb")
 *   dlg->exec();                            (@0x4ceb50 — [0x646250]
 *                                            stub = QDialog::exec)
 *   delete dlg;                             (@0x4ceb74 — vtable[1] =
 *                                            the deleting dtor D0,
 *                                            the beqz-guarded gcc2
 *                                            delete pattern)
 *   if (m_iconView->count() != 0) {         (@0x4ceb8c/0x4ceb98)
 *       m_iconView->setCurrentItem(m_iconView->firstItem());
 *       m_iconView->verticalScrollBar()->setValue(0);
 *   }                                           (@0x4ced8c-0x4ceddc —
 *                                            the procLoadPkg triple)
 *   else {
 *       msg = tr(GBK_NOPKGFOUND)            (@0x4cebb4 — [0x646F9C] =
 *                                            0x5c0d88 = VLPkgBrowser
 *                                            ::tr)
 *       NK2MessageBox::information(this, QString(), msg,
 *                                  QString(), QString(),
 *                                  QString(), 0, -1)
 *                                            (@0x4cebe8 — [0x646CD0] =
 *                                            0x441270 = NK2MessageBox
 *                                            ::information — a3 = v0 =
 *                                            &QString(), reloaded
 *                                            @0x4cebc4 after tr (tr
 *                                            returns through s0), so the
 *                                            button is QString(),
 *                                            not msg (fixed 2026-12-19;
 *                                            ours passed msg); the stack args
 *                                            [16]/[20] = &QString::
 *                                            null (the +16 convention),
 *                                            [24] = 0, [28] = -1)
 *       close(FALSE);                       (@0x4cec08 — vtable[51] =
 *                                            QWidget::close(bool) via
 *                                            the libqte reloc table —
 *                                            the browser closes itself
 *                                            when nothing is found)
 *   } */
void VLPkgBrowser::toProcSearchPkg()
{
    NK2SearchFileDialog* dlg = new NK2SearchFileDialog(this, 0);
    connect(dlg, SIGNAL(oneFileHaveFound(const QString &)),
            this, SLOT(addOnePackage(const QString &)));   /* vendor spelling */
    QStringList paths;
    paths.append("/mnt/mmc");
    paths.append("/mnt/UsrDisk");
    dlg->start(paths, gs_PackageExt);
    dlg->exec();
    delete dlg;
    if (m_iconView->count() == 0) {
        QString msg = tr(GBK_NOPKGFOUND);
        NK2MessageBox::information(this, QString(), msg, QString(),
                                   QString(), QString(), 0, -1);
        close(FALSE);
    } else {
        m_iconView->setCurrentItem(m_iconView->firstItem());
        m_iconView->verticalScrollBar()->setValue(0);
    }
}

/* procLoadPkg @0x4cdf18 (240 B) — INSTRUCTION-LEVEL (round 8e):
 *   loadPkgFromConfig();                   (@0x4cdf3c)
 *   if (m_iconView->count() != 0) {
 *       m_iconView->setCurrentItem(m_iconView->firstItem());
 *                                          (@0x4cdf9c-0x4cfc0 — vtable
 *                                          [137] = QIconView::
 *                                          setCurrentItem via the
 *                                          libqte reloc table)
 *       m_iconView->verticalScrollBar()->setValue(0);
 *                                          (@0x4cdfd0-0x4cdfe8 — the
 *                                          [0x6475A4] stub →
 *                                          QScrollView::
 *                                          verticalScrollBar; the tail
 *                                          slot = QScrollBar::setValue)
 *   } else {
 *       tail procSearchPkg();              (@0x4cdf94)
 *   }
 * The showEvent 50ms auto-populate slot: config → view → select the
 * first package (or search mode when the config is empty). */
void VLPkgBrowser::procLoadPkg()
{
    loadPkgFromConfig();
    if (m_iconView->count() == 0) {
        procSearchPkg();
    } else {
        m_iconView->setCurrentItem(m_iconView->firstItem());
        m_iconView->verticalScrollBar()->setValue(0);
    }
}

/* showEvent @0x4cbde4 (260 B) — CALL-FLOW-LEVEL (round 8c), decoded:
 *   if (m_nested) {                          (@0x4cbe08-0x4cbe14 —
 *                                             the +272 gate)
 *       item = m_iconView->currentItem();    (@0x4cbe1c — QIconView::
 *                                             currentItem)
 *       if (item) {
 *           pkg = (VLPackage*)item->[+112];  (@0x4cbe3c — the
 *                                             PKGIconViewItem's package
 *                                             field @+112 — the
 *                                             PKGIconViewItem class
 *                                             @0x4d01a4 (1148 B) is a
 *                                             later round)
 *           pkg->mountISO();                 (@0x4cbe40)
 *           pkg->parseTagConfig();           (@0x4cbe58)
 *       }
 *       QTimer::singleShot(0, this,
 *                          SLOT(showFileBrowser()));
 *   }                                        (@0x4cbe6c — msec 0,
 *                                             "1showFileBrowser()"
 *                                             @0x5cf7e0)
 *   if (m_iconView->count() == 0)            (@0x4cbe88 — QIconView::
 *     QTimer::singleShot(50, this,             count via the [0x6450A4]
 *     SLOT(procLoadPkg()));                    stub → dynsym; @0x4cbe9c
 *                                             — msec 50, "1procLoadPkg()"
 *                                             @0x5cf7f4 — the empty-view
 *                                             auto-populate)
 *   tail: QWidget::showEvent(e)              (@0x4cbec4 — the [0x645DB8]
 *                                             slot; runtime probe =
 *                                             libqte 0x2eaef8 =
 *                                             QWidget::showEvent, a
 *                                             direct .got import) */

void VLPkgBrowser::showEvent(QShowEvent* e)
{
    if (m_nested) {
        QIconViewItem* item = m_iconView->currentItem();
        if (item) {
            VLPackage* pkg = *(VLPackage**)((char*)item + 112);
            pkg->mountISO();
            pkg->parseTagConfig();
        }
        QTimer::singleShot(0, this, SLOT(showFileBrowser()));
    }
    if (m_iconView->count() == 0)
        QTimer::singleShot(50, this, SLOT(procLoadPkg()));
    QWidget::showEvent(e);   /* direct .got import (2026-12-19: was a
                                _ZTV7QWidget slot read; same target) */
}

/* procIconViewItemClicked @0x4cf2cc (3216 B) — INSTRUCTION-LEVEL
 * (round 8i): the package-icon click — the browser's core action:
 *   qDebug("procIconViewItemClicked()")     (@0x4cf30c — the plain
 *                                            format @0x5cf944, NOT
 *                                            the VL_TRACE scheme)
 *   if (item == 0) return;                  (@0x4cf318)
 *   pkg = (PKGIconViewItem*)item -> m_pkg;  (@0x4cf324 — [item+112])
 *   path = pkg->m_strPath;                  (@0x4cf320 — the QString
 *                                            copy-ctor from pkg+0)
 *   QFile f(path);                          (@0x4cf338)
 *   if (!f.exists()) {                      (@0x4cf350/0x4cf364)
 *       (path itself is rewritten; 2026-12-19, identical)
 *       path.replace(QRegExp("/mnt/UsrDisk", TRUE, FALSE),
 *                    tr(GBK_LOCALDISK));    (@0x4cf378-0x4cf3d8 —
 *                                            "/mnt/UsrDisk" @0x5cf960;
 *                                            the QRegExp(pattern,
 *                                            caseSensitive = 1,
 *                                            wildcard = 0) signature
 *                                            qregexp.h:50; tr via
 *                                            [0x646F9C])
 *       path.replace(QRegExp("/mnt/mmc", TRUE, FALSE),
 *                    tr(GBK_MEMCARD));      (@0x4cf490-0x4cf4ec —
 *                                            "/mnt/mmc" @0x5cf970)
 *       path.replace(QRegExp("/", TRUE, FALSE), "\\");
 *                                           (@0x4cf5ac-0x4cf608 — "/"
 *                                            @0x5d23b4; the replacement
 *                                            = the single 0x5C byte
 *                                            @0x5cf97c)
 *       NK2MessageBox::setCloseTime(4000);  (@0x4cf6c8 — the delay-
 *                                            slot li a0,4000; the
 *                                            [0x644B44] slot =
 *                                            0x43e3bc = the static
 *                                            setter — 4 s for the
 *                                            warning)
 *       msg = tr(GBK_QUOTE_L) + path + tr(GBK_QUOTE_RNF);  (inline)
 *                                           (@0x4cf6e4-0x4cf784 — the
 *                                            vendor's copy+operator+=
 *                                            chain = the + chain)
 *       NK2MessageBox::warning(this, QString(""), msg, QString(),
 *                              QString(), QString(), 0, -1);
 *                                           (@0x4cf7b8 — [0x645C40] =
 *                                            0x441204 = warning — the
 *                                            a1 = the QString("")
 *                                            caption temp @0x4cf6e4,
 *                                            the a3 = [0x6451bc] =
 *                                            null, the stack args
 *                                            [16]/[20] = &null, [24] =
 *                                            0, [28] = -1 — the +16
 *                                            convention)
 *       NK2MessageBox::setCloseTime(2000);  (@0x4cf908 — the delay-slot
 *                                            li a0,2000 — restore the
 *                                            default)
 *       m_flag276 = 1;                      (@0x4cf918 sb — the flag's
 *                                            ONLY setter in the class;
 *                                            initUI zeroes it @0x4cd4c0;
 *                                            nothing in VLPkgBrowser
 *                                            ever READS +276)
 *       accept();                           (@0x4cf924 — vtable[101] =
 *                                            QDialog::accept via the
 *                                            VLE _ZTV12VLPkgBrowser
 *                                            reloc @0x64347c — the
 *                                            round-8a "focusNextPrev-
 *                                            Child" note was WRONG:
 *                                            focusNextPrevChild is
 *                                            slot 97/byte 388)
 *   } else {
 *       pkg->mountISO();                    (@0x4cf93c — [0x645450] =
 *                                            0x4d2bb8)
 *       if (m_nested == 0)                  (@0x4cf944/0x4cf94c —
 *                                            [this+272])
 *           m_nested = new VLFileBrowser(pkg, this, "vlfilebrowser");
 *                                           (@0x4cfa28 — new(300) =
 *                                            sizeof(VLFileBrowser);
 *                                            C1 @0x4dc2c8 via
 *                                            [0x644FF4]; the store
 *                                            m_nested = fb is the b
 *                                            's DELAY SLOT @0x4cfa68!)
 *       showFileBrowser();                  (@0x4cfa64 b → 0x4cf954 —
 *                                            BOTH paths reach it)
 *   } */
void VLPkgBrowser::procIconViewItemClicked(QIconViewItem* item)
{
    qDebug("procIconViewItemClicked()");
    if (item == 0)
        return;
    QString path = ((PKGIconViewItem*)item)->pkg()->m_strPath;
    QFile f(path);
    if (!f.exists()) {
        /* the path shown with drive names and backslashes */
        path.replace(QRegExp(QString("/mnt/UsrDisk"), TRUE, FALSE), tr(GBK_LOCALDISK));
        path.replace(QRegExp(QString("/mnt/mmc"), TRUE, FALSE), tr(GBK_MEMCARD));
        path.replace(QRegExp(QString("/"), TRUE, FALSE), QString("\\"));
        NK2MessageBox::setCloseTime(4000);
        NK2MessageBox::warning(this, QString(""),
                               tr(GBK_QUOTE_L) + path + tr(GBK_QUOTE_RNF),
                               QString(), QString(), QString(), 0, -1);
        NK2MessageBox::setCloseTime(2000);
        m_flag276 = 1;
        accept();
    } else {
        ((PKGIconViewItem*)item)->pkg()->mountISO();
        if (m_nested == 0)
            m_nested = new VLFileBrowser(((PKGIconViewItem*)item)->pkg(), this,
                                         "vlfilebrowser");
        showFileBrowser();
    }
}

