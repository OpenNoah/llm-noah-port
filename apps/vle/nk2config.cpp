/* ==================================================================
 * NK2Config, the NK2 config-file class (a libqpe Config subclass;
 * declared in vldeps.h). Vendor TU 0x446140..0x44db10: it follows the
 * NK2InputDialog TU (which ends with its thunks) and ends with its own
 * QMapPrivate<QString,QString>, QMapPrivate<QString,QMap<...> > and
 * QMap<QString,QMap<QString,QString> >::clear instances.
 *
 * GCC's inlining here depends on the whole member set. Only with all
 * the uncalled members present (names from libdms.so/libcas.so/VLC;
 * see vldeps.h) and with readGroupKeys iterating (*g) directly does it
 * keep QMap::clear() out of line and inline QMap::detach() the way the
 * vendor does. With fewer members, or a ConfigGroup copy in
 * readGroupKeys, detach() grows past max-inline-insns-single first.
 * Earlier this code sat at the end of nk2inputdialog.cpp; that matched
 * groupIsEmpty/initGroup but not load.
 * ================================================================== */
#include "vldeps.h"
#include <stdlib.h>   /* system() — NK2Config::write */
#include <qdir.h>     /* QDir — NK2Config::createDir */

NK2Config::NK2Config() : Config(QString(""), Config::File) { }
/* D1 @0x4469f8 (2026-12-18; was empty): unsaved changes are written
 * through NK2Config::write (createDir + Config::write + sync) before
 * ~Config runs. */
NK2Config::~NK2Config()
{
    if (changed)
        write(QString());
}
/* NK2Config::load @0x4471d4 (1556 B) — CALL-FLOW-LEVEL (round 8w):
 *   groups.clear();            (@0x447228 — [0x6450B4] = 0x44d0c4 =
 *                               QMap<QString,QMap<QString,QString> >::
 *                               clear — the ConfigGroupMap member)
 *   filename = path;           (@0x447240 — the PROTECTED Config::
 *                               filename member — the 8g finding)
 *   [the new(12)/new(24)×2 + threading cluster @0x447264-0x4472d4 =
 *    the INLINED QMap/iterator housekeeping ({1,self} ref nodes,
 *    self-links, +8/+12/+16/+20 threading) — PENDING the detail
 *    trace; the essential behavior rides Config::read]
 *   Config::read();            (@0x4473e0 — the [0x646144] slot →
 *                               libqpe Config::read() — opie
 *                               library/config.cpp:761: the missing-
 *                               file path returns silently (git =
 *                               groups.end()) — gate-safe)
 *   return 0;                  (the vendor's v0 at the epilogue —
 *                               the call sites ignore it) */
/* PARTIAL (round 8y) → FULLY DECODED (round 8bd): initGroup @0x446b20
 * (1716 B) — the load's post-read group-cursor setup (called @0x4473f8
 * right after Config::read):
 *   if (groups.isEmpty())                 the [sh+4] = node_count == 0
 *                                         check (@0x446b64-6c — QMap::
 *                                         isEmpty() = node_count == 0,
 *                                         qmap.h:543)
 *       setGroup("DefaultGroup");         @0x446dac — the local L =
 *                                         QString("DefaultGroup") via
 *                                         the QString(const char*) ctor
 *                                         (@0x446db0 — qstring.h:364,
 *                                         str@0x5ccda0); setGroup(L)
 *                                         @0x446dcc; the L dtor
 *   else                                  the count < 2 (unique) normal
 *       setGroup(<first key>);            path @0x446cfc: header = [sh+8];
 *                                         min = [header+0] (header->left —
 *                                         QMapPrivate::begin() = header->left,
 *                                         qmap.h:383); L = *(QString*)(min+20)
 *                                         (the QString copy ctor @0x446d00 —
 *                                         QMapNode<QString,ConfigGroup>'s
 *                                         key@20, QMapIterator::key() =
 *                                         node->key, qmap.h:114); setGroup(L)
 *                                         @0x446d2c — == setGroup(groups.
 *                                         begin().key())
 * The count ≥ 2 cluster (@0x446b84-0x446cf8 — the 4× new(12)/new(16)/
 * new(24) + the QMapPrivate<QString,QString>::copy recursion + the
 * clear @0x4470b0) = the INLINED QMap::detach() (qmap.h:575 — `if
 * (sh->count > 1) { sh->deref(); sh = new QMapPrivate(sh); }`): new(12)
 * = the new QMapPrivate (12 B = {count, node_count, header}), new(16) =
 * the header node, new(24) = the QMapNode<QString,ConfigGroup> tree
 * nodes (16-B base + data@16 + key@20), the copy() recursion = the
 * deep copy of the inner ConfigGroup maps. The non-const begin()
 * detaches (qmap.h:522) — so `groups.begin().key()` reproduces the
 * whole structure. */
