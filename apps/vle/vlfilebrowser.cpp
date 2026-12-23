/* VLFileBrowser — reconstruction (round 6a, 2026-12-16).
 *
 * Class skeleton + ctor INSTRUCTION-LEVEL; the method bodies land in
 * rounds 6b+ (full vendor map + C1 decode in vlfilebrowser.h).
 */

#include "vlfilebrowser.h"

#include <qheader.h>
#include "vlinstructor.h"  /* the ITEM path opens the instructor */
#include <qnamespace.h>   /* qDebug */

/* C1 @0x4dc2c8 (432 B) — INSTRUCTION-LEVEL (header documents the
 * vendor sequence):
 *   NK2Dialog(parent, name, 1, true, 0) — the vendor's mangled ctor
 *   takes (QWidget*, char const*, char, bool, uint); ours takes
 *   (uint flags, bool, uint) — same values at the same positions.
 *   vtable stores: [this] = _ZTV+8, [this+36] = _ZTV+452,
 *   [this+168] = _ZTV+496 — compiler-generated for the conforming
 *   single-inheritance form (the vendor's secondary/tertiary vptr
 *   stores belong to the nk2 MI pattern — documented, not reproduced,
 *   same call as NK2MessageBox's secondary vtable).
 *   Members: the QList<VLNodeItem> at +248 (QGList ctor + the
 *   QList<VLNodeItem> vtable) and the VLNodeItem root at +280 (the
 *   DEFAULT ctor — the ""×3 asymmetry) are compiler-generated member
 *   inits; m_pkg = the ctor's first arg (@0x4dc370).
 *   Then initUI() (@0x4dc374) and loadItem(m_root) (@0x4dc38c). */
VLFileBrowser::VLFileBrowser(VLPackage* pkg, QWidget* parent,
                             const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    /* No m_upButton/m_view zeroing in the vendor (Ghidra, 2026-12-18):
     * initUI() assigns both. */
    m_pkg = pkg;
    initUI();
    loadItem(m_root);
}

/* D1 @0x4dbe0c (420 B) / D0 @0x4dbfb0 (396 B) — SCANNED (round 8v):
 * QGList::clear ([0x644D9C] — the m_items list) + ~QGList ×3 +
 * operator delete + the QString release tails — pure RAII. NO
 * losetuploop (contrast VLPkgBrowser's dtor), no widget deletes (Qt
 * parent-child) — the C++ member destruction covers it (the
 * QList<VLNodeItem> m_items + the VLNodeItem m_root are
 * compiler-managed). */
VLFileBrowser::~VLFileBrowser()
{
    /* D1 @0x4dbfb4 (2026-12-18; was empty): unmount the package's ISO
     * (m_pkg +244, no null check), then the members/base */
    m_pkg->umountISO();
}

/* initUI @0x4da374 (520 B) — CALL-FLOW-LEVEL (round 6b), decoded:
 *   setCaption(tr("实验范例浏览"))   (@0x5cf8bc — the title "实验范例浏览"
 *                                    "Experiment Example Browser"; the
 *                                    vendor calls vtable[30] directly —
 *                                    the virtual lands the same)
 *   setFixedSize(320, 240)            (@0x4da418 — the browser's fixed size)
 *   initTitleWidgets()                (@0x4da434)
 *   m_view = new QListView(this, 0)   (@0x4da44c: new(196) = sizeof
 *                                      (QListView) + QListView(parent, name);
 *                                      member +240 @0x4da488)
 *   m_view->move(0, 0)                (@0x4da484: vtable[47] =
 *                                      QWidget::move(int,int))
 *   m_view->setFixedSize(320, 214)    (@0x4da4a0)
 *   initIconView()                    (@0x4da4b8)
 * The tail (@0x4da4e4+) = QString cleanup + exception path. */
