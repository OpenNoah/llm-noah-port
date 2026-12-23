#ifndef VLDEPS_H
#define VLDEPS_H

/* PARTIAL dependency declarations for the VL/NK2 framework classes and
 * free functions that VLMainWnd (round 3b) references. Each is a later
 * reconstruction round of its own; the bodies here are DOCUMENTED STUBS
 * (dead behind the integrity gate). Signatures are taken from the
 * vendor's mangled names / call sites — all verified against dynsym.
 * Vendor addresses in the comments = bin/VLE .text VAs. */

#include <qstring.h>
#include <qwidget.h>
#include <qdialog.h>
#include <qpixmap.h>
#include <qlistview.h>
#include <qiconview.h>
#include <qglist.h>       /* QGList — tagRubric's item list (8k) */
#include <qpe/config.h>   /* Config — libqpe's config class (NK2Config's base) */
#include <stdio.h>       /* VLPackage::m_file */
#include "nk2dialog.h"   /* VLFileBrowser/VLPkgBrowser are NK2Dialog descendants (Thn168 thunks) */

/* ---- tagPackag — the embedded package-metadata tag struct (48 B =
 * 10 QStrings + 2 ints; vendor WEAK inline ctor @0x4d91e8 (1856 B) /
 * dtor @0x4d8868 (1712 B): 10× operator=("") + the int slots zeroed →
 * shared-null state). Member names/offsets from parseInfo's dispatch
 * (round 4c): the info.xml tree <root ver="..."><name>..</name>
 * <stage>..</stage><subject>..</subject><data_size>N</data_size>
 * <index_size>N</index_size><publisher code=".." name=".."/>
 * <module code=".." name=".."/><tags_type code=".." name=".."/>…
 * Inline definitions keep our linkage weak/COMDAT like the vendor's. */
class tagPackag
{
public:
    /* The vendor assigns "" to every string (empty, NOT null — isNull()
     * is false), in member order (2026-12-18; ours left them null). */
    inline tagPackag() {
        ver = "";
        name = "";
        stage = "";
        subject = "";
        data_size = 0;
        index_size = 0;
        publisher_code = "";
        publisher_name = "";
        module = "";
        module_name = "";
        tags_type_code = "";
        tags_type_name = "";
    }
    inline ~tagPackag() { }
    QString ver;            /* +0  (obj +4)  root.attribute("ver") */
    QString name;           /* +4  (obj +8)  <name> text */
    QString stage;          /* +8  (obj +12) <stage> text */
    QString subject;        /* +12 (obj +16) <subject> text */
    int data_size;          /* +16 (obj +20) <data_size> text.toInt(0, 10) */
    int index_size;         /* +20 (obj +24) <index_size> text.toInt(0, 10) */
    QString publisher_code; /* +24 (obj +28) <publisher> attribute("code") */
    QString publisher_name; /* +28 (obj +32) <publisher> attribute("name") */
    QString module;         /* +32 (obj +36) <module> attribute("code") —
                             * isValidPkg compares with gs_PackageFlag
                             * ("dx" = 电学); the +36 QString is never
                             * destroyed (vendor leak quirk) */
    QString module_name;    /* +36 (obj +40) <module> attribute("name") */
    QString tags_type_code; /* +40 (obj +44) <tags_type> attribute("code") */
    QString tags_type_name; /* +44 (obj +48) <tags_type> attribute("name") */
};

class QDomDocument;
class QDomNode;
class VLNodeItem;
template <class T> class QList;

/* ---- VLNodeItem — the package content-tree node (QDom-backed).
 * Layout RESOLVED (round 4f): +0 QDomNode m_node (constructed IN PLACE
 * at `this` — the vendor calls QDomNode::QDomNode(this)), +8/+12/+16
 * QStrings. Ctor @0x4d0cdc: members = "" (null-init + operator=
 * (const char*) ×3). Ctor(QDomNode&) @0x4d1d9c: m_node = node +
 * members stay NULL (no "" assignment — vendor asymmetry, reproduced).
 * Dtor @0x4d120c: **qDebug("~VLNodeItem") trace** (@0x5cf9fc) + the
 * three QStrings + ~QDomNode tail call. setNode @0x4d148c: m_node =
 * node; isNull → the vendor's no-op pair (construct + destruct a stack
 * VLNodeItem @0x4d1798 — only observable via the dtor trace;
 * reproduced); else tagName → +8, attribute("name") → +12, and +16 =
 * attribute("dms_id") when tagName == "item" ELSE attribute("dir").
 * dirPath @0x4d7d78 (2444 B): the ancestor dir-path builder — walks
 * parentNode() up, prepending attribute("dir") + "/" per level,
 * "root"-terminated, "item"-special-cased at the head; body pending. */
