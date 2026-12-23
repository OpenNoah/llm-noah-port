/* nk2skinlabel.cpp — NK2SkinLabel (the three-state pixmap label/button
 * of initUI's toolbar) — round 8eP (§38dz, 2026-12-17). See
 * nk2skinlabel.h for the class map. THE §9c RESOLUTION (this round's
 * campaign-level finding): the vendor's six "zero-slot" ctor calls are
 * RESOLVED via the GOT→dynsym mapping — sym = got_idx − 88 (verified:
 * the setIndent slot 0x6456f8 → got[1026] → dynsym[938] =
 * QLabel::setIndent; m_iMargin's slot 0x646e28 → got[2510] →
 * dynsym[2422] = m_iMargin; the qApp slot 0x645710 → got[1032] →
 * dynsym[944] = qApp). The vendor's import stubs are
 * {lw t9,[PLTGOT[0]]; move t7,ra; jalr t9; li t8,IDX} — ALL 696 stubs
 * load the SAME slot (PLTGOT[0] = 0x6446f0, DT_PLTGOT) and pass the
 * .dynsym index in t8 (IDX 938 = QLabel::setIndent ✓, IDX 1856 =
 * QTableView::paintEvent ✓ — the dynsym entries' values ARE the stub
 * addresses) — the np1500_sdk custom import dispatcher (the patched
 * rootfs ld.so resolves at run time — the vendor binary runs under
 * qemu). The 571 ZERO .got slots = UND dynsym symbols with value 0
 * (the linker knew the symbols but emitted no stub — a vendor-linker
 * artifact): the six ctor calls through them = QFrame::setLineWidth(0)
 * (0x645c6c), QFrame::setMidLineWidth(0) (0x647758), QFrame::setMargin
 * (0) (0x647754), QLabel::setAlignment(17) (0x64631c),
 * QLabel::setPixmap(&m_pmN) (0x646100), QWidget::setBackgroundMode(2)
 * (0x647190) — ALL RESOLVED, ALL legal C++ here (the QFrame trio are
 * INHERITED methods — QLabel : QFrame in this tree — and the others are
 * public QLabel/QWidget methods) — ALL REPRODUCED (the §9c
 * "reproduce intent when resolvable" policy). */

#include "nk2skinlabel.h"
#include <qpainter.h>
#include <qimage.h>
#include <qapplication.h>
#include <qpoint.h>
#include <qsize.h>
#include <qrect.h>
#include <qnamespace.h>

/* m_iMargin — the vendor's GLOBAL int (.bss @0x647ad0 — dynsym[2422]
 * GLOBAL 4 B; the slot 0x646e28 bakes its address). Its ONLY reader is
 * NK2SkinLabel::drawContents (@0x458494 — the only loader of the
 * pointer slot 0x646e28 in the whole binary); NOTHING ever writes it
 * (no sw via gp, no store through the pointer) → it is ALWAYS 0 → the
 * smoothScale/drawImage margins are effectively zero. Reproduced as a
 * global (the symbol surface + the structure — the vendor's source had
 * the global; its writer never materialised). */
int m_iMargin;

