/* nk2mp3.cpp — NK2Mp3 (the vendor's MP3 player object) — round 8eZ (§38ej,
 * 2026-12-17). See nk2mp3.h for the class map, the QValueList<QString>
 * decode, the delay-slot/stub-trampoline argument mechanism, and the play()
 * blueprint. THE §9c MECHANISM USED HERE: the import slots hold STUB
 * addresses (the §9c stub preserves a0-a3), so the vendor's JALR-delay-slot
 * argument setups (C1's operator=(m_str, "") + InitMp3(&m_str); PlayFile's
 * playmp3(file); stop()'s operator=) are valid — the callee sees the
 * delay-slot-adjusted registers. */

#include "nk2mp3.h"
#include <QTimerEvent>
#include <QCoreApplication>
#include <unistd.h>        /* usleep (stop's wait loop) */
#include <stdio.h>         /* printf (PlayFile's error path) */

/* The libmadplayer API — the vendor imports these as unmangled C symbols
 * (dynsym: InitMp3/DestroyMp3/StopMp3/PauseMp3Play/IsMp3OnIdle/playmp3);
 * our reconstruction (noah-libs/libmadplayer/mp3wrap.c) defines them and
 * the rootfs libmadplayer.so exports all six (-lmadplayer is in LIBS).
 * All take void (the vendor's a0/a1 at the call sites are junk — the
 * libAbstractLayer copies confirmed: they read globals, ignoring the args). */
#include "madplayer.h"

NK2Mp3::NK2Mp3()
{
    /* The members construct first (declaration order): m_list (the vendor
     * @0x4bcd10-0x4bcd94: sh = new QValueListPrivate — count = 1, sentinel
     * self-linked, nodes = 0; the vendor's libqt ALSO inits sentinel.data =
     * shared_null data (ref++) — our tree leaves it uninitialized — the
     * documented vendor-QT patch difference), m_str (the vendor @0x4bcd98-
     * 0x4bcda8: d = shared_null ?: makeSharedNull, ref++ — our QString()
     * default ctor @qstring.h:644 EXACT). m_state/m_timerId:
     * uninitialized (matches the vendor — and NOTE: the 8fB §38el fix —
     * the members sit at +36/+40/+44/+48 EXACT (the first members after
     * the 36-B QObject; 8eZ's m_reserved[28] fabrication removed). */
    m_timerId = 0;      /* @0x4bcdb0 — sw zero,48(s2) */
    m_str = "";         /* @0x4bcdc0 — operator=(m_str, "") — a no-op (d ==
                           shared_null) — literal; the a0 = m_str rides the
                           JALR delay slot (@0x4bcdc4 move a0,s0 — valid via
                           the stub trampoline) */
    /* @0x4bcdd8..f4: the `sw v0,36(s2)` sits in the beq's delay slot and
     * runs on BOTH paths, so m_state = InitMp3() and a successful init
     * leaves it at 1 (corrected 2026-12-18; the old reading treated the
     * store as dead and left m_state uninitialized on success). */
    m_state = InitMp3();
    if (m_state != 1)
        m_state = 2;
}

NK2Mp3::~NK2Mp3()
{
    stop();          /* @0x4bd488 — the vptr re-store before it (4bd474-4bd48c)
                        is compiler-automatic */
    DestroyMp3();    /* @0x4bd4a0 — the vendor passes a0 = this — DestroyMp3(void) */
    /* The members then destroy in reverse declaration order — matching the
     * vendor: m_str (the QString dtor @4bd4a8-4bd4e8: ref-- → 0 → {if
     * d == shared_null → shared_null = 0; deleteSelf} — qstring.h:651 EXACT),
     * m_list (~QValueList → derefAndDelete @4bd4f0-4bd620 — the walk+delete
     * nodes + delete sentinel + delete sh), then ~QObject (the tail call
     * @4bd62c). D0 (@0x4bdba8 1020 B = D1 + the delete) is automatic. */
}