void VLFileBrowser::initUI()
{
    setCaption(tr("\xca\xb5\xd1\xe9\xb7\xb6\xc0\xfd\xe4\xaf\xc0\xc0"));  /* GBK "实验范例浏览" */
    setFixedSize(320, 240);
    initTitleWidgets();
    m_view = new QListView(this, 0);
    m_view->move(0, 0);
    m_view->setFixedSize(320, 214);
    initIconView();
}

/* initIconView @0x4d99dc (568 B) — INSTRUCTION-LEVEL (round 6b):
 *   setFocusProxy(m_view)             (@0x4d9a08: vtable[37] on the box)
 *   m_view->header()->hide()          (@0x4d9a28 QListView::header() +
 *                                      vtable[40] = hide — the header
 *                                      is hidden; addColumn supplies the
 *                                      visible column)
 *   m_view->addColumn("Name", -1)     (@0x4d9a64: vtable[140] =
 *                                      QListView::addColumn(QString const&,
 *                                      int); "Name" @0x5cfd30)
 *   m_view->setAllColumnsShowFocus(1) (@0x4d9ae0: vtable[152])
 *   m_view->setColumnWidth(0, 300)    (@0x4d9b00: vtable[144])
 *   m_view->setSelectionMode(Single)  (@0x4d9b18: the imported
 *                                      QListView::setSelectionMode, 0 =
 *                                      Single per qlistview.h:247)
 *   m_view->setSorting(-1, true)      (@0x4d9b38: vtable[155])
 *   connect(m_view, SIGNAL(clicked(QListViewItem*)), this,
 *           SLOT(procIconViewItemClicked(QListViewItem*)))
 *                                      (@0x4d9b54: "2clicked(QListViewItem*)"
 *                                       @0x5cf68c / "1procIconViewItemClicked
 *                                       (QListViewItem*)" @0x5cfd38)
 *   connect(m_view, SIGNAL(returnPressed(QListViewItem*)), this,
 *           SLOT(procIconViewItemClicked(QListViewItem*)))
 *                                      (@0x4d9b74: "2returnPressed(...)"
 *                                       @0x5cf6cc — the Enter key routes
 *                                       to the SAME slot) */
void VLFileBrowser::initIconView()
{
    setFocusProxy(m_view);
    m_view->header()->hide();
    m_view->addColumn("Name", -1);
    m_view->setAllColumnsShowFocus(true);
    m_view->setColumnWidth(0, 300);
    m_view->setSelectionMode(QListView::Single);
    m_view->setSorting(-1, true);
    connect(m_view, SIGNAL(clicked(QListViewItem *)),
            this, SLOT(procIconViewItemClicked(QListViewItem *)));
    connect(m_view, SIGNAL(returnPressed(QListViewItem *)),
            this, SLOT(procIconViewItemClicked(QListViewItem *)));
    /* the spelling "QListViewItem *" (with the space) is the vendor's
     * literal; Qt 2 strips whitespace when matching */
}

/* initTitleWidgets @0x4d9c14 (1888 B) — CALL-FLOW-LEVEL (round 6b).
 * The UP button (@0x4d9ddc-0x4d9f60):
 *   parent = customBar()              (NK2Dialog::customBar() @0x439e88
 *                                      — the MyToolBar* at NK2Dialog +220)
 *   pixmaps = vleLoadPixmap("up"), vleLoadPixmap("up_clk"),
 *             vleLoadPixmap("up_gry") (@0x4d9dfc-0x4d9e3c — the name
 *                                      strings via += "_clk" @0x5ccf34 /
 *                                      "_gry" @0x5ccf40 onto "up"
 *                                      @0x5cfd64; vleLoadPixmap @0x522240
 *                                      (1216 B) is the VLE-side loader —
 *                                      skeleton pending)
 *   caption = tr("向上")              (@0x5cfd68 — VLFileBrowser::tr!)
 *   m_upButton = new NK2SkinButton(256 B)  (@0x4d9e68; the ctor ODR
 *                                      mismatch — four stack words written,
 *                                      a4-a6 never set — documented in
 *                                      nk2skinbutton.h)
 *   member +236                       (@0x4d9eb4)
 *   connect(m_upButton, SIGNAL(clicked()), this,
 *           SLOT(procTitleButtonClicked()))
 *                                      (@0x4d9f40: "2clicked()" @0x5cb764 /
 *                                       "1procTitleButtonClicked()"
 *                                       @0x5cecc0)
 * The rest of the 1888 B = the QString cleanup + the makeSharedNull
 * fallback paths (@0x4da09c+ — the [0x6467d4] shared-null guards). */