NK2SkinLabel::NK2SkinLabel(QWidget* parent, const QPixmap& n,
                           const QPixmap& c, const QPixmap& g,
                           const QString& text, const char* name)
    : QLabel(parent, name, 0),      /* @0x458604 — QLabel(parent, name, WFlags 0)
                                       (qlabel.h:61 — QLabel : QFrame here) */
      m_pmN(n), m_pmC(c), m_pmG(g)  /* @0x458640-0x458684 — the in-place
                                       copy-ctors (+228/+244/+260) */
{
    /* the `text` param (param 5) is DEAD — the machine never reads the
     * stack slot [entry_sp+20] (documented in the header). */

    setLineWidth(0);        /* §9c-resolved @0x458698 (slot 0x645c6c →
                               dynsym QFrame::setLineWidth(int)) — the
                               inherited QFrame method (qframe.h:98) */
    setMidLineWidth(0);     /* §9c-resolved @0x4586b0 (0x647758 →
                               QFrame::setMidLineWidth(int)) */
    setIndent(0);           /* @0x4586bc — QLabel::setIndent (the resolved
                               stub — the only non-§9c call) */
    setMargin(0);           /* §9c-resolved @0x4586e0 (0x647754 →
                               QFrame::setMargin(int)) */
    setAlignment(17);       /* §9c-resolved @0x4586f8 (0x64631c →
                               QLabel::setAlignment(int) — virtual,
                               qlabel.h:78) — 17 = AlignBottom|AlignLeft
                               (Qt 2.3 AlignmentFlags — qnamespace.h:95-102:
                               AlignLeft=0x1, AlignBottom=0x10 — the 8eP
                               note's "AlignTop|AlignLeft" was the Qt 3+
                               enum misremembering) — vestigial: the
                               label draws no text (the text param is dead
                               and drawContents paints pixmaps only) */
    m_state = 0;            /* @0x458704 — the byte store [this+276] = 0 */
    setPixmap(m_pmN);       /* §9c-resolved @0x458708 (0x646100 →
                               QLabel::setPixmap(QPixmap const&) —
                               virtual slot [116]; the vendor's devirtualised
                               direct call ≡ our in-ctor dispatch — no
                               override) — the CURRENT pixmap = normal */
    if (!m_pmN.isNull())    /* @0x458718-0x458730 — the machine: data != 0
                               && data->w != 0 — EXACT ≡ isNull()'s
                               negation (the np1501-patched qpixmap.h:234
                               `!data || data->w == 0`) */
        setFixedSize(m_pmN.size());
        /* @0x45876c-0x45878c — QSize{data->w, data->h} built on the
         * stack → QWidget::setFixedSize — EXACT ≡ size() (the public
         * inline `QSize(data->w, data->h)` — qpixmap.h) */
    setBackgroundMode(QWidget::NoBackground);
    /* §9c-resolved @0x458738 (0x647190 →
       QWidget::setBackgroundMode(BackgroundMode)) — 2 = NoBackground
       (qwidget.h:213 — FixedColor=0, FixedPixmap=1, NoBackground=2) —
       on ALL exit paths (both the null-pixmap and the setFixedSize
       branches fall through to it) */
}

