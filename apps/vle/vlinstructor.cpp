/* VLInstructor — reconstruction (round 7a, 2026-12-16).
 *
 * Class skeleton + ctor CALL-FLOW-LEVEL; the bodies land in rounds
 * 7b+ (full vendor map + C1 fragments in vlinstructor.h).
 */

#include "vlinstructor.h"
#include <qfile.h>        /* QFile — procEnterLab */
#include <qtextcodec.h>   /* QTextCodec — procEnterLab's GBK leg */
#include <qbrush.h>       /* QBrush — setPaper */
#include <qmime.h>         /* QMimeSourceFactory — the image dir */

extern QString FILE_EXTENDED_NAME; /* vlfile.cpp @0x6484a8 = ".vle" */
void showMainWindow(const char* path); /* vlfree.cpp @0x55c3d0 */

/* GBK literals (vendor .rodata): －－实验指导 @0x5cfdcc, 进入实验 @0x5cfe00,
 * 实例试验文件不存在，是否创建新的试验? @0x5cfe1c, 是 @0x5cecb8, 否 @0x5cecbc */
#define GBK_LAB_NOT_EXIST \
    "\xca\xb5\xc0\xfd\xca\xd4\xd1\xe9\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xb4\xb4\xbd\xa8\xd0\xc2\xb5\xc4\xca\xd4\xd1\xe9\x3f"
#define GBK_YES \
    "\xca\xc7"
#define GBK_NO \
    "\xb7\xf1"

#define GBK_GUIDE_SUFFIX \
    "\xa3\xad\xa3\xad\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"
#define GBK_ENTER_LAB "\xbd\xf8\xc8\xeb\xca\xb5\xd1\xe9"
#define GBK_GUIDE_PLAIN "\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"   /* 实验指导 @0x5cfdd0 */
#include <qaccel.h>        /* QAccel — initUI's key accelerators */
#include <qpushbutton.h>   /* the 进入实验 button */

/* C1 @0x4e2468 (1960 B) — CALL-FLOW-LEVEL (round 7a; fragments in the
 * header):
 *   NK2Dialog(parent, name, 1, true, 0)   (@0x4e249c — the [0x647648]
 *                                         slot = NK2Dialog::C1 0x43b1ec)
 *   vtable stores (primary + secondary — the nk2 MI pattern; the
 *   conforming single inheritance stands in)
 *   m_path = path                        (@0x4e2528 operator=)
 *   m_xmlPath = path + ".xml"            (@0x4e2548-0x4e2580)
 *   the six "" members (@0x4e25f4-0x4e2654), the s2 structure's
 *   byte flag + [0x644d9c]-quirk QList clear (@0x4e2660-678), the
 *   bool/pkg storage sites: PENDING (7b trace)
 *   initUI()                             (@0x4e2690 — the [0x6462B8]
 *                                         slot = 0x4ddb54)
 *   QGList dtors ×2 + QString cleanup    (@0x4e27d4/0x4e2bdc) */