void VLFileBrowser::initTitleWidgets()
{
    /* Ghidra (2026-12-18): the three names are built at run time. */
    QString normal;
    QString clicked;
    QString gray;
    normal = clicked = gray = "up";
    if (!normal.isEmpty()) {
        clicked += QString("_clk");
        gray += QString("_gry");
    }
    m_upButton = new NK2SkinButton(customBar(),
                                   vleLoadPixmap(normal),
                                   vleLoadPixmap(clicked),
                                   vleLoadPixmap(gray),
                                   tr("\xcf\xf2\xc9\xcf"));  /* GBK "向上" */
    connect(m_upButton, SIGNAL(clicked()),
            this, SLOT(procTitleButtonClicked()));
}

/* procTitleButtonClicked @0x4d9930 (172 B) — INSTRUCTION-LEVEL (round
 * 6d):
 *   qDebug("%s", "procTitleButtonClicked")   (@0x5cfd90 + "%s"
 *                                             @0x5cff5c)
 *   if ([box+32] == m_upButton)              (@0x4d996c-0x4d997c —
 *                                             the NK2Dialog clicked-
 *                                             title-widget field, our
 *                                             m_titleClicked)
 *       tail procUp(box)                     (via the {func,X} pair
 *                                             @0x63CB58 = {procUp, 0}:
 *                                             X = 0 → the vendor's
 *                                             generic dispatcher
 *                                             tail-calls procUp(box);
 *                                             the X&1 indirection
 *                                             ([[box+X>>1]+func][0])
 *                                             is vestigial — it would
 *                                             fault with the shipped
 *                                             data)
 *   else: plain return. */
void VLFileBrowser::procTitleButtonClicked()
{
    qDebug("%s", "procTitleButtonClicked");
    /* vendor [this+32] = QObject::sigSender: the inline sender()
     * (2026-12-18; was a never-set m_titleClicked, so this never fired) */
    /* The vendor calls through a pointer-to-member-function held in
     * .data.rel.ro (8 B, no symbol: {&VLFileBrowser::procUp, 0}) and tests its
     * virtual bit at run time; a function-local static const PMF gives
     * that (2026-12-18). The vendor branches to a shared epilogue where
     * ours duplicates it (block layout only). */
    static void (VLFileBrowser::* const fn)() = &VLFileBrowser::procUp;
    if (sender() == (QObject*)m_upButton)
        (this->*fn)();
}

/* keyPressEvent @0x4db61c (84 B) — INSTRUCTION-LEVEL (round 6d):
 *   if (!e) return;                          (@0x4db628 → 0x4db668 jr ra)
 *   key = e->key()
 *   if (key == 4096 (Key_Escape) || 4100 (Key_Return))
 *       procUp();                            (@0x4db63c/0x4db64c →
 *                                             0x4db65c tail)
 *   else NK2Dialog::keyPressEvent(e);        (@0x4db648 — the vendor
 *                                             tails the NK2Dialog impl;
 *                                             ours now does too (keyPressBase folded in, 2026-12-18) —
 *                                             no virtual-recursion) */
void VLFileBrowser::keyPressEvent(QKeyEvent* e)
{
    if (!e)
        return;
    if (e->key() == 4096 || e->key() == 4100)
        procUp();
    else
        NK2Dialog::keyPressEvent(e);
}