#include <qdom.h>
class VLNodeItem
{
public:
    VLNodeItem();
    VLNodeItem(QDomNode& node);
    ~VLNodeItem();
    void setNode(QDomNode& node);
    QString dirPath();
    /* inline accessor (2026-12-18): calls through the returned reference
     * stay virtual, as in the vendor's procUp/procIconViewItemClicked
     * (vptr+24 = QDomNode::parentNode); a call on m_node directly is
     * devirtualised. */
    QDomNode& node() { return m_node; }
    /* by-value accessors (2026-12-18): loadItem's match loop copies both
     * sides of each comparison (QString copy ctor ×2 per operator==) */
    QString tag()  { return m_strTag; }
    QString name() { return m_strName; }
    QString dir()  { return m_strDir; }
    QDomNode m_node;     /* +0  the XML node */
    QString  m_strTag;   /* +8  el.tagName() */
    QString  m_strName;  /* +12 el.attribute("name") */
    QString  m_strDir;   /* +16 attribute("dms_id") for "item" nodes,
                          *    else attribute("dir") */
};

/* ---- VLPackage — the courseware package loader. 76-byte object;
 * layout RESOLVED (round 4):
 *   +0   QString m_strPath        (the package file path)
 *   +4   tagPackag m_tag          (48 B — subject @+16, module @+36)
 *   +52  QString m_strMountDir    (loop-mount point; procRecentClicked
 *                                  joins mountDir + "/" + labfile)
 *   +56  QDomDocument* m_pContentDoc  (getItemListByNode: QDomDocument
 *                                  ("content") + the content.xml parse)
 *   +60  QDomDocument* m_pInfoDoc     (parseInfo: QDomDocument ("info"))
 *   +64  QDomDocument* m_pTagDoc      (parseTagConfig: QDomDocument
 *                                  ("taginfo") — config.xml)
 *   +68  int m_errCache           (isValidPkg's cached error code)
 *   +72  FILE* m_file             (fopen(path_gbk, "rb") in the ctor —
 *                                  only when isValidPkg() == 0) */
class VLPackage
{
public:
    VLPackage(const QString& path);          /* @0x4d77c8 (728 B) — IMPLEMENTED */
    ~VLPackage();                            /* @0x4d076c (696 B) — IMPLEMENTED */
    int  isValidPkg();                       /* @0x4d0620 (136 B) — IMPLEMENTED:
                                                cached; module != gs_PackageFlag
                                                → 2 (数据包格式错误); callers
                                                index VLPKG_ERROR_MSG WITHOUT
                                                bounds check */
    void umountISO();                        /* @0x4d06a8 (196 B) — IMPLEMENTED:
                                                system("umount <mountDir> ") */
    void mountISO();                         /* @0x4d2bb8 (1324 B) — IMPLEMENTED
                                                (round 4b): info.xml exists →
                                                return; mount -t iso9660 "%s"
                                                %s -o loop; printf trace line
                                                609; system() == -1 → puts
                                                ("mount error") + umount
                                                rollback */
    int  readPackageInfo();                  /* @0x4d70f4 (1748 B) — IMPLEMENTED
                                                (round 4b): errCache gate →
                                                SD//mnt/mmc + exists gates
                                                (err 1) → timestamp cache key
                                                → m_strMountDir = gs_isonode +
                                                key → mkdir -p → mountISO →
                                                parseInfo + parseTagConfig */
    void parseInfo();                        /* @0x4d5940 (6068 B) — IMPLEMENTED
                                                (round 4c): new QDomDocument
                                                ("info") → info.xml whole-file
                            read (new char[size+1], buf[size]=0) →
                                                fromUtf8 → setContent → root
                                                check → ver attribute + the
                                                name/stage/subject/data_size/
                                                index_size/publisher/module/
                                                tags_type child dispatch;
                                                corrected 2026-12-18: the doc
                                                is created only if missing, a
                                                failed parse returns, and the
                                                doc is deleted at the end */
    void parseTagConfig();                   /* @0x4d30e4 (7284 B) — decoded
                                                2026-12-18 (vldeps.cpp); was an
                                                empty stub */
    bool getItemListByNode(VLNodeItem& node, QList<VLNodeItem>& list);
                                             /* @0x4d4d58 (3048 B) — decoded
                                                2026-12-18 (vldeps.cpp); returns
                                                bool (was a void stub) */
    /* By-value getter (name ours): procRecentClicked's join makes one
     * more copy of the mount dir than a direct member read would. */
    QString mountDir() { return m_strMountDir; }
    QString m_strPath;          /* +0 */
    tagPackag m_tag;            /* +4 */
    QString m_strMountDir;      /* +52 */
    QDomDocument *m_pContentDoc;/* +56 */
    QDomDocument *m_pInfoDoc;   /* +60 */
    QDomDocument *m_pTagDoc;    /* +64 */
    int m_errCache;             /* +68 */
    FILE* m_file;               /* +72 */
};

