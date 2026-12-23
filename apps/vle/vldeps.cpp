/* vldeps.cpp — DOCUMENTED STUB BODIES for the partial dependency
 * declarations (vldeps.h). All dead behind the integrity gate. Each
 * class/function gets its real reconstruction round later; the stubs
 * exist so vlmainwnd.cpp can build and link. Behaviour note: any path
 * reaching a stub would differ from the vendor — none can (gate). */

#include "vldeps.h"
#include <qtextcodec.h>
#include <qarray.h>     /* Qt 2.3: QByteArray lives in qarray.h */
#include <qfileinfo.h>  /* QFileInfo */
#include <qdatetime.h>  /* QDateTime — lastModified().time() etc. */
#include <qdom.h>       /* QDomDocument/QDomElement/QDomNode — parseInfo */
#include <qregexp.h>    /* QRegExp — converRichText/string2img (round 8ag) */
#include <qapplication.h> /* QApplication::fontMetrics/active_window — string2img */
#include <qwidget.h>    /* QWidget::colorGroup */
#include <qpainter.h>   /* QPainter::drawText/setFont/setPen */
#include <qpixmap.h>    /* QPixmap fill/save/width/height */
#include <qfontmetrics.h> /* QFontMetrics */
#include <qcolor.h>     /* QColor::setRgb */
#include <qfile.h>      /* QFile::exists — string2img collision loop */
#include <stdlib.h>     /* system() */
#include <stdio.h>      /* fopen/fseek/ftell/fread/fclose — parseRubric */
#include <string.h>     /* memset */

/* VLPKG_ERROR_MSG — the vendor's exported table (0x6444a0 .data, size
 * 20): {正常, 数据包文件不存在, 数据包格式错误, 未知错误} (GBK).
 * Non-const array → .data like the vendor's. */
const char *VLPKG_ERROR_MSG[] = {
    "\xd5\xfd\xb3\xa3",                                            /* 正常 */
    "\xca\xfd\xbe\xdd\xb0\xfc\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda", /* 数据包文件不存在 */
    "\xca\xfd\xbe\xdd\xb0\xfc\xb8\xf1\xca\xbd\xb4\xed\xce\xf3",    /* 数据包格式错误 */
    "\xce\xb4\xd6\xaa\xb4\xed\xce\xf3",                            /* 未知错误 */
    0
};

/* ------------------------------------------------------------------ */
/* VLPackage — round 4: the core lifecycle INSTRUCTION-LEVEL, the five
 * content methods documented stubs (their rounds pending).
 *
 * Ctor @0x4d77c8 (728 B): m_strPath = path (operator=); the tagPackag
 * member default-inits (vendor: 12× null + 12× operator=("") → the
 * same shared-null state); m_strMountDir = null; +56/+60/+64/+68/+72
 * zeroed; readPackageInfo() (@0x4d7884); if (isValidPkg() == 0)
 * (@0x4d789c) → m_file = fopen(gbk->fromUnicode(m_strPath).data(),
 * "rb") (@0x4d78dc-0x4d7930, codecForName("GBK") lowercase... the
 * string is "GBK" @0x5ccdf0); the QByteArray temporary destroyed
 * after. Invalid → m_file stays NULL. The tail (0x4d7994+) is the
 * exception-cleanup landing pad (tagPackag + path dtors, _Unwind).
 *
 * isValidPkg @0x4d0620 (136 B): the cache pattern with the delay-slot
 * trick — `li v0,2` sits in the bnez delay slot (executes on both
 * paths, overwriting operator!='s 1 before the store), i.e.:
 *   if (m_errCache) return m_errCache;
 *   if (m_tag.module != gs_PackageFlag) m_errCache = 2;
 *   return m_errCache;
 * gs_PackageFlag = "dx" (电学 — vlfile.cpp static init; the module
 * code must match or the package is 数据包格式错误). The +36 QString
 * is NOT destroyed by the dtor (vendor leak quirk — module data stays
 * shared with the parse result; documented).
 *
 * umountISO @0x4d06a8 (196 B): gbk->fromUnicode(m_strMountDir) →
 * sprintf(buf, "umount %s ", ba.data()) (@0x5cf9f0 — the trailing
 * space is the vendor's) → system(buf).
 *
 * D1 @0x4d076c (696 B): g_nodeTagList.clear() (the GOT slot 0x644d9c is
 * 0 in the file and bound to QGList::clear by ld.so — the "quirk #2 /
 * unresolved import" reading was wrong; corrected 2026-12-18); then delete m_pContentDoc/m_pInfoDoc/
 * m_pTagDoc (the vendor's `lw v0,0(p); lw t9,4(v0); jalr` = vtable[1]
 * = QDomDocument's DELETING dtor D0Ev — verified against the vendor
 * libqte _ZTV12QDomDocument relocations — i.e. plain `delete`, each
 * pointer nulled after); fclose(m_file) + null; umountISO()
 * UNCONDITIONALLY (@0x4d0858); member destruction order (compiler):
 * m_strMountDir → tagPackag → m_strPath ✓ (matches the vendor's
 * explicit sequence @0x4d0868/0x4d08b4/0x4d08c4).
 * ------------------------------------------------------------------ */

extern QString gs_PackageFlag;   /* vlfile.cpp — "dx" */

VLPackage::VLPackage(const QString& path)
{
    /* body assignments in the vendor's store order (2026-12-18) */
    m_errCache = 0;
    m_pContentDoc = 0;
    m_pInfoDoc = 0;
    m_pTagDoc = 0;
    m_strPath = path;
    m_file = 0;
    readPackageInfo();
    if (isValidPkg() == 0)
        m_file = fopen(QTextCodec::codecForName("GBK", 0)
                       ->fromUnicode(m_strPath).data(), "rb");
}

int VLPackage::isValidPkg()
{
    if (m_errCache != 0)
        return m_errCache;
    if (m_tag.module != gs_PackageFlag) {
        m_errCache = 2;              /* VLPKG_ERROR_MSG[2] = 数据包格式错误 */
        return m_errCache;           /* separate return: the vendor's block
                                        order (2026-12-18) */
    }
    return m_errCache;
}

void VLPackage::umountISO()
{
    /* the encoded name is a temporary, freed before system(); a 500-B
     * buffer (the vendor frame) (2026-12-18) */
    char buf[500];
    sprintf(buf, "umount %s ",                /* @0x5cf9f0 — vendor literal */
            QTextCodec::codecForName("GBK", 0)->fromUnicode(m_strMountDir).data());
    system(buf);
}

VLPackage::~VLPackage()
{
    /* vendor @0x4d0790: g_nodeTagList.clear() — the GOT slot 0x644d9c
     * is 0 in the file and bound to QGList::clear by ld.so (corrected
     * 2026-12-18; it was called an unresolved import). */
    g_nodeTagList.clear();
    if (m_pContentDoc) { delete m_pContentDoc; m_pContentDoc = 0; }
    if (m_pInfoDoc)    { delete m_pInfoDoc;    m_pInfoDoc = 0; }
    if (m_pTagDoc)     { delete m_pTagDoc;     m_pTagDoc = 0; }
    if (m_file) {
        fclose(m_file);
        m_file = 0;
    }
    umountISO();                   /* unconditional @0x4d0858 */
}

/* ------------------------------------------------------------------ */
/* mountISO @0x4d2bb8 (1324 B) — INSTRUCTION-LEVEL (round 4b).
 *
 *   infoPath = m_strMountDir + QString::fromLatin1("/") +
 *              PACK_CONFIG_INFO_NAME ("info.xml");
 *   if (QFileInfo(infoPath).exists())  return;   [already mounted]
 *   pkg = codecForName("GBK")->fromUnicode(m_strPath);   (this = &first
 *   member — the vendor passes `this` as the QString&)
 *   dir = codecForName("GBK")->fromUnicode(m_strMountDir);  (the vendor
 *   calls codecForName a SECOND time — reproduced literally)
 *   sprintf(buf, "mount -t iso9660 \"%s\" %s -o loop ", pkg.data(),
 *           dir.data());                              [@0x5cfa24]
 *   printf("[%s:%d]%s\n", "../vlpublic/pkgbrowser/vlpackage.cpp", 609,
 *          buf);                              [LINE 609 recovered]
 *   if (system(buf) == -1) {                 [QUIRK: only -1 (spawn
 *       puts("mount error");                 [failure) triggers the
 *       dir2 = codecForName("GBK")->fromUnicode(m_strMountDir);
 *       sprintf(buf, "umount %s ", dir2.data());   [@0x5cf9f0]
 *       system(buf);                         [rollback]
 *   }
 * The rollback re-converts (third codecForName) rather than reusing
 * dir. The conversions are temporaries inside the sprintf calls, and
 * the path is one expression (2026-12-19: identical). buf is 500 B. */