int NK2Mp3::play(const char* file, int mode)
{
    /* @0x4be644 (5464 B). Reconstructed 2026-12-18 from Ghidra's decompile
     * and the disassembly (the old "unreachable" stub is retracted: C1
     * leaves m_state = 1 after a successful InitMp3()).
     *
     * The body queues the GBK-decoded file name in m_list and makes sure
     * the 100 ms poll timer runs; timerEvent() plays the queue. Modes:
     *   1: prepend (play next);
     *   0 and anything else: append;
     *   2: if a track is playing, pause it, stop, and requeue the current
     *      file first (stop() clears m_list, so the list is saved and
     *      restored around it); then prepend the new file;
     *   3: stop(), then append.
     * Each case's inline QValueList code (detach/insert) is Qt's; the
     * out-of-line QValueList<QString>::detach() is emitted in this unit. */
    if (m_state != 1)
        return m_state;
    switch (mode) {
    case 1:
        m_list.prepend(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    case 0:
        m_list.append(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    case 2:
        if (!IsMp3OnIdle()) {
            PauseMp3Play();
            QString cur = m_str;
            QValueList<QString> saved = m_list;
            stop();
            m_list = saved;
            m_list.prepend(cur);
        }
        m_list.prepend(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    case 3:
        stop();
        m_list.append(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    default:
        m_list.append(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    }
    if (m_timerId == 0)
        m_timerId = startTimer(100);
    return m_state;
}


int NK2Mp3::stop()
{
    /* Ghidra + objdump (2026-12-18): Qt's inline QValueList::clear()
     * (a shared list is dereferenced and replaced by a fresh private),
     * then the stop loop only while the state is 1. m_state takes
     * StopMp3()'s result: the `sw v0,36(s3)` sits in usleep's delay slot
     * and runs before the call. Ours only decremented a shared count,
     * entered the loop regardless of the state on that path, and stored
     * usleep()'s result. */
    m_list.clear();
    if (m_state != 1)
        return m_state;
    while (!IsMp3OnIdle()) {
        m_state = StopMp3();
        usleep(100000);
    }
    m_str = "";
    return m_state;
}

void NK2Mp3::PlayFile(const char* file)
{
    /* @0x4bcc18 (176 B — DECODED COMPLETE): { if (!IsMp3OnIdle()) stop();
     * r = playmp3(file); if (r) printf("ERROR: PlayMp3File result is %d\n",
     * r); qApp->processEvents() (the tail jr @0x4bccac) }. The playmp3(file)
     * a0 = file rides the JALR delay slot (@0x4bcc68 move a0,s1 — s1 = file
     * saved @0x4bcc44) — valid via the stub trampoline. The fmt @0x5CF360 =
     * "ERROR: PlayMp3File result is %d\n" — the same anchor slot (gp-32736 =
     * 0x644700 = 0x5D0000); the addiu -3232 @0x4bcc80 recovers 0x5CF360 —
     * it is the BEQZ @0x4bcc7c's delay slot (executes on both paths — before
     * printf's jalr @0x4bcc84 — valid). */
    if (!IsMp3OnIdle())
        stop();                        /* @0x4bcc54/b4 — stop(this) */
    int r = playmp3(file);             /* @0x4bcc5c-68 */
    if (r)
        printf("ERROR: PlayMp3File result is %d\n", r);   /* @0x4bcc70-88 */
    QCoreApplication::processEvents();             /* @0x4bcc94-ac — the qApp slot (gp-28624
                                          = 0x0 — the loader-filled zero slot —
                                          the a0 = [slot] double-deref — the
                                          established qApp pattern); the tail jr */
}

int NK2Mp3::playMp3(const char* file)
{
    /* @0x4bfb9c (180 B — DECODED COMPLETE) — STATIC (see the header note:
     * the only caller VLEDraw::Draw_baoxiansi @0x584390 sets a0 = the file
     * and nothing else; the mangling is static/non-static-identical). The
     * vendor's codegen: C1(&temp) via the delay slot (@0x4bfbcc move a0,s1 —
     * a DIRECT local call — the delay slot executes before the target ✓);
     * play(&temp, file, 0) — a0 = &temp @0x4bfbd4, a1 = s0 = file (the
     * saved a0), a2 = 0 via the delay slot (@0x4bfbe8); D1(&temp) @0x4bfbfc;
     * return the play result (@0x4bfc04 move v0,s0) + the _Unwind_Resume
     * cleanup @0x4bfc24. */
    NK2Mp3 temp;
    return temp.play(file, 0);
}

void NK2Mp3::timerEvent(QTimerEvent* e)
{
    /* @0x4bdfa4 (1696 B — identical, 2026-12-18). */
    if (e->timerId() != m_timerId) {   /* @0x4bdfe0-4bdfec — [e+12] vs [this+48] */
        QObject::timerEvent(e);        /* @0x4bdfc-4e008 — dynsym[874] =
                                          QObject::timerEvent (the qualified
                                          base call — the zero GOT slot
                                          gp-28904, loader-filled) */
        return;
    }
    if (m_list.isEmpty()) {            /* @0x4be038-4be048 — sh->nodes == 0 */
        if (!IsMp3OnIdle())            /* @0x4be050-4be064 */
            return;
        killTimer(m_timerId);          /* @0x4be06c-4be078 */
        m_str = "";                    /* @0x4be080-4be094 — operator=(m_str, "")
                                          — the a1 = "" via the delay slot
                                          (@0x4be094) — the stub trampoline */
        m_timerId = 0;                 /* @0x4be0a0 — the JALR delay-slot store
                                          (sw zero,48(s6)) of the b @0x4be09c */
    } else {
        if (!IsMp3OnIdle())            /* @0x4be0a4-4be0b8 */
            return;
        /* @0x4be0c0..4be1e8: first() = the inline detach (COW copy when
         * shared) + operator=(m_str, &sh->node->next->data). */
        m_str = m_list.first();
        /* The rest (Ghidra + objdump, 2026-12-18; the old "dead thicket /
         * codegen bug a0 = 12" reading was operator new(12) for the copied
         * nodes). The qWarning @0x4be4a0 is Qt's Q_ASSERT in
         * QValueListPrivate::remove. */
        m_list.removeFirst();
        PlayFile(QTextCodec::codecForName("GBK")->fromUnicode(m_str).data());
    }
}

/* round 8eZ — the .moc include (MOCGROUPS): Q_OBJECT, no signals/slots →
 * className @0x5bf890 (24 B), staticMetaObject @0x5bf934 (176 B),
 * initMetaObject @0x5bfa9c (176 B), metaObject @0x5bfb50 (28 B),
 * metaObjE @0x765620 (4 B) + _ZTV @0x642c90 (68 B — the QObject slot set
 * with timerEvent replaced; NO new slots — play/stop/PlayFile/playMp3 are
 * non-virtual) — the identical surface. */