void NK2Config::initGroup()
{
    if (groups.isEmpty())
        Config::setGroup(QString("DefaultGroup"));
    else {
        QString first = groups.begin().key();
        Config::setGroup(first);
    }
}
/* NK2Config::removeGroup @0x446140 (112 B) — INSTRUCTION-LEVEL
 * (round 8z):
 *   if (name.len() == 0)                (@0x446164 — [d+12] = len;
 *                                        the bnez @0x446170)
 *       tail Config::removeGroup();     (@0x446180 jr — the [0x645A8C]
 *                                        stub = the 0-arg libqpe
 *                                        version — opie config.h's
 *                                        QTOPIA_MERGED_METHOD(void
 *                                        removeGroup()))
 *   else {
 *       Config::removeGroup(name);      (@0x44618c — the [0x644C04]
 *                                        stub = the 1-arg libqpe
 *                                        version)
 *       changed = TRUE;                 (@0x44619c sb — Config::changed
 *                                        @+20 — the PROTECTED member;
 *                                        the 0-arg tail path does NOT
 *                                        set it)
 *   } */
void NK2Config::removeGroup(const QString& name)
{
    if (name.isEmpty())
        Config::removeGroup();
    else {
        Config::removeGroup(name);
        changed = TRUE;
    }
}

void NK2Config::load(const QString& path)
{
    /* Ghidra + objdump (2026-12-18): unsaved changes are written first,
     * and git is reset to the (detached) end() before read(); initGroup
     * is the tail call. Ours lacked the write and the git reset, and
     * returned int 0. groups.clear() is the out-of-line
     * QMap<QString,ConfigGroup>::clear() call, as in the vendor (see the
     * note at the top of this file). */
    if (changed)
        write(QString());
    groups.clear();
    filename = path;
    git = groups.end();
    Config::read();
    initGroup();
}

void NK2Config::write(const QString& name)
{
    if (!name.isEmpty())
        filename = name;                       /* @0x446960 — Config::filename */
    int i = filename.findRev(QString::fromLatin1("/", -1), -1, TRUE);
                                               /* @0x446820/0x44683c */
    if (i > 0)
        createDir(filename.left(i));           /* @0x4468a0/0x4468b8 */
    Config::write();                           /* @0x446914 — qualified; the
                                                  default QString() keeps
                                                  filename (2026-12-19) */
    system("sync");                            /* @0x446930 — FS flush */
}

/* NK2Config::createDir @0x446500 (712 B) — INSTRUCTION-LEVEL (round
 * 8x): the recursive mkdir -p (write()'s directory ensure):
 *   QDir dir;                             (@0x446538 — default ctor)
 *   if (dir.exists(path, TRUE))           (@0x446554 — QDir::exists
 *                                          (name, acceptAbsPath =
 *                                          TRUE) — qdir.h:162)
 *       return 1;                         (@0x44657c-0x446598)
 *   i = path.findRev(QString::fromLatin1("/", -1), -1, TRUE);
 *                                        (@0x4465d0 — the "/" @0x5d23b4)
 *   if (!createDir(path.left(i)))         (@0x44664c — the [0x645DC8]
 *                                          slot = 0x446500 = ITSELF —
 *                                          the recursion; the failure
 *                                          path @0x446670 returns 0
 *                                          WITHOUT the mkdir)
 *       return 0;
 *   QDir dir2;
 *   return dir2.mkdir(path, TRUE);        (@0x44669c — QDir::mkdir
 *                                          (dirName, acceptAbsPath =
 *                                          TRUE) — qdir.h:143; the
 *                                          result in v0 @0x4466bc)
 * The write() call site ignores the return. */