/* ------------------------------------------------------------------ */

extern QString gs_isonode;            /* vlfile.cpp — "/mnt/vleiso/" */
extern QString PACK_CONFIG_INFO_NAME; /* vlfile.cpp — "info.xml" */
extern QString PACK_CONFIG_TAG_NAME;  /* vlfile.cpp — "config.xml" */
extern QString gs_ModuleFlag;         /* vlfile.cpp — "wl" */
extern QString PACK_CONTENT_NAME;     /* vlfile.cpp — "content.xml" */

void VLPackage::mountISO()
{
    QString infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;
    QFileInfo fi(infoPath);
    if (!fi.exists()) {
        char buf[500];
        sprintf(buf, "mount -t iso9660 \"%s\" %s -o loop ",
                QTextCodec::codecForName("GBK", 0)->fromUnicode(m_strPath).data(),
                QTextCodec::codecForName("GBK", 0)->fromUnicode(m_strMountDir).data());
        printf("[%s:%d]%s\n", "../vlpublic/pkgbrowser/vlpackage.cpp", 609, buf);
        if (system(buf) == -1) {
            puts("mount error");
            sprintf(buf, "umount %s ",
                    QTextCodec::codecForName("GBK", 0)->fromUnicode(m_strMountDir).data());
            system(buf);
        }
    }
}

/* ------------------------------------------------------------------ */
/* readPackageInfo @0x4d70f4 (1748 B) — INSTRUCTION-LEVEL (round 4b).
 *
 *  - errCache short-circuit at the head (@0x4d7128 — same cache shape
 *    as isValidPkg).
 *  - !isExistsSDCard() && m_strPath.contains("/mnt/mmc", true) →
 *    errCache = 1 (数据包文件不存在 — SD package, no card) + return.
 *  - !QFileInfo(m_strPath).exists() → errCache = 1 + return.
 *  - timestamp cache key: char tsbuf[256] zeroed (the vendor splits it
 *    as leading rodata-zero byte + memset(255));
 *    sprintf(tsbuf, "%d_%02d%02d%02d%03d" @0x5cfb80, fi.size(),
 *    lastModified().hour(), .minute(), .second(), .msec() — the vendor
 *    calls lastModified() FOUR times, one temporary per field).
 *  - m_strMountDir = gs_isonode ("/mnt/vleiso/") + operator+=
 *    (QString(tsbuf)) → "/mnt/vleiso/<size>_<hh><mm><ss><mmm>".
 *  - sprintf(buf, "mkdir -p %s", m_strMountDir.toLatin1().constData()) + system(buf)
 *    (@0x4d73e8-0x4d7408 — the same latin1()-into-%s shape as
 *    losetuploop's umount/rm/mkdir lines).
 *  - mountISO() (@0x4d7428).
 *  - infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;
 *    QFileInfo(infoPath).exists() — **the result is DISCARDED** (both
 *    paths merge at parseInfo; the `li v0,2` sits in the beqz delay
 *    slot — vendor quirk, reproduced as the dead check).
 *  - parseInfo(); parseTagConfig();  (@0x4d7580/0x4d7598)
 *  - the success return value is UNSPECIFIED in the vendor (v0 is
 *    clobbered by the QFileInfo dtor chain); no caller checks it (the
 *    ctor validates via isValidPkg). We return 0. */
/* ------------------------------------------------------------------ */

int VLPackage::readPackageInfo()
{
    if (m_errCache != 0)
        return m_errCache;
    if (!isExistsSDCard() && m_strPath.contains("/mnt/mmc", true) > 0) {   /* blez @0x4d7198 */
        m_errCache = 1;                 /* 数据包文件不存在 */
        return 1;
    }
    QFileInfo fi(m_strPath);            /* vendor: QFileInfo(this) */
    if (!fi.exists()) {
        m_errCache = 1;
        return 1;
    }
    char tsbuf[256] = "";               /* vendor: "" byte copy + memset 255 */
    sprintf(tsbuf, "%d_%02d%02d%02d%03d", (int)fi.size(),
            fi.lastModified().time().hour(),
            fi.lastModified().time().minute(),
            fi.lastModified().time().second(),
            fi.lastModified().time().msec());
    m_strMountDir = gs_isonode;         /* "/mnt/vleiso/" */
    m_strMountDir += QString(tsbuf);
    {
        char buf[512];
        sprintf(buf, "mkdir -p %s", m_strMountDir.toLatin1().constData());
        system(buf);
    }
    mountISO();
    QString infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;
    QFileInfo fi2(infoPath);
    /* vendor quirk: the exists() result is discarded — both paths
     * merge at parseInfo (the `li v0,2` delay slot is dead) */
    (void)fi2.exists();
    parseInfo();
    parseTagConfig();
    return 0;   /* vendor: unspecified (v0 clobbered); no caller checks */
}

/* ------------------------------------------------------------------ */
/* parseInfo @0x4d5940 (6068 B) — INSTRUCTION-LEVEL (round 4c).
 *
 * Execution order (the linear address layout is scrambled by gcc —
 * the document-creation block @0x4d6068 jumps BACK to the fopen
 * region @0x4d5a98):
 *  1. m_pInfoDoc = new QDomDocument("info") (+60) — the 8-byte
 *     polymorphic wrapper; the vendor's `addiu a0,s1,1` delay-slot
 *     trick below shows how carefully gcc scheduled this function.
 *  2. infoPath = m_strMountDir + fromLatin1("/") +
 *     PACK_CONFIG_INFO_NAME ("info.xml").
 *  3. FILE* f = fopen(gbk->fromUnicode(infoPath).data(), "rb");
 *     null → cleanup+return (@0x4d5d08).
 *  4. Whole-file read: fseek(0, SEEK_END) → ftell → fseek(0,
 *     SEEK_SET) → buf = new char[size + 1] → fread(buf, 1, size, f)
 *     → **buf[size] = 0** (NUL-termination @0x4d5b9c) → fclose.
 *  5. xml = QString::fromUtf8(buf, size); m_pInfoDoc->setContent(xml)
 *     (the content is UTF-8 — the GBK codec is only for PATHS);
 *     delete[] buf.
 *  6. root = documentElement(); if (root.tagName() == "root"):
 *       ver = root.attribute("ver")                       → tagPackag+0
 *       child loop (firstChild/isNull/toElement/nextSibling):
 *         "name"       → text()            → tagPackag+4
 *         "stage"      → text()            → tagPackag+8
 *         "subject"    → text()            → tagPackag+12
 *         "data_size"  → text().toInt(0,10)→ tagPackag+16 (int)
 *         "index_size" → text().toInt(0,10)→ tagPackag+20 (int)
 *         "publisher"  → attribute("code") → tagPackag+24
 *                      + attribute("name") → tagPackag+28
 *         "module"     → attribute("code") → tagPackag+32  (the "dx"
 *                       check field) + attribute("name") → +36
 *         "tags_type"  → attribute("code") → tagPackag+40
 *                      + attribute("name") → tagPackag+44
 *     (toInt args verified: a1 = 0 null bool*, a2 = 10.)
 *  7. Cleanup: ~QDomNode/~QDomElement + temporaries (0x4d6890-
 *     0x4d6a34 + _Unwind pads). The 'grade' string @0x5cfb18 appears
 *     at 0x4d689c in the cleanup region with no member destination —
 *     dispatch tail detail pending. */
/* ------------------------------------------------------------------ */

void VLPackage::parseInfo()
{
    QString infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;   /* Qt 2 inline operator+ */

    /* 0x4d5a88 / 0x4d6068: created only when missing (corrected
     * 2026-12-18; ours created a new document on every call) */
    if (!m_pInfoDoc)
        m_pInfoDoc = new QDomDocument("info");

    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    FILE *f = fopen(gbk->fromUnicode(infoPath).data(), "rb");
    if (!f)
        return;
    fseek(f, 0, SEEK_END);
    int size = (int)ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = new char[size + 1];
    fread(buf, 1, size, f);
    buf[size] = 0;
    fclose(f);
    /* 0x4d5bc0-0x4d5c58: a failed parse returns (after freeing the
     * buffer); both paths test buf before delete[] (corrected
     * 2026-12-18). */
    if (!m_pInfoDoc->setContent(QString::fromUtf8(buf, size))) {
        if (buf)
            delete[] buf;
        return;
    }
    if (buf)
        delete[] buf;

    QDomElement root = m_pInfoDoc->documentElement();
    if (root.tagName() == "root") {
        m_tag.ver = root.attribute("ver");
        QDomNode child = root.firstChild();
        while (!child.isNull()) {
            QDomElement el = child.toElement();
            QString tag = el.tagName();     /* read once (0x4d5f08) */
            if (tag == "name")
                m_tag.name = el.text();
            else if (tag == "stage")
                m_tag.stage = el.text();
            else if (tag == "subject")
                m_tag.subject = el.text();
            else if (tag == "data_size")
                m_tag.data_size = el.text().toInt(0, 10);
            else if (tag == "index_size")
                m_tag.index_size = el.text().toInt(0, 10);
            else if (tag == "publisher") {
                m_tag.publisher_code = el.attribute("code");
                m_tag.publisher_name = el.attribute("name");
            } else if (tag == "module") {
                m_tag.module = el.attribute("code");
                m_tag.module_name = el.attribute("name");
            } else if (tag == "tags_type") {
                m_tag.tags_type_code = el.attribute("code");
                m_tag.tags_type_name = el.attribute("name");
            } else if (tag == "grade") {
                /* compared but nothing stored (0x4d6890 → the
                 * nextSibling tail) */
            }
            child = child.nextSibling();
        }
    }
    /* 0x4d5cc4-0x4d5cf0, reached from the non-root branch and from the
     * loop exit (0x4d68d4): the document is deleted and the pointer
     * cleared once the fields are copied (added 2026-12-18) */
    delete m_pInfoDoc;
    m_pInfoDoc = 0;
}

