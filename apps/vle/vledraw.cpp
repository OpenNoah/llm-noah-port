/* vledraw.cpp — VLEDraw (round 8fB §38el; the class STRUCTURE landed 8gBH
 * §38lf — the VLPainter member @+40 + the sizeof-304 lock; C1/D1 are now
 * COMPLETE). The drawing family (redraw() + the 53 Draw_* members, ~150KB)
 * is the next multi-round arc.
 *
 * THE VLEDraw DEPENDENCY ANALYSIS (8gBI — the recon of the smallest
 * members shows the class is DEEPLY INTERCONNECTED — NOT leaf-by-leaf):
 *  - Draw_zhu_shi_s (@0x56eabc, 260 B): iterates zhu_shi_s (100×56
 *    @0x7661E8 — the flag = [rec+0], bound 100); for each live note it
 *    calls **drawZhuShi(ZHU_SHI_S&, bool, int, int) (@0x56d85c — 4704 B!)**
 *    — the [gp−26372] slot. Its bool = (adjust_key == 1000) ?
 *    ((i ^ just_obj_no) < 1) : 0 — [gp−29680]=adjust_key (0x7656EC),
 *    [gp−26912]=just_obj_no (0x7656F4), [gp−32236]=zhu_shi_s. So the
 *    SMALLEST Draw_* member depends on a 4704 B helper.
 *  - Draw_heihezi (@0x55f638, 364 B): 8 jalr's — NOT a leaf (calls
 *    helpers + the painter).
 *  - Draw_pic (@0x55d7d8, 416 B): 8 distinct GOT slots — NOT a leaf.
 * THE CONSEQUENCE: the ~150KB drawing family is a dependency GRAPH (the
 * Draw_* members call the drawZhuShi/drawDianXian/Draw_* helpers, which
 * call the painter + the fact arrays). The reconstruction is BOTTOM-UP:
 * (1) map the dependency graph (resolve every member's call targets);
 * (2) the leaf helpers first (drawZhuShi, drawDianXian, ...); (3) the
 * Draw_* members; (4) redraw() + redrawFunGraph() (the hub — 8fu DECODED).
 * It is a LONG multi-round effort — each round a few functions. */

#define VL_FTO_AS_RECORD   /* fact_two_obj as FtoObj[200] */
#include "vledraw.h"
#include <qcolor.h>          /* 8gBK — Draw_heihezi's QColor (the QRgb brush) */
#include <qbrush.h>          /* 8gBK — Draw_heihezi's QBrush (the solid fill) */
#include <qimage.h>          /* 8gBM — Draw_pic's QImage* (the pic entries) */
#include "vlcanvasdata.h"    /* FtoObj/FOBJ, ZHU_SHI_S (notes 16 §89) */
#include <qpen.h>            /* the meters' sign-view QPen */
#include <math.h>            /* fabs, the meters' needle */
#include <stdlib.h>          /* gcvt, the meters' readouts */
#include <time.h>            /* clock, Draw_qiege_and_jinshugan's rod */
#include <string.h>          /* drawZhuShi's strcpy/strlen */
#include <qtextcodec.h>      /* Draw_baoxiansi's GBK sound path */
#include <qpointarray.h>      /* drawDianXian's curves */
#include "nk2mp3.h"          /* NK2Mp3::playMp3 (static) */
#include "vltr.h"

/* fact_two_obj (@0x7677C8, defined in vlecanvasview.cpp): declared as
 * the record array FtoObj[200] (vlcanvasdata.h, VL_FTO_AS_RECORD), as
 * the vendor's code generation implies; FTO_I is the int view. */

extern int heihezi[];        /* 8gBK — @0x7656F8 (the 100×28 B black-box array;
                              * the definition is in vlecanvasview.cpp —
                              * `int heihezi[700];`. Draw_heihezi's walker:
                              * the 28-B (7-int) stride, the layout
                              * {flag@0, x@4, y@8, w@12, h@16, color@20,
                              * name@24} — §38em/§38fH). */
/* AUDIT 2026-12-18: the pen colour slots are loader-bound imports, NOT
 * dead NULL slots — [gp-22480] (0x646F10) = Qt::black, [gp-20928]
 * (0x647520) = Qt::red (global .got entries → dynsym[2480]/[2868]; see
 * vlecanvasview.cpp). The former g_color_ptr/g_color_ptr2 null mirrors
 * are gone, and the drawing family is live. */

            /* 8gBM — @0x648934 (the 200×16 B PICTURE entry
                              * array; the definition is in vlecanvasview.cpp
                              * — `int pic[800];`. The per-entry layout
                              * {QImage*@0, cx@4, cy@8, flag@12} —
                              * free_all_data's `delete (QImage*)pic[i*4]`
                              * proves @0; Draw_pic's walker breaks on
                              * flag == 0). */
extern int adjust_key;       /* 8gBM — @0x7656EC (Draw_pic's highlight gate:
                              * the vendor's `li v1,4000` / bne — == 4000
                              * opens the selection path). */
extern int just_obj_no;      /* 8gBM — @0x7656F4 (the selected-object index —
                              * Draw_pic highlights entry i iff just_obj_no
                              * == i; §38BI's map). */
extern QImage bmp_xianquan0; /* 8gBN — @0x64859C (the dynsym OBJECT — the
                              * 4-B QImage source image; the coil 线圈 0 —
                              * the runtime-loaded family, §38ld's blocker;
                              * the definition is in vlecanvasview.cpp) */
extern QImage bmp_xianquan1; /* 8gBN — @0x6485A0 (the coil source image 1) */
extern QImage bmp_citie0;    /* 8gBN — @0x6485A4 (the magnet 磁铁 source 0) */
extern QImage bmp_citie1;    /* 8gBN — @0x6485A8 (the magnet source image 1) */

VLEDraw::VLEDraw(QObject *parent) : QObject(parent)
{
    /* @0x567d9c (152 B — DECODED 8gBG). THE MACHINE:
     * 1. QObject::QObject(this, 0, 0) — [gp−24272] = QObject::QObject
     *    (QObject*, char const*) (the base — automatic here).
     * 2. VLPainter::VLPainter(this+40) — [gp−21664] = 0x463424 =
     *    _ZN9VLPainterC1Ev. THE +40 MEMBER IS A VLPainter (the thin
     *    QPainter subclass — no vtable, no own members — 8eE).
     * 3. [this] = _ZTV7VLEDraw + 8 — [gp−27656] = 0x644240 = the vtable;
     *    +8 = the Itanium address point (past offset-to-top + typeinfo).
     * THE +36..+39 GAP: the painter lands @+40 (NOT +36) — QPainter's
     * 8-byte alignment forces the +36..+39 pad.
     * **DONE (8gBH)**: the C++ class now carries `char m_pad36[4];
     * VLPainter m_painter; char m_reserved[264 - (int)sizeof(VLPainter)];`
     * → the painter lands @+40 + sizeof(VLEDraw) HELD AT 304 (VERIFIED by
     * the negative-array typedef `vle_draw_sizeof_lock` — the build gate
     * confirms it). This empty body does all three automatically: the
     * QObject base (default = (0,0)), the m_painter member construction,
     * and the vtable store — matching the vendor's C1. */
}

VLEDraw::~VLEDraw()
{
    /* @0x567ecc (144 B — DECODED 8gBG). THE MACHINE:
     * 1. [this] = _ZTV7VLEDraw + 8 — the vtable RESET (the base's vptr
     *    during destruction — [gp−27656]+8).
     * 2. QPainter::~QPainter(this+40) — [gp−21152] = QPainter::~QPainter()
     *    (the +40 VLPainter member's destruction — VLPainter adds nothing,
     *    so ~VLPainter IS ~QPainter).
     * 3. TAIL QObject::~QObject(this) — [gp−21808] = QObject::~QObject()
     *    (the `jr t9` tail — the base destruction).
     * **DONE (8gBH)**: this empty body does all three automatically — the
     * m_painter member destruction (~VLPainter == ~QPainter), the QObject
     * base destruction, the vtable — matching the vendor's D1. */
}

void VLEDraw::redraw(QPixmap& pm)
{
    /* @0x588FE8 (688 B — DECODED 8fu, COMMENT-ONLY: the DRAWING-FAMILY
     * HUB — it calls THIRTEEN Draw_* members + the painter at this+40,
     * all VLEDraw-round territory (the placeholder class has no members
     * yet; the +40 VLPainter is C1's construction target @0x567dd4).
     * THE FULL MACHINE (documented so the VLEDraw round is a pure
     * transcription):
     * 1. THE GUARD: X = [pm+12] (the QPixmapData* — the data member at
     *    pixmap+12, the QPaintDevice base being 12 B); if (!X) return;
     *    if (X[4] == 0) return — X[4] = data->w (QPixmapData :
     *    QShared { ref@0, w@4, h@8 } — qpixmap.h:184-213) — the
     *    isNull() guard (qpixmap.h:234: !data || data->w == 0 — the
     *    paintEvent's check pattern, §38em).
     * 2. painter (this+40 — the VLPainter member): painter.begin(&pm)
     *    (QPainter::begin(QPaintDevice const*)); painter.setFontSize(12);
     *    painter.setPenWidth(1) (the VLPainter methods — 8eE REAL).
     * 3. Draw_pic()
     * 4. LOOP 1 (fact_two_obj — the flag@+8 walker from entry 0, i <
     *    200, flag == 0 breaks): type = flag[-1] (+4); type == 91 →
     *    Draw_xianquan_and_citie(i); type == 92 →
     *    Draw_qiege_and_jinshugan(i); else skip.
     * 5. Draw_two_obj()
     * 6. Draw_ddszkg(); Draw_dcjdq(); Draw_hdbzq(); Draw_3_15vbiao();
     *    Draw_06_3abiao() (five, in this order).
     * 7. LOOP 2 (fact_two_obj AGAIN — s3 reused as the 200 limit):
     *    type == 93 → Draw_JLFDJ(i); type == 94 → Draw_ZLDDJ(i);
     *    type == 95 → Draw_ZLFDJ(i); else skip. (The t9-SHARING trick:
     *    the type-93 fallthrough reaches the shared jalr with t9 =
     *    Draw_JLFDJ still loaded; the 94/95 branches reload t9.)
     * 8. Draw_zhu_shi_s(); drawDianXian(); Draw_heihezi()
     * 9. painter.end() (QPainter::end on this+40).
     * The THIRTEEN Draw_* members + the +40 VLPainter: the VLEDraw
     * round (53 symbols — Draw_baoxiansi et al.) reconstructs the class;
     * redraw lands with it.
     *
     * **IMPLEMENTED (8gBJ)** — the 15 Draw_* members are declared + STUBBED
     * (the bottom-up reconstruction fills them). THE GUARD: pm.isNull()
     * (== the vendor's [pm+12]/[X+4] — !data || data->w == 0 — qpixmap.h:
     * 234). THE fact_two_obj WALKERS: e[2] (+8 — the flag; == 0 breaks),
     * e[1] (+4 — the type); loop 1 = types 91/92, loop 2 = types 93/94/95.
     */
    if (pm.isNull())
        return;
    m_painter.begin(&pm);
    m_painter.setFontSize(12);
    m_painter.setPenWidth(1);
    Draw_pic();
    for (int i = 0; i < 200; i++) {           /* LOOP 1 */
        if (FOBJ(i).flag == 0)                /* +8 */
            break;
        int type = FOBJ(i).type;              /* +4 */
        if (type == 92)
            Draw_qiege_and_jinshugan(i);
        else if (type == 91)
            Draw_xianquan_and_citie(i);
    }
    Draw_two_obj();
    Draw_ddszkg();
    Draw_dcjdq();
    Draw_hdbzq();
    Draw_3_15vbiao();
    Draw_06_3abiao();
    for (int i = 0; i < 200; i++) {           /* LOOP 2 */
        if (FOBJ(i).flag == 0)                /* +8 */
            break;
        int type = FOBJ(i).type;              /* +4 */
        if (type == 93)
            Draw_JLFDJ(i);
        else if (type == 94)
            Draw_ZLDDJ(i);
        else if (type == 95)
            Draw_ZLFDJ(i);
    }
    Draw_zhu_shi_s();
    drawDianXian();
    Draw_heihezi();
    m_painter.end();
}

void VLEDraw::redrawFunGraph(QPixmap& pm)
{
    /* @0x56EBC0 (200 B — DECODED + IMPLEMENTED, round 8gBL). The fun_graph
     * (函数图象 — function-graph) canvas redraw — the SECOND public entry
     * (VLECanvasView calls it beside redraw(); the mouseMove fun_graph-drag
     * target, 8gC). A SMALL MIRROR of redraw(): the same guard + the same
     * painter setup — but the ONLY Draw_* member it calls is Draw_zhu_shi_s
     * (the annotation walk — no meters, no objects). THE MACHINE:
     *   1. THE GUARD: X = [pm+12] (the QPixmapData* — data @+12, the
     *      QPaintDevice base being 12 B); if (!X) return; w = [X+4]
     *      (data->w — QPixmapData : QShared {ref@0, w@4, h@8}); if (w == 0)
     *      return — == pm.isNull() (qpixmap.h:234: !data || data->w == 0)
     *      — THE SAME guard as redraw() (8gBJ).
     *   2. s1 = this; s0 = this+40 (the m_painter member).
     *   3. painter.begin(pm) — [gp−25288] = QPainter::begin(QPaintDevice
     *      const*); a1 = pm UNCHANGED from the arg register (the vendor
     *      passes the pixmap itself — the same call shape as redraw()'s
     *      m_painter.begin(&pm)).
     *   4. painter.setFontSize(12) — [gp−31640] = 0x463650 = VLPainter::
     *      setFontSize (8eE REAL); a1 = 12 set in the jalr's delay slot.
     *   5. painter.setPenWidth(1) — [gp−28248] = 0x463124 = VLPainter::
     *      setPenWidth (8eE REAL); a1 = 1 ditto.
     *   6. Draw_zhu_shi_s() — [gp−28312] = 0x56EABC (260 B — the 8gBJ STUB
     *      for now; the note-array walker + drawZhuShi land in a later
     *      round); a0 = this (s1) set in the delay slot.
     *   7. THE TAIL painter.end() — [gp−32136] = QPainter::end(); the
     *      vendor makes it a TRUE tail call (the epilogue — ra/s1/s0 — runs
     *      BEFORE `jr t9`; sp restores in the delay slot); here simply the
     *      final statement. */
    if (pm.isNull())
        return;
    m_painter.begin(&pm);
    m_painter.setFontSize(12);
    m_painter.setPenWidth(1);
    Draw_zhu_shi_s();
    m_painter.end();
}

/* The VLEDraw TU's file statics, built by the vendor's static initializer
 * (0x56FF44): the nk2public picture directory (every NK2 TU has its own
 * copy; unused here) and the motors' brush-lead colours. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x6495B4 */
static QColor s_lightRed(250, 100, 100);    /* 0x6495B8 */
static QColor s_lightBlue(120, 120, 250);   /* 0x6495C0 */
static clock_t s_qiegeTime[200];         /* 0x6495C8 — Draw_qiege_and_jinshugan's
                                          * last rod step per object (clock()) */
extern QImage *bmp_fact_two_obj[];   /* vlecanvasview.cpp — 200 QImage* */
extern int need_redo;            /* vlecanvasview.cpp */
extern QImage objmap;            /* vlecanvasview.cpp @0x6484D0 */

/* Draw_yinchuxian — @0x55D2F8. Type 83, 引出线 (lead): the bitmap, and
 * the red selection frame if it is selected as type 1 or type 83
 * (vendor: both keys are tested). Notes 16 §89. */
void VLEDraw::Draw_yinchuxian(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[k * 2 + 32],
                        FOBJ(i).y - FOBJ(i).pal[k * 2 + 33],
                        *bmp_fact_two_obj[i]);
    if (adjust_key == 1 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y - FOBJ(i).pal[k * 2 + 33],
                            FOBJ(i).x + FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y + FOBJ(i).pal[k * 2 + 33]);
    }
    if (adjust_key == 83 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y - FOBJ(i).pal[k * 2 + 33],
                            FOBJ(i).x + FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y + FOBJ(i).pal[k * 2 + 33]);
    }
}

/* Draw_erjiguan — @0x55DD30. Type 82, 二极管 (diode). The conduction
 * state (+16) follows the sign of the current (+304): it becomes 1 when
 * the current goes negative and 0 again (with need_redo = 1) when it is
 * back to >= 0; each change emits doing(). Then the bitmap, 1 px lower
 * than usual, and the selection frame (type 82). Notes 16 §89. */
void VLEDraw::Draw_erjiguan(int i)
{
    if (FOBJ(i).d304 < 0.0) {
        if (FOBJ(i).w16 == 0) {
            FOBJ(i).w16 = 1;
            emit doing();
        }
    } else if (FOBJ(i).w16 == 1) {
        need_redo = 1;
        FOBJ(i).w16 = 0;
        emit doing();
    }
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[k * 2 + 32],
                        FOBJ(i).y - FOBJ(i).pal[k * 2 + 33] + 1,
                        *bmp_fact_two_obj[i]);
    if (adjust_key == 82 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y - FOBJ(i).pal[k * 2 + 33],
                            FOBJ(i).x + FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y + FOBJ(i).pal[k * 2 + 33]);
    }
}

/* Draw_wenduji — @0x55D978. Type 85, 温度计 (thermometer): a black
 * column 7 px wide from y + d264 + 1 down, 46 - d264 high, starting
 * 10 px left of x; then the bitmap (1 px lower) and the selection frame
 * (type 85). The painter's brush is restored after the column.
 * Notes 16 §89. */
void VLEDraw::Draw_wenduji(int i)
{
    QBrush old = m_painter.brush();
    int top = (int)((double)FOBJ(i).y + FOBJ(i).d264 + 1.0);
    int h = (int)(46.0 - FOBJ(i).d264);
    QRect r(FOBJ(i).x - 10, top, 7, h);
    m_painter.setBrush(QBrush(Qt::black, Qt::SolidPattern));
    m_painter.setPen(Qt::black);
    m_painter.drawRect(r);
    m_painter.setBrush(old);
    int k;
    k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[k * 2 + 32],
                        FOBJ(i).y - FOBJ(i).pal[k * 2 + 33] + 1,
                        *bmp_fact_two_obj[i]);
    if (adjust_key == 85 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y - FOBJ(i).pal[k * 2 + 33],
                            FOBJ(i).x + FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y + FOBJ(i).pal[k * 2 + 33]);
    }
}

/* Draw_baoxiansi_sign — @0x55DF58. The fuse's sign view, drawn on a
 * QPixmap the size of bmp_baoxiansi1 and stored as the record's picture
 * (with an alpha buffer): a 22x6 box around the centre (pal[34], pal[35])
 * with 5 px leads, terminal ticks at pal[0]/pal[16], and the wire
 * through it, with a 6 px gap when blown. Notes 16 §89; checked against
 * the disassembly only. */
extern QImage bmp_baoxiansi1;     /* vlecanvasview.cpp — blown */
void VLEDraw::Draw_baoxiansi_sign(int i, long blown)
{
    QPixmap pm(bmp_baoxiansi1.size());
    pm.fill(Qt::transparent);
    VLPainter p(&pm);
    p.setPen(Qt::black);
    p.setBrush(Qt::NoBrush);
    p.Rectangle(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35] - 3,
                FOBJ(i).pal[34] + 11, FOBJ(i).pal[35] + 3);
    p.moveTo(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35]);
    p.lineTo(FOBJ(i).pal[34] - 16, FOBJ(i).pal[35]);
    p.moveTo(FOBJ(i).pal[34] + 11, FOBJ(i).pal[35]);
    p.lineTo(FOBJ(i).pal[34] + 16, FOBJ(i).pal[35]);
    p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
    p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
    p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
    p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
    p.moveTo(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35]);
    if (blown) {
        p.lineTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35]);
    }
    p.lineTo(FOBJ(i).pal[34] + 11, FOBJ(i).pal[35]);
    p.end();
    *bmp_fact_two_obj[i] = pm.toImage().convertToFormat(QImage::Format_ARGB32);
    }

/* Draw_dddzkg_sign — @0x55E2D8. The switch's sign view, drawn on a
 * QPixmap the size of the record's picture and stored back (with an
 * alpha buffer): the blade from (pal[34] - 9, pal[35] + 4) to
 * (+8, -7) (raised) when the flag is set, otherwise (+8, +4) (flat);
 * two 4x4 contacts, the leads and the terminal ticks. Draw_dddzkg passes
 * +16 == 1, the state that also selects bmp_ddkg0. The parameter name is
 * ours.
 * Notes 16 §89; checked against the disassembly only. */
void VLEDraw::Draw_dddzkg_sign(int i, bool raised)
{
    QPixmap pm((bmp_fact_two_obj[i])->size());
    pm.fill(Qt::transparent);
    VLPainter p(&pm);
    p.setPen(Qt::black);
    p.setBrush(Qt::NoBrush);
    p.moveTo(FOBJ(i).pal[34] - 9, FOBJ(i).pal[35] + 4);
    if (raised)
        p.lineTo(FOBJ(i).pal[34] + 8, FOBJ(i).pal[35] - 7);
    else
        p.lineTo(FOBJ(i).pal[34] + 8, FOBJ(i).pal[35] + 4);
    int cy = FOBJ(i).pal[35] + 4;
    p.drawEllipse(FOBJ(i).pal[34] - 11, cy, 4, 4);
    p.drawEllipse(FOBJ(i).pal[34] + 7, cy, 4, 4);
    p.moveTo(FOBJ(i).pal[34] + 11, FOBJ(i).pal[35] + 7);
    p.lineTo(FOBJ(i).pal[34] + 20, FOBJ(i).pal[35] + 7);
    p.moveTo(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35] + 7);
    p.lineTo(FOBJ(i).pal[34] - 20, FOBJ(i).pal[35] + 7);
    p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 5);
    p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 9);
    p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 5);
    p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 9);
    p.end();
    *bmp_fact_two_obj[i] = pm.toImage().convertToFormat(QImage::Format_ARGB32);
    }