/* procEnter @0x4dbbd4 (136 B) — INSTRUCTION-LEVEL (round 6d):
 *   it = m_view->currentItem()               (@0x4dbbf0)
 *   if (!it) { it = m_view->firstChild();    (@0x4dbc34)
 *              if (!it) return; }            (@0x4dbc4c)
 *   tail procIconViewItemClicked(it)         (@0x4dbc18-0x4dbc2c) */
void VLFileBrowser::procEnter()
{
    QListViewItem* it = m_view->currentItem();
    if (!it) {
        it = m_view->firstChild();
        if (!it)
            return;
    }
    procIconViewItemClicked(it);
}

/* the vendor's shared "current node" tracker — .bss QDomNode @0x647ea4
 * (written by procIconViewItemClicked's dir path @0x4db9bc and by
 * procUp @0x4db460; read in loadItem's isNull-gate region @0x4daa64) */
static QDomNode g_vlCurrentNode;

/* procUp @0x4db344 (728 B) — INSTRUCTION-LEVEL (round 8u; the 6d
 * fragments completed):
 *   g_vlCurrentNode = m_root.m_node       (@0x4db384 — the QDomNode::
 *                                          operator= [0x646... the
 *                                          -26940 slot]; the a0 =
 *                                          [0x6446FC]+32420 = 0x647EA4
 *                                          = &g_vlCurrentNode — the
 *                                          shared .bss tracker; the
 *                                          a1 = &m_root (+280) = the
 *                                          in-place m_node)
 *   el = g_vlCurrentNode.toElement();     (@0x4db39c)
 *   if (el.tagName() == "root")           (@0x4db3d0 vs "root"
 *                                          @0x5cfad0 — operator==
 *                                          (QString, char const*))
 *       g_vlCurrentNode = QDomNode();     (@0x4db440-0x4db478 — the
 *                                          default-ctor + operator= +
 *                                          dtor churn = the null node)
 *       accept();                         (@0x4db490 — vtable[101] =
 *                                          QDialog::accept — the 8i
 *                                          resolution)
 *       return;
 *   parent = m_root.m_node.parentNode();  (@0x4db4bc-0x4db4cc — the
 *                                          [[m_root]+24] = QDomNode
 *                                          vtable slot 6 = QDomNode::
 *                                          parentNode() const — VERIFIED
 *                                          via the libqte _ZTV8QDomNode
 *                                          reloc; QDomNode IS
 *                                          polymorphic — the m_node
 *                                          vptr sits at VLNodeItem+0)
 *   if (parent.isNull())                  (@0x4db4dc — [0x646A88] stub)
 *       accept();                         (@0x4db538 — vtable[101])
 *   else {
 *       m_root.setNode(parent);           (@0x4db500 — [0x645BE0] =
 *                                          0x4d148c = VLNodeItem::
 *                                          setNode — round 4f)
 *       loadItem(m_root);                 (@0x4db518 — [0x647844] =
 *                                          0x4da8e4)
 *   }
 * VENDOR LAG (reproduced): g_vlCurrentNode keeps the OLD node through
 * the non-root path — setNode (@0x4d148c-0x4d1798 scanned: zero
 * 0x7ea4/32420 references) does NOT refresh it — the loadItem tail's
 * VLNodeItem(g_vlCurrentNode) restore thus sees the pre-up node.
 * The "root" branch's accept = the up-button at the root CLOSES the
 * browser (the escape hatch); the null-parent branch = the same. */
void VLFileBrowser::procUp()
{
    g_vlCurrentNode = m_root.m_node;
    if (g_vlCurrentNode.toElement().tagName() == "root") {   /* temps die before the branch */
        g_vlCurrentNode = QDomNode();
        accept();
        return;
    }
    QDomNode parent = m_root.node().parentNode();   /* virtual (vptr+24) */
    if (parent.isNull())
        accept();
    else {
        m_root.setNode(parent);
        loadItem(m_root);
    }
}