/* the remaining content methods — documented stubs (skeletons in
 * vldeps.h; full decodes pending their rounds): */
/* parseTagConfig @0x4d30e4 (7284 B) — decoded 2026-12-18 (was an empty
 * stub, so g_nodeTagList only ever held what loadDefaultTag supplied).
 * Reads <mountDir>/config.xml:
 *   <root ver=".."><taglist><tags type="<module>">
 *     <tag code=".." name=".." index=".." detail="true"/>...
 * The first <taglist> is used; inside it the first <tags> whose type
 * equals gs_ModuleFlag; every <tag> with detail="true" becomes a
 * nodeTag {code, name, index, detail}. One `tag` string is shared by
 * the three loops (operator= at 0x4d3a3c/0x4d3c8c); finishing a matched
 * level leaves all the loops. The document is deleted afterwards, and an
 * empty list falls back to loadDefaultTag(). */
void VLPackage::parseTagConfig()
{
    if (m_errCache)                         /* +68: an invalid package */
        return;
    g_nodeTagList.setAutoDelete(TRUE);
    g_nodeTagList.clear();

    QString cfgPath = m_strMountDir + "/" + PACK_CONFIG_TAG_NAME;
    if (!m_pTagDoc)
        m_pTagDoc = new QDomDocument("taginfo");

    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    FILE *f = fopen(gbk->fromUnicode(cfgPath).data(), "rb");
    if (!f) {
        puts("Error: open config.xml failed");
        loadDefaultTag();
        return;
    }
    fseek(f, 0, SEEK_END);
    int size = (int)ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = new char[size + 1];
    fread(buf, 1, size, f);
    buf[size] = 0;
    fclose(f);
    if (!m_pTagDoc->setContent(QString::fromUtf8(buf, size))) {
        if (buf)
            delete[] buf;
        puts("Error: parse config.xml failed");
        loadDefaultTag();
        return;
    }
    if (buf)
        delete[] buf;

    QDomElement root = m_pTagDoc->documentElement();
    if (root.tagName() == "root") {
        QString ver = root.attribute("ver");    /* read, unused */
        QDomNode n = root.firstChild();
        while (!n.isNull()) {
            QDomElement e = n.toElement();
            QString tag = e.tagName();
            if (tag == "taglist") {
                QDomNode n2 = n.firstChild();
                while (!n2.isNull()) {
                    QDomElement e2 = n2.toElement();
                    tag = e2.tagName();
                    /* Nested ifs, not &&: with && GCC keeps a normalised
                     * bool across the attribute() temporary (601 -> 63). */
                    if (tag == "tags") {
                        if (e2.attribute("type") == gs_ModuleFlag) {
                            QDomNode n3 = n2.firstChild();
                            while (!n3.isNull()) {
                                QDomElement e3 = n3.toElement();
                                tag = e3.tagName();
                                if (tag == "tag") {
                                    if (e3.attribute("detail") == "true") {
                                        nodeTag *it = new nodeTag;
                                        it->code = e3.attribute("code");
                                        it->name = e3.attribute("name");
                                        it->f8   = e3.attribute("index");
                                        it->f12  = e3.attribute("detail");
                                        g_nodeTagList.append(it);
                                    }
                                }
                                n3 = n3.nextSibling();
                            }
                            break;
                        }
                    }
                    n2 = n2.nextSibling();
                }
                break;
            }
            n = n.nextSibling();
        }
    }
    delete m_pTagDoc;
    m_pTagDoc = 0;
    if (g_nodeTagList.count() == 0)
        loadDefaultTag();
}
/* getItemListByNode @0x4d4d58 (3048 B) — decoded 2026-12-18 (was an
 * empty stub, so the file browser never listed anything). Returns
 * bool (li v0,1 / move v0,zero; loadItem tests it at 0x4da990).
 * On first use content.xml is loaded into m_pContentDoc and `node` is
 * set to its root element. Failures return FALSE and are literal: an
 * unopenable file or a failed parse leaves the (empty) document
 * allocated, so later calls do not retry; a non-"root" document is
 * deleted. Then the list is cleared (autoDelete) and every child of
 * `node` tagged grade/chapter/section/item is appended as a new
 * VLNodeItem. The node() calls are virtual (vptr+32 = firstChild). */
bool VLPackage::getItemListByNode(VLNodeItem& node, QList<VLNodeItem>& list)
{
    if (!m_pContentDoc) {
        QString path = m_strMountDir + "/" + PACK_CONTENT_NAME;
        m_pContentDoc = new QDomDocument("content");
        QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
        FILE *f = fopen(gbk->fromUnicode(path).data(), "rb");
        if (!f)
            return FALSE;
        fseek(f, 0, SEEK_END);
        int size = (int)ftell(f);
        fseek(f, 0, SEEK_SET);
        char *buf = new char[size + 1];
        fread(buf, 1, size, f);
        buf[size] = 0;
        fclose(f);
        if (!m_pContentDoc->setContent(QString::fromUtf8(buf, size))) {
            if (buf)
                delete[] buf;
            return FALSE;
        }
        if (buf)
            delete[] buf;
        QDomElement root = m_pContentDoc->documentElement();
        if (root.tagName() != "root") {
            delete m_pContentDoc;
            m_pContentDoc = 0;
            return FALSE;
        }
        node.setNode(root);
    }

    list.setAutoDelete(TRUE);
    list.clear();
    if (node.node().isNull()) {
        QDomElement root = m_pContentDoc->documentElement();
        node.setNode(root);
    }
    QDomNode n = node.node().firstChild();
    while (!n.isNull()) {
        QDomElement e = n.toElement();
        QString tag = e.tagName();
        if (tag == "grade" || tag == "chapter" || tag == "section" || tag == "item")
            list.append(new VLNodeItem(e));
        n = n.nextSibling();
    }
    return TRUE;
}

/* ------------------------------------------------------------------ */
/* VLNodeItem — round 4f: ctors/dtor/setNode INSTRUCTION-LEVEL,
 * dirPath documented stub (ancestor-path skeleton in vldeps.h).
 *
 * VLNodeItem() @0x4d0cdc (664 B): QDomNode() constructed IN PLACE at
 * `this` (the vendor calls QDomNode::QDomNode with a0 = this — the
 * +0 member); the three QStrings null-init via the lazy [0x6467d4]
 * global (ref ×3) then operator=(const char*, "") ×3 (@0x5cf380).
 *
 * VLNodeItem(QDomNode&) @0x4d1d9c (604 B): same in-place QDomNode() +
 * QDomNode::operator=(this, param) (@0x4d1e40) + the three members
 * NULL-init — **no "" assignment** (the vendor asymmetry vs the
 * default ctor — reproduced: the members stay QString() here).
 *
 * ~VLNodeItem @0x4d120c (640 B): **qDebug("~VLNodeItem")** (@0x5cf9fc
 * — the vendor traces every node destruction) + the three QString
 * derefs (@+16/@+12/@+8) + QDomNode::~QDomNode tail call (@0x4d1320).
 * The C++ implicit member destruction matches the order.
 *
 * setNode(QDomNode&) @0x4d148c (1680 B): m_node = node; if
 * (m_node.isNull()) → the vendor's NO-OP PAIR: VLNodeItem() construct
 * + ~VLNodeItem destruct of a stack local
 * @sp+60 (@0x4d1798/0x4d17b0 — no observable effect beyond the dtor's
 * qDebug trace; reproduced literally); else: el = m_node.toElement(),
 * m_strTag = el.tagName() (@0x4d1528), m_strName = el.attribute
 * ("name") (@0x4d15c8), then — comparing the STORED tag member
 * (@0x4d1670) — m_strDir = el.attribute("dms_id") when tagName ==
 * "item" (@0x4d17e8) else el.attribute("dir") (@0x4d16d8). */