/* C1 @0x4e2468 (1960 B) — INSTRUCTION-LEVEL (round 8k; the 7a
 * fragments completed):
 *   NK2Dialog(parent, name, 1, true, 0)   (@0x4e24c8 — the [0x647648]
 *                                          slot; parent/name from the
 *                                          caller's [16]/[20] stack
 *                                          words — the vendor's 6-slot
 *                                          call layout vs the 5-param
 *                                          mangled form = the ODR/
 *                                          declaration drift documented
 *                                          in the header note; both
 *                                          call sites @0x4db888/
 *                                          @0x51fd68 and the callee
 *                                          agree on [16]/[20], a4
 *                                          ignored — self-consistent
 *                                          within one TU like ours)
 *   vtable stores ([this]/[this+36]/[this+168] = _ZTV+8/+452/+496 —
 *                   the nk2 MI pattern, compiler machinery)
 *   m_path = path                        (@0x4e2508 manual d-store +
 *                                          refcount++; the null guard
 *                                          @0x4e24f4 → makeSharedNull
 *                                          @0x4e2700 = the null-safe
 *                                          copy; the redundant
 *                                          operator= @0x4e2530)
 *   [tagRubric member ctor]              (@0x4e2510-0x4e2518 — the
 *                                          [0x644A28] slot = 0x4e4dcc)
 *   m_pkg = pkg; m_b = b;                (@0x4e253c/0x4e2540)
 *   xml = m_path + fromLatin1(".xml")    (@0x4e2548-0x4e2588 — the
 *                                          TEMPORARY, not a member)
 *   if (!parseRubric(xml, m_rubric)) {   (@0x4e25dc — the [0x6459B0]
 *                                          slot; v0 == 0 → the reset)
 *       str1..str5 = "";                 (@0x4e25f4-0x4e265c — the
 *                                          7a "six '' members" = FIVE,
 *                                          all tagRubric QStrings)
 *       items.del_item = 1;              (@0x4e266c sb — the QGList's
 *                                          QCollection byte @list+4)
 *       items.clear();                   (@0x4e2678 — QGList::clear —
 *                                          the a0 = list set by the
 *                                          0x4e25e0 delay slot)
 *   }
 *   initUI();                            (@0x4e2690 — the [0x6462B8]
 *                                          slot; BOTH paths reach it)
 *   cleanup: the xml temp release        (@0x4e2698) + the 7a
 *   "[0x644d9c] again + QGList dtors ×2" tail @0x4e27b4-0x4e27dc —
 *   the QGList vptr-reset/clear/dtor sequence on the rubric list
 *   (tagRubric internals — pending the tagRubric round; RAII covers
 *   our form). The exception pads @0x4e2738 (~NK2Dialog + 
 *   _Unwind_Resume) are compiler machinery. */
VLInstructor::VLInstructor(QString& path, bool b, VLPackage* pkg,
                           QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_path = path;
    m_pkg = pkg;
    m_b = b;
    QString xml = m_path + ".xml";
    if (!parseRubric(xml, m_rubric)) {
        m_rubric.str1 = "";
        m_rubric.str2 = "";
        m_rubric.str3 = "";
        m_rubric.str4 = "";
        m_rubric.str5 = "";
        /* @0x4e266c: the inline QCollection::setAutoDelete (the
         * del_item byte at list+4) */
        m_rubric.items.setAutoDelete(TRUE);
        m_rubric.items.clear();
    }
    initUI();
}

/* D1 @0x4e33b8 (2068 B) / D0 @0x4e3bcc (2048 B) — PENDING [skeleton]:
 * the member cleanup lists (the six QStrings, the s2 structure, the
 * tab widgets) come with 7b. */
/* D1 @0x4e33b8 (2068 B) / D0 @0x4e3bcc (2048 B) — scanned (round
 * 8p): the MI vtable-reset stores ([this]/[this+36]/[this+168] =
 * _ZTV+8/+452/+496 + the [this+268] = _ZTV+460 QGList-vptr surgery
 * @0x4e3428 — compiler machinery) + **m_rubric.items QGList::clear
 * ×2** (@0x4e3404/0x4e3420 — the [0x644D9C] slot, the same list
 * twice) + ~QGList ×4 (@0x4e343c/0x4e3714/0x4e3a08/0x4e3a2c — the
 * rubric list + the QString-member teardown chain) + the QString
 * release sequences + operator delete @0x4e3618. D0 mirrors with the
 * extra landing-pad sets (0x4e4418-0x4e4a2c). NO non-RAII action —
 * no losetuploop (contrast VLPkgBrowser's dtor), no widget deletes
 * (Qt parent-child) — the C++ member destruction covers it all.
 * DEVIATION (documented): the vendor's del_item = 1 (the C1 reset
 * path) makes ~QGList free the item structs; ours leaves the default
 * del_item = 0 — no observable difference while parseRubric is a
 * stub (the list stays empty). */