/* procIconViewItemClicked(QListViewItem*) @0x4db670 (1380 B) — PENDING
 * [fragments decoded, round 6d]: the item-activation dispatcher —
 * QDomNode copy + QString != "item" (@0x5cfa08) checks; the mount
 * string **" -o loop "** (@0x5cfa3c — the mountISO family) + "/"
 * (@0x5d23b4) path assembly; **"vlinstructor"** (@0x5cfd7c — the
 * VLInstructor objectName: package activation opens the instructor
 * window); the mode strings 'l'/'ll'/'all' (@0x5cfd78-7a); QDomNode
 * default-ctor + operator= + dtor churn. Full trace pending (rides
 * with the VLInstructor round). */
/* procIconViewItemClicked(QListViewItem*) @0x4db670 (1380 B) —
 * CALL-FLOW-LEVEL (round 6e) — the item-activation dispatcher:
 *   if (!item) → the 0x4db978 path (PENDING)
 *   node = QDomNode(item->[+36])        (@0x4db6ac-0x4db6bc — the
 *                                        FileIconItem's stored
 *                                        VLNodeItem*, +0 = m_node)
 *   m_root.setNode(node)                (@0x4db6c4-0x4db6d4 — the
 *                                        round-4f setNode: m_node =
 *                                        node + tag/name/dir members)
 *   if (m_root.m_strTag != "item")      (@0x4db6e0-0x4db754 — the
 *                                        QString != "item" @0x5cfa08;
 *                                        the ROOT node's tag was just
 *                                        refreshed by setNode)
 *       DIR path (@0x4db99c):
 *         g_vlCurrentNode = node        (@0x4db9bc — the .bss 0x647ea4
 *                                        global)
 *         loadItem(m_root)              (@0x4db9ec — the ctor's slot
 *                                        -20124 = loadItem; the view
 *                                        rebuilds under the new node)
 *         merge/focus tail @0x4db95c    (PENDING)
 *   else ITEM path (@0x4db754) — PENDING: s3 = QString(m_pkg->
 *         mountDir (+52)) (@0x4db75c-0x4db768); the " -o loop "
 *         (@0x5cfa3c) + "/" (@0x5d23b4) assembly via operator+= ×2
 *         (@0x4db79c/0x4db810); the VLInstructor open ("vlinstructor"
 *         @0x5cfd7c, ctor @0x4e2468 1960 B — the instructor window for
 *         the experiment); the 'l'/'ll'/'all' mode strings
 *         (@0x5cfd78-7a) pending their sites. */