/* ------------------------------------------------------------------ */

VLNodeItem::VLNodeItem()
{
    m_strTag = "";
    m_strName = "";
    m_strDir = "";
}

VLNodeItem::VLNodeItem(QDomNode& node)
    /* m_node is default-constructed (QDomNode() @0x4d1dcc); setNode
     * below assigns it, as in the vendor */
{
    /* ROUND 8ac CORRECTION (the 4f note incomplete): the vendor ctor
     * @0x4d1dcc-0x4d1e44 = the members ← shared_null (the [0x6467EC]
     * slot; the ref++ dance) THEN **setNode(node)** (@0x4d1e40 — the
     * [0x645BE0] slot = 0x4d148c) — the ctor DERIVES tag/name/dir
     * from the node. The 4f "members stay NULL" = only the missing ""
     * assignment (the C1 default-ctor sets "" — this one doesn't);
     * the setNode call fills them. The loadItem selection-restore
     * (round 8ac) depends on it: curNode(g_vlCurrentNode) carries the
     * tracker's derived properties. */
    setNode(node);
}

VLNodeItem::~VLNodeItem()
{
    qDebug("~VLNodeItem");       /* @0x5cf9fc — vendor trace */
}

void VLNodeItem::setNode(QDomNode& node)
{
    m_node = node;
    if (!m_node.isNull()) {      /* vendor block order */
        QDomElement el = m_node.toElement();
        m_strTag = el.tagName();
        m_strName = el.attribute("name");
        if (m_strTag == "item")
            m_strDir = el.attribute("dms_id");
        else
            m_strDir = el.attribute("dir");
    } else {
        VLNodeItem tmp;          /* vendor no-op pair @0x4d1798 — the
                                  * ctor+dtor of a stack local; only
                                  * observable via the dtor trace */
    }
}

/* VLNodeItem::dirPath @0x4d7d78 (2444 B), identical to the vendor
 * (2026-12-19). The node's directory path, used for item paths
 * (mountDir + "/" + dirPath()):
 *   result = ""; an "item" node contributes its dir, another node
 *   its dir + "/" (if not empty); then walk up the parents until a
 *   null node, the "root" element, or a parent whose "dir" attribute
 *   is empty (the vendor stops there; until 2026-12-19 ours skipped
 *   such a parent and kept walking), prepending dir + "/" each time. */
QString VLNodeItem::dirPath()
{
    QString result("");
    if (m_strTag == "item")
        result = m_strDir;
    else if (m_strDir != "")
        result = m_strDir + "/";
    if (!m_node.isNull()) {
        QDomNode n = m_node.parentNode();
        while (!n.isNull()) {
            QDomElement el = n.toElement();
            if (el.tagName() == "root")
                break;
            QString dir = el.attribute(QString("dir"), QString());
            if (dir == "")
                break;
            result = dir + "/" + result;
            n = n.parentNode();
        }
    }
    return result;
}

/* VLFileBrowser ctor stub REMOVED (round 6a): the class moved to
 * vlfilebrowser.{h,cpp} (ctor instruction-level; bodies pending 6b). */

/* VLPkgBrowser ctor stub REMOVED (round 8a): the class moved to
 * vlpkgbrowser.{h,cpp}. */

/* NK2Config moved to the end of nk2inputdialog.cpp (2026-12-18): it
 * follows NK2InputDialog in the vendor (0x446140-0x44d0c4), and its
 * QMap-heavy members match only when compiled in that unit. */

/* NK2MessageBox::message/warning stubs REMOVED (round 5a): the class
 * now lives in nk2messagebox.{h,cpp} (Q_OBJECT dialog, full static
 * family + common impl at call-flow level). */

/* NK2SkinLabel's stub ctor REMOVED (round 8eP): the class now lives in
 * nk2skinlabel.{h,cpp} (the full reconstruction — QLabel base, the three
 * pixmap members, drawContents, the mouse handlers, clicked, m_iMargin). */

/* ------------------------------------------------------------------ */
/* VLRecentListItem ctor @0x4cac54 (2764 B) — INSTRUCTION-LEVEL (round 4
 * register pass). Decoded body:
 *
 *  - QListViewItem(view) base; the three members default-init to the
 *    shared-null QString (ref ×3 via the lazy [0x6467d4] global), then
 *    m_str1 = s1 / m_str2 = s2 / m_str3 = s3 (QString::operator=).
 *  - display name:  if (m_str3 != "")            (operator!=(QString,
 *    "" @0x5cf380))  name = m_str3;  else derive from the path:
 *      name  = m_str1;                           (dead — overwritten)
 *      name  = m_str1.right(m_str1.length() - m_str1.findRev('/',-1,1) - 1)
 *      name  = name.left(name.findRev('.', -1, 1))
 *    — strips directory + extension (@0x4cb124-0x4cb270; the second
 *    findRev runs on the right()-result).
 *  - elision to 101 px (@0x4cadc0-0x4cafc0): QFontMetrics fm(view's
 *    font — vendor copies the QFont at QListView+104 = QWidget::fnt,
 *    qwidget.h:585); if (fm.width(name,-1) >= 101) { while
 *    width("...") + width(res) < 101 and i < name.length(), res +=
 *    name[i++] (the char that overflows stays in res); then res +=
 *    "..." and name = res; }.
 *  - setText(1, name) @0x4caff0 and setPixmap(0, vleLoadPixmap
 *    ("labsmall")) @0x4cb020/0x4cb03c — the item's column layout:
 *    col 0 = labsmall icon, col 1 = display name.
 *
 * The setText/setPixmap calls go through the global .got entries
 * 0x645274/0x644a24 (QListViewItem::setText/setPixmap, UND imports).
 * They are zero in the file because the loader fills them; this is the
 * standard MIPS scheme, not a quirk (corrected 2026-12-19). FileIconItem's
 * ctor (@0x4dc728) uses the same entries. Our plain calls are exact.
 * ------------------------------------------------------------------ */

VLRecentListItem::VLRecentListItem(QString& s1, QString& s2, QString& s3,
                                   QListView* view)
    : QListViewItem(view)
{
    m_str1 = s1;
    m_str2 = s2;
    m_str3 = s3;

    QString name;
    if (m_str3 != "") {
        name = m_str3;
    } else {
        name = m_str1;                /* vendor dead assignment */
        name = m_str1.right(m_str1.length()
                            - m_str1.findRev('/', -1, 1) - 1);
        name = name.left(name.findRev('.', -1, 1));
    }
    QFontMetrics fm(view->font());       /* vendor: QFont(view+104); lives
                                            to the end, as in the vendor */
    if (fm.width(name, -1) >= 101) {
        int dw = fm.width("...", -1);
        QString res;
        uint i = 0;
        while (dw + fm.width(res, -1) < 101 && i < name.length()) {
            res += ((const QString&)name)[i];
            i++;
        }
        res += "...";
        name = res;
    }
    setText(1, name);
    setPixmap(0, vleLoadPixmap("labsmall"));
}
VLRecentListItem::~VLRecentListItem() { }   /* vendor D1 544 B: ~QListViewItem
                                             + the three QString derefs —
                                             the implicit body is equivalent */

/* vleLoadPixmap @0x522240 (1216 B) — INSTRUCTION-LEVEL (round 8r):
 *   QPixmap pm(name, 0, QPixmap::Auto)   (@0x522294 — the [0x644B5C]
 *                                         ... the -31620 slot = the
 *                                          QPixmap(QString, char const*,
 *                                          ColorMode) ctor; a2 = 0,
 *                                          a3 = 0 = Auto)
 *   if (!pm.isNull()) return pm;         (@0x52229c-0x5222b4 — the
 *                                         [pm+12]/[data+4] isNull
 *                                         pair — the established
 *                                         pattern)
 *   path = PICS_PATH + name + fromLatin1(".png", -1)
 *                                       (@0x5222bc-0x522334 — the
 *                                        [0x645E2C] slot = 0x648498 =
 *                                        &PICS_PATH "/pics/np1000/VLE/"
 *                                        — runtime-probed len 17;
 *                                        ".png" @0x5cf500; the vendor
 *                                        operator=-overwrites the name
 *                                        buffer @0x522384 — quirk,
 *                                        ours uses a local)
 *   pm.load(path, 0, QPixmap::Auto);    (@0x522434 — the -29828 slot
 *                                         = QPixmap::load(QString,
 *                                         char const*, ColorMode))
 *   return pm;
 * NO ".bmp" leg (contrast nk2LoadPixmap's png→bmp chain — 8r note). */