/* Exported error-message table (vendor dynsym OBJECT, size 20 = 4 ptrs
 * + NULL terminator; strings at 0x5cdb94/0x5cf610/0x5cfb94/0x5cdc9c).
 * Vendor places it in .data (0x6444a0 — writable pointer array, NOT
 * .rodata): declared non-const-array to match the section. */
extern const char *VLPKG_ERROR_MSG[];

/* ------------------------------------------------------------------ */
/* g_nodeTagList / loadDefaultTag / nodeTag / DEFAULT_TAG — round 4g.
 *
 * g_nodeTagList — vendor .bss 0x647e70, size 32 = **QGList** exactly
 * (vptr@0, del_item@4, firstNode@8, lastNode@12, curNode@16,
 * curIndex@20, numNodes@24, iterators@28). parseTagConfig's entry
 * `sb 1,4(v1)` = the inlined **setAutoDelete(TRUE)** (QCollection's
 * del_item bool — qcollection.h), then clear() via the unresolved
 * zero GOT slot (bound to QGList::clear by ld.so); its @0x4d354c check
 * `lw 24(a0); bnez` = the inlined **count() == 0** → loadDefaultTag.
 *
 * nodeTag — the 16-byte heap item the list holds (NOT VLNodeItem:
 * loadDefaultTag inlines FOUR QString null-inits at +0/+4/+8/+12 —
 * no QDomNode ctor). Consumer rounds name the fields; the defaults:
 *   +0 code, +4 name, +8/+12 = tr("true") flags.
 *
 * loadDefaultTag @0x4d2254 (1432 B, GLOBAL): clear → per DEFAULT_TAG
 * entry: new(16) item, f0 = QObject::tr(code), f4 = QObject::tr(name),
 * f8 = f12 = QObject::tr("true"), QGList::append(void*). The tr
 * context is QObject itself (not a class tr).
 *
 * DEFAULT_TAG — vendor .data 0x6444b4 (right after VLPKG_ERROR_MSG),
 * size 48 = 12 pointers = 6 {code, name} pairs (实验默认标签): */
#include <qglist.h>
#include <qlist.h>
struct nodeTag              /* the registry item; the vendor's name, from its
                               QList<nodeTag> template instances (formerly
                               VLTagItem here) */
{
    QString code;           /* +0  tr(DEFAULT_TAG[2i])   — "symd"… —
                            * parseRubric's scan matches the element
                            * tagName against this (@0x4dd4a0) */
    QString name;           /* +4  tr(DEFAULT_TAG[2i+1]) — 实验目的… —
                            * initTabBar reads this (@0x4dcc38) */
    QString f8;             /* +8  tr("true"); parseTagConfig: index= */
    QString f12;            /* +12 tr("true"); parseTagConfig: detail= */
};
/* QList<nodeTag> (32 B — QList adds nothing to QGList): its PUBLIC
 * inline wrappers explain the vendor's call sites — clear() →
 * QGList::clear (UND import 193; the vendor linker anomalously routed
 * it through a zero GOT slot that ld.so binds — the same call),
 * append(const T*) → QGList::append(void*) (the vendor's stub call),
 * count() inlined from numNodes@+24, setAutoDelete public (QCollection)
 * — parseTagConfig's `sb 1,4` entry store. */