int NK2Config::createDir(const QString& path)
{
    /* Ghidra + objdump (2026-12-18): temporary QDirs, and the parent is
     * created only when the last '/' is past position 0. Ours always
     * recursed: a path with no '/' (left(-1) = the whole path) or with
     * only a leading '/' (left(0) = "") recursed forever. */
    if (QDir().exists(path, TRUE))
        return 1;
    int i = path.findRev(QString::fromLatin1("/", -1), -1, TRUE);
    if (i > 0) {
        if (!createDir(path.left(i)))
            return 0;
    }
    return QDir().mkdir(path, TRUE);
}

bool NK2Config::groupIsEmpty(const QString& group)
{
    /* @0x4499cc (2800 B) — CALL-FLOW-LEVEL (round 8eW/§38eg): the
     * group-emptiness query. THE DECODE: the empty-name path — the
     * len@+12 check @0x449a10 (`lw v1,0(a1); lw v0,12(v1); beqz →
     * 0x449e10: li v0,1`) → **TRUE for an empty group name**; the main
     * body = the `groups` ConfigGroupMap lookup (the operator< ×2 =
     * the QMap find ordering) + the ConfigGroup (QMap<QString,QString>)
     * emptiness check — the 2800 B are the inlined QString/QMap COW-
     * detach machinery (the QStringData::deleteSelf ×9 +
     * makeSharedNull ×6 + the refcount/new(12) detach cluster — the
     * same shape as initGroup's count≥2 cluster, 8bd). The caller =
     * the local fn @0x44a5cc (the QString(str@0x5CCDA0) + the call +
     * the result-to-s0 — the config round's helper). The find-vs-
     * operator[] ambiguity (the missing-group side effect) — the
     * non-destructive find form here; the machine's detach cluster
     * fits either (the difference is unobservable through the gate —
     * the call path doesn't run under qemu). */
    if (group.isEmpty())
        return true;               /* @0x449e10 — li v0,1 */
    ConfigGroupMap::Iterator it = groups.find(group);
    if (it == groups.end())
        return true;               /* no such group → empty */
    return it.data().isEmpty();
}

/* The uncalled members (see vldeps.h). Checked against the disassembly
 * only; never run. */
NK2Config::NK2Config(const QString& file) : Config(file, Config::File)
{
    initGroup();
}

void NK2Config::removeDefaultGroup()
{
    removeGroup(QString("DefaultGroup"));
}

void NK2Config::reload()
{
    groups.clear();
    git = groups.end();
    Config::read();
    initGroup();
}

QStringList NK2Config::readGroupKeys(const QString& group)
{
    ConfigGroupMap::Iterator g = git;
    if (!group.isEmpty())
        g = groups.find(group);
    if (g == groups.end())
        return QStringList();
    QStringList keys;
    for (ConfigGroup::Iterator it = (*g).begin(); it != (*g).end(); ++it)
        keys.append(it.key());
    return keys;
}

void NK2Config::setGroup(const QString& gname)
{
    if (gname != "DefaultGroup") {
        if (hasGroup(QString("DefaultGroup"))) {
            if (groupIsEmpty(QString("DefaultGroup"))) {
                removeGroup(QString("DefaultGroup"));
                changed = TRUE;
            }
        }
    }
    Config::setGroup(gname);
}

void NK2Config::removeAllGroup()
{
    groups.clear();
    git = groups.end();
    changed = TRUE;
}