extern QString PICS_PATH;   /* vlfile.cpp @0x648498 = $OPIEDIR "/pics/np1000/VLE/" */

QPixmap vleLoadPixmap(const QString& name)
{
    /* the vendor's shape: one local path, one pixmap returned by NRVO
     * (2026-12-18) */
    QString path(name);
    QPixmap pm(path, 0, QPixmap::Auto);
    if (pm.isNull()) {
        path = PICS_PATH + name + ".png";   /* Qt's inline operator+(QString, const char*) */
        pm.load(path, 0, QPixmap::Auto);
    }
    return pm;
}

/* ROUND 8ai CONSOLIDATION: the round-8k `tabNameList g_tabNames`
 * global is REMOVED — it and the round-4g `QList<nodeTag>
 * g_nodeTagList` (@1116 below) were two rebuild globals for the ONE
 * vendor object @0x647e70 (symtab g_nodeTagList; the [0x6468bc] slot
 * = its address). initTabBar now reads g_nodeTagList too. */

/* ------------------------------------------------------------------ */
/* tagRubric::tagRubric @0x4e4dcc (1148 B; added 2026-12-18): the five
 * strings set to "", autoDelete on, the list cleared. */
tagRubric::tagRubric()
{
    str1 = "";
    str2 = "";
    str3 = "";
    str4 = "";
    str5 = "";
    items.setAutoDelete(TRUE);
    items.clear();
}

/* parseRubric @0x4dcd18 (3644 B) — FULL DECODE round 8ai,
 * CALL-FLOW-LEVEL. Decoded structure (addresses in-line):
 *
 *  1. QDomDocument doc("rubric") (0x4dcd5c/0x4dcd80 — the vendor's
 *     name-ctor extension, qdom.cpp:5089 — the name rides into
 *     QDOM_DocumentPrivate; behaviourless).
 *  2. codec = QTextCodec::codecForName("GBK", FALSE) (0x4dcde0 — the
 *     caseSensitive arg is EXPLICITLY 0 — vendor quirk). The PATH is
 *     GBK-encoded: QByteArray b = codec->fromUnicode(xmlPath)
 *     (0x4dce00 — the sret @80(sp) + the QGArrayD2 after the data
 *     pointer extraction @0x4dce14-0x4dce28: fopen(b.data(), "rb") —
 *     the vendor's Chinese-path support).
 *  3. fopen fail → return 0 (0x4dd6e8 → 0x4dd2e0 with s0 = 0).
 *  4. Whole-file read: fseek END (0x4dce60) / ftell → size (0x4dce78)
 *     / rewind (0x4dce90) / buf = new char[size+1] (0x4dceac — the +1
 *     for the NUL) / fread(buf, 1, size, f) (0x4dcec8) / buf[size] = 0
 *     (0x4dcee4) / fclose (0x4dcee8).
 *  5. xml = QString::fromUtf8(buf, size) (0x4dcefc — **UTF-8 content
 *     despite the GBK path** — the vendor asymmetry, literal);
 *     setContent fail → delete buf + return 0 (0x4dd2c0-0x4dd2e0);
 *     success → delete buf (0x4dcf80 — before documentElement).
 *  6. doc.setContent(xml) (0x4dcf1c); root = doc.documentElement()
 *     (0x4dcfa0 — the QDomElement @96(sp), &elem cached at 120(sp));
 *     root.tagName() != "root" (0x4dcfb8/0x4dcfd4 @0x5cfad0) →
 *     return 0 (0x4dd02c → 0x4dd6a0 with s0 = the eq = 0).
 *  7. rubric.str1 = root.attribute("ver", QString()) (0x4dd034-
 *     0x4dd084 — the vendor passes the null default EXPLICITLY via
 *     the [0x6451bc] slot = QString(); 'ver' @0x5cfad8).
 *  8. The sibling walk: node = root.firstChild() (0x4dd120); while
 *     (!node.isNull()) (0x4dd138): elem = node.toElement() (0x4dd154);
 *     tag = elem.tagName() (0x4dd16c); dispatch —
 *       "row_id" (0x4dd188 @0x5cfdb8) → str2 = elem.text() (0x4dd1c8)
 *       "dms_id" (0x4dd328 @0x5cfa10) → str3 = elem.text() (0x4dd370)
 *       "title"  (0x4dd3b0 @0x5cfdc0) → str4 = elem.text() (0x4dd3f8)
 *       "kp"     (0x4dd428→0x4dd638 @0x5cfdc8) → str5 = elem.text()
 *       else     → the REGISTRY SCAN (below)
 *     then node = node.nextSibling() (0x4dd21c/0x4dd230 — the temp +
 *     operator= + D1 shape; the tagName/elem temps die @0x4dd24c-
 *     0x4dd2b8) and loop.
 *  9. The registry scan (the else branch, 0x4dd444): if
 *     g_nodeTagList.count() == 0 ([list+24] = numNodes, 0x4dd450) →
 *     loadDefaultTag() (0x4dd608 — the direct [0x644dac] call) →
 *     re-check (0x4dd618): still 0 → SKIP this node (0x4dd624 → the
 *     nextSibling chain); else (re)scan from i = 0 (0x4dd460 — a1 = 0
 *     via the 0x4dd468 delay slot). Per i: it = locate(i)->data
 *     (0x4dd480-0x4dd49c — the QLNode.data = the nodeTag*); if
 *     (tag == it->code) (0x4dd4a0 — the operator==(QString,QString)
 *     vs the code field @nodeTag+0) → text = elem.text() (0x4dd4bc);
 *     if (text != "" — the operator!=(QString,char*) @0x645... vs
 *     0x5cf380, 0x4dd4d8) → ri = new rubricItem (0x4dd538 — the
 *     new(8): idx @0 = i (0x4dd578), str @4 = the shared_null init
 *     (0x4dd56c — the [0x6467f4] cell, lazy makeSharedNull @0x4dd6c0)
 *     then the operator= (0x4dd59c)) → rubric.items.append(ri)
 *     (0x4dd5f0 — ownership passes to the list) → the nextSibling
 *     chain (0x4dd600 — ONE append per element: the first non-empty
 *     match wins). text == "" → the scan CONTINUES (0x4dd530 — a
 *     later matching entry may still carry text).
 * 10. Loop end (node.isNull(), 0x4dd14c) → QDomNode D1 + **return 1**
 *     (0x4dd688-0x4dd69c). The 0x4dd710+ region = the exception
 *     cleanup pads (the _Unwind resume @0x4dd7dc) — not reproduced.
 * The vendor's locate walk = the inline QList<nodeTag>::at(). There
 * is no null guard on the entry (locate(i < count) never returns 0),
 * count() is re-read each pass, and the stored text is a second
 * elem.text() call (0x4dd580). Matched 2026-12-18.
 */
int parseRubric(QString& xmlPath, tagRubric& rubric)
{
    QDomDocument doc("rubric");           /* 0x4dcd80 */
    QTextCodec* codec = QTextCodec::codecForName("GBK", FALSE);
                                         /* 0x4dcde0 */
    FILE* f = fopen(codec->fromUnicode(xmlPath).data(), "rb");
                                         /* 0x4dce00/0x4dce20 — the GBK
                                          * path is a temporary, freed
                                          * after fopen (0x4dce44) */
    if (!f)
        return 0;                         /* 0x4dd6e8 */
    fseek(f, 0, SEEK_END);                /* 0x4dce60 */
    long size = ftell(f);                 /* 0x4dce78 */
    fseek(f, 0, SEEK_SET);                /* 0x4dce90 */
    char* buf = new char[size + 1];       /* 0x4dceac */
    fread(buf, 1, size, f);               /* 0x4dcec8 */
    buf[size] = 0;                        /* 0x4dcee4 */
    fclose(f);                            /* 0x4dcee8 */
    /* the UTF-8 content (0x4dcefc) is a temporary: the vendor frees it
     * right after setContent, before delete[] buf (0x4dcf68) */
    if (!doc.setContent(QString::fromUtf8(buf, size))) {   /* 0x4dcf1c */
        delete[] buf;                     /* 0x4dd2c8 */
        return 0;                         /* 0x4dd2dc */
    }
    delete[] buf;                         /* 0x4dcf80 */
    QDomElement root = doc.documentElement();
                                         /* 0x4dcfa0 */
    if (!(root.tagName() == "root"))      /* 0x4dcfb8/0x4dcfd4 (operator==) */
        return 0;                         /* 0x4dd02c */
    rubric.str1 = root.attribute("ver", QString());
                                         /* 0x4dd05c/0x4dd074 */
    QDomNode node = root.firstChild();    /* 0x4dd120 */
    while (!node.isNull()) {              /* 0x4dd138 */
        QDomElement elem = node.toElement();
                                         /* 0x4dd154 */
        QString tag = elem.tagName();     /* 0x4dd16c */
        if (tag == "row_id") {            /* 0x4dd188 */
            rubric.str2 = elem.text();    /* 0x4dd1c8 */
        } else if (tag == "dms_id") {     /* 0x4dd328 */
            rubric.str3 = elem.text();    /* 0x4dd370 */
        } else if (tag == "title") {      /* 0x4dd3b0 */
            rubric.str4 = elem.text();    /* 0x4dd3f8 */
        } else if (tag == "kp") {         /* 0x4dd638 */
            rubric.str5 = elem.text();    /* 0x4dd65c */
        } else {
            if (g_nodeTagList.count() == 0) {
                                         /* 0x4dd450 */
                loadDefaultTag();         /* 0x4dd608 */
                if (g_nodeTagList.count() == 0)
                    goto next;            /* 0x4dd618/0x4dd624 — skip */
            }
            for (uint i = 0; i < g_nodeTagList.count(); i++) {
                                         /* count re-read, 0x4dd46c */
                nodeTag* it = g_nodeTagList.at(i);
                                         /* locate(i)->data, 0x4dd480 */
                if (tag == it->code) {   /* 0x4dd4a0 */
                    if (elem.text() != "") {          /* 0x4dd4bc/0x4dd4d8 */
                        tagDetail* ri = new tagDetail;
                                         /* 0x4dd538 — new(8) */
                        ri->idx = (int)i; /* 0x4dd578 */
                        ri->str = elem.text();        /* 0x4dd580/0x4dd59c */
                        rubric.items.append(ri);
                                         /* 0x4dd5f0 — ownership passes */
                        goto next;        /* 0x4dd600 — one append per
                                           * element */
                    }
                    /* text == "" → the scan continues (0x4dd530) */
                }
            }
        }
    next:
        node = node.nextSibling();        /* 0x4dd21c/0x4dd230 */
    }
    return 1;                             /* 0x4dd69c */
}