void VLFileBrowser::procIconViewItemClicked(QListViewItem* item)
{
    if (!item)
        return;               /* vendor: the beqz @0x4db6a4 → 0x4db978
                                 = the cleanup + epilogue — confirmed
                                 round 8ab */

    QDomNode node = ((FileIconItem*)item)->nodeItem()->m_node;
    m_root.setNode(node);

    if (QString(m_root.m_strTag) != "item") {   /* the vendor compares a copy (0x4db6e0) */
        /* ROUND 8ab CORRECTION (the 6e misread): the vendor's DIR
         * path @0x4db99c-0x4db9fc = QDomNode() default-ctor (the
         * [0x647090] stub) → operator=(&g_vlCurrentNode, null)
         * (@0x4db9bc — the a1 = s0 = the FRESH NULL node, not the
         * clicked one — 6e read the dest as the source) → ~QDomNode
         * → loadItem(m_root) (@0x4db9f4 — the [0x647844] slot; the
         * a1 = s1 = &m_root via the 0x4db9f8 delay slot) → the
         * 0x4db95c tail = ~QDomNode(s5) + the epilogue — CLEANUP
         * ONLY (the 6d "merge/focus" note was speculative). So
         * entering a directory NULLS the tracker — loadItem's
         * selection-restore falls to the firstChild fallback. */
        g_vlCurrentNode = QDomNode();
        loadItem(m_root);
    } else {
        /* ITEM path @0x4db754 — the experiment-opening action (round
         * 6f), fully traced:
         *   s3 = QString(m_pkg->m_strMountDir (+52))     (@0x4db75c)
         *   s3 += "/"                                    (@0x4db79c —
         *                                                 the string
         *                                                 @0x5d23b4)
         *   s0 = m_root.dirPath()                        (@0x4db800 —
         *                                                 the [0x64745C]
         *                                                 slot = 0x4d7d78
         *                                                 = VLNodeItem::
         *                                                 dirPath — the
         *                                                 round-4f
         *                                                 skeleton's core
         *                                                 consumer)
         *   s3 += s0                                     (@0x4db818)
         *   VLInstructor ins(s3, true, m_pkg, this,
         *                    "vlinstructor")             (@0x4db888 —
         *                                                 the [0x6459D0]
         *                                                 slot = 0x4e2468;
         *                                                 STACK-constructed
         *                                                 at sp+72 — the
         *                                                 vendor's sret
         *                                                 buffer)
         *   ins.exec()                                   (@0x4db8a0 —
         *                                                 NK2Dialog::exec()
         *                                                 @0x43a5f4 (28 B)
         *                                                 — modal)
         *   then @0x4db8b0-0x4db8fc (decoded 2026-12-18; missing
         *   before): m_root.setNode(item's node.parentNode()) — the
         *   vptr+24 call is QDomNode::parentNode() (vtdump entry 32)
         *   through the item's VLNodeItem*; it returns m_root to the
         *   item's directory once the instructor closes. */
        QString labPath = m_pkg->m_strMountDir;
        labPath += "/";
        labPath += m_root.dirPath();
        VLInstructor ins(labPath, true, m_pkg, this, "vlinstructor");
        ins.exec();
        QDomNode up = ((FileIconItem*)item)->nodeItem()->node().parentNode();
        m_root.setNode(up);
    }
}

/* loadItem(VLNodeItem&) @0x4da8e4 (2656 B) — CALL-FLOW-LEVEL (round
 * 6c). Decoded phases:
 *  1. m_view->clear()                        (@0x4da934 — QListView::
 *                                             clear via vtable[139])
 *  2. if (!m_pkg) → the vendor's tail cleanup path @0x4dab40
 *  3. a LOCAL QList<VLNodeItem> at sp+68 (QGList ctor @0x4da954 + the
 *     _ZTV5QListI10VLNodeItemE vtable store @0x4da978) — consumed by
 *     the cleanup tail (QGList dtors ×3 region) — PENDING
 *  4. m_pkg->getItemListByNode(node, m_items) (@0x4da97c — the mangled
 *     _ZN9VLPackage17getItemListByNodeER10VLNodeItemR5QListIS0_E =
 *     (VLNodeItem&, QList<VLNodeItem>&) — the round-4g structure
 *     confirmed at the call-site level; fills the +248 member list)
 *  5. the creation loop (@0x4da9b0-0x4daa10; gated on the
 *     getItemListByNode return + m_items numNodes ([s4+24]) != 0):
 *     for each node: new(40) FileIconItem(n, m_view, prev) (@0x4da9d4
 *     slot = FileIconItem::FileIconItem(VLNodeItem*, QListView*,
 *     QListViewItem*)); m_view->ensureItemVisible(item) (@0x4da9ec);
 *     prev = item. The vendor walks with the PRIVATE QGList::locate(i)
 *     — QLNode = {data@0, prev@4, next@8} (qglist.h:50 — DATA FIRST,
 *     the doc-comment order lies) — s3 = [locate(i)+0] = the
 *     VLNodeItem*; the reconstruction uses the public QListIterator
 *     (same order — documented deviation; locate is private in this
 *     tree, the vendor's headers evidently differed).
 *  6. selection/scroll (@0x4daa38+): childCount; the QDomNode::isNull
 *     gate on the argument node; non-null → firstChild →
 *     setCurrentItem(firstChild) (vtable[151] @0x4daa94) →
 *     setOpen(firstChild, true) (vtable[149] @0x4daac8 — "li a2,1")
 *     → scroll verticalScrollBar()->setValue(itemPos(...))
 *     (@0x4daf5c-0x4daf8c).
 * PENDING (documented): the current-dir-restore text-compare phase
 * (QString copy/== ×6/×4 + QListView::currentItem @0x4dac0c-
 * 0x4dae3c), the 0x647ea4 .bss global (@0x4daa64), the
 * [0x644d9c] QList<T>::clear quirk slots (@0x4dab14/0x4db0b4), the
 * QGList dtor ×3 + operator delete tail (@0x4dab2c/0x4db0d4/0x4db110/
 * 0x4db304), and the isNull-true else path (@0x4dab70). */