/* Draw_dddzkg — @0x55E6D8. Type 7, 单刀单掷开关 (switch): the picture
 * is reset to bmp_ddkg0 (+16 == 1) or bmp_ddkg1 (which of these is
 * "closed" has not been checked against the bitmaps), the sign view is
 * drawn on it in show_sign mode, then it is rotated for
 * the state; then drawn (1 px lower) with the selection frame (type 7).
 * Notes 16 §89. */
extern int show_sign;            /* vlecanvasview.cpp @0x7656E4 */
extern QImage bmp_ddkg0;         /* vlecanvasview.cpp @0x648538 */
extern QImage bmp_ddkg1;         /* vlecanvasview.cpp @0x64853C */
void makeFactImageTurn2(int i, bool b);   /* vlecanvasview.cpp */
void VLEDraw::Draw_dddzkg(int i)
{
    if (FOBJ(i).w16 == 1)
        *bmp_fact_two_obj[i] = bmp_ddkg0.copy();
    else
        *bmp_fact_two_obj[i] = bmp_ddkg1.copy();
    if (show_sign == 1)
        Draw_dddzkg_sign(i, FOBJ(i).w16 == 1);
    makeFactImageTurn2(i, 0);
    int k;
    k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[k * 2 + 32],
                        FOBJ(i).y - FOBJ(i).pal[k * 2 + 33] + 1,
                        *bmp_fact_two_obj[i]);
    if (adjust_key == 7 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y - FOBJ(i).pal[k * 2 + 33],
                            FOBJ(i).x + FOBJ(i).pal[k * 2 + 32],
                            FOBJ(i).y + FOBJ(i).pal[k * 2 + 33]);
    }
}

/* Draw_wanyongbiao — @0x55E9FC (3132 B). Type 54, 万用表 (multimeter).
 * The bitmap, then the range knob: a dark-red (100,0,0) triangle whose
 * tip points at 2π·d256/8 (36 px radius, scaled 156/311 and 160/320).
 * The range (int)(d256 + 0.5) selects the reading v:
 *   0/1/2: current d304 × 148, × 14.8, / 0.1;
 *   3/4/5: voltage (d288 - d296) / 10, / 50, / 250;
 *   7: d304 × 1480; each × 90.
 * Range 6 and out-of-range values leave v unset (vendor bug, kept).
 * The red needle sits at 135 - v degrees, clamped to 40..140, from
 * (x + (60/tan - 12)·156/311, y - 14) to (x + 90·cos·156/311 - 6,
 * y - 90·sin + 16). Selection key 54. Notes 16 §90; checked against the
 * disassembly only. */
void VLEDraw::Draw_wanyongbiao(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                        *bmp_fact_two_obj[i]);
    m_painter.setPen(QPen(QColor(100, 0, 0), 1, Qt::SolidLine));
    double a = FOBJ(i).d256 * 2 * 3.141592653589793 / 8;
    int x1 = (int)(FOBJ(i).x + (cos(a + 1.5707963267948966 + 3.141592653589793) * 36 - 14) * 156 / 311);
    int y1 = (int)(FOBJ(i).y + (sin(a + 1.5707963267948966 + 3.141592653589793) * 36 + 70) * 160 / 320);
    int x2 = (int)(FOBJ(i).x + (cos(a + 0.2 + 1.5707963267948966) * 36 - 14) * 156 / 311);
    int y2 = (int)(FOBJ(i).y + (sin(a + 0.2 + 1.5707963267948966) * 36 + 70) * 160 / 320);
    int x3 = (int)(FOBJ(i).x + (cos(a - 0.2 + 1.5707963267948966) * 36 - 14) * 156 / 311);
    int y3 = (int)(FOBJ(i).y + (sin(a - 0.2 + 1.5707963267948966) * 36 + 70) * 160 / 320);
    m_painter.moveTo(x1, y1);
    m_painter.lineTo(x2, y2);
    m_painter.moveTo(x1, y1);
    m_painter.lineTo(x3, y3);
    m_painter.moveTo(x2, y2);
    m_painter.lineTo(x3, y3);
    float v;     /* vendor: left unset for range 6 and out-of-range knobs */
    switch ((int)(FOBJ(i).d256 + 0.5)) {
    case 0: v = FOBJ(i).d304 * 148.0 * 90.0; break;
    case 1: v = FOBJ(i).d304 * 14.8 * 90.0; break;
    case 2: v = FOBJ(i).d304 / 0.1 * 90.0; break;
    case 3: v = (FOBJ(i).d288 - FOBJ(i).d296) / 10.0 * 90.0; break;
    case 4: v = (FOBJ(i).d288 - FOBJ(i).d296) / 50.0 * 90.0; break;
    case 5: v = (FOBJ(i).d288 - FOBJ(i).d296) / 250.0 * 90.0; break;
    case 7: v = FOBJ(i).d304 * 1480.0 * 90.0; break;
    }
    m_painter.setPenWidth(1);
    float ang = 135 - v;
    double rad;
    if (ang > 140)
        rad = 2.443460952792061;        /* 140 degrees */
    else if (ang < 40)
        rad = 0.6981317007977318;       /* 40 degrees */
    else
        rad = ang * 3.141592653589793 / 180.0;
    int dx = (int)(cos(rad) * 180 * 156 / 311);
    int dy = (int)(sin(rad) * 180 * 160 / 320);
    m_painter.setPen(Qt::red);
    m_painter.moveTo((int)(FOBJ(i).x + (60 / tan(rad) - 12) * 156 / 311), FOBJ(i).y - 14);
    m_painter.lineTo(dx + FOBJ(i).x - 6, FOBJ(i).y - dy + 16);
    if (adjust_key == 54 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* The motors draw each coil's first segment through this helper (the
 * vendor evaluates both points as doubles before the moveTo call, and
 * converts the second one after it). */
static inline void line2(VLPainter& p, double x1, double y1, double x2, double y2)
{
    p.moveTo((int)x1, (int)y1);
    p.lineTo((int)x2, (int)y2);
}

extern QImage bmp_djctn;          /* vlecanvasview.cpp */
extern QImage bmp_djcts;
/* Draw_JLFDJ — @0x55F7A4 (12044 B). Type 93, 交流发电机 (AC generator).
 * The angle d256 advances by the speed d272 / 20 per redraw and wraps
 * at 2*pi. Drawn: the stator bitmap bmp_djctn, a dash-dot line, the
 * brush leads, the terminal dots (normal view), the coil's front half
 * (red, thick then thin) and back half (blue), the front slip ring
 * before or after the back half depending on d256 < pi (so it is hidden
 * behind the coil for half a turn), the back slip ring and the magnet
 * bitmap bmp_djcts. With the show flag (+12), each half gets a black
 * arrow along the coil whose length is t = d240 / max(|d264 * d272 / 10|,
 * 1e-8), pointing one way for d240 > 1e-8 and the other for < -1e-8.
 * Selection key 93. Constants as in Draw_ZLDDJ (design points scaled by
 * 0.5; some folded doubles written as such). Notes 16 §90; checked
 * against the disassembly only. */
void VLEDraw::Draw_JLFDJ(int i)
{
    FOBJ(i).d256 += FOBJ(i).d272 / 20;
    if (FOBJ(i).d256 >= 6.283185307179586)
        FOBJ(i).d256 = 0;
    float c1 = cos(FOBJ(i).d256);
    float s1 = sin(FOBJ(i).d256);
    float c2 = cos(FOBJ(i).d256 - 3.141592653589793);
    float s2 = sin(FOBJ(i).d256 - 3.141592653589793);
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k], bmp_djctn);
    m_painter.setPen(QPen(Qt::black, 1, Qt::DashDotLine));
    m_painter.setBrush(Qt::white);
    m_painter.moveTo(FOBJ(i).x - 44, FOBJ(i).y + 54);
    m_painter.lineTo((int)(FOBJ(i).x + 16.5), (int)(FOBJ(i).y - 20.25));
    /* the brushes' leads: light red to the front ring, light blue to the back one */
    m_painter.setPen(QPen(s_lightRed, 2, Qt::SolidLine));
    m_painter.moveTo((int)(FOBJ(i).x - 21.200000000000003), (int)(FOBJ(i).y + 29.700000000000003));
    m_painter.lineTo((int)(FOBJ(i).x - 17.200000000000003), (int)(FOBJ(i).y + 33.7));
    m_painter.lineTo((int)(FOBJ(i).x + 3.799999999999997), (int)(FOBJ(i).y + 33.7));
    m_painter.setPen(QPen(s_lightBlue, 2, Qt::SolidLine));
    m_painter.moveTo((int)(FOBJ(i).x - 30.700000000000003), (int)(FOBJ(i).y + 43.2));
    m_painter.lineTo((int)(FOBJ(i).x - 26.700000000000003), (int)(FOBJ(i).y + 47.2));
    m_painter.lineTo((int)(FOBJ(i).x - 5.700000000000003), (int)(FOBJ(i).y + 47.2));
    if (show_sign == 0) {
        QPen pen = m_painter.pen();
        QBrush brush = m_painter.brush();
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::yellow);
        m_painter.setPenWidth(1);
        k = i * 39 + FOBJ(i).flag - 1;
        m_painter.Ellipse(FOBJ(i).x + FTO_I[k * 2 + 10] - 3, FOBJ(i).y + FTO_I[k * 2 + 11] - 3,
                          FOBJ(i).x + FTO_I[k * 2 + 10] + 3, FOBJ(i).y + FTO_I[k * 2 + 11] + 3);
        m_painter.Ellipse(FOBJ(i).x + FTO_I[k * 2 + 26] - 3, FOBJ(i).y + FTO_I[k * 2 + 27] - 3,
                          FOBJ(i).x + FTO_I[k * 2 + 26] + 3, FOBJ(i).y + FTO_I[k * 2 + 27] + 3);
        m_painter.setPen(pen);
        m_painter.setBrush(brush);
    }
    /* the coil's front half, red, with the EMF arrow when shown */
    m_painter.setPen(QPen(QColor(200, 50, 50), 3, Qt::SolidLine));
    line2(m_painter, FOBJ(i).x + (c1 * 6 - 48.400000000000006) * 0.5, FOBJ(i).y + (s1 * 6 + 59.400000000000006) * 0.5,
          FOBJ(i).x + (c1 * 6 - 17.6) * 0.5, FOBJ(i).y + (s1 * 6 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    m_painter.setPen(QColor(250, 150, 150));
    m_painter.setPenWidth(1);
    line2(m_painter, FOBJ(i).x + (c1 * 6 - 48.400000000000006) * 0.5, FOBJ(i).y + (s1 * 6 + 59.400000000000006) * 0.5,
          FOBJ(i).x + (c1 * 6 - 17.6) * 0.5, FOBJ(i).y + (s1 * 6 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    if (FOBJ(i).show == 1) {
        m_painter.setPen(Qt::black);
        m_painter.setPenWidth(2);
        double w = fabs(FOBJ(i).d264 * FOBJ(i).d272 / 10);
        float m = w;
        if (m < 1e-08)
            m = 1e-08;
        float t = FOBJ(i).d240 / m;
        if (FOBJ(i).d240 > 1e-08) {
            m_painter.moveTo((int)(FOBJ(i).x + (c1 * 40 - 16.5) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 16.5 + t * 31.9) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 16.5 + t * 31.9 - 10) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25 + t * -39.15 + 6) * 0.5));
            m_painter.moveTo((int)(FOBJ(i).x + (c1 * 40 - 16.5 + t * 31.9) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 16.5 + t * 31.9 - 4) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25 + t * -39.15 + 11) * 0.5));
        }
        if (FOBJ(i).d240 < -1e-08) {
            m_painter.moveTo((int)(FOBJ(i).x + (c1 * 40 + 16.5) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 16.5 + t * 31.9) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 16.5 + t * 31.9 + 10) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25 + t * -39.15 - 6) * 0.5));
            m_painter.moveTo((int)(FOBJ(i).x + (c1 * 40 + 16.5 + t * 31.9) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 16.5 + t * 31.9 + 4) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25 + t * -39.15 - 11) * 0.5));
        }
    }
    /* the front slip ring: drawn before the back half while d256 < pi */
    if (FOBJ(i).d256 < 3.141592653589793) {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(QBrush(QColor(250, 100, 100), Qt::SolidPattern));
        m_painter.Ellipse((int)(FOBJ(i).x - 27.200000000000003), (int)(FOBJ(i).y + 26.700000000000003),
                          (int)(FOBJ(i).x - 21.200000000000003), (int)(FOBJ(i).y + 32.7));
    }
    /* the back half, blue */
    m_painter.setPen(QPen(QColor(50, 50, 180), 3, Qt::SolidLine));
    line2(m_painter, FOBJ(i).x + (c1 * -9 - 70.4) * 0.5, FOBJ(i).y + (s1 * -9 + 86.4) * 0.5,
          FOBJ(i).x + (c1 * -9 - 17.6) * 0.5, FOBJ(i).y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    m_painter.setPen(QColor(170, 170, 250));
    m_painter.setPenWidth(1);
    line2(m_painter, FOBJ(i).x + (c1 * -9 - 70.4) * 0.5, FOBJ(i).y + (s1 * -9 + 86.4) * 0.5,
          FOBJ(i).x + (c1 * -9 - 17.6) * 0.5, FOBJ(i).y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    if (FOBJ(i).show == 1) {
        m_painter.setPen(Qt::black);
        m_painter.setPenWidth(2);
        double w = fabs(FOBJ(i).d264 * FOBJ(i).d272 / 10);
        float m = w;
        if (m < 1e-08)
            m = 1e-08;
        float t = FOBJ(i).d240 / m;
        if (FOBJ(i).d240 > 1e-08) {
            m_painter.moveTo((int)(FOBJ(i).x + (c2 * 40 + 16.5) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 + 16.5 + t * -31.9) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 + 16.5 + t * -31.9 + 10) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25 + t * 39.15 - 6) * 0.5));
            m_painter.moveTo((int)(FOBJ(i).x + (c2 * 40 + 16.5 + t * -31.9) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 + 16.5 + t * -31.9 + 4) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25 + t * 39.15 - 11) * 0.5));
        }
        if (FOBJ(i).d240 < -1e-08) {
            m_painter.moveTo((int)(FOBJ(i).x + (c2 * 40 - 16.5) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 - 16.5 + t * -31.9) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 - 16.5 + t * -31.9 - 10) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25 + t * 39.15 + 6) * 0.5));
            m_painter.moveTo((int)(FOBJ(i).x + (c2 * 40 - 16.5 + t * -31.9) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 - 16.5 + t * -31.9 - 4) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25 + t * 39.15 + 11) * 0.5));
        }
    }
    if (FOBJ(i).d256 >= 3.141592653589793) {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(QBrush(QColor(250, 100, 100), Qt::SolidPattern));
        m_painter.Ellipse((int)(FOBJ(i).x - 27.200000000000003), (int)(FOBJ(i).y + 26.700000000000003),
                          (int)(FOBJ(i).x - 21.200000000000003), (int)(FOBJ(i).y + 32.7));
    }
    /* the back slip ring */
    m_painter.setPen(Qt::black);
    m_painter.setPenWidth(1);
    m_painter.setBrush(QColor(120, 120, 250));
    m_painter.Ellipse((int)(FOBJ(i).x - 39.7), (int)(FOBJ(i).y + 38.7),
                      (int)(FOBJ(i).x - 30.700000000000003), (int)(FOBJ(i).y + 47.7));
    k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x + 9, FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1, bmp_djcts);
    if (adjust_key == 93 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_ddszkg — @0x5626B0 (1924 B). The 单刀双掷开关 (SPDT switch)
 * records in fact_ddszkg (50 × 104 B; p walks the +12 flag, so p[-2]/
 * p[-1] are x/y and p[2] the position 0/1/2). Normal view: bmp_shdkg0/1/2
 * at (x - 26, y - 17). Sign view: the blade from (x - 1, y + 3) to the
 * position's contact, three contacts, leads and ticks (the vendor draws
 * the left lead twice). Then the selection frame (adjust_key 71) and,
 * outside show_sign mode, the three terminal dots (+28/+32, +40/+44,
 * +60/+64) with the pen and brush restored. Notes 16 §89; checked
 * against the disassembly only. */