void NK2SkinLabel::drawContents(QPainter* p)
{
    /* @0x458340 (664 B) — vtable slot [108] (QFrame::drawContents —
     * qframe.h:113 protected virtual — reached via QFrame::paintEvent
     * [75] in the paint chain). */
    if (!p) return;                     /* @0x45836c — the null-painter guard */

    const QRect& r = geometry();        /* crect@76 — the inline accessor
                                           (qwidget.h:676) — EXACT */
    int w = r.width();                  /* @0x458374-0x458398 — the machine
                                           reads the crect corners
                                           ([8]-[0]+1, [12]-[4]+1) ≡
                                           width()/height() */
    int h = r.height();

    QPixmap* lp = pixmap();             /* @0x4583a4 — [this+192] — the
                                           PUBLIC QLabel::pixmap() accessor
                                           (qlabel.h:69) — EXACT (the
                                           lpixmap POINTER member) */

    if (parentWidget()) {               /* @0x458390/0x4583a8 — parentObj@12 —
                                           parentWidget() ≡ (QWidget-
                                           *)parentObj — EXACT (8eN) */
        /* the parent blend (the drawButton pattern — 8eN): a temp
         * pixmap of the widget size, filled from the parent at the fpos
         * offset, drawn at (0,0) */
        QPixmap bg(QSize(w, h), -1, QPixmap::DefaultOptim);
        /* @0x4583b0-0x4583c4 — QPixmap(QSize const&, int depth,
         * Optimization) — DefaultOptim = 0 ✓ (qpixmap.h:60/65) */
        bg.fill(parentWidget(), *(int*)((char*)this + 68),
                *(int*)((char*)this + 72));
        /* @0x4583d0-0x4583dc — QPixmap::fill(const QWidget-, int xofs,
         * int yofs) (qpixmap.h:88 — dynsym[2344] ✓) — fpos@68/72
         * PRIVATE → the offset reads (the established 8eN pattern) */
        p->drawPixmap(QPoint(0, 0), bg);  /* @0x4583f0-0x458400 */
    }

    if (lp && !lp->isNull()) {          /* @0x458420-0x458440 — the machine:
                                           lp != 0 && lp->data != 0 &&
                                           data->w != 0 — EXACT ≡
                                           !isNull() (patched) */
        QImage img;
        img = *lp;                      /* @0x458464-0x458488 — QImage()
                                           + operator=(QPixmap const&)
                                           (qimage.h:90) */
        img = img.smoothScale(w - 2 * m_iMargin, h - 2 * m_iMargin);
        /* @0x458490-0x4584bc — the margins shrink both dims by 2·m_iMargin
         * (m_iMargin ≡ 0 — the global is never written) */
        p->setRasterOp(Qt::OrROP);      /* @0x4584f8-0x458504 — the arg 1
                                           rides the jalr's DELAY SLOT
                                           (li a1,1 @0x458504 — the callee
                                           sees it) — Qt::OrROP = 1
                                           (qnamespace.h:512-514 —
                                           CopyROP=0, OrROP=1) */
        p->drawImage(m_iMargin, m_iMargin, img);
        /* @0x458528-0x458534 — drawImage(int x, int y, const QImage&,
         * int sx=0, int sy=0, int sw=-1, int sh=-1) (qpainter.h:205) —
         * the machine's stack args 0,0,-1,-1 = the defaults ✓ */
    }
}

void NK2SkinLabel::mousePressEvent(QMouseEvent*)
{
    /* @0x457c80 (100 B) — vtable[64]: if (m_state == 0) — the lbu @276 —
     * setPixmap(m_pmC) via the virtual slot [116], then update(). NOTE:
     * NOTHING ever sets m_state non-zero (the ctor sets 0; mouseRelease
     * re-sets 0) — the guard always passes; m_state is vestigial. */
    if (m_state == 0) {
        setPixmap(m_pmC);               /* @0x457cac-0x457cbc — a1 = this+244
                                           (&m_pmC) → vtable[116] */
    }
    update();                           /* @0x457ccc — QWidget::update() */
}

void NK2SkinLabel::mouseReleaseEvent(QMouseEvent*)
{
    /* Ghidra + objdump (2026-12-18): both branches fall through to the
     * update/processEvents/clicked tail, and the else branch sets the
     * state to 1. Ours stopped after setPixmap(m_pmG). (m_state is
     * never non-zero, so the else branch stays unreachable.) */
    if (m_state == 0) {
        setPixmap(m_pmN);
        m_state = 0;
    } else {
        setPixmap(m_pmG);
        m_state = 1;
    }
    update();
    qApp->processEvents();
    emit clicked();
}

NK2SkinLabel::~NK2SkinLabel()
{
    /* The vendor: D1 @0x457ec8 (272 B — the three QPixmap dtors +
     * ~QLabel) + D0 @0x457da0 (296 B — + operator delete) + the QPD
     * secondary thunks @0x458830/0x458854 (36 B each — vtable[122/123]).
     * Our build emits the standard set (gcc 4.1). */
}

/* round 8eP — the .moc include (MOCGROUPS): the clicked signal emitter
 * (@0x5b2424, 32 B) + the meta machinery (className @0x5b2380 24 B,
 * staticMetaObject @0x5b2444 260 B, initMetaObject @0x5b2600 176 B,
 * metaObject @0x5b26b0 28 B) + metaObjE — moc generates the identical
 * surface (the vtable 524 B — ours must match: QLabel base + the three
 * overrides + Q_OBJECT). */