extern QString VLE_TEMP_DIR;   /* vlfile.cpp @0x6484a4 = "/tmp/vle/" */

/* The vendor binary reads QApplication's PRIVATE static active_window
 * directly: the slot [0x6475c4] resolves at load to libqte's
 * _ZN12QApplication13active_windowE (0x543f8c — probe + symbol
 * verified), dereferenced at 0x4df670/0x4df710 (the inlined
 * activeWindow() pattern). Reference the same exported symbol by its
 * mangled name — variable symbols are not re-mangled. */
extern QWidget* _ZN12QApplication13active_windowE;

/* ------------------------------------------------------------------ */
/* converRichText @0x4e0ee8 (4420 B) — FULL DECODE round 8ag,
 * CALL-FLOW-LEVEL. Decoded structure (addresses in-line):
 *
 *  - Prologue 0x4e0ee8: gp = 0x64c6e0 (the lui 0x17 / addiu -18440 /
 *    addu t9 idiom — re-verified by raw decode); the RETURN QString is
 *    constructed IN PLACE from `rich` (0x4e0f24 — the o32 hidden
 *    return pointer lands in a0 = s5). The body works on that copy;
 *    `rich` itself is never written.
 *  - String base: s6/s8 = [0x644700] = 0x5d0000 (runtime-probe-
 *    verified); the tags are base-relative: '<sub>' = base-368
 *    (0x5cfe90), '</sub>' = -360, '<sup>' = -352, '</sup>' = -344.
 *  - SUB block: a temporary QRegExp("<sub>", TRUE, FALSE) per find (0x4e0f58 —
 *    the Qt2 ctor is (pattern, caseSensitive=TRUE, wildcard=FALSE);
 *    the vendor passes the defaults explicitly); open = s.find(re,
 *    0) (0x4e0f78). Loop body: close = s.find(fromLatin1("</sub>",
 *    -1), open+1, TRUE) (0x4e12c4/0x4e12ec — the 3-arg find with
 *    cs=TRUE); close == -1 → the SUP block (0x4e1348 → 0x4e1478 —
 *    an unterminated <sub> skips ALL remaining sub work, it is NOT a
 *    per-iteration abort of anything earlier); content = s.mid(open +
 *    len("<sub>"), (close-open) - len("<sub>")) (0x4e13a4 — the
 *    vendor builds QString("<sub>") TWICE, 0x4e1350/0x4e137c —
 *    behaviourless); img = string2img(content, VLE_TEMP_DIR, 0)
 *    (0x4e1054 — s1/s0 = copies of content/dir, a3 = 0); then
 *    s.replace(open, (close-open) + len("</sub>"), img) (0x4e1124 —
 *    the span covers the WHOLE pair: open .. close+6); then
 *    open = s.find(QRegExp(QString("<sub>")), open + img.length())
 *    (0x4e11c0 — a fresh temporary every iteration, 0x4e1190). The re-search
 *    index reads the img length BEFORE the temp cleanup (0x4e11a8).
 *  - SUP block (0x4e1478): the exact mirror — '<sup>'/'</sup>',
 *    string2img(..., 1) (0x4e1598/0x4e15a4), close == -1 → the
 *    epilogue (0x4e188c → 0x4e19bc).
 *  - Epilogue 0x4e19bc: move v0,s5; the standard restores; jr ra.
 *    0x4e1a00-0x4e202c = the exception landing pads (the .gcc_except_
 *    table FDEs — cleanup of the temporaries; not reproduced under
 *    our build, behaviourless outside OOM).
 *  - Every temp dies through the QStringData refcount → deleteSelf →
 *    shared_null ([0x6467f4]) idiom — standard, not noted per-site.
 */
QString converRichText(QString& rich)
{
    QString s = rich;                 /* 0x4e0f24 — the return value (NRVO) */

    int open = s.find(QRegExp(QString("<sub>"), TRUE, FALSE), 0);
    while (open != -1) {
        int close = s.find(QString::fromLatin1("</sub>", -1), open + 1, TRUE);
        if (close == -1)
            break;
        QString content = s.mid(open + QString("<sub>").length(),
                                close - open - QString("<sub>").length());
        QString img = string2img(content, VLE_TEMP_DIR, 0);
        s.replace(open, (close - open) + QString("</sub>").length(), img);
        open = s.find(QRegExp(QString("<sub>"), TRUE, FALSE), open + img.length());
    }

    int open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), 0);
    while (open2 != -1) {
        int close = s.find(QString::fromLatin1("</sup>", -1), open2 + 1, TRUE);
        if (close == -1)
            break;
        QString content = s.mid(open2 + QString("<sup>").length(),
                                close - open2 - QString("<sup>").length());
        QString img = string2img(content, VLE_TEMP_DIR, 1);
        s.replace(open2, (close - open2) + QString("</sup>").length(), img);
        open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), open2 + img.length());
    }

    return s;
}