extern QImage bmp_shdkg0;         /* vlecanvasview.cpp */
extern QImage bmp_shdkg1;
extern QImage bmp_shdkg2;
void VLEDraw::Draw_ddszkg()
{
    int* p = &fact_ddszkg[3];
    for (int i = 0; i < 50; i++, p += 26) {
        if (*p == 0)
            return;
        switch (p[2]) {
        case 0:
            if (show_sign == 0) {
                m_painter.drawImage(p[-2] - 26, p[-1] - 17, bmp_shdkg0);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.moveTo(p[-2] - 1, p[-1] + 3);
                m_painter.lineTo(p[-2] + 13, p[-1] - 8);
                m_painter.Ellipse(p[-2] - 14, p[-1] + 3, p[-2] - 18, p[-1] + 7);
                m_painter.Ellipse(p[-2] - 2, p[-1] + 3, p[-2] + 2, p[-1] + 7);
                m_painter.Ellipse(p[-2] + 14, p[-1] + 3, p[-2] + 18, p[-1] + 7);
                m_painter.moveTo(p[-2] + 18, p[-1] + 4);
                m_painter.lineTo(p[-2] + 26, p[-1] + 4);
                m_painter.moveTo(p[-2] - 18, p[-1] + 4);
                m_painter.lineTo(p[-2] - 26, p[-1] + 4);
                m_painter.moveTo(p[-2] - 18, p[-1] + 4);
                m_painter.lineTo(p[-2] - 26, p[-1] + 4);
                m_painter.moveTo(p[-2], p[-1] + 6);
                m_painter.lineTo(p[-2], p[-1] + 16);
                m_painter.moveTo(p[-2] - 23, p[-1] + 5);
                m_painter.lineTo(p[-2] - 23, p[-1] + 3);
                m_painter.moveTo(p[-2] + 23, p[-1] + 5);
                m_painter.lineTo(p[-2] + 23, p[-1] + 3);
                m_painter.moveTo(p[-2] + 2, p[-1] + 13);
                m_painter.lineTo(p[-2] - 2, p[-1] + 13);
            }
            break;
        case 1:
            if (show_sign == 0) {
                m_painter.drawImage(p[-2] - 26, p[-1] - 17, bmp_shdkg1);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.moveTo(p[-2] - 1, p[-1] + 3);
                m_painter.lineTo(p[-2] - 16, p[-1] + 3);
                m_painter.Ellipse(p[-2] - 14, p[-1] + 3, p[-2] - 18, p[-1] + 7);
                m_painter.Ellipse(p[-2] - 2, p[-1] + 3, p[-2] + 2, p[-1] + 7);
                m_painter.Ellipse(p[-2] + 14, p[-1] + 3, p[-2] + 18, p[-1] + 7);
                m_painter.moveTo(p[-2] + 18, p[-1] + 4);
                m_painter.lineTo(p[-2] + 26, p[-1] + 4);
                m_painter.moveTo(p[-2] - 18, p[-1] + 4);
                m_painter.lineTo(p[-2] - 26, p[-1] + 4);
                m_painter.moveTo(p[-2] - 18, p[-1] + 4);
                m_painter.lineTo(p[-2] - 26, p[-1] + 4);
                m_painter.moveTo(p[-2], p[-1] + 6);
                m_painter.lineTo(p[-2], p[-1] + 16);
                m_painter.moveTo(p[-2] - 23, p[-1] + 5);
                m_painter.lineTo(p[-2] - 23, p[-1] + 3);
                m_painter.moveTo(p[-2] + 23, p[-1] + 5);
                m_painter.lineTo(p[-2] + 23, p[-1] + 3);
                m_painter.moveTo(p[-2] + 2, p[-1] + 13);
                m_painter.lineTo(p[-2] - 2, p[-1] + 13);
            }
            break;
        case 2:
            if (show_sign == 0) {
                m_painter.drawImage(p[-2] - 26, p[-1] - 17, bmp_shdkg2);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.moveTo(p[-2] - 1, p[-1] + 3);
                m_painter.lineTo(p[-2] + 16, p[-1] + 3);
                m_painter.Ellipse(p[-2] - 14, p[-1] + 3, p[-2] - 18, p[-1] + 7);
                m_painter.Ellipse(p[-2] - 2, p[-1] + 3, p[-2] + 2, p[-1] + 7);
                m_painter.Ellipse(p[-2] + 14, p[-1] + 3, p[-2] + 18, p[-1] + 7);
                m_painter.moveTo(p[-2] + 18, p[-1] + 4);
                m_painter.lineTo(p[-2] + 26, p[-1] + 4);
                m_painter.moveTo(p[-2] - 18, p[-1] + 4);
                m_painter.lineTo(p[-2] - 26, p[-1] + 4);
                m_painter.moveTo(p[-2] - 18, p[-1] + 4);
                m_painter.lineTo(p[-2] - 26, p[-1] + 4);
                m_painter.moveTo(p[-2], p[-1] + 6);
                m_painter.lineTo(p[-2], p[-1] + 16);
                m_painter.moveTo(p[-2] - 23, p[-1] + 5);
                m_painter.lineTo(p[-2] - 23, p[-1] + 3);
                m_painter.moveTo(p[-2] + 23, p[-1] + 5);
                m_painter.lineTo(p[-2] + 23, p[-1] + 3);
                m_painter.moveTo(p[-2] + 2, p[-1] + 13);
                m_painter.lineTo(p[-2] - 2, p[-1] + 13);
            }
            break;
        }
        if (adjust_key == 71 && i == just_obj_no) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            m_painter.Rectangle(p[-2] - 26, p[-1] - 17, p[-2] + 26, p[-1] + 17);
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.Ellipse(p[-2] + p[4] - 3, p[-1] + p[5] - 3,
                              p[-2] + p[4] + 3, p[-1] + p[5] + 3);
            m_painter.Ellipse(p[-2] + p[7] - 3, p[-1] + p[8] - 3,
                              p[-2] + p[7] + 3, p[-1] + p[8] + 3);
            m_painter.Ellipse(p[-2] + p[12] - 3, p[-1] + p[13] - 3,
                              p[-2] + p[12] + 3, p[-1] + p[13] + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}

/* Draw_ZLFDJ — @0x562E34 (12168 B). Type 95, 直流发电机 (DC generator).
 * Draw_ZLDDJ's picture (stator, brush leads, coil halves, commutator,
 * magnet) turning with the speed d272 (d256 += d272 / 20, wrapping at
 * 2*pi), plus Draw_JLFDJ's arrows with the show flag. Here the arrow
 * length is t = e / max(|d264 * d272 / 10|, 1e-8) with the EMF
 * e = sin(d256 - pi/2) * d264 * d272 / 10, so the arrows grow and shrink
 * over each turn and flip with the sign of e. Selection key 95.
 * Notes 16 §90; checked against the disassembly only. */
void VLEDraw::Draw_ZLFDJ(int i)
{
    FOBJ(i).d256 += FOBJ(i).d272 / 20;
    if (FOBJ(i).d256 >= 6.283185307179586)
        FOBJ(i).d256 = 0;
    float c1 = cos(FOBJ(i).d256);
    float s1 = sin(FOBJ(i).d256);
    float c2 = cos(FOBJ(i).d256 - 3.141592653589793);
    float s2 = sin(FOBJ(i).d256 - 3.141592653589793);
    float c3 = cos(FOBJ(i).d256 + 1.5707963267948966);
    float s3 = sin(FOBJ(i).d256 + 1.5707963267948966);
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k], bmp_djctn);
    m_painter.setPen(QPen(Qt::black, 1, Qt::DashDotLine));
    m_painter.setBrush(Qt::white);
    m_painter.moveTo(FOBJ(i).x - 44, FOBJ(i).y + 54);
    m_painter.lineTo((int)(FOBJ(i).x + 16.5), (int)(FOBJ(i).y - 20.25));
    m_painter.setPen(QPen(s_lightRed, 2, Qt::SolidLine));
    m_painter.moveTo((int)(FOBJ(i).x - 23.4), (int)(FOBJ(i).y + 32.4));
    m_painter.lineTo((int)(FOBJ(i).x - 19.4), (int)(FOBJ(i).y + 36.4));
    m_painter.lineTo((int)(FOBJ(i).x + 1.6000000000000014), (int)(FOBJ(i).y + 36.4));
    m_painter.setPen(QPen(s_lightBlue, 2, Qt::SolidLine));
    m_painter.moveTo((int)(FOBJ(i).x - 29.4), (int)(FOBJ(i).y + 32.4));
    m_painter.lineTo((int)(FOBJ(i).x - 33.4), (int)(FOBJ(i).y + 36.4));
    m_painter.lineTo((int)(FOBJ(i).x - 33.4), (int)(FOBJ(i).y + 47.2));
    m_painter.lineTo((int)(FOBJ(i).x - 26.700000000000003), (int)(FOBJ(i).y + 47.2));
    m_painter.lineTo((int)(FOBJ(i).x - 5.700000000000003), (int)(FOBJ(i).y + 47.2));
    if (show_sign == 0) {
        QPen pen = m_painter.pen();
        QBrush brush = m_painter.brush();
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::yellow);
        m_painter.setPenWidth(1);
        k = i * 39 + FOBJ(i).flag - 1;
        m_painter.Ellipse(FOBJ(i).x + FTO_I[k * 2 + 10] - 3, FOBJ(i).y + FTO_I[k * 2 + 11] - 3,
                          FOBJ(i).x + FTO_I[k * 2 + 10] + 3, FOBJ(i).y + FTO_I[k * 2 + 11] + 3);
        m_painter.Ellipse(FOBJ(i).x + FTO_I[k * 2 + 26] - 3, FOBJ(i).y + FTO_I[k * 2 + 27] - 3,
                          FOBJ(i).x + FTO_I[k * 2 + 26] + 3, FOBJ(i).y + FTO_I[k * 2 + 27] + 3);
        m_painter.setPen(pen);
        m_painter.setBrush(brush);
    }
    m_painter.setPen(QPen(QColor(200, 50, 50), 3, Qt::SolidLine));
    line2(m_painter, FOBJ(i).x + (c1 * 9 - 52.8) * 0.5, FOBJ(i).y + (s1 * 9 + 64.8) * 0.5,
          FOBJ(i).x + (c1 * 9 - 17.6) * 0.5, FOBJ(i).y + (s1 * 9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    m_painter.setPen(QColor(250, 150, 150));
    m_painter.setPenWidth(1);
    line2(m_painter, FOBJ(i).x + (c1 * 9 - 52.8) * 0.5, FOBJ(i).y + (s1 * 9 + 64.8) * 0.5,
          FOBJ(i).x + (c1 * 9 - 17.6) * 0.5, FOBJ(i).y + (s1 * 9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    if (FOBJ(i).show == 1) {
        m_painter.setPen(Qt::black);
        m_painter.setPenWidth(2);
        double w = fabs(FOBJ(i).d264 * FOBJ(i).d272 / 10);
        float m = w;
        if (m < 1e-08)
            m = 1e-08;
        float e = sin(FOBJ(i).d256 - 1.5707963267948966) * FOBJ(i).d264 * FOBJ(i).d272 / 10;
        float t = e / m;
        if (e > 1e-08) {
            m_painter.moveTo((int)(FOBJ(i).x + (c1 * 40 - 16.5) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 16.5 + t * 31.9) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 16.5 + t * 31.9 - 10) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25 + t * -39.15 + 6) * 0.5));
            m_painter.moveTo((int)(FOBJ(i).x + (c1 * 40 - 16.5 + t * 31.9) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 16.5 + t * 31.9 - 4) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 20.25 + t * -39.15 + 11) * 0.5));
        }
        if (e < -1e-08) {
            m_painter.moveTo((int)(FOBJ(i).x + (c1 * 40 + 16.5) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 16.5 + t * 31.9) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 16.5 + t * 31.9 + 10) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25 + t * -39.15 - 6) * 0.5));
            m_painter.moveTo((int)(FOBJ(i).x + (c1 * 40 + 16.5 + t * 31.9) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25 + t * -39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 16.5 + t * 31.9 + 4) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 20.25 + t * -39.15 - 11) * 0.5));
        }
    }
    m_painter.setPen(QPen(QColor(50, 50, 180), 3, Qt::SolidLine));
    line2(m_painter, FOBJ(i).x + (c1 * -9 - 52.8) * 0.5, FOBJ(i).y + (s1 * -9 + 64.8) * 0.5,
          FOBJ(i).x + (c1 * -9 - 17.6) * 0.5, FOBJ(i).y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    m_painter.setPen(QColor(170, 170, 250));
    m_painter.setPenWidth(1);
    line2(m_painter, FOBJ(i).x + (c1 * -9 - 52.8) * 0.5, FOBJ(i).y + (s1 * -9 + 64.8) * 0.5,
          FOBJ(i).x + (c1 * -9 - 17.6) * 0.5, FOBJ(i).y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    if (FOBJ(i).show == 1) {
        m_painter.setPen(Qt::black);
        m_painter.setPenWidth(2);
        double w = fabs(FOBJ(i).d264 * FOBJ(i).d272 / 10);
        float m = w;
        if (m < 1e-08)
            m = 1e-08;
        float e = sin(FOBJ(i).d256 - 1.5707963267948966) * FOBJ(i).d264 * FOBJ(i).d272 / 10;
        float t = e / m;
        if (e > 1e-08) {
            m_painter.moveTo((int)(FOBJ(i).x + (c2 * 40 + 16.5) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 + 16.5 + t * -31.9) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 + 16.5 + t * -31.9 + 10) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25 + t * 39.15 - 6) * 0.5));
            m_painter.moveTo((int)(FOBJ(i).x + (c2 * 40 + 16.5 + t * -31.9) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 + 16.5 + t * -31.9 + 4) * 0.5), (int)(FOBJ(i).y + (s2 * 40 - 20.25 + t * 39.15 - 11) * 0.5));
        }
        if (e < -1e-08) {
            m_painter.moveTo((int)(FOBJ(i).x + (c2 * 40 - 16.5) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 - 16.5 + t * -31.9) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 - 16.5 + t * -31.9 - 10) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25 + t * 39.15 + 6) * 0.5));
            m_painter.moveTo((int)(FOBJ(i).x + (c2 * 40 - 16.5 + t * -31.9) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25 + t * 39.15) * 0.5));
            m_painter.lineTo((int)(FOBJ(i).x + (c2 * 40 - 16.5 + t * -31.9 - 4) * 0.5), (int)(FOBJ(i).y + (s2 * 40 + 20.25 + t * 39.15 + 11) * 0.5));
        }
    }
    /* the commutator: two half discs split along d256 + pi/2 */
    m_painter.setPen(Qt::black);
    m_painter.setPenWidth(1);
    m_painter.setBrush(QColor(250, 120, 120));
    m_painter.Pie((int)(FOBJ(i).x - 30.9), (int)(FOBJ(i).y + 27.9),
                  (int)(FOBJ(i).x - 21.9), (int)(FOBJ(i).y + 36.9),
                  (int)(FOBJ(i).x + (c3 * 1000 - 52.8) * 0.5), (int)(FOBJ(i).y + (s3 * 1000 + 64.8) * 0.5),
                  (int)(FOBJ(i).x + (c3 * -1000 - 52.8) * 0.5), (int)(FOBJ(i).y + (s3 * -1000 + 64.8) * 0.5));
    m_painter.setBrush(QColor(120, 120, 250));
    m_painter.Pie((int)(FOBJ(i).x - 30.9), (int)(FOBJ(i).y + 27.9),
                  (int)(FOBJ(i).x - 21.9), (int)(FOBJ(i).y + 36.9),
                  (int)(FOBJ(i).x + (c3 * -1000 - 52.8) * 0.5), (int)(FOBJ(i).y + (s3 * -1000 + 64.8) * 0.5),
                  (int)(FOBJ(i).x + (c3 * 1000 - 52.8) * 0.5), (int)(FOBJ(i).y + (s3 * 1000 + 64.8) * 0.5));
    k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x + 9, FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1, bmp_djcts);
    if (adjust_key == 95 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_ZLDDJ — @0x565DBC (7992 B). Type 94, 直流电动机 (DC motor).
 * The armature current d304, clamped to +-10, goes to d272; the angle
 * d256 advances by d272 / 20 per redraw and wraps to 0 at 2*pi. Then:
 * the stator bitmap bmp_djctn, a black dash-dot line, the brush leads
 * (light red +, light blue -), the terminal dots outside sign view, the
 * armature coil as two 5-point polylines (thick red/blue, each traced
 * again thin in a lighter shade) rotated by d256, the commutator as two
 * half-disc Pies split along d256 + pi/2, and the magnet bitmap
 * bmp_djcts. Selection key 94.
 * Coordinates: most constants are design points mapped by
 * x + (px - 52.8) * 0.5, y + (py + 64.8) * 0.5, folded by the compiler;
 * the few that are not (5.700000000000003, 26.700000000000003) are the
 * vendor's folded doubles, written as such. Notes 16 §90; checked
 * against the disassembly only. */
void VLEDraw::Draw_ZLDDJ(int i)
{
    FOBJ(i).d272 = FOBJ(i).d304;
    if (FOBJ(i).d272 > 10)
        FOBJ(i).d272 = 10;
    else if (FOBJ(i).d272 < -10)
        FOBJ(i).d272 = -10;
    FOBJ(i).d256 += FOBJ(i).d272 / 20;
    if (FOBJ(i).d256 >= 6.283185307179586)
        FOBJ(i).d256 = 0;
    float c1 = cos(FOBJ(i).d256);
    float s1 = sin(FOBJ(i).d256);
    float c2 = cos(FOBJ(i).d256 + 1.5707963267948966);
    float s2 = sin(FOBJ(i).d256 + 1.5707963267948966);
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k], bmp_djctn);
    m_painter.setPen(QPen(Qt::black, 1, Qt::DashDotLine));
    m_painter.moveTo(FOBJ(i).x - 44, FOBJ(i).y + 54);
    m_painter.lineTo((int)(FOBJ(i).x + 16.5), (int)(FOBJ(i).y - 20.25));
    /* the brushes' leads: + in light red, - in light blue */
    m_painter.setPen(QPen(s_lightRed, 2, Qt::SolidLine));
    m_painter.moveTo((int)(FOBJ(i).x - 23.4), (int)(FOBJ(i).y + 32.4));
    m_painter.lineTo((int)(FOBJ(i).x - 19.4), (int)(FOBJ(i).y + 36.4));
    m_painter.lineTo((int)(FOBJ(i).x + 1.6000000000000014), (int)(FOBJ(i).y + 36.4));
    m_painter.setPen(QPen(s_lightBlue, 2, Qt::SolidLine));
    m_painter.moveTo((int)(FOBJ(i).x - 29.4), (int)(FOBJ(i).y + 32.4));
    m_painter.lineTo((int)(FOBJ(i).x - 33.4), (int)(FOBJ(i).y + 36.4));
    m_painter.lineTo((int)(FOBJ(i).x - 33.4), (int)(FOBJ(i).y + 47.2));
    m_painter.lineTo((int)(FOBJ(i).x - 26.700000000000003), (int)(FOBJ(i).y + 47.2));
    m_painter.lineTo((int)(FOBJ(i).x - 5.700000000000003), (int)(FOBJ(i).y + 47.2));
    if (show_sign == 0) {
        QPen pen = m_painter.pen();
        QBrush brush = m_painter.brush();
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::yellow);
        m_painter.setPenWidth(1);
        k = i * 39 + FOBJ(i).flag - 1;
        m_painter.Ellipse(FOBJ(i).x + FTO_I[k * 2 + 10] - 3, FOBJ(i).y + FTO_I[k * 2 + 11] - 3,
                          FOBJ(i).x + FTO_I[k * 2 + 10] + 3, FOBJ(i).y + FTO_I[k * 2 + 11] + 3);
        m_painter.Ellipse(FOBJ(i).x + FTO_I[k * 2 + 26] - 3, FOBJ(i).y + FTO_I[k * 2 + 27] - 3,
                          FOBJ(i).x + FTO_I[k * 2 + 26] + 3, FOBJ(i).y + FTO_I[k * 2 + 27] + 3);
        m_painter.setPen(pen);
        m_painter.setBrush(brush);
    }
    /* the armature coil, turning with d256: one half red, one blue */
    m_painter.setPen(QPen(QColor(200, 50, 50), 3, Qt::SolidLine));
    line2(m_painter, FOBJ(i).x + (c1 * 9 - 52.8) * 0.5, FOBJ(i).y + (s1 * 9 + 64.8) * 0.5,
          FOBJ(i).x + (c1 * 9 - 17.6) * 0.5, FOBJ(i).y + (s1 * 9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    m_painter.setPen(QColor(250, 150, 150));
    m_painter.setPenWidth(1);
    line2(m_painter, FOBJ(i).x + (c1 * 9 - 52.8) * 0.5, FOBJ(i).y + (s1 * 9 + 64.8) * 0.5,
          FOBJ(i).x + (c1 * 9 - 17.6) * 0.5, FOBJ(i).y + (s1 * 9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * 40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * 40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    m_painter.setPen(QPen(QColor(50, 50, 180), 3, Qt::SolidLine));
    line2(m_painter, FOBJ(i).x + (c1 * -9 - 52.8) * 0.5, FOBJ(i).y + (s1 * -9 + 64.8) * 0.5,
          FOBJ(i).x + (c1 * -9 - 17.6) * 0.5, FOBJ(i).y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    m_painter.setPen(QColor(170, 170, 250));
    m_painter.setPenWidth(1);
    line2(m_painter, FOBJ(i).x + (c1 * -9 - 52.8) * 0.5, FOBJ(i).y + (s1 * -9 + 64.8) * 0.5,
          FOBJ(i).x + (c1 * -9 - 17.6) * 0.5, FOBJ(i).y + (s1 * -9 + 21.6) * 0.5);
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 - 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 + 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + (c1 * -40 + 17.6) * 0.5), (int)(FOBJ(i).y + (s1 * -40 - 21.6) * 0.5));
    m_painter.lineTo((int)(FOBJ(i).x + 8.8), (int)(FOBJ(i).y - 10.8));
    /* the commutator: two half discs (radius 9) split along d256 + pi/2 */
    m_painter.setPen(Qt::black);
    m_painter.setPenWidth(1);
    m_painter.setBrush(QColor(250, 120, 120));
    m_painter.Pie((int)(FOBJ(i).x - 30.9), (int)(FOBJ(i).y + 27.9),
                  (int)(FOBJ(i).x - 21.9), (int)(FOBJ(i).y + 36.9),
                  (int)(FOBJ(i).x + (c2 * 1000 - 52.8) * 0.5), (int)(FOBJ(i).y + (s2 * 1000 + 64.8) * 0.5),
                  (int)(FOBJ(i).x + (c2 * -1000 - 52.8) * 0.5), (int)(FOBJ(i).y + (s2 * -1000 + 64.8) * 0.5));
    m_painter.setBrush(QColor(120, 120, 250));
    m_painter.Pie((int)(FOBJ(i).x - 30.9), (int)(FOBJ(i).y + 27.9),
                  (int)(FOBJ(i).x - 21.9), (int)(FOBJ(i).y + 36.9),
                  (int)(FOBJ(i).x + (c2 * -1000 - 52.8) * 0.5), (int)(FOBJ(i).y + (s2 * -1000 + 64.8) * 0.5),
                  (int)(FOBJ(i).x + (c2 * 1000 - 52.8) * 0.5), (int)(FOBJ(i).y + (s2 * 1000 + 64.8) * 0.5));
    k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x + 9, FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1, bmp_djcts);
    if (adjust_key == 94 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_shuiweiji — @0x567FEC. Type 84, 水位计 (level gauge): a
 * light-blue (168, 182, 247) column QRect(left + 2, y + d264 + 1, 48,
 * 35 - d264);
 * then the bitmap (1 px lower), the liquid-surface image
 * (bmp_swjyemian) at y + 1 + d264 - 6, and the selection frame
 * (type 84). The painter's brush is restored after the column.
 * Notes 16 §89. */
extern QImage bmp_swjyemian;     /* vlecanvasview.cpp @0x648594 */
void VLEDraw::Draw_shuiweiji(int i)
{
    QBrush old = m_painter.brush();
    int top = (int)((double)FOBJ(i).y + FOBJ(i).d264 + 1.0);
    int h = (int)(35.0 - FOBJ(i).d264);
    QRect r(FOBJ(i).x - FOBJ(i).pal[30 + 2 * FOBJ(i).flag] + 2, top, 48, h);
    m_painter.setBrush(QBrush(QColor(168, 182, 247), Qt::SolidPattern));
    m_painter.setPen(QColor(168, 182, 247));
    m_painter.drawRect(r);
    m_painter.setBrush(old);
    int k;
    k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    double ly = (double)(FOBJ(i).y + 1) + FOBJ(i).d264 - 6.0;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[30 + 2 * FOBJ(i).flag] + 1,
                        (int)ly, bmp_swjyemian);
    if (adjust_key == 84 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FTO_I[(i * 39 + k) * 2 + 42],
                            FOBJ(i).y - FTO_I[(i * 39 + k) * 2 + 43],
                            FOBJ(i).x + FTO_I[(i * 39 + k) * 2 + 42],
                            FOBJ(i).y + FTO_I[(i * 39 + k) * 2 + 43]);
    }
}

/* drawDianXian — @0x56848C (7548 B). Draws the wires (dianxian, 500 x
 * 848 B: +4 colour, +8/+12 the end terminal ids, +16.. the bend points,
 * +816 their count, +820 the kind, +832 the current). Up to the first
 * record of kind 0; only kinds 1 (polyline) and 4 (curve) are drawn.
 *  - Each end id is looked up in fact_two_obj (+28/+32; the terminal
 *    offsets of the record's state, shifted by one in sign view), then
 *    fact_ddszkg, fact_dcjdq, fact_hdbzq, fact_3_15vbiao and
 *    fact_06_3abiao. An end that is not found keeps the previous wire's
 *    coordinates (vendor).
 *  - The wire's colour, 1 px; red when it is the selected wire
 *    (adjust_dianxian_key 1).
 *  - Kind 1: straight segments through the bend points. Kind 4: the
 *    points padded to 3k + 1 (copies of the end), drawn with
 *    drawQuadBezier.
 *  - With draw_direct == 1 and |current| > 1e-6: an arrowhead (two 12 px
 *    strokes, ±0.22 rad) in the middle of every segment / curve piece,
 *    pointing along the current.
 *  - The bend points as 6 px dots, red for the selected wire, otherwise
 *    (180, 180, 50).
 * Notes 16 §90; checked against the disassembly only. */
extern int draw_direct;          /* vlecanvasview.cpp @0x6484C0 */
extern int adjust_dianxian_key;  /* vlecanvasview.cpp */
extern int adjust_dianxian_no;
double xy_to_rad(double x, double y);   /* vlmath.cpp */
#define DX(i)       (((int (*)[212])dianxian)[i])
#define DDS(i)      (((int (*)[26])fact_ddszkg)[i])
#define DCJ(i)      (((int (*)[34])fact_dcjdq)[i])
#define HDZ(i)      (((int (*)[56])fact_hdbzq)[i])
#define V315(i)     (((int (*)[36])fact_3_15vbiao)[i])
#define A063(i)     (((int (*)[36])fact_06_3abiao)[i])
void VLEDraw::drawDianXian()
{
    int s = show_sign != 0;
    int e1x, e1y, e2x, e2y;     /* vendor: kept from the previous wire when
                                   an end is not found */
    int j, k;
    int* p;
    for (int i = 0; i < 500; i++) {
        if (DX(i)[205] == 0)
            return;
        if (DX(i)[205] != 1 && DX(i)[205] != 4)
            continue;
        m_painter.setPen(QPen(QColor((QRgb)DX(i)[1]), 1, Qt::SolidLine));
        if (adjust_dianxian_key == 1 && i == adjust_dianxian_no)
            m_painter.setPen(Qt::red);
        p = &FTO_I[2];
        for (j = 0; j < 200; j++, p += 78) {
            if (*p == 0)
                break;
            if (DX(i)[2] == p[5]) {
                k = j * 39 + s + *p - 1;
                e1y = FOBJ(j).y + FTO_I[k * 2 + 11];
                e1x = FOBJ(j).x + FTO_I[k * 2 + 10];
                goto end1;
            }
            if (DX(i)[2] == p[6]) {
                k = j * 39 + s + *p - 1;
                e1y = FOBJ(j).y + FTO_I[k * 2 + 27];
                e1x = FOBJ(j).x + FTO_I[k * 2 + 26];
                goto end1;
            }
        }
        p = &fact_ddszkg[3];
        for (j = 0; j < 50; j++, p += 26) {
            if (*p == 0)
                break;
            if (DX(i)[2] == p[3])
                goto e1_dds0;
            if (DX(i)[2] == p[6])
                goto e1_dds1;
            if (DX(i)[2] == p[11])
                goto e1_dds2;
        }
        p = &fact_dcjdq[3];
        for (j = 0; j < 50; j++, p += 34) {
            if (*p == 0)
                break;
            if (DX(i)[2] == p[7])
                goto e1_dcj0;
            if (DX(i)[2] == p[10])
                goto e1_dcj1;
            if (DX(i)[2] == p[14])
                goto e1_dcj2;
            if (DX(i)[2] == p[17])
                goto e1_dcj3;
        }
        p = &fact_hdbzq[3];
        for (j = 0; j < 50; j++, p += 56) {
            if (*p == 0)
                break;
            if (DX(i)[2] == p[21])
                goto e1_hdz0;
            if (DX(i)[2] == p[28])
                goto e1_hdz1;
            if (DX(i)[2] == p[29])
                goto e1_hdz2;
            if (DX(i)[2] == p[36])
                goto e1_hdz3;
        }
        p = &fact_3_15vbiao[8];
        for (j = 0; j < 200; j++, p += 36) {
            if (*p == 0)
                break;
            if (DX(i)[2] == p[2])
                goto e1_v3150;
            if (DX(i)[2] == p[8])
                goto e1_v3151;
            if (DX(i)[2] == p[11])
                goto e1_v3152;
        }
        p = &fact_06_3abiao[8];
        for (j = 0; j < 200; j++, p += 36) {
            if (*p == 0)
                break;
            if (DX(i)[2] == p[2])
                goto e1_a0630;
            if (DX(i)[2] == p[8])
                goto e1_a0631;
            if (DX(i)[2] == p[11])
                goto e1_a0632;
        }
        goto end1;
    e1_dds0:
        e1x = DDS(j)[1] + DDS(j)[7];
        e1y = DDS(j)[2] + DDS(j)[8];
        goto end1;
    e1_dds1:
        e1x = DDS(j)[1] + DDS(j)[10];
        e1y = DDS(j)[2] + DDS(j)[11];
        goto end1;
    e1_dds2:
        e1x = DDS(j)[1] + DDS(j)[15];
        e1y = DDS(j)[2] + DDS(j)[16];
        goto end1;
    e1_dcj0:
        e1x = DCJ(j)[1] + DCJ(j)[11];
        e1y = DCJ(j)[2] + DCJ(j)[12];
        goto end1;
    e1_dcj1:
        e1x = DCJ(j)[1] + DCJ(j)[14];
        e1y = DCJ(j)[2] + DCJ(j)[15];
        goto end1;
    e1_dcj2:
        e1x = DCJ(j)[1] + DCJ(j)[18];
        e1y = DCJ(j)[2] + DCJ(j)[19];
        goto end1;
    e1_dcj3:
        e1x = DCJ(j)[1] + DCJ(j)[21];
        e1y = DCJ(j)[2] + DCJ(j)[22];
        goto end1;
    e1_hdz0:
        e1x = HDZ(j)[1] + HDZ(j)[25];
        e1y = HDZ(j)[2] + HDZ(j)[26];
        goto end1;
    e1_hdz1:
        e1x = HDZ(j)[1] + HDZ(j)[29];
        e1y = HDZ(j)[2] + HDZ(j)[30];
        goto end1;
    e1_hdz2:
        e1x = HDZ(j)[1] + HDZ(j)[33];
        e1y = HDZ(j)[2] + HDZ(j)[34];
        goto end1;
    e1_hdz3:
        e1x = HDZ(j)[1] + HDZ(j)[37];
        e1y = HDZ(j)[2] + HDZ(j)[38];
        goto end1;
    e1_v3150:
        e1x = V315(j)[1] + V315(j)[11];
        e1y = V315(j)[2] + V315(j)[12];
        goto end1;
    e1_v3151:
        e1x = V315(j)[1] + V315(j)[17];
        e1y = V315(j)[2] + V315(j)[18];
        goto end1;
    e1_v3152:
        e1x = V315(j)[1] + V315(j)[20];
        e1y = V315(j)[2] + V315(j)[21];
        goto end1;
    e1_a0630:
        e1x = A063(j)[1] + A063(j)[11];
        e1y = A063(j)[2] + A063(j)[12];
        goto end1;
    e1_a0631:
        e1x = A063(j)[1] + A063(j)[17];
        e1y = A063(j)[2] + A063(j)[18];
        goto end1;
    e1_a0632:
        e1x = A063(j)[1] + A063(j)[20];
        e1y = A063(j)[2] + A063(j)[21];
        goto end1;
    end1:
        p = &FTO_I[2];
        for (j = 0; j < 200; j++, p += 78) {
            if (*p == 0)
                break;
            if (DX(i)[3] == p[5]) {
                k = j * 39 + s + *p - 1;
                e2y = FOBJ(j).y + FTO_I[k * 2 + 11];
                e2x = FOBJ(j).x + FTO_I[k * 2 + 10];
                goto end2;
            }
            if (DX(i)[3] == p[6]) {
                k = j * 39 + s + *p - 1;
                e2y = FOBJ(j).y + FTO_I[k * 2 + 27];
                e2x = FOBJ(j).x + FTO_I[k * 2 + 26];
                goto end2;
            }
        }
        p = &fact_ddszkg[3];
        for (j = 0; j < 50; j++, p += 26) {
            if (*p == 0)
                break;
            if (DX(i)[3] == p[3])
                goto e2_dds0;
            if (DX(i)[3] == p[6])
                goto e2_dds1;
            if (DX(i)[3] == p[11])
                goto e2_dds2;
        }
        p = &fact_dcjdq[3];
        for (j = 0; j < 50; j++, p += 34) {
            if (*p == 0)
                break;
            if (DX(i)[3] == p[7])
                goto e2_dcj0;
            if (DX(i)[3] == p[10])
                goto e2_dcj1;
            if (DX(i)[3] == p[14])
                goto e2_dcj2;
            if (DX(i)[3] == p[17])
                goto e2_dcj3;
        }
        p = &fact_hdbzq[3];
        for (j = 0; j < 50; j++, p += 56) {
            if (*p == 0)
                break;
            if (DX(i)[3] == p[21])
                goto e2_hdz0;
            if (DX(i)[3] == p[28])
                goto e2_hdz1;
            if (DX(i)[3] == p[29])
                goto e2_hdz2;
            if (DX(i)[3] == p[36])
                goto e2_hdz3;
        }
        p = &fact_3_15vbiao[8];
        for (j = 0; j < 200; j++, p += 36) {
            if (*p == 0)
                break;
            if (DX(i)[3] == p[2])
                goto e2_v3150;
            if (DX(i)[3] == p[8])
                goto e2_v3151;
            if (DX(i)[3] == p[11])
                goto e2_v3152;
        }
        p = &fact_06_3abiao[8];
        for (j = 0; j < 200; j++, p += 36) {
            if (*p == 0)
                break;
            if (DX(i)[3] == p[2])
                goto e2_a0630;
            if (DX(i)[3] == p[8])
                goto e2_a0631;
            if (DX(i)[3] == p[11])
                goto e2_a0632;
        }
        goto end2;
    e2_dds0:
        e2x = DDS(j)[1] + DDS(j)[7];
        e2y = DDS(j)[2] + DDS(j)[8];
        goto end2;
    e2_dds1:
        e2x = DDS(j)[1] + DDS(j)[10];
        e2y = DDS(j)[2] + DDS(j)[11];
        goto end2;
    e2_dds2:
        e2x = DDS(j)[1] + DDS(j)[15];
        e2y = DDS(j)[2] + DDS(j)[16];
        goto end2;
    e2_dcj0:
        e2x = DCJ(j)[1] + DCJ(j)[11];
        e2y = DCJ(j)[2] + DCJ(j)[12];
        goto end2;
    e2_dcj1:
        e2x = DCJ(j)[1] + DCJ(j)[14];
        e2y = DCJ(j)[2] + DCJ(j)[15];
        goto end2;
    e2_dcj2:
        e2x = DCJ(j)[1] + DCJ(j)[18];
        e2y = DCJ(j)[2] + DCJ(j)[19];
        goto end2;
    e2_dcj3:
        e2x = DCJ(j)[1] + DCJ(j)[21];
        e2y = DCJ(j)[2] + DCJ(j)[22];
        goto end2;
    e2_hdz0:
        e2x = HDZ(j)[1] + HDZ(j)[25];
        e2y = HDZ(j)[2] + HDZ(j)[26];
        goto end2;
    e2_hdz1:
        e2x = HDZ(j)[1] + HDZ(j)[29];
        e2y = HDZ(j)[2] + HDZ(j)[30];
        goto end2;
    e2_hdz2:
        e2x = HDZ(j)[1] + HDZ(j)[33];
        e2y = HDZ(j)[2] + HDZ(j)[34];
        goto end2;
    e2_hdz3:
        e2x = HDZ(j)[1] + HDZ(j)[37];
        e2y = HDZ(j)[2] + HDZ(j)[38];
        goto end2;
    e2_v3150:
        e2x = V315(j)[1] + V315(j)[11];
        e2y = V315(j)[2] + V315(j)[12];
        goto end2;
    e2_v3151:
        e2x = V315(j)[1] + V315(j)[17];
        e2y = V315(j)[2] + V315(j)[18];
        goto end2;
    e2_v3152:
        e2x = V315(j)[1] + V315(j)[20];
        e2y = V315(j)[2] + V315(j)[21];
        goto end2;
    e2_a0630:
        e2x = A063(j)[1] + A063(j)[11];
        e2y = A063(j)[2] + A063(j)[12];
        goto end2;
    e2_a0631:
        e2x = A063(j)[1] + A063(j)[17];
        e2y = A063(j)[2] + A063(j)[18];
        goto end2;
    e2_a0632:
        e2x = A063(j)[1] + A063(j)[20];
        e2y = A063(j)[2] + A063(j)[21];
        goto end2;
    end2:
        int dir;
        if (*(double*)&DX(i)[208] < -1e-06)
            dir = -1;
        else
            dir = *(double*)&DX(i)[208] > 1e-06;
        if (DX(i)[205] == 1) {
            m_painter.moveTo(e1x, e1y);
            for (k = 0; k < DX(i)[204]; k++) {
                if (dir != 0 && draw_direct == 1) {
                    int mx, my;
                    float a;
                    if (k == 0) {
                        mx = (e1x + DX(i)[4]) / 2;
                        my = (e1y + DX(i)[5]) / 2;
                        a = xy_to_rad(dir * (DX(i)[4] - e1x), dir * (e1y - DX(i)[5]));
                    } else {
                        mx = (DX(i)[2 + 2 * k] + DX(i)[4 + 2 * k]) / 2;
                        my = (DX(i)[3 + 2 * k] + DX(i)[5 + 2 * k]) / 2;
                        a = xy_to_rad(dir * (DX(i)[4 + 2 * k] - DX(i)[2 + 2 * k]),
                                      dir * (DX(i)[3 + 2 * k] - DX(i)[5 + 2 * k]));
                    }
                    m_painter.moveTo((int)(mx + cos(a - 0.22) * -12.0), (int)(my + sin(a - 0.22) * 12.0));
                    m_painter.lineTo(mx, my);
                    m_painter.moveTo((int)(mx + cos(a + 0.22) * -12.0), (int)(my + sin(a + 0.22) * 12.0));
                    m_painter.lineTo(mx, my);
                }
                if (k == 0)
                    m_painter.moveTo(e1x, e1y);
                else
                    m_painter.moveTo(DX(i)[2 + 2 * k], DX(i)[3 + 2 * k]);
                m_painter.lineTo(DX(i)[4 + 2 * k], DX(i)[5 + 2 * k]);
            }
            int px, py;
            float a;
            if (DX(i)[204] == 0) {
                px = e1x;
                py = e1y;
                a = xy_to_rad(dir * (e2x - e1x), dir * (e1y - e2y));
            } else {
                px = DX(i)[2 + 2 * DX(i)[204]];
                py = DX(i)[3 + 2 * DX(i)[204]];
                a = xy_to_rad(dir * (e2x - px), dir * (py - e2y));
            }
            int my = (py + e2y) / 2;
            int mx = (px + e2x) / 2;
            m_painter.lineTo(e2x, e2y);
            if (dir != 0 && draw_direct == 1) {
                m_painter.moveTo((int)(mx + cos(a - 0.22) * -12.0), (int)(my + sin(a - 0.22) * 12.0));
                m_painter.lineTo(mx, my);
                m_painter.moveTo((int)(mx + cos(a + 0.22) * -12.0), (int)(my + sin(a + 0.22) * 12.0));
                m_painter.lineTo(mx, my);
            }
        } else if (DX(i)[205] == 4) {
            int pt[103][2];
            for (j = 0; j < 103; j++) {
                pt[j][0] = 0;
                pt[j][1] = 0;
            }
            int n = DX(i)[204];
            pt[0][0] = e1x;
            pt[0][1] = e1y;
            for (j = 0; j < n; j++) {
                pt[j + 1][0] = DX(i)[4 + 2 * j];
                pt[j + 1][1] = DX(i)[5 + 2 * j];
            }
            int m = n + 1;
            pt[m][0] = e2x;
            pt[m][1] = e2y;
            int cnt;
            if (m % 3 == 1) {
                pt[n + 2][1] = e2y;
                pt[n + 3][1] = e2y;
                pt[n + 2][0] = e2x;
                pt[n + 3][0] = e2x;
                cnt = n + 4;
            } else if (m % 3 == 2) {
                pt[n + 2][1] = e2y;
                pt[n + 2][0] = e2x;
                pt[m][0] = pt[n][0];
                pt[m][1] = pt[n][1];
                cnt = n + 3;
            } else {
                cnt = n + 2;
            }
            QPointArray pa(cnt);
            for (j = 0; j < cnt; j++)
                pa.setPoint(j, pt[j][0], pt[j][1]);
            m_painter.drawQuadBezier(pa, 0);
            if (dir != 0 && draw_direct == 1) {
                int* q = &pt[0][0];
                for (j = 0; j < (cnt - 1) / 3; j++, q += 6) {
                    /* the curve at t = 0.6 and t = 0.4 gives the direction,
                     * t = 0.5 the arrow's tip */
                    float x1 = q[0] * 8.0 / 125 + q[2] * 36.0 / 125 + q[4] * 54.0 / 125 + q[6] * 27.0 / 125;
                    float x2 = q[0] * 27.0 / 125 + q[2] * 54.0 / 125 + q[4] * 36.0 / 125 + q[6] * 8.0 / 125;
                    float y1 = q[1] * 8.0 / 125 + q[3] * 36.0 / 125 + q[5] * 54.0 / 125 + q[7] * 27.0 / 125;
                    float y2 = q[1] * 27.0 / 125 + q[3] * 54.0 / 125 + q[5] * 36.0 / 125 + q[7] * 8.0 / 125;
                    int mx = (int)(q[0] * 0.125 + q[2] * 3.0 * 0.125 + q[4] * 3.0 * 0.125 + q[6] * 0.125);
                    int my = (int)(q[1] * 0.125 + q[3] * 3.0 * 0.125 + q[5] * 3.0 * 0.125 + q[7] * 0.125);
                    float a = xy_to_rad(dir * (x1 - x2), dir * -(y1 - y2));
                    m_painter.moveTo((int)(mx + cos(a - 0.22) * -12.0), (int)(my + sin(a - 0.22) * 12.0));
                    m_painter.lineTo(mx, my);
                    m_painter.moveTo((int)(mx + cos(a + 0.22) * -12.0), (int)(my + sin(a + 0.22) * 12.0));
                    m_painter.lineTo(mx, my);
                }
            }
        }
        if (adjust_dianxian_key == 1 && adjust_dianxian_no == i) {
            m_painter.setPen(Qt::red);
            m_painter.setBrush(Qt::red);
        } else {
            m_painter.setPen(QColor(180, 180, 50));
            m_painter.setBrush(QColor(180, 180, 50));
        }
        for (k = 0; k < DX(i)[204]; k++)
            m_painter.drawEllipse(DX(i)[4 + 2 * k] - 3, DX(i)[5 + 2 * k] - 3, 6, 6);
    }
}

/* DrawWeiAnBiao — @0x56A208 (5924 B). Type 55, the three-range meter
 * (微安表): the range (int)(d256 + 0.5) picks
 *   1: microammeter 0..300 μA, angle 144.744 - (-I / 0.0003)·107.328;
 *   2: millivoltmeter 0..30 mV, angle 144.744 - (-I·R / 0.03)·107.328
 *      (R = d232, the internal resistance);
 *   3: ohmmeter, scale 500/40/10/0 Ω, angle 150 - I·22.523·116.
 * The angle is clamped to 30..150 degrees. The red needle is 30 px long
 * from (x - 1, y + 8). The bitmap is drawn with the state-1 half-size
 * whatever the state (vendor). Sign view: a circle with the unit, two
 * leads and the terminal ticks. Selection key 55. Notes 16 §90;
 * checked against the disassembly only. */
void VLEDraw::DrawWeiAnBiao(int i)
{
    if (show_sign != 0) {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(FOBJ(i).x - 5, FOBJ(i).y + 19,
                          FOBJ(i).x + 6, FOBJ(i).y + 31);
        m_painter.setBrush(Qt::NoBrush);
        int r = (int)(FOBJ(i).d256 + 0.5);
        if (r == 2)
            m_painter.TextOut(FOBJ(i).x - 5, FOBJ(i).y + 6, QString("mV"));
        else if (r == 3)
            m_painter.TextOut(FOBJ(i).x - 3, FOBJ(i).y + 17, tr("\xa6\xb8"));
        else if (r == 1)
            m_painter.TextOut(FOBJ(i).x - 5, FOBJ(i).y + 6, tr("\xa6\xcc" "A"));
        m_painter.moveTo(FOBJ(i).x + 6, FOBJ(i).y + 25);
        m_painter.lineTo(FOBJ(i).x + 18, FOBJ(i).y + 25);
        m_painter.moveTo(FOBJ(i).x - 5, FOBJ(i).y + 25);
        m_painter.lineTo(FOBJ(i).x - 19, FOBJ(i).y + 25);
        m_painter.moveTo(FOBJ(i).x + FOBJ(i).pal[0], FOBJ(i).y + 23);
        m_painter.lineTo(FOBJ(i).x + FOBJ(i).pal[0], FOBJ(i).y + 27);
        m_painter.moveTo(FOBJ(i).x + FOBJ(i).pal[16], FOBJ(i).y + 23);
        m_painter.lineTo(FOBJ(i).x + FOBJ(i).pal[16], FOBJ(i).y + 27);
    } else {
        m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32],
                            FOBJ(i).y - FOBJ(i).pal[33] + 1,
                            *bmp_fact_two_obj[i]);
        int r = (int)(FOBJ(i).d256 + 0.5);
        if (r == 2) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::black);
            m_painter.TextOut(FOBJ(i).x - 28, FOBJ(i).y - 20, QString("0"));
            m_painter.TextOut(FOBJ(i).x - 19, FOBJ(i).y - 30, QString("10"));
            m_painter.TextOut(FOBJ(i).x + 3, FOBJ(i).y - 30, QString("20"));
            m_painter.TextOut(FOBJ(i).x + 19, FOBJ(i).y - 20, QString("30"));
            m_painter.TextOut(FOBJ(i).x - 6, FOBJ(i).y - 8, QString("mV"));
            float v = -FOBJ(i).d304 * FOBJ(i).d232;
            float p = v / 0.03 * 107.328;
            float ang = 144.744 - p;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;       /* 150 degrees */
            else if (ang < 30)
                rad = 0.5235987755982988;       /* 30 degrees */
            else
                rad = ang * 3.141592653589793 / 180.0;
            float cx = cos(rad) * 60.0 * 60.0 / 120.0;
            double sy = sin(rad) * 60.0 * 54.0 / 108.0;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(FOBJ(i).x - 1, FOBJ(i).y + 8);
            m_painter.lineTo((int)(cx + (float)(FOBJ(i).x - 1)),
                             (int)((float)(FOBJ(i).y + 8) - (float)sy));
        } else if (r == 3) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::black);
            m_painter.TextOut(FOBJ(i).x - 29, FOBJ(i).y - 20, QString("500"));
            m_painter.TextOut(FOBJ(i).x - 19, FOBJ(i).y - 30, QString("40"));
            m_painter.TextOut(FOBJ(i).x + 4, FOBJ(i).y - 30, QString("10"));
            m_painter.TextOut(FOBJ(i).x + 19, FOBJ(i).y - 20, QString("0"));
            m_painter.TextOut(FOBJ(i).x - 5, FOBJ(i).y - 8, tr("\xa6\xb8"));
            float v = FOBJ(i).d304 * 22.523 * 116.0;
            float ang = 150 - v;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;
            else if (ang < 30)
                rad = 0.5235987755982988;
            else
                rad = ang * 3.141592653589793 / 180.0;
            float cx = cos(rad) * 60.0 * 60.0 / 120.0;
            double sy = sin(rad) * 60.0 * 54.0 / 108.0;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(FOBJ(i).x - 1, FOBJ(i).y + 8);
            m_painter.lineTo((int)(cx + (float)(FOBJ(i).x - 1)),
                             (int)((float)(FOBJ(i).y + 8) - (float)sy));
        } else if (r == 1) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::black);
            m_painter.TextOut(FOBJ(i).x - 28, FOBJ(i).y - 20, QString("0"));
            m_painter.TextOut(FOBJ(i).x - 20, FOBJ(i).y - 30, QString("100"));
            m_painter.TextOut(FOBJ(i).x + 2, FOBJ(i).y - 30, QString("200"));
            m_painter.TextOut(FOBJ(i).x + 17, FOBJ(i).y - 20, QString("300"));
            m_painter.TextOut(FOBJ(i).x - 6, FOBJ(i).y - 8, tr("\xa6\xcc" "A"));
            float v = -(float)FOBJ(i).d304;
            float p = v / 0.0003 * 107.328;
            float ang = 144.744 - p;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;
            else if (ang < 30)
                rad = 0.5235987755982988;
            else
                rad = ang * 3.141592653589793 / 180.0;
            float cx = cos(rad) * 60.0 * 60.0 / 120.0;
            double sy = sin(rad) * 60.0 * 54.0 / 108.0;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(FOBJ(i).x - 1, FOBJ(i).y + 8);
            m_painter.lineTo((int)(cx + (float)(FOBJ(i).x - 1)),
                             (int)((float)(FOBJ(i).y + 8) - (float)sy));
        }
    }
    if (adjust_key == 55 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_oumubiao — @0x56B92C. Type 53, 欧姆表 (ohmmeter): as
 * Draw_dianliubiao, but the readout is the resistance seen through a
 * 1 V source with 10 ohm inside, |1/I - 10| as a float from I = |d304|
 * (1e10 when d304 < 1e-10), gcvt with 3 digits, "0.00" below 1e-5,
 * "max" above 1e10; the sign view says "Ω" and its terminal ticks are
 * 4 px long; selection key 53. Notes 16 §89; checked against the
 * disassembly only. */
void VLEDraw::Draw_oumubiao(int i)
{
    QString s;
    if (show_sign == 0) {
        int k = FOBJ(i).flag - 1;
        m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                            *bmp_fact_two_obj[i]);
        double a = fabs(FOBJ(i).d304);
        float r;
        if (FOBJ(i).d304 < 1e-10)
            r = 10000000000.0;
        else
            r = fabs((float)((a * -10.0 + 1.0) / a));
        if (r < 0.00001) {
            s = "0.00";
        } else if (r > 10000000000.0f) {
            s = "max";
        } else {
            char buf[20];
            gcvt(r, 3, buf);
            s = buf;
        }
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::black);
        m_painter.Rectangle(FOBJ(i).x - 14, FOBJ(i).y - 2,
                            FOBJ(i).x + 14, FOBJ(i).y + 6);
        m_painter.setPen(QColor(0xffff00));
        m_painter.TextOut(FOBJ(i).x - 14, FOBJ(i).y - 7, s);
    } else {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(FOBJ(i).x - 5, FOBJ(i).y + 9,
                          FOBJ(i).x + 6, FOBJ(i).y + 21);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut(FOBJ(i).x - 3, FOBJ(i).y + 7, tr("\xa6\xb8"));   /* Ω */
        m_painter.moveTo(FOBJ(i).x + 6, FOBJ(i).y + 15);
        m_painter.lineTo(FOBJ(i).x + 10, FOBJ(i).y + 15);
        m_painter.moveTo(FOBJ(i).x - 6, FOBJ(i).y + 15);
        m_painter.lineTo(FOBJ(i).x - 10, FOBJ(i).y + 15);
        m_painter.moveTo(FOBJ(i).x + FOBJ(i).pal[0], FOBJ(i).y + 13);
        m_painter.lineTo(FOBJ(i).x + FOBJ(i).pal[0], FOBJ(i).y + 17);
        m_painter.moveTo(FOBJ(i).x + FOBJ(i).pal[16], FOBJ(i).y + 13);
        m_painter.lineTo(FOBJ(i).x + FOBJ(i).pal[16], FOBJ(i).y + 17);
    }
    if (adjust_key == 53 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}