extern QList<nodeTag> g_nodeTagList;   /* 0x647e70 (.bss, 32 B) */
extern const char *DEFAULT_TAG[];        /* 0x6444b4 (.data, 48 B) */
void loadDefaultTag();                   /* 0x4d2254 (1432 B) */

/* ---- FileIconItem @0x4dc6b4 (1076 B) — the QListViewItem subclass of
 * the icon-view entries (loadItem news 40 B = sizeof(FileIconItem);
 * ctor (VLNodeItem*, QListView*, QListViewItem* after) @slot 0x645974).
 * Body PENDING: the vendor ctor stores the node and does
 * setText(0)/setPixmap via the zero-GOT-slot family (the VLPkgBrowser/
 * item rounds decode it). The stub chains the base (view, after). */
class FileIconItem : public QListViewItem
{
public:
    FileIconItem(VLNodeItem* node, QListView* view, QListViewItem* after);
    VLNodeItem* nodeItem() const { return m_nodeItem; }
        /* the vendor reads [item+36] raw (procIconViewItemClicked
         * @0x4db6b4: QDomNode(item->[+36]) — the stored VLNodeItem*,
         * whose +0 is the QDomNode) */
private:
    VLNodeItem* m_nodeItem;   /* vendor +36 */
};

/* ---- VLFileBrowser — the package file browser dialog (NK2Dialog
 * descendant; procDirectLoadFile creates it with objectName
 * "vlfilebrowser" and exec(true)s it). Moved to vlfilebrowser.h
 * (round 6a): the class skeleton + ctor instruction-level (NK2Dialog
 * base, +244 VLPackage*, +248 QList<VLNodeItem>, +280 VLNodeItem
 * root, loadItem(root) in the ctor); the 12-method vendor map
 * (~12.5 KB) and the loadItem structure are documented in that
 * header — bodies land in 6b+. */

/* ---- VLPkgBrowser — the "open all" package browser (procOpenAllClick
 * creates it lazily with objectName "all", 280-byte object). Vendor
 * surface (~15 methods, 12 KB): initIconView, initTitleWidgets,
 * addOnePackage(QString const&), addPackageToView, procSearchPkg,
 * toProcSearchPkg, loadPkgFromConfig, procLoadPkg, showFileBrowser,
 * procIconViewItemClicked(QIconViewItem*), procTitleButtonClicked + moc
 * (signals: clicked(QIconViewItem*), oneFileHaveFound(QString const&),
 * ...). Full round pending. */
/* ---- VLPkgBrowser — moved to vlpkgbrowser.h (round 8a): the package
 * browser (the "open all" dialog). ---- */

/* ---- tagRubric — the lab rubric: VLInstructor's parsed lab structure
 * (round 8k). The vendor: C1 @0x4e2468 constructs it as the +248
 * member (tagRubric::tagRubric() @0x4e4dcc, 1148 B — the five QString
 * members = null + the embedded QGList init + the del_item byte = 0
 * @0x4e4f44); parseRubric(QString&, tagRubric&) @0x4dcd18 (3644 B)
 * fills it from the lab XML. Layout (VERIFIED via the ctor stores +
 * the C1/parseRubric/initTabBar/procSelectTab uses):
 *   +0..+16  five QString members (the C1 reset path re-assigns ""
 *            ×5 @0x4e25f4-0x4e265c — semantic names PENDING
 *            parseRubric; neutral str1..str5 here)
 *   +20      QGList items — the lab item list: vptr@+20,
 *            del_item@+24 (the QCollection protected byte — the C1
 *            reset path pokes it to 1 @0x4e266c), firstNode@+28,
 *            lastNode@+32, curNode@+36, curIndex@+40,
 *            numNodes@+44 (initTabBar's count read = [list+24] =
 *            numNodes ✓), iterators@+48
 * The item TYPE is pending parseRubric (initTabBar walks the items:
 * locate(i)->data → [data] = an index into the global QGList
 * registry @0x647e70 → locate → data2 → QString(data2+4) = the tab
 * name → NK2TabBar::appendItem). ---- */
/* QGList's ctor/dtor are PROTECTED in this Qt (qglist.h:80/82) —
 * the vendor embeds a QGList at tagRubric+20 (the vptr sits there),
 * so their build had a public-construction path; the minimal
 * subclass below adds nothing (same layout, same vtable). */