VLInstructor::~VLInstructor()
{
    /* D1 @0x4e3bcc (2026-12-18; was empty): the rubric list is cleared
     * first (0x4e3c18), then the members destruct (QList<tagDetail>,
     * autoDelete → the items are freed) */
    m_rubric.items.clear();
}

/* PENDING [skeletons] — vendor addresses/sizes:
 *   initUI       @0x4ddb54 (2280 B)
 *   initTabBar   @0x4dcb80  (408 B)
 *   procEnterLab @0x4de43c (3540 B)
 *   procSelectTab @0x4e202c (328 B) */
/* initUI @0x4ddb54 (2280 B), identical to the vendor (2026-12-19).
 * Caption: str4 + tr(" -- guide") or tr(guide) when str4 is empty.
 * Tab bar (320 x 30) with Left/Right accelerators (0x1012/0x1014); a
 * rich-text CTextEdit at (10, 35), white paper, with the lab file's
 * directory added to its mime source path. Only when m_b (ctor arg 2)
 * is set is there an Enter button (70 x 24, centred below the text,
 * accelerator 0x1005 -> procEnterLab); the text is then height() - 80
 * high, else height() - 40. VLEMainWindow opens the guide with
 * m_b = false, VLFileBrowser with true. */
void VLInstructor::initUI()
{
    setFixedSize(320, 214);
    move(0, 0);
    if (m_rubric.str4 != "")
        setCaption(m_rubric.str4 + tr(GBK_GUIDE_SUFFIX));
    else
        setCaption(tr(GBK_GUIDE_PLAIN));
    QAccel* accel = new QAccel(this, (const char*)0);
    m_tabBar = new NK2TabBar(TRUE, TRUE, this, 0);
    m_tabBar->setFixedSize(320, 30);
    m_tabBar->move(0, 0);
    connect(m_tabBar, SIGNAL(selected(int)),
            this, SLOT(procSelectTab(int)));
    int id = accel->insertItem(4114, -1);          /* 0x1012 */
    accel->connectItem(id, m_tabBar, SLOT(leftbtnClicked()));
    id = accel->insertItem(4116, -1);              /* 0x1014 */
    accel->connectItem(id, m_tabBar, SLOT(rightbtnClicked()));
    m_textEdit = new CTextEdit(this, 0);
    m_textEdit->move(10, 35);
    m_textEdit->setTextFormat(Qt::RichText);
    if (m_b) {
        m_textEdit->setFixedSize(300, height() - 80);
        QPushButton* enter = new QPushButton(tr(GBK_ENTER_LAB), this, 0);
        enter->setFixedSize(70, 24);
        enter->move((width() - enter->width()) / 2,
                    m_textEdit->y() + m_textEdit->height() - 1 + 11);
        connect(enter, SIGNAL(clicked()), this, SLOT(procEnterLab()));
        id = accel->insertItem(4101, -1);          /* 0x1005 */
        accel->connectItem(id, this, SLOT(procEnterLab()));
    } else {
        /* no Enter button: the text area takes its space */
        m_textEdit->setFixedSize(300, height() - 40);
    }
    m_textEdit->setPaper(QBrush(Qt::white, Qt::SolidPattern));
    QMimeSourceFactory* fac = m_textEdit->mimeSourceFactory();
    QString dir = m_path.left(m_path.findRev('/', -1, TRUE) + 1);
    fac->addFilePath(dir);
    m_textEdit->setMimeSourceFactory(fac);
    m_textEdit->setFocus();
    initTabBar();
    if (m_tabBar->count() != 0)
        m_tabBar->setCurrentItem(0);
}