/* Draw_lmdlj — @0x56C138. Type 52, 灵敏电流计 (galvanometer). Sign
 * view: a circle with "G", two leads and terminal ticks. Normal view:
 * the bitmap for state 1 or 2 (bmp_dianliuji / bmp_dianliuji2), then a
 * red 30 px needle from (x - 1, y + 8). Its angle, in degrees, is
 * 143.664 - (-I * d256 / 6) * 10000 * 110.328 - 53.664 (float steps,
 * I = d304), clamped to 30..150. Then the selection frame (type 52).
 * Notes 16 §89; checked against the disassembly only. */
extern QImage bmp_dianliuji;      /* vlecanvasview.cpp */
extern QImage bmp_dianliuji2;     /* vlecanvasview.cpp */
void VLEDraw::Draw_lmdlj(int i)
{
    if (show_sign != 0) {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(FOBJ(i).x - 7, FOBJ(i).y + 18,
                          FOBJ(i).x + 5, FOBJ(i).y + 30);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut(FOBJ(i).x - 4, FOBJ(i).y + 15, QString("G"));
        m_painter.moveTo(FOBJ(i).x + 5, FOBJ(i).y + 24);
        m_painter.lineTo(FOBJ(i).x + 18, FOBJ(i).y + 24);
        m_painter.moveTo(FOBJ(i).x - 7, FOBJ(i).y + 24);
        m_painter.lineTo(FOBJ(i).x - 23, FOBJ(i).y + 24);
        m_painter.moveTo(FOBJ(i).x - 18, FOBJ(i).y + 22);
        m_painter.lineTo(FOBJ(i).x - 18, FOBJ(i).y + 26);
        m_painter.moveTo(FOBJ(i).x + 16, FOBJ(i).y + 22);
        m_painter.lineTo(FOBJ(i).x + 16, FOBJ(i).y + 26);
        m_painter.setPenWidth(1);
    } else {
        if (FOBJ(i).flag == 1)
            m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32],
                                FOBJ(i).y - FOBJ(i).pal[33] + 1, bmp_dianliuji);
        else if (FOBJ(i).flag == 2)
            m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[34],
                                FOBJ(i).y - FOBJ(i).pal[35] + 1, bmp_dianliuji2);
        float v = -FOBJ(i).d304 * FOBJ(i).d256;
        v = v / 6;
        float p = v * 10000.0 * 110.328;
        float q = 143.664 - p;
        float ang = q - 53.664;
        double rad;
        if (ang > 150)
            rad = 2.6179938779914944;       /* 150 degrees */
        else if (ang < 30)
            rad = 0.5235987755982988;       /* 30 degrees */
        else
            rad = ang * 3.141592653589793 / 180.0;
        double cx = cos(rad) * 60.0 / 2;
        double sy = sin(rad) * 60.0 / 2;
        m_painter.setPen(Qt::red);
        m_painter.moveTo(FOBJ(i).x - 1, FOBJ(i).y + 8);
        m_painter.lineTo((int)((float)cx + (float)(FOBJ(i).x - 1)),
                         (int)((float)(FOBJ(i).y + 8) - (float)sy));
    }
    if (adjust_key == 52 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_dianliubiao — @0x56C8F4. Type 5, 电流表 (ammeter). Normal view:
 * the bitmap (1 px lower) and a yellow-on-black readout of -I (d304):
 * gcvt with 4 digits, "0.00" below 1e-4 and "max err" above 1e8 in
 * magnitude. Sign view (show_sign): a circle with "A" and two leads,
 * plus ticks at the two terminals (pal[0], pal[16]). Then the selection
 * frame (type 5). Notes 16 §89; checked against the disassembly only. */
void VLEDraw::Draw_dianliubiao(int i)
{
    QString s;
    if (show_sign == 0) {
        int k = FOBJ(i).flag - 1;
        m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                            *bmp_fact_two_obj[i]);
        double a = fabs(FOBJ(i).d304);
        if (a < 0.0001) {
            s = "0.00";
        } else if (a > 100000000.0) {
            s = "max err";
        } else {
            char buf[20];
            gcvt(-FOBJ(i).d304, 4, buf);
            s = buf;
        }
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::black);
        m_painter.Rectangle(FOBJ(i).x - 14, FOBJ(i).y - 2,
                            FOBJ(i).x + 14, FOBJ(i).y + 6);
        m_painter.setPen(QColor(0xffff00));
        m_painter.TextOut(FOBJ(i).x - 13, FOBJ(i).y - 6, s);
    } else {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(FOBJ(i).x - 5, FOBJ(i).y + 9,
                          FOBJ(i).x + 6, FOBJ(i).y + 21);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut(FOBJ(i).x - 2, FOBJ(i).y + 7, QString("A"));
        m_painter.moveTo(FOBJ(i).x + 6, FOBJ(i).y + 15);
        m_painter.lineTo(FOBJ(i).x + 10, FOBJ(i).y + 15);
        m_painter.moveTo(FOBJ(i).x - 6, FOBJ(i).y + 15);
        m_painter.lineTo(FOBJ(i).x - 10, FOBJ(i).y + 15);
        m_painter.moveTo(FOBJ(i).x + FOBJ(i).pal[0], FOBJ(i).y + 14);
        m_painter.lineTo(FOBJ(i).x + FOBJ(i).pal[0], FOBJ(i).y + 16);
        m_painter.moveTo(FOBJ(i).x + FOBJ(i).pal[16], FOBJ(i).y + 14);
        m_painter.lineTo(FOBJ(i).x + FOBJ(i).pal[16], FOBJ(i).y + 16);
    }
    if (adjust_key == 5 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_dianyabiao — @0x56D098. Type 4, 电压表 (voltmeter): as
 * Draw_dianliubiao, but the readout is the float d296 - d288 (not
 * negated; float compare against 1e8), the sign view says "V" and ends
 * with setPenWidth(1), and the selection key is 4. Notes 16 §89;
 * checked against the disassembly only. */
void VLEDraw::Draw_dianyabiao(int i)
{
    QString s;
    if (show_sign == 0) {
        int k = FOBJ(i).flag - 1;
        m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                            *bmp_fact_two_obj[i]);
        float v = FOBJ(i).d296 - FOBJ(i).d288;
        if (fabs(v) < 0.0001) {
            s = "0.00";
        } else if (fabs(v) > 100000000.0f) {
            s = "max err";
        } else {
            char buf[20];
            gcvt(v, 4, buf);
            s = buf;
        }
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::black);
        m_painter.Rectangle(FOBJ(i).x - 14, FOBJ(i).y - 2,
                            FOBJ(i).x + 14, FOBJ(i).y + 6);
        m_painter.setPen(QColor(0xffff00));
        m_painter.TextOut(FOBJ(i).x - 13, FOBJ(i).y - 6, s);
    } else {
        m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        m_painter.setBrush(Qt::NoBrush);
        m_painter.Ellipse(FOBJ(i).x - 5, FOBJ(i).y + 9,
                          FOBJ(i).x + 6, FOBJ(i).y + 21);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut(FOBJ(i).x - 2, FOBJ(i).y + 7, QString("V"));
        m_painter.moveTo(FOBJ(i).x + 6, FOBJ(i).y + 15);
        m_painter.lineTo(FOBJ(i).x + 10, FOBJ(i).y + 15);
        m_painter.moveTo(FOBJ(i).x - 6, FOBJ(i).y + 15);
        m_painter.lineTo(FOBJ(i).x - 10, FOBJ(i).y + 15);
        m_painter.moveTo(FOBJ(i).x + FOBJ(i).pal[0], FOBJ(i).y + 14);
        m_painter.lineTo(FOBJ(i).x + FOBJ(i).pal[0], FOBJ(i).y + 16);
        m_painter.moveTo(FOBJ(i).x + FOBJ(i).pal[16], FOBJ(i).y + 14);
        m_painter.lineTo(FOBJ(i).x + FOBJ(i).pal[16], FOBJ(i).y + 16);
        m_painter.setPenWidth(1);
    }
    if (adjust_key == 4 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        int k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}