/* (2026-12-18) The vendor's list is QList<tagDetail> (its vtable,
 * clear/count/dtor/deleteItem instantiations are in the binary), so
 * autoDelete frees the items through QList<tagDetail>::deleteItem. The
 * old QGList subclass is replaced; tagDetail is declared below. */
struct tagDetail;

/* the vendor's global tab-name registry: the embedded QGList @0x647e70
 * (.bss) — loadDefaultTag fills it (the [0x6468BC] slot = its address;
 * the users @0x4d0794 VLPackage::~VLPackage QGList::clear, 0x4d2290/
 * 0x4d248c loadDefaultTag), VLInstructor::initTabBar looks names up
 * by the item id. Ours: a global of the public-construction subclass
 * (the vendor's bss instance gets its vptr from the vendor's
 * init path — pending the loadDefaultTag round). */

/* ROUND 8ai CONSOLIDATION: the round-8k `tabNameList g_tabNames` and
 * the round-4g `QList<nodeTag> g_nodeTagList` were TWO rebuild
 * globals for the ONE vendor object @0x647e70 (symtab: g_nodeTagList;
 * the [0x6468bc] slot = its address, read by all 15 -24100(gp) sites
 * incl. initTabBar @0x4dcc20 and parseRubric @0x4dd448). They are now
 * ONE: g_nodeTagList (the symtab name). The tabNameList class is gone. */

/* the rubric item parseRubric appends (the vendor new(8) @0x4dd538): */
struct tagDetail   /* vendor name (QList<tagDetail>); was rubricItem */
{
    int     idx;   /* +0  the g_nodeTagList index at the match
                     *     (@0x4dd578 sw s1,0(s2)) — initTabBar maps
                     *     it back to the nodeTag (@0x4dcc20) */
    QString str;   /* +4  elem.text() — the shared_null init @0x4dd56c
                     *     then the operator= @0x4dd59c */
};

class tagRubric
{
public:
    tagRubric();                     /* @0x4e4dcc (1148 B, out of line) */
    /* implicit dtor (no tagRubric::~tagRubric in the vendor; inlined
     * into ~VLInstructor) */
    QString       str1; /* @0  — the root <... ver> attribute (@0x4dd074) */
    QString       str2; /* @4  — the <row_id> text  (@0x4dd1c8) */
    QString       str3; /* @8  — the <dms_id> text  (@0x4dd370) */
    QString       str4; /* @12 — the <title> text   (@0x4dd3f8) */
    QString       str5; /* @16 — the <kp> text        (@0x4dd65c) */
    QList<tagDetail> items; /* @20 — the lab item list: tagDetail* per
                          * registry-matched element (round 8ai) */
};

int parseRubric(QString& xmlPath, tagRubric& rubric);
    /* vendor @0x4dcd18 (3644 B) — FULLY DECODED round 8ai
     * (CALL-FLOW-LEVEL; the vendor tail 0x4dd710+ = exception
     * cleanup pads). Reads the lab XML at `xmlPath` (GBK-encoded
     * PATH, UTF-8 CONTENT — the vendor asymmetry, literal), returns
     * 1 on success / 0 on fopen-setContent-bad-root-tag; C1 branches
     * on the return (nonzero = keep, zero = reset the rubric).
     * Implementation in vldeps.cpp. */


QString converRichText(QString& rich);
    /* vendor @0x4e0ee8 (4420 B) — FULLY DECODED round 8ag
     * (CALL-FLOW-LEVEL; the vendor tail 0x4e1a00-0x4e202c = exception
     * landing pads). Converts every <sub>x</sub> / <sup>y</sup> pair in
     * a copy of `rich` into an <img> tag via string2img(x, dir, 0/1).
     * Implementation in vldeps.cpp. */

QString string2img(QString s, QString dir, int flag);
    /* vendor @0x4df210 (7384 B) — FULLY DECODED round 8ah
     * (CALL-FLOW-LEVEL): strips <br/>/&nbsp/; → QString(),
     * renders the text (point size 12, the active_window colorGroup
     * background fill + foreground pen, sub = AlignBottom|AlignHCenter
     * / sup = AlignTop|AlignHCenter over an fm.height()+4 pixmap) into
     * dir + "<datetime>-<rand>.png" (collision-retried), returns
     * <img src = "path" />. Called ONLY from converRichText
     * (0x4e1054 sub / 0x4e1598 sup). Implementation in vldeps.cpp. */