/* initTabBar @0x4dcb80 (408 B) — INSTRUCTION-LEVEL (round 8m): the
 * tab-bar populate:
 *   for (uint i = 0; i < m_rubric.items.count(); i++)
 *                                                (@0x4dcbaC/0x4dcbe0
 *                                                 — the count re-read
 *                                                 [list+24] = numNodes
 *                                                 each iteration)
 *       data = m_rubric.items.locate(i)->data;  (@0x4dcbfc)
 *       data2 = g_nodeTagList.locate((uint)data[0])->data;
 *                                            (@0x4dcc20 — a0 =
 *                                             [0x6468BC] = 0x647e70 =
 *                                             the global registry; the
 *                                             index = data[0] = the
 *                                             item id)
 *       [the vendor reads data2+4 UNGUARDED when locate returns 0
 *        (a1 = 0+4 → crash @0x4dcc38) — the id is always in range
 *        in the vendor's flow; reproduced unguarded (2026-12-18)]
 *       name = *(QString*)(data2 + 4);        (@0x4dcc38-0x4dcc40 —
 *                                              the QString copy-ctor)
 *       m_tabBar->appendItem(name);           (@0x4dcc58 — [0x645D48]
 *                                              = 0x45c1b0 = NK2TabBar::
 *                                              appendItem; a0 =
 *                                              [this+304])
 *       ~name;                                (@0x4dcc60-0x4dcc84)
 * The item/registry struct layouts RESOLVED round 8ai: the rubric
 * item = rubricItem {int idx@0, QString str@4} (the vendor new(8)
 * @0x4dd538); the registry item = nodeTag {code@0, name@4, f8@8,
 * f12@12} (loadDefaultTag round 4g). */
void VLInstructor::initTabBar()
{
    /* @0x4dcb80 (corrected 2026-12-18): count() is re-read each pass
     * (0x4dcbe0) and neither lookup is null-checked — the inline at()
     * yields 0 for a missing node and the name is copied from 0+4. */
    for (uint i = 0; i < m_rubric.items.count(); i++) {
        tagDetail* ri = m_rubric.items.at(i);              /* 0x4dcbfc */
        nodeTag* it = g_nodeTagList.at((uint)ri->idx);   /* 0x4dcc20 */
        QString name = it->name;                           /* 0x4dcc40 */
        m_tabBar->appendItem(name);                        /* 0x4dcc58 */
    }
}

/* procEnterLab @0x4de43c (3540 B) — CALL-FLOW-LEVEL (round 8n; the
 * middle temp churn @0x4de90c-0x4dea30 partially traced, the
 * information-return convention pending):
 *   p = m_path + FILE_EXTENDED_NAME       (@0x4de478-0x4de4a8 — the
 *                                          [0x6457CC] slot = 0x6484a8 =
 *                                          &FILE_EXTENDED_NAME ".vle" —
 *                                          runtime-probed: the global
 *                                          @0x6484a8 = ".vle" (len 4))
 *   QFile f(p);                           (@0x4de4b8)
 *   if (!f.exists()) {                    (@0x4de514/0x4de528)
 *       NK2MessageBox::information(this, QString(""),
 *           GBK_LAB_NOT_EXIST, GBK_YES, GBK_NO, &QString(), 0, -1);
 *                                           (@0x4de5d0 — [0x646E60] =
 *                                            0x441270 = information —
 *                                            the 是/否 strings as the
 *                                            button/detail1 params;
 *                                            the query function
 *                                            (0x4412dc) is NOT used
 *                                            here)
 *       [VENDOR QUIRK CORNER @0x4de5dc/0x4de6f8/0x4dec24: the vendor
 *        captures the information v0 residual (move s0,v0 before the
 *        release clobbers it) and branches: s0 == 0 → showMainWindow(0)
 *        @0x4dec24 (the bare main window). The vendor's information
 *        returns the dialog result; ours is void — the return-value
 *        convention lands with the NK2MessageBox return round.
 *        Documented, not reproduced.]
 *       return;                            (@0x4de73c — QFile D1 + epilogue)
 *   }
 *   [the exists path:]
 *   p = m_path + FILE_EXTENDED_NAME;      (@0x4de744-0x4de768 — the s4
 *                                          rebuild; s4 = sp+88 via the
 *                                          0x4de528 b's DELAY SLOT)
 *   if (m_pkg) {                          (@0x4de7a0/0x4de7a8 —
 *                                          [this+300]; null → 0x4de90c)
 *       p.replace(0, m_pkg->m_strMountDir.length() + 1, QString(""));
 *                                           (@0x4de820-0x4de874 — the
 *                                            mountDir copy @0x4de82c;
 *                                            v1 = [mountDir.d+12] = len
 *                                            @0x4de83c; X = len+1 (the
 *                                            separator); replace(uint,
 *                                            uint, QString&) strips the
 *                                            "mountDir/" prefix)
 *   }
 *   addRecentItemToList(p, QString(""), m_rubric.str4);
 *                                           (@0x4de970 — [0x645578] =
 *                                            0x4c4258 = vlfree.cpp's
 *                                            round-4 function — the lab
 *                                            joins the recent list with
 *                                            the STRIPPED path + the
 *                                            rubric title)
 *   bytes = QTextCodec::codecForName("GBK")->fromUnicode(
 *               m_path + FILE_EXTENDED_NAME);
 *                                           (@0x4dea54-0x4deab8 — the
 *                                            UNSTRIPPED path, GBK-
 *                                            encoded; codecForName
 *                                            ("GBK"@0x5ccdf0, 0))
 *   showMainWindow(bytes.data());          (@0x4dead0 — [0x6470AC] =
 *                                            0x55c3d0 = showMainWindow
 *                                            (char const*) — vlfree.cpp
 *                                            round 3b: VLEMainWindow
 *                                            (path, parent, 0) + exec —
 *                                            the lab opens in the main
 *                                            window)
 *   [~QGArray + the temp releases + QFile D1 → return] */