/* drawZhuShi — @0x56D85C (4704 B). Draws one note (注释) line by line
 * (str_bl_to_str of each lines[k], converted to GBK) in the note's
 * colour (+24), at (dx + x, dy + y + |w28 * 1.1 * (k + 1)|). Inside a
 * line, runs of ordinary characters are drawn together. Exceptions:
 *  - '+'/'-' after a non-space and followed by ' ', NUL, '+' or '-' are
 *    raised by a quarter of the text height (ionic charges);
 *  - a digit after a non-space is raised the same way when '+'/'-'
 *    follows, or lowered by height/1.5 after a letter, ']' or ')'
 *    (chemical subscripts);
 *  - GBK A8 54 ('═') becomes "══" with the following word centred
 *    6 px above it (reaction conditions);
 *  - anything else is drawn plainly.
 * The widest line is stored in +12. A selected note (sel) with lines
 * gets a red frame of +12 x +16. Notes 16 §90; checked against the
 * disassembly only. */
QString str_bl_to_str(const QString& s);   /* vlcal.cpp */
void VLEDraw::drawZhuShi(ZHU_SHI_S& z, bool sel, int dx, int dy)
{
    QString t;
    QString line;
    m_painter.setBrush(Qt::NoBrush);
    m_painter.setPen(QColor((QRgb)z.w24));
    int k = 0;
    int maxw = 0;
    while (k < z.lines.count()) {
        line = str_bl_to_str(z.lines[k]);
        char buf[1000];
        strcpy(buf, QTextCodec::codecForName("GBK", 0)->fromUnicode(line));
        k++;
        int len = strlen(buf);
        char tok[1000];
        tok[0] = 0;
        int y = (int)(z.y + fabs(z.w28 * 1.1 * k) + dy);
        int x = dx + z.x;
        int n = 0;
        int j = 0;
        while (j < len) {
            char c = buf[j];
            if (!(c == '\xa8' && buf[j + 1] == 'T')
                && c != '+' && c != '-' && !(c >= '0' && c <= '9')) {
                tok[n] = c;
                tok[n + 1] = 0;
                n++;
                j++;
                continue;
            }
            if (n != 0) {
                t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                m_painter.drawText(x, y, t);
                x += m_painter.TextWidth(t);
                tok[0] = 0;
            }
            if (c == '+' || c == '-') {
                if (j == 0 || buf[j - 1] == ' '
                    || (buf[j + 1] != ' ' && buf[j + 1] != 0
                        && buf[j + 1] != '+' && buf[j + 1] != '-'))
                    goto plain;
                goto raised;
            } else if (c >= '0' && c <= '9') {
                if (j != 0 && buf[j - 1] != ' ') {
                    char p = buf[j - 1];
                    if (buf[j + 1] == '+' || buf[j + 1] == '-')
                        goto raised;
                    if ((p >= 'A' && p <= 'Z') || (p >= 'a' && p <= 'z') || p == ']' || p == ')') {
                        tok[0] = c;
                        tok[1] = 0;
                        t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                        m_painter.drawText(x, (int)(y + fabs((double)m_painter.TextHeight()) / 1.5), t);
                        x += m_painter.TextWidth(t);
                        j++;
                        n = 0;
                        tok[0] = 0;
                        continue;
                    }
                }
            plain:
                tok[0] = c;
                tok[1] = 0;
                t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                m_painter.drawText(x, y, t);
                goto next;
            raised:
                tok[0] = c;
                tok[1] = 0;
                t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                m_painter.drawText(x, (int)(y + fabs((double)m_painter.TextHeight()) * -0.25), t);
                goto next;
            } else {
                /* 0xA8 'T' — the reaction sign "══" (GBK A8 54 twice) with the
                 * following word centred above it. */
                m_painter.drawText(x, y, tr("\xa8T\xa8T"));
                int w = m_painter.TextWidth(tr("\xa8T\xa8T"));
                int jj = j + 2;
                int m = 0;
                if (jj < len && (tok[0] = buf[j + 3]) != ' ') {
                    char* q = &buf[j + 3];
                    for (;;) {
                        jj++;
                        m++;
                        if (jj >= len)
                            break;
                        char cc = *++q;
                        tok[m] = cc;
                        if (cc == ' ')
                            break;
                    }
                }
                tok[m] = 0;
                t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
                int tw = m_painter.TextWidth(t);
                x += w;
                m_painter.drawText((x - w) + (w - tw) / 2, (int)(y - 6.0), t);
                j = jj + 1;
                n = 0;
                continue;
            }
        next:
            x += m_painter.TextWidth(t);
            j++;
            n = 0;
            tok[0] = 0;
        }
        if (n != 0) {
            t = QTextCodec::codecForName("GBK", 0)->toUnicode(tok);
            m_painter.drawText(x, y, t);
            x += m_painter.TextWidth(t);
            tok[0] = 0;
        }
        int lw = x - (dx + z.x);
        if (lw > maxw)
            maxw = lw;
    }
    z.w12 = maxw;
    if (sel && z.lines.count() != 0) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        m_painter.Rectangle(dx + z.x - 2, dy + z.y,
                            dx + z.x + 1 + z.w12, dy + z.y + z.w16);
    }
}

/* Draw_zhu_shi_s — @0x56EABC (260 B). Every note in the used prefix,
 * highlighted when it is the selected note (adjust_key 1000).
 * Notes 16 §89. */
void VLEDraw::Draw_zhu_shi_s()
{
    for (int i = 0; i < 100; i++) {
        if (ZSS(i).flag == 0)
            return;
        int sel = adjust_key == 1000 ? (i == just_obj_no) : 0;   /* an int
                                   * temporary: the vendor's xor operand order */
        drawZhuShi(ZSS(i), sel, 0, 0);
    }
}

/* THE 15 Draw_* MEMBERS redraw() calls (8gBJ — STUBBED; the bottom-up
 * reconstruction fills them — the leaf helpers + the members' bodies land
 * in the VLEDraw rounds). The addresses + sizes: the vledraw.h
 * declarations. */