/* ---- PKGIconViewItem @0x4d01a4 (1148 B) — the package icon-view
 * item (VLPkgBrowser's QIconView entries). : QIconViewItem — the
 * vendor vtable (_ZTV15PKGIconViewItem @0x63c9f0, 148 B) = the
 * standard QIconView table with D1 @0x4d0044 (208)/D0 @0x4cff60
 * (228) swapped in — NO virtual overrides. C1(VLPackage*, QIconView*)
 * INSTRUCTION-LEVEL (round 8d):
 *   base QIconViewItem(view); [this+112] = pkg; vptr store
 *   setText(pkg->m_tag.name)          (@0x4d0200 — [0x647260] probe =
 *                                      libqte QIconViewItem::setText;
 *                                      the arg = pkg+8 = tagPackag.name)
 *   pm = QPixmap(pkg->m_strMountDir + "/" + PACK_ICON_NAME, 0, Auto)
 *                                      (@0x4d02c8 — PACK_ICON_NAME =
 *                                      "icon.png" @0x647e24, probed)
 *   if (pm null) pm = vleLoadPixmap("folder")   (@0x4d0324)
 *   if (pm valid) setPixmap(pm)       (@0x4d0478)
 *   m_pkg->umountISO(); losetuploop(); (@0x4d03d4/@0x4d03ec — on EVERY
 *                                      path; corrected 2026-12-18, the
 *                                      old reading had it only on the
 *                                      no-icon path)
 * The validity check = the [pm+12]/[data+4] isNull pair. */
class PKGIconViewItem : public QIconViewItem
{
public:
    PKGIconViewItem(VLPackage* pkg, QIconView* view);
    ~PKGIconViewItem();   /* vendor D1 @0x4d0044 (208)/D0 @0x4cff60
                             (228) — [skeletons] */
    VLPackage* pkg() const { return m_pkg; }   /* vendor +112 */
private:
    VLPackage* m_pkg;
};

/* ---- NK2Config, vendor TU 0x446140..0x44db10 (nk2config.cpp) — the
 * VLE config-file class (VLPkgBrowser's +244 member and
 * loadPkgFromConfig's tool). Exported vendor map: C1 @0x4463e4 (284 B),
 * D1 @0x4469f8 (148 B), removeGroup @0x446140 (112 B), createDir
 * @0x446500 (712 B), write @0x4467c8 (560 B), initGroup @0x446b20
 * (1716 B), load @0x4471d4 (1556 B), groupIsEmpty @0x4499cc (2800 B);
 * the unexported members are listed below. Not a QObject (no
 * staticMetaObject export). */
class NK2Config : public Config
{
public:
    NK2Config();
        /* vendor @0x4463e4 (284 B): Config(this, QString(""),
         * Domain(0) = File) via the [0x644B68] stub → Config::Config
         * (verified) + further init PENDING. NK2Config : Config —
         * NON-polymorphic (no _ZTV9NK2Config in the vendor's symtab;
         * Config has no virtuals); addOnePackage calls the inherited
         * Config::writeEntry on the +244 member. */
    ~NK2Config();
    void load(const QString& path);   /* void: tails initGroup */
        /* @0x4471d4 (1556 B) — CALL-FLOW-LEVEL (8w): groups.clear()
         * + filename = path (the PROTECTED Config member) +
         * Config::read() (libqpe — the missing-file path returns
         * silently). The cpp documents the inlined QMap cluster. */
    void write(const QString& name);
        /* @0x4467c8 (560 B) — INSTRUCTION-LEVEL (round 8g):
         *   if (name.len() != 0)  filename = name;
         *                          (@0x4467f0-0x446800 the len check
         *                           — [arg] = d, [d+12] = len;
         *                           @0x446958-0x44696c operator= on
         *                           this+8 = Config::filename)
         *   i = filename.findRev(QString::fromLatin1("/", -1), -1, TRUE)
         *                          (@0x446820 fromLatin1 — "/"
         *                           @0x5d23b4; @0x44683c findRev
         *                           (str, from = -1, before = 1))
         *   if (i > 0) createDir(filename.left(i));
         *                          (@0x4468a0 left(uint); @0x4468b8
         *                           createDir — [0x645DC8] = 0x446500)
         *   Config::write(filename); (@0x446914 — the [0x6457B8] stub
         *                           → libqpe Config::write(QString
         *                           const& = fn) — QUALIFIED: NK2Config
         *                           ::write shadows the non-virtual
         *                           Config::write)
         *   system("sync");         (@0x446930 — "sync" @0x5ccd90 —
         *                           flush the FS on the device) */
    void removeGroup(const QString& name);
        /* @0x446140 (112 B) — INSTRUCTION-LEVEL (8z): the empty-name
         * tail → Config::removeGroup(); else the 1-arg + changed =
         * TRUE (the PROTECTED Config member). */
    void initGroup();
        /* @0x446b20 (1716 B) — FULLY DECODED (8bd): the load's
         * post-read group-cursor setup — groups.isEmpty() →
         * setGroup("DefaultGroup"); else setGroup(groups.begin().
         * key()) (the count≥2 cluster = the inlined QMap::detach —
         * the cpp documents the full decode). */
    int createDir(const QString& path);
        /* @0x446500 (712 B) — INSTRUCTION-LEVEL (8x): the recursive
         * mkdir -p (exists → 1; recurse on the parent; mkdir(path,
         * TRUE)). The write() call site ignores the return. */
    bool groupIsEmpty(const QString& group);