void VLInstructor::procEnterLab()
{
    QFile f(m_path + FILE_EXTENDED_NAME);
    if (!f.exists()) {
        int r = NK2MessageBox::information(this, QString(""),
            tr(GBK_LAB_NOT_EXIST), tr(GBK_YES), tr(GBK_NO),
            QString(), 0, -1);           /* tr() on all three (Ghidra) */
        if (r == 0)
            showMainWindow(0);
    } else {
        QString file = m_path + FILE_EXTENDED_NAME;
        QString pkgPath("");
        QString title = m_rubric.str4;
        if (m_pkg) {
            pkgPath = QString(m_pkg->m_strPath);
            file.replace(0, QString(m_pkg->m_strMountDir).length() + 1,
                         QString(""));
        }
        addRecentItemToList(file, pkgPath, title);
        showMainWindow(QTextCodec::codecForName("GBK")
                           ->fromUnicode(m_path + FILE_EXTENDED_NAME));
    }
}

/* procSelectTab @0x4e202c (328 B) — INSTRUCTION-LEVEL (round 8m):
 * the tab-selection slot (initUI's connect(m_tabBar, selected(int),
 * this, procSelectTab(int))):
 *   node = m_rubric.items.locate(index)       (@0x4e2054 — the
 *                                              [0x645724] stub =
 *                                              QGList::locate (the
 *                                              walk inside the inline
 *                                              QList<tagDetail>::at);
 *                                              a0 = this+268 = the
 *                                              rubric list)
 *   data = items.at(index)                    (@0x4e2060-68 — the inline
 *                                              QGList::at: node ? node->
 *                                              data : 0. NO bounds check
 *                                              and NO null guard — an
 *                                              out-of-range index passes
 *                                              (QString*)4; corrected
 *                                              2026-12-18)
 *   text = converRichText(data->str);         (@0x4e2078 — sret sp+24;
 *                                              the arg aliases the stored
 *                                              rich text at data+4)
 *   text = text;                              (@0x4e2090 — operator=(s0,
 *                                              s0): a source-level self-
 *                                              assignment, reproduced)
 *   m_textEdit->setText(text);                (@0x4e20a8 — CTextEdit::
 *                                              setText; a0 = [this+244]) */
void VLInstructor::procSelectTab(int index)
{
    QString text = converRichText(m_rubric.items.at(index)->str);
    text = text;
    m_textEdit->setText(text);
}