void VLEDraw::Draw_pic()
{
    /* @0x55d7d8 (416 B — DECODED + IMPLEMENTED, round 8gBM). The PICTURE
     * drawer — redraw()'s step 3. The 200-entry 16-B pic walker
     * (@0x648934; the per-entry layout {QImage*@0, cx@4, cy@8, flag@12}):
     *   s1 = i; s2 = this+40 (the m_painter member); s3 = &pic[i][0];
     *   s0 = &pic[i][3] (s0 = s3+12 — BOTH advance +16 per iteration via
     *   branch delay slots); s4 = -1 (the sw/sh args); s5 = *[gp-20928]
     *   (the pen colour — DEAD, below).
     *   HEAD @0x55d83c: if (pic[i][3] == 0) → RETURN (the walker break —
     *   the same flag==0 pattern as zhu_shi_s/heihezi; the i == 200 bound
     *   rides the two loop tails — `li v0,200` + beq/bne).
     *   THE drawImage PATH: v0 = [pic[i][0]] (the QImage's data member —
     *   the QImageData* {ref@0, w@4, h@8}); w = data->w, h = data->h (the
     *   RAW reads == img->width()/height() — qimage.h:101-102 inline);
     *   then drawImage(cx − w/2, cy − h/2, *(QImage*)pic[i][0], 0, 0, -1,
     *   -1) ([gp−27248] = QPainter::drawImage(int, int, const QImage&,
     *   int sx=0, int sy=0, int sw=-1, int sh=-1) — qpainter.h:205; the
     *   CENTRED top-left placement; the vendor's (w + (w>>>31))>>1
     *   sign-bit idiom (srl 31 / addu / sra 1) == TRUNCATING w/2 == the
     *   C++ int division).
     *   THE HIGHLIGHT PATH (iff adjust_key == 4000 — [gp−29680], the
     *   `li v1,4000`/bne — AND just_obj_no == i — [gp−26912]):
     *     setPen(s5) ([gp−21668]); setBrush(Qt::NoBrush = 0) ([gp−27132]
     *     = setBrush(Qt::BrushStyle) — the outline-only selection frame);
     *     Rectangle(cx − w/2, cy − h/2, cx + w/2, cy + h/2) ([gp−23288] =
     *     VLPainter::Rectangle — the image's bounding box). The pen/brush
     *     state CARRIES to the next iterations (harmless — drawImage
     *     ignores them; the next highlight re-sets both).
     * THE PEN COLOUR: [gp−20928] = 0x647520 = **Qt::red** (AUDIT
     * 2026-12-18 — a loader-bound global .got entry → dynsym[2868]
     * _ZN2Qt3redE; 8gBM's "dead NULL slot" reading was wrong). The vendor
     * hoists s5 = &Qt::red to entry (@0x55d808-0x55d810) — harmless; the
     * selection frame is RED. */
    for (int i = 0; i < 200; i++) {
        if (PIC(i).flag == 0)
            break;                            /* the flag @+12 — break on 0 */
        QImage* img = PIC(i).img;    /* the QImage* (freed by free_all_data) */
        int w = img->width();                 /* data->w — the vendor's raw read */
        int h = img->height();                /* data->h */
        int cx = PIC(i).x;              /* the centre x @+4 */
        int cy = PIC(i).y;              /* the centre y @+8 */
        m_painter.drawImage(cx - w / 2, cy - h / 2, *img, 0, 0, -1, -1);
        if (adjust_key == 4000 && just_obj_no == i) {
            m_painter.setPen(Qt::red);            /* [gp−20928] = Qt::red */
            m_painter.setBrush(Qt::NoBrush);      /* 0 — the selection frame */
            m_painter.Rectangle(cx - w / 2, cy - h / 2,
                                cx + w / 2, cy + h / 2);
        }
    }
}
void VLEDraw::Draw_xianquan_and_citie(int i)
{
    /* @0x55d510 (712 B — DECODED + IMPLEMENTED, round 8gBN). The type-91
     * drawer (线圈与磁铁 — the coil-and-magnet, the electromagnetic
     * induction apparatus) — redraw()'s LOOP 1 calls it for
     * FTO_I[i].type == 91. THE MACHINE:
     *   s2 = i*8; s1 = i*32; s3 = i; s4 = fact_two_obj (@0x7677C8);
     *   s0 = this+40 (the m_painter member); the entry = FTO_I +
     *   (i*8 + i*32 − i)*8 = FTO_I + i*312 — the compiler's i*39*8
     *   index arithmetic (the 78-int stride).
     *   ref = FTO_I + (i*39 + (e[2]−1))*8 = e + (flag−1)*2 ints
     *   (ref == e when flag(e[2]) == 1 — the normal claim value);
     *   dx = ref's word@168 (the half-width), dy = ref's word@172 (the
     *   half-height).
     *   IMAGE 1 (the MAGNET 磁铁): THE CHECK @0x55d558-574: the lwc1 pair
     *   (f2←W@272, f3←W@276) + c.le.d(0.0, f2) + bc1f ⟺
     *   (*(double*)(e+272) >= 0.0) — the lwc1-pair = the double convention
     *   (the findObject type-84 precedent, vlecanvasview.cpp:4192). BOTH
     *   arms share the position chain: 46802021 after lwc1(W@24) =
     *   **cvt.d.w** (fmt field 20 = W — an INT→double convert; AUDIT
     *   2026-12-18: 8gBN read it as cvt.d.s, i.e. (double)*(float*), which
     *   is encoding 46002021) = (double)e[6] — the int y, the same field
     *   IMAGE 2 uses — then sub.d − *(double*)(e+256); the FCR dance + cvt.w.d + mfc1 =
     *   the (int) TRUNCATION (as in find_obj_to_move's segment test);
     *   x = e[5] (word@20) − 16. Then drawImage(x, y, img, 0, 0, -1, -1)
     *   ([gp−27248]) — img = bmp_citie0 (0x6485A4) THEN / bmp_citie1
     *   (0x6485A8) ELSE — the GOT slots hold the OBJECT addresses (the
     *   4-B dynsym OBJECTs == sizeof(QImage), the one `QImageData *data`
     *   member; the runtime-loaded source family — §38ld's blocker, the
     *   garbage file words, the null mirror).
     *   IMAGE 2 (the COIL 线圈): CHECK 2 (the same shape): the pair
     *   (W@264, W@268) + c.le.d ⟺ (*(double*)(e+264) >= 0.0); the
     *   position x2 = e[5] − dx, y2 = e[6] − dy **+ 1** (the vendor's
     *   `addiu a2,a2,1` in the call's delay slot @0x55d670, both arms);
     *   img = bmp_xianquan0 (0x64859C) THEN / bmp_xianquan1 (0x6485A0)
     *   ELSE.
     *   THE HIGHLIGHT (iff adjust_key == **91** — [gp−29680], the
     *   `li v1,91` — THE TYPE-91 MARKER, NOT Draw_pic's 4000 — AND
     *   just_obj_no == i — [gp−26912]): setBrush(Qt::NoBrush) → setPen
     *   (Qt::red — [gp−20928], loader-bound; AUDIT 2026-12-18)
     *   → Rectangle(e[5]−dx, e[6]−dy, e[5]+dx, e[6]+dy) — the
     *   selection frame around the coil's rect (no +1 here).
     *   Every field is read through FOBJ(i) after each call, as the
     *   vendor re-addresses the record (2026-12-19). */
    /* The record is re-addressed after every call, as in the vendor.
     * dx/dy (the coil half-size) sit at pal[32 + 2*k] and pal[33 + 2*k]
     * with k = flag - 1 (a local, as in Draw_dianyuan: it keeps the -1
     * in the index). */

    /* IMAGE 1, the magnet: the sign of d272 picks citie0/citie1. */
    if (FOBJ(i).d272 >= 0.0)
        m_painter.drawImage(FOBJ(i).x - 16, (int)(FOBJ(i).y - FOBJ(i).d256),
                            bmp_citie0, 0, 0, -1, -1);
    else
        m_painter.drawImage(FOBJ(i).x - 16, (int)(FOBJ(i).y - FOBJ(i).d256),
                            bmp_citie1, 0, 0, -1, -1);

    /* IMAGE 2, the coil: the sign of d264 picks xianquan0/xianquan1;
     * y is one pixel below the top of the coil rectangle. */
    int k;
    if (FOBJ(i).d264 >= 0.0) {
        k = FOBJ(i).flag - 1;
        m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                            bmp_xianquan0, 0, 0, -1, -1);
    } else {
        k = FOBJ(i).flag - 1;
        m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                            bmp_xianquan1, 0, 0, -1, -1);
    }

    /* The selection frame around the coil (type-91 marker). */
    if (adjust_key == 91 && just_obj_no == i) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}
/* Draw_06_3abiao — @0x56EC88 (2392 B). The 0.6/3 A 安培表 (two-range
 * ammeter) records in fact_06_3abiao (200 × 144 B; p walks +32, the
 * state, 0 ends the list; p[-7]/p[-6] are x/y). Normal view: the bitmap
 * for state 1/2 and a red 30 px needle from (x - 1, y + 8) at
 * 143.664 - ((d112 - d88) / d16 / 3 * 107.328) degrees (float steps),
 * clamped to 30..150. Sign view: a circled "A", leads and three ticks.
 * Then the selection frame (adjust_key 51) and, outside show_sign mode,
 * the three terminal dots (+44/+48, +68/+72, +80/+84) with the pen and
 * brush restored. Notes 16 §89; checked against the disassembly only. */