/* ------------------------------------------------------------------ */
/* string2img @0x4df210 (7384 B) — FULL DECODE round 8ah,
 * CALL-FLOW-LEVEL. The private sub/sup renderer: strips the markup
 * fragments, renders the text into a PNG under `dir` (date-time +
 * random-suffix filename, retried until unused), and returns the
 * <img> tag. Symtab signature: string2img(QString, QString, int) —
 * the o32 hidden return pointer is saved at 712(sp) (0x4df254);
 * s8 = dir, s4 = flag. EXACTLY TWO callers — converRichText's sub
 * (0x4e1054, flag 0) and sup (0x4e1598, flag 1) paths (the -27652(gp)
 * slot 0x645adc scan). Decoded structure (addresses in-line):
 *
 *  1. s = content (0x4df24c — a copy at 152(sp)); then the three
 *     markup strips, each replace(QRegExp(tag, TRUE, FALSE), X) with
 *     X = [0x6451bc] = QString() (libqte 0x5432d4 — the runtime
 *     probe 0x2bcb52d4 matches the low bits; the QStringData there =
 *     {unicode=0, len=0} — the null pattern):
 *       "<br/>" @0x4df274-0x4df2ac, "&nbsp" @0x4df320-0x4df364,
 *       ";" @0x4df3dc-0x4df41c. (The ';' strip removes EVERY
 *       semicolon — vendor quirk, literal.)
 *  2. t = s.trimmed() (0x4df48c); if (t == QString())
 *     (0x4df4b0 — the Qt2 operator== compares length AND isNull AND
 *     memcmp — qstring.cpp:14731) → return QString() (0x4df51c).
 *     The out-of-line continuation (0x4e02ac — the t != null path)
 *     strips s AGAIN (0x4df48c's twin at 0x4e02b0) and compares with
 *     "" via operator==(QString, char const*) @0x644980 vs 0x5cf380
 *     → also returns null; since strip returns either null or
 *     non-empty, the pair of checks together = "empty → null" (the
 *     second is unreachable-false for the first's complement — the
 *     vendor redundancy, behaviourally total, reproduced as the
 *     single check).
 *  3. Metrics (0x4df5ac): the vendor's QApplication::fontMetrics()
 *     returns QFontMetrics BY VALUE (qapplication.h:114 — vendor
 *     Qt): first temp @320 → h = height() + 4 (0x4df5c8, D1
 *     @0x4df5e0); second temp @308 → w = width(s, -1) (0x4df614,
 *     D1 @0x4df62c).
 *  4. QPixmap pm(w, h, -1) (0x4df650 — the ctor is
 *     QPixmap(int,int,int depth=-1,Optimization=DefaultOptim): a3 =
 *     depth = -1, the Optimization arg rides the stack 16(sp) = 0).
 *  5. Fill (0x4df668): s0 = [0x6475c4] = &QApplication::
 *     active_window (libqte 0x543f8c — probe+symbol verified; the
 *     private static read DIRECTLY — the vendor's inlined
 *     activeWindow() pattern; the reconstruction externs the mangled
 *     symbol); P = [s0]. If P: pm.fill(P->colorGroup().background()) — the
 *     [cg+0] = br array, [br+40] = br[Background=10].data, +8 =
 *     QBrushData::color (QShared ref@0, style@4, color@8) — the
 *     inline accessor colorGroup.background() (qpalette.h:87). If
 *     !P: an unconstructed QColor temp @204 + setRgb(240, 243, 248)
 *     (0x4e0350 — a1 = 240 from the 0x4df67c delay slot) → fill.
 *  6. QPainter p(&pm) (0x4df6b4 — s7 = 400(sp)); the font: the
 *     vendor copies the painter's INTERNAL cfont — QPainter+28 =
 *     428(sp) (the layout: uint flags@0, pdev@4, QColor bg_col@8
 *     (8 B), bg_mode/rop/pu@16-18, QPoint bro@20 (8 B), QFont
 *     cfont@28) — i.e. QFont f = p.font() (0x4df6d0, temp @156);
 *     f.setPointSize(12) (0x4df6e8); p.setFont(f) (0x4df700).
 *  7. Pen (0x4df710): if P: p.setPen(P->colorGroup().foreground())
 *     — [br+0] = br[Foreground=0].data, +8 = its color. If !P:
 *     QColor temp @196 + setRgb(0, 0, 0) (0x4e03cc — a1 = 0 from
 *     the 0x4df71c delay slot) → black.
 *  8. drawText (0x4df788 — the 9-arg overload qpainter.h:231):
 *     (0, 0, pm.width(), pm.height(), flags, s, -1, 0, 0) — the
 *     w/h are the INLINE pm.width()/pm.height() = [data+4]/[data+8]
 *     read via [392(sp)] = pm.data (the QWS QPaintDevice carries
 *     HANDLE hd → QPixmap = {vptr@0, hd@4, devFlags@8, painters@10,
 *     data@12} — qpaintdevice.h:200-210; QPixmapData : QShared
 *     {QCOORD w@4, h@8} — qpixmap.h:181-183). The flags: sub
 *     (flag==0, fall-through) = 20 = AlignBottom|AlignHCenter;
 *     sup (flag!=0, 0x4e0334) = 12 = AlignTop|AlignHCenter
 *     (qnamespace.h:96-102) — the sub/sup text rides the bottom/top
 *     of the image; the +4 height is the offset.
 *  9. The default-constructed `QString path;` is hoisted here
 *     (0x4df7a4 — the shared_null ([0x6467f4] cell, lazily
 *     makeSharedNull @0x4e03b0) ref++ + store at 160(sp) — the
 *     Qt2 default ctor).
 * 10. The datetime name (0x4df7d0): template QString("%1%1%1%1%1%1")
 *     @0x5cfe58 (C1(char const*) @0x4df7d8); then SEVEN chained
 *     arg(value, 0, 10) calls — the Qt 2.3.10 arg is
 *     (long a, int fieldwidth=0, int base=10) (qstring.h:387) — the
 *     vendor stub is argElii = arg(long,int,int), so the values are
 *     cast to long and the base 10 passed explicitly; EACH call has
 *     its OWN fresh QDateTime::currentDateTime() (six for
 *     year/month/day/hour/minute/second — a tick between calls can
 *     skew the name; the vendor timing quirk, literal), plus a
 *     SEVENTH dead msec arg (0x4dfa18 — no %1 left, QString::arg is
 *     a no-op). The QDate
 *     copies at 0x4df804-0x4df814 etc. = {vptr = _ZTV5QDate+8,
 *     jd} — the vendor QDate is POLYMORPHIC (virtual monthName/
 *     dayName — qdatetime.h:67-68; QDate = {vptr@0, jd@4}, QTime =
 *     {ds@0}, QDateTime = {QDate@0, QTime@8} = 12 B) — behaviourally
 *     .date().year() etc. The arg chain: @108→@112→@116→@120→@124→
 *     @128→@164 (s5 = the name; all seven temps cleaned @0x4dfaa8-
 *     0x4dfc28).
 * 11. The path + collision loop (0x4dff08/0x4dfc40): path = dir +
 *     name + QString::fromLatin1("-") + QString::number((unsigned
 *     long)(rand() * 1000000000), 10) + fromLatin1(".png") — the
 *     rand*1000000000 is a SIGNED mult, mflo = the low 32 bits
 *     (0x3b9acaa0 @0x4dfc58), passed as unsigned long (o32: the
 *     int→ulong conversion is bit-preserving) — so negative products
 *     render as huge unsigned digits (vendor quirk, literal). Then:
 *     if (QFile::exists(path) && QFileInfo(path).isFile()) → REGEN
 *     (back to 0x4dff08 — the SAME name, a fresh rand); else save.
 *     (The '-'/'.png' temps: fromLatin1(x, -1) @0x4dfcd8/0x4dfe00-
 *     region; the path assignment = QString::operator= @0x4dfd4c.)
 * 12. pm.save(path, "PNG") (0x4dffd4 — the format string @0x5cdaf4
 *     via base-9484; the RETURN VALUE IS IGNORED — a failed save
 *     still yields the img tag; vendor quirk, literal).
 * 13. Return (0x4dffec): "<img src = \" (@0x5cfe6c, C1 @0x4dfff4)
 *     + path + "\" /> (@0x5cfe7c, fromLatin1 @0x4e005c) — assembled
 *     through the copy/+= chain @0x4dff08-0x4e0084 (the s4@168
 *     operator= reuse @0x4e00c8), then the hidden return slot
 *     712(sp) = QString(s4) @0x4e0160; cleanups @168/@164/@160,
 *     QFont D1 @0x4e0230 (temp @156), QPainter D1 @0x4e024c,
 *     QPixmap D1 @0x4e0264, then the shared content@152 cleanup +
 *     epilogue @0x4df530-0x4df5a8.
 * 14. '%1%1%1%1' @0x5cfe5c = a DEAD .rodata string (no -420 load
 *     anywhere — like 'l'/'ll'/'all').
 */