/* loadItem @0x4da8e4 (2656 B) — the view populate + the selection-
 * restore tail. The head (clear + the pkg guard + getItemListByNode +
 * the FileIconItem loop) = round 6c. The TAIL (round 8t decode):
 *   - the m_items QGList cleanup (@0x4dab08-0x4dab34 — the
 *     [0x644D9C] clear + ~QGList — RAII in ours);
 *   - s2 = m_view->firstChild()                  (@0x4dab70);
 *   - the STACK VLNodeItem curNode(g_vlCurrentNode)
 *     (@0x4dab9c — [0x6462F4] = 0x4d1d9c = VLNodeItem(QDomNode&);
 *     the a1 = [0x6446FC]+32420 = 0x647EA4 = &g_vlCurrentNode — the
 *     shared .bss tracker; the sret = sp+48);
 *   - s2 == 0 → the currentItem branch (@0x4dad70): currentItem() ==
 *     0 → the fallback @0x4dafa8 (firstChild ×2 + the two [s1-vtable]
 *     calls + verticalScrollBar()->setValue(0) — scroll to top);
 *     currentItem != 0 → ~VLNodeItem(curNode) (@0x4dad98 — [0x64515C]
 *     = 0x4d120c — the qDebug-trace dtor) + cleanup + return;
 *   - s2 != 0 → the comparison state machine (@0x4dabc0-0x4dae44):
 *     operator==(QString, QString) ×3 — node->m_strName (s1+12) /
 *     node->m_strDir (s1+16) vs the current-text copies (the sp+24/32
 *     stack buffers); the s4/s6/s7/s8 flags = the RELEASE guards
 *     (0x4dac28-0x4dad58), NOT match indicators; **s0 = the last
 *     comparison result** (sltu s0,zero,v0 @0x4dae50);
 *   - s0 != 0 → the match action (@0x4daf14-0x4daf98 — INSTRUCTION-
 *     LEVEL): m_view->setCurrentItem(s2) (QListView vtable[151] via
 *     the libqte _ZTV9QListView relocs) + m_view->setSelected(s2,
 *     TRUE) (vtable[149], a2 = 1) + m_view->verticalScrollBar()->
 *     setValue(m_view->itemPos(s2));
 *   - s0 == 0 → 0x4dabb4 (the continuation).
 * PENDING the focused retrace: the comparison OPERANDS (what the
 * sp+24/32/44/56/60 buffers hold — the currentItem text chain) —
 * the implementation below keeps the round-6c selection approximation
 * (no behavior regression) until then. */