extern QImage bmp_06_3liu;        /* vlecanvasview.cpp */
extern QImage bmp_06_3liu2;
#define AB(i) (((int (*)[36])fact_06_3abiao)[i])
void VLEDraw::Draw_06_3abiao()
{
    for (int i = 0; i < 200; i++) {
        if (AB(i)[8] == 0)
            return;
        if (show_sign == 0) {
            if (AB(i)[8] == 1)
                m_painter.drawImage(AB(i)[1] - 30, AB(i)[2] - 27, bmp_06_3liu);
            else if (AB(i)[8] == 2)
                m_painter.drawImage(AB(i)[1] - 30, AB(i)[2] - 27, bmp_06_3liu2);
            float v = (*(double*)&AB(i)[28] - *(double*)&AB(i)[22]) / *(double*)&AB(i)[4];
            float d = v / 3.0 * 107.328;
            float ang = 143.664 - d;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;       /* 150 degrees */
            else if (ang < 30)
                rad = 0.5235987755982988;       /* 30 degrees */
            else
                rad = ang * 3.141592653589793 / 180.0;
            double cx = cos(rad) * 60.0 / 2;
            double sy = sin(rad) * 60.0 / 2;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(AB(i)[1] - 1, AB(i)[2] + 8);
            m_painter.lineTo((int)((float)cx + (float)(AB(i)[1] - 1)),
                             (int)((float)(AB(i)[2] + 8) - (float)sy));
        } else {
            m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
            m_painter.setBrush(Qt::NoBrush);
            m_painter.Ellipse(AB(i)[1] - 13, AB(i)[2] + 18, AB(i)[1] - 1, AB(i)[2] + 30);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(AB(i)[1] - 10, AB(i)[2] + 15, QString("A"));
            m_painter.moveTo(AB(i)[1] - 1, AB(i)[2] + 24);
            m_painter.lineTo(AB(i)[1] + 20, AB(i)[2] + 24);
            m_painter.moveTo(AB(i)[1] - 13, AB(i)[2] + 24);
            m_painter.lineTo(AB(i)[1] - 21, AB(i)[2] + 24);
            m_painter.moveTo(AB(i)[1] - 18, AB(i)[2] + 23);
            m_painter.lineTo(AB(i)[1] - 18, AB(i)[2] + 25);
            m_painter.moveTo(AB(i)[1] + 3, AB(i)[2] + 23);
            m_painter.lineTo(AB(i)[1] + 3, AB(i)[2] + 25);
            m_painter.moveTo(AB(i)[1] + 16, AB(i)[2] + 23);
            m_painter.lineTo(AB(i)[1] + 16, AB(i)[2] + 25);
        }
        if (adjust_key == 51 && i == just_obj_no) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            m_painter.Rectangle(AB(i)[1] - 30, AB(i)[2] - 27, AB(i)[1] + 30, AB(i)[2] + 27);
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.setPenWidth(1);
            m_painter.Ellipse(AB(i)[1] + AB(i)[11] - 3, AB(i)[2] + AB(i)[12] - 3,
                              AB(i)[1] + AB(i)[11] + 3, AB(i)[2] + AB(i)[12] + 3);
            m_painter.Ellipse(AB(i)[1] + AB(i)[17] - 3, AB(i)[2] + AB(i)[18] - 3,
                              AB(i)[1] + AB(i)[17] + 3, AB(i)[2] + AB(i)[18] + 3);
            m_painter.Ellipse(AB(i)[1] + AB(i)[20] - 3, AB(i)[2] + AB(i)[21] - 3,
                              AB(i)[1] + AB(i)[20] + 3, AB(i)[2] + AB(i)[21] + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}

/* Draw_3_15vbiao — @0x56F5E0. The 3/15 V 伏特表 (two-range voltmeter)
 * records in fact_3_15vbiao: as Draw_06_3abiao, but the needle reading is
 * d96 - d88 (no division by d16), the bitmaps are bmp_3_15ya/ya2, the
 * sign view says "V" (1 px lower) and ends with setPenWidth(1), and the
 * selection key is 41. Notes 16 §89; checked against the disassembly
 * only. */
extern QImage bmp_3_15ya;         /* vlecanvasview.cpp */
extern QImage bmp_3_15ya2;
#define VB(i) (((int (*)[36])fact_3_15vbiao)[i])
void VLEDraw::Draw_3_15vbiao()
{
    for (int i = 0; i < 200; i++) {
        if (VB(i)[8] == 0)
            return;
        if (show_sign == 0) {
            if (VB(i)[8] == 1)
                m_painter.drawImage(VB(i)[1] - 30, VB(i)[2] - 27, bmp_3_15ya);
            else if (VB(i)[8] == 2)
                m_painter.drawImage(VB(i)[1] - 30, VB(i)[2] - 27, bmp_3_15ya2);
            float v = *(double*)&VB(i)[24] - *(double*)&VB(i)[22];
            float d = v / 3.0 * 107.328;
            float ang = 143.664 - d;
            double rad;
            if (ang > 150)
                rad = 2.6179938779914944;       /* 150 degrees */
            else if (ang < 30)
                rad = 0.5235987755982988;       /* 30 degrees */
            else
                rad = ang * 3.141592653589793 / 180.0;
            double cx = cos(rad) * 60.0 / 2;
            double sy = sin(rad) * 60.0 / 2;
            m_painter.setPen(Qt::red);
            m_painter.moveTo(VB(i)[1] - 1, VB(i)[2] + 8);
            m_painter.lineTo((int)((float)cx + (float)(VB(i)[1] - 1)),
                             (int)((float)(VB(i)[2] + 8) - (float)sy));
        } else {
            m_painter.setPen(QPen(Qt::black, 1, Qt::SolidLine));
            m_painter.setBrush(Qt::NoBrush);
            m_painter.Ellipse(VB(i)[1] - 13, VB(i)[2] + 18, VB(i)[1] - 1, VB(i)[2] + 30);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(VB(i)[1] - 10, VB(i)[2] + 16, QString("V"));
            m_painter.moveTo(VB(i)[1] - 1, VB(i)[2] + 24);
            m_painter.lineTo(VB(i)[1] + 20, VB(i)[2] + 24);
            m_painter.moveTo(VB(i)[1] - 13, VB(i)[2] + 24);
            m_painter.lineTo(VB(i)[1] - 21, VB(i)[2] + 24);
            m_painter.moveTo(VB(i)[1] - 18, VB(i)[2] + 23);
            m_painter.lineTo(VB(i)[1] - 18, VB(i)[2] + 25);
            m_painter.moveTo(VB(i)[1] + 3, VB(i)[2] + 23);
            m_painter.lineTo(VB(i)[1] + 3, VB(i)[2] + 25);
            m_painter.moveTo(VB(i)[1] + 16, VB(i)[2] + 23);
            m_painter.lineTo(VB(i)[1] + 16, VB(i)[2] + 25);
            m_painter.setPenWidth(1);
        }
        if (adjust_key == 41 && i == just_obj_no) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            m_painter.Rectangle(VB(i)[1] - 30, VB(i)[2] - 27, VB(i)[1] + 30, VB(i)[2] + 27);
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.setPenWidth(1);
            m_painter.Ellipse(VB(i)[1] + VB(i)[11] - 3, VB(i)[2] + VB(i)[12] - 3,
                              VB(i)[1] + VB(i)[11] + 3, VB(i)[2] + VB(i)[12] + 3);
            m_painter.Ellipse(VB(i)[1] + VB(i)[17] - 3, VB(i)[2] + VB(i)[18] - 3,
                              VB(i)[1] + VB(i)[17] + 3, VB(i)[2] + VB(i)[18] + 3);
            m_painter.Ellipse(VB(i)[1] + VB(i)[20] - 3, VB(i)[2] + VB(i)[21] - 3,
                              VB(i)[1] + VB(i)[20] + 3, VB(i)[2] + VB(i)[21] + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}

/* Draw_diandeng — @0x570EA0. Type 6, 电灯 (lamp). A current above the
 * rating (|d304| > d248) burns it out: +16 = 1 and need_redo. Outside
 * show_sign mode the picture is rebuilt via objmap from bmp_deng[10]
 * (burnt) or bmp_deng[n], n = (int)(|U * I| * d264 / d256) clamped to
 * 0..9, with U = d296 - d288 and the power product as a float; then
 * makeFactImageTurn2. Then the bitmap; with the +12 show flag the labels
 * "额定电压: <sqrt(d232 * d256), gcvt 4 digits> 伏特",
 * "额定功率: <d256> 瓦特" and "最大电流: <d248> 安培"; and the selection
 * frame (type 6). Notes 16 §89; checked against the disassembly only. */
extern QImage bmp_deng[11];      /* vlecanvasview.cpp — 0..9 brightness, 10 burnt */
void VLEDraw::Draw_diandeng(int i)
{
    if (fabs(FOBJ(i).d304) > FOBJ(i).d248) {
        need_redo = 1;
        FOBJ(i).w16 = 1;
    }
    if (show_sign == 0) {
        if (FOBJ(i).w16 == 1) {
            objmap = bmp_deng[10].copy();
        } else {
            double w = fabs((FOBJ(i).d296 - FOBJ(i).d288) * FOBJ(i).d304);
            float p = w;
            int n = (int)(p * FOBJ(i).d264 / FOBJ(i).d256);
            if (n > 9)
                n = 9;
            else if (n < 0)
                n = 0;
            objmap = bmp_deng[n].copy();
        }
        makeFactImageTurn2(i, 1);
    }
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        char buf[20];
        gcvt(sqrt(FOBJ(i).d232 * FOBJ(i).d256), 4, buf);
        s = buf;
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 45, tr("\xb6\xee\xb6\xa8\xb5\xe7\xd1\xb9") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));   /* 额定电压 ... 伏特 */
        s = QString::number(FOBJ(i).d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb6\xee\xb6\xa8\xb9\xa6\xc2\xca") + ": " + s
                                  + " " + tr("\xcd\xdf\xcc\xd8"));   /* 额定功率 ... 瓦特 */
        s = QString::number(FOBJ(i).d248, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xd7\xee\xb4\xf3\xb5\xe7\xc1\xf7") + ": " + s
                                  + " " + tr("\xb0\xb2\xc5\xe0"));   /* 最大电流 ... 安培 */
    }
    if (adjust_key == 6 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_hdbzq — @0x572978 (5584 B). The 滑动变阻器 (slide rheostat)
 * records in fact_hdbzq (50 x 224 B; p walks the +12 flag, so p[-2]/
 * p[-1] are x/y, p[1] the show flag, d24 = total resistance, d40 = the
 * slider position 0..1). First, every record's four terminal offsets
 * (+100/+116/+132/+148) are set for the current view. Then, up to the
 * first unused record (vendor: return, not skip):
 *  - normal view: bmp_hdbzq at (x - 48, y - 19); sign view: the
 *    resistor box, leads, ticks and the slider arrow at
 *    x + ((int)(float)(d40 * 60) * 97 - 3007) / 193;
 *  - with the show flag: 总阻值: R 欧姆 and 滑片位置:P% in blue;
 *  - normal view: the slider image bmp_hk at
 *    x + ((int)(float)(d40 * 93) * 97 - 5141) / 193 and the four
 *    terminal dots (pen and brush restored);
 *  - the red selection frame (adjust_key 12).
 * Notes 16 §90; checked against the disassembly only. */
extern QImage bmp_hdbzq;          /* vlecanvasview.cpp */
extern QImage bmp_hk;
void VLEDraw::Draw_hdbzq()
{
    for (int* t = &fact_hdbzq[25]; t != &fact_hdbzq[25 + 50 * 56]; t += 56) {
        if (show_sign == 0) {
            t[0] = -47;  t[1] = -13;
            t[4] = 47;   t[5] = -13;
            t[8] = -23;  t[9] = 11;
            t[12] = 24;  t[13] = 11;
        } else if (show_sign == 1) {
            t[0] = -31;  t[1] = -8;
            t[4] = 31;   t[5] = -8;
            t[8] = -31;  t[9] = 3;
            t[12] = 31;  t[13] = 3;
        }
    }
    int* p = &fact_hdbzq[3];
    for (int i = 0; i < 50; i++, p += 56) {
        if (*p == 0)
            return;
        if (show_sign == 0) {
            m_painter.drawImage(p[-2] - 48, p[-1] - 19, bmp_hdbzq);
        } else {
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPenWidth(2);
            m_painter.Rectangle(p[-2] - 16, p[-1] - 1, p[-2] + 16, p[-1] + 8);
            m_painter.moveTo(p[-2] - 34, p[-1] - 8);
            m_painter.lineTo(p[-2] + 34, p[-1] - 8);
            m_painter.moveTo(p[-2] - 34, p[-1] + 3);
            m_painter.lineTo(p[-2] - 16, p[-1] + 3);
            m_painter.moveTo(p[-2] + 34, p[-1] + 3);
            m_painter.lineTo(p[-2] + 16, p[-1] + 3);
            m_painter.moveTo(p[-2] - 31, p[-1] - 9);
            m_painter.lineTo(p[-2] - 31, p[-1] - 7);
            m_painter.moveTo(p[-2] + 31, p[-1] - 9);
            m_painter.lineTo(p[-2] + 31, p[-1] - 7);
            m_painter.moveTo(p[-2] + 31, p[-1] + 4);
            m_painter.lineTo(p[-2] + 31, p[-1] + 2);
            m_painter.moveTo(p[-2] - 31, p[-1] + 4);
            m_painter.lineTo(p[-2] - 31, p[-1] + 2);
            float f = *(double*)&p[7] * 60.0;
            int sx = ((int)f * 97 - 3007) / 193 + p[-2];
            m_painter.moveTo(sx, p[-1] - 8);
            m_painter.lineTo(sx, p[-1] - 1);
            m_painter.moveTo(sx, p[-1] - 1);
            m_painter.lineTo(sx - 2, p[-1] - 4);
            m_painter.moveTo(sx, p[-1] - 1);
            m_painter.lineTo(sx + 2, p[-1] - 4);
            m_painter.setPenWidth(1);
        }
        if (p[1] == 1) {
            QString s = QString::number(*(double*)&p[3], 'g', 6);
            m_painter.setPen(Qt::blue);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(p[-2] - bmp_hdbzq.width() / 2,
                              p[-1] - bmp_hdbzq.height() / 2 - 2 * m_painter.TextHeight(),
                              tr("\xd7\xdc\xd7\xe8\xd6\xb5") + ": " + s + " " + tr("\xc5\xb7\xc4\xb7"));
            s = QString::number(*(double*)&p[7] * 100.0, 'g', 6);
            m_painter.setPen(Qt::blue);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(p[-2] - bmp_hdbzq.width() / 2,
                              p[-1] - bmp_hdbzq.height() / 2 - m_painter.TextHeight(),
                              tr("\xbb\xac\xc6\xac\xce\xbb\xd6\xc3:") + s + "%");
        }
        if (show_sign == 0) {
            float f = *(double*)&p[7] * 93.0;
            m_painter.drawImage(((int)f * 97 - 5141) / 193 + p[-2], p[-1] - 17, bmp_hk);
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.Ellipse(p[-2] + p[22] - 3, p[-1] + p[23] - 3,
                              p[-2] + p[22] + 3, p[-1] + p[23] + 3);
            m_painter.Ellipse(p[-2] + p[26] - 3, p[-1] + p[27] - 3,
                              p[-2] + p[26] + 3, p[-1] + p[27] + 3);
            m_painter.Ellipse(p[-2] + p[30] - 3, p[-1] + p[31] - 3,
                              p[-2] + p[30] + 3, p[-1] + p[31] + 3);
            m_painter.Ellipse(p[-2] + p[34] - 3, p[-1] + p[35] - 3,
                              p[-2] + p[34] + 3, p[-1] + p[35] + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
        if (adjust_key == 12 && just_obj_no == i) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            int* r = (int*)((char*)fact_hdbzq + i * 224);
            m_painter.Rectangle(r[1] - 48, r[2] - 19, r[1] + 48, r[2] + 19);
        }
    }
}

/* Draw_dcjdq — @0x573F48 (6016 B). The 电磁继电器 (relay) records in
 * fact_dcjdq (50 x 136 B; p walks the +12 flag: p[-2]/p[-1] = x/y,
 * p[1] the show flag, p[2] the armature state, d24 = coil resistance,
 * d32 = pull-in current, d128 = coil current). Up to the first unused
 * record (vendor: return):
 *  - the armature pulls in when |d128| >= d32 and drops out below it;
 *    each change sets need_redo;
 *  - normal view: bmp_dcjdq0/1 at (x - 21, y - 14); sign view: the coil
 *    and contacts, the same lines for both states, drawn 2 px wide when
 *    pulled in;
 *  - with the show flag: 线圈电阻: R 欧姆 and 吸合电流:I安培 in blue;
 *  - the selection frame (adjust_key 81);
 *  - normal view: four terminal dots (+44/+48, +56/+60, +72/+76,
 *    +84/+88), pen and brush restored.
 * Notes 16 §90; checked against the disassembly only. */
extern int fact_dcjdq[];         /* vlecanvasview.cpp — 50 x 136 B */
extern QImage bmp_dcjdq0;         /* vlecanvasview.cpp */
extern QImage bmp_dcjdq1;
void VLEDraw::Draw_dcjdq()
{
    int* p = &fact_dcjdq[3];
    for (int i = 0; i < 50; i++, p += 34) {
        if (*p == 0)
            return;
        if (fabs(*(double*)&p[29]) >= *(double*)&p[5]) {
            if (p[2] == 0) {
                need_redo = 1;
                p[2] = 1;
            }
        } else {
            if (p[2] == 1) {
                p[2] = 0;
                need_redo = 1;
            }
        }
        if (p[2] == 0) {
            if (show_sign == 0) {
                m_painter.drawImage(p[-2] - 21, p[-1] - 14, bmp_dcjdq0);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.Rectangle(p[-2], p[-1] - 4, p[-2] + 16, p[-1] + 10);
                m_painter.moveTo(p[-2] + 13, p[-1] - 1);
                m_painter.lineTo(p[-2] + 21, p[-1] - 1);
                m_painter.moveTo(p[-2] + 13, p[-1] + 6);
                m_painter.lineTo(p[-2] + 21, p[-1] + 6);
                m_painter.moveTo(p[-2] + 2, p[-1] - 1);
                m_painter.lineTo(p[-2] - 17, p[-1] - 1);
                m_painter.moveTo(p[-2] + 2, p[-1] + 6);
                m_painter.lineTo(p[-2] - 5, p[-1] + 6);
                m_painter.moveTo(p[-2] + 3, p[-1] - 1);
                m_painter.lineTo(p[-2] + 3, p[-1] + 6);
                m_painter.moveTo(p[-2] - 17, p[-1] - 1);
                m_painter.lineTo(p[-2] - 17, p[-1] + 15);
                m_painter.moveTo(p[-2] - 5, p[-1] + 6);
                m_painter.lineTo(p[-2] - 5, p[-1] + 15);
                m_painter.moveTo(p[-2] + 19, p[-1] - 2);
                m_painter.lineTo(p[-2] + 19, p[-1]);
                m_painter.moveTo(p[-2] + 19, p[-1] + 5);
                m_painter.lineTo(p[-2] + 19, p[-1] + 7);
                m_painter.moveTo(p[-2] - 18, p[-1] + 13);
                m_painter.lineTo(p[-2] - 16, p[-1] + 13);
                m_painter.moveTo(p[-2] - 6, p[-1] + 13);
                m_painter.lineTo(p[-2] - 4, p[-1] + 13);
            }
        } else if (p[2] == 1) {
            if (show_sign == 0) {
                m_painter.drawImage(p[-2] - 21, p[-1] - 14, bmp_dcjdq1);
            } else {
                m_painter.setPen(Qt::black);
                m_painter.setBrush(Qt::NoBrush);
                m_painter.setPenWidth(2);
                m_painter.Rectangle(p[-2], p[-1] - 4, p[-2] + 16, p[-1] + 10);
                m_painter.moveTo(p[-2] + 13, p[-1] - 1);
                m_painter.lineTo(p[-2] + 21, p[-1] - 1);
                m_painter.moveTo(p[-2] + 13, p[-1] + 6);
                m_painter.lineTo(p[-2] + 21, p[-1] + 6);
                m_painter.moveTo(p[-2] + 2, p[-1] - 1);
                m_painter.lineTo(p[-2] - 17, p[-1] - 1);
                m_painter.moveTo(p[-2] + 2, p[-1] + 6);
                m_painter.lineTo(p[-2] - 5, p[-1] + 6);
                m_painter.moveTo(p[-2] + 3, p[-1] - 1);
                m_painter.lineTo(p[-2] + 3, p[-1] + 6);
                m_painter.moveTo(p[-2] - 17, p[-1] - 1);
                m_painter.lineTo(p[-2] - 17, p[-1] + 15);
                m_painter.moveTo(p[-2] - 5, p[-1] + 6);
                m_painter.lineTo(p[-2] - 5, p[-1] + 15);
                m_painter.moveTo(p[-2] + 19, p[-1] - 2);
                m_painter.lineTo(p[-2] + 19, p[-1]);
                m_painter.moveTo(p[-2] + 19, p[-1] + 5);
                m_painter.lineTo(p[-2] + 19, p[-1] + 7);
                m_painter.moveTo(p[-2] - 18, p[-1] + 13);
                m_painter.lineTo(p[-2] - 16, p[-1] + 13);
                m_painter.moveTo(p[-2] - 6, p[-1] + 13);
                m_painter.lineTo(p[-2] - 4, p[-1] + 13);
                m_painter.setPenWidth(1);
            }
        }
        if (p[1] == 1) {
            QString s = QString::number(*(double*)&p[3], 'g', 6);
            m_painter.setPen(Qt::blue);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(p[-2] - 20, p[-1] - 35,
                              tr("\xcf\xdf\xc8\xa6\xb5\xe7\xd7\xe8") + ": " + s + " " + tr("\xc5\xb7\xc4\xb7"));
            s = QString::number(*(double*)&p[5], 'g', 6);
            m_painter.setPen(Qt::blue);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut(p[-2] - 20, p[-1] - 22,
                              tr("\xce\xfc\xba\xcf\xb5\xe7\xc1\xf7:") + s + tr("\xb0\xb2\xc5\xe0"));
        }
        if (adjust_key == 81 && i == just_obj_no) {
            m_painter.setBrush(Qt::NoBrush);
            m_painter.setPen(Qt::red);
            m_painter.Rectangle(p[-2] - 21, p[-1] - 14, p[-2] + 21, p[-1] + 14);
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            m_painter.setPenWidth(1);
            m_painter.Ellipse(p[-2] + p[8] - 3, p[-1] + p[9] - 3,
                              p[-2] + p[8] + 3, p[-1] + p[9] + 3);
            m_painter.Ellipse(p[-2] + p[11] - 3, p[-1] + p[12] - 3,
                              p[-2] + p[11] + 3, p[-1] + p[12] + 3);
            m_painter.Ellipse(p[-2] + p[15] - 3, p[-1] + p[16] - 3,
                              p[-2] + p[15] + 3, p[-1] + p[16] + 3);
            m_painter.Ellipse(p[-2] + p[18] - 3, p[-1] + p[19] - 3,
                              p[-2] + p[18] + 3, p[-1] + p[19] + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}

/* Draw_qiege_and_jinshugan — @0x5756C8 (20380 B). Type 92, 切割与金属杆
 * (a metal rod sliding on rails through a magnetic field). The rails
 * bitmap is bmp_qiege0 for d264 >= 0 and bmp_qiege1 otherwise; the rod
 * bmp_jinshugan sits d256 pixels along (5..118, wrapping). At most every
 * 100 clock() ticks / 1000 (s_qiegeTime[i]) the rod moves by half the
 * speed d272, clamped as below. A current arrow "I" points down/up for
 * d304 > 1e-4 / < -1e-4. The show flag selects the readouts:
 * 2 = the Ampere force F = d264 * d304 * d280 ("金属杆受到的安培力 = .. 牛顿",
 * an "F" arrow), 3 = the speed ("金属杆的速度 = .. 米/秒", a "V" arrow)
 * and the force, 1 = the speed only. Vendor quirk kept: show == 3 sets
 * the pen and moves three times before the speed arrow (a red moveTo to
 * y + 10, then two blue ones to y - 10). Selection key 92. Notes 16 §90;
 * checked against the disassembly only. */
extern QImage bmp_qiege0;         /* vlecanvasview.cpp */
extern QImage bmp_qiege1;
extern QImage bmp_jinshugan;
#define QG_X0 (FOBJ(i).x - FOBJ(i).pal[32 + 2 * (FOBJ(i).flag - 1)])
void VLEDraw::Draw_qiege_and_jinshugan(int i)
{
    int k = FOBJ(i).flag - 1;
    if (FOBJ(i).d264 >= 0)
        m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1, bmp_qiege0);
    else
        m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1, bmp_qiege1);
    k = FOBJ(i).flag - 1;
    m_painter.drawImage((int)(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k] + FOBJ(i).d256),
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 3, bmp_jinshugan);
    /* the rod's step: half the speed d272, clamped to +-20 and lifted to
     * +-1 when between 0.01 and 1 in size */
    float v = FOBJ(i).d272 * 0.5;
    if (v > 20)
        v = 20;
    else if (v < -20)
        v = -20;
    else if (fabs(v) < 1 && fabs(v) > 0.01) {
        if (v > 0)
            v = 1;
        else if (v < 0)
            v = -1;
    }
    clock_t now = clock();
    float dt = (double)(now - s_qiegeTime[i]) / 1000;
    if (dt >= 100) {
        s_qiegeTime[i] = now;
        FOBJ(i).d256 += v;
    }
    /* the rod runs between 5 and 118 and wraps around */
    if (FOBJ(i).d256 > 118)
        FOBJ(i).d256 = 5;
    else if (FOBJ(i).d256 < 5)
        FOBJ(i).d256 = 118;
    m_painter.setPen(QColor(0, 0, 0));
    /* the current arrow on the rod */
    if (FOBJ(i).d304 > 0.0001) {
        m_painter.moveTo((int)(QG_X0 - 10 + FOBJ(i).d256 + 2), FOBJ(i).y - 15);
        m_painter.lineTo((int)(QG_X0 - 10 + FOBJ(i).d256 + 2), FOBJ(i).y + 15);
        m_painter.moveTo((int)(QG_X0 - 10 + FOBJ(i).d256 + 2), FOBJ(i).y + 15);
        m_painter.lineTo((int)(QG_X0 - 13 + FOBJ(i).d256 + 2), FOBJ(i).y + 5);
        m_painter.moveTo((int)(QG_X0 - 10 + FOBJ(i).d256 + 2), FOBJ(i).y + 15);
        m_painter.lineTo((int)(QG_X0 - 7 + FOBJ(i).d256 + 2), FOBJ(i).y + 5);
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut((int)(QG_X0 - 18 + FOBJ(i).d256), FOBJ(i).y - 5, "I");
    } else if (FOBJ(i).d304 < -0.0001) {
        m_painter.moveTo((int)(QG_X0 - 10 + FOBJ(i).d256 + 2), FOBJ(i).y + 15);
        m_painter.lineTo((int)(QG_X0 - 10 + FOBJ(i).d256 + 2), FOBJ(i).y - 15);
        m_painter.moveTo((int)(QG_X0 - 10 + FOBJ(i).d256 + 2), FOBJ(i).y - 15);
        m_painter.lineTo((int)(QG_X0 - 13 + FOBJ(i).d256 + 2), FOBJ(i).y - 5);
        m_painter.moveTo((int)(QG_X0 - 10 + FOBJ(i).d256 + 2), FOBJ(i).y - 15);
        m_painter.lineTo((int)(QG_X0 - 7 + FOBJ(i).d256 + 2), FOBJ(i).y - 5);
        m_painter.setPen(Qt::black);
        m_painter.setBrush(Qt::NoBrush);
        m_painter.TextOut((int)(QG_X0 - 18 + FOBJ(i).d256), FOBJ(i).y - 5, "I");
    }
    QString s;
    char buf[50];
    if (FOBJ(i).show == 2) {
        float f = FOBJ(i).d264 * FOBJ(i).d304 * FOBJ(i).d280;
        double F;
        if (fabs(f) < 1e-08)
            F = 0;
        else
            F = f;
        gcvt(F, 3, buf);
        s = buf;
        /* 金属杆受到的安培力 / 牛顿 */
        s = tr("\xbd\xf0\xca\xf4\xb8\xcb\xca\xdc\xb5\xbd\xb5\xc4\xb0\xb2\xc5\xe0\xc1\xa6") + " = " + s + " " + tr("\xc5\xa3\xb6\xd9");
        m_painter.setPen(Qt::blue);
        m_painter.setPen(QColor(200, 0, 0));
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                          FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, s);
        m_painter.setPen(QColor(250, 0, 0));
        m_painter.moveTo((int)(QG_X0 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
        if (F > 1e-08) {
            m_painter.lineTo((int)(QG_X0 + 40 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
            m_painter.lineTo((int)(QG_X0 + 30 + FOBJ(i).d256 + 2), FOBJ(i).y + 7);
            m_painter.moveTo((int)(QG_X0 + 40 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
            m_painter.lineTo((int)(QG_X0 + 30 + FOBJ(i).d256 + 2), FOBJ(i).y + 13);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)(QG_X0 + FOBJ(i).d256 + 2 + 45), FOBJ(i).y + 10, "F");
        } else if (F < -1e-08) {
            m_painter.lineTo((int)(QG_X0 - 40 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
            m_painter.lineTo((int)(QG_X0 - 30 + FOBJ(i).d256 + 2), FOBJ(i).y + 7);
            m_painter.moveTo((int)(QG_X0 - 40 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
            m_painter.lineTo((int)(QG_X0 - 30 + FOBJ(i).d256 + 2), FOBJ(i).y + 13);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)(QG_X0 + FOBJ(i).d256 + 2 - 45), FOBJ(i).y + 10, "F");
        }
    } else if (FOBJ(i).show == 3) {
        gcvt(FOBJ(i).d272, 3, buf);
        s = buf;
        /* 金属杆的速度 / 米/秒 */
        s = tr("\xbd\xf0\xca\xf4\xb8\xcb\xb5\xc4\xcb\xd9\xb6\xc8") + " = " + s + " " + tr("\xc3\xd7/\xc3\xeb");
        m_painter.setPen(Qt::blue);
        m_painter.setPen(QColor(0, 0, 125));
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                          FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, s);
        m_painter.setPen(QColor(250, 0, 0));
        m_painter.moveTo((int)(QG_X0 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
        m_painter.setPen(QColor(0, 0, 250));
        m_painter.moveTo((int)(QG_X0 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
        m_painter.setPen(QColor(0, 0, 250));
        m_painter.moveTo((int)(QG_X0 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
        if (FOBJ(i).d272 > 1e-05) {
            m_painter.lineTo((int)(QG_X0 + 40 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
            m_painter.lineTo((int)(QG_X0 + 30 + FOBJ(i).d256 + 2), FOBJ(i).y - 13);
            m_painter.moveTo((int)(QG_X0 + 40 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
            m_painter.lineTo((int)(QG_X0 + 30 + FOBJ(i).d256 + 2), FOBJ(i).y - 7);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)(QG_X0 + FOBJ(i).d256 + 2 + 45), FOBJ(i).y - 10, "V");
        } else if (FOBJ(i).d272 < -1e-05) {
            m_painter.lineTo((int)(QG_X0 - 40 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
            m_painter.lineTo((int)(QG_X0 - 30 + FOBJ(i).d256 + 2), FOBJ(i).y - 13);
            m_painter.moveTo((int)(QG_X0 - 40 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
            m_painter.lineTo((int)(QG_X0 - 30 + FOBJ(i).d256 + 2), FOBJ(i).y - 7);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)(QG_X0 + FOBJ(i).d256 + 2 - 45), FOBJ(i).y - 10, "V");
        }
        float f = FOBJ(i).d264 * FOBJ(i).d304 * FOBJ(i).d280;
        double F;
        if (fabs(f) < 1e-08)
            F = 0;
        else
            F = f;
        gcvt(F, 3, buf);
        s = buf;
        /* 金属杆受到的安培力 / 牛顿 */
        s = tr("\xbd\xf0\xca\xf4\xb8\xcb\xca\xdc\xb5\xbd\xb5\xc4\xb0\xb2\xc5\xe0\xc1\xa6") + " = " + s + " " + tr("\xc5\xa3\xb6\xd9");
        m_painter.setPen(Qt::blue);
        m_painter.setPen(QColor(200, 0, 0));
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                          FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, s);
        m_painter.setPen(QColor(250, 0, 0));
        m_painter.moveTo((int)(QG_X0 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
        if (F > 1e-08) {
            m_painter.lineTo((int)(QG_X0 + 40 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
            m_painter.lineTo((int)(QG_X0 + 30 + FOBJ(i).d256 + 2), FOBJ(i).y + 7);
            m_painter.moveTo((int)(QG_X0 + 40 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
            m_painter.lineTo((int)(QG_X0 + 30 + FOBJ(i).d256 + 2), FOBJ(i).y + 13);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)(QG_X0 + FOBJ(i).d256 + 2 + 45), FOBJ(i).y + 10, "F");
        } else if (F < -1e-08) {
            m_painter.lineTo((int)(QG_X0 - 40 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
            m_painter.lineTo((int)(QG_X0 - 30 + FOBJ(i).d256 + 2), FOBJ(i).y + 7);
            m_painter.moveTo((int)(QG_X0 - 40 + FOBJ(i).d256 + 2), FOBJ(i).y + 10);
            m_painter.lineTo((int)(QG_X0 - 30 + FOBJ(i).d256 + 2), FOBJ(i).y + 13);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)(QG_X0 + FOBJ(i).d256 + 2 - 45), FOBJ(i).y + 10, "F");
        }
    } else if (FOBJ(i).show == 1) {
        gcvt(FOBJ(i).d272, 3, buf);
        s = buf;
        /* 金属杆的速度 / 米/秒 */
        s = tr("\xbd\xf0\xca\xf4\xb8\xcb\xb5\xc4\xcb\xd9\xb6\xc8") + " = " + s + " " + tr("\xc3\xd7/\xc3\xeb");
        m_painter.setPen(Qt::blue);
        m_painter.setPen(QColor(0, 0, 250));
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                          FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, s);
        m_painter.setPen(QColor(0, 0, 250));
        m_painter.moveTo((int)(QG_X0 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
        if (FOBJ(i).d272 > 1e-05) {
            m_painter.lineTo((int)(QG_X0 + 40 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
            m_painter.lineTo((int)(QG_X0 + 30 + FOBJ(i).d256 + 2), FOBJ(i).y - 13);
            m_painter.moveTo((int)(QG_X0 + 40 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
            m_painter.lineTo((int)(QG_X0 + 30 + FOBJ(i).d256 + 2), FOBJ(i).y - 7);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)(QG_X0 + FOBJ(i).d256 + 2 + 45), FOBJ(i).y - 10, "V");
        } else if (FOBJ(i).d272 < -1e-05) {
            m_painter.lineTo((int)(QG_X0 - 40 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
            m_painter.lineTo((int)(QG_X0 - 30 + FOBJ(i).d256 + 2), FOBJ(i).y - 13);
            m_painter.moveTo((int)(QG_X0 - 40 + FOBJ(i).d256 + 2), FOBJ(i).y - 10);
            m_painter.lineTo((int)(QG_X0 - 30 + FOBJ(i).d256 + 2), FOBJ(i).y - 7);
            m_painter.setBrush(Qt::NoBrush);
            m_painter.TextOut((int)(QG_X0 + FOBJ(i).d256 + 2 - 45), FOBJ(i).y - 10, "V");
        }
    }
    if (adjust_key == 92 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}
#undef QG_X0

/* Draw_dianyuan — @0x57A664 (4660 B). Type 2, 电源 (power supply). The four battery renderers
 * (dianyuan, 9vdianchi, xudianchi, gandianchi) are the same code with a
 * different selection key: the bitmap 1 px lower than centred; with the
 * +12 show flag two blue labels, "电压值: <d240> 伏特" 30 px and
 * "内阻值: <d232> 欧姆" 15 px above the corner; and the red selection
 * frame. Notes 16 §89; checked against the disassembly only. */
void VLEDraw::Draw_dianyuan(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d240, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb5\xe7\xd1\xb9\xd6\xb5") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));
                                  /* 电压值 @0x5D2920, 伏特 @0x5CE384 */
        s = QString::number(FOBJ(i).d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xc4\xda\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 内阻值 @0x5D2928, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 2 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_bianzuxiang — @0x57B8D8. Type 14, 变阻箱 (resistance box): the
 * bitmap 1 px lower than centred; with the +12 show flag a blue label
 * "电阻值: <d232> 欧姆" 15 px above the corner, the value rounded to two
 * decimals (+0.005, 'f', then cut 2 digits after the '.'); and the red
 * selection frame, 1 px taller than the others' (vendor).
 * Notes 16 §89; checked against the disassembly only. */
void VLEDraw::Draw_bianzuxiang(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d232 + 0.005, 'f', 6);
        s = s.left(s.indexOf(".") + 3);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xb5\xe7\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 电阻值 ... 欧姆 */
    }
    if (adjust_key == 14 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k] + 1);
    }
}

/* Draw_dianzusi — @0x57C4D0. Type 13, 电阻丝 (resistance wire): the
 * bitmap 1 px lower than centred; with the +12 show flag three blue
 * labels 45/30/15 px above the corner, "电阻率: <d256>" (no unit),
 * "电阻丝长度: <d264> 米" and "电阻丝截面积: <d272> 米*米" (vendor's
 * spelling of m²); and the red selection frame.
 * Notes 16 §89; checked against the disassembly only. */
void VLEDraw::Draw_dianzusi(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                          FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 45, tr("\xb5\xe7\xd7\xe8\xc2\xca") + ": " + s);   /* 电阻率 */
        s = QString::number(FOBJ(i).d264, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb5\xe7\xd7\xe8\xcb\xbf\xb3\xa4\xb6\xc8") + ": " + s
                                  + " " + tr("\xc3\xd7"));   /* 电阻丝长度 ... 米 */
        s = QString::number(FOBJ(i).d272, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xb5\xe7\xd7\xe8\xcb\xbf\xbd\xd8\xc3\xe6\xbb\xfd") + ": " + s
                                  + " " + tr("\xc3\xd7") + "*" + tr("\xc3\xd7"));
                                  /* 电阻丝截面积 ... 米*米 */
    }
    if (adjust_key == 13 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_dianzu — @0x57DE50 (2760 B). Type 1, 电阻 (resistor): the
 * record's bitmap centred on x/y (half-size pal[32+2k], pal[33+2k],
 * k = state - 1); with the +12 show flag a blue label
 * "电阻值: <d232> 欧姆" 15 px above the top-left corner; and the red
 * selection frame when it is the selected type-1 object. Notes 16 §89;
 * checked against the disassembly only. */
void VLEDraw::Draw_dianzu(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xb5\xe7\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 电阻值 @0x5CEB68, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 1 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_9vdianchi — @0x57E918 (4660 B). Type 25, 9V电池 (9 V battery). Same code as Draw_dianyuan. */
void VLEDraw::Draw_9vdianchi(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d240, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb5\xe7\xd1\xb9\xd6\xb5") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));
                                  /* 电压值 @0x5D2920, 伏特 @0x5CE384 */
        s = QString::number(FOBJ(i).d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xc4\xda\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 内阻值 @0x5D2928, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 25 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_xudianchizu — @0x57FB8C. Type 24, 蓄电池组 (accumulator pack):
 * the bitmap 1 px lower than centred; with the +12 show flag three blue
 * labels 45/30/15 px above the corner, "单节电压: <d240 / d256> 伏特",
 * "单节内阻: <d264> 欧姆" and "串联节数: <d256> 节"; and the red
 * selection frame. Notes 16 §89; checked against the disassembly only. */
void VLEDraw::Draw_xudianchizu(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        /* Per-cell voltage = d240 / d256 (the series count); the
         * vendor's div.d @0x57fd7c (fixed 2026-12-19; ours showed d240). */
        s = QString::number(FOBJ(i).d240 / FOBJ(i).d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 45, tr("\xb5\xa5\xbd\xda\xb5\xe7\xd1\xb9") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));   /* 单节电压 ... 伏特 */
        s = QString::number(FOBJ(i).d264, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb5\xa5\xbd\xda\xc4\xda\xd7\xe8") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 单节内阻 ... 欧姆 */
        s = QString::number(FOBJ(i).d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xb4\xae\xc1\xaa\xbd\xda\xca\xfd") + ": " + s
                                  + " " + tr("\xbd\xda"));   /* 串联节数 ... 节 */
    }
    if (adjust_key == 24 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_gandianchizu — @0x5814FC. Type 23, 干电池组 (dry-cell pack):
 * as Draw_xudianchizu, with selection key 23, except that the
 * per-cell voltage is the literal "1.5" rather than d240 / d256. */
void VLEDraw::Draw_gandianchizu(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = "1.5";   /* @0x5D2974 — the cell voltage is fixed */
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 45, tr("\xb5\xa5\xbd\xda\xb5\xe7\xd1\xb9") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));   /* 单节电压 ... 伏特 */
        s = QString::number(FOBJ(i).d264, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb5\xa5\xbd\xda\xc4\xda\xd7\xe8") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 单节内阻 ... 欧姆 */
        s = QString::number(FOBJ(i).d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xb4\xae\xc1\xaa\xbd\xda\xca\xfd") + ": " + s
                                  + " " + tr("\xbd\xda"));   /* 串联节数 ... 节 */
    }
    if (adjust_key == 23 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_xudianchi — @0x582E64 (4660 B). Type 22, 蓄电池 (accumulator). Same code as Draw_dianyuan. */
void VLEDraw::Draw_xudianchi(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d240, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb5\xe7\xd1\xb9\xd6\xb5") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));
                                  /* 电压值 @0x5D2920, 伏特 @0x5CE384 */
        s = QString::number(FOBJ(i).d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xc4\xda\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 内阻值 @0x5D2928, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 22 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_baoxiansi — @0x5840D8. Type 8, 保险丝 (fuse). The first time
 * |d304| exceeds the rating d248 it blows: +16 = 1, DATA_PATH
 * "fulmination.mp3" is played, need_redo. The picture is reset to
 * bmp_baoxiansi1 (blown) or bmp_baoxiansi0, or the sign view is drawn on
 * it (Draw_baoxiansi_sign(i, blown)), then rotated. Then the bitmap (1 px
 * lower); with the +12 show flag "熔断电流: <d248> 安培"; and the selection
 * frame (type 8). Notes 16 §89; checked against the disassembly only. */
extern QString DATA_PATH;         /* vlfile.cpp */
extern QImage bmp_baoxiansi0;     /* vlecanvasview.cpp — intact */
void VLEDraw::Draw_baoxiansi(int i)
{
    if (FOBJ(i).w16 == 0 && fabs(FOBJ(i).d304) > FOBJ(i).d248) {
        FOBJ(i).w16 = 1;
        NK2Mp3::playMp3(QTextCodec::codecForName("GBK", 0)
                            ->fromUnicode(DATA_PATH + "fulmination.mp3"));
        need_redo = 1;
    }
    if (FOBJ(i).w16 == 1) {
        if (show_sign == 0)
            *bmp_fact_two_obj[i] = bmp_baoxiansi1.copy();
        else
            Draw_baoxiansi_sign(i, 1);
    } else {
        if (show_sign == 0)
            *bmp_fact_two_obj[i] = bmp_baoxiansi0.copy();
        else
            Draw_baoxiansi_sign(i, 0);
    }
    makeFactImageTurn2(i, 0);
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d248, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xc8\xdb\xb6\xcf\xb5\xe7\xc1\xf7") + ": " + s
                                  + " " + tr("\xb0\xb2\xc5\xe0"));   /* 熔断电流 ... 安培 */
    }
    if (adjust_key == 8 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_dianling — @0x584F74. Type 62, 电铃 (electric bell): outside
 * show_sign mode the picture is rebuilt from bmp_dianling1 (ringing,
 * |d304| >= d256 - 0.001) or bmp_dianling via objmap and
 * makeFactImageTurn2. Then the bitmap; with the +12 show flag the labels
 * "电铃内阻: <d232> 欧姆" (30 px up) and "起震电流: <d256> 安培"
 * (15 px up); and the selection frame (type 62). Notes 16 §89; checked
 * against the disassembly only. */
extern QImage bmp_dianling;       /* vlecanvasview.cpp */
extern QImage bmp_dianling1;      /* vlecanvasview.cpp */
void VLEDraw::Draw_dianling(int i)
{
    if (fabs(FOBJ(i).d304) >= FOBJ(i).d256 - 0.001) {
        if (show_sign == 0)
            objmap = bmp_dianling1.copy();
    } else {
        if (show_sign == 0)
            objmap = bmp_dianling.copy();
    }
    if (show_sign == 0)
        makeFactImageTurn2(i, 1);
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb5\xe7\xc1\xe5\xc4\xda\xd7\xe8") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 电铃内阻 ... 欧姆 */
        s = QString::number(FOBJ(i).d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xc6\xf0\xd5\xf0\xb5\xe7\xc1\xf7") + ": " + s
                                  + " " + tr("\xb0\xb2\xc5\xe0"));   /* 起震电流 ... 安培 */
    }
    if (adjust_key == 62 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_xinhaodeng — @0x5862C8. Type 61, 信号灯 (signal lamp): outside
 * show_sign mode the picture is rebuilt via objmap from bmp_xinhaodeng
 * when |d304| < d256 - 0.001 (off), otherwise from the colour bitmap
 * chosen by (int)d264 (1..7: red, orange, yellow, green, cyan, blue,
 * violet; any other value leaves objmap as it is), then
 * makeFactImageTurn2. Then the bitmap; with the +12 show flag the labels
 * "电阻值: <d232> 欧姆" and "起亮电流: <d256> 安培"; and the selection
 * frame (type 61). Notes 16 §89; checked against the disassembly only. */
extern QImage bmp_xinhaodeng;          /* vlecanvasview.cpp — off */
extern QImage bmp_xinhaodeng_hong;     /* 红 red */
extern QImage bmp_xinhaodeng_cheng;    /* 橙 orange */
extern QImage bmp_xinhaodeng_huang;    /* 黄 yellow */
extern QImage bmp_xinhaodeng_lv;       /* 绿 green */
extern QImage bmp_xinhaodeng_qing;     /* 青 cyan */
extern QImage bmp_xinhaodeng_lan;      /* 蓝 blue */
extern QImage bmp_xinhaodeng_zi;       /* 紫 violet */
void VLEDraw::Draw_xinhaodeng(int i)
{
    if (fabs(FOBJ(i).d304) >= FOBJ(i).d256 - 0.001) {
        if (show_sign == 0) {
            int c = (int)FOBJ(i).d264;
            if (c == 1)
                objmap = bmp_xinhaodeng_hong.copy();
            else if (c == 2)
                objmap = bmp_xinhaodeng_cheng.copy();
            else if (c == 3)
                objmap = bmp_xinhaodeng_huang.copy();
            else if (c == 4)
                objmap = bmp_xinhaodeng_lv.copy();
            else if (c == 5)
                objmap = bmp_xinhaodeng_qing.copy();
            else if (c == 6)
                objmap = bmp_xinhaodeng_lan.copy();
            else if (c == 7)
                objmap = bmp_xinhaodeng_zi.copy();
        }
    } else {
        if (show_sign == 0)
            objmap = bmp_xinhaodeng.copy();
    }
    if (show_sign == 0)
        makeFactImageTurn2(i, 1);
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb5\xe7\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));   /* 电阻值 ... 欧姆 */
        s = QString::number(FOBJ(i).d256, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xc6\xf0\xc1\xc1\xb5\xe7\xc1\xf7") + ": " + s
                                  + " " + tr("\xb0\xb2\xc5\xe0"));   /* 起亮电流 ... 安培 */
    }
    if (adjust_key == 61 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_gandianchi — @0x5877F0 (4660 B). Type 21, 干电池 (dry cell). Same code as Draw_dianyuan. */
void VLEDraw::Draw_gandianchi(int i)
{
    int k = FOBJ(i).flag - 1;
    m_painter.drawImage(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                        FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] + 1,
                        *bmp_fact_two_obj[i]);
    if (FOBJ(i).show == 1) {
        QString s;
        s = QString::number(FOBJ(i).d240, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 30, tr("\xb5\xe7\xd1\xb9\xd6\xb5") + ": " + s
                                  + " " + tr("\xb7\xfc\xcc\xd8"));
                                  /* 电压值 @0x5D2920, 伏特 @0x5CE384 */
        s = QString::number(FOBJ(i).d232, 'g', 6);
        m_painter.setPen(Qt::blue);
        m_painter.setBrush(Qt::NoBrush);
        k = FOBJ(i).flag - 1;
        m_painter.TextOut(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k], FOBJ(i).y - FOBJ(i).pal[33 + 2 * k] - 15, tr("\xc4\xda\xd7\xe8\xd6\xb5") + ": " + s
                                  + " " + tr("\xc5\xb7\xc4\xb7"));
                                  /* 内阻值 @0x5D2928, 欧姆 @0x5CE054 */
    }
    if (adjust_key == 21 && i == just_obj_no) {
        m_painter.setBrush(Qt::NoBrush);
        m_painter.setPen(Qt::red);
        k = FOBJ(i).flag - 1;
        m_painter.Rectangle(FOBJ(i).x - FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y - FOBJ(i).pal[33 + 2 * k],
                            FOBJ(i).x + FOBJ(i).pal[32 + 2 * k],
                            FOBJ(i).y + FOBJ(i).pal[33 + 2 * k]);
    }
}

/* Draw_two_obj — @0x588A64 (1412 B). Draws every used fact_two_obj
 * record (the contiguous used prefix) with its type's renderer, then,
 * unless show_sign is set, the two terminal dots (black outline, yellow
 * fill, radius 3) at x/y + the palette pair for the record's +8 state:
 * pal[2k], pal[2k+1] and pal[16+2k], pal[17+2k] with k = state - 1.
 * The painter's pen and brush are saved and restored around the dots.
 * Notes 16 §89; checked against the disassembly only. */
extern int show_sign;        /* vlecanvasview.cpp @0x7656E4 */
void VLEDraw::Draw_two_obj()
{
    for (int i = 0; i < 200; i++) {
        if (FOBJ(i).flag == 0)
            return;
        switch (FOBJ(i).type) {
        case 1:  Draw_dianzu(i);        break;
        case 7:  Draw_dddzkg(i);        break;
        case 8:  Draw_baoxiansi(i);     break;
        case 13: Draw_dianzusi(i);      break;
        case 4:  Draw_dianyabiao(i);    break;
        case 5:  Draw_dianliubiao(i);   break;
        case 2:  Draw_dianyuan(i);      break;
        case 14: Draw_bianzuxiang(i);   break;
        case 21: Draw_gandianchi(i);    break;
        case 22: Draw_xudianchi(i);     break;
        case 23: Draw_gandianchizu(i);  break;
        case 24: Draw_xudianchizu(i);   break;
        case 25: Draw_9vdianchi(i);     break;
        case 52: Draw_lmdlj(i);         break;
        case 53: Draw_oumubiao(i);      break;
        case 54: Draw_wanyongbiao(i);   break;
        case 55: DrawWeiAnBiao(i);      break;
        case 61: Draw_xinhaodeng(i);    break;
        case 62: Draw_dianling(i);      break;
        case 82: Draw_erjiguan(i);      break;
        case 83: Draw_yinchuxian(i);    break;
        case 84: Draw_shuiweiji(i);     break;
        case 85: Draw_wenduji(i);       break;
        case 6:  Draw_diandeng(i);      break;
        }
        if (show_sign == 0) {
            QPen pen = m_painter.pen();
            QBrush brush = m_painter.brush();
            m_painter.setPen(Qt::black);
            m_painter.setBrush(Qt::yellow);
            int k = FOBJ(i).flag - 1;
            m_painter.Ellipse(FOBJ(i).x + FOBJ(i).pal[k * 2 + 0] - 3,
                              FOBJ(i).y + FOBJ(i).pal[k * 2 + 1] - 3,
                              FOBJ(i).x + FOBJ(i).pal[k * 2 + 0] + 3,
                              FOBJ(i).y + FOBJ(i).pal[k * 2 + 1] + 3);
            k = FOBJ(i).flag - 1;
            m_painter.Ellipse(FOBJ(i).x + FOBJ(i).pal[k * 2 + 16] - 3,
                              FOBJ(i).y + FOBJ(i).pal[k * 2 + 17] - 3,
                              FOBJ(i).x + FOBJ(i).pal[k * 2 + 16] + 3,
                              FOBJ(i).y + FOBJ(i).pal[k * 2 + 17] + 3);
            m_painter.setPen(pen);
            m_painter.setBrush(brush);
        }
    }
}
void VLEDraw::Draw_heihezi()
{
    /* @0x55f638 (364 B) — DECODED + IMPLEMENTED (round 8gBK). The black-box
     * (heihezi, 黑盒子) drawer — the flag-walker over the 100×28 B heihezi
     * array (@0x7656F8; the layout {flag@0, x@4, y@8, w@12, h@16, color@20,
     * name@24} — §38em/§38fH). THE MACHINE:
     *   s1 = heihezi; s5 = s1 (the bound base); s6 = this (a0); s3 = this+40
     *   (the m_painter member — set in the CHECK's bnez delay slot); and
     *   s4 = *[gp-22480] (the pen colour — DEAD, see below).
     *   LOOP (the zhu_shi_s / Draw_zhu_shi_s flag-walker pattern):
     *     CHECK @0x55f73c: flag = rec[0]; bnez flag -> BODY, else done.
     *     BODY  @0x55f684: setPen(s4); QColor c(rec[5]) [the QRgb ctor —
     *       qcolor.h:84 `QColor(QRgb, uint pixel=0xffffffff)`; the vendor's
     *       `li a2,-1` IS that default]; QBrush b(c, Qt::SolidPattern=1)
     *       [qbrush.h:53; the vendor's `li a2,1`]; setBrush(b); ~QBrush(b);
     *       Rectangle(rec[1], rec[2], rec[1]+rec[3], rec[2]+rec[4])
     *       (= x, y, x+w, y+h — the TWO CORNERS; VLPainter::Rectangle
     *       normalises them); rec += 7 (the 28-B stride); if (rec == base+100)
     *       done (the `addiu v0,s5,2800` / `beq s1,v0` bound).
     * THE PEN COLOUR: [gp-22480] = 0x646F10 = **Qt::black** (AUDIT
     * 2026-12-18 — a loader-bound global .got entry → dynsym[2480]
     * _ZN2Qt5blackE; §38gq's "dead NULL slot" reading was wrong). The
     * vendor hoists s4 = &Qt::black to entry (@0x55f674). The black box
     * draws with a black outline. The per-entry colour rec[5] (@+20) is the solid
     * brush fill (0 = black — createHeiHeZi never sets it; the save/load may). */
    int* rec = heihezi;              /* s1 — the 100×28 B array */
    int* const end = heihezi + 700;  /* the +2800 B bound (100 × 7 ints) */

    for (;;) {
        if (rec[0] == 0)             /* CHECK — the flag @+0; break on 0 */
            break;
        m_painter.setPen(Qt::black);      /* [gp-22480] = Qt::black */
        {
            QColor c(rec[5]);             /* the QRgb ctor — rec[+20] */
            QBrush b(c, Qt::SolidPattern);   /* the style = 1 (li a2,1) */
            m_painter.setBrush(b);
        }   /* ~QBrush(b) + ~QColor — the vendor's ~QBrush @0x55f6ec */
        m_painter.Rectangle(rec[1], rec[2], rec[1] + rec[3],
                            rec[2] + rec[4]);   /* x, y, x+w, y+h */
        rec += 7;                     /* the 28-B stride */
        if (rec == end)               /* the +2800 bound */
            break;
    }
}

/* round 8fz — the .moc include (MOCGROUPS): VLEDraw gained Q_OBJECT +
 * the doing() signal (initUI's connect(&m_draw, '2doing()', ...) —
 * the 8fz). */