    /* The members below have no dynamic symbols in VLE; their names
     * come from libdms.so, libcas.so and VLC, which export the same
     * class (VLC's copy has the same function sizes as VLE's). Nothing
     * in VLE calls them, but their three groups.clear() calls are why
     * the vendor emits QMap<QString,ConfigGroup>::clear() out of line. */
    NK2Config(const QString& file);
        /* C1/C2 @0x4477e8/0x447878 (144 B each): Config(file, File)
         * + initGroup(). */
    void removeDefaultGroup();
        /* @0x4462cc (280 B): removeGroup("DefaultGroup"). */
    void reload();
        /* @0x447908 (1496 B): load() without the write-back or the
         * file name: clear, reset git, read, initGroup. */
    QStringList readGroupKeys(const QString& group);
        /* @0x447ee0 (6892 B): the keys of a group (the current one for
         * an empty name), or an empty list. */
    void setGroup(const QString& gname);
        /* @0x44a4bc (648 B): drops an empty "DefaultGroup" when
         * switching to another group, then Config::setGroup. It hides
         * Config::setGroup, so initGroup calls Config::setGroup
         * explicitly (the vendor's initGroup calls Config::setGroup). */
    void removeAllGroup();
        /* @0x44a744 (1388 B): clear, reset git, mark changed. */
        /* @0x4499cc (2800 B) — CALL-FLOW-LEVEL (8eW/§38eg): the group-
         * emptiness query — the empty-name path returns TRUE (the
         * len@+12 check @0x449a10 → 0x449e10 `li v0,1`); the main body
         * = the groups-map lookup + the ConfigGroup (QMap<QString,
         * QString>) emptiness check — the 2800 B = the inlined
         * QString/QMap COW-detach machinery (deleteSelf ×9,
         * makeSharedNull ×6, operator< ×2 — the find ordering). */
};

/* ---- NK2MessageBox — moved to nk2messagebox.h (round 5a): the full
 * Q_OBJECT class (188-B dialog, static family message/query/
 * information/warning + the common impl @0x440DF4, C1/init/
 * setButtonText/indexOf/buttonClicked decoded; init/standardIcon/
 * adjustSize/events/C2/D0 pending). Also decoded this round: the
 * vendor PLT/resolver scheme ([0x6451bc] = &QString(),
 * [0x6467d4] = &QString::shared_null, [0x645710] = &qApp,
 * [0x645f60] = &QApplication::main_widget, [0x644d30] =
 * &Qt::arrowCursor, [0x64509c] = QWidget::setCaption, [0x646844] =
 * QWidget::setIcon — all verified via a qemu sdbbp+gdbstub probe at
 * main) and the toolchain's +16 stack-argument shift convention
 * (reconstruction toolchain uses the same one — verified with
 * .frame args=24 for a 2-stack-arg function). */
#include "nk2messagebox.h"