void VLFileBrowser::loadItem(VLNodeItem& node)
{
    m_view->clear();

    if (!m_pkg)
        return;              /* vendor: tail cleanup path @0x4dab40 */

    QList<VLNodeItem> unused;   /* sp+68: built and destroyed, never used */

    /* 0x4da990-0x4daa30 (2026-12-18): gated on the return value and the
     * count; index loop with at(i) */
    if (m_pkg->getItemListByNode(node, m_items) && m_items.count()) {
        QListViewItem* prev = 0;
        for (uint i = 0; i < m_items.count(); i++) {
            FileIconItem* item = new FileIconItem(m_items.at(i), m_view, prev);
            m_view->ensureItemVisible(item);
            prev = item;
        }
    }

    /* 0x4daa38-0x4daafc (2026-12-18): nothing more for an empty view; a
     * null tracker selects the first item and scrolls to the top */
    if (m_view->childCount() > 0) {
        if (g_vlCurrentNode.isNull()) {
            m_view->setCurrentItem(m_view->firstChild());
            m_view->setSelected(m_view->firstChild(), TRUE);
            m_view->verticalScrollBar()->setValue(0);
        } else {

            /* --- the selection-restore tail (round 8ac — the operands
             * RESOLVED; the 8t "PENDING" cleared) ---
             *   curNode = VLNodeItem(g_vlCurrentNode)   (@0x4dab9c — the
             *     [0x6462F4] slot = 0x4d1d9c; the ctor DERIVES the members
             *     via setNode — the 8ac vldeps.cpp correction — so curNode
             *     carries the tracker's tag/name/dir)
             *   s2 = m_view->firstChild()               (@0x4dab70)
             *   s2 == 0 → the currentItem region (@0x4dad70)
             *   the match loop (@0x4dabb4-0x4dad68): s1 = [s2+36] = the
             *     FileIconItem's VLNodeItem; the THREE chained gates —
             *     operator==(QString,QString) ×3: tag (@0x4dac14 — bnez →
             *     the name gate), name (@0x4dade4 — beqz → the release+loop),
             *     dir (@0x4dae3c — s0 = (v0 > 0) via the sltu @0x4dae50);
             *     the s4/s6/s7/s8 flags = the RELEASE guards (not match
             *     indicators); the walk = s2 = [s2+24] = the DELAY-SLOT
             *     nextSibling field read (@0x4dad60 — QListViewItem::
             *     nextSibling(), qlistview.h:187)
             *   match → the action @0x4daf14-0x4daf98: setCurrentItem(s2)
             *     (QListView vtable[151]) + setSelected(s2, TRUE) (vtable
             *     [149], a2 = 1) + verticalScrollBar()->setValue(itemPos
             *     (s2)) → b 0x4dad70 → currentItem() != 0 → ~curNode +
             *     cleanup + return
             *   no match (s2 == 0) → the currentItem region: currentItem()
             *     != 0 → cleanup+return (defensive); == 0 → the fallback
             *     @0x4dafa8-0x4db038: setCurrentItem(firstChild()) +
             *     setSelected(firstChild(), TRUE) + verticalScrollBar()->
             *     setValue(0) — scroll to top (the [s1-vtable] calls = the
             *     vtable[151]/[149] loads @0x4dafb8/0x4dafe4)
             * The round-6c approximation (firstChild + setOpen) is REPLACED —
             * the vendor loadItem has NO setOpen. */
            QListViewItem* s2 = m_view->firstChild();
            VLNodeItem curNode(g_vlCurrentNode);
            for (; s2; s2 = s2->nextSibling()) {
                VLNodeItem* in = ((FileIconItem*)s2)->nodeItem();
                if (in->tag() == curNode.tag() &&
                    in->name() == curNode.name() &&
                    in->dir() == curNode.dir()) {
                    m_view->setCurrentItem(s2);
                    m_view->setSelected(s2, TRUE);
                    m_view->verticalScrollBar()->setValue(m_view->itemPos(s2));
                    break;
                }
            }
            if (!m_view->currentItem()) {      /* no s2 test (a found item is current) */
                m_view->setCurrentItem(m_view->firstChild());
                m_view->setSelected(m_view->firstChild(), TRUE);
                m_view->verticalScrollBar()->setValue(0);
            }
        }
    }
}