QString string2img(QString src, QString dir, int flag)
{
    QString s = src;             /* the vendor works on a local copy */
    s.replace(QRegExp("<br/>", TRUE, FALSE), QString());
                                 /* 0x4df274 */
    s.replace(QRegExp("&nbsp", TRUE, FALSE), QString());
                                 /* 0x4df320 */
    s.replace(QRegExp(";", TRUE, FALSE), QString());
                                 /* 0x4df3dc — strips EVERY ';' */
    /* Ghidra (2026-12-18): null OR "" (Qt 2 compares "" != null), so a
     * whitespace-only text gives no image. Ours tested null only. */
    if (s.trimmed() == QString() || s.trimmed() == "")
        return QString();    /* 0x4df48c/0x4df4b0/0x4df51c */

    int h = QApplication::fontMetrics().height() + 4;
                                 /* 0x4df5ac/0x4df5c8 — a temporary, like
                                    the width's (Ghidra) */
    int w = QApplication::fontMetrics().width(s, -1);
                                 /* 0x4df614 — the second temp */

    QPixmap pm(w, h, -1);        /* 0x4df650 */
    QWidget* aw = _ZN12QApplication13active_windowE;
                                 /* 0x4df668 — the private static, direct */
    if (aw)
        pm.fill(aw->colorGroup().background());
                                 /* 0x4df680 — br[10].data->color */
    else {
        QColor c(240, 243, 248); /* 0x4e0350: setRgb on the unconstructed temp */
        pm.fill(c);
    }
    QPainter p(&pm);             /* 0x4df6b4 */
    QFont f = p.font();          /* 0x4df6d0 — the painter's cfont */
    f.setPointSize(12);          /* 0x4df6e8 */
    p.setFont(f);                /* 0x4df700 */
    if (aw)
        p.setPen(aw->colorGroup().foreground());
                                 /* 0x4df720 — br[0].data->color */
    else {
        QColor c(0, 0, 0);       /* 0x4e03cc — black */
        p.setPen(c);
    }
    p.drawText(0, 0, pm.width(), pm.height(),
               flag ? (Qt::AlignTop | Qt::AlignHCenter)     /* 12 */
                    : (Qt::AlignBottom | Qt::AlignHCenter), /* 20 */
               s, -1, 0, 0);    /* 0x4df788/0x4e0334 */

    QString path;                /* 0x4df7a4 — the hoisted default ctor */
    /* The name is built once, before the loop, as one chained .arg()
     * expression (Ghidra, 2026-12-18; ours rebuilt it per iteration). The
     * seventh arg finds no %1 left; each call reads a fresh
     * currentDateTime (vendor quirks). */
    QString name = QString("%1%1%1%1%1%1")       /* 0x4df7d8 — 0x5cfe58 */
        .arg((long)QDateTime::currentDateTime().date().year(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().month(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().day(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().hour(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().minute(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().second(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().msec(), 0, 10);
    do {
        /* one expression; rand() * 1e9 is a signed multiply, its low 32
         * bits reinterpreted unsigned (0x4dfc48) */
        path = dir + name + "-"
             + QString::number((unsigned long)(rand() * 1000000000), 10)
             + ".png";
    } while (QFile::exists(path) && QFileInfo(path).isFile());
                                 /* 0x4dfea0/0x4dfebc — regen on collision */

    pm.save(path, "PNG");        /* 0x4dffd4 — the result ignored */
    QString r("<img src = \"");
    r = r + path + "\" />";     /* 0x4dffec/0x4e005c */
    return r;
}

/* PKGIconViewItem @0x4d01a4 (1148 B) — C1 INSTRUCTION-LEVEL (round
 * 8d; the vendor sequence in vldeps.h). PACK_ICON_NAME/losetuploop
 * live in vlfile.cpp; vleLoadPixmap above. */
extern QString PACK_ICON_NAME;   /* vlfile.cpp @0x647e24 = "icon.png" */
void losetuploop();              /* vlfile.cpp @0x4c26b8 */

PKGIconViewItem::PKGIconViewItem(VLPackage* pkg, QIconView* view)
    : QIconViewItem(view)
{
    m_pkg = pkg;                                  /* vendor +112 */
    setText(pkg->m_tag.name);                     /* @0x4d0200 */
    QString iconPath = m_pkg->m_strMountDir;      /* @0x4d020c — via this+112 */
    iconPath += "/" + PACK_ICON_NAME;             /* Qt's inline fromLatin1 + += */
    QPixmap pm(iconPath, 0, QPixmap::Auto);       /* @0x4d02c8 */
    if (pm.isNull())                              /* the [pm+12]/[data+4] pair */
        pm = vleLoadPixmap(QString("folder"));    /* @0x4d0324 */
    if (!pm.isNull())
        setPixmap(pm);                            /* @0x4d0478 */
    /* Ghidra + objdump (2026-12-18): the unmount runs on every path
     * (setPixmap's block branches back to 0x4d03cc). Ours unmounted only
     * when both pixmaps were null, leaving the ISO mounted otherwise. */
    m_pkg->umountISO();                           /* @0x4d03d4 */
    losetuploop();                                /* @0x4d03ec */
}

PKGIconViewItem::~PKGIconViewItem()
{
    /* D1 @0x4d0044 (2026-12-18; was empty): logs, then deletes the
     * package (non-virtual ~VLPackage: umount, documents, tag list) */
    qDebug("~PKGIconViewItem");
    if (m_pkg) {
        delete m_pkg;
        m_pkg = 0;
    }
}

/* FileIconItem @0x4dc6b4 (1076 B) — PENDING [skeleton]: the vendor ctor
 * stores the VLNodeItem* and does setText(0)/setPixmap via the
 * zero-GOT-slot family (item rounds decode). The base chains (view,
 * after) — a top-level item after `after`. */
/* FileIconItem::C1(VLNodeItem*, QListView*, QListViewItem*) @0x4dc6b4
 * (1076 B) — INSTRUCTION-LEVEL (round 8q):
 *   QListViewItem(view, after)          (@0x4dc6e8 — the [0x645618]
 *                                        stub = QListViewItem::C2)
 *   [this+36] = node                   (@0x4dc6fc — the stored
 *                                        VLNodeItem*)
 *   setText(0, node->m_strName)        (@0x4dc730 — [0x645274] =
 *                                        QListViewItem::setText(int,
 *                                        QString const&) (qlistview.
 *                                        h:105); the arg = the node+12
 *                                        copy @0x4dc70c)
 *   if (node->m_strTag == "item")      (@0x4dc788-0x4dc800 — the
 *                                        node+8 copy + operator==
 *                                        (QString, char const*) vs
 *                                        "item" @0x5cfa08)
 *       setPixmap(0, vleLoadPixmap("labsmall"));
 *                                      (@0x4dc838/0x4dc850 — "labsmall"
 *                                       @0x5cf590; vleLoadPixmap via
 *                                       [0x64611C]; setPixmap(0, pix)
 *                                       via the [0x644A24] resolver
 *                                       slot = QListViewItem::setPixmap
 *                                       (int, QPixmap const&)
 *                                       (qlistview.h:108))
 *   else
 *       setPixmap(0, vleLoadPixmap("foldersmall"));
 *                                      (@0x4dc8d0-branch — "foldersmall"
 *                                       @0x5cfd70)
 * The dtors @0x4dc5a0 (80 B) / @0x4dc5f0 (32 B) = the QListViewItem
 * D2 + release tails — RAII covers. */
FileIconItem::FileIconItem(VLNodeItem* node, QListView* view,
                           QListViewItem* after)
    : QListViewItem(view, after)
{
    m_nodeItem = node;                    /* vendor +36 */
    /* by-value getters, the tag through m_nodeItem (2026-12-18) */
    setText(0, node->name());
    if (m_nodeItem->tag() == "item")
        setPixmap(0, vleLoadPixmap(QString("labsmall")));
    else
        setPixmap(0, vleLoadPixmap(QString("foldersmall")));
}
/* addRecentItemToList: IMPLEMENTED in vlfree.cpp (round 4,
 * instruction-level — the MRU writer with the 15-node/5-item cap). */

/* ------------------------------------------------------------------ */
/* g_nodeTagList / DEFAULT_TAG / loadDefaultTag — round 4g.
 * See vldeps.h for the layout decode (QGList 32 B, setAutoDelete
 * inline, count()==0 → default tags). loadDefaultTag @0x4d2254:
 * clear (vendor: via the ld.so-bound zero GOT slot — we call the
 * real clear) → 6 iterations over DEFAULT_TAG: new(16) item (the
 * vendor inlines the four QString default ctors — nullData ref ×4),
 * f0 = QObject::tr(code), f4 = QObject::tr(name), f8 = f12 =
 * QObject::tr("true"), QGList::append(void*) (&g_nodeTagList, item).
 * The 实验默认标签: 实验目的/实验器材/实验步骤/相关知识/同步练习/
 * 答疑解惑 with the pinyin-style codes symd/syqc/syzb... (exact
 * strings below — GBK byte-exact from 0x5cfba4-0x5cfc10). */
/* ------------------------------------------------------------------ */

QList<nodeTag> g_nodeTagList;   /* 0x647e70 .bss 32 B */

const char *DEFAULT_TAG[] = {   /* 0x6444b4 .data 48 B — 6 {code,name} */
    "symd", "\xca\xb5\xd1\xe9\xc4\xbf\xb5\xc4",             /* 实验目的 */
    "syqc", "\xca\xb5\xd1\xe9\xc6\xf7\xb2\xc4",             /* 实验器材 */
    "sybz", "\xca\xb5\xd1\xe9\xb2\xbd\xd6\xe8",             /* 实验步骤 */
    "xgzs", "\xcf\xe0\xb9\xd8\xd6\xaa\xca\xb6",             /* 相关知识 */
    "tblx", "\xcd\xac\xb2\xbd\xc1\xb7\xcf\xb0",             /* 同步练习 */
    "dyjh", "\xb4\xf0\xd2\xc9\xbd\xe2\xbb\xf3"              /* 答疑解惑 */
};

void loadDefaultTag()
{
    g_nodeTagList.clear();
    for (int i = 0; i < 12; i += 2) {
        nodeTag *it = new nodeTag;
        it->code = QObject::tr(DEFAULT_TAG[i]);
        it->name = QObject::tr(DEFAULT_TAG[i + 1]);
        it->f8   = QObject::tr("true");
        it->f12  = QObject::tr("true");
        g_nodeTagList.append(it);
    }
}