/* ---- NK2SkinLabel — the three-state pixmap label/button (initUI's
 * toolbar): the QWidget-base stub here is REPLACED by the full class in
 * nk2skinlabel.h (round 8eP/§38dz — NK2SkinLabel : QLabel : QFrame; the
 * ctor's QFrame setters are inherited methods — QLabel IS QFrame-based in
 * this tree (qlabel.h:50); the six §9c "zero-slot" ctor calls RESOLVED
 * via the GOT→dynsym mapping (sym = got_idx − 88) — see nk2skinlabel.cpp
 * for the full §9c-resolution story). vlmainwnd.h includes it. */

/* ---- VLRecentListItem — QListViewItem-family recent-file view item
 * holding THREE QStrings (the recent list stores 3 QString nodes per
 * item; recent.cfg = 3 lines/item). Ctor
 * (QString&, QString&, QString&, QListView*) @0x4cac54 (2764 B),
 * D1 @0x4cb720, D0 @0x4caa20, _ZTV 104 B, 48-byte object. The vendor's
 * three QString members sit at +36/+40/+44 (+36 = the path —
 * procRecentClicked reads it; loadRecent passes the path first).
 * Round 4: ctor INSTRUCTION-LEVEL — display name = m_str3 or derived
 * from the path (findRev('/')+right, findRev('.')+left), elided to
 * 101 px with "...", setText(1, name) + setPixmap(0,
 * vleLoadPixmap("labsmall")) — notes §16. */
class QListView;
class QListViewItem;
#include <qlistview.h>
#include <qiconview.h>
#include <qglist.h>       /* QGList — tagRubric's item list (8k) */
#include <qpe/config.h>   /* Config — libqpe's config class (NK2Config's base) */
class VLRecentListItem : public QListViewItem
{
public:
    VLRecentListItem(QString& s1, QString& s2, QString& s3, QListView* view);
    ~VLRecentListItem();
    QString m_str1;   /* +36: 试验文件 lab-file path (list field [i*3+2]
                         — loadRecent's QFile filter target; the ctor
                         derives the display name from it when m_str3
                         is empty) */
    QString m_str2;   /* +40: 数据包 package path (list field [i*3+1] —
                         procRecentClicked's VLPackage source) */
    QString m_str3;   /* +44: caption (list field [i*3]); when non-empty
                         it IS the display name (setText column 1) */
};

/* ---- VLEMainWindow: the full class is in vlemainwindow.h, included
 * only by the TUs that use it (a Q_OBJECT class here perturbs the
 * codegen of every TU that includes vldeps.h, notes 16 §78). */
class VLEMainWindow;

/* g_pMainWindow and createDefautDir are in main.cpp; m_pSaveFileDlg
 * (below) is in vlemainwindow.cpp. */
extern VLEMainWindow* g_pMainWindow;   /* 0x647f00 */
void createDefautDir();                /* @0x55c550 */

/* ---- NMSaveFileDialog (libnmui, not reconstructed): only the members
 * VLE calls. 268 B; its base is NMQDialog (libnmui's ctor calls
 * NMQDialog(QWidget*, const char*, bool, WFlags, bool)). */
#include <nmqdialog.h>
class NMSaveFileDialog : public NMQDialog
{
public:
    NMSaveFileDialog(QWidget* parent = 0, const char* name = 0,
                     bool modal = FALSE, WFlags f = 0);
    QString cd();
    void    setDir(const QString&);
    void    setNameFilter(const QString&);
    void    changeCaption(const QString&);
    QString GetSaveFileName();

private:
    int m_pad212[14];   /* +212..+267, libnmui's own members */
};
extern NMSaveFileDialog* m_pSaveFileDlg;   /* 0x647f10, shared save dialog */

/* ---- VL free functions (round-2 inventory; full rounds pending) ---- */
QPixmap vleLoadPixmap(const QString&);
    /* @0x522240 (1216 B) — INSTRUCTION-LEVEL (8r): direct attempt +
     * PICS_PATH+name+".png" fallback (the cpp documents). */
void    showMainWindow(const char*);     /* @0x55c3d0 — IMPLEMENTED (vlfree.cpp) */
void    execNEPlayer(const char*);       /* @0x4c388c (vlfile.cpp) — the
                                            flash player launcher */
int     isExistsSDCard();                /* @0x4643c8 — IMPLEMENTED (vlstorage.cpp) */
void    addRecentItemToList(QString, QString, QString); /* @0x4c4258
                                            (vlfile.cpp) */

#endif /* VLDEPS_H */