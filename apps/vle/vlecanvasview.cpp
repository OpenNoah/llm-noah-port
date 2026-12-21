/* vlecanvasview.cpp — VLECanvasView (the electrical-lab canvas) — round
 * 8fB (§38el, 2026-12-17). See vlecanvasview.h for the class map, the
 * layout, the decoded methods and the stub blueprints. The eight decoded
 * methods: C1, D1, run, stop, paintEvent, setBackgroundColor, stepRepaint,
 * adjustObject (+ the moc surface). initGlobalVar/initUI/redraw/setKey/
 * doing/newProject/procLongPress/procObjectAttribute/loadOriginalImage/
 * toCreateObject/mouse×3 = stubs (the following rounds). */

#define VL_FTO_AS_RECORD
#include "vlallbl.h"
#include "qt2compat.h"
#include <QFileDialog>
#include "vlecanvasview.h"
#include "vledraw.h"
#include "vlpainter.h"    /* VLPainter : QPainter (do_found_lian1's wire) */
#include "dialogs_pending.h"
#include "nk2messagebox.h" /* NK2MessageBox::warning (createQuXian's full path) */
#include "vlcanvasdata.h"     /* shared with vldlk.cpp */
#include "vlfungraph.h"       /* FunGraphRec (mouseMoveEvent) */
#include <string.h>   /* memset (initGlobalVar) */
#include <stdio.h>    /* fopen/fread/fwrite/fclose/fseek/ftell/remove */
#include <stdlib.h>   /* malloc/free */
#include <math.h>     /* sqrt (find_obj_to_move's phase-2 collinearity — 8gW) */
#include <time.h>     /* clock (update_t) */

/* free_all_data — @0x58D420 (284 B) — the vendor's free function (the
 * canvas data model cleanup — D1 + newProject call it). The 8fh REAL
 * implementation lives in the post-globals block (it reads
 * fun_graph_map/bmp_fact_two_obj/pic); the stub name-matches
 * (_Z13free_all_datav — the 13-char name + void ✓). */

/* new_all_data — @0x5912D4 (2976 B): REAL since 2026-12-18 (defined
 * after fact_dcjdq; np1501 notes 16 §48). The old 8fy blueprint that
 * stood here had five errors, all corrected in the code:
 * - the hdbzq +156 zero is unconditional (beqz delay slot);
 * - the 3_15vbiao/06_3abiao "float quads" are the doubles 990.0/4000.0
 *   and 0.025/0.1; fun_graph +0/+8 are the double 1.0 (corrected
 *   2026-12-19: the pool entries are 0x5CD208 and 0x5CD3B0; -0.000189
 *   and 0.00856 were neighbouring entries read by mistake);
 * - fun_graph: `if (flag68 == 1) fun_graph_map[i] = 0` is live (the
 *   taken path's delay slot); +40 = 0x00FF0000; +148+4k also gets
 *   GB("无变量");
 * - the note "L2 dance" is QStringList::clear() inlined;
 * - the "dead cluster" @0x591E74/0x592128/0x592148 is this vendor TU's
 *   static init/fini (0x592148 is in .ctors) for its file-scope
 *   s_nk2PicDir = $OPIEDIR + "/pics/np1000/nk2pub/" — the same static
 *   our dialog TUs define. */
void new_all_data();   /* defined after fact_dcjdq (below) */

/* auto_make_dotxy — @0x5C5998 (348 B) — the vendor's free function (the
 * dot/point xy symmetry generator — toCreateObject's doing-path +
 * turnObject's paths + newProject's tail + procLongPress's ID 3 +
 * setKey's -1 path call it). The 8fg REAL implementation lives in the
 * post-globals block (it reads fact_two_obj); the stub name-matches
 * (_Z15auto_make_dotxyv — the 15-char name + void ✓). */

/* make_fact_two_obj_pic — the 8fr CORRECTION: the mangled name
 * _Z21make_fact_two_obj_pici = the 21-char name "make_fact_two_obj_pic"
 * + the int PARAM "i" (the 8fe c++filt rule — the old "VOID(void) /
 * dead-setup" reading was the same misparse). The REAL implementation
 * lives in the post-globals block (it reads fact_two_obj/
 * bmp_fact_two_obj/show_sign). */

/* ================= THE GOT-SLOT RESOLUTION KEY (8gBC §38ka) ==========
 * THE DISCOVERY (the custom-ABI key that unlocks EVERY .got slot): every
 * vendor .got slot resolves to a function through the stub chain
 *     .got[slot]  ->  a .MIPS.stubs entry (0x5C8730-0x5CB2C0)
 *                  ->  the stub's 4th instr `li t8,SELECTOR`
 *                  ->  .dynsym[SELECTOR]  =  THE SYMBOL.
 * THE SELECTOR *IS* THE .dynsym INDEX (verified across the board:
 * sel 708 = QImage::QImage(), sel 534 = QString::number(int,int), sel
 * 2535 = QString::number(double,char,int), sel 614 = QString::toFloat,
 * sel 145 = QString::arg, sel 1303 = QImage::~QImage(), ...). The stub
 * itself is `lw t9,[gp-32752]; move t7,ra; jalr t9; li t8,sel` — GOT0
 * ([gp-32752]) is the run-time dispatcher (0 in the file), sel picks the
 * function. TWO SLOT KINDS: (1) STUB-DISPATCH (the .got target is in
 * 0x5C8730-0x5CB2C0) = an IMPORTED function (.dynsym UND); (2) DIRECT
 * POINTER (the target is elsewhere — e.g. [gp-25492] = 0x55A340) = an
 * INTERNAL binary function (resolve the address -> the symtab).
 * THE IMAGE-ROTATION SLOTS (8gBC — all QImage): [gp-29568] =
 * QImage::QImage(); [gp-28840] = QImage::copy(); [gp-30180] =
 * QImage::operator=(QImage const&); [gp-27188] = QImage::~QImage();
 * [gp-27152] = QImage::setAlphaBuffer(bool); [gp-20276] =
 * QImage::warningIndexRange(char const*, int); [gp-30920] =
 * _Unwind_Resume; [gp-26176] = QImage::create(int,int,int,int,Endian).
 * DATA SLOTS: [gp-23524] = bmp_fact_two_obj (0x6485C0); [gp-32736] = the
 * de pool (0x5D0000). This key retires the "unresolved .got slot" blocker
 * class for good. */

extern QImage *bmp_fact_two_obj[];   /* @0x6485C0 — the 200-QImage* array; the
                                  * globals-block definition (int[200]) is
                                  * BELOW — the image-turn functions (which
                                  * predate the globals block) need it here
                                  * (the array decays to int* for the
                                  * subscript — the incomplete type is OK). */

/* makeFactImageTurn_90 — @0x5905B8 (632 B — DECODED + TRANSCRIBED 8gBD —
 * the 8gBC GOT-key resolved every slot: [gp−29568]=QImage::QImage(),
 * [gp−28840]=QImage::copy(), [gp−30180]=QImage::operator=, [gp−27188]=
 * QImage::~QImage(), [gp−26176]=QImage::create(), [gp−27152]=QImage::
 * setAlphaBuffer(), [gp−20276]=QImage::warningIndexRange(), [gp−30920]=
 * _Unwind_Resume). THE MACHINE:
 * 1. q1 = bmp_fact_two_obj[i]->copy() — the deep snapshot (the copy +
 *    operator= + ~QImage = the compiler's QImage q1 = X.copy() temp).
 * 2. NO guard (corrected 2026-12-19; an earlier reading had a width
 *    check here): create() runs for an empty image too.
 * 3. dst->create(q1.height(), q1.width(), 32, 0, IgnoreEndian) — the
 *    SWAPPED-DIMENSION recreate (a1=q1.h=width, a2=q1.w=height, a3=32=
 *    depth, numColors=0, bitOrder=IgnoreEndian=0) + THE TRANSPOSE: for
 *    s2 in [0,q1.width()): for a1 in [0,q1.height()):
 *    dst->scanLine(s2)[a1] = q1.scanLine(a1)[s2] (the 4-byte pixels —
 *    dst(r,c) = q1(c,r)).
 * 4. dst->setAlphaBuffer(true).
 * THE scanLine bounds-check (warningIndexRange) + the exception cleanup
 * (_Unwind_Resume) = Qt-internal (scanLine calls warningIndexRange itself
 * — qimage.h:371). */
#define FACT_IMG (bmp_fact_two_obj[i])
void makeFactImageTurn_90(int i)
{
    QImage q1;
    q1 = FACT_IMG->copy();
    /* no width guard: create() runs (and resets the image) even for an
     * empty source (until 2026-12-19 ours skipped it) */
    *FACT_IMG = QImage(q1.height(), q1.width(), QImage::Format_ARGB32);
    for (int r = 0; r < q1.width(); r++) {
        uint* d = (uint*)FACT_IMG->scanLine(r);
        for (int c = 0; c < q1.height(); c++)
            d[c] = ((uint*)q1.scanLine(c))[r];
    }
}

/* makeFactImageTurn_180 — @0x59031C (668 B — DECODED + TRANSCRIBED 8gBD).
 * THE MACHINE:
 * 1. q1 = bmp_fact_two_obj[i]->copy() — the deep snapshot.
 * 2. The row loop runs while r < dst->height() (re-read each time);
 *    the destination row is q1.height() - r - 1.
 * 3. THE VERTICAL FLIP (IN-PLACE — NO create, unlike turn_90): for r in
 *    [0, q1.height()): dst->scanLine(h-1-r)[c] = q1.scanLine(r)[c] for c
 *    in [0, q1.width()) (the 4-byte pixels — src(h-1-r,c) = q1(r,c) — THE
 *    ROW REVERSAL, the columns KEPT — the vertical flip that IS the
 *    vendor's "180").
 * 4. dst->setAlphaBuffer(true).
 * NO create (the flip is in-place) — the 4-byte pixels assume the 32-depth
 * a prior turn_90 set (the turnObject PATH-A triple is 90+180+90 —
 * makeFactImageTurn @0x590A2C, the 8fr REAL). */
void makeFactImageTurn_180(int i)
{
    QImage q1;
    q1 = FACT_IMG->copy();
    for (int r = 0; r < FACT_IMG->height(); r++) {
        uint* src = (uint*)q1.scanLine(r);
        uint* d = (uint*)FACT_IMG->scanLine(q1.height() - r - 1);
        for (int c = 0; c < q1.width(); c++)
            *d++ = *src++;
    }
}
#undef FACT_IMG

/* dingyibl — @0x5927EC (91592 B): REAL since 2026-12-18, in vlcal.cpp
 * (the vendor's interpreter TU). The callers ignore its result. */
void dingyibl(int i, int type);   /* vlcal.cpp */

/* ================= THE DATA-MODEL GLOBALS (8fC §38em) ================
 * The vendor's named .bss globals (GLOBAL OBJECTs in the symtab — the
 * declarations below name-match them). The block @0x7656E0..0x9E7E20
 * (now_file .. a) is DEFINED IN vldlk.cpp, whose static initializer
 * constructs the record arrays' QString members (notes 16 §105); this
 * file sees int views of it. now_file (@0x7656E0) is a QString that
 * nothing but that initializer touches, so it has no declaration here.
 * The control block @0x7656E4..: */
extern int show_sign;       /* @0x7656E4 (4 B) */
extern int creat_key;       /* @0x7656E8 (4 B) — the createObject/setKey key (the
                        vendor's typo "creat" — KEPT (the symbol name)) */
extern int adjust_key;      /* @0x7656EC (4 B) */
extern int jie_dot_no;      /* @0x7656F0 (4 B) — do_found_lian2's counter */
extern int just_obj_no;     /* @0x7656F4 (4 B) — the dianxian[] index */
extern int heihezi[700];    /* @0x7656F8 (2800 B = 100 × 28) — the black-box object
                        array: {flag@0, x@4, y@8, w@12, h@16, QString name@24}
                        per object (findHeiHeZi's hit test; openHeiHeZi's
                        name check — 8fD) */
/* fact_two_obj: FtoObj[200] (vlcanvasdata.h) @0x7677C8 (62400 B = 200 × 312) — the two-object
                             fact array (repairObject/turnObject's — the
                             per-entry fields: state@8, ?@16 — the model round) */
extern int fact_hdbzq[2800];     /* @0x779A68 (11200 B = 50 × 224) — the 滑动变阻器
                             (slide rheostat) object array — createBianZhuQi's
                             claim array (8fa; ALSO one of judge_name's six
                             scan arrays — the decl lives HERE (not in the
                             judge_name block) so the create-family above
                             it can use it): flag@+12, +4/+8 = raw584/588,
                             name@+0, jd fields @+80..156, floats @+24..44;
                             deleteObject/saveDataList read the same layout
                             (224*just_obj_no indexing, +96/+124/+128/+156,
                             the +12 flag clear) */
extern int fact_3_15vbiao[7200]; /* @0x7EDAA8 (28800 B = 200 × 144) — the 伏特表
                             (voltmeter) object array — createPuTongFuTeBiao's
                             claim array (8fg; ALSO one of judge_name's six
                             scan arrays — moved HERE in 8fg so the
                             create-family + initPuTongFuTeBiaoJieXianZhu can
                             use it): flag@+32, +4/+8 = raw584/588, name@+0,
                             jd fields @+40..124, +36 = 4 (the success path) */
extern int fact_06_3abiao[7200]; /* @0x7F4B28 (28800 B = 200 × 144) — the sibling
                             144-B array (the 0.6-3A 表 family — createPuTongAnPeiBiao's
                             claim target per the vendor @0x550060 — NOT a
                             skeleton method yet; ALSO a judge_name scan array
                             — moved HERE in 8fg for symmetry) */
extern int fact_ddszkg[1300];    /* @0x776B88 (5200 B = 50 × 104) — the 电磁继电器-family
                             104-B array (a judge_name scan array — MOVED UP in
                             8fp so procLongPress's ID 5/6/7 cases can use it:
                             +20 = the state field (1/2/0); haveAdjustedObject's
                             == 71 case reads +4/+8) */
extern int dianxian[106000];     /* @0x77C628 (424000 B = 500 × 848 — the stride-848 wire array —
                             the §38eg HLS blueprint's; do_found_lian2's
                             marker fields: +4, +820, +824 = the counter) */
int dianxian_lian1;       /* @0x648378 (4 B) — zeroed by do_found_lian2 +
                             newProject's tail + openFromFile */
extern int dianzu[10000];        /* the vendor symbol name (was anon40000, 2026-12-18) @0x7E3E68 (40000 B = 500 × 80) — the JIE-action
                             ( Junction? ) array — found_first_jie's +
                             make_dlk_link's (the 8gM): +0 = the active
                             flag/terminator, +4 = the VISITED flag
                             (make_dlk_link's inner clear resets it;
                             found_first_jie checks == 1 → early exit +
                             sets it to 1), +24 = the endpoint value
                             (the wire's end1/end2 source) */
PicObj pic[200];             /* @0x648934 (3200 B) — the PICTURE entry array:
                             200 × 16-B entries {A@0 (12 B — the QImage-like
                             image), B@12 (4 B — the ptr — NULL-checked)} —
                             saveToFile's loop (entries @pic+12..pic+3196,
                             the end = pic+3212) */
extern int zhu_shi_s[1400];     /* @0x7661E8 (5600 B = 100 × 56) — the NOTE
                             array (vleNoteEdit::createData's — the 8gW
                             find_obj_to_move phase 3 + new_all_data's
                             L2 note-list): flag@+0, x1@+4, y1@+8,
                             w@+12, h@+16, the list header@+48, byte@+52 */
extern int fact_dcjdq[];   /* the 8fL definition below — the fwd for
                              find_obj_to_move's phase 8 (8gW) */
int first_do;             /* @0x648354 (4 B) — openFromFile sets 1 */
/* The obj/ path globals (the 8fz initUI decode — the two .bss QStrings): */
extern QString PICS_PATH;   /* vlfile.cpp @0x648498 — the vendor's single
                             global. Ours had a SECOND, never-written
                             QString here (PICS_PATH) for the same
                             address, so bitmap_path was just "obj/"
                             (2026-12-18). Readers: initUI (below),
                             vleXiangLabel::vlDrawBianZuXiang, vleYiBiao::C1,
                             vleYiBiaoPan::choiceType. */
QString bitmap_path;           /* .bss @0x6483B0 (4 B — PICS_PATH + "obj/"
                             (initUI step 3); loadOriginalImage's object-dir
                             prefix — the 0x5549EC+ region reads it) */
/* Five file-scope messages, built by this file's static initializer
 * (0x559E24..0x559EB0) with QString(const char*). Only the delete query
 * is used (deleteObject); the other four are unused vendor globals. */
static QString s_msgDeviceFull("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd5\xe2\xd6\xd6\xc6\xf7\xbc\xfe\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb!");
    /* 0x6483B8 ← 实验室中的这种器件已经用完了! @0x5D1B40 (unused) */
static QString s_msgVarOverflow("\xb1\xe4\xc1\xbf\xca\xfd\xc1\xbf\xd2\xe7\xb3\xf6!");
    /* 0x6483BC ← 变量数量溢出! @0x5D1B60 (unused) */
static QString s_msgMeasureFull("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb6\xc8\xc1\xbf\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb!");
    /* 0x6483C0 ← 实验室中的度量已经用完了! @0x5D1B70 (unused) */
static QString s_msgDeleteQuery("\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd\xcb\xf9\xd1\xa1\xb5\xc4\xb6\xd4\xcf\xf3\xc2\xf0\xa3\xbf");
    /* 0x6483C4 ← 确定删除所选的对象吗？ @0x5D1B8C (deleteObject) */
static QString s_msgMustDeleteLinks("\xc4\xfa\xb1\xd8\xd0\xeb\xcf\xc8\xc9\xbe\xb3\xfd\xd3\xeb\xb4\xcb\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xcf\xe0\xc1\xac\xb5\xc4\xb5\xaf\xbb\xc9\xa3\xac\xc9\xfe\xd7\xd3\xba\xcd\xc1\xac\xb8\xcb!");
    /* 0x6483C8 ← 您必须先删除与此运动对象相连的弹簧，绳子和连杆! @0x5D1BA4 (unused) */
/* The wire/move global pair-set (the 8fG names — the neighbors:
 * ddszkg_station @0x64835C, d_x @0x648370, d_y @0x648374, moving
 * @0x64837C — the move family declares the rest): */
int ddszkg_station;       /* @0x64835C (4 B) — the ddszkg (单刀三掷?)
                             station position — find_obj_to_move's phase-
                             9 hit sets it (y < oy−10 → 0; x < ox → 1;
                             else → 2 — the 8gW); haveAdjustedObject's
                             G3 reads it */
int dot_x;                /* @0x648360 (4 B) — the wire's first point */
int dot_y;                /* @0x648364 (4 B) */
int old_x;                /* @0x648368 (4 B) — the previous point */
int old_y;                /* @0x64836C (4 B) */
int d_x;                  /* @0x648370 (4 B) — the drag delta x (haveAdjustedObject's G1: the case paths store raw584 - d_x; the move family shares it) */
int d_y;                  /* @0x648374 (4 B) — the drag delta y (G2 — raw588 - d_y) */
int moving;               /* @0x64837C (4 B) — the move-family flag (haveAdjustedObject CLEARS it first — the 8fm entry store) */
extern int fun_graph[960];       /* @0x7FBBA8 (3840 B = 10 × 384) — the function-
                             graph entries: {+24 float(-60.0 init), +28
                             float(60.0), +68 flag, +72 int, +76 int — the
                             createQuXian claim writes them} */
QImage* fun_graph_map[10];    /* @0x6488E0 (40 B = 10 ptrs) — the QImage* map
                             (createQuXian: fun_graph_map[i] = new QImage) */
int make_heihezi;         /* @0x648380 (4 B) — createHeiHeZi's claim flag */
int heihezi_x1;           /* @0x648384 (4 B) — createHeiHeZi's point (raw584) */
int heihezi_y1;           /* @0x648388 (4 B) — (raw588) */
/* The move-family flags (the 8gA names — the mousePress zero-set + the
 * findObject/mouseMove/mouseRelease/find_obj_to_move users): */
int moving_huapian;        /* @0x64838C (4 B) — mousePress zeroes; the
                             mouseMove/findObject/mouseRelease users;
                             mousePress's post-findObject timer gate
                             (nonzero → no timer) */
int moving_yemian;        /* @0x648394 (4 B) — same trio + mouseRelease */
int moving_citie;        /* @0x64839C (4 B) — same trio + mouseRelease */
int draw_direct;           /* @0x6484C0 (4 B) — 电流方向 (show current
                             direction): drawDianXian draws arrows when 1.
                             The vendor's VLEMainWindow::procCurrentDirection
                             (0x51C498, not reconstructed) toggles it, so in
                             our build it stays 0 (notes 16 §90). */
int adjust_dianxian_key;        /* @0x6484C4 (4 B) — mousePress + find_obj_to_move
                             (the 0x6484C8/need_redo neighborhood) */
int adjust_dianxian_no;        /* @0x6484C8 (4 B) — same pair */
int adjust_yemian;         /* @0x648398 (4 B) — findObject's selected-object
                             index (the 8gC: mouseMove's moving_yemian path
                             reads fact_two_obj[adjust_yemian].type@+4 —
                             84 → moveShuiWeiJiYeMian, 85 →
                             moveWenDuJiYeMian; the findObject round sets
                             it) */
/* The findObject scan-output globals (the 8gD names): */
int adjust_huapian;            /* @0x648390 (4 B) — the hdbzq scan's found
                             index (the just_obj_no twin; the type-12
                             滑动变阻器) */
int adjust_citie;            /* @0x6483A0 (4 B) — the type-91 (线圈与磁铁)
                             scan's found index */
int adjust_citie_y;              /* @0x6483A4 (4 B) — the type-91 scan's found y */
int dianxian_x;                 /* @0x6483A8 (4 B) — the wire-anchor X (the
                             8gK: find_dianxian_xy's OUTPUT — the
                             [gp-32344] slot → here; find_obj_to_move's
                             phase-1 distance test reads it via the slot) */
int dianxian_y;                 /* @0x6483AC (4 B) — the wire-anchor Y (the
                             [gp-24432] slot → here) */
/* AUDIT 2026-12-18 — THE "DEAD COLOUR SLOTS" WERE A MISREAD. 8gC (§38gq)
 * and 8gBM read [gp-22480] (0x646F10) and [gp-20928] (0x647520) as "0 IN
 * THE FILE, no reloc, no writer → NULL deref → dead-in-practice" and
 * mirrored them as null globals g_color_ptr/g_color_ptr2. Both are GLOBAL
 * .got entries (index >= DT_MIPS_LOCAL_GOTNO = 101; dynsym index = GOTSYM
 * 13 + idx − 101) which ld.so binds at load time WITHOUT relocations:
 *   0x646F10 → dynsym[2480] = _ZN2Qt5blackE (UND OBJECT) = Qt::black
 *   0x647520 → dynsym[2868] = _ZN2Qt3redE   (UND OBJECT) = Qt::red
 * (`QT_STATIC_CONST QColor & black/red` — qnamespace.h:54/59; the slot
 * holds &Qt::black, the `lw sX,0(v0)` loads the reference's QColor*.)
 * The same resolution was already made in 8eQ for vlColorLabel /
 * ColorPanelButton (Qt::black) and nk2skinbutton (Qt::gray). The users
 * (mouseMove's hhz preview, Draw_heihezi → Qt::black; Draw_pic /
 * Draw_xianquan_and_citie highlight + the rest of the drawing family →
 * Qt::red) now use the real colours, and the redraw family is LIVE, not
 * dead. The null-mirror globals are removed. */
int need_redo;            /* @0x6484CC (4 B) — the redraw-request flag (8fp:
                             procLongPress's case tails set 1; the readers
                             are the update/move family) */
QImage *bmp_fact_two_obj[200]; /* @0x6485C0 (800 B = 200 QImage* ptrs) — the
                              fact_two_obj image map (createJiuLiuFaDianJi/
                              createQuXian-family + the 79 referencing sites) */

/* The source images (0x6484D0..0x6485BC, one QImage each; the
 * dynsym names). loadOriginalImage fills them at start-up from the
 * picture files (not reconstructed yet), so here they stay
 * default-constructed (null). objmap is the blank image that
 * makeFactImageTurn2 copies; the bmp_* are the component pictures. */
QImage objmap;                  /* @0x6484D0 */
QImage bmp_dianzu;              /* @0x6484D4 */
QImage bmp_hdbzq;               /* @0x6484D8 */
QImage bmp_hk;                  /* @0x6484DC */
QImage bmp_dianzusi;            /* @0x6484E0 */
QImage bmp_bianzuxiang;         /* @0x6484E4 */
QImage bmp_gandianchi;          /* @0x6484E8 */
QImage bmp_xudianchi;           /* @0x6484EC */
QImage bmp_gandianchizu;        /* @0x6484F0 */
QImage bmp_xudianchizu;         /* @0x6484F4 */
QImage bmp_9vdianchi;           /* @0x6484F8 */
QImage bmp_dianyuan;            /* @0x6484FC */
QImage bmp_3_15ya;              /* @0x648500 */
QImage bmp_3_15ya2;             /* @0x648504 */
QImage bmp_06_3liu;             /* @0x648508 */
QImage bmp_06_3liu2;            /* @0x64850C */
QImage bmp_dianliuji;           /* @0x648510 */
QImage bmp_dianliuji2;          /* @0x648514 */
QImage bmp_dianyabiao;          /* @0x648518 */
QImage bmp_dianyabiao2;         /* @0x64851C */
QImage bmp_dianliubiao;         /* @0x648520 */
QImage bmp_dianliubiao2;        /* @0x648524 */
QImage bmp_oumubiao;            /* @0x648528 */
QImage bmp_wanyongbiao;         /* @0x64852C */
QImage bmp_haoanbiao;           /* @0x648530 */
QImage bmp_haoanbiao2;          /* @0x648534 */
QImage bmp_ddkg0;               /* @0x648538 */
QImage bmp_ddkg1;               /* @0x64853C */
QImage bmp_shdkg0;              /* @0x648540 */
QImage bmp_shdkg1;              /* @0x648544 */
QImage bmp_shdkg2;              /* @0x648548 */
QImage bmp_diandeng;            /* @0x64854C */
QImage bmp_xinhaodeng;          /* @0x648550 */
QImage bmp_xinhaodeng_hong;     /* @0x648554 */
QImage bmp_xinhaodeng_cheng;    /* @0x648558 */
QImage bmp_xinhaodeng_huang;    /* @0x64855C */
QImage bmp_xinhaodeng_lan;      /* @0x648560 */
QImage bmp_xinhaodeng_lv;       /* @0x648564 */
QImage bmp_xinhaodeng_qing;     /* @0x648568 */
QImage bmp_xinhaodeng_zi;       /* @0x64856C */
QImage bmp_dianling;            /* @0x648570 */
QImage bmp_dianling1;           /* @0x648574 */
QImage bmp_baoxiansi0;          /* @0x648578 */
QImage bmp_baoxiansi1;          /* @0x64857C */
QImage bmp_erjiguan;            /* @0x648580 */
QImage bmp_dcjdq0;              /* @0x648584 */
QImage bmp_dcjdq1;              /* @0x648588 */
QImage bmp_yinchuxian;          /* @0x64858C */
QImage bmp_shuiweiji;           /* @0x648590 */
QImage bmp_swjyemian;           /* @0x648594 */
QImage bmp_wenduji;             /* @0x648598 */
QImage bmp_xianquan0;           /* @0x64859C */
QImage bmp_xianquan1;           /* @0x6485A0 */
QImage bmp_citie0;              /* @0x6485A4 */
QImage bmp_citie1;              /* @0x6485A8 */
QImage bmp_qiege0;              /* @0x6485AC */
QImage bmp_qiege1;              /* @0x6485B0 */
QImage bmp_jinshugan;           /* @0x6485B4 */
QImage bmp_djctn;               /* @0x6485B8 */
QImage bmp_djcts;               /* @0x6485BC */
/* @0x648908 (44 B): the 电灯 bulb images (11 QImages); [0] is the
 * default bulb createDengPao copies. Filled by loadOriginalImage. */
QImage bmp_deng[11];

/* initWeiAnBiaoJieXianZhu — @0x58BF88 (148 B — DECODED REAL 8fe). THE
 * MACHINE ("微安表接线柱" init — the microammeter connection-POST palette;
 * the vendor's mangled name _Z23initWeiAnBiaoJieXianZhui = the 23-char
 * name + the int param "i" — c++filt-verified 8fe; the first attempt
 * mis-parsed the trailing i as part of the name):
 * e = &fact_two_obj[i]; t = e[2] (+8 — the meter type createWeiAnBiao's
 * getType() wrote there); the per-type palette: t == 2 → +40=17, +44=25,
 * +48=17, +52=25, +104=-18, +108=25, +112=-18, +116=25; else → +40=-18,
 * +44=25, +48=-18, +52=25, +104=17, +108=25, +112=17, +116=25. The
 * DianLiuJi palette-A/B shape — DianLiuJi INLINES its palettes, WeiAnBiao
 * factors them out into this free function (which READS the +8 type). */
void initWeiAnBiaoJieXianZhu(int i)
{
    int* e = (int*)((char*)fact_two_obj + i * 312);
    if (e[2] == 2) {
        e[10] = 17;  e[11] = 25;  e[26] = -18; e[27] = 25;   /* +40/44, +104/108 */
        e[12] = 17;  e[13] = 25;  e[28] = -18; e[29] = 25;   /* +48/52, +112/116 */
    } else {
        e[10] = -18; e[11] = 25;  e[26] = 17;  e[27] = 25;
        e[12] = -18; e[13] = 25;  e[28] = 17;  e[29] = 25;
    }
}

/* initPuTongFuTeBiaoJieXianZhu — @0x58BE80 (132 B — DECODED REAL 8fg;
 * the mangled name _Z28initPuTongFuTeBiaoJieXianZhui = the 28-char name
 * + the int param "i" — the 8fe c++filt rule applied up front). THE
 * MACHINE ("普通伏特表接线柱" init — the voltmeter connection-post
 * palette): e = &fact_3_15vbiao[i] (the 144-B stride); t = e[8] (+32 —
 * the type createPuTongFuTeBiao's getType() wrote there); the per-type
 * palette: t == 1 → +44=-18, +48=25, +68=3, +72=25, +80=16, +84=25;
 * else → +44=18, +48=25, +68=-3, +72=25, +80=-18, +84=25. The
 * initWeiAnBiaoJieXianZhu shape (branch on the +32/+8 type, write the
 * terminal palette) — for the 144-B entry array. */
void initPuTongFuTeBiaoJieXianZhu(int i)
{
    int* e = (int*)((char*)fact_3_15vbiao + i * 144);
    if (e[8] == 1) {           /* +32 — the type getType() wrote */
        e[11] = -18; e[12] = 25;              /* +44/+48 */
        e[17] = 3;    e[18] = 25;             /* +68/+72 */
        e[20] = 16;   e[21] = 25;             /* +80/+84 */
    } else {
        e[11] = 18;  e[12] = 25;              /* +44/+48 */
        e[17] = -3;   e[18] = 25;             /* +68/+72 */
        e[20] = -18;  e[21] = 25;             /* +80/+84 */
    }
}

/* initPuTongAnPeiBiaoJieXianZhu — @0x58BF04 (132 B — DECODED REAL 8fy;
 * the mangled name _Z29initPuTongAnPeiBiaoJieXianZhui = the 29-char
 * name "initPuTongAnPeiBiaoJieXianZhu" + the int param "i" — the 8fr
 * mangled-name rule). THE MIRROR of initPuTongFuTeBiaoJieXianZhu (8fg
 * — the same 132-B shape, verified instruction-for-instruction) with
 * the AMMETER's own palette (the per-component-literal rule — NOT a
 * copy-paste): e = &fact_06_3abiao[i] (the 144-B stride — the
 * [gp-22064] slot → 0x7F4B28 ✓); t = e[8] (+32 — the type):
 * t == 1 → +44=−18, +48=25, +68=16, +72=25, +80=3, +84=25; else →
 * +44=18, +48=25, +68=−18, +72=25, +80=−4, +84=25. (FuTe's (+68,+80)
 * pair = (3,16)/(−3,−18); AnPei's = (16,3)/(−18,−4) — the vendor's
 * per-component constants DIFFER. new_all_data's step-9 loop calls it
 * ×200 AFTER zeroing +32 → the else path always wins there; the
 * function itself is type-general.) */
void initPuTongAnPeiBiaoJieXianZhu(int i)
{
    int* e = (int*)((char*)fact_06_3abiao + i * 144);
    if (e[8] == 1) {           /* +32 — the type */
        e[11] = -18; e[12] = 25;              /* +44/+48 */
        e[17] = 16;   e[18] = 25;             /* +68/+72 */
        e[20] = 3;    e[21] = 25;             /* +80/+84 */
    } else {
        e[11] = 18;  e[12] = 25;              /* +44/+48 */
        e[17] = -18; e[18] = 25;              /* +68/+72 */
        e[20] = -4;  e[21] = 25;              /* +80/+84 */
    }
}




/* loadFactImage — @0x58DC40 (2044 B). Resets the record's picture to a
 * fresh copy of its component's source image (by type; the meters with
 * two terminal directions pick by the +8 state). Other types keep their
 * picture. The case order is the vendor's: each case's temporary has
 * its own stack slot, allocated in source order. Notes 16 §79. */
void loadFactImage(int i)
{
    switch (FOBJ(i).type) {     /* +4 the type */
    case 1:
        *bmp_fact_two_obj[i] = bmp_dianzu.copy();
        break;
    case 13:
        *bmp_fact_two_obj[i] = bmp_dianzusi.copy();
        break;
    case 14:
        *bmp_fact_two_obj[i] = bmp_bianzuxiang.copy();
        break;
    case 2:
        *bmp_fact_two_obj[i] = bmp_dianyuan.copy();
        break;
    case 21:
        *bmp_fact_two_obj[i] = bmp_gandianchi.copy();
        break;
    case 22:
        *bmp_fact_two_obj[i] = bmp_xudianchi.copy();
        break;
    case 23:
        *bmp_fact_two_obj[i] = bmp_gandianchizu.copy();
        break;
    case 24:
        *bmp_fact_two_obj[i] = bmp_xudianchizu.copy();
        break;
    case 25:
        *bmp_fact_two_obj[i] = bmp_9vdianchi.copy();
        break;
    case 4:
        if (FOBJ(i).flag == 1)          /* +8 the terminal direction */
            *bmp_fact_two_obj[i] = bmp_dianyabiao.copy();
        else if (FOBJ(i).flag == 2)
            *bmp_fact_two_obj[i] = bmp_dianyabiao2.copy();
        break;
    case 5:
        if (FOBJ(i).flag == 1)          /* +8 the terminal direction */
            *bmp_fact_two_obj[i] = bmp_dianliubiao.copy();
        else if (FOBJ(i).flag == 2)
            *bmp_fact_two_obj[i] = bmp_dianliubiao2.copy();
        break;
    case 53:
        *bmp_fact_two_obj[i] = bmp_oumubiao.copy();
        break;
    case 54:
        *bmp_fact_two_obj[i] = bmp_wanyongbiao.copy();
        break;
    case 55:
        if (FOBJ(i).flag == 1)          /* +8 the terminal direction */
            *bmp_fact_two_obj[i] = bmp_haoanbiao.copy();
        else if (FOBJ(i).flag == 2)
            *bmp_fact_two_obj[i] = bmp_haoanbiao2.copy();
        break;
    case 61:
        *bmp_fact_two_obj[i] = bmp_xinhaodeng.copy();
        break;
    case 62:
        *bmp_fact_two_obj[i] = bmp_dianling.copy();
        break;
    case 82:
        *bmp_fact_two_obj[i] = bmp_erjiguan.copy();
        break;
    case 83:
        *bmp_fact_two_obj[i] = bmp_yinchuxian.copy();
        break;
    case 84:
        *bmp_fact_two_obj[i] = bmp_shuiweiji.copy();
        break;
    case 85:
        *bmp_fact_two_obj[i] = bmp_wenduji.copy();
        break;
    }
}

/* makeFactImageSymbol — @0x58E43C (6880 B). Redraws the record's
 * picture as its circuit symbol (show_sign mode) for the 13 component
 * types that have one; other types get a blank picture of the same size.
 * Coordinates are relative to the symbol centre (+176/+180, pal[34]/[35])
 * and the terminal offsets (pal[0]/[16], pal[2]/[18], pal[6]/[22]). The
 * picture is drawn on a QPixmap and converted back with an alpha
 * buffer. The cross-jumped tails in the vendor are written out per case.
 * Notes 16 §79. */
void makeFactImageSymbol(int i)
{
    QPixmap pm((bmp_fact_two_obj[i])->size());
    pm.fill(Qt::transparent);
    VLPainter p(&pm);
    p.setPen(QPen(Qt::black, 1, Qt::SolidLine));
    p.setBrush(Qt::NoBrush);
    switch (FOBJ(i).type) {
    case 62:     /* 电铃 bell */
        p.moveTo(FOBJ(i).pal[34] - 5, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 5, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] - 3);
        p.Arc(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 8, FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 1,
              FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] - 3, FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 12, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 5, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 12, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 1);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] + 1);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 1);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] + 1);
        break;
    case 1:     /* 电阻 resistor */
        p.Rectangle(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35] - 4, FOBJ(i).pal[34] + 11, FOBJ(i).pal[35] + 4);
        p.moveTo(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 20, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 20, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 2:     /* 电源 cell */
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 15, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 15, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] + 2);
        break;
    case 6:     /* 电灯 lamp */
        p.Ellipse(FOBJ(i).pal[34] - 6, FOBJ(i).pal[35] - 6, FOBJ(i).pal[34] + 6, FOBJ(i).pal[35] + 6);
        p.moveTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] + 4);
        p.moveTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] - 4);
        p.moveTo(FOBJ(i).pal[34] + 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 14, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 14, FOBJ(i).pal[35]);
        p.moveTo(0, FOBJ(i).pal[35] - 2);
        p.lineTo(0, FOBJ(i).pal[35] + 2);
        p.moveTo((bmp_fact_two_obj[i])->width() - 1, FOBJ(i).pal[35] - 2);
        p.lineTo((bmp_fact_two_obj[i])->width() - 1, FOBJ(i).pal[35] + 2);
        break;
    case 13:     /* 电阻丝 resistance wire */
        p.moveTo(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 8, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] + 2, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] + 6, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] + 8, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] + 11, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 19, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 19, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 14:     /* 变阻箱 */
        p.Rectangle(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] - 11, FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] + 11);
        p.moveTo(FOBJ(i).pal[34], FOBJ(i).pal[35] - 11);
        p.lineTo(FOBJ(i).pal[34], FOBJ(i).pal[35] - 17);
        p.moveTo(FOBJ(i).pal[34], FOBJ(i).pal[35] + 11);
        p.lineTo(FOBJ(i).pal[34], FOBJ(i).pal[35] + 17);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] - 15);
        p.lineTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] - 15);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] + 15);
        p.lineTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] + 15);
        break;
    case 21:     /* 干电池 */
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 10);
        p.lineTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] + 10);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] + 5);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 45, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 45, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 22:     /* 蓄电池 */
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 13);
        p.lineTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] + 7);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] - 8);
        p.lineTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] + 2);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 20, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 20, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 1);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 1);
        break;
    case 23:     /* 干电池组 */
        p.moveTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.setPen(Qt::DotLine);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] + 1);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 1);
        p.setPen(Qt::SolidLine);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 25, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 25, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 24:     /* 蓄电池组 */
        p.moveTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.setPen(Qt::DotLine);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] + 1);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 1);
        p.setPen(Qt::SolidLine);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 20, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 20, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[6], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[6], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[22], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[22], FOBJ(i).pal[35] + 2);
        break;
    case 25:     /* 9V 电池 */
        p.moveTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] + 2);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 9, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 9, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 61:     /* 信号灯 */
        p.Ellipse(FOBJ(i).pal[34] - 6, FOBJ(i).pal[35] - 6, FOBJ(i).pal[34] + 6, FOBJ(i).pal[35] + 6);
        p.moveTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] + 4);
        p.moveTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] - 4);
        p.moveTo(FOBJ(i).pal[34] + 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 15, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 15, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] + 2);
        break;
    case 82:     /* 二极管 */
        p.moveTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] + 3);
        p.moveTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] - 1);
        p.lineTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] + 1);
        p.moveTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 1);
        p.lineTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] + 1);
        p.moveTo(FOBJ(i).pal[34] + 2, FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + 2, FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34], FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34], FOBJ(i).pal[35] + 3);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] + 3);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 16, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 16, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    }
    p.end();
    *bmp_fact_two_obj[i] = pm.toImage().convertToFormat(QImage::Format_ARGB32);
    /* alpha is part of the ARGB32 image */
}

/* makeImageTransparent — @0x58FF1C (436 B). Converts img to 32 bpp with
 * an alpha buffer and makes every pixel of the given colour fully
 * transparent (the component bitmaps use white, 0xffffff). Notes 16 §80. */
void makeImageTransparent(QImage& img, int color)
{
    int w = img.width();
    int h = img.height();
    QColor c = QColor::fromRgb(QRgb(color));
    uchar r = c.red();
    uchar g = c.green();
    uchar b = c.blue();
    img = img.convertToFormat(QImage::Format_ARGB32);
    uchar* p = img.bits();             /* 32 bpp: B, G, R, A per pixel */
    for (int y = 0; y < h; y++) {
        uchar* line = p + y * w * 4;
        for (int x = 0; x < w; x++) {
            if (line[x * 4] == b && line[x * 4 + 1] == g && line[x * 4 + 2] == r)
                line[x * 4 + 3] = 0;
        }
    }
}


/* makeFactImageTurn2 — @0x590830 (508 B). With b, first reset the
 * record's picture to a copy of objmap. Then rotate it for the record's
 * state (+8): 3 → 90+180, 5 → twice 90+180, 7 → 180+90, anything else
 * unchanged. Notes 16 §79. */
void makeFactImageTurn2(int i, bool b)
{
    if (b)
        *bmp_fact_two_obj[i] = objmap.copy();
    switch (FTO_I[i * 78 + 2]) {
    case 3:
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        break;
    case 5:
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        break;
    case 7:
        makeFactImageTurn_180(i);
        makeFactImageTurn_90(i);
        break;
    }
}

void makeFactImageTurn(int i)
{
    int* e = (int*)((char*)fact_two_obj + i * 312);
    int type = e[1];                   /* +4 */
    if (type == 22 || type == 24) {
        if (e[2] == 3) {               /* +8 — the state == 3 check */
            makeFactImageTurn_90(i);   /* the STUB free functions */
            makeFactImageTurn_180(i);
            makeFactImageTurn_90(i);
        }
        return;
    }
    makeFactImageTurn2(i, 0);          /* the vendor's tail call */
}

/* make_fact_two_obj_pic — @0x590AF4 (360 B). Makes sure the record has
 * a QImage, reloads its picture (loadFactImage), draws the circuit
 * symbol instead when show_sign is on and the type has one, then
 * applies the record's rotation (makeFactImageTurn).
 *
 * The type switch is a jump table at 0x5D2EE4 (83 entries). Its 13
 * symbol types match makeFactImageSymbol's cases. The old reading
 * (0x5D2EF4, "types 79..82 jump into dingyibl") was 16 bytes off; the
 * types and the early return built from it were wrong until §79.
 * The pointer-typed null test gives the vendor's block layout (the
 * vendor array is presumably QImage*[200]). Notes 16 §79. */
void make_fact_two_obj_pic(int i)
{
    if (bmp_fact_two_obj[i] == 0)
        bmp_fact_two_obj[i] = new QImage;
    loadFactImage(i);
    switch (FOBJ(i).type) {
    case 1: case 2: case 6: case 13: case 14: case 21: case 22:
    case 23: case 24: case 25: case 61: case 62: case 82:
        if (show_sign == 1)            /* the types makeFactImageSymbol draws */
            makeFactImageSymbol(i);
        break;
    }
    makeFactImageTurn(i);
}

/* free_all_data — @0x58D420 (284 B — DECODED REAL 8fs — the canvas data
 * model image cleanup). THE MACHINE: TWO free loops. LOOP 1: the 10
 * fun_graph_map slots ([gp-31260] = slot 0x644CC4 → 0x6488E0 — 40 B =
 * 10 ptrs ✓): for i in 0..9: if (fun_graph_map[i]) → ~QImage +
 * operator delete + slot = 0. LOOP 2 (FUSED): bmp_fact_two_obj[200]
 * ([gp-23524] → 0x6485C0, the 800-B end = s3) AND pic[200] (the 16-B
 * stride — [gp-21540] → 0x648934, s2 += 16/iter): for i in 0..199:
 * if (bmp[i]) → ~QImage + delete + bmp[i] = 0; THEN if (pic[i]+0) →
 * ~QImage + delete + pic[i]+0 = 0 (the pic entry's +0 field — the
 * QImage* — freed; the +12 field untouched here — saveToFile's
 * domain). The delete = ~QImage(s0) then operator delete(s0) (the C++
 * delete does both). D1 + newProject call this. */
void free_all_data()
{
    /* The arrays hold QImage pointers; reading them as pointers gives the
     * vendor's branch layout (2026-12-19). */
    QImage** fg = fun_graph_map;
    QImage** fo = bmp_fact_two_obj;
    for (int i = 0; i < 10; i++) {
        if (fg[i]) {
            delete fg[i];
            fg[i] = 0;
        }
    }
    for (int i = 0; i < 200; i++) {
        if (fo[i]) {
            delete fo[i];
            fo[i] = 0;
        }
        if (pic[i].img) {      /* the 16-B entry's +0 field */
            delete pic[i].img;
            pic[i].img = 0;
        }
    }
}

/* Defined in vldlk.cpp (the vendor's -fno-exceptions free-function TU;
 * notes 16 §86). */
void deal_heihezi_data();
void auto_make_dotxy();
void fact_to_obj();
int found_first_jie(int n);
int make_dlk_link();
void write_hls();
void write_answer();
int make_dlk_apart();
void deal_dianxian_data();
void deal_fact_dcjdq_data();
void deal_fact_06_3abiao_data();
void deal_fact_3_15vbiao_data();
void deal_fact_hdbzq_data();
void deal_fact_ddszkg_data();
void deal_zhu_shi_s_data();



/* make_fun_graph_bitmap — @0x58C01C (8 B — DECODED 8fv: the vendor's
 * function IS A NO-OP — `jr ra` + nop, the int param unused; createQuXian's
 * claim tail calls it but it does NOTHING — the "bitmap for the i-th
 * graph" name is a red herring). The skeleton's empty body ALREADY
 * matches the vendor exactly. */
void make_fun_graph_bitmap(int i);
void prepar_fun_graph(int i);

/* The HLS cluster (the §38eg — the doing() prelude's free functions; the
 * 8gH declarations — the move* family shares the prelude; the HLS round
 * will fill): */
void fact_to_obj();     /* @0x5C5DA4 (2260 B) — REAL 8gAA (the 8fw note's "176?"
                           was a GUESS — the real size is 2260) */
int make_dlk_link();    /* @0x5C80B0 (504 B) — implemented (8gM; returns 0) */
void NK2_Write_hls();   /* @0x58C024 (28 B) — calls write_hls */
void NK2_HLS_fun();     /* @0x58C040 (1168 B) — REAL 8gAD */
void write_answer();    /* @0x5C515C (2108 B) — REAL 8gAB */
int make_dlk_apart();   /* @0x5C7228 (176 B) — implemented (returns 0) */
int runcx(int);         /* vlcal.cpp @0x5ACE28 — doing's poll loop */
extern int errortype;   /* vlcal.cpp @0x725BA0..A8 — runcx's error triple */
extern int errorbh;
extern int errorhs;
extern int I;              /* @0x7FDA50 (4 B) — the HLS input global (the
                           doing prelude reads it before NK2_HLS_fun; the
                           move* family copies it to J — the
                           delay-slot store BEFORE the call) */
extern int J;              /* @0x7FDA54 (4 B) — the HLS output global */
extern int bianliang_no[4002];  /* the vendor name (was T4). The vendor object is
                           only 4008 B (501 x 8): write_hls overflows it into
                           I, J and a[] once ids pass 501 (more than about
                           166 junction entries). That layout-dependent
                           overflow is not reproduced; ours is sized to
                           the maximum use (2026-12-18). */
                                 /* @0x7FCAA8 (16008 B = 4002 ints — the write_hls
                           24-B-entry builder: +0..7 = the header (never
                           written by write_hls), then n_anon 24-B anon
                           entries {id, anon+24, id+1, anon+28, id+2,
                           anon+32} (phase 3), then n_wire 8-B wire
                           entries {counter, wire+824} (phase 4). Max
                           usage = 8+24×500+8×500 = 16008 B; the vendor's
                           real allocation is UNKNOWN (stripped) — sized
                           to the max usage. */
extern int a[];         /* the 8gAC fwds — the definitions sit in the
                           initGlobalVar-target block BELOW (the
                           fact_dcjdq pattern); write_hls paints the
                           model matrix (a — the 501-double rows) +
                           resets b/answer */
extern int b[];
extern int answer[];
extern int over[];      /* the 8gAD fwd — the definition sits in the
                           initGlobalVar-target block BELOW (the
                           fact_dcjdq pattern); NK2_HLS_fun reads/writes
                           the over[501] free-slot tracker */

/* The HLS cluster stubs (the 8gH — name-matched; the HLS round fills): */

void write_hls();       /* @0x5C4AD4 (1664 B) — defined below */

void NK2_Write_hls()
{
    /* @0x58C024 (28 B): a tail jump to write_hls. */
    write_hls();
}
void NK2_HLS_fun()
{
    /* @0x58C040 (1168 B — DECODED 8gP, **REAL 8gAD** — the full
     * transcription; the complete CFG RE-DERIVED from hlsf.txt/hlsf2.txt
     * (294 lines, raw objdump) per the decode-first discipline — **EIGHT
     * map corrections**:
     * (a) the 2004-B local buffer = **INTs** (501 ints), NOT "501
     *     doubles";
     * (b) phase 3 scales **a's row s3** (a_row_s3[i] = f2 × a_row_s3[i],
     *     i = 1..hlsJ — skipping i == s4 → the 1.0 store + local[s3] =
     *     s4, and e == f6 → the skip), NOT "the b region";
     * (c) the found-slot store = **over[s3] = s3**, NOT "over[k] = s3";
     * (d) phase 4 is a running **MAX** of |a| (the update fires when
     *     f6 <= |e|), NOT a "running-min";
     * (e) **THE f2 DIVISOR'S ORIGIN (the 8gP open question)**: f2 =
     *     1.0/f0 where f0 = the SIGNED value at the last max update
     *     (the 0x58C178 div.d) — and on the a2v == 0 path f2 = |the
     *     last scanned element| (the min block's abs.d @0x58C29C — the
     *     $f2 register's LAST writer);
     * (f) **THE 0x58C4B0 PATH (the other open question)**: the
     *     elimination element == 1.0 → [a2] −= piv (the sub WITHOUT
     *     the mul);
     * (g) the pivot = a_row_row[s4] (the 0x58C3B4 v1 walk — column s4
     *     of each row), the elimination: a_row_row[col] −= piv ×
     *     a_row_s3[col] + the b_dbl[row] −= piv × b_dbl[s3];
     * (h) the a2 register is **NEVER RELOADED** — over[1] (a2v) governs
     *     the whole pass; the over[2..] scan RESTARTS from over[2] on
     *     every k increment (the vendor's inefficiency) and is
     *     **UNBOUNDED** (runs past over[500] if no 0/1 — quirk).
     *
     * THE SEMANTICS: **the iterative Gaussian-style ELIMINATION
     * SOLVER** — each outer pass: the over search → the max-|a|
     * accumulation over rows k0..hlsI (cols 1..hlsJ) → the row-s3
     * scaling (× f2; the s4 element → 1.0; local[s3] = s4) → the
     * b_dbl[s3] scaling → the per-row elimination (row != s3, pivot =
     * a_row_row[s4] != 0: a_row_row[col] −= piv × a_row_s3[col] (or
     * −= piv when the element == 1.0); b_dbl[row] −= piv ×
     * b_dbl[s3]) → REPEAT until f6 == 0.0 → THE FINAL COPY:
     * answer_dbl[local[i]] = b_dbl[i] (i = 1..hlsI) → RETURN.
     *
     * THE PASS DISPATCH (the a2v = over[1] structure):
     * - over[1] == 0 → FOUND_ZERO: the max accumulation over rows
     *   1..hlsI → the elimination with f2 = |last element| + the
     *   DIRECT over[s3] = s3 store (the 0x58C2E4 path).
     * [2026-12-20: "== 1" below reads "== k": row k already used]
     * - over[1] == 1 → the k runs to hlsI+1 with NO max accumulation
     *   → f6 == 0 → THE FINAL COPY + RETURN (no elimination).
     * - over[1] >= 2 → the over[2..] scan: first 0 → FOUND_ZERO (a2v
     *   stays >= 2 → the elimination with the RECIPROCAL f2 = 1.0/f0
     *   + the over[2..hlsI] zero-scan store); first 1 → the k loop →
     *   the final copy + RETURN.
     *
     * THE OVERFLOWS (the vendor's SAME flaws — faithful, no checks):
     * I > 500 → the local[501] + the memset(over, hlsI×4+4) run
     * past their arrays (I ≤ 3×500+500 after write_hls's phases
     * 7-9 in the worst case); the gate (I <= 0 → RETURN) + the
     * memsets run BEFORE it (the vendor's order).
     *
     * THE $f2 REGISTER'S MULTIPLE ROLES (transcribed as one C
     * variable): |e| (the max block) → 1.0/f0 (the recip) → piv × e
     * (the elimination) → piv × b_dbl[s3] (the b elimination). */

    int local[501];           /* the 2004-B stack buffer — INTs (8gAD-fix (a)) */
    int hlsI;
    int hlsJ;
    int k, i, t0, row;
    int s3 = 0, s4 = 0;       /* the max-update (row, col) — the s3/s4 registers */
    int a2v;                  /* over[1] — NEVER RELOADED (quirk (h)) */
    double f0 = 0.0;          /* the signed value at the last max update */
    double f6 = 0.0;          /* the running max of |a| */
    double f2 = 0.0;          /* the $f2 register (the multiple roles — doc above) */
    double piv;               /* the $f4:$f5 — the pivot / 1.0 */
    double e;
    int* abase = a;           /* the t3 */
    int* bbase = b;           /* the t4 */
    int t6;

    memset(local, 0, sizeof(local));          /* the 2004 B (0x58C088) */
    memset(over, 0, I * 4 + 4);               /* (I+1) ints (0x58C0AC) */
    hlsI = I;                                 /* read after the memsets */
    hlsJ = J;
    t6 = hlsI + 1;
    if (hlsI <= 0)
        return;                                /* the 0x58C0C8 gate */

   OUTER:                                      /* 0x58C118 */
    f0 = 0.0;
    f6 = 0.0;
    k = 1;
    a2v = over[1];

   PHASE_A:                                    /* 0x58C12C — the over test */
    if (a2v == 0)
        goto FOUND_ZERO;
    /* "is row k already a pivot row?": over[] lists the used rows
     * (over[s3] = s3), zero-terminated. The vendor compares with k (a0 is
     * both the row counter and the compare value: li a0,1 @0x58C124,
     * beq a2,a0 @0x58C134, bne v1,a0 @0x58C14C, addiu a0,a0,1 @0x58C154).
     * Corrected 2026-12-20: the 8gAD transcription compared with the
     * constant 1. */
    if (a2v == k)
        goto K_INC;
    /* the over[2..] scan (0x58C13C — restarts from over[2] each time;
     * UNBOUNDED — quirk (h)) */
    {
        int* v0 = over + 2;
        for (;;) {
            int v1 = *v0;
            v0++;                              /* the 0x58C148 */
            if (v1 == 0)
                goto FOUND_ZERO;               /* k unchanged */
            if (v1 == k)
                goto K_INC;
        }
    }

   FOUND_ZERO:                                 /* 0x58C248 — k != 0 always */
    if (hlsJ <= 0)
        goto K_INC;                            /* the 0x58C258 blez */
    /* the max block (0x58C25C — row k, the elements 1..hlsJ at
     * a + k×4008 + 8×col): the update when f6 <= |e| (the c.le.d +
     * bc1f — the RUNNING MAX of |a|, correction (d)) */
    {
        int col = 1;
        double* vp = (double*)((char*)abase + k * 4008 + 8);
        for (;;) {
            e = *vp;
            vp++;                              /* the 0x58C2AC delay — ALWAYS */
            f2 = fabs(e);                      /* the 0x58C29C abs.d — $f2 = |e| */
            if (f6 <= f2) {
                f6 = f2;                       /* the 0x58C2B0 mov.d */
                f0 = e;                        /* the 0x58C2B4 mov.d */
                s3 = k;
                s4 = col;
            }
            col++;
            if (col > hlsJ)                    /* the bne v1,a3 (hlsJ+1) */
                break;
        }
    }
    /* b 0x58C158 with k++ in the delay slot (0x58C2CC/0x58C2D0): the target
     * is K_INC's exit test, just after its own k++ — so this is K_INC.
     * Corrected 2026-12-20: it was `k++; goto PHASE_A;`, which skipped the
     * k > hlsI test and ran past the last row. */
    goto K_INC;

   K_INC:                                      /* 0x58C154 */
    k++;
    if (k <= hlsI)
        goto PHASE_A;                          /* a2v unchanged */
    /* THE EXHAUSTED (0x58C164 — k > hlsI) */
    if (f6 == 0.0) {                           /* the c.eq.d $f6,$f8 */
        /* THE FINAL COPY (0x58C2EC) → RETURN: answer_dbl[local[i]] =
         * b_dbl[i] (i = 1..hlsI — the source = b+8, the 0x58C170 delay) */
        for (i = 1; i <= hlsI; i++)
            *(double*)((char*)answer + local[i] * 8) =
                *(double*)((char*)bbase + 8 + (i - 1) * 8);
        return;
    }
    /* the reciprocal is in the beqz's delay slot (0x58C178), so both paths
     * get it; the store appends s3 to the used-row list: over[k] = s3
     * (sll v0,a0,2 / sw s3 @0x58C1A4..0x58C1AC, a0 = the slot index k).
     * Corrected 2026-12-20: the a2v == 0 path skipped the reciprocal, and
     * both paths stored over[s3] = s3. */
    f2 = 1.0 / f0;                             /* the 0x58C178 div.d — correction (e) */
    if (a2v == 0) {                            /* the 0x58C174 beqz → 0x58C2E4 */
        k = 1;                                 /* the 0x58C2E8 delay */
        over[k] = s3;                          /* the 0x58C1AC */
        goto SCALING;
    }
    /* a2v != 0: the over[2..hlsI] zero scan (0x58C180) */
    k = 1;
    {
        int* v1p = over + 2;                   /* the 0x58C180 */
        for (;;) {
            k++;                               /* the 0x58C184 */
            if (k > hlsI)
                break;                         /* the 0x58C18C → SCALING (no store) */
            if (*v1p != 0) {
                v1p++;                         /* the 0x58C1A0 delay */
                continue;
            }
            break;                             /* the zero found → the store */
        }
        if (k <= hlsI)
            over[k] = s3;                      /* the 0x58C1AC (found only) */
    }

   SCALING:                                    /* 0x58C1B0 — correction (b) */
    if (hlsJ > 0) {
        double* vp = (double*)((char*)abase + s3 * 4008 + 8);          /* the 0x58C1E8 */
        double* mp = (double*)((char*)abase + (s3 * 501 + s4) * 8);    /* the 0x58C1EC — a_row_s3[s4] */
        piv = 1.0;                             /* the 0x58C1FC mov.d $f4,$f18 */
        for (i = 1; i <= hlsJ; i++) {
            if (i == s4) {                     /* the 0x58C200 beq a2,s4 */
                *mp = 1.0;                     /* the 0x58C2D4 */
                local[s3] = s4;                /* the 0x58C2E0 delay */
            } else {
                e = *vp;
                /* $f6 is zeroed just before (mtc1 zero @0x58C1CC/0x58C1E4):
                 * zero elements are skipped. Corrected 2026-12-20: it was
                 * compared with the running max. */
                if (e != 0.0) {                /* the 0x58C218 */
                    *vp = f2 * e;              /* the 0x58C228 mul.d */
                }
            }
            vp++;
        }
    }
    /* THE ELIMINATION (0x58C32C/0x58C334) */
    {
        double* bp = (double*)((char*)bbase + s3 * 8);   /* the 0x58C334 — b_dbl[s3] */
        if (*bp != 0.0)                        /* the 0x58C348 c.eq.d $f0,$f8 */
            *bp = f2 * *bp;                    /* the 0x58C358 — the b_dbl[s3] scaling */
        for (row = 1; row <= hlsI; row++) {    /* the t1 = 1..hlsI (the t6 bound) */
            if (row == s3)
                continue;                      /* the 0x58C3AC beq t1,s3 */
            piv = *(double*)((char*)abase + row * 4008 + s4 * 8);  /* the 0x58C3B4 — a_row_row[s4] */
            if (piv == 0.0)
                continue;                      /* the 0x58C3C4 c.eq.d $f4,$f12 */
            if (hlsJ > 0) {
                double* sp = (double*)((char*)abase + s3 * 4008 + 8);         /* the 0x58C3E0 — a3 */
                double* tp = (double*)((char*)abase + 4016 + (row - 1) * 4008); /* the 0x58C3E8 — a_row_row[1] */
                /* one double per column (addiu a3/a2,8 @0x58C448/0x58C450;
                 * corrected 2026-12-20: it stepped 2 doubles) */
                for (t0 = 0; t0 < hlsJ; t0++, sp++, tp++) {
                    e = *sp;
                    if (e == 0.0)
                        continue;              /* the 0x58C404 */
                    if (e == 1.0)
                        *tp -= piv;            /* the 0x58C4B0 — correction (f): the sub WITHOUT the mul */
                    else
                        *tp -= piv * e;        /* the 0x58C424/0x58C438 */
                }
            }
            /* the b elimination (0x58C454) */
            e = *bp;                           /* b_dbl[s3] (the t2 — post-scaling) */
            if (e != 0.0) {
                double* qp = (double*)((char*)bbase + 8 + (row - 1) * 8);  /* the 0x58C394/0x58C4A4 — b_dbl[row] */
                *qp -= piv * e;                /* the 0x58C474/0x58C488 */
            }
        }
    }
    goto OUTER;                                /* the 0x58C4A0 beq t1,t6 → 0x58C118 */
}

/* The initGlobalVar memset targets (the §38el blueprint — now NAMED): */
int answer[1002];    /* @0x9E95A0 (4008 B) */
int over[501];       /* @0x9E8DC8 (2004 B) */
int b[1002];         /* @0x9E7E20 (4008 B) — the §38eg NK2_HLS_fun "FP global" */
extern int a[502002];       /* @0x7FDA58 (2008008 B = 501 x 501 doubles) — the big model array (the
                        §38eg I/J @0x7FDA50/54 sit just before it) */
/* The element types are GUESSES (int — the sizes are 4-divisible; the
 * memset doesn't care; the HLS/wire rounds will retype as needed). */

VLECanvasView::VLECanvasView(QWidget* parent)
    : QWidget(parent),  /* @0x5596ac — the 3-param QWidget ctor */
      m_ptr208(0),     /* @0x55971c — in the init list: between the QPixmaps */
      m_bgFlag(0)      /* @0x559720    and VLEDraw's ctor (declaration order) */
{
    /* The member ctors run in declaration order (QPixmap×3 @+156/+172/+188,
     * VLEDraw @+216, NK2Mp3 @+524 — all automatic here). m_ptr204 and
     * m_timer are not zeroed: initUI() creates both QTimers before any use
     * (the old belt-and-braces zeroing removed 2026-12-18). */
    initUI();          /* @0x55975c→0x559208 */
}

VLECanvasView::~VLECanvasView()
{
    /* @0x525890 (608 B — DECODED): vptr re-store (automatic) → stop()
     * (@0x5258cc→0x525590) → delete the three heap pointers via vtable
     * slot 1 (D0): [+520] (@0x5258d4-4900 — the timer), [+204]
     * (@0x525904-4930), [+208] (@0x525934-4960) → free_all_data()
     * (@0x525964→0x58d420) → ~NK2Mp3(+524) (@0x52597c→0x4bd448) →
     * ~VLEDraw(+216) (@0x525994→0x567ecc) → ~QPixmap(+188/+172/+156) →
     * ~QWidget. Each pointer is deleted and cleared inside its null
     * check (completed 2026-12-18: +204 = the long-press QTimer, +208 =
     * the QPopupMenu; they were skipped while untyped). The member dtors
     * (m_mp3, m_draw, the QPixmaps) run automatically. */
    stop();
    if (m_timer) {
        delete m_timer;   /* @0x5258d4-4900 */
        m_timer = 0;
    }
    if (m_ptr204) {
        delete m_ptr204;  /* @0x525904-4930 */
        m_ptr204 = 0;
    }
    if (m_ptr208) {
        delete m_ptr208;  /* @0x525934-4960 */
        m_ptr208 = 0;
    }
    free_all_data();      /* @0x525964 */
}

void VLECanvasView::run()
{
    /* @0x5255b0 (32 B — EXACT): m_timer->start(50) — the 50-ms
     * canvas tick (a1 = 50 @0x5255c4, a2 = 0 via the delay slot @0x5255cc
     * — QTimer::start(int msec, bool sshot = FALSE) — qtimer.h:55 — the
     * SAME pattern as NK2WaitDialog (8eU)). */
    m_timer->start(50);
}

void VLECanvasView::stop()
{
    /* @0x525590 (32 B — EXACT): m_timer->stop() (tail jr — no null check;
     * the vendor relies on initUI having set the timer). */
    m_timer->stop();
}

void VLECanvasView::paintEvent(QPaintEvent*)
{
    /* @0x525d50 (196 B — DECODED): bitBlt(this, 0, 0, &m_screen, 0, 0, -1,
     * -1, Qt::CopyROP, FALSE) — the a0 = this+36 = the QPaintDevice
     * upcast (the MI — automatic); the stack args: sx = 0, sy = 0, sw = -1,
     * sh = -1 (@0x559... the [sp+16..36] stores @0x525d88-0x525d90), rop =
     * CopyROP (0), ignoreMask = FALSE (0). Then the back-buffer adoption:
     * if (!m_back.isNull()) m_screen = m_back — the machine check
     * ([pixmap+12] = data; [data+4] = w @0x525dac-0x525dcc) == the patched
     * isNull() (qpixmap.h:234: !data || data->w == 0) EXACTLY. Then
     * qt2Resize(m_back, 0, 0) (the tail @0x525df4-0x525e0c — a0 = &m_back
     * @0x525df0) — the pending buffer cleared after the blit (the
     * double-buffer: m_screen = the screen image, m_back = pending). */
    { QPainter bp(this); bp.drawPixmap(0, 0, m_screen); }
    if (!m_back.isNull()) {
        m_screen = m_back;
        qt2Resize(m_back, 0, 0);   /* inside the test, as in the vendor (2026-12-18) */
    }
}

void VLECanvasView::setBackgroundColor(const QColor& c)
{
    /* @0x526a64 (56 B — DECODED): m_bgFlag = 1 (@0x526a90); m_bgColor =
     * (c.rgb() | 0xff000000) & 0x00FFFFFF — the machine reads [c+4] =
     * QColor::rgbVal (qcolor.h private {uint pix@0; QRgb rgbVal@4}) and
     * applies the OR/AND pair that cancels (= rgbVal & 0xFFFFFF — the
     * literal kept); then the TAIL call redraw() (@0x526a88→0x525e14). */
    m_bgColor = c.rgb() & 0x00FFFFFF;
    m_bgFlag = 1;
    redraw();
}

QColor VLECanvasView::backgroundColor() const
{
    /* @0x5255d0 (72 B — DECODED, 8fC REAL): the BY-VALUE hider of
     * QWidget's const QColor& backgroundColor() const (qwidget.h:224 —
     * non-virtual — the Q_PROPERTY READ pair, qwidget.h:92). The sret
     * convention proves the by-value return: a0 = &ret (the caller's
     * slot), a1 = this → [this+608] = m_bgColor → the QColor::fromRgb(QRgb(QRgb))
     * ctor (qcolor.h:84 — pixel defaults 0xffffffff) called with
     * (m_bgColor, (uint)-1) — the default passed EXPLICITLY (@0x5255fc
     * li a2,-1) — literal kept; v0 = &ret (the sret epilogue). */
    return QColor::fromRgb(m_bgColor);
}

/* stepRepaint (@0x5c2b6c 32 B) / adjustObject (@0x5c2b48 36 B) — the
 * SIGNALS THEMSELVES: the vendor's bodies ARE the moc-generated Qt2
 * activate calls (QObject::activate_signal(this, "stepRepaint()"
 * @0x5D3F5C / "adjustObject(int)" @0x5D3F48 — the a1 = the anchor 0x5D0000
 * + 16220/16200 via the delay slots). The skeleton's .moc include
 * generates the identical activate bodies from the signals: declarations —
 * NO cpp definitions here (they would collide with the moc-generated ones). */

/* ============================ THE STUBS ============================ */

void VLECanvasView::initGlobalVar()
{
    /* @0x525510 (128 B — DECODED, 8fC REAL): the four memsets zeroing the
     * canvas data model .bss globals (the §38el addresses — now NAMED):
     *   memset(answer, 0, 4008);   @0x9E95A0
     *   memset(over, 0, 2004);     @0x9E8DC8
     *   memset(b, 0, 4008);        @0x9E7E20 — the §38eg HLS FP global
     *   memset(a, 0, 0x1EA3C8 = 2008008); @0x7FDA58 — the big model array */
    memset(answer, 0, sizeof(answer));   /* 4008 */
    memset(over, 0, sizeof(over));       /* 2004 */
    memset(b, 0, sizeof(b));             /* 4008 */
    memset(a, 0, sizeof(a));             /* 2008008 */
}

void VLECanvasView::initUI()
{
    /* @0x559208 (1136 B — DECODED REAL 8fz: THE CONSTRUCTION TAIL — C1's
     * last call. THE MACHINE:
     * 1. setFixedSize(320, 214) (@0x559230).
     * 2. new_all_data() (@0x55924c — the FULL reset; the 8fy doc).
     * 3. THE obj/ PATH GLOBALS: QString tmp(PICS_PATH) (the copy-ctor
     *    @0x559264 from the [gp-26772]→0x648498 .bss global — EMPTY at
     *    startup, no writer found; read by vleXiangLabel::
     *    vlDrawBianZuXiang + vleYiBiao::C1 + vleYiBiaoPan::choiceType —
     *    the dialog classes); + QString::fromLatin1('obj/' @0x5CE1A8,
     *    -1); operator+=; then operator= into the [gp-25956]→0x6483B0
     *    .bss global (bitmap_path — loadOriginalImage's object-dir prefix —
     *    the 0x5549EC+ region reads it).
     * 4. show_sign = 0 (the 0x559368 DELAY SLOT — the compiler hoisted
     *    the [gp-21516]→0x7656E4 store into the QFont copy-ctor's delay
     *    slot; the source had it here — AFTER new_all_data (the reset
     *    reads the OLD show_sign — the hdbzq three-way, 8fy step 7) and
     *    BEFORE the font work).
     * 5. QFont f = font() (the copy-ctor from fnt@+104 — the
     *    initPopupMenu pattern); qt2SetPointSize(f, 12) (@0x559374);
     *    setFont(f) — the VIRTUAL [vptr+92] call (@0x55938c — the same
     *    slot as initPopupMenu's).
     * 6. m_ptr204 (+204) = new QTimer(this) — the operator new(44)
     *    @0x5593a4 + QTimer::QTimer(@0x5593c4, name=0); **m_ptr204
     *    NAMED: the QTimer***; connect(m_ptr204, '2timeout()'
     *    @0x5CCF48, this, '1procLongPress()' @0x5D1AEC).
     * 7. m_timer (+520) = new QTimer(this) (new(44) @0x559404 + C1
     *    @0x559424); connect(m_timer, '2timeout()', this,
     *    **'1procTiming()' @0x5D1B00** — the procTiming slot
     *    (@0x558648, 3008 B — STUB)).
     * 8. connect(&m_draw (+216), **'2doing()' @0x5D1B10**, this,
     *    '1doing()' @0x5D1B1C) — VLEDraw's doing() signal (the vendor's
     *    VLEDraw::doing @0x5C3C88, 32 B — the moc emitter trampoline).
     * 9. setBackgroundMode(NoBackground) — the [vptr+76] virtual call
     *    (@0x55948c — slot 19; a1 = 2 = NoBackground — the qwidget.h:213
     *    enum: FixedColor=0, FixedPixmap=1, NoBackground=2).
     * 10. newProject() (@0x5594a4 — the 8fC/8fk REAL — which itself
     *     calls new_all_data → THE RESET RUNS TWICE at construction).
     * 11. QTimer::singleShot(50, this, '1loadOriginalImage()'
     *     @0x5D1B28) (@0x5594c0 — a0 = 50 via the delay slot).
     * 12. ~QFont(f); return.
     * THE CONNECT-STRING CONVENTION (the 8fz discovery): the vendor's
     * libqte uses the '1slot()'/'2signal()' PREFIXED strings in EVERY
     * connect (VLE/cas/alarmsetting all confirm); the vendor's moc
     * table is PLAIN ('procLongPress()' @0x5D3F7C) — so the runtime
     * lookup handles the prefix (QObject::normalizeSignalSlot
     * @0x29D9D4 in libqte is a NO-OP WRAPPER — it returns its input —
     * the prefix handling lives in the lookup). The skeleton's older
     * plain-string connects (nk2dialog/ctextedit/nk2spinbox…) predate
     * this discovery — documented, NOT churned (they match the table
     * format; the prefix is likely a table-selector). */
    setFixedSize(320, 214);
    new_all_data();
    bitmap_path = PICS_PATH + "obj/";
    show_sign = 0;
    QFont f = font();
    qt2SetPointSize(f, 12);
    setFont(f);
    QTimer* t204 = new QTimer(this);
    m_ptr204 = t204;                          /* +204 — the QTimer* */
    connect(t204, "2timeout()", this, "1procLongPress()");
    m_timer = new QTimer(this);
    connect(m_timer, "2timeout()", this, "1procTiming()");
    connect(&m_draw, "2doing()", this, "1doing()");
    setAttribute(Qt::WA_OpaquePaintEvent);
    newProject();
    QTimer::singleShot(50, this, "1loadOriginalImage()");
}

void VLECanvasView::newProject()
{
    /* @0x5268b0 (436 B — DECODED REAL 8fC + THE TAIL FILLED 8fk — THE
     * FULL MACHINE now): stop() → qt2Resize(m_screen, rect) — the rect =
     * the +76..+88 fields {left@76, top@80, right@84, bottom@88}
     * (w = right-left+1, h = bottom-top+1 — the offset cast: +76 is
     * inside the QWidget base region) → m_bgColor = 0xff7d7d7d (the
     * light-gray default @0x526924, [+608]) → **+576/+580 = 0** (the
     * 8fC comment's order: the stores come BEFORE the resizes) →
     * qt2Resize(m_back, 0,0) → qt2Resize(m_original, 0,0) → **+612 = 0** (THE
     * 8fC MISS — the machine's sw zero,612(s0) @0x526960 between
     * m_original.resize and free_all_data; fixed 8fk) → free_all_data()
     * (+601 BYTE = 0 in its delay slot @0x526970) → new_all_data() (@0x5912d4 — the
     * stub). THE TAIL (8fk): jon = just_obj_no read BEFORE the call
     * (@0x52699c — the turnObject OPPOSITE order); w = dianxian +
     * jon*848; **dianxian_lian1 = 0** ([gp-32036] = slot 0x6449BC →
     * 0x648378); **auto_make_dotxy()** [STUB]; **dianxian[jon]+816 = 0**
     * (w[204] — the +816 field, NOT the +820/+824 pair); **m_original
     * .resize(0,0) AGAIN** (the second resize — a0 = s1 = this+188 in
     * the jalr's delay slot); **first_do = 1** ([gp-30136] = slot
     * 0x645128 → 0x648354); redraw(); **m_bgFlag = 0** (+212 — the
     * CLEAR, vs setBackgroundColor's 1); initGlobalVar(); run();
     * stepRepaint() (THE TAIL CALL — jr t9; the signal emit). */
    stop();
    {
        int r[4] = { rect().left(), rect().top(), rect().right(), rect().bottom() };   /* Qt 2 QWidget crect */
        qt2Resize(m_screen, r[2] - r[0] + 1, r[3] - r[1] + 1);
    }
    m_bgColor = 0xff7d7d7d;
    *(int*)(void*)&m_coords576[0] = 0;     /* +576 (the machine's order: before the resizes) */
    *(int*)(void*)&m_coords576[1] = 0;     /* +580 */
    qt2Resize(m_back, 0, 0);
    qt2Resize(m_original, 0, 0);
    *(int*)(void*)&m_reserved612 = 0;      /* +612 — THE 8fC MISS, fixed 8fk */
    ((char*)m_coords576)[25] = 0;          /* +601 — the byte store, in
                                              free_all_data's delay slot
                                              (before the call; 2026-12-19) */
    free_all_data();
    new_all_data();
    /* THE TAIL (8fk): */
    {
        int jon = just_obj_no;
        dianxian_lian1 = 0;                /* [gp-32036] → 0x648378 */
        dianxian[jon * 212 + 204] = 0;     /* dianxian[jon]+816, before
                                              auto_make_dotxy (Ghidra) */
        auto_make_dotxy();
    }
    qt2Resize(m_original, 0, 0);               /* the SECOND resize (the tail) */
    first_do = 1;                          /* [gp-30136] → 0x648354 */
    m_bgFlag = 0;                          /* +212 — BEFORE redraw: the vendor
                                              store is in redraw's delay slot
                                              (2026-12-18; ours cleared it after) */
    redraw();
    initGlobalVar();
    run();
    stepRepaint();                         /* the tail call — the signal */
}

void VLECanvasView::procLongPress()
{
    /* @0x547680 (884 B — DECODED REAL 8fp — the long-press menu handler).
     * THE MACHINE: adjustObject(adjust_key) (the direct member call —
     * the signal emit with the CURRENT key) → initPopupMenu() [STUB —
     * builds the menu at this+208] → **the +600 BYTE = 0**
     * (((char*)m_coords576)[24]) → QPoint pt(raw584+10, raw588+20) (the
     * touch point + the offsets) → id = m_ptr208->exec(pt,
     * 0) → the switch's unsigned id < 9 test → the gp-relative JUMP TABLE
     * at de+8460 @0x5D210C (the 9 entries read programmatically):
     * - ID 0 → stop(); deleteObject() [STUB]; run()
     * - ID 1 → repairObject() (the 8fD REAL)
     * - ID 2 → procObjectAttribute() (§74)
     * - ID 3 → THE newProject-TAIL CLONE: creat_key = 0; dianxian_lian1
     *   = 0; dianxian[jon]+816 = 0 (in the call's delay slot, so before
     *   it; 2026-12-19); auto_make_dotxy(); qt2Resize(m_original, 0,0);
     *   redraw()
     * - ID 4 → fact_two_obj[jon]+16 = 0; need_redo = 1; redraw();
     *   m_bgFlag = 1
     * - ID 5 → fact_ddszkg[jon]+20 = 1; need_redo = 1; redraw(); m_bgFlag = 1
     * - ID 6 → fact_ddszkg[jon]+20 = 2; need_redo = 1; redraw(); m_bgFlag = 1
     * - ID 7 → the adjust_key sub-switch: == 7 → fact_two_obj[jon]+16 = 1;
     *   == 71 → fact_ddszkg[jon]+20 = 0; else no write; then need_redo = 1;
     *   redraw(); m_bgFlag = 1
     * - ID 8 → turnObject() (the 8fj REAL)
     * THE COMMON TAIL (IDs 4-7): need_redo = 1 (the [gp-31264] → 0x6484CC
     * — the NEW global; the store is redraw's DELAY SLOT in the ID 4/5/6
     * paths, before the call in ID 7's); redraw(); m_bgFlag (this+212) = 1.
     * THE NEGATIVE-ID QUIRK (documented, NOT reproduced): the table's
     * indices -1/-2 (0x5D2108/0x5D2104) hold gp-relative offsets to
     * 0x543240 and index -3 to 0x5423E0 — BOTH INSIDE update_v
     * (@0x542114, 12604 B): the vendor's switch REACHES INTO update_v's
     * code for negative ids (the exec() cancel path?). Unreproducible
     * without the update_v decode — the C++ default falls through to
     * the return. THE DEPENDENCIES: all present (the initPopupMenu/
     * deleteObject/auto_make_dotxy STUBS are
     * name-matched; repairObject/turnObject/run/redraw/newProject-tail
     * are REAL; QPopupMenu::exec is Qt). */
    adjustObject(adjust_key);
    ((char*)m_coords576)[24] = 0;             /* +600 — before initPopupMenu */
    initPopupMenu();                          /* the STUB — the menu at this+208 */
    {
        int x = *(int*)(void*)&m_coords576[2];  /* +584 raw584 */
        int y = *(int*)(void*)&m_coords576[3];  /* +588 raw588 */
        QPoint pt(x + 10, y + 20);
        switch (m_ptr208->exec(pt, 0)) {   /* other ids: nothing */
        case 0:
            stop();
            deleteObject();                   /* the STUB */
            run();
            break;
        case 1:
            repairObject();                   /* the 8fD REAL */
            break;
        case 2:
            procObjectAttribute();
            break;
        case 3:
            /* the newProject tail, inline. The +816 clear sits in the
             * call's delay slot, so it runs before auto_make_dotxy
             * (2026-12-19; no effect on the result either way). */
            creat_key = 0;
            dianxian_lian1 = 0;
            ((int (*)[212])dianxian)[just_obj_no][204] = 0;   /* dianxian[jon]+816 */
            auto_make_dotxy();
            qt2Resize(m_original, 0, 0);
            redraw();
            break;
        case 4: {
            int* e = (int*)((char*)fact_two_obj + just_obj_no * 312);
            e[4] = 0;                         /* +16 */
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        }
        case 5: {
            int* e = (int*)((char*)fact_ddszkg + just_obj_no * 104);
            e[5] = 1;                         /* +20 */
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        }
        case 6: {
            int* e = (int*)((char*)fact_ddszkg + just_obj_no * 104);
            e[5] = 2;                         /* +20 */
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        }
        case 7:
            if (adjust_key == 7) {
                int* e = (int*)((char*)fact_two_obj + just_obj_no * 312);
                e[4] = 1;                     /* +16 */
            } else if (adjust_key == 71) {
                int* e = (int*)((char*)fact_ddszkg + just_obj_no * 104);
                e[5] = 0;                     /* +20 */
            }
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        case 8:
            turnObject();                     /* the 8fj REAL */
            break;
        }
    }
}

/* The initPopupMenu label set (8fx — the ten GBK strings the vendor's
 * GB() calls point at; 闭合 @0x5D1044 IS THE TAIL of 向右闭合 @0x5D1040
 * — the vendor's string-sharing quirk, transcribed as its own literal): */
#define GBK_QUXIAO_MENU   "\xc8\xa1\xcf\xfb"           /* 取消 @0x5CDD28 */
#define GBK_SHANCHU_MENU  "\xc9\xbe\xb3\xfd"           /* 删除 @0x5CEC94 */
#define GBK_SHUXING_MENU  "\xca\xf4\xd0\xd4"           /* 属性 @0x5CDF2C */
#define GBK_DAKAI_MENU    "\xb4\xf2\xbf\xaa"           /* 打开 @0x5D0E24 */
#define GBK_XIUFU_MENU    "\xd0\xde\xb8\xb4"           /* 修复 @0x5D0E54 */
#define GBK_FANZHUAN_MENU "\xb7\xad\xd7\xaa"           /* 翻转 @0x5D0ECC */
#define GBK_DAKAIHEZI     "\xb4\xf2\xbf\xaa\xba\xd0\xd7\xd3" /* 打开盒子 @0x5D1028 */
#define GBK_XIANGZUOBIHE  "\xcf\xf2\xd7\xf3\xb1\xd5\xba\xcf" /* 向左闭合 @0x5D1034 */
#define GBK_XIANGYOUBIHE  "\xcf\xf2\xd3\xd2\xb1\xd5\xba\xcf" /* 向右闭合 @0x5D1040 */
#define GBK_BIHE_MENU     "\xb1\xd5\xba\xcf"           /* 闭合 @0x5D1044 (= the 向右闭合 tail!) */

void VLECanvasView::initPopupMenu()
{
    /* @0x528D2C (2824 B — DECODED REAL 8fx: THE LONG-PRESS MENU BUILDER —
     * procLongPress's ID-dispatch target. THE MACHINE:
     *
     * 1. THE MENU (@0x528D54): X = m_ptr208 (+208 — NOW NAMED: the
     *    QPopupMenu*, 244 B — new @0x5292F0: operator new(244) →
     *    QPopupMenu::QPopupMenu(X, this, 0) — parent = the canvas (a
     *    QWidget), name = 0). If X == 0: X = new QPopupMenu(this, 0);
     *    m_ptr208 = X (the 0x529340 delay slot); then **X->setFont
     *    (font())** — the DOUBLE-VIRTUAL-PATTERN @0x529324-529350:
     *    QFont tmp(sp+80) = QWidget::fnt (the inline font() @qwidget.h:732
     *    — the COPY-CTOR jalr t9 @0x52933c with a1 = this+104 = the
     *    BASE'S OWN fnt FIELD — the first "jalr s1" reading was a
     *    MISREAD: 0x0320F809 = jalr t9, t9 = _ZN5QFontC1ERKS_ loaded
     *    @0x529328); the second jalr t9 @0x52934c (t9 = s1 = [vptr+92]
     *    = the QPopupMenu::setFont VTABLE SLOT — QWidget::setFont IS
     *    virtual @qwidget.h:240, the vendor lib's old-ABI vtable has
     *    D1 @ _ZTV+8 so slot 23-from-D1 = setFont @0x52F84C) = the
     *    virtual dispatch; then ~QFont(tmp) @0x52935c.
     * 2. QMenuData::clear(X+188) @0x528D64 — **QPopupMenu : public
     *    QFrame, public QMenuData** (qpopupmenu.h:49 — the SECONDARY
     *    BASE at +188 — the _ZThn188_ destructor thunks in the vendor
     *    lib confirm it); qpopupmenu.h REDECLARES NO insertItem, so
     *    m_ptr208->insertItem resolves straight to QMenuData::insertItem
     *    (QString const&, int id, int index) — the vendor's direct
     *    _ZN9QMenuData... calls with a0 = X+188 match exactly.
     * 3. THE HAND-WRITTEN DISPATCH (@0x528D78-528DC8 — in order):
     *    a. dianxian_lian1 (@0x648378) == 1 → insertItem(取消, 3, -1)
     *       → RETURN (the wire-drawing mode's only item).
     *    b. adjust_key (@0x7656EC) == 2000 → insertItem(打开盒子, 0, -1)
     *       → RETURN (the HeiHeZi's only item).
     *    c. adjust_key == 7 → e = &fact_two_obj[just_obj_no (@0x7656F4)]
     *       (the 312-B stride); **e[4] (+16) == 1 → insertItem(闭合, 4)
     *       ELSE insertItem(打开, 7)** — the switch-state item.
     *    d. adjust_key == 71 → e = &fact_ddszkg[just_obj_no] (the 104-B
     *       stride); v = e[5] (+20): v == 0 → 向左闭合(5) + 向右闭合(6);
     *       v == 1 → 打开(7) + 向右闭合(6); ELSE → 打开(7) + 向左闭合(5).
     *    e. Then, for every key, switch (adjust_key): the 84-entry
     *       jump table @0x5D1D40 (unsigned < 84) has two targets: the
     *       翻转(8) block for {1,2,6,7,8,13,14,21..25,61,62,82,83},
     *       which FALLS THROUGH (bnez @0x52915c → 0x528dd0) into the
     *       删除(0) block, the default. So every object gets 删除
     *       (corrected 2026-12-18; the old reading had 翻转 types
     *       without 删除). 7 → [打开|闭合, 翻转, 删除]; 71 → [the two
     *       ddszkg items, 删除].
     * 4. THE TAIL:
     *    a. adjust_key == 6 || == 8 → insertItem(修复, 1, -1).
     *    b. 属性(2) unless the key is -1, 7, 54, 71, 82..85, 94, 2000 or
     *       4000 (a switch's decision tree; corrected 2026-12-18 — the
     *       delay-slot values slti v0,v1,82 @0x528e50/0x529008 and
     *       li v0,54 @0x528f24 are live comparison operands, not dead
     *       stores).
     *    THE DEAD BRANCH @0x52946C ("beq v1,v0" with v0 = the slti-8
     *    result 0 while v1 ≥ 8 — never taken) + the dead "slti 82"
     *    @0x528E50 — vendor/compiler artifacts, documented not
     *    reproduced.
     * 6. THE QString DANCE: every insertItem(GB(...)) — tr's temp
     *    QString (refcount 1) → insertItem refs it (→ 2) → ~QString
     *    (→ 1 ≠ 0 → the bnez "keep" branch — the deleteSelf/null-data
     *    branches are the compiler's full destructor inlining, live
     *    only if the menu did NOT ref). The C++ statement form
     *    reproduces it exactly.
     *
     * THE PER-TYPE MENU SUMMARY (the behavioral contract):
     *   dianxian_lian1 == 1:            [取消]
     *   adjust_key == 2000:             [打开盒子]
     *   7:   two_obj[just_obj_no].f16:  [打开|闭合, 翻转, 删除]
     *   71:  ddszkg[just_obj_no].f20:   [向左闭合+向右闭合 | 打开+向右闭合
     *                                    | 打开+向左闭合, 删除]
     *   {1,2,6,7,8,13,14,21-25,61,62,82,83}: [翻转, 删除] (+修复+属性 for
     *        6/8)
     *   other < 84:                     [删除] (+属性 unless 0... no:
     *        0 gets 属性 — [删除, 属性])
     *   -1:                             [删除]
     *   84/85:                          [删除, 属性]
     *   94/4000 (and 2000 defensively): [删除]
     *   other ≥ 86:                     [删除, 属性] */
    /* m_ptr208 is used directly everywhere: the vendor re-reads +208
     * before each call (IDENTICAL since 2026-12-18; a cached local
     * changed the register allocation). */
    if (!m_ptr208) {             /* +208 — the QPopupMenu* */
        m_ptr208 = new QPopupMenu(this, 0);
        m_ptr208->setFont(font());   /* the fnt(+104) temp — the virtual setFont */
    }
    m_ptr208->clearItems();               /* QMenuData::clear — the +188 secondary base */

    if (dianxian_lian1 == 1) {
        m_ptr208->insertItem(GB(GBK_QUXIAO_MENU), 3, -1);
        return;
    }
    if (adjust_key == 2000) {
        m_ptr208->insertItem(GB(GBK_DAKAIHEZI), 0, -1);
        return;
    }
    if (adjust_key == 7) {
        int* e = (int*)((char*)fact_two_obj + just_obj_no * 312);
        if (e[4] == 1)           /* the +16 state field: 1 → 闭合 */
            m_ptr208->insertItem(GB(GBK_BIHE_MENU), 4, -1);
        else
            m_ptr208->insertItem(GB(GBK_DAKAI_MENU), 7, -1);
    } else if (adjust_key == 71) {
        int* e = (int*)((char*)fact_ddszkg + just_obj_no * 104);
        int v = e[5];            /* the +20 state field */
        if (v == 0) {
            m_ptr208->insertItem(GB(GBK_XIANGZUOBIHE), 5, -1);
            m_ptr208->insertItem(GB(GBK_XIANGYOUBIHE), 6, -1);
        } else if (v == 1) {
            m_ptr208->insertItem(GB(GBK_DAKAI_MENU), 7, -1);
            m_ptr208->insertItem(GB(GBK_XIANGYOUBIHE), 6, -1);
        } else {
            m_ptr208->insertItem(GB(GBK_DAKAI_MENU), 7, -1);
            m_ptr208->insertItem(GB(GBK_XIANGZUOBIHE), 5, -1);
        }
    }
    /* The jump table @0x5d1d40 (84 entries, objdump 2026-12-18): the
     * 翻转 cases FALL THROUGH into 删除, so every object gets 删除.
     * Ours broke after 翻转 (those types had no delete item) and
     * special-cased 删除 for 7/71. */
    switch (adjust_key) {
    case 1: case 2: case 6: case 7: case 8:
    case 13: case 14: case 21: case 22: case 23:
    case 24: case 25: case 61: case 62: case 82:
    case 83:
        m_ptr208->insertItem(GB(GBK_FANZHUAN_MENU), 8, -1);
        /* fall through */
    default:
        m_ptr208->insertItem(GB(GBK_SHANCHU_MENU), 0, -1);
    }

    if (adjust_key == 6 || adjust_key == 8)
        m_ptr208->insertItem(GB(GBK_XIUFU_MENU), 1, -1);
    /* No 属性 for these keys (objdump, 2026-12-18): the decision tree's
     * delay-slot values (slti v0,v1,82 @0x528e50/0x529008, li v0,54
     * @0x528f24) were read as dead before, which gave 54, 71 and
     * 82..85 a 属性 item the vendor never adds. */
    switch (adjust_key) {
    case -1: case 7: case 54: case 71:
    case 82: case 83: case 84: case 85:
    case 94: case 2000: case 4000:
        break;
    default:
        m_ptr208->insertItem(GB(GBK_SHUXING_MENU), 2, -1);
    }
}


/* ================= THE deal_* FAMILY (the 8gAE discovery) ================
 * The dynsym (the binary keeps its .dynsym!) names TEN deal_* functions —
 * the ARRAY-COMPACTION SUBSYSTEM (the deleteObject family's record
 * removers): deal_fact_dcjdq_data @0x5C5AF4 (456 B), deal_heihezi_data
 * @0x5C5CBC (232 B), deal_dianxian_data @0x5C6678 (536 B — the 8gL stub
 * above), deal_fact_06_3abiao_data @0x5C6890 (568 B),
 * deal_fact_3_15vbiao_data @0x5C6AC8 (568 B), deal_fact_hdbzq_data
 * @0x5C6D00 (792 B), deal_fact_ddszkg_data @0x5C7018 (528 B),
 * deal_pic_data @0x58D2FC (288 B), deal_fact_two_obj_data @0x58D958
 * (740 B), deal_zhu_shi_s_data @0x5C82A8 (700 B). (**THE 8gAG SIZE
 * NOTE**: the dynsym sizes are ±4-off (pic: 292 vs the actual 288) —
 * the "overlap" worry was the size noise; the real layout: pic
 * 0x58D2FC-0x58D41C → **free_all_data 0x58D420-0x58D53C (284 B — the
 * 8fs REAL)** → **THE ANON FUNCTION 0x58D53C-0x58D957 (1052 B — no
 * dynsym entry)** → two_obj 0x58D958 → loadFactImage 0x58DC40.
 *
 * **THE ANON FUNCTION (0x58D53C — the 8gAG discovery, 1052 B, no name
 * — documented, NOT stubbed)**: the compaction of the PARALLEL PAIR —
 * the 9×384-B record array @**0x7FBBA8** ([gp−25260] — right after
 * fact_06_3abiao's end; the flag = [rec+68]; the records carry the
 * QStrings at +48/+56/+128..+147 (5×)/+148..+167 (5×) + the doubles
 * @0/8/16/20/24/28 + the bytes 44/45/52/60 + the 16-B blocks
 * +192/+232/+296/+336 + the words) AND **fun_graph_map** ([gp−31260] =
 * 0x6488E0 — the 8fs REAL's 10 QImage* slots; the scan uses 9). THE
 * MACHINE: the scan for the first [rec+68] == 0 (9 entries) → free
 * fun_graph_map[s0] (f1/f2 = the QImage delete) + clear → the shift
 * loop (recs s0..7 ← recs s0+1..8 — the 384-B copy with the TEN
 * QString::operator= calls + fun_graph_map[s0] = fun_graph_map[s0+1];
 * the slti-9 bound). **NO GOT REFS — the callers use direct jal (or it
 * is unreachable)** — the identity (fun_graph records? 9 instruments?)
 * unconfirmed; the array undeclared in the skeleton → documented, not
 * stubbed. The f1/f2 selectors: 1303 (~QImage) / 60 (operator delete)
 * — **THE 8fs RESOLUTION** (free_all_data's doc).
 *
 * THE f-DISPATCHER MECHANISM (the 8gAE analysis — **the target
 * RESOLVED: QString::operator= (8ft/8gAF)**; the dianxian/zhu_shi
 * blockers are the OTHER stubs): every
 * deal_* loads [gp−26524] = [0x645F44] (a .got slot) = **0x5C9E50 = a
 * .MIPS.stubs stub** (the region 0x5C8730-0x5CB2C0 = 696 stubs, ALL
 * reading the SAME GOT slot [gp−32752] = [0x6446F0] = GOT[0]):
 *     lw t9,-32752(gp)   ; t9 = [GOT0]
 *     move t7,ra         ; **THE RETURN ADDRESS IN t7** (the custom ABI!)
 *     jalr t9
 *     li t8,N            ; **THE SELECTOR IN t8** (= **1469** for the
 *                        ;  whole deal family — dcjdq AND heuhezi load
 *                        ;  the SAME slot → the SAME stub → 1469)
 * The callee receives (a0, a1 = the args, t7 = the return address,
 * t8 = the selector). GOT[0] = 0 IN THE FILE, **ZERO relocations over
 * the whole .got** (0x6446F0-0x6479FC — fully link-time resolved), and
 * **NO code stores to GOT[0]** (the full-text scan: 0 hits) → the
 * target is resolved at RUNTIME by a mechanism EXTERNAL to the binary
 * (the **.rld_map** section @0x6446E0 hints at a run-time linker).
 * **THE TARGET — RESOLVED BY 8ft**: the f call = **QString::
 * operator=** — deal_heihezi_data (@0x5C5CBC) is ALREADY REAL (8ft,
 * line ~562): its +24 QString via the direct Qt assignment
 * `*(QString*)(dst+6) = *(QString*)(src+6)` — the C-level
 * transcription of the f(dst+24, src+24) call. (If GOT[0] were 0 at
 * runtime, EVERY dcjdq/heuhezi deletion would crash — impossible for
 * a shipping app → it IS non-zero at runtime → operator=.) The
 * selectors span 23..3177 (696 stubs — the dispatcher's operation
 * IDs; 1469 = the deal-pair QString-assign operation).
 *
 * THE 8gR REFINEMENT: the 8gR note's "the operator= sites belong to
 * deal_fact_dcjdq_data" — those sites ARE the f-stub calls (= the
 * QString::operator= via the runtime dispatcher — the 8ft resolution
 * above), NOT direct QString calls in the vendor's machine. */


/* deal_heihezi_data — @0x5C5CBC (232 B) — **ALREADY REAL (8ft)** (the
 * line ~562 definition above — the compaction + the +24 QString via
 * QString::operator=); **the 8gAE FIX**: its scan indexed the WORD i
 * instead of the entry (heihezi[i] → heihezi[i*7] — the flat int[700]
 * declaration). THE CALLERS: **vleInputPassword::clieckOk @0x49C614**
 * (the typo'd "clieckOk" — the password dialog's OK — the
 * openHeiHeZi BLOCKER's class!) + **VLECanvasView::openHeiHeZi
 * @0x525448**. THE ORDER ASYMMETRY vs dcjdq: heuhezi = copy-THEN-call
 * (f sees the POST-copy rec); dcjdq = call-THEN-copy. */

/* THE 8gAF REALs — the four remaining fact-array handlers (the shapes
 * re-derived from dfd2.txt, 759 lines). THE SHARED SHAPE:
 * (1) THE SCAN — the first free slot (the per-array flag + bound);
 * (2) THE WIRE SCAN — the hole record's **E1 second endpoint id**
 *     (ddszkg +36 / the meters +52 / hdbzq +108 — fact_to_obj's E1
 *     +28 field) vs **wire.+8 (end1)**: the match → deal_dianxian_data()
 *     + [wire+820] = 0 (the vendor's delay-slot mode clear) — **the
 *     object's deletion also deletes its connected wire** (hdbzq:
 *     **THREE× the call+clear — the vendor quirk**); the terminated
 *     wire scan (mode == 0 ends, ≤500);
 * (3) THE COMPACTION — recs i..N−2 ← recs i+1..N−1 (**the last slot
 *     STALE — never cleared, the vendor quirk**): **f(rec_j, rec_{j+1})
 *     FIRST** (= QString::operator= at the +0 name — the 8ft
 *     resolution), then the word copies **with the per-array EXCLUSIONS**
 *     (dcjdq: words 1..33; ddszkg: 1..25 — none; **the meters: word 3
 *     (+12..+15) NOT copied**; **hdbzq: word 5 (+20..+23) NOT copied**;
 *     heuhezi: words 0..5, f at +24, copy-then-call; dcjdq: 1..33).
 * The gates: dcjdq/hdbzq/ddszkg slti-49 (+ the 50/49 scan bounds); the
 * meters: the 199 scan bound (no extra gate — i ≤ 198 guaranteed). */





/* deal_pic_data — @0x58D2FC (288 B — the dynsym's 292 is ±4-off) —
 * **8gAG REAL**: the pic compaction. THE MACHINE: (1) THE SCAN — the
 * first free slot (flag = [rec+12] — **the B-ptr field**; bound 200 —
 * ALL 200 records tested, unlike the meters' 199); (2) THE HOLE FREE —
 * the P QImage* ([rec+0] — **the 8fs f1/f2 resolution: f1 = ~QImage
 * (stub selector 1303), f2 = operator delete (stub selector 60) — the
 * C++ delete does both**): delete + clear [rec+0]; (3) THE
 * COMPACTION — rec_{k+1} → rec_k (the 16-B copy — **the lwl/lwr pairs
 * = the PLAIN copy (the 8gAG lwlprobe: net dst = src verified)**),
 * while the SOURCE is active ([rec+12] != 0 — checked AFTER the copy)
 * and a3 < 200; **THE QUIRK: the last-record hole (or a full active
 * chain to 199) copies from rec_200 — 16 B PAST the array (the
 * vendor's .bss read — faithful, no bounds check)**. THE CALLER:
 * deleteObject @0x5460D0. */
void deal_pic_data()
{
    /* Find the first free record below 200, free its image, then shift
     * the following 16-B records down until a free one has been copied.
     * The vendor copies with lwl/lwr (alignment unknown), which is what
     * GCC emits for memcpy on char* addresses (2026-12-19). */
    for (int i = 0; i < 200; i++) {
        if (PIC(i).flag == 0) {
            if (pic[i].img) {
                delete pic[i].img;
                PIC(i).img = 0;
            }
            for (int k = i; k < 200; k++) {
                pic[k] = pic[k + 1];
                if (PIC(k + 1).flag == 0)
                    break;
            }
            return;
        }
    }
}

/* deal_fact_two_obj_data — @0x58D958 (740 B) — **8gAG REAL**: the
 * fact_two_obj compaction. THE MACHINE: (1) THE SCAN — the first free
 * slot (flag = [rec+8]; bound 199 — **record 199 never tested**, the
 * meters-style quirk); (2) THE HOLE FREE — bmp_fact_two_obj[k] (the
 * QImage* — the 8fs f1/f2 = delete): delete + clear; (3) THE
 * COMPACTION — recs k..198 ← recs k+1..199 (**rec_199 STALE**) + THE
 * PARALLEL bmp SHIFT (bmp[k] = bmp[k+1] — **the delay-slot store fires
 * even on the stop path**): f(rec_j, rec_{j+1}) FIRST (the +0 name —
 * the 8ft resolution), then **the words 1..77** (the entire record
 * except +0..+3 — the +4..+36 + the three 16-B blocks +40..+231 + the
 * doubles @232..+308 — the word loop, bit-exact); **EARLY STOP when
 * the source's flag ([rec+8]) == 0 — checked AFTER the copy** (the
 * source's data — incl. the 0 flag — lands in dst first; dst becomes
 * the new hole) or a2+1 >= 199. THE CALLER: deleteObject @0x545A84. */
void deal_fact_two_obj_data()
{
    /* Find the first free record below 199, free its image, then shift
       the following records (and their images) down one slot until a
       free record has been copied. */
    for (int i = 0; i < 199; i++) {
        if (FREC(i).flag == 0) {
            if (bmp_fact_two_obj[i]) {
                delete bmp_fact_two_obj[i];
                bmp_fact_two_obj[i] = 0;
            }
            for (int k = i; k < 199; k++) {
                FREC(k) = FREC(k + 1);
                bmp_fact_two_obj[k] = bmp_fact_two_obj[k + 1];
                if (FREC(k + 1).flag == 0)
                    break;
            }
            return;
        }
    }
}


/* deleteObject — @0x545250 (9264 B). The 删除 action. Implemented
 * 2026-12-18 (notes 16 §88); checked against the disassembly only.
 * - A selected wire (adjust_dianxian_key == 1): ask (s_msgDeleteQuery,
 *   是/否); on yes free the wire, deal_dianxian_data(), clear the key,
 *   doing(). Nothing else.
 * - Otherwise m_bgFlag = 1 and, for a selected component
 *   (adjust_key > 0), the same question; 否 cancels.
 * - Per type:
 *   - every wire with either end on one of the component's terminals is
 *     freed (deal_dianxian_data closes the gap, so the same index is
 *     tested again);
 *   - the record's in-use flag is cleared;
 *   - for the fact_two_obj types, the meters and the rheostat: every
 *     program variable whose name prefix (up to the first space) is the
 *     component's name is removed, and any curve plotting it is stopped
 *     (runState = 0);
 *   - the family's deal_* compaction.
 *   The relay family (71) and the 电磁继电器 family (81) skip the
 *   variable sweep. Notes (1000) and pictures (4000) only clear the
 *   flag and compact; 2000 opens the black box instead (vendor).
 * - Finally: deleting type 92 decrements +576, 93..95 decrement +580;
 *   adjust_key = 0; doing(); emit adjustObject(0). */
/* The variable sweep, written out once per family in the vendor (it
 * uses the function's one QString local). The macro is ours. */
#define DELETE_VARIABLES_OF(objname)                                        \
    for (int v = 0; v < myallbl.num; v++) {                                 \
        s = myallbl.b[v].s40.left(myallbl.b[v].s40.indexOf(" "));              \
        if (s == (objname)) {                                               \
            for (int g = 0; g < 10; g++) {                                  \
                if (fun_graph[g * 96 + 17] == 0)    /* +68 inUse */         \
                    break;                                                  \
                for (int m = 0; m < 5; m++)         /* +128 xName[m] */     \
                    if (*(Str32*)(void*)&fun_graph[g * 96 + 32 + m]       \
                        == myallbl.b[v].name) {                             \
                        fun_graph[g * 96 + 21] = 0; /* +84 runState */      \
                        break;                                              \
                    }                                                       \
                for (int m = 0; m < 5; m++)         /* +148 yName[m] */     \
                    if (*(Str32*)(void*)&fun_graph[g * 96 + 37 + m]       \
                        == myallbl.b[v].name) {                             \
                        fun_graph[g * 96 + 21] = 0;                         \
                        break;                                              \
                    }                                                       \
            }                                                               \
            for (int u = v; u < myallbl.num - 1; u++) {                     \
                myallbl.b[u].i4 = myallbl.b[u + 1].i4;                      \
                myallbl.b[u].i8 = myallbl.b[u + 1].i8;                      \
                myallbl.b[u].name = myallbl.b[u + 1].name;                  \
                myallbl.b[u].text = myallbl.b[u + 1].text;                  \
                myallbl.b[u].value = myallbl.b[u + 1].value;                \
                myallbl.b[u].s64 = myallbl.b[u + 1].s64;                    \
                myallbl.b[u].s40 = myallbl.b[u + 1].s40;                    \
            }                                                               \
            myallbl.b[myallbl.num - 1].name = "";                           \
            myallbl.b[myallbl.num - 1].text = "";                           \
            myallbl.b[myallbl.num - 1].value = "0";                         \
            myallbl.b[myallbl.num - 1].s64 = "0";                           \
            myallbl.b[myallbl.num - 1].s40 = "";                            \
            v--;                                                            \
            myallbl.num--;                                                  \
        }                                                                   \
    }
/* Free every wire with either end on one of the listed terminal ids. */
#define RW(arr, stride, j, off) (*(int*)((char*)(arr) + (j) * (stride) + (off)))
#define DX_MODE(k)  ((int (*)[212])dianxian)[k][205]
#define DX_END1(k)  ((int (*)[212])dianxian)[k][2]
#define DX_END2(k)  ((int (*)[212])dianxian)[k][3]
void VLECanvasView::deleteObject()
{
    QString s;
    m_bgFlag = 1;
    if (adjust_dianxian_key == 1) {
        if (NK2MessageBox::query(QString(""), GB(s_msgDeleteQuery.toLatin1().constData()),
                                 GB("\xca\xc7"), GB("\xb7\xf1"), this, 0)) {
            DX_MODE(adjust_dianxian_no) = 0;
            deal_dianxian_data();
            adjust_dianxian_key = 0;
            doing();
        }
        return;
    }
    if (adjust_key > 0) {
        if (!NK2MessageBox::query(QString(""), GB(s_msgDeleteQuery.toLatin1().constData()),
                                  GB("\xca\xc7"), GB("\xb7\xf1"), this, 0))
            return;
    }
    int k;
    switch (adjust_key) {
    case 41:                            /* 伏特表 (fact_3_15vbiao, 144 B) */
        for (k = 0; k < 500; k++) {
            if (DX_MODE(k) == 0)
                break;
            if (DX_END1(k) == RW(fact_3_15vbiao, 144, just_obj_no, 40)
                || DX_END1(k) == RW(fact_3_15vbiao, 144, just_obj_no, 64)
                || DX_END1(k) == RW(fact_3_15vbiao, 144, just_obj_no, 76)
                || DX_END2(k) == RW(fact_3_15vbiao, 144, just_obj_no, 40)
                || DX_END2(k) == RW(fact_3_15vbiao, 144, just_obj_no, 64)
                || DX_END2(k) == RW(fact_3_15vbiao, 144, just_obj_no, 76)) {
                DX_MODE(k) = 0;
                deal_dianxian_data();
                k--;
            }
        }
        RW(fact_3_15vbiao, 144, just_obj_no, 32) = 0;
        DELETE_VARIABLES_OF(*(Str32*)(void*)((char*)fact_3_15vbiao + just_obj_no * 144));
        deal_fact_3_15vbiao_data();
        break;
    case 51:                            /* 电流表 (fact_06_3abiao, 144 B) */
        for (k = 0; k < 500; k++) {
            if (DX_MODE(k) == 0)
                break;
            if (DX_END1(k) == RW(fact_06_3abiao, 144, just_obj_no, 40)
                || DX_END1(k) == RW(fact_06_3abiao, 144, just_obj_no, 64)
                || DX_END1(k) == RW(fact_06_3abiao, 144, just_obj_no, 76)
                || DX_END2(k) == RW(fact_06_3abiao, 144, just_obj_no, 40)
                || DX_END2(k) == RW(fact_06_3abiao, 144, just_obj_no, 64)
                || DX_END2(k) == RW(fact_06_3abiao, 144, just_obj_no, 76)) {
                DX_MODE(k) = 0;
                deal_dianxian_data();
                k--;
            }
        }
        RW(fact_06_3abiao, 144, just_obj_no, 32) = 0;
        DELETE_VARIABLES_OF(*(Str32*)(void*)((char*)fact_06_3abiao + just_obj_no * 144));
        deal_fact_06_3abiao_data();
        break;
    case 12:                            /* 滑动变阻器 (fact_hdbzq, 224 B) */
        for (k = 0; k < 500; k++) {
            if (DX_MODE(k) == 0)
                break;
            if (DX_END1(k) == RW(fact_hdbzq, 224, just_obj_no, 96)
                || DX_END1(k) == RW(fact_hdbzq, 224, just_obj_no, 124)
                || DX_END1(k) == RW(fact_hdbzq, 224, just_obj_no, 128)
                || DX_END1(k) == RW(fact_hdbzq, 224, just_obj_no, 156)
                || DX_END2(k) == RW(fact_hdbzq, 224, just_obj_no, 96)
                || DX_END2(k) == RW(fact_hdbzq, 224, just_obj_no, 124)
                || DX_END2(k) == RW(fact_hdbzq, 224, just_obj_no, 128)
                || DX_END2(k) == RW(fact_hdbzq, 224, just_obj_no, 156)) {
                DX_MODE(k) = 0;
                deal_dianxian_data();
                k--;
            }
        }
        RW(fact_hdbzq, 224, just_obj_no, 12) = 0;
        DELETE_VARIABLES_OF(*(Str32*)(void*)((char*)fact_hdbzq + just_obj_no * 224));
        deal_fact_hdbzq_data();
        break;
    case 71:                            /* fact_ddszkg, 104 B */
        for (k = 0; k < 500; k++) {
            if (DX_MODE(k) == 0)
                break;
            if (DX_END1(k) == RW(fact_ddszkg, 104, just_obj_no, 24)
                || DX_END1(k) == RW(fact_ddszkg, 104, just_obj_no, 36)
                || DX_END1(k) == RW(fact_ddszkg, 104, just_obj_no, 56)
                || DX_END2(k) == RW(fact_ddszkg, 104, just_obj_no, 24)
                || DX_END2(k) == RW(fact_ddszkg, 104, just_obj_no, 36)
                || DX_END2(k) == RW(fact_ddszkg, 104, just_obj_no, 56)) {
                DX_MODE(k) = 0;
                deal_dianxian_data();
                k--;
            }
        }
        RW(fact_ddszkg, 104, just_obj_no, 12) = 0;
        deal_fact_ddszkg_data();
        break;
    case 81:                            /* fact_dcjdq, 136 B */
        for (k = 0; k < 500; k++) {
            if (DX_MODE(k) == 0)
                break;
            if (DX_END1(k) == RW(fact_dcjdq, 136, just_obj_no, 40)
                || DX_END1(k) == RW(fact_dcjdq, 136, just_obj_no, 52)
                || DX_END1(k) == RW(fact_dcjdq, 136, just_obj_no, 68)
                || DX_END1(k) == RW(fact_dcjdq, 136, just_obj_no, 80)
                || DX_END2(k) == RW(fact_dcjdq, 136, just_obj_no, 40)
                || DX_END2(k) == RW(fact_dcjdq, 136, just_obj_no, 52)
                || DX_END2(k) == RW(fact_dcjdq, 136, just_obj_no, 68)
                || DX_END2(k) == RW(fact_dcjdq, 136, just_obj_no, 80)) {
                DX_MODE(k) = 0;
                deal_dianxian_data();
                k--;
            }
        }
        RW(fact_dcjdq, 136, just_obj_no, 12) = 0;
        deal_fact_dcjdq_data();
        break;
    case 1000:                          /* a note */
        ZSS(just_obj_no).flag = 0;
        deal_zhu_shi_s_data();
        break;
    case 2000:                          /* the black box */
        openHeiHeZi();
        break;
    case 4000:                          /* a picture */
        PIC(just_obj_no).flag = 0;
        deal_pic_data();
        break;
    case 1: case 2:
    case 4: case 5: case 6: case 7: case 8:
    case 13: case 14:
    case 21: case 22: case 23: case 24: case 25:
    case 52: case 53: case 54: case 55:
    case 61: case 62:
    case 82: case 83: case 84: case 85:
    case 91: case 92: case 93: case 94: case 95:
        for (k = 0; k < 500; k++) {
            if (DX_MODE(k) == 0)
                break;
            if (DX_END1(k) == FOBJ(just_obj_no).jd[0]
                || DX_END1(k) == FOBJ(just_obj_no).jd[1]
                || DX_END2(k) == FOBJ(just_obj_no).jd[0]
                || DX_END2(k) == FOBJ(just_obj_no).jd[1]) {
                DX_MODE(k) = 0;
                deal_dianxian_data();
                k--;
            }
        }
        FOBJ(just_obj_no).flag = 0;
        DELETE_VARIABLES_OF(FOBJ(just_obj_no).name);
        deal_fact_two_obj_data();
        break;
    }
    if (adjust_key == 92)
        m_icoords576[0]--;
    else if (adjust_key > 91 && adjust_key < 96)
        m_icoords576[1]--;
    adjust_key = 0;
    doing();
    emit adjustObject(adjust_key);
}

/* @0x528188: the attribute dialog for the selected object, by
 * adjust_key. vleCellSet, vleDianZu, vleYiBiao and vleOutWin are
 * allocated on the heap through four typed pointers; the other dialogs
 * live on the stack. exec() == 1 sets m_bgFlag (+212) and re-runs
 * doing(). The timer is stopped while the dialog is open. Keys without
 * a dialog only restart the timer. Notes 16 §74. */
void VLECanvasView::procObjectAttribute()
{
    qDebug("[%s:%d]%s", "vlecanvasview.cpp", 1303, "procObjectAttribute");
    stop();
    vleCellSet* cs = 0;
    vleDianZu*  dz = 0;
    vleYiBiao*  yb = 0;
    vleOutWin*  ow = 0;
    int r = 0;
    switch (adjust_key) {
    case 1:     /* 普通电阻 */
        dz = new vleDianZu(DZ_PUTONG, parentWidget(), 0, 0);
        break;
    case 12:    /* 滑动变阻器 */
        dz = new vleDianZu(DZ_HUADONG, parentWidget(), 0, 0);
        break;
    case 13:    /* 电阻丝 */
        dz = new vleDianZu(DZ_SI, parentWidget(), 0, 0);
        break;
    case 14:    /* 变阻箱 */
        dz = new vleDianZu(DZ_XIANG, parentWidget(), 0, 0);
        break;
    case 2:
        cs = new vleCellSet(CELL_WUXIAN, parentWidget(), 0);
        break;
    case 21:
        cs = new vleCellSet(CELL_GAN_1V5, parentWidget(), 0);
        break;
    case 22:
        cs = new vleCellSet(CELL_XU, parentWidget(), 0);
        break;
    case 23:
        cs = new vleCellSet(CELL_GAN_GROUP, parentWidget(), 0);
        break;
    case 24:
        cs = new vleCellSet(CELL_XU_GROUP, parentWidget(), 0);
        break;
    case 25:
        cs = new vleCellSet(CELL_9V, parentWidget(), 0);
        break;
    case 4:
        yb = new vleYiBiao(YB_SHUZI_FUTEBIAO, parentWidget(), 0);
        break;
    case 5:
        yb = new vleYiBiao(YB_SHUZI_ANPEIBIAO, parentWidget(), 0);
        break;
    case 41:
        yb = new vleYiBiao(YB_FUTEBIAO, parentWidget(), 0);
        break;
    case 51:
        yb = new vleYiBiao(YB_ANPEIBIAO, parentWidget(), 0);
        break;
    case 52:
        yb = new vleYiBiao(YB_LINGMINDIANLIUJI, parentWidget(), 0);
        break;
    case 53:
        yb = new vleYiBiao(YB_SHUZI_OUMUBIAO, parentWidget(), 0);
        break;
    case 55:
        yb = new vleYiBiao(YB_WEIANBIAO, parentWidget(), 0);
        break;
    case 6:
        ow = new vleOutWin(OUT_DIANDENG, parentWidget(), 0);
        break;
    case 61:
        ow = new vleOutWin(OUT_XINHAODENG, parentWidget(), 0);
        break;
    case 62:
        ow = new vleOutWin(OUT_DIANLING, parentWidget(), 0);
        break;
    case 8: {
        vleBaoXianSi d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 81: {
        vleJiDianQi d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 91: {
        vleXianQuanCiTie d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 92: {
        vleQieGeCiLiXian d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 93: {
        vleFaDianJi d(JIAOLIU_FADIANJI, parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 95: {
        vleFaDianJi d(ZHILIU_FADIANJI, parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 1000: {
        vleNoteEdit d(parentWidget(), "");
        r = d.exec();
        break;
    }
    default:
        run();
        return;
    }
    if (cs) {
        r = cs->exec();
        delete cs;
    }
    if (dz) {
        r = dz->exec();
        delete dz;
    }
    if (yb) {
        r = yb->exec();
        delete yb;
    }
    if (ow) {
        r = ow->exec();
        delete ow;
    }
    if (r == 1) {
        m_bgFlag = 1;
        doing();
    }
    run();
}

/* procTiming — @0x558648 (3008 B). The m_timer tick (initUI connects
 * timeout() to it). Implemented 2026-12-18 (notes 16 §87); checked
 * against the disassembly only.
 * 1. update_t(). While a wire is being drawn or the pen is down (byte
 *    600), nothing else happens unless a slider, magnet or liquid level
 *    is being dragged.
 * 2. +576 > 0 → redraw(); +580 > 0 → need_redo = 1; update_v().
 * 3. Any note in the contiguous used prefix with its +52 byte set →
 *    need_redo = 1.
 * 4. need_redo == 1 → doing(). Otherwise every used component whose
 *    |current| (+304) exceeds 1e7 and is a source (types 2, 21..25)
 *    gets a "short circuit" warning, but only while need_redo != -1;
 *    the warning sets need_redo = -1 first.
 * 5. The first used bell (type 62) with a non-zero rating (+256) and
 *    |current| >= rating - 0.001 plays DATA_PATH "bell.mp3" (unless
 *    it is already the current file) and sets need_redo = 1. With no
 *    such bell the player is stopped.
 * 6. Every used coil-and-magnet (type 91) with |+240| > 1e-5 has +240
 *    cleared and sets need_redo = 1.
 * Only the contiguous used prefix of each array is scanned (vendor). */
extern QString DATA_PATH;   /* vlfile.cpp */
/* The record whose +8 flag p points at. */
#define REC(p)      ((FtoObj*)((int*)(p) - 2))
void VLECanvasView::procTiming()
{
    update_t();
    if ((dianxian_lian1 == 1 || ((char*)m_coords576)[24] == 1)
        && moving_huapian == 0 && moving_citie == 0 && moving_yemian == 0)
        return;
    if (m_icoords576[0] > 0)
        redraw();
    if (m_icoords576[1] > 0)
        need_redo = 1;
    update_v();
    for (int k = 0; k < 100; k++) {
        if (ZSS(k).flag == 0)
            break;
        if (ZSS(k).b52 != 0) {
            need_redo = 1;
            break;
        }
    }
    int* p;
    if (need_redo == 1) {
        doing();
    } else {
        for (p = &FOBJ(0).flag; p != &FOBJ(200).flag; p += 78) {
            if (*p == 0)
                break;
            if (fabs(REC(p)->d304) > 1e7
                && (REC(p)->type == 2 || REC(p)->type == 21
                    || REC(p)->type == 22 || REC(p)->type == 23
                    || REC(p)->type == 24 || REC(p)->type == 25)) {
                QString msg("");
                switch (REC(p)->type) {
                case 2:
                    msg = GB("\xc4\xfa\xca\xb9\xb5\xe7\xd4\xb4\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使电源短路了！ @0x5D1A60 */
                case 21:
                    msg = GB("\xc4\xfa\xca\xb9\xb8\xc9\xb5\xe7\xb3\xd8\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使干电池短路了！ @0x5D1A74 */
                case 22:
                    msg = GB("\xc4\xfa\xca\xb9\xd0\xee\xb5\xe7\xb3\xd8\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使蓄电池短路了！ @0x5D1A88 */
                case 23:
                    msg = GB("\xc4\xfa\xca\xb9\xb8\xc9\xb5\xe7\xb3\xd8\xd7\xe9\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使干电池组短路了！ @0x5D1A9C */
                case 24:
                    msg = GB("\xc4\xfa\xca\xb9\xd0\xee\xb5\xe7\xb3\xd8\xd7\xe9\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使蓄电池组短路了！ @0x5D1AB4 */
                case 25:
                    msg = GB("\xc4\xfa\xca\xb9" "9V" "\xb5\xe7\xb3\xd8\xb6\xcc\xc2\xb7\xc1\xcb\xa3\xa1");
                    break;      /* 您使9V电池短路了！ @0x5D1ACC */
                }
                if (msg != "" && need_redo != -1) {
                    need_redo = -1;
                    NK2MessageBox::warning(this, QString(""), msg,
                                           QString(), QString(),
                                           QString(), 0, -1);
                }
            }
        }
    }
    for (p = &FOBJ(0).flag; p != &FOBJ(200).flag; p += 78) {
        if (*p == 0)
            break;
        if (REC(p)->type == 62 && REC(p)->d256 != 0.0
            && REC(p)->d256 - 0.001 <= fabs(REC(p)->d304)) {
            static QString bell = DATA_PATH + "bell.mp3";
            if (m_mp3.currentFile() != bell) {
                QCString s = QTextCodec::codecForName("GBK")->fromUnicode(bell);
                m_mp3.play(s.data(), 0);
            }
            need_redo = 1;
            goto coils;
        }
    }
    m_mp3.stop();
coils:
    for (p = &FOBJ(0).flag; p != &FOBJ(200).flag; p += 78) {
        if (*p == 0)
            break;
        if (REC(p)->type == 91 && fabs(REC(p)->d240) > 1e-05) {
            REC(p)->d240 = 0.0;
            need_redo = 1;
        }
    }
}

void VLECanvasView::redraw()
{
    /* @0x525e14 (208 B — DECODED REAL 8fl). THE MACHINE:
     * QColor c = backgroundColor() (the BY-VALUE hider @0x5255d0 — the
     * sret buffer at sp+32, a1 = this) → m_screen.fill(c) (QPixmap::fill
     * @0x525e5c — a0 = this+156, a1 = the color temp) → m_draw.redraw(
     * m_screen) (VLEDraw::redraw @0x588FE8 688 B — a0 = this+216 in the
     * jalr's delay slot, a1 = &m_screen) → repaint(0, 0, w, h, false)
     * (QWidget::repaint(int,int,int,int,bool) @0x525ea8 — the rect =
     * the +76..+88 {left, top, right, bottom} fields: w = [+84]-[+76]+1,
     * h = [+88]-[+80]+1 — the SAME rect math as newProject's; a1 = a2 =
     * 0, the bool = 0 via the stack slots [sp+16]/[sp+20]). The
     * setBackgroundColor tail calls here (8fE). */
    m_screen.fill(backgroundColor());
    m_draw.redraw(m_screen);
    {
        int r[4] = { rect().left(), rect().top(), rect().right(), rect().bottom() };   /* Qt 2 QWidget crect */
        repaint(0, 0, r[2] - r[0] + 1, r[3] - r[1] + 1);
    }
}

void VLECanvasView::doing()
{
    /* @0x527DE4 (932 B). One simulation step: rebuild the circuit
     * (fact_to_obj, make_dlk_link, NK2_Write_hls, NK2_HLS_fun with
     * J = I set first, write_answer, make_dlk_apart), redraw, then run
     * program 0 (the system clock event) with runcx. On an error the
     * timer stops while VLEProgramWnd::error shows the failing line;
     * if the user accepts the edit, runcx runs again. errortype 100
     * (which runcx never sets) shows 请先保存,当前的实验。 instead.
     *
     * The old note had J = I after NK2_HLS_fun; the store is in the
     * call's delay slot, so it runs first. Checked against the
     * disassembly only; main.cpp's gate exits before app.exec(), so
     * the timer that calls this never fires in the gate run. */
    need_redo = 0;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
    while (!runcx(0)) {
        qDebug("runcx error");
        if (errortype == 100) {
            NK2MessageBox::warning(this, "",
                GB("\xc7\xeb\xcf\xc8\xb1\xa3\xb4\xe6,\xb5\xb1\xc7\xb0\xb5\xc4\xca\xb5\xd1\xe9\xa1\xa3"),
                                         /* 请先保存,当前的实验。 */
                QString(), QString(), QString(), 0, -1);
            return;
        }
        m_timer->stop();
        if (VLEProgramWnd::error(errorbh, errorhs, this) == 0) {
            m_timer->start(50);
            return;
        }
        m_timer->start(50);
    }
}

void VLECanvasView::setKey(E_CREATE_KEY key)
{
    /* @0x526a9c (252 B — DECODED REAL 8fq). THE MACHINE:
     * qDebug("ick: %d", key) — THE MID-STRING QUIRK: the format
     * pointer = de+4072 @0x5D0FE8 = "ick: %d" — a pointer INTO the
     * "cAick: %d" string @0x5D0FE6 (the vendor's oddity, transcribed
     * literally). s1 = key. if (key == creat_key) return (the plain
     * epilogue). **The QPixmap::resize(this+188, 0, 0) setup
     * (@0x526aec-afc) is NOT dead — it is the -1 PATH's resize call**
     * (the earlier "DEAD LOAD" note was wrong: the MAIN path skips
     * it, the -1 path CALLS it). if (creat_key == -1) → THE -1 PATH:
     * jon = just_obj_no; dianxian_lian1 = 0 ([gp-32036] → 0x648378);
     * dianxian[jon*848+816] = 0 (the +816 field — the SAME cleanup as
     * newProject's tail and procLongPress's ID 3 — the wire-cleanup
     * trio); qt2Resize(m_original, 0,0); **creat_key = 0** (the machine's
     * intermediate store — the resize jalr's delay slot);
     * auto_make_dotxy() [STUB]; redraw(); **creat_key = key** (the
     * final store — the b's delay slot); return. ELSE (the main
     * path): creat_key = key; return. THE CREAT_KEY == -1 SENTINEL:
     * the "no object claimed" state (toCreateObject/repairObject's
     * -1 stores) — setKey from -1 does the wire cleanup + the
     * re-init before storing the new key. */
    qDebug("ick: %d", (int)key);
    if (key == creat_key)
        return;
    if (creat_key == -1) {
        int jon = just_obj_no;
        dianxian_lian1 = 0;
        dianxian[jon * 212 + 204] = 0;      /* +816 — the wire cleanup */
        qt2Resize(m_original, 0, 0);
        creat_key = 0;                      /* the intermediate store */
        auto_make_dotxy();                  /* the STUB */
        redraw();
        creat_key = key;                    /* the final store */
        return;
    }
    creat_key = key;
}

void VLECanvasView::loadOriginalImage()
{
    /* @0x5549B0 (15512 B): loads the component bitmaps from
     * bitmap_path (PICS_PATH "obj/") and makes their white background
     * transparent. objmap and bmp_diandeng are not loaded here (vendor).
     * The vendor file name "xinhaodeng_cyan .bmp" has a space (kept).
     * Notes 16 §80. */
    bmp_dianzu.load(bitmap_path + "putongdianzu1.bmp", 0);
    makeImageTransparent(bmp_dianzu, 0xffffff);
    bmp_hdbzq.load(bitmap_path + "huadongbianzuqi1.bmp", 0);
    makeImageTransparent(bmp_hdbzq, 0xffffff);
    bmp_hk.load(bitmap_path + "huakuai.bmp", 0);
    makeImageTransparent(bmp_hk, 0xffffff);
    bmp_dianzusi.load(bitmap_path + "dianzusi1.bmp", 0);
    makeImageTransparent(bmp_dianzusi, 0xffffff);
    bmp_bianzuxiang.load(bitmap_path + "bianzuxiang.bmp", 0);
    makeImageTransparent(bmp_bianzuxiang, 0xffffff);
    bmp_gandianchi.load(bitmap_path + "gandianchi1.bmp", 0);
    makeImageTransparent(bmp_gandianchi, 0xffffff);
    bmp_xudianchi.load(bitmap_path + "xudianchi.bmp", 0);
    makeImageTransparent(bmp_xudianchi, 0xffffff);
    bmp_gandianchizu.load(bitmap_path + "guandianchizu.bmp", 0);
    makeImageTransparent(bmp_gandianchizu, 0xffffff);
    bmp_xudianchizu.load(bitmap_path + "xudianchizu.bmp", 0);
    makeImageTransparent(bmp_xudianchizu, 0xffffff);
    bmp_9vdianchi.load(bitmap_path + "9Vdianchi.bmp", 0);
    makeImageTransparent(bmp_9vdianchi, 0xffffff);
    bmp_dianyuan.load(bitmap_path + "chaojidianyuan1.bmp", 0);
    makeImageTransparent(bmp_dianyuan, 0xffffff);
    bmp_3_15ya.load(bitmap_path + "3_15vdyb.bmp", 0);
    makeImageTransparent(bmp_3_15ya, 0xffffff);
    bmp_3_15ya2.load(bitmap_path + "3_15vdyb2.bmp", 0);
    makeImageTransparent(bmp_3_15ya2, 0xffffff);
    bmp_06_3liu.load(bitmap_path + "06_3adlb.bmp", 0);
    makeImageTransparent(bmp_06_3liu, 0xffffff);
    bmp_06_3liu2.load(bitmap_path + "06_3adlb2.bmp", 0);
    makeImageTransparent(bmp_06_3liu2, 0xffffff);
    bmp_dianliuji.load(bitmap_path + "lingmindianniuji1.bmp", 0);
    makeImageTransparent(bmp_dianliuji, 0xffffff);
    bmp_dianliuji2.load(bitmap_path + "lingmindianniuji2.bmp", 0);
    makeImageTransparent(bmp_dianliuji2, 0xffffff);
    bmp_dianyabiao.load(bitmap_path + "dianyabiao00.bmp", 0);
    makeImageTransparent(bmp_dianyabiao, 0xffffff);
    bmp_dianyabiao2.load(bitmap_path + "dianyabiao01.bmp", 0);
    makeImageTransparent(bmp_dianyabiao2, 0xffffff);
    bmp_dianliubiao.load(bitmap_path + "dianniubiao00.bmp", 0);
    makeImageTransparent(bmp_dianliubiao, 0xffffff);
    bmp_dianliubiao2.load(bitmap_path + "dianniubiao01.bmp", 0);
    makeImageTransparent(bmp_dianliubiao2, 0xffffff);
    bmp_oumubiao.load(bitmap_path + "oumubiao00.bmp", 0);
    makeImageTransparent(bmp_oumubiao, 0xffffff);
    bmp_wanyongbiao.load(bitmap_path + "wanyb.bmp", 0);
    makeImageTransparent(bmp_wanyongbiao, 0xffffff);
    bmp_haoanbiao.load(bitmap_path + "haoanbiao1.bmp", 0);
    makeImageTransparent(bmp_haoanbiao, 0xffffff);
    bmp_haoanbiao2.load(bitmap_path + "haoanbiao2.bmp", 0);
    makeImageTransparent(bmp_haoanbiao2, 0xffffff);
    bmp_ddkg0.load(bitmap_path + "kaiguan_1open.bmp", 0);
    makeImageTransparent(bmp_ddkg0, 0xffffff);
    bmp_ddkg1.load(bitmap_path + "kaiguan_1close.bmp", 0);
    makeImageTransparent(bmp_ddkg1, 0xffffff);
    bmp_shdkg0.load(bitmap_path + "ddszkg_k.bmp", 0);
    makeImageTransparent(bmp_shdkg0, 0xffffff);
    bmp_shdkg1.load(bitmap_path + "ddszkg_z.bmp", 0);
    makeImageTransparent(bmp_shdkg1, 0xffffff);
    bmp_shdkg2.load(bitmap_path + "ddszkg_y.bmp", 0);
    makeImageTransparent(bmp_shdkg2, 0xffffff);
    bmp_xinhaodeng.load(bitmap_path + "xinhaodeng1.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng, 0xffffff);
    bmp_xinhaodeng_cheng.load(bitmap_path + "xinhaodeng_orange.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_cheng, 0xffffff);
    bmp_xinhaodeng_hong.load(bitmap_path + "xinhaodeng_red.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_hong, 0xffffff);
    bmp_xinhaodeng_huang.load(bitmap_path + "xinhaodeng_yellow.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_huang, 0xffffff);
    bmp_xinhaodeng_lan.load(bitmap_path + "xinhaodeng_blue.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_lan, 0xffffff);
    bmp_xinhaodeng_lv.load(bitmap_path + "xinhaodeng_green.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_lv, 0xffffff);
    bmp_xinhaodeng_qing.load(bitmap_path + "xinhaodeng_cyan .bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_qing, 0xffffff);
    bmp_xinhaodeng_zi.load(bitmap_path + "xinhaodeng_purple.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_zi, 0xffffff);
    bmp_dianling.load(bitmap_path + "dl_bz.bmp", 0);
    makeImageTransparent(bmp_dianling, 0xffffff);
    bmp_dianling1.load(bitmap_path + "dl_bz1.bmp", 0);
    makeImageTransparent(bmp_dianling1, 0xffffff);
    bmp_baoxiansi0.load(bitmap_path + "fuze1.bmp", 0);
    makeImageTransparent(bmp_baoxiansi0, 0xffffff);
    bmp_baoxiansi1.load(bitmap_path + "fuze2.bmp", 0);
    makeImageTransparent(bmp_baoxiansi1, 0xffffff);
    bmp_erjiguan.load(bitmap_path + "erjiguan1.bmp", 0);
    makeImageTransparent(bmp_erjiguan, 0xffffff);
    bmp_dcjdq0.load(bitmap_path + "jdq_k.bmp", 0);
    makeImageTransparent(bmp_dcjdq0, 0xffffff);
    bmp_dcjdq1.load(bitmap_path + "jdq_h.bmp", 0);
    makeImageTransparent(bmp_dcjdq1, 0xffffff);
    bmp_yinchuxian.load(bitmap_path + "yincx.bmp", 0);
    makeImageTransparent(bmp_yinchuxian, 0xffffff);
    bmp_shuiweiji.load(bitmap_path + "shuiweiji.bmp", 0);
    makeImageTransparent(bmp_shuiweiji, 0xffffff);
    bmp_swjyemian.load(bitmap_path + "shuiweiji_yimian.bmp", 0);
    makeImageTransparent(bmp_swjyemian, 0xffffff);
    bmp_wenduji.load(bitmap_path + "wenduji.bmp", 0);
    makeImageTransparent(bmp_wenduji, 0xffffff);
    bmp_xianquan0.load(bitmap_path + "xianquan0.bmp", 0);
    makeImageTransparent(bmp_xianquan0, 0xffffff);
    bmp_xianquan1.load(bitmap_path + "xianquan1.bmp", 0);
    makeImageTransparent(bmp_xianquan1, 0xffffff);
    bmp_citie0.load(bitmap_path + "citie0.bmp", 0);
    makeImageTransparent(bmp_citie0, 0xffffff);
    bmp_citie1.load(bitmap_path + "citie1.bmp", 0);
    makeImageTransparent(bmp_citie1, 0xffffff);
    bmp_qiege0.load(bitmap_path + "qiege0.bmp", 0);
    makeImageTransparent(bmp_qiege0, 0xffffff);
    bmp_qiege1.load(bitmap_path + "qiege1.bmp", 0);
    makeImageTransparent(bmp_qiege1, 0xffffff);
    bmp_jinshugan.load(bitmap_path + "jinshugan.bmp", 0);
    makeImageTransparent(bmp_jinshugan, 0xffffff);
    bmp_djctn.load(bitmap_path + "djct_n.bmp", 0);
    makeImageTransparent(bmp_djctn, 0xffffff);
    bmp_djcts.load(bitmap_path + "djct_s.bmp", 0);
    makeImageTransparent(bmp_djcts, 0xffffff);
    QString name;
    for (int i = 0; i < 11; i++) {
        name = bitmap_path + "deng" + QString::number(i + 1) + ".bmp";
        bmp_deng[i].load(name, 0);
        makeImageTransparent(bmp_deng[i], 0xffffff);
    }
}

void VLECanvasView::toCreateObject()
{
    /* @0x554380 (264 B — DECODED, 8fD REAL): { stop(); just_obj_no = -1;
     * adjust_key = creat_key; if (createObject()) { doing(); update_v(this);
     * m_flag212 = 1 (the delay-slot store @0x55444c — v0 = 1 @0x55443c);
     * auto_make_dotxy(this); redraw(this); run(this) (tail); } else {
     * adjust_key = 0; run(this) (tail); } } — the bnez v0 @0x5543f4
     * branches on createObject's INT return (the 8fD finding — the chain
     * carries the value). With the empty create* stubs createObject() == 0
     * → the else path always (documented — the value semantics land with
     * the create family). */
    stop();
    just_obj_no = -1;
    adjust_key = creat_key;
    if (createObject()) {
        doing();
        update_v();
        m_bgFlag = 1;               /* +212 — the delay-slot store */
        auto_make_dotxy();
        redraw();
    } else {
        adjust_key = 0;
    }
    run();                          /* the tail run() on BOTH paths */
}

void VLECanvasView::repairObject()
{
    /* @0x528c88 (164 B — DECODED, 8fD REAL): { if (adjust_key == 6 ||
     * adjust_key == 8) { m_flag212 = 1; fact_two_obj[jon*312+16] = 0;
     * doing(); } } — the two adjust_key paths are SEMANTICALLY IDENTICAL
     * (path A @0x528cbc sets the dead a1 = &fact_two_obj[jon*312] + a2 =
     * jon before the tail doing(); path B @0x528cf0 doesn't — doing() is
     * the no-arg _ZN...5doingEv — the a1/a2 setups are dead artifacts,
     * the setKey dead-resize pattern again). The stride: jon*39*8 =
     * jon*312 (sll 3/sll 7/addu/subu/sll 3 — fact_two_obj's entry size). */
    /* 312-B records (0x138); ours used a 1248-B stride and cleared the
     * wrong record (2026-12-18). A switch with two identical cases: the
     * vendor keeps two separate tails (2026-12-19, identical). */
    switch (adjust_key) {
    case 6:
        m_bgFlag = 1;               /* +212 */
        FOBJ(just_obj_no).w16 = 0;  /* +16 */
        doing();
        break;
    case 8:
        m_bgFlag = 1;
        FOBJ(just_obj_no).w16 = 0;
        doing();
        break;
    }
}

void VLECanvasView::do_found_lian2()
{
    /* @0x524468 (124 B — DECODED, 8fD REAL): { jon = just_obj_no; jd =
     * jie_dot_no; &dianxian[jon*848]: [+4] = 0xff9696fa (the marker);
     * jie_dot_no = jd+1; [+824] = jd+1; [+820] = the marker;
     * dianxian_lian1 = 0; qt2Resize(m_original, 0, 0) (tail @0x5244dc). The
     * stride = jon*848 (the machine: jon<<5, jon<<3, addu, subu, addu =
     * jon*121; <<3, subu = jon*847; +jon = jon*848 — the §38eg
     * stride-848 dianxian array). The marker 0xff9696fa = the vendor's
     * literal (lui 0xff96/ori 0x96fa — QRgb-ish). */
    /* 848-B records (212 ints): ours used 848 ints, and stored the
     * colour into the mode word; the vendor stores mode 1 (2026-12-18). */
    int* e = dianxian + just_obj_no * 212;
    e[1] = 0xff9696fa;              /* +4 */
    jie_dot_no = jie_dot_no + 1;
    e[206] = jie_dot_no;            /* +824 — the counter */
    e[205] = 1;                     /* +820 — the mode */
    dianxian_lian1 = 0;
    qt2Resize(m_original, 0, 0);        /* the tail */
}

void VLECanvasView::turnObject()
{
    /* @0x526610 (492 B — DECODED REAL 8fj — the object-image ROTATION
     * (90/180° steps)). THE MACHINE: the gp-relative JUMP TABLE at
     * de+7152 @0x5D1BF0 (84 entries; the table read as word + gp):
     * adjust_key >= 84 → the plain return (slti 84 @0x526640); keys
     * {22, 24} → PATH A (@0x526670); the 14 keys {1, 2, 6, 7, 8, 13,
     * 14, 21, 23, 25, 61, 62, 82, 83} → PATH B (@0x526738); the other
     * 68 keys → the plain return (@0x526724). BOTH paths: &just_obj_no
     * FIRST, then auto_make_dotxy() [STUB], then jon = just_obj_no RE-
     * READ (after the call — the machine's order), entry =
     * &fact_two_obj[jon*312] (the 312-stride math), state = entry[2]
     * (+8):
     * - PATH A: state 1 → 3, state 3 → 1 (THE SWAP); then the TURN
     *   TRIPLE makeFactImageTurn_90(jon) + makeFactImageTurn_180(jon)
     *   + makeFactImageTurn_90(jon) [STUBS].
     * - PATH B: state 1 → 3, 3 → 5, 5 → 7, 7 → 1 (THE CYCLE); then
     *   the TURN PAIR makeFactImageTurn_90(jon) +
     *   makeFactImageTurn_180(jon) [STUBS].
     * - The default states (not in the path's set): NO state write, the
     *   turn sequence still runs. THE STATE WRITES happen BEFORE the
     *   turns (the delay-slot sw + the shared b).
     * - BOTH paths converge: redraw() [STUB] + m_bgFlag (this+212) = 1;
     *   the plain-return paths skip both. The sub-blocks @0x5267cc-
     *   0x5267f8 are the b+delay-slot pairs (the machine's branch-delay
     *   state writes); changePictureOrSymbol follows @0x5267fc. */
    /* A switch (the vendor's jump table over keys 0..83); just_obj_no
     * is re-read before every call (2026-12-19). */
    switch (adjust_key) {
    case 22: case 24:
        /* the state swap 1 <-> 3 and the turn triple */
        auto_make_dotxy();
        if (FOBJ(just_obj_no).flag == 1)
            FOBJ(just_obj_no).flag = 3;
        else if (FOBJ(just_obj_no).flag == 3)
            FOBJ(just_obj_no).flag = 1;
        makeFactImageTurn_90(just_obj_no);
        makeFactImageTurn_180(just_obj_no);
        makeFactImageTurn_90(just_obj_no);
        break;
    case 1: case 2: case 6: case 7: case 8: case 13: case 14:
    case 21: case 23: case 25: case 61: case 62: case 82: case 83:
        /* the state cycle 1 -> 3 -> 5 -> 7 -> 1 and the turn pair */
        auto_make_dotxy();
        if (FOBJ(just_obj_no).flag == 1)
            FOBJ(just_obj_no).flag = 3;
        else if (FOBJ(just_obj_no).flag == 3)
            FOBJ(just_obj_no).flag = 5;
        else if (FOBJ(just_obj_no).flag == 5)
            FOBJ(just_obj_no).flag = 7;
        else if (FOBJ(just_obj_no).flag == 7)
            FOBJ(just_obj_no).flag = 1;
        makeFactImageTurn_90(just_obj_no);
        makeFactImageTurn_180(just_obj_no);
        break;
    default:
        return;     /* every other key: no redraw, no flag */
    }
    redraw();
    m_bgFlag = 1;                        /* this+212 */
}

/* heihezi[] record access as rows of 7 words (+0 flag, +4..+16 the
 * rectangle, +20 colour, +24 the password QString). */
#define HHZ(i)     (((int (*)[7])heihezi)[i])
#define HHZ_PWD(i) (*(Str32*)(void*)&heihezi[(i) * 7 + 6])

/* @0x5253E0. A box without a password is removed at once; otherwise
 * vleInputPassword asks for it and removes the box on a match. */
void VLECanvasView::openHeiHeZi()
{
    if (HHZ_PWD(just_obj_no) == "") {
        HHZ(just_obj_no)[0] = 0;
        deal_heihezi_data();
    } else {
        vleInputPassword dlg(this, 0);
        dlg.exec();
    }
}

/* @0x531580. Claims the first free heihezi slot for the rectangle from
 * (heihezi_x1, heihezi_y1) to the current point (+584/+588). Boxes
 * narrower or lower than 5 px are refused with a warning. Otherwise
 * vleHeiHeZi (parented to our parent widget) sets the colour and
 * password; cancelling it frees the slot again. */
void VLECanvasView::toCreateHeiHeZi()
{
    int x1 = heihezi_x1;
    if (m_icoords576[2] == x1)
        return;
    int y1 = heihezi_y1;
    if (m_icoords576[3] == y1)
        return;
    int i;
    for (i = 0; i < 100; i++)
        if (HHZ(i)[0] == 0)
            break;
    if (i != 100) {
        HHZ(i)[0] = 1;
        if (x1 < m_icoords576[2])     /* if/else (fits the vendor's */
            HHZ(i)[1] = x1;           /* blocks better than ?:) */
        else
            HHZ(i)[1] = m_icoords576[2];
        if (y1 < m_icoords576[3])
            HHZ(i)[2] = y1;
        else
            HHZ(i)[2] = m_icoords576[3];
        HHZ(i)[3] = (int)fabs((double)(m_icoords576[2] - x1));
        HHZ(i)[4] = (int)fabs((double)(m_icoords576[3] - y1));
        if (HHZ(i)[3] < 5 || HHZ(i)[4] < 5) {
            NK2MessageBox::warning(this, QString(""),
                GB("\xc4\xfa\xb4\xb4\xbd\xa8\xb5\xc4\xba\xda\xba\xd0\xd7\xd3\xcc\xab\xd0\xa1,\xb4\xb4\xbd\xa8\xce\xde\xd0\xa7"),
                                          /* 您创建的黑盒子太小,创建无效 */
                QString(), QString(), QString(), 0, -1);
            just_obj_no = -1;
            HHZ(i)[0] = 0;
            make_heihezi = 0;
            creat_key = 0;
            return;
        }
        just_obj_no = i;
        vleHeiHeZi dlg(parentWidget(), 0);
        if (dlg.exec() == 0) {
            just_obj_no = -1;
            HHZ(i)[0] = 0;
        }
    }
    make_heihezi = 0;
    creat_key = 0;
}

/* A double at byte offset o of an int-array record. */
#define UV_D(r, o) (*(double*)((char*)(r) + (o)))

void VLECanvasView::update_v()
{
    /* @0x542114 (12604 B). Copies the solved circuit values into the
     * program variables bound to them. A variable's s40 is
     * "<object name> <property>"; for every placed object whose name
     * matches, its value becomes QString::number(x) ('g', 6) of:
     *
     * - two-terminal objects (fact_two_obj, 200 x 312 B, live when
     *   r[2] != 0), by type r[1] (a jump table over 0..62): voltage
     *   from the end potentials at +288/+296, current +304, and power
     *   (any other property) as their product. Types 1/6/13/14/61/62
     *   use |V|*|I|; 52/55 negate the current. Type 4 always gives
     *   +296 - +288 and type 5 always -(+304), whatever the property.
     * - the two meters (fact_3_15vbiao/fact_06_3abiao, 200 x 144 B,
     *   live when r[8] != 0): when |+104 - +112| < 1e-10 the voltage is
     *   +96 - +88 and the resistance +16 alone, else +112 - +88 over
     *   +16 + +24; current = V/R, power = V*V/R.
     * - rheostats (fact_hdbzq, 50 x 224 B, live when r[3] != 0): 左/右
     *   电压/电流/电阻 from +160/+192, +184/+216 and the resistances
     *   +64/+72; a current through a resistance < 1e-10 is "0". Any
     *   other property is the power; "0" when both resistances are
     *   < 1e-10, (V1 + V2)^2 / (R1 + R2) when one is, and
     *   |V1|^2/R1 + |V2|^2/R2 otherwise.
     *
     * Checked against the disassembly only; nothing runs it. */
    update_t();
    QString s;
    for (int j = 0; j < 200; j++) {
        int* r = FTO_I + j * 78;
        if (r[2] == 0)
            break;   /* a terminated scan: beqz 0x5421B0 → 0x542490 (corrected 2026-12-20, was continue) */
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.indexOf(QString::fromLatin1(" "), 0);
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == *(Str32*)(void*)r) {
                switch (r[1]) {
                case 1: case 13: case 14: case 61: case 62:
                    if (prop == GB("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 288) - UV_D(r, 296));
                    else if (prop == GB("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(UV_D(r, 304));
                    else
                        myallbl.b[i].value = QString::number(fabs(UV_D(r, 288) - UV_D(r, 296)) * fabs(UV_D(r, 304)));
                    break;
                case 2: case 21: case 22: case 23: case 24: case 25: case 53:
                    if (prop == GB("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 296) - UV_D(r, 288));
                    else if (prop == GB("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(UV_D(r, 304));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 296) - UV_D(r, 288)) * UV_D(r, 304));
                    break;
                case 4:
                    myallbl.b[i].value = QString::number(UV_D(r, 296) - UV_D(r, 288));
                    break;
                case 5:
                    myallbl.b[i].value = QString::number(-UV_D(r, 304));
                    break;
                case 6:
                    if (prop == GB("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 288) - UV_D(r, 296));
                    else if (prop == GB("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(UV_D(r, 304));
                    else
                        myallbl.b[i].value = QString::number(fabs(UV_D(r, 288) - UV_D(r, 296)) * fabs(UV_D(r, 304)));
                    break;
                case 52: case 55:
                    if (prop == GB("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 296) - UV_D(r, 288));
                    else if (prop == GB("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(-UV_D(r, 304));
                    else
                        myallbl.b[i].value = QString::number(-(UV_D(r, 296) - UV_D(r, 288)) * UV_D(r, 304));
                    break;
                }
            }
        }
    }
    for (int j = 0; j < 200; j++) {
        int* r = fact_3_15vbiao + j * 36;
        if (r[8] == 0)
            break;   /* a terminated scan: beqz 0x5424A4 → 0x5427FC (corrected 2026-12-20, was continue) */
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.indexOf(QString::fromLatin1(" "), 0);
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == *(Str32*)(void*)r) {
                if (fabs(UV_D(r, 104) - UV_D(r, 112)) < 1e-10) {
                    if (prop == GB("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 96) - UV_D(r, 88));
                    else if (prop == GB("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((UV_D(r, 96) - UV_D(r, 88)) / UV_D(r, 16));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 96) - UV_D(r, 88)) * (UV_D(r, 96) - UV_D(r, 88)) / UV_D(r, 16));
                } else {
                    if (prop == GB("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 112) - UV_D(r, 88));
                    else if (prop == GB("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((UV_D(r, 112) - UV_D(r, 88)) / (UV_D(r, 16) + UV_D(r, 24)));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 112) - UV_D(r, 88)) * (UV_D(r, 112) - UV_D(r, 88)) / (UV_D(r, 16) + UV_D(r, 24)));
                }
            }
        }
    }
    for (int j = 0; j < 200; j++) {
        int* r = fact_06_3abiao + j * 36;
        if (r[8] == 0)
            break;   /* a terminated scan: beqz 0x542810 → 0x542B68 (corrected 2026-12-20, was continue) */
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.indexOf(QString::fromLatin1(" "), 0);
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == *(Str32*)(void*)r) {
                if (fabs(UV_D(r, 104) - UV_D(r, 112)) < 1e-10) {
                    if (prop == GB("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 96) - UV_D(r, 88));
                    else if (prop == GB("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((UV_D(r, 96) - UV_D(r, 88)) / UV_D(r, 16));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 96) - UV_D(r, 88)) * (UV_D(r, 96) - UV_D(r, 88)) / UV_D(r, 16));
                } else {
                    if (prop == GB("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 112) - UV_D(r, 88));
                    else if (prop == GB("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((UV_D(r, 112) - UV_D(r, 88)) / (UV_D(r, 16) + UV_D(r, 24)));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 112) - UV_D(r, 88)) * (UV_D(r, 112) - UV_D(r, 88)) / (UV_D(r, 16) + UV_D(r, 24)));
                }
            }
        }
    }
    for (int j = 0; j < 50; j++) {
        int* r = fact_hdbzq + j * 56;
        if (r[3] == 0)
            break;   /* a terminated scan: beqz 0x542B7C → 0x544BC8 (corrected 2026-12-20, was continue) */
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.indexOf(QString::fromLatin1(" "), 0);
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == *(Str32*)(void*)r) {
                if (prop == GB("\xd7\xf3\xb5\xe7\xd1\xb9"))
                    myallbl.b[i].value = QString::number(UV_D(r, 192) - UV_D(r, 160));
                else if (prop == GB("\xd7\xf3\xb5\xe7\xc1\xf7")) {
                    if (UV_D(r, 64) < 1e-10)
                        myallbl.b[i].value = "0";
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 192) - UV_D(r, 160)) / UV_D(r, 64));
                } else if (prop == GB("\xd7\xf3\xb5\xe7\xd7\xe8"))
                    myallbl.b[i].value = QString::number(UV_D(r, 64));
                else if (prop == GB("\xd3\xd2\xb5\xe7\xd1\xb9"))
                    myallbl.b[i].value = QString::number(UV_D(r, 216) - UV_D(r, 184));
                else if (prop == GB("\xd3\xd2\xb5\xe7\xc1\xf7")) {
                    if (UV_D(r, 72) < 1e-10)
                        myallbl.b[i].value = "0";
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 216) - UV_D(r, 184)) / UV_D(r, 72));
                } else if (prop == GB("\xd3\xd2\xb5\xe7\xd7\xe8"))
                    myallbl.b[i].value = QString::number(UV_D(r, 72));
                else if (UV_D(r, 64) < 1e-10 && UV_D(r, 72) < 1e-10)
                    myallbl.b[i].value = "0";
                else if (UV_D(r, 64) < 1e-10 || UV_D(r, 72) < 1e-10)
                    myallbl.b[i].value = QString::number(
                        (UV_D(r, 192) - UV_D(r, 160) + UV_D(r, 216) - UV_D(r, 184))
                        * (UV_D(r, 192) - UV_D(r, 160) + UV_D(r, 216) - UV_D(r, 184))
                        / (UV_D(r, 64) + UV_D(r, 72)));
                else {
                    double a = fabs(UV_D(r, 192) - UV_D(r, 160));
                    double b = fabs(UV_D(r, 216) - UV_D(r, 184));
                    myallbl.b[i].value = QString::number(a * a / UV_D(r, 64) + b * b / UV_D(r, 72));
                }
            }
        }
    }
}

#undef UV_D

/* The device's long press opens the object menu after 300 ms; a right click opens the same
 * menu at once (the host has a right button). */
void VLECanvasView::startLongPress(QMouseEvent* e)
{
    if (e->button() == Qt::RightButton) {
        m_ptr204->stop();
        procLongPress();
    } else {
        m_ptr204->start(300);
    }
}

void VLECanvasView::mousePressEvent(QMouseEvent* e)
{
    /* @0x554740 (624 B — DECODED REAL 8gA: THE PRESS HUB. THE MACHINE:
     * 1. QWidget::mousePressEvent(e) FIRST (@0x554770 — even when e == 0;
     *    then the beqz @0x554784 → return).
     * 2. x = e->x() ([e+12] — the QMouseEvent p.x(); qevent.h:154 — the
     *    class lives in qevent.h, NOT a qmouseevent.h (which DOESN'T
     *    EXIST — the toolchain quirk below)); y = e->y() ([e+16]).
     *    raw584 = x; raw588 = y (+584/+588 — the m_coords576[2]/[3]
     *    int view).
     * 3. THE ZERO-SET (@0x5547a4-5547e0, in order): moving (0x64837C) =
     *    0; adjust_dianxian_no (0x6484C8) = 0; adjust_dianxian_key (0x6484C4) = 0;
     *    moving_huapian (0x64838C) = 0; moving_citie (0x64839C) = 0;
     *    moving_yemian (0x648394) = 0; **the +600 BYTE = 1**
     *    (@0x5547d8 — m_coords576[24]); adjust_key = 0 (the 0x5547e0
     *    DELAY SLOT of the findHeiHeZi call — before its body; the
     *    function doesn't read adjust_key → unobservable).
     * 4. hh = findHeiHeZi(x, y).
     * 5. hh >= 0 (ON a heihezi, @0x5547e8 fallthrough): if creat_key ==
     *    0 → **adjust_key = 2000** (the li v0,2000 @0x554804 IS THE
     *    BEQZ'S DELAY SLOT — it executes on BOTH paths, making v0 = 2000
     *    for the 0x554840 store); just_obj_no = hh (a3 — the bltz delay
     *    slot's move); raw592 = x; raw596 = y (+592/+596); **tail →
     *    m_ptr204->start(300)** (@0x554874 — the
     *    procTiming timer). creat_key != 0 → plain return (the li is
     *    dead there).
     * 6. hh < 0 (@0x55487c): creat_key == 0 → the findObject path;
     *    creat_key == 2000 → **TAIL toCreateObject()** (@0x5548c4);
     *    else → return.
     * 7. THE findObject PATH (@0x5548cc): if (findObject(raw584,
     *    raw588) == 0) return (the miss). HIT: if dianxian_lian1 != 1:
     *    if adjust_key == -1 → auto_make_dotxy() (the 8fg REAL) then
     *    redraw() (the 8fl REAL); else redraw(). Then the TIMER GATE:
     *    moving_huapian || moving_yemian || moving_citie → return;
     *    adjust_key == 0 && dianxian_lian1 != 1 → return; else
     *    raw592 = x; raw596 = y; m_ptr204->start(300).
     *
     * THE TOOLCHAIN QUIRK (the 8gA discovery): `     * / `<qpaintevent.h>` (the cpp's lines 14-15) reference headers that
     * **DO NOT EXIST** — gcc 4.1.2's -MMD/-MP dependency mode (the
     * Makefile's DEPFLAGS) SILENTLY SKIPS missing includes (verified:
     * -E -MMD shows no trace; -MD alone FAILS). The types resolve via
     * qevent.h (through the qwidget.h chain). Do NOT "fix" those
     * includes — the build depends on the quirk. */
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    int x = e->x();
    m_icoords576[2] = x;     /* +584 raw584 */
    int y = e->y();
    m_icoords576[3] = y;     /* +588 raw588 */
    moving = 0;
    adjust_dianxian_key = 0;
    adjust_dianxian_no = 0;
    moving_yemian = 0;
    moving_citie = 0;
    moving_huapian = 0;
    ((char*)m_coords576)[24] = 1;          /* +600 the BYTE */
    adjust_key = 0;                        /* the call's delay slot: before the call */
    int hh = findHeiHeZi(x, y);
    if (hh >= 0) {
        if (creat_key == 0) {
            adjust_key = 2000;             /* the delay-slot li v0,2000 */
            just_obj_no = hh;
            m_icoords576[4] = m_icoords576[2];   /* +592 */
            m_icoords576[5] = m_icoords576[3];   /* +596 */
            startLongPress(e);
        }
        return;
    }
    if (!(creat_key == -1 || creat_key == 0)) {
        /* the vendor's (unsigned)(creat_key + 1) < 2: -1 takes the
         * findObject path too (2026-12-18; ours returned for -1) */
        if (creat_key == 2000)
            toCreateObject();              /* the tail call */
        return;
    }
    if (findObject(m_icoords576[2],
                   m_icoords576[3]) == 0)
        return;                            /* the miss */
    if (dianxian_lian1 != 1) {
        if (adjust_key == -1)
            auto_make_dotxy();
        redraw();
    }
    if (moving_huapian || moving_yemian || moving_citie)
        return;
    if (adjust_key == 0 && dianxian_lian1 != 1)
        return;
    m_icoords576[4] = m_icoords576[2];  /* +592 */
    m_icoords576[5] = m_icoords576[3];  /* +596 */
    startLongPress(e);
}

void VLECanvasView::mouseReleaseEvent(QMouseEvent* e)
{
    if (e && e->button() == Qt::RightButton)
        return;   // the right click's menu was handled on the press
    /* @0x554488 (696 B — DECODED REAL 8gB: THE RELEASE HUB. THE MACHINE:
     * 1. QWidget::mouseReleaseEvent(e) FIRST (even when e == 0 — then
     *    the beqz @0x5544bc → epilogue; the timer stop is AFTER the
     *    check — e == 0 → nothing).
     * 2. **m_ptr204->stop()** (@0x5544c4 — the procTiming
     *    timer stops on EVERY release).
     * 3. raw584 = e->x(); raw588 = e->y(); ck = creat_key (the local).
     *    moving_huapian = 0; moving_citie = 0; moving_yemian = 0 (the
     *    0x554514 store is the beqz's DELAY SLOT — both paths). (The
     *    adjust_dianxian_key/4c8 are NOT touched here — press zeroes them.)
     * 4. THE ck DISPATCH:
     *    - ck == 2000 && make_heihezi (@0x648380) == 1 → **toCreateHei
     *      HeZi()** (the 8fo comment-only); +600 BYTE = 0 (the 0x554718
     *      delay slot); adjustObject(adjust_key) → REST.
     *    - ck == 2000 && make_heihezi != 1 → the A path (the fall
     *      through @0x554688).
     *    - ck == 0 or ck == -1 → the A path ((unsigned)(ck + 1) < 2
     *      @0x554508; corrected 2026-12-19, -1 went to toCreateObject).
     *    - else → **toCreateObject()**.
     * 5. THE A PATH (@0x554688): if (adjust_key != 0 && +600 BYTE == 1
     *    && moving == 1) → **haveAdjustedObject()**. Every path then
     *    clears +600 (for haveAdjustedObject in the delay slot at
     *    0x5546e0; corrected 2026-12-19, ours skipped it) and calls
     *    adjustObject(adjust_key) once.
     * 6. adjustObject = the SIGNAL emit (the moc activate @0x5c2b48,
     *    36 B — the header's signals:).
     * 7. REST (@0x554554): if dianxian_lian1 == 0 → redraw() (the 8fl
     *    REAL; the 0x5546e4 → 0x55456c merge). Then **adjust_key == 54**
     *    (the 万用表 — createWanYongBiao's type): e5 =
     *    &fact_two_obj[just_obj_no] (the 312 stride — NO bounds check —
     *    the quirk); xf = e5[5] (+20), yf = e5[6] (+24); **the hit
     *    test: xf−26 < raw584 < xf+14 && yf+18 < raw588 < yf+58**
     *    (strict — the sltiu chain @0x5545b0-5545f0); on hit:
     *    **the +256 DOUBLE op**: pd = (double*)(e5+256) — the C-LE
     *    double (LSW@256 — THE CONVENTION SETTLED: the toolchain's own
     *    `v < -0.5` codegen stores .rodata.cst8 LSW-first ({0x00000000,
     *    0xBFE00000}) and loads lower→even — the vendor's lwc1 pattern
     *    matches gcc's exactly); **pd -= K; if (pd < −0.5) pd = 7.0**
     *    — K = 1.0, the pair at 0x5CD3B0 (lwc1 -11344/-11340 off
     *    0x5D0000; the same entry as new_all_data's fun_graph value).
     *    Corrected 2026-12-19: this used to read 0x5CD2B0 (0.00857);
     *    K2 = −0.5 ({0, 0xBFE00000} @0x5CD5E0/E4); CLAMP = 7.0
     *    ({0, 0x401C0000} @0x5D0FD8/DC). (The 0x554618 intermediate
     *    store (+256 = the result's LSW slot) is OVERWRITTEN on both
     *    paths — harmless.) Then **moving = 0** (0x554628 — the
     *    [gp-25124] store, before the bc1t) and **TAIL doing()** (the
     *    8fw comment-only stub).
     * GATE SAFETY: event-driven (the gate exits before app.exec()). */
    QWidget::mouseReleaseEvent(e);
    if (!e)
        return;
    m_ptr204->stop();
    m_icoords576[2] = e->x();     /* +584 raw584 */
    m_icoords576[3] = e->y();     /* +588 raw588 */
    int ck = creat_key;
    moving_huapian = 0;
    moving_citie = 0;
    moving_yemian = 0;
    /* 2026-12-19: creat_key -1 takes the adjust path like 0 (the
     * vendor's (unsigned)(ck + 1) < 2 test; ours used to send it to
     * toCreateObject), and +600 is cleared on every path, the
     * haveAdjustedObject one included (the delay-slot sb @0x5546e0). */
    if (ck != -1 && ck != 0 && ck != 2000)
        toCreateObject();
    else if (ck == 2000 && make_heihezi == 1)
        toCreateHeiHeZi();
    else if (adjust_key != 0 && ((char*)m_coords576)[24] == 1 &&
             moving == ((char*)m_coords576)[24])
        haveAdjustedObject();
    ((char*)m_coords576)[24] = 0;               /* +600 = 0 */
    adjustObject(adjust_key);
    if (dianxian_lian1 == 0)
        redraw();
    if (adjust_key == 54) {
        int* e5 = (int*)((char*)fact_two_obj + just_obj_no * 312);
        if (e5[5] - 26 < m_icoords576[2] && m_icoords576[2] < e5[5] + 14 &&   /* +20 */
            e5[6] + 18 < m_icoords576[3] && m_icoords576[3] < e5[6] + 58) {   /* +24 */
            double* pd = (double*)((char*)e5 + 256);
            *pd -= 1.0;                         /* @0x5CD3B0 = 1.0 (fixed 2026-12-19; was
                                                   the neighbour 0.00857 @0x5CD2B0) */
            if (*pd < -0.5)
                *pd = 7.0;                      /* the clamp */
            moving = 0;
            doing();                            /* the tail */
        }
    }
}

void VLECanvasView::mouseMoveEvent(QMouseEvent* e)
{
    /* @0x527700 (1764 B — DECODED REAL 8gC: THE DRAG HUB. THE MACHINE:
     * 1. QWidget::mouseMoveEvent(e) FIRST (e == 0 → return); raw584 =
     *    e->x(); raw588 = e->y().
     * 2. THE THRESHOLD (@0x527760): if (**[timer+36] >= 0** — the
     *    QTimer::id PRIVATE member (qtimer.h:68 `int id; bool single;`)
     *    — the raw +36 read): dx0 = +592 − e->x() (the PRESS x),
     *    dy0 = +596 − e->y() — **if (|dx0| <= K && |dy0| <= K) RETURN**
     *    (within the drag threshold — the move is ignored, the procTiming
     *    timer keeps running); K = the double at 0x5CE1C0 (lwc1 -7744/
     *    -7740 off 0x5D0000) = {0, 0x40000000} = **2.0**. (Fixed
     *    2026-12-19: this used to say 22.523, the double 8 bytes
     *    earlier at 0x5CE1B8.) id < 0 or beyond threshold → **timer->stop()**
     *    (@0x5277a8) and continue.
     * 3. THE fun_graph LOOP (@0x5277bc): for i in 0..9, stop at the
     *    first record with inUse (+68) == 0; drag record i when i ==
     *    +604 (the dragged-graph index) and byte601 (unsigned) != 0.
     *    (Corrected 2026-12-19: one counter. The t1++/t1-- seen before
     *    was the increment in a branch delay slot; the old reading
     *    with a second index kk could walk past record 10.)
     * 4. THE DRAG (@0x527810): dx = raw584 − old_x; dy = raw588 −
     *    old_y; **the +24/+28 FLOATS**: fun_graph[t1]+24 += (float)dx,
     *    +28 += (float)dy (cvt.s.w + add.s); make_fun_graph_bitmap(t1)
     *    (the 8fv NO-OP); **m_draw.redrawFunGraph(m_screen)**; repaint
     *    (0, 0, rect().width(), rect().height(), FALSE) — the machine
     *    reads the crect raw (+76..91: w = [84]−[76]+1, h = [88]−[80]+1
     *    = crect.width()/height() — QWidget::rect() @qwidget.h:697
     *    returns exactly that); old_x = raw584; old_y = raw588; return.
     * 5. THE EXIT DISPATCH (@0x5278fc):
     *    a. make_heihezi == 1 && byte600 == 1 → **THE HHZ RECTANGLE
     *       PREVIEW**: m_back = m_screen; VLPainter painter(&m_screen);
     *       QPen pen(**Qt::black**, 1, Qt::DashLine) — the [gp-22480]→
     *       0x646F10 slot is the loader-filled import Qt::black (AUDIT
     *       2026-12-18 — the earlier "0 IN THE FILE → NULL deref" reading
     *       was wrong: global .got entries are bound by ld.so without
     *       relocations); setPen; ~pen;
     *       setBrush(Qt::NoBrush); old_x = raw584; old_y = raw588;
     *       painter.Rectangle(heihezi_x1, heihezi_y1, raw584, raw588);
     *       painter.end(); repaint; return. (make_heihezi == 1 &&
     *       byte600 != 1 → falls to b.)
     *    b. moving_huapian == 1 → m_bgFlag(+212) = 1; **moveHuaPian()**.
     *    c. moving_yemian == 1 → type = fact_two_obj[**adjust_yemian**
     *       (@0x648398 — findObject's output)].type@+4; 84 → m_bgFlag
     *       = 1 + **moveShuiWeiJiYeMian()**; 85 → + **moveWenDuJiYeMian
     *       ()**; else → falls to d.
     *    d. moving_citie == 1 → m_bgFlag = 1; **moveCiTie()**.
     *    e. dianxian_lian1 == 1 → **THE WIRE PREVIEW**: m_back =
     *       m_screen; VLPainter painter(&m_screen); QColor c;
     *       c.setRgb(150, 150, 250); QPen pen(c, 2, Qt::SolidLine);
     *       setPen; ~pen; **painter.drawLine(dot_x, dot_y, raw584,
     *       raw588)** (the wire from its first point to the cursor —
     *       do_found_lian1's wire); old_x = raw584; old_y = raw588;
     *       painter.end(); **m_original(+188) = m_screen**; repaint;
     *       **m_bgFlag = 1**; return.
     *    f. byte600 == 1 && moving == byte600 → m_bgFlag = moving;
     *       **moveOther()**.
     *    g. else → epilogue.
     * GATE SAFETY: event-driven (the gate exits before app.exec()). */
    QWidget::mouseMoveEvent(e);
    if (!e)
        return;
    int x = e->x();
    m_icoords576[2] = x;                   /* +584 raw584 */
    int y = e->y();
    m_icoords576[3] = y;                   /* +588 raw588 */
    if (*(int*)((char*)m_ptr204 + 36) >= 0 &&      /* the timer is active */
        fabs((double)(m_icoords576[4] - x)) <= 2.0 &&   /* +592 */
        fabs((double)(m_icoords576[5] - y)) <= 2.0)     /* +596 */
        return;                            /* within the threshold */
    m_ptr204->stop();
    /* Dragging a function graph: one counter over the 10 records
     * (2026-12-19; ours had a second index that could run past record
     * 10 when byte601 was 0, a misread delay slot). */
    for (int i = 0; i < 10; i++) {
        if (fun_graph[i * 96 + 17] == 0)      /* +68 inUse */
            break;
        if (i == m_icoords576[7] && ((unsigned char*)m_coords576)[25] != 0) {   /* +604, byte601 */
            int dx = m_icoords576[2] - old_x;
            int dy = m_icoords576[3] - old_y;
            FunGraphRec& g = (*(FunGraphRec (*)[10])fun_graph)[i];
            old_x = m_icoords576[2];
            old_y = m_icoords576[3];
            g.originX += (float)dx;
            g.originY += (float)dy;
            make_fun_graph_bitmap(i);
            m_draw.redrawFunGraph(m_screen);
            QRect r = rect();
            repaint(0, 0, r.width(), r.height());
            return;
        }
    }
    if (make_heihezi == 1 && ((char*)m_coords576)[24] == 1) {
        /* a. THE HHZ RECTANGLE PREVIEW: */
        m_back = m_screen;
        VLPainter painter(&m_screen);
        {
            /* [gp-22480] = 0x646F10 = Qt::black (AUDIT 2026-12-18: a
             * GLOBAL .got entry, idx 2568 >= MIPS_LOCAL_GOTNO 101 →
             * dynsym[2480] = the UND OBJECT _ZN2Qt5blackE, loader-filled
             * — NOT a dead NULL slot as 8gC/§38gq read it). */
            QPen pen(Qt::black, 1, Qt::DashLine);
            painter.setPen(pen);
        }                                   /* ~pen */
        painter.setBrush(Qt::NoBrush);
        old_x = m_icoords576[2];
        old_y = m_icoords576[3];
        painter.Rectangle(heihezi_x1, heihezi_y1,
                          m_icoords576[2],
                          m_icoords576[3]);
        painter.end();
        QRect r = rect();
        repaint(0, 0, r.width(), r.height());
        return;                             /* ~painter at scope exit */
    }
    if (moving_huapian == 1) {
        m_bgFlag = 1;
        moveHuaPian();
        return;
    }
    if (moving_yemian == 1) {
        int* e5 = (int*)((char*)fact_two_obj + adjust_yemian * 312);
        int type = e5[1];                      /* +4 */
        if (type == 84) {
            m_bgFlag = 1;
            moveShuiWeiJiYeMian();
            return;
        }
        if (type == 85) {
            m_bgFlag = 1;
            moveWenDuJiYeMian();
            return;
        }
        /* else falls to d */
    }
    if (moving_citie == 1) {
        m_bgFlag = 1;
        moveCiTie();
        return;
    }
    if (dianxian_lian1 == 1) {
        /* e. THE WIRE PREVIEW: */
        m_back = m_screen;
        VLPainter painter(&m_screen);
        QColor c(150, 150, 250);
        {
            QPen pen(c, 2, Qt::SolidLine);
            painter.setPen(pen);
        }                                   /* ~pen */
        painter.drawLine(dot_x, dot_y,
                         m_icoords576[2],
                         m_icoords576[3]);
        old_x = m_icoords576[2];
        old_y = m_icoords576[3];
        painter.end();
        m_original = m_screen;
        QRect r = rect();
        repaint(0, 0, r.width(), r.height());
        m_bgFlag = 1;
        return;                             /* ~painter at scope exit */
    }
    if (((char*)m_coords576)[24] == 1 && moving == ((char*)m_coords576)[24]) {
        m_bgFlag = moving;
        moveOther();
    }
}

int VLECanvasView::findHeiHeZi(int x, int y)
{
    /* @0x52373c (156 B — DECODED, 8fC REAL): the hit test over heihezi[]
     * — 100 objects × 28 B {flag@0, x@4, y@8, w@12, h@16, ?@20..27}:
     * for each slot with flag != 0: if (obj.x < x < obj.x+obj.w && obj.y
     * < y < obj.y+obj.h) → return the index; after 100 → return -1. The
     * machine: the array ADDRESS via the GOT slot (the vendor's file-static
     * convention — our global decl matches), the stride 28 = 7 ints, the
     * count 100 (li t0,100 @0x523754), the slti chain = the four-sided
     * point-in-rect. */
    int* objs = heihezi;
    for (int i = 0; i < 100; i++, objs += 7) {
        if (objs[0] == 0)      /* the first free entry ends the scan
                                  (2026-12-18; ours skipped it) */
            return -1;
        if (objs[1] < x && x < objs[1] + objs[3] &&
            objs[2] < y && y < objs[2] + objs[4])
            return i;
    }
    return -1;
}

/* The findObject tail's message (the 8gD — do_creat_dianxian's max-nodes
 * warning @0x5D1138): */
#define GBK_MAXNODE_MSG \
    "\xd2\xd1\xb3\xac\xb9\xfd\xd7\xee\xb4\xf3\xbd\xda\xb5\xe3\xca\xfd" \
    "\xa3\xac\xb5\xe7\xcf\xdf\xb4\xb4\xbd\xa8\xce\xde\xd0\xa7" \
    /* 已超过最大节点数，电线创建无效 @0x5D1138 */

int VLECanvasView::findObject(int x, int y)
{
    /* @0x530d90 (1944 B — DECODED REAL 8gD: THE HIT-TEST HUB — mousePress's
     * post-toCreateObject path. FOUR SCAN SECTIONS + THE TAIL. THE
     * MACHINE:
     * 0. ss = show_sign (@0x7656E4 — the [gp-21516] double-deref); the
     *    prologue's t1 = 50 = the hdbzq limit — **AND THE TAIL'S RETURN
     *    VALUE for do_creat_dianxian's ret 1/2 (THE QUIRK: they return
     *    50!)**.
     * 1. THE HDBZQ SCAN (fact_hdbzq, 50 × 224 — walker w = &rec+12, the
     *    flag): flag == 0 → section 2. **THE SHOW_SIGN BRANCH**:
     *    ss == 0 → TEST A: a0 = (int)(float)(*(double*)(rec+40) * 93.0)
     *    (the C-LE double @+40 — {0, 0x40574000} @0x5D0F70); rx = rec+4,
     *    ry = rec+8; **the div-2 = the srl-31/addu/sra TRUNCATING
     *    idiom** (toward zero — plain C / 2): hit when
     *    rx+(a0−53)/2r−2 < x < rx+2+(a0−39)/2r && ry−17 < y < ry−2
     *    (the ±2 on x added 2026-12-19; ours lacked it).
     *    ss == 1 → TEST B: a0 = (int)(float)(d * 60.0) ({0, 0x404E0000}
     *    @0x5D0EE8); hit when rx+(a0−37)/2r < x < rx+(a0−25)/2r &&
     *    ry−11 < y < ry+2. ss ∉ {0,1} → NO test (the entries just pass).
     *    Hit → moving_huapian = 1; **adjust_key = 12** (the 变阻器 key);
     *    just_obj_no = cnt; adjust_huapian = cnt; return 1.
     * 2. THE TYPE-84 SCAN (fact_two_obj, 200 × 312 — walker w = &rec+8):
     *    flag == 0 → section 3. type@+4 == 84 && xf−25 < x < xf+25
     *    (xf = rec+20) && (val − 2.0) < y < (val + 2.0) — **val =
     *    (double)rec[6] (int @rec+24) + *(double*)(rec+264)** (the
     *    cvt.d.w + add.d chain — the offsets are WALKER-relative, w =
     *    rec+8: lw/lwc1 16(w), 256(w); AUDIT 2026-12-18 corrected the
     *    8gD reading "float@rec+16 + double@rec+256"); K = 2.0 (the double at 0x5CE1C0, the SAME
     *    constant as mouseMove's threshold; fixed 2026-12-19, it used to
     *    say 22.523, the neighbouring double at 0x5CE1B8). Hit → moving_yemian = 1;
     *    adjust_key = 84; just_obj_no = adjust_yemian = cnt; return 1.
     *    (Corrected 2026-12-19: there is NO counter quirk. The miss
     *    branch at 0x53106C has cnt++ in its delay slot, which always
     *    runs, and the hit path undoes it at 0x531074. Ours used to skip
     *    the increment there, so the reported index could lag.)
     * 3. THE TYPE-85 SCAN: K = 4.0 ({0, 0x40100000} @0x5CFF70); **the
     *    ASYMMETRIC x-box: xf−11 < x < xf−2** (the quirk — 84's is the
     *    symmetric ±25); same val formula, (val−4) < y < (val+4). Hit →
     *    moving_yemian = 1; adjust_key = 85; the indices = cnt; return 1.
     *    (All misses increment here — the clean loop.)
     * 4. THE TYPE-91 SCAN (线圈与磁铁): x-box **xf−16 < x < xf+4**;
     *    **val91 = (double)rec[6] (int @rec+24) − *(double*)(rec+256)**
     *    (the SUBTRACTION — walker-relative 16(w)/248(w), AUDIT
     *    2026-12-18; 8gD read rec+16/rec+248); hit when val91 < y && y <
     *    rec[6]−22. Hit →
     *    moving_citie = 1; **adjust_citie_y = y**; adjust_key = 91; just_obj_no
     *    = adjust_citie = cnt; return 1. (0x531200 → 0x531180 is the
     *    same delay-slot cnt++, not a skipped increment.)
     *    Source shape (2026-12-19, sections 2-4): plain for loops over
     *    cnt with the record indexed as fact_two_obj + cnt * 78; the
     *    index stores are written adjust_* first (GCC emits just_obj_no
     *    first). Remaining diff: register allocation.
     * 5. THE TAIL (@0x531240): creat_key != −1 → **return
     *    find_obj_to_move(x, y)** (the 3836-B stub). creat_key == −1 →
     *    **do_creat_dianxian(x, y)** (the 5936-B stub): ret == 1 →
     *    return 1; ret == 2 → need_redo = 1; creat_key = 0; return 1
     *    (corrected 2026-12-18: the delay-slot li t1,1 overrides the
     *    prologue's t1 = 50); ret == −1 → THE WIRE-CLEANUP: creat_key = 0;
     *    dianxian_lian1 = 0; **dianxian[just_obj_no].+816 = 0** (the
     *    delay-slot store — BEFORE auto_make_dotxy, whose a0 =
     *    just_obj_no setup is DEAD); qt2Resize(m_original, 0, 0); redraw();
     *    NK2MessageBox::message("", GB('已超过最大节点数，电线创建无效'
     *    @0x5D1138), the [gp-29988] = QString() button args (the skeleton's
     *    QString() precedent), 0, 0); → find_obj_to_move(x, y). ret
     *    other → find_obj_to_move.
     * GATE SAFETY: event-driven. */
    int ss = show_sign;
    /* --- SECTION 1: the hdbzq scan (the show_sign branch) --- */
    {
        int* w = (int*)((char*)fact_hdbzq + 12);   /* the flag walker */
        int cnt = 0;
        while (cnt < 50) {
            if (*w == 0)
                break;                         /* → section 2 */
            if (ss == 0) {
                int a0 = (int)(float)(*(double*)((char*)w + 28) * 93.0);   /* rec+40 */
                int rx = *(int*)((char*)w - 8);         /* rec+4 */
                /* the x window is 2 px wider on each side than for
                 * show_sign 1 (0x530e5c/0x530e78) */
                if (rx + (a0 - 53) / 2 - 2 < x && x < rx + 2 + (a0 - 39) / 2 &&
                    *(int*)((char*)w - 4) - 17 < y &&   /* rec+8 */
                    y < *(int*)((char*)w - 4) - 2) {
                    moving_huapian = 1;
                    adjust_key = 12;            /* the 变阻器 key */
                    adjust_huapian = cnt;
                    just_obj_no = cnt;
                    return 1;
                }
            } else if (ss == 1) {
                int a0 = (int)(float)(*(double*)((char*)w + 28) * 60.0);
                int rx = *(int*)((char*)w - 8);
                if (rx + (a0 - 37) / 2 < x && x < rx + (a0 - 25) / 2 &&
                    *(int*)((char*)w - 4) - 11 < y &&
                    y < *(int*)((char*)w - 4) + 2) {
                    moving_huapian = 1;
                    adjust_key = 12;
                    adjust_huapian = cnt;
                    just_obj_no = cnt;
                    return 1;
                }
            }
            cnt++;
            w = (int*)((char*)w + 224);   /* AUDIT: a BYTE stride (addiu v1,v1,224) */
        }
    }
    /* --- SECTION 2: the type-84 scan --- */
    {
        int cnt;
        for (cnt = 0; cnt < 200; cnt++) {
            int* rec = FTO_I + cnt * 78;
            if (rec[2] == 0)                    /* +8, the flag */
                break;
            if (rec[1] == 84 && rec[5] - 25 < x && x < rec[5] + 25) {
                double val = (double)rec[6] + *(double*)((char*)rec + 264);
                if (val - 2.0 < (double)y && (double)y < val + 2.0) {
                    moving_yemian = 1;
                    adjust_key = 84;
                    adjust_yemian = cnt;
                    just_obj_no = cnt;
                    return 1;
                }
            }
        }
    }
    {
        int cnt;
        for (cnt = 0; cnt < 200; cnt++) {
            int* rec = FTO_I + cnt * 78;
            if (rec[2] == 0)
                break;
            if (rec[1] == 85 && rec[5] - 11 < x && x < rec[5] - 2) {   /* the quirk box */
                double val = (double)rec[6] + *(double*)((char*)rec + 264);
                if (val - 4.0 < (double)y && (double)y < val + 4.0) {
                    moving_yemian = 1;
                    adjust_key = 85;
                    adjust_yemian = cnt;
                    just_obj_no = cnt;
                    return 1;
                }
            }
        }
    }
    {
        int cnt;
        for (cnt = 0; cnt < 200; cnt++) {
            int* rec = FTO_I + cnt * 78;
            if (rec[2] == 0)
                break;
            if (rec[1] == 91 && rec[5] - 16 < x && x < rec[5] + 4 &&
                (double)rec[6] - *(double*)((char*)rec + 256) < (double)y &&
                y < rec[6] - 22) {
                moving_citie = 1;
                adjust_citie_y = y;
                adjust_key = 91;
                adjust_citie = cnt;
                just_obj_no = cnt;
                return 1;
            }
        }
    }
    if (creat_key != -1)
        return find_obj_to_move(x, y);
    int ret = do_creat_dianxian(x, y);
    /* objdump (2026-12-18): both paths return t1 = 1, set by the
     * delay-slot li t1,1 @0x5312c0 / @0x53144c (the old reading kept
     * the prologue's t1 = 50), and ret == 2 also clears creat_key
     * (sw zero,0(s3) @0x531444). */
    if (ret == 1)
        return 1;
    if (ret == 2) {
        need_redo = 1;
        creat_key = 0;
        return 1;
    }
    if (ret == -1) {
        /* THE WIRE-CLEANUP: */
        creat_key = 0;
        int j = just_obj_no;
        dianxian_lian1 = 0;
        *(int*)((char*)dianxian + j * 848 + 816) = 0;  /* the delay-slot store */
        auto_make_dotxy();                      /* (the a0 setup DEAD) */
        qt2Resize(m_original, 0, 0);
        redraw();
        NK2MessageBox::message("", GB(GBK_MAXNODE_MSG),
                               QString(), 0, 0);   /* QString("") + the null ref */
    }
    return find_obj_to_move(x, y);
}

/* fact_two_obj records with the palette (+40) declared as three arrays
 * of (dx, dy) pairs: the first terminals at +40, the second at +104 and
 * the half-sizes of the hit box at +168, each indexed by flag - 1. The
 * vendor indexes them that way in the hit tests: a pair's address is
 * folded to (i * 39 + k) * 8 + 40, + 104 or + 168. */
struct FtoObjPt {
    int name;           /* +0  (FtoObj::name, a QString) */
    int type;           /* +4 */
    int flag;           /* +8 */
    int show;           /* +12 */
    int w16;            /* +16 */
    int x, y;           /* +20/+24 */
    int jd[3];          /* +28/+32/+36 */
    int pt1[8][2];      /* +40  = FtoObj::pal[0..15] */
    int pt2[8][2];      /* +104 = FtoObj::pal[16..31] */
    int pt3[8][2];      /* +168 = FtoObj::pal[32..47] */
    int rest[20];       /* +232..+308 */
};
#define FPT(i) ((*(FtoObjPt (*)[200])fact_two_obj)[i])

/* One dianxian wire record (848 B). */
struct DxRec {
    int name;           /* +0 */
    int w4;             /* +4 */
    int end1, end2;     /* +8/+12 the terminal ids */
    int pt[100][2];     /* +16 the bend points */
    int cnt;            /* +816 the bend point count */
    int mode;           /* +820 */
    int w824;           /* +824 */
    int rest[5];        /* +828..+844 */
};
#define DXS(n) ((*(DxRec (*)[500])dianxian)[n])

/* The distance between (ax, ay) and (bx, by). */
#define FOTM_DIST(ax, ay, bx, by) \
    sqrt((double)((ax) - (bx)) * (double)((ax) - (bx)) \
         + (double)((ay) - (by)) * (double)((ay) - (by)))

int VLECanvasView::find_obj_to_move(int x, int y)
{
    /* @0x5244E4 (3836 B): find what a click at (x, y) grabs, in this
     * order, and set up the drag. Returns 1 on a hit; otherwise sets
     * adjust_key = 0 and returns 0.
     *
     * 1. A bend point of a wire in mode 1 or 4 (a 17 x 17 box):
     *    adjust_dianxian_no = the wire, just_obj_no = the point,
     *    adjust_key = -1, adjust_dianxian_key = 1, moving = 1.
     * 2. A wire segment in mode 1 or 4: the click is on the segment
     *    from a to b when |(int)|ab| - (|pa| + |pb|)| <= 1.0. A wire
     *    without bend points is the segment between its two terminals
     *    (find_dianxian_xy). A mode-1 wire with bend points is
     *    terminal 1 to the first point, terminal 2 to the last point,
     *    then point j to j + 1. (A mode-4 wire with bend points has no
     *    segment test.) adjust_dianxian_key = 1, adjust_dianxian_no =
     *    the wire, adjust_key = -1; moving is not set.
     * 3. A note (zhu_shi_s) box: adjust_key = 1000.
     * 4. fact_two_obj, only while the leading records have flag 93..95
     *    (the scan stops at the first other record, so in practice it
     *    tests nothing; the box half-sizes are then read far outside
     *    the record. Vendor quirk, kept.)
     * 5. 06_3abiao (adjust_key 51) and 6. 3_15vbiao (41): the box
     *    (x0 - 30, x0 + 27) x (y0 - 30, y0 + 27).
     * 7. hdbzq (12): +-48 x +-19.  8. dcjdq (81): +-21 x +-14.
     * 9. ddszkg (71): +-26 x +-17; ddszkg_station = 0 if y < y0 - 10,
     *    else 1 if x < x0, else 2.
     * 10. fact_two_obj, stopping at the first record with flag 91 or
     *    92, and 11. fact_two_obj, all records: the box (x0, y0) +-
     *    pt3[flag - 1]; adjust_key = the record's type.
     * 12. A picture: its image's width and height around (x0, y0);
     *    adjust_key = 4000.
     * Steps 3-12 set just_obj_no = the record, d_x/d_y = the click
     * relative to the origin, moving = 1 and old_x/old_y = (x, y). All
     * lists end at the first record whose in-use field is 0. */
    int i, j;
    int x1, y1, x2, y2;
    double d1, d2, d3;

    for (i = 0; i < 500; i++) {
        if (DXS(i).mode == 0)
            break;
        if (DXS(i).mode == 1 || DXS(i).mode == 4) {
            for (j = 0; j < DXS(i).cnt; j++) {
                if (x > DXS(i).pt[j][0] - 9 && x < DXS(i).pt[j][0] + 9
                    && y > DXS(i).pt[j][1] - 9 && y < DXS(i).pt[j][1] + 9) {
                    adjust_dianxian_no = i;
                    moving = 1;
                    adjust_key = -1;
                    just_obj_no = j;
                    adjust_dianxian_key = 1;
                    return 1;
                }
            }
        }
    }

    for (i = 0; i < 500; i++) {
        if (DXS(i).mode == 0)
            break;
        if (DXS(i).mode == 1 || DXS(i).mode == 4) {
            if (DXS(i).cnt == 0) {
                find_dianxian_xy(i, 1);
                x1 = dianxian_x;
                y1 = dianxian_y;
                find_dianxian_xy(i, 2);
                x2 = dianxian_x;
                y2 = dianxian_y;
                d1 = FOTM_DIST(x1, y1, x2, y2);
                d2 = FOTM_DIST(x, y, x1, y1);
                d3 = FOTM_DIST(x, y, x2, y2);
                if (fabs((int)d1 - (d2 + d3)) <= 1.0) {
                    adjust_dianxian_key = 1;
                    adjust_dianxian_no = i;
                    adjust_key = -1;
                    return 1;
                }
            } else if (DXS(i).mode == 1) {
                find_dianxian_xy(i, 1);
                x1 = dianxian_x;
                y1 = dianxian_y;
                x2 = DXS(i).pt[0][0];
                y2 = DXS(i).pt[0][1];
                d1 = FOTM_DIST(x1, y1, x2, y2);
                d2 = FOTM_DIST(x, y, x1, y1);
                d3 = FOTM_DIST(x, y, x2, y2);
                if (fabs((int)d1 - (d2 + d3)) <= 1.0) {
                    adjust_dianxian_key = 1;
                    adjust_dianxian_no = i;
                    adjust_key = -1;
                    return 1;
                }
                find_dianxian_xy(i, 2);
                x1 = dianxian_x;
                y1 = dianxian_y;
                x2 = DXS(i).pt[DXS(i).cnt - 1][0];
                y2 = DXS(i).pt[DXS(i).cnt - 1][1];
                d1 = FOTM_DIST(x1, y1, x2, y2);
                d2 = FOTM_DIST(x, y, x1, y1);
                d3 = FOTM_DIST(x, y, x2, y2);
                if (fabs((int)d1 - (d2 + d3)) <= 1.0) {
                    adjust_dianxian_key = 1;
                    adjust_dianxian_no = i;
                    adjust_key = -1;
                    return 1;
                }
                for (j = 0; j < 100; j++) {
                    if (j >= DXS(i).cnt - 1)
                        break;
                    x1 = DXS(i).pt[j][0];
                    y1 = DXS(i).pt[j][1];
                    x2 = DXS(i).pt[j + 1][0];
                    y2 = DXS(i).pt[j + 1][1];
                    d1 = FOTM_DIST(x1, y1, x2, y2);
                    d2 = FOTM_DIST(x, y, x1, y1);
                    d3 = FOTM_DIST(x, y, x2, y2);
                    if (fabs((int)d1 - (d2 + d3)) <= 1.0) {
                        adjust_dianxian_key = 1;
                        adjust_dianxian_no = i;
                        adjust_key = -1;
                        return 1;
                    }
                }
            }
        }
    }

    for (i = 0; i < 100; i++) {
        if (ZSS(i).flag == 0)
            break;
        if (x > ZSS(i).x && x < ZSS(i).x + ZSS(i).w12
            && y > ZSS(i).y && y < ZSS(i).y + ZSS(i).w16) {
            adjust_key = 1000;
            just_obj_no = i;
            d_x = x - ZSS(i).x;
            d_y = y - ZSS(i).y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (FPT(i).flag == 0)
            break;
        if (FPT(i).flag != 93 && FPT(i).flag != 94 && FPT(i).flag != 95)
            break;
        if (x > FPT(i).x - FPT(i).pt3[FPT(i).flag - 1][0]
            && x < FPT(i).x + FPT(i).pt3[FPT(i).flag - 1][0]
            && y > FPT(i).y - FPT(i).pt3[FPT(i).flag - 1][1]
            && y < FPT(i).y + FPT(i).pt3[FPT(i).flag - 1][1]) {
            adjust_key = FPT(i).type;
            just_obj_no = i;
            d_x = x - FPT(i).x;
            d_y = y - FPT(i).y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (fact_06_3abiao[i * 36 + 8] == 0)
            break;
        if (x > fact_06_3abiao[i * 36 + 1] - 30
            && x < fact_06_3abiao[i * 36 + 1] + 27
            && y > fact_06_3abiao[i * 36 + 2] - 30
            && y < fact_06_3abiao[i * 36 + 2] + 27) {
            adjust_key = 51;
            just_obj_no = i;
            d_x = x - fact_06_3abiao[i * 36 + 1];
            d_y = y - fact_06_3abiao[i * 36 + 2];
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (fact_3_15vbiao[i * 36 + 8] == 0)
            break;
        if (x > fact_3_15vbiao[i * 36 + 1] - 30
            && x < fact_3_15vbiao[i * 36 + 1] + 27
            && y > fact_3_15vbiao[i * 36 + 2] - 30
            && y < fact_3_15vbiao[i * 36 + 2] + 27) {
            adjust_key = 41;
            just_obj_no = i;
            d_x = x - fact_3_15vbiao[i * 36 + 1];
            d_y = y - fact_3_15vbiao[i * 36 + 2];
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 50; i++) {
        if (fact_hdbzq[i * 56 + 3] == 0)
            break;
        if (x > fact_hdbzq[i * 56 + 1] - 48 && x < fact_hdbzq[i * 56 + 1] + 48
            && y > fact_hdbzq[i * 56 + 2] - 19
            && y < fact_hdbzq[i * 56 + 2] + 19) {
            adjust_key = 12;
            just_obj_no = i;
            d_x = x - fact_hdbzq[i * 56 + 1];
            d_y = y - fact_hdbzq[i * 56 + 2];
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 50; i++) {
        if (fact_dcjdq[i * 34 + 3] == 0)
            break;
        if (x > fact_dcjdq[i * 34 + 1] - 21 && x < fact_dcjdq[i * 34 + 1] + 21
            && y > fact_dcjdq[i * 34 + 2] - 14
            && y < fact_dcjdq[i * 34 + 2] + 14) {
            adjust_key = 81;
            just_obj_no = i;
            d_x = x - fact_dcjdq[i * 34 + 1];
            d_y = y - fact_dcjdq[i * 34 + 2];
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 50; i++) {
        if (fact_ddszkg[i * 26 + 3] == 0)
            break;
        if (x > fact_ddszkg[i * 26 + 1] - 26 && x < fact_ddszkg[i * 26 + 1] + 26
            && y > fact_ddszkg[i * 26 + 2] - 17
            && y < fact_ddszkg[i * 26 + 2] + 17) {
            adjust_key = 71;
            just_obj_no = i;
            d_x = x - fact_ddszkg[i * 26 + 1];
            d_y = y - fact_ddszkg[i * 26 + 2];
            old_x = x;
            old_y = y;
            moving = 1;
            if (y < fact_ddszkg[i * 26 + 2] - 10)
                ddszkg_station = 0;
            else if (x < fact_ddszkg[i * 26 + 1])
                ddszkg_station = 1;
            else
                ddszkg_station = 2;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (FPT(i).flag == 0)
            break;
        if (FPT(i).flag == 91 || FPT(i).flag == 92)
            break;
        if (x > FPT(i).x - FPT(i).pt3[FPT(i).flag - 1][0]
            && x < FPT(i).x + FPT(i).pt3[FPT(i).flag - 1][0]
            && y > FPT(i).y - FPT(i).pt3[FPT(i).flag - 1][1]
            && y < FPT(i).y + FPT(i).pt3[FPT(i).flag - 1][1]) {
            adjust_key = FPT(i).type;
            just_obj_no = i;
            d_x = x - FPT(i).x;
            d_y = y - FPT(i).y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (FPT(i).flag == 0)
            break;
        if (x > FPT(i).x - FPT(i).pt3[FPT(i).flag - 1][0]
            && x < FPT(i).x + FPT(i).pt3[FPT(i).flag - 1][0]
            && y > FPT(i).y - FPT(i).pt3[FPT(i).flag - 1][1]
            && y < FPT(i).y + FPT(i).pt3[FPT(i).flag - 1][1]) {
            adjust_key = FPT(i).type;
            just_obj_no = i;
            d_x = x - FPT(i).x;
            d_y = y - FPT(i).y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    for (i = 0; i < 200; i++) {
        if (PIC(i).flag == 0)
            break;
        if (x > PIC(i).x - PIC(i).img->width() / 2
            && x < PIC(i).x + PIC(i).img->width() / 2
            && y > PIC(i).y - PIC(i).img->height() / 2
            && y < PIC(i).y + PIC(i).img->height() / 2) {
            adjust_key = 4000;
            just_obj_no = i;
            d_x = x - PIC(i).x;
            d_y = y - PIC(i).y;
            moving = 1;
            old_x = x;
            old_y = y;
            return 1;
        }
    }

    adjust_key = 0;
    return 0;
}

#undef FOTM_DIST

/* The terminal scans below (find_dianxian_xy, do_creat_dianxian) are
 * written out inline, as in the vendor. */
extern int fact_dcjdq[];   /* defined below */


/* find_dianxian_xy: look up the terminal whose id is ID and set x, y to
 * its position (origin + offset), then go to DONE. Falls through to
 * DONE when no terminal has that id. fact_two_obj uses its last pair
 * (k = flag - 1, no show_sign shift). */
#define FDX_SCAN(ID, DONE) \
    for (i = 0; i < 200; i++) { \
        if (FPT(i).flag == 0) \
            break; \
        if ((ID) == FPT(i).jd[0]) { \
            x = FPT(i).x + FPT(i).pt1[FPT(i).flag - 1][0]; \
            y = FPT(i).y + FPT(i).pt1[FPT(i).flag - 1][1]; \
            goto DONE; \
        } \
        if ((ID) == FPT(i).jd[1]) { \
            x = FPT(i).x + FPT(i).pt2[FPT(i).flag - 1][0]; \
            y = FPT(i).y + FPT(i).pt2[FPT(i).flag - 1][1]; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 50; i++) {              /* 104 B */ \
        if (fact_ddszkg[i * 26 + 3] == 0) \
            break; \
        if ((ID) == fact_ddszkg[i * 26 + 6]) { \
            x = ((int (*)[26])fact_ddszkg)[i][1] + ((int (*)[26])fact_ddszkg)[i][7]; \
            y = ((int (*)[26])fact_ddszkg)[i][2] + ((int (*)[26])fact_ddszkg)[i][8]; \
            goto DONE; \
        } \
        if ((ID) == fact_ddszkg[i * 26 + 9]) { \
            x = ((int (*)[26])fact_ddszkg)[i][1] + ((int (*)[26])fact_ddszkg)[i][10]; \
            y = ((int (*)[26])fact_ddszkg)[i][2] + ((int (*)[26])fact_ddszkg)[i][11]; \
            goto DONE; \
        } \
        if ((ID) == fact_ddszkg[i * 26 + 14]) { \
            x = ((int (*)[26])fact_ddszkg)[i][1] + ((int (*)[26])fact_ddszkg)[i][15]; \
            y = ((int (*)[26])fact_ddszkg)[i][2] + ((int (*)[26])fact_ddszkg)[i][16]; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 50; i++) {              /* 136 B */ \
        if (fact_dcjdq[i * 34 + 3] == 0) \
            break; \
        if ((ID) == fact_dcjdq[i * 34 + 10]) { \
            x = ((int (*)[34])fact_dcjdq)[i][1] + ((int (*)[34])fact_dcjdq)[i][11]; \
            y = ((int (*)[34])fact_dcjdq)[i][2] + ((int (*)[34])fact_dcjdq)[i][12]; \
            goto DONE; \
        } \
        if ((ID) == fact_dcjdq[i * 34 + 13]) { \
            x = ((int (*)[34])fact_dcjdq)[i][1] + ((int (*)[34])fact_dcjdq)[i][14]; \
            y = ((int (*)[34])fact_dcjdq)[i][2] + ((int (*)[34])fact_dcjdq)[i][15]; \
            goto DONE; \
        } \
        if ((ID) == fact_dcjdq[i * 34 + 17]) { \
            x = ((int (*)[34])fact_dcjdq)[i][1] + ((int (*)[34])fact_dcjdq)[i][18]; \
            y = ((int (*)[34])fact_dcjdq)[i][2] + ((int (*)[34])fact_dcjdq)[i][19]; \
            goto DONE; \
        } \
        if ((ID) == fact_dcjdq[i * 34 + 20]) { \
            x = ((int (*)[34])fact_dcjdq)[i][1] + ((int (*)[34])fact_dcjdq)[i][21]; \
            y = ((int (*)[34])fact_dcjdq)[i][2] + ((int (*)[34])fact_dcjdq)[i][22]; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 50; i++) {              /* 224 B */ \
        if (fact_hdbzq[i * 56 + 3] == 0) \
            break; \
        if ((ID) == fact_hdbzq[i * 56 + 24]) { \
            x = ((int (*)[56])fact_hdbzq)[i][1] + ((int (*)[56])fact_hdbzq)[i][25]; \
            y = ((int (*)[56])fact_hdbzq)[i][2] + ((int (*)[56])fact_hdbzq)[i][26]; \
            goto DONE; \
        } \
        if ((ID) == fact_hdbzq[i * 56 + 31]) { \
            x = ((int (*)[56])fact_hdbzq)[i][1] + ((int (*)[56])fact_hdbzq)[i][29]; \
            y = ((int (*)[56])fact_hdbzq)[i][2] + ((int (*)[56])fact_hdbzq)[i][30]; \
            goto DONE; \
        } \
        if ((ID) == fact_hdbzq[i * 56 + 32]) { \
            x = ((int (*)[56])fact_hdbzq)[i][1] + ((int (*)[56])fact_hdbzq)[i][33]; \
            y = ((int (*)[56])fact_hdbzq)[i][2] + ((int (*)[56])fact_hdbzq)[i][34]; \
            goto DONE; \
        } \
        if ((ID) == fact_hdbzq[i * 56 + 39]) { \
            x = ((int (*)[56])fact_hdbzq)[i][1] + ((int (*)[56])fact_hdbzq)[i][37]; \
            y = ((int (*)[56])fact_hdbzq)[i][2] + ((int (*)[56])fact_hdbzq)[i][38]; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 200; i++) {             /* 144 B */ \
        if (fact_3_15vbiao[i * 36 + 8] == 0) \
            break; \
        if ((ID) == fact_3_15vbiao[i * 36 + 10]) { \
            x = ((int (*)[36])fact_3_15vbiao)[i][1] + ((int (*)[36])fact_3_15vbiao)[i][11]; \
            y = ((int (*)[36])fact_3_15vbiao)[i][2] + ((int (*)[36])fact_3_15vbiao)[i][12]; \
            goto DONE; \
        } \
        if ((ID) == fact_3_15vbiao[i * 36 + 16]) { \
            x = ((int (*)[36])fact_3_15vbiao)[i][1] + ((int (*)[36])fact_3_15vbiao)[i][17]; \
            y = ((int (*)[36])fact_3_15vbiao)[i][2] + ((int (*)[36])fact_3_15vbiao)[i][18]; \
            goto DONE; \
        } \
        if ((ID) == fact_3_15vbiao[i * 36 + 19]) { \
            x = ((int (*)[36])fact_3_15vbiao)[i][1] + ((int (*)[36])fact_3_15vbiao)[i][20]; \
            y = ((int (*)[36])fact_3_15vbiao)[i][2] + ((int (*)[36])fact_3_15vbiao)[i][21]; \
            goto DONE; \
        } \
    } \
    for (i = 0; i < 200; i++) {             /* 144 B */ \
        if (fact_06_3abiao[i * 36 + 8] == 0) \
            break; \
        if ((ID) == fact_06_3abiao[i * 36 + 10]) { \
            x = ((int (*)[36])fact_06_3abiao)[i][1] + ((int (*)[36])fact_06_3abiao)[i][11]; \
            y = ((int (*)[36])fact_06_3abiao)[i][2] + ((int (*)[36])fact_06_3abiao)[i][12]; \
            goto DONE; \
        } \
        if ((ID) == fact_06_3abiao[i * 36 + 16]) { \
            x = ((int (*)[36])fact_06_3abiao)[i][1] + ((int (*)[36])fact_06_3abiao)[i][17]; \
            y = ((int (*)[36])fact_06_3abiao)[i][2] + ((int (*)[36])fact_06_3abiao)[i][18]; \
            goto DONE; \
        } \
        if ((ID) == fact_06_3abiao[i * 36 + 19]) { \
            x = ((int (*)[36])fact_06_3abiao)[i][1] + ((int (*)[36])fact_06_3abiao)[i][20]; \
            y = ((int (*)[36])fact_06_3abiao)[i][2] + ((int (*)[36])fact_06_3abiao)[i][21]; \
            goto DONE; \
        } \
    }

void VLECanvasView::find_dianxian_xy(int n, int end)
{
    /* @0x5237D8 (3216 B): set dianxian_x/dianxian_y to the position of
     * wire n's first (end == 1, id at +8) or second (end == 2, id at
     * +12) terminal. find_obj_to_move uses it to hit-test wires. Any
     * other end returns without storing.
     *
     * Vendor quirk, kept: x and y are not initialised. When no terminal
     * has the id, the stores write whatever the registers hold; in the
     * vendor build that is the wire record's address and the last
     * scan's index. */
    int i, x, y;
    if (end == 1) {
        FDX_SCAN((*(int (*)[500][212])dianxian)[n][2], done1)
    done1:
        dianxian_x = x;
        dianxian_y = y;
    } else if (end == 2) {
        FDX_SCAN((*(int (*)[500][212])dianxian)[n][3], done2)
    done2:
        dianxian_x = x;
        dianxian_y = y;
    }
}

#undef FDX_SCAN

/* The no-free-wire message (the Phase B exhaustion path — @0x5D111C,
 * 25 B — the ASCII '!' tail \x21, NOT the fullwidth ！): */
#define GBK_DAOXIAN_QUANYONG \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xbc\xcf\xdf" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\x21" \
    /* 实验室中的导线已经用完了! @0x5D111C */

/* A click within 5 px of terminal (px, py), strict on both sides. */
#define DCD_HIT(px, py) \
    (x > (px) - 6 && x < (px) + 6 && y > (py) - 6 && y < (py) + 6)

/* Phase A: the click hit terminal ID; it becomes the wire's second end.
 * A different terminal from the first end completes the wire. */
#define DCD_END2(ID) \
    { \
        DX_END2(just_obj_no) = (ID); \
        if (DX_END1(just_obj_no) != DX_END2(just_obj_no)) { \
            do_found_lian2(); \
            return 2; \
        } \
        return 1; \
    }

/* Phase B: the click hit terminal ID; it becomes the new wire's first
 * end. */
#define DCD_END1(ID) \
    { \
        DX_END1(just_obj_no) = (ID); \
        do_found_lian1(x, y); \
        return 1; \
    }

/* The terminal scans, written out once per phase as in the vendor.
 * Each array is a list ended by the first record whose in-use field is
 * 0. fact_two_obj: the in-use field (+8) also selects the terminal
 * pair: k = flag - 1, plus 1 in symbol mode (show_sign); the pairs are
 * at +40 + 8k (id +28) and +104 + 8k (id +32), relative to the origin
 * (+20, +24). The other arrays have fixed terminal offsets relative to
 * their origin (+4, +8). */
#define DCD_SCAN(HIT) \
    for (i = 0; i < 200; i++) { \
        if (FPT(i).flag == 0) \
            break; \
        k = FPT(i).flag - 1 + ss; \
        if (DCD_HIT(FPT(i).x + FPT(i).pt1[k][0], \
                    FPT(i).y + FPT(i).pt1[k][1])) \
            HIT(FPT(i).jd[0]) \
        if (DCD_HIT(FPT(i).x + FPT(i).pt2[k][0], \
                    FPT(i).y + FPT(i).pt2[k][1])) \
            HIT(FPT(i).jd[1]) \
    } \
    for (i = 0; i < 50; i++) {              /* 104 B */ \
        if (fact_ddszkg[i * 26 + 3] == 0) \
            break; \
        if (DCD_HIT(fact_ddszkg[i * 26 + 1] + fact_ddszkg[i * 26 + 7], \
                    fact_ddszkg[i * 26 + 2] + fact_ddszkg[i * 26 + 8])) \
            HIT(fact_ddszkg[i * 26 + 6]) \
        if (DCD_HIT(fact_ddszkg[i * 26 + 1] + fact_ddszkg[i * 26 + 10], \
                    fact_ddszkg[i * 26 + 2] + fact_ddszkg[i * 26 + 11])) \
            HIT(fact_ddszkg[i * 26 + 9]) \
        if (DCD_HIT(fact_ddszkg[i * 26 + 1] + fact_ddszkg[i * 26 + 15], \
                    fact_ddszkg[i * 26 + 2] + fact_ddszkg[i * 26 + 16])) \
            HIT(fact_ddszkg[i * 26 + 14]) \
    } \
    for (i = 0; i < 50; i++) {              /* 136 B */ \
        if (fact_dcjdq[i * 34 + 3] == 0) \
            break; \
        if (DCD_HIT(fact_dcjdq[i * 34 + 1] + fact_dcjdq[i * 34 + 11], \
                    fact_dcjdq[i * 34 + 2] + fact_dcjdq[i * 34 + 12])) \
            HIT(fact_dcjdq[i * 34 + 10]) \
        if (DCD_HIT(fact_dcjdq[i * 34 + 1] + fact_dcjdq[i * 34 + 14], \
                    fact_dcjdq[i * 34 + 2] + fact_dcjdq[i * 34 + 15])) \
            HIT(fact_dcjdq[i * 34 + 13]) \
        if (DCD_HIT(fact_dcjdq[i * 34 + 1] + fact_dcjdq[i * 34 + 18], \
                    fact_dcjdq[i * 34 + 2] + fact_dcjdq[i * 34 + 19])) \
            HIT(fact_dcjdq[i * 34 + 17]) \
        if (DCD_HIT(fact_dcjdq[i * 34 + 1] + fact_dcjdq[i * 34 + 21], \
                    fact_dcjdq[i * 34 + 2] + fact_dcjdq[i * 34 + 22])) \
            HIT(fact_dcjdq[i * 34 + 20]) \
    } \
    for (i = 0; i < 50; i++) {              /* 224 B */ \
        if (fact_hdbzq[i * 56 + 3] == 0) \
            break; \
        if (DCD_HIT(fact_hdbzq[i * 56 + 1] + fact_hdbzq[i * 56 + 25], \
                    fact_hdbzq[i * 56 + 2] + fact_hdbzq[i * 56 + 26])) \
            HIT(fact_hdbzq[i * 56 + 24]) \
        if (DCD_HIT(fact_hdbzq[i * 56 + 1] + fact_hdbzq[i * 56 + 29], \
                    fact_hdbzq[i * 56 + 2] + fact_hdbzq[i * 56 + 30])) \
            HIT(fact_hdbzq[i * 56 + 31]) \
        if (DCD_HIT(fact_hdbzq[i * 56 + 1] + fact_hdbzq[i * 56 + 33], \
                    fact_hdbzq[i * 56 + 2] + fact_hdbzq[i * 56 + 34])) \
            HIT(fact_hdbzq[i * 56 + 32]) \
        if (DCD_HIT(fact_hdbzq[i * 56 + 1] + fact_hdbzq[i * 56 + 37], \
                    fact_hdbzq[i * 56 + 2] + fact_hdbzq[i * 56 + 38])) \
            HIT(fact_hdbzq[i * 56 + 39]) \
    } \
    for (i = 0; i < 200; i++) {             /* 144 B */ \
        if (fact_3_15vbiao[i * 36 + 8] == 0) \
            break; \
        if (DCD_HIT(fact_3_15vbiao[i * 36 + 1] + fact_3_15vbiao[i * 36 + 11], \
                    fact_3_15vbiao[i * 36 + 2] + fact_3_15vbiao[i * 36 + 12])) \
            HIT(fact_3_15vbiao[i * 36 + 10]) \
        if (DCD_HIT(fact_3_15vbiao[i * 36 + 1] + fact_3_15vbiao[i * 36 + 17], \
                    fact_3_15vbiao[i * 36 + 2] + fact_3_15vbiao[i * 36 + 18])) \
            HIT(fact_3_15vbiao[i * 36 + 16]) \
        if (DCD_HIT(fact_3_15vbiao[i * 36 + 1] + fact_3_15vbiao[i * 36 + 20], \
                    fact_3_15vbiao[i * 36 + 2] + fact_3_15vbiao[i * 36 + 21])) \
            HIT(fact_3_15vbiao[i * 36 + 19]) \
    } \
    for (i = 0; i < 200; i++) {             /* 144 B */ \
        if (fact_06_3abiao[i * 36 + 8] == 0) \
            break; \
        if (DCD_HIT(fact_06_3abiao[i * 36 + 1] + fact_06_3abiao[i * 36 + 11], \
                    fact_06_3abiao[i * 36 + 2] + fact_06_3abiao[i * 36 + 12])) \
            HIT(fact_06_3abiao[i * 36 + 10]) \
        if (DCD_HIT(fact_06_3abiao[i * 36 + 1] + fact_06_3abiao[i * 36 + 17], \
                    fact_06_3abiao[i * 36 + 2] + fact_06_3abiao[i * 36 + 18])) \
            HIT(fact_06_3abiao[i * 36 + 16]) \
        if (DCD_HIT(fact_06_3abiao[i * 36 + 1] + fact_06_3abiao[i * 36 + 20], \
                    fact_06_3abiao[i * 36 + 2] + fact_06_3abiao[i * 36 + 21])) \
            HIT(fact_06_3abiao[i * 36 + 19]) \
    }

int VLECanvasView::do_creat_dianxian(int x, int y)
{
    /* @0x52F660 (5936 B): findObject's wire tool. Returns 1 (handled),
     * 2 (wire completed), 0 (ignored or no free wire) or -1 (too many
     * bend points; findObject shows the message).
     *
     * dianxian_lian1 == 0, starting a wire: take the first wire record
     * whose mode (+820) is 0. A free slot at index 498 or 499 counts as
     * none, as does no free slot at all (vendor limit, kept): show
     * "实验室中的导线已经用完了!" and return 0. Otherwise just_obj_no =
     * the slot; a click on a terminal sets the wire's first end (+8)
     * and do_found_lian1 starts the drag (returns 1); a click
     * elsewhere returns 0.
     *
     * dianxian_lian1 != 0, a wire in progress: a click on a terminal
     * sets the second end (+12); if it differs from the first end,
     * do_found_lian2 completes the wire (returns 2), otherwise returns
     * 1. A click elsewhere adds a bend point: with 99 or more points
     * already, the wire is abandoned (mode, lian1 and the count reset,
     * m_original emptied) and -1 is returned; otherwise the count
     * (+816) is incremented, the point stored at +16 + 8 * count and
     * do_found_lian1 continues the drag (returns 1).
     *
     * The 848-B wire record: +8/+12 the end terminal ids, +16 up to 100
     * (x, y) points, +816 the point count, +820 the mode. */
    int i, k;
    int ss = show_sign != 0;
    if (dianxian_lian1 == 0) {
        for (i = 0; i < 500; i++)
            if (DX_MODE(i) == 0)
                break;
        if (i >= 498) {
            NK2MessageBox::warning(this, QString(""),
                GB(GBK_DAOXIAN_QUANYONG),
                QString(), QString(), QString(), 0, -1);
            return 0;
        }
        just_obj_no = i;
        DCD_SCAN(DCD_END1)
        return 0;
    }
    DCD_SCAN(DCD_END2)
    k = ((int (*)[212])dianxian)[just_obj_no][204];
    if (k >= 99) {
        DX_MODE(just_obj_no) = 0;
        dianxian_lian1 = 0;
        ((int (*)[212])dianxian)[just_obj_no][204] = 0;
        qt2Resize(m_original, 0, 0);
        return -1;
    }
    ((int (*)[212])dianxian)[just_obj_no][204] = k + 1;
    ((int (*)[212])dianxian)[just_obj_no][4 + k * 2] = x;
    ((int (*)[212])dianxian)[just_obj_no][5 + k * 2] = y;
    do_found_lian1(x, y);
    return 1;
}

#undef DCD_SCAN
#undef DCD_END1
#undef DCD_END2
#undef DCD_HIT

void VLECanvasView::moveCiTie()
{
    int y = m_icoords576[3];                         /* raw588 */
    double old = FOBJ(adjust_citie).d256;
    FOBJ(adjust_citie).d256 = old - (double)(y - adjust_citie_y);
    if (FOBJ(adjust_citie).d256 > 97.5)
        FOBJ(adjust_citie).d256 = 97.0;
    else if (FOBJ(adjust_citie).d256 < 60.0)
        FOBJ(adjust_citie).d256 = 60.0;
    FOBJ(adjust_citie).d240 = -(FOBJ(adjust_citie).d256 - (double)(int)old)
                              * FOBJ(adjust_citie).d264
                              * FOBJ(adjust_citie).d272 / 200.0;
    adjust_citie_y = y;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;                            /* the delay-slot store */
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveWenDuJiYeMian()
{
    FOBJ(adjust_yemian).d264 = (double)(m_icoords576[3] - FOBJ(adjust_yemian).y);      /* +264 = raw588 - [+24] */
    if (FOBJ(adjust_yemian).d264 > 46.0)
        FOBJ(adjust_yemian).d264 = 46.0;
    else if (FOBJ(adjust_yemian).d264 < -45.0)
        FOBJ(adjust_yemian).d264 = -45.0;
    if (FOBJ(adjust_yemian).d256 < FOBJ(adjust_yemian).d264)
        FOBJ(adjust_yemian).w16 = 1;                                     /* +16 */
    else
        FOBJ(adjust_yemian).w16 = 0;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveShuiWeiJiYeMian()
{
    FOBJ(adjust_yemian).d264 = (double)(m_icoords576[3] - FOBJ(adjust_yemian).y);      /* +264 = raw588 - [+24] */
    if (FOBJ(adjust_yemian).d264 > 34.0)
        FOBJ(adjust_yemian).d264 = 34.0;
    else if (FOBJ(adjust_yemian).d264 < -19.0)
        FOBJ(adjust_yemian).d264 = -19.0;
    if (FOBJ(adjust_yemian).d256 + 1.0 < FOBJ(adjust_yemian).d264)   /* 1.0 @0x5CD3B0 (fixed 2026-12-19) */
        FOBJ(adjust_yemian).w16 = 1;                                     /* +16 */
    else
        FOBJ(adjust_yemian).w16 = 0;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveHuaPian()
{
#define HP_REC ((*(int (*)[50][56])fact_hdbzq)[adjust_huapian])   /* 224-B records */
    float f = (float)(int)(((double)(float)m_icoords576[2]
                            - ((double)(float)HP_REC[1] - 23.0)) / 46.0 * 100.0)
              / 100.0f;
    double v;
    if (f < 0.0f)
        v = 0.0;
    else if (1.0f < f)
        v = 1.0;                      /* @0x5CD3B0 (fixed 2026-12-19; was the
                                         neighbouring 0.00857 @0x5CD2B0) */
    else
        v = f;
    *(double*)&HP_REC[10] = v;        /* +40 */
#undef HP_REC
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

/* moveOther — @0x526EA4 (2140 B). The drag preview for everything that
 * has no dedicated mover (mouseMove's `moving` path). Implemented
 * 2026-12-18 (notes 16 §87); checked against the disassembly only.
 * - adjust_key == -1 (a wire point is being dragged): the point's y,
 *   and its x only when adjust_dianxian_key == 1 (vendor quirk: the y
 *   is stored unconditionally), then redraw().
 * - Otherwise: back up the screen, and draw two cyan, unfilled
 *   rectangles (the old and the new position) on it:
 *   - types 12/41/51/71/81: a fixed half-size per type;
 *   - 1000 (a note): the note's +12/+16 width/height, from the corner;
 *   - 4000 (a picture): the image's half width/height, centred;
 *   - the generic types (1, 2, 4..8, 13, 14, 21..25, 52..55, 61, 62,
 *     82..85, 91..95): the half-size pair from the record's palette,
 *     selected by its +8 state (pal[30 + 2*state], pal[31 + 2*state]).
 *   Then old_x/old_y take the new position. Any other type (3, 9..11,
 *   ...) draws nothing and leaves old_x/old_y alone.
 * - Then end the painter and repaint the whole widget. */
void VLECanvasView::moveOther()
{
    if (adjust_key == -1) {
        if (adjust_dianxian_key == 1)
            dianxian[adjust_dianxian_no * 212 + just_obj_no * 2 + 4] =
                m_icoords576[2];
        dianxian[adjust_dianxian_no * 212 + just_obj_no * 2 + 5] =
            m_icoords576[3];
        redraw();
        return;
    }
    m_back = m_screen;
    VLPainter painter(&m_screen);
    QColor c(0, 255, 255);   /* cyan; the inline ctor is just setRgb */
    painter.setPen(c);
    painter.setBrush(Qt::NoBrush);
    switch (adjust_key) {
    case 1: case 2:
    case 4: case 5: case 6: case 7: case 8:
    case 13: case 14:
    case 21: case 22: case 23: case 24: case 25:
    case 52: case 53: case 54: case 55:
    case 61: case 62:
    case 82: case 83: case 84: case 85:
    case 91: case 92: case 93: case 94: case 95:
    {
        int k = FOBJ(just_obj_no).flag - 1;   /* a separate statement: the */
        painter.Rectangle(                    /* vendor keeps the -1 unfolded */
            (old_x - d_x) - FOBJ(just_obj_no).pal[32 + 2 * k],
            (old_y - d_y) - FOBJ(just_obj_no).pal[33 + 2 * k],
            (old_x - d_x) + FOBJ(just_obj_no).pal[32 + 2 * k],
            (old_y - d_y) + FOBJ(just_obj_no).pal[33 + 2 * k]);
        k = FOBJ(just_obj_no).flag - 1;
        painter.Rectangle(
            (m_icoords576[2] - d_x) - FOBJ(just_obj_no).pal[32 + 2 * k],
            (m_icoords576[3] - d_y) - FOBJ(just_obj_no).pal[33 + 2 * k],
            (m_icoords576[2] - d_x) + FOBJ(just_obj_no).pal[32 + 2 * k],
            (m_icoords576[3] - d_y) + FOBJ(just_obj_no).pal[33 + 2 * k]);
    }
        old_x = m_icoords576[2];
        old_y = m_icoords576[3];
        break;
    case 12:
        painter.Rectangle((old_x - d_x) - 48, (old_y - d_y) - 19,
                          (old_x - d_x) + 48, (old_y - d_y) + 19);
        painter.Rectangle((m_icoords576[2] - d_x) - 48, (m_icoords576[3] - d_y) - 19,
                          (m_icoords576[2] - d_x) + 48, (m_icoords576[3] - d_y) + 19);
        old_x = m_icoords576[2];
        old_y = m_icoords576[3];
        break;
    case 41: case 51:
        painter.Rectangle((old_x - d_x) - 30, (old_y - d_y) - 27,
                          (old_x - d_x) + 30, (old_y - d_y) + 27);
        painter.Rectangle((m_icoords576[2] - d_x) - 30, (m_icoords576[3] - d_y) - 27,
                          (m_icoords576[2] - d_x) + 30, (m_icoords576[3] - d_y) + 27);
        old_x = m_icoords576[2];
        old_y = m_icoords576[3];
        break;
    case 71:
        painter.Rectangle((old_x - d_x) - 26, (old_y - d_y) - 17,
                          (old_x - d_x) + 26, (old_y - d_y) + 17);
        painter.Rectangle((m_icoords576[2] - d_x) - 26, (m_icoords576[3] - d_y) - 17,
                          (m_icoords576[2] - d_x) + 26, (m_icoords576[3] - d_y) + 17);
        old_x = m_icoords576[2];
        old_y = m_icoords576[3];
        break;
    case 81:
        painter.Rectangle((old_x - d_x) - 21, (old_y - d_y) - 14,
                          (old_x - d_x) + 21, (old_y - d_y) + 14);
        painter.Rectangle((m_icoords576[2] - d_x) - 21, (m_icoords576[3] - d_y) - 14,
                          (m_icoords576[2] - d_x) + 21, (m_icoords576[3] - d_y) + 14);
        old_x = m_icoords576[2];
        old_y = m_icoords576[3];
        break;
    case 1000:
        painter.Rectangle(old_x - d_x, old_y - d_y,
                          (old_x - d_x) + ZSS(just_obj_no).w12,
                          (old_y - d_y) + ZSS(just_obj_no).w16);
        painter.Rectangle(m_icoords576[2] - d_x, m_icoords576[3] - d_y,
                          (m_icoords576[2] - d_x) + ZSS(just_obj_no).w12,
                          (m_icoords576[3] - d_y) + ZSS(just_obj_no).w16);
        old_x = m_icoords576[2];
        old_y = m_icoords576[3];
        break;
    case 4000: {
        painter.Rectangle((old_x - d_x) - PIC(just_obj_no).img->width() / 2,
                          (old_y - d_y) - PIC(just_obj_no).img->height() / 2,
                          (old_x - d_x) + PIC(just_obj_no).img->width() / 2,
                          (old_y - d_y) + PIC(just_obj_no).img->height() / 2);
        painter.Rectangle((m_icoords576[2] - d_x) - PIC(just_obj_no).img->width() / 2,
                          (m_icoords576[3] - d_y) - PIC(just_obj_no).img->height() / 2,
                          (m_icoords576[2] - d_x) + PIC(just_obj_no).img->width() / 2,
                          (m_icoords576[3] - d_y) + PIC(just_obj_no).img->height() / 2);
        old_x = m_icoords576[2];
        old_y = m_icoords576[3];
        break;
    }
    default:
        break;
    }
    painter.end();
    QRect r = rect();
    repaint(0, 0, r.width(), r.height());
}

int VLECanvasView::createObject()
{
    /* @0x553f2c (1108 B): the creat_key dispatcher. The vendor compiles
     * the switch into a binary decision tree with 38 cases, each ending
     * in a create* tail call (jr t9). The default returns 0. An earlier
     * decode followed the tree without the branch delay slots, so it
     * found only 26 cases and filed the other keys as dead. That left
     * resistors, power supplies, batteries, ammeters, leads, the SPDT
     * switch, diodes, the rod, the AC generator and curves impossible to
     * create; key 1 also went to the resistance wire instead of the
     * resistor. Now IDENTICAL. Notes 16 §91. */
    switch (creat_key) {
    case E_KEY_1:     return createDianZhu();
    case E_KEY_2:     return createDianYuan();
    case E_KEY_4:     return createShuZiFuTeBiao();
    case E_KEY_5:     return createShuZiAnPeiBiao();
    case E_KEY_6:     return createDengPao();
    case E_KEY_7:     return createDanDanKaiGuan();
    case E_KEY_8:     return createBaoXianShi();
    case E_KEY_12:    return createBianZhuQi();
    case E_KEY_13:    return createDianZhuShi();
    case E_KEY_14:    return createBianZhuXiang();
    case E_KEY_21:    return createGanDianChi();
    case E_KEY_22:    return createXuDianChi();
    case E_KEY_23:    return createGanDianChiZhu();
    case E_KEY_24:    return createXuDianChiZhu();
    case E_KEY_25:    return createDianChi9V();
    case E_KEY_41:    return createPuTongFuTeBiao();
    case E_KEY_51:    return createPuTongAnPeiBiao();
    case E_KEY_52:    return createDianLiuJi();
    case E_KEY_53:    return createShuZiOuMuBiao();
    case E_KEY_54:    return createWanYongBiao();
    case E_KEY_55:    return createWeiAnBiao();
    case E_KEY_61:    return createXinHaoDeng();
    case E_KEY_62:    return createDianLing();
    case E_KEY_71:    return createDanShuangKaiGuan();
    case E_KEY_81:    return createJiDianQi();
    case E_KEY_82:    return createErJiGuan();
    case E_KEY_83:    return createDaoXian();
    case E_KEY_84:    return createShuiWeiJi();
    case E_KEY_85:    return createWenDuJi();
    case E_KEY_91:    return createXianQuanChiTie();
    case E_KEY_92:    return createChiLiXian();
    case E_KEY_93:    return createJiuLiuFaDianJi();
    case E_KEY_94:    return createZhiLiuDianDongJi();
    case E_KEY_95:    return createZhiLiuFaDianJi();
    case E_KEY_1000:  return createZhuShi();
    case E_KEY_2000:  return createHeiHeZi();
    case E_KEY_3000:  return createQuXian();
    case E_KEY_4000:  return createTuPian();
    default: return 0;  /* @0x5540e8 — move v0,zero; jr ra */
    }
    return 0;   /* unreachable-with-empty-cases — the create* chain's value
                   (the int assumption — §38en) */
}


int judge_name(const QString&);   /* fwd decl — the definition is below (8fR);
                                   * HOISTED here in 8fT so the create-family
                                   * implementations among the stubs can call it */

/* The 26 create* stubs — the createObject dispatch targets (the bodies
 * land in the create-family rounds; the names/addresses per the header). */
#define GBK_DIANZHUSI \
    "\xb5\xe7\xd7\xe8\xcb\xbf" /* 电阻丝 @0x5CEB28 — the resistance wire name */

#define GBK_DIANZHUSI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xd7\xe8\xcb\xbf" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电阻丝已经用完了。 @0x5D1398 (已经用完了) */

/* @0x5479F4: the 电阻丝 (resistance wire, type 13), named 电阻丝N.
 * Notes 16 §83. */
int VLECanvasView::createDianZhuShi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DIANZHUSI_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 13;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[32] = 17;
    FOBJ(i).pal[17] = 1;
    FOBJ(i).pal[33] = 5;
    FOBJ(i).pal[34] = 17;
    FOBJ(i).pal[35] = 5;
    FOBJ(i).pal[36] = 5;
    FOBJ(i).pal[37] = 17;
    FOBJ(i).pal[38] = 5;
    FOBJ(i).pal[39] = 17;
    FOBJ(i).pal[18] = 13;
    FOBJ(i).pal[1] = 1;
    FOBJ(i).pal[40] = 17;
    FOBJ(i).pal[3] = 1;
    FOBJ(i).pal[41] = 5;
    FOBJ(i).pal[42] = 17;
    FOBJ(i).pal[43] = 5;
    FOBJ(i).pal[44] = 5;
    FOBJ(i).pal[19] = 1;
    FOBJ(i).pal[45] = 17;
    FOBJ(i).pal[46] = 5;
    FOBJ(i).pal[0] = -14;
    FOBJ(i).pal[47] = 17;
    FOBJ(i).pal[2] = -14;
    FOBJ(i).pal[16] = 13;
    int n;
    for (n = 1; judge_name(GB(GBK_DIANZHUSI) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_DIANZHUSI) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).w16 = 0;
    FOBJ(i).d232 = 1.0;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).d264 = 1.0;
    FOBJ(i).d256 = 1e-6;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    FOBJ(i).d272 = 1e-6;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_DIANZU \
    "\xb5\xe7\xd7\xe8" /* 电阻 */

#define GBK_DIANZU_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xd7\xe8\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电阻已经用完了。 */

/* @0x548B64 (2136 B): the 电阻 (type 1), named 电阻N. Resistance d232 = 1.
 * Picture: make_fact_two_obj_pic; dingyibl. Notes 16 §91. */
int VLECanvasView::createDianZhu()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DIANZU_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 1;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[32] = 14;
    FOBJ(i).pal[33] = 5;
    FOBJ(i).pal[0] = -15;
    FOBJ(i).pal[34] = 14;
    FOBJ(i).pal[35] = 5;
    FOBJ(i).pal[46] = 5;
    FOBJ(i).pal[36] = 5;
    FOBJ(i).pal[41] = 5;
    FOBJ(i).pal[2] = -15;
    FOBJ(i).pal[47] = 15;
    FOBJ(i).pal[37] = 15;
    FOBJ(i).pal[38] = 5;
    FOBJ(i).pal[39] = 15;
    FOBJ(i).pal[40] = 14;
    FOBJ(i).pal[42] = 14;
    FOBJ(i).pal[44] = 5;
    FOBJ(i).pal[1] = 0;
    FOBJ(i).pal[45] = 15;
    FOBJ(i).pal[43] = 5;
    FOBJ(i).pal[16] = 14;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[18] = 14;
    FOBJ(i).pal[17] = 0;
    int n;
    for (n = 1; judge_name(GB(GBK_DIANZU) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_DIANZU) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).d240 = 0.0;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).flag = 1;
    just_obj_no = i;
    FOBJ(i).w16 = 0;
    FOBJ(i).d232 = 1.0;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_DIANYUAN \
    "\xb5\xe7\xd4\xb4" /* 电源 */

#define GBK_DIANYUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xd4\xb4\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电源已经用完了。 */

/* @0x5493BC (2148 B): the 电源 (type 2), named 电源N. EMF d240 = 1, internal resistance d232 = 0.
 * Picture: make_fact_two_obj_pic; dingyibl. Notes 16 §91. */
int VLECanvasView::createDianYuan()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DIANYUAN_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 2;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[16] = 13;
    FOBJ(i).pal[32] = 20;
    FOBJ(i).pal[33] = 18;
    FOBJ(i).pal[35] = 18;
    FOBJ(i).pal[1] = -17;
    FOBJ(i).pal[36] = 18;
    FOBJ(i).pal[17] = -17;
    FOBJ(i).pal[37] = 20;
    FOBJ(i).pal[38] = 18;
    FOBJ(i).pal[0] = -15;
    FOBJ(i).pal[39] = 20;
    FOBJ(i).pal[18] = 11;
    FOBJ(i).pal[40] = 20;
    FOBJ(i).pal[41] = 18;
    FOBJ(i).pal[42] = 20;
    FOBJ(i).pal[34] = 20;
    FOBJ(i).pal[43] = 18;
    FOBJ(i).pal[44] = 18;
    FOBJ(i).pal[2] = -12;
    FOBJ(i).pal[46] = 18;
    FOBJ(i).pal[45] = 20;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[47] = 20;
    FOBJ(i).y = m_icoords576[3];
    int n;
    for (n = 1; judge_name(GB(GBK_DIANYUAN) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_DIANYUAN) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).w16 = 0;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).d240 = 1.0;
    FOBJ(i).d232 = 0.0;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
/* @0x54CECC (3152 B): the 数字伏特表 (type 4). vleYiBiaoPan picks the
 * terminal direction; its getType() (1 or 2) becomes the in-use flag
 * and selects the picture and terminal palette. Notes 16 §76. */
int VLECanvasView::createShuZiFuTeBiao()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            GB("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的数字伏特表已经用完了。 */
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 4;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[32] = 18;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[35] = 17;
    FOBJ(i).pal[34] = 18;
    FOBJ(i).pal[33] = 17;
    int n;
    for (n = 1; judge_name(GB("\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10)); n++)
        ;                                               /* 数字伏特表 */
    FOBJ(i).name = GB("\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    FOBJ(i).w16 = 0;
    FOBJ(i).d232 = 100000000.0;        /* the meter's resistance */
    jie_dot_no = jd + 3;
    FOBJ(i).d240 = 0.0;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    vleYiBiaoPan dlg(YB_SHUZI_FUTEBIAO, parentWidget(), 0);
    if (dlg.exec() != 1) {
        FOBJ(i).flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        FOBJ(i).flag = dlg.getType();
        QImage* img = new QImage;
        bmp_fact_two_obj[i] = img;
        if (FOBJ(i).flag == 1) {
            FOBJ(i).pal[0] = -8;
            FOBJ(i).pal[16] = 9;
            FOBJ(i).pal[18] = 9;
            FOBJ(i).pal[1] = 15;
            FOBJ(i).pal[17] = 15;
            FOBJ(i).pal[2] = -8;
            FOBJ(i).pal[3] = 15;
            FOBJ(i).pal[19] = 15;
            *img = bmp_dianyabiao.copy();
        } else if (FOBJ(i).flag == 2) {
            FOBJ(i).pal[0] = 9;
            FOBJ(i).pal[1] = 15;
            FOBJ(i).pal[16] = -8;
            FOBJ(i).pal[17] = 15;
            FOBJ(i).pal[2] = 9;
            FOBJ(i).pal[18] = -8;
            FOBJ(i).pal[20] = -8;
            FOBJ(i).pal[4] = 9;
            FOBJ(i).pal[3] = 15;
            FOBJ(i).pal[19] = 15;
            FOBJ(i).pal[5] = 15;
            FOBJ(i).pal[21] = 15;
            *img = bmp_dianyabiao2.copy();
        }
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}

/* @0x54D91C (2640 B): the 数字安培表 (digital ammeter, type 5), named
 * 数字安培表N. Like createShuZiFuTeBiao: vleYiBiaoPan picks the
 * terminal direction, and its getType() (1 or 2) becomes the in-use flag
 * and selects the picture (bmp_dianliubiao/bmp_dianliubiao2) and the
 * terminal palette. Resistance d232 = 1e-50. Notes 16 §91. */
int VLECanvasView::createShuZiAnPeiBiao()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            GB("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xca\xfd\xd7\xd6\xb0\xb2\xc5\xe0\xb1\xed\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的数字安培表已经用完了。 */
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 5;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[32] = 18;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[35] = 17;
    FOBJ(i).pal[34] = 18;
    FOBJ(i).pal[33] = 17;
    int n;
    for (n = 1; judge_name(GB("\xca\xfd\xd7\xd6\xb0\xb2\xc5\xe0\xb1\xed") + QString::number(n, 10)); n++)
        ;                                               /* 数字安培表 */
    FOBJ(i).name = GB("\xca\xfd\xd7\xd6\xb0\xb2\xc5\xe0\xb1\xed") + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    FOBJ(i).w16 = 0;
    FOBJ(i).d232 = 1e-50;               /* the meter's resistance */
    jie_dot_no = jd + 3;
    FOBJ(i).d240 = 0.0;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    vleYiBiaoPan dlg(YB_SHUZI_ANPEIBIAO, parentWidget(), 0);
    if (dlg.exec() != 1) {
        FOBJ(i).flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        FOBJ(i).flag = dlg.getType();
        QImage* img = new QImage;
        bmp_fact_two_obj[i] = img;
        if (FOBJ(i).flag == 1) {
            FOBJ(i).pal[0] = -8;
            FOBJ(i).pal[16] = 9;
            FOBJ(i).pal[18] = 9;
            FOBJ(i).pal[1] = 15;
            FOBJ(i).pal[17] = 15;
            FOBJ(i).pal[2] = -8;
            FOBJ(i).pal[3] = 15;
            FOBJ(i).pal[19] = 15;
            *img = bmp_dianliubiao.copy();
        } else if (FOBJ(i).flag == 2) {
            FOBJ(i).pal[0] = 9;
            FOBJ(i).pal[1] = 15;
            FOBJ(i).pal[16] = -8;
            FOBJ(i).pal[17] = 15;
            FOBJ(i).pal[2] = 9;
            FOBJ(i).pal[18] = -8;
            FOBJ(i).pal[20] = -8;
            FOBJ(i).pal[4] = 9;
            FOBJ(i).pal[3] = 15;
            FOBJ(i).pal[19] = 15;
            FOBJ(i).pal[5] = 15;
            FOBJ(i).pal[21] = 15;
            *img = bmp_dianliubiao2.copy();
        }
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}

/* @0x5534E4 (2632 B): the 电灯 (type 6). The bulb picture is copied
 * before vleBulbChoice runs; cancel frees it and drops the record.
 * Both outcomes return 1. Notes 16 §75. */
int VLECanvasView::createDengPao()
{
    int i;
    int* p = &FOBJ(0).flag;           /* the vendor walks the in-use flags */
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {                    /* the last two records stay spare */
        NK2MessageBox::warning(this, QString(""),
            GB("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xb5\xc6"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 6;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[32] = 10;
    FOBJ(i).pal[33] = 10;
    FOBJ(i).pal[34] = 10;
    FOBJ(i).pal[35] = 10;
    FOBJ(i).pal[36] = 10;
    FOBJ(i).pal[0] = -7;
    FOBJ(i).pal[16] = 9;
    FOBJ(i).pal[1] = 4;
    FOBJ(i).pal[17] = 4;
    FOBJ(i).pal[37] = 10;
    FOBJ(i).pal[38] = 10;
    FOBJ(i).pal[39] = 10;
    FOBJ(i).pal[2] = -12;
    FOBJ(i).pal[40] = 10;
    FOBJ(i).pal[41] = 10;
    FOBJ(i).pal[42] = 10;
    FOBJ(i).pal[18] = 12;
    FOBJ(i).pal[43] = 10;
    FOBJ(i).pal[47] = 10;
    FOBJ(i).pal[44] = 10;
    FOBJ(i).pal[45] = 10;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[46] = 10;     /* statement order picked for the store schedule */
    int n;
    for (n = 1; judge_name(GB("\xb5\xe7\xb5\xc6") + QString::number(n, 10)); n++)
        ;                                               /* 电灯 */
    FOBJ(i).name = GB("\xb5\xe7\xb5\xc6") + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).d232 = 10.0;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).d256 = 10.0;
    FOBJ(i).flag = 1;
    FOBJ(i).d248 = 1.5;
    FOBJ(i).d272 = 10.0;
    FOBJ(i).d264 = 8.0;
    just_obj_no = i;
    FOBJ(i).w16 = 0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_deng[0].copy();
    vleBulbChoice dlg(parentWidget(), 0);
    if (dlg.exec() != 1) {
        QImage* q = bmp_fact_two_obj[i];
        if (q) {
            delete q;
            bmp_fact_two_obj[i] = 0;
        }
        FOBJ(i).flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        make_fact_two_obj_pic(i);
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}
#define GBK_DANDANKAIGUAN \
    "\xb5\xa5\xb5\xb6\xb5\xa5\xd6\xc0\xbf\xaa\xb9\xd8" /* 单刀单掷开关 @0x5D10E4 — the SPST switch name */

#define GBK_DANDANKAIGUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xa5\xb5\xb6\xb5\xa5\xd6\xc0\xbf\xaa\xb9\xd8" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的单刀单掷开关已经用完了。 @0x5D10C0 (已经用完了) */

/* @0x52EAA4 (1196 B): the 单刀单掷开关 (SPST switch, type 7). No dialog
 * and no number in the name. Notes 16 §82. */
int VLECanvasView::createDanDanKaiGuan()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DANDANKAIGUAN_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[45] = 23;
    FOBJ(i).type = 7;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[1] = 8;
    FOBJ(i).pal[36] = 14;
    FOBJ(i).pal[2] = -18;
    FOBJ(i).pal[0] = -18;
    FOBJ(i).pal[17] = 8;
    FOBJ(i).pal[18] = 16;
    FOBJ(i).pal[3] = 8;
    FOBJ(i).pal[32] = 23;
    FOBJ(i).pal[33] = 14;
    FOBJ(i).pal[34] = 23;
    FOBJ(i).pal[19] = 8;
    FOBJ(i).pal[35] = 14;
    FOBJ(i).pal[37] = 23;
    FOBJ(i).pal[38] = 14;
    FOBJ(i).pal[39] = 23;
    FOBJ(i).pal[40] = 23;
    FOBJ(i).pal[41] = 14;
    FOBJ(i).pal[42] = 23;
    FOBJ(i).pal[43] = 14;
    FOBJ(i).pal[44] = 14;
    FOBJ(i).pal[16] = 16;
    FOBJ(i).pal[46] = 14;
    FOBJ(i).pal[47] = 23;
    FOBJ(i).name = GB(GBK_DANDANKAIGUAN);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).flag = 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).w16 = 1;
    FOBJ(i).d232 = 1e-80;
    just_obj_no = i;
    creat_key = 0;
    bmp_fact_two_obj[i] = new QImage;   /* a blank picture; no copy */
    return 1;
}
#define GBK_BAOXIANSHI \
    "\xb1\xa3\xcf\xd5\xcb\xbf" /* 保险丝 @0x5CE9B8 — the fuse name */

#define GBK_BAOXIANSHI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb1\xa3\xcf\xd5\xcb\xbf" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的保险丝已经用完了。 @0x5D1270 */

/* @0x533770: the 保险丝 (fuse, type 8). Notes 16 §82. */
int VLECanvasView::createBaoXianShi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_BAOXIANSHI_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[17] = 0;
    FOBJ(i).type = 8;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[35] = 3;
    FOBJ(i).pal[36] = 3;
    FOBJ(i).pal[38] = 3;
    FOBJ(i).pal[37] = 18;
    FOBJ(i).pal[33] = 3;
    FOBJ(i).pal[32] = 17;
    FOBJ(i).pal[40] = 17;
    FOBJ(i).pal[0] = -14;
    FOBJ(i).pal[39] = 18;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[34] = 17;
    FOBJ(i).pal[43] = 18;
    FOBJ(i).pal[41] = 3;
    FOBJ(i).pal[44] = 3;
    FOBJ(i).pal[16] = 14;
    FOBJ(i).pal[42] = 17;
    FOBJ(i).pal[46] = 3;
    FOBJ(i).pal[1] = 0;
    FOBJ(i).pal[2] = -14;
    FOBJ(i).pal[18] = 14;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[45] = 18;
    FOBJ(i).pal[47] = 18;
    FOBJ(i).name = GB(GBK_BAOXIANSHI);
    int jd = jie_dot_no;
    FOBJ(i).d248 = 1.0;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).d232 = 1e-80;
    just_obj_no = i;
    FOBJ(i).w16 = 0;
    creat_key = 0;
    FOBJ(i).jd[0] = jd + 1;
    bmp_fact_two_obj[i] = new QImage;   /* a blank picture */
    return 1;
}
#define GBK_HDBZQ \
    "\xbf\xc9\xb1\xe4\xb5\xe7\xd7\xe8" /* 可变电阻 @0x5D13DC — the variable-resistor name */

#define GBK_HDBZQ_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xbb\xac\xb6\xaf\xb1\xe4\xd7\xe8\xc6\xf7" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的滑动变阻器已经用完了。 @0x5D13B8 — NOTE the vendor's
     * wording split: the DISPLAY name is 可变电阻 but the message says
     * 滑动变阻器 (the array's name) — transcribed literally */

/* One fact_hdbzq slide-rheostat record (224 B). */
struct DxObj { int w[212]; };   /* one dianxian wire record, 848 B */
#define DXW(j, k)   ((*(DxObj (*)[500])dianxian)[j].w[k])

struct HdbObj {
    Str32 name;          /* +0 */
    int     x, y;        /* +4/+8 */
    int     flag;        /* +12 */
    int     w16, w20;    /* +16/+20 */
    double  d24;         /* +24 the resistance (50.0) */
    int     w32, w36;    /* +32/+36 */
    double  d40;         /* +40 (0.5) */
    int     w[44];       /* +48.. (word k at +48 + 4k) */
};
static_assert(sizeof(HdbObj) == 224, "layout of the device record");
#define HDB(i)      ((*(HdbObj (*)[50])fact_hdbzq)[i])

/* @0x548268: the 滑动变阻器 (slide rheostat), named 滑动变阻器N. Takes
 * twelve junction ids and three internal wires from dianxian.
 * Notes 16 §84. */
int VLECanvasView::createBianZhuQi()
{
    int i;
    int* p = &HDB(0).flag;
    for (i = 0; i < 50; i++, p += 56)
        if (*p == 0)
            break;
    if (i >= 49) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_HDBZQ_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    HDB(i).x = m_icoords576[2];
    HDB(i).y = m_icoords576[3];
    int n;
    for (n = 1; judge_name(GB(GBK_HDBZQ) + QString::number(n, 10)); n++)
        ;
    HDB(i).name = GB(GBK_HDBZQ) + QString::number(n, 10);
    int jd = jie_dot_no;
    HDB(i).d24 = 50.0;
    HDB(i).w[15] = jd + 2;              /* +108 */
    HDB(i).w[8] = jd + 3;               /* +80 */
    HDB(i).w[16] = jd + 4;              /* +112 */
    HDB(i).w[19] = jd + 5;              /* +124 */
    HDB(i).w[9] = jd + 6;               /* +84 */
    HDB(i).w[20] = jd + 7;              /* +128 */
    jie_dot_no = jd + 12;
    HDB(i).w[11] = jd + 12;             /* +92 */
    HDB(i).w[23] = jd + 8;              /* +140 */
    HDB(i).w[10] = jd + 9;              /* +88 */
    HDB(i).w[24] = jd + 10;             /* +144 */
    HDB(i).d40 = 0.5;
    HDB(i).w[27] = jd + 11;             /* +156 */
    HDB(i).w[12] = jd + 1;              /* +96 */
    int k;
    int* q = &DXW(0, 205);
    for (k = 0; k < 500; k++, q += 212)
        if (*q == 0)
            break;
    int t = jie_dot_no;
    DXW(k, 206) = t + 1;                /* +824 */
    HDB(i).flag = 1;
    DXW(k, 2) = HDB(i).w[15];
    DXW(k + 1, 206) = t + 2;
    DXW(k + 2, 206) = t + 3;
    jie_dot_no = t + 3;
    DXW(k + 1, 2) = HDB(i).w[16];
    just_obj_no = i;
    DXW(k, 205) = 2;                    /* +820 the wire flag */
    DXW(k, 3) = HDB(i).w[24];
    DXW(k + 1, 205) = 2;
    DXW(k + 1, 3) = HDB(i).w[24];
    DXW(k + 2, 2) = HDB(i).w[23];
    DXW(k + 2, 205) = 2;
    DXW(k + 2, 3) = HDB(i).w[24];
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_DANSHUANGKAIGUAN \
    "\xb5\xa5\xb5\xb6\xcb\xab\xd6\xc0\xbf\xaa\xb9\xd8" /* 单刀双掷开关 @0x5D109C */

#define GBK_DANSHUANGKAIGUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xa5\xb5\xb6\xcb\xab\xd6\xc0\xbf\xaa\xb9\xd8\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的单刀双掷开关已经用完了。 @0x5D1078 */

#define GBK_QIJIAN_YONGWAN \
    "\xc6\xf7\xbc\xfe\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" /* 器件已经用完了。 @0x5D10AC */

/* One fact_ddszkg single-pole double-throw switch record (104 B). */
struct DdsObj {
    Str32 name;          /* +0 */
    int     x, y;        /* +4/+8 */
    int     flag;        /* +12 */
    int     w16;         /* +16 */
    int     state;       /* +20 the throw (0, 1 or 2) */
    int     w[20];       /* +24.. (word k at +24 + 4k) */
};
static_assert(sizeof(DdsObj) == 104, "layout of the device record");
#define DDSO(i)     ((*(DdsObj (*)[50])fact_ddszkg)[i])

/* @0x52E4F0 (1460 B): the 单刀双掷开关 (SPDT switch, a fact_ddszkg
 * record, selection key 71), plain name. Six junction ids and one
 * internal wire (kind 2) from the common terminal to the first throw.
 * Vendor quirk kept: when no wire slot is free (k >= 496) it reports
 * 器件已经用完了。 and returns 0, leaving the record filled but unused
 * (flag still 0) and jie_dot_no advanced. Notes 16 §91. */
int VLECanvasView::createDanShuangKaiGuan()
{
    int i;
    int* p = &DDSO(0).flag;
    for (i = 0; i < 50; i++, p += 26)
        if (*p == 0)
            break;
    if (i >= 49) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DANSHUANGKAIGUAN_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    DDSO(i).x = m_icoords576[2];
    DDSO(i).y = m_icoords576[3];
    DDSO(i).name = GB(GBK_DANSHUANGKAIGUAN);
    int jd = jie_dot_no;
    DDSO(i).w[0] = jd + 1;              /* +24 */
    DDSO(i).state = 0;
    DDSO(i).w[3] = jd + 2;              /* +36 */
    DDSO(i).w[11] = jd + 6;             /* +68 */
    DDSO(i).w[6] = jd + 3;              /* +48 */
    jie_dot_no = jd + 6;
    DDSO(i).w[7] = jd + 4;              /* +52 */
    DDSO(i).w[8] = jd + 5;              /* +56 */
    int k;
    int* q = &DXW(0, 205);
    for (k = 0; k < 500; k++, q += 212)
        if (*q == 0)
            break;
    if (k >= 496) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_QIJIAN_YONGWAN),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    DXW(k, 206) = jd + 7;               /* +824 */
    just_obj_no = i;
    DDSO(i).flag = 1;
    DXW(k, 205) = 2;                    /* +820 the wire flag */
    DXW(k, 2) = DDSO(i).w[3];
    DXW(k, 3) = DDSO(i).w[7];
    jie_dot_no = jd + 7;
    creat_key = 0;
    return 1;
}
#define GBK_BIANZHUXIANG \
    "\xb1\xe4\xd7\xe8\xcf\xe4" /* 变阻箱 @0x5CEB30 — the resistance box name */

#define GBK_BIANZHUXIANG_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb1\xe4\xd7\xe8\xcf\xe4" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的变阻箱已经用完了。 @0x5D15A4 (已经用完了) */

/* @0x55097C: the 变阻箱 (type 14), named 变阻箱N. Picture: make_fact_two_obj_pic; dingyibl. Notes 16 §84. */
int VLECanvasView::createBianZhuXiang()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_BIANZHUXIANG_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 14;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[19] = 15;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[1] = -7;
    FOBJ(i).pal[32] = 21;
    FOBJ(i).pal[33] = 16;
    FOBJ(i).pal[34] = 21;
    FOBJ(i).pal[16] = -19;
    FOBJ(i).pal[35] = 16;
    FOBJ(i).pal[36] = 16;
    FOBJ(i).pal[0] = -19;
    FOBJ(i).pal[37] = 21;
    FOBJ(i).pal[17] = 8;
    FOBJ(i).pal[38] = 16;
    FOBJ(i).pal[43] = 16;
    FOBJ(i).pal[39] = 21;
    FOBJ(i).pal[3] = -15;
    FOBJ(i).pal[40] = 21;
    FOBJ(i).pal[41] = 16;
    FOBJ(i).pal[42] = 21;
    FOBJ(i).pal[44] = 16;
    FOBJ(i).pal[18] = 0;
    FOBJ(i).pal[45] = 21;
    FOBJ(i).pal[47] = 21;
    FOBJ(i).pal[2] = 0;
    FOBJ(i).pal[46] = 16;
    int n;
    for (n = 1; judge_name(GB(GBK_BIANZHUXIANG) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_BIANZHUXIANG) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).d232 = 9999.99;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).flag = 1;
    just_obj_no = i;
    FOBJ(i).w16 = 0;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_GANDIANCHIZHU \
    "\xb8\xc9\xb5\xe7\xb3\xd8\xd7\xe9" /* 干电池组 @0x5CDEB4 — the dry-battery-pack name */

#define GBK_GANDIANCHIZU_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb8\xc9\xb5\xe7\xb3\xd8" \
    "\xd7\xe9\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的干电池组已经用完了。 @0x5D148C (已经用完了, not 使用完了) */

/* @0x54B52C: the 干电池组 (type 23), named 干电池组N. Picture: make_fact_two_obj_pic; dingyibl. Notes 16 §84. */
int VLECanvasView::createGanDianChiZhu()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_GANDIANCHIZU_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 23;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[2] = -24;
    FOBJ(i).pal[18] = 24;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[33] = 9;
    FOBJ(i).pal[34] = 23;
    FOBJ(i).pal[32] = 23;
    FOBJ(i).pal[36] = 9;
    FOBJ(i).pal[37] = 24;
    FOBJ(i).pal[38] = 9;
    FOBJ(i).pal[39] = 24;
    FOBJ(i).pal[40] = 23;
    FOBJ(i).pal[41] = 9;
    FOBJ(i).pal[42] = 23;
    FOBJ(i).pal[43] = 9;
    FOBJ(i).pal[44] = 9;
    FOBJ(i).pal[45] = 24;
    FOBJ(i).pal[0] = -24;
    FOBJ(i).pal[47] = 24;
    FOBJ(i).pal[1] = 0;
    FOBJ(i).pal[35] = 9;
    FOBJ(i).pal[46] = 9;
    FOBJ(i).pal[17] = 0;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[16] = 24;
    FOBJ(i).x = m_icoords576[2];
    int n;
    for (n = 1; judge_name(GB(GBK_GANDIANCHIZHU) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_GANDIANCHIZHU) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).d240 = 6.0;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).d232 = 0.0;
    FOBJ(i).d264 = 0.0;
    FOBJ(i).w16 = 0;
    FOBJ(i).d256 = 4.0;
    FOBJ(i).jd[0] = jd + 1;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_GANDIANCHI \
    "\xb8\xc9\xb5\xe7\xb3\xd8" /* 干电池 */

#define GBK_GANDIANCHI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb8\xc9\xb5\xe7\xb3\xd8\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的干电池已经用完了。 */

/* @0x54BD9C (2120 B): the 干电池 (type 21), named 干电池N. EMF d240 = 1.5, internal resistance d232 = 0.
 * Picture: make_fact_two_obj_pic; dingyibl. Notes 16 §91. */
int VLECanvasView::createGanDianChi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_GANDIANCHI_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 21;
    FOBJ(i).pal[45] = 21;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[40] = 21;
    FOBJ(i).pal[18] = 21;
    FOBJ(i).pal[17] = 0;
    FOBJ(i).pal[46] = 6;
    FOBJ(i).pal[32] = 21;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[34] = 21;
    FOBJ(i).pal[33] = 6;
    FOBJ(i).pal[0] = -22;
    FOBJ(i).pal[35] = 6;
    FOBJ(i).pal[44] = 6;
    FOBJ(i).pal[36] = 6;
    FOBJ(i).pal[37] = 21;
    FOBJ(i).pal[38] = 6;
    FOBJ(i).pal[39] = 21;
    FOBJ(i).pal[41] = 6;
    FOBJ(i).pal[42] = 21;
    FOBJ(i).pal[47] = 21;
    FOBJ(i).pal[43] = 6;
    FOBJ(i).pal[1] = 0;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[2] = -22;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[16] = 21;
    int n;
    for (n = 1; judge_name(GB(GBK_GANDIANCHI) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_GANDIANCHI) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).w16 = 0;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).d240 = 1.5;
    FOBJ(i).d232 = 0.0;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_XUDIANCHIZHU \
    "\xd0\xee\xb5\xe7\xb3\xd8\xd7\xe9" /* 蓄电池组 @0x5CDEC0 — the storage-battery-pack name */

#define GBK_XUDIANCHIZHU_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd0\xee\xb5\xe7\xb3\xd8" \
    "\xd7\xe9\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的蓄电池组已经用完了。 @0x5D144C (已经用完了) */

/* @0x54A474: the 蓄电池组 (type 24), named 蓄电池组N. Picture: make_fact_two_obj_pic; dingyibl. Notes 16 §84. */
int VLECanvasView::createXuDianChiZhu()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_XUDIANCHIZHU_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 24;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[1] = -13;
    FOBJ(i).pal[0] = -17;
    FOBJ(i).pal[2] = -17;
    FOBJ(i).pal[17] = -21;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[16] = 15;
    FOBJ(i).pal[18] = 17;
    FOBJ(i).pal[32] = 25;
    FOBJ(i).pal[33] = 24;
    FOBJ(i).pal[45] = 24;
    FOBJ(i).pal[34] = 25;
    FOBJ(i).pal[35] = 24;
    FOBJ(i).pal[36] = 25;
    FOBJ(i).pal[37] = 24;
    FOBJ(i).pal[44] = 25;
    FOBJ(i).pal[38] = 25;
    FOBJ(i).pal[40] = 25;
    FOBJ(i).pal[41] = 24;
    FOBJ(i).pal[42] = 25;
    FOBJ(i).pal[47] = 24;
    FOBJ(i).pal[43] = 24;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[39] = 24;
    FOBJ(i).pal[46] = 25;
    int n;
    for (n = 1; judge_name(GB(GBK_XUDIANCHIZHU) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_XUDIANCHIZHU) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).d240 = 6.0;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).d232 = 0.0;
    FOBJ(i).d264 = 0.0;
    FOBJ(i).w16 = 0;
    FOBJ(i).d256 = 3.0;
    FOBJ(i).jd[0] = jd + 1;
    just_obj_no = i;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_XUDIANCHI \
    "\xd0\xee\xb5\xe7\xb3\xd8" /* 蓄电池 */

#define GBK_XUDIANCHI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd0\xee\xb5\xe7\xb3\xd8\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的蓄电池已经用完了。 */

/* @0x54ACF0 (2108 B): the 蓄电池 (type 22), named 蓄电池N. EMF d240 = 2 (d232 is left as it was).
 * Picture: make_fact_two_obj_pic; dingyibl. Notes 16 §91. */
int VLECanvasView::createXuDianChi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_XUDIANCHI_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 22;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[39] = 19;
    FOBJ(i).pal[17] = -16;
    FOBJ(i).pal[18] = 6;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[33] = 19;
    FOBJ(i).pal[34] = 20;
    FOBJ(i).pal[37] = 19;
    FOBJ(i).pal[16] = 12;
    FOBJ(i).pal[1] = -18;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[32] = 20;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[35] = 19;
    FOBJ(i).pal[36] = 20;
    FOBJ(i).pal[0] = -16;
    FOBJ(i).pal[38] = 20;
    FOBJ(i).pal[2] = -6;
    int n;
    for (n = 1; judge_name(GB(GBK_XUDIANCHI) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_XUDIANCHI) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).d240 = 2.0;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).flag = 1;
    just_obj_no = i;
    FOBJ(i).w16 = 0;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_DIANCHI9V \
    "\xbe\xc5\xb7\xfc\xb5\xe7\xb3\xd8" /* 九伏电池 @0x5D1440 — the 9-volt battery name */

#define GBK_DIANCHI9V_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xbe\xc5\xb7\xfc\xb5\xe7\xb3\xd8" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的九伏电池已经用完了。 @0x5D1420 (已经用完了) */

/* @0x549C20: the 九伏电池 (type 25), named 九伏电池N. Picture: make_fact_two_obj_pic; dingyibl. Notes 16 §84. */
int VLECanvasView::createDianChi9V()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DIANCHI9V_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).pal[39] = 10;
    FOBJ(i).pal[40] = 10;
    FOBJ(i).type = 25;
    FOBJ(i).pal[42] = 10;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[35] = 20;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[47] = 10;
    FOBJ(i).pal[45] = 10;
    FOBJ(i).pal[33] = 20;
    FOBJ(i).pal[36] = 20;
    FOBJ(i).pal[38] = 20;
    FOBJ(i).pal[34] = 10;
    FOBJ(i).pal[37] = 10;
    FOBJ(i).pal[41] = 20;
    FOBJ(i).pal[43] = 20;
    FOBJ(i).pal[44] = 20;
    FOBJ(i).pal[0] = -4;
    FOBJ(i).pal[1] = -17;
    FOBJ(i).pal[32] = 10;
    FOBJ(i).pal[16] = 4;
    FOBJ(i).pal[46] = 20;
    FOBJ(i).pal[17] = -17;
    FOBJ(i).pal[2] = -4;
    FOBJ(i).pal[18] = 4;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).x = m_icoords576[2];
    int n;
    for (n = 1; judge_name(GB(GBK_DIANCHI9V) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_DIANCHI9V) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).d240 = 9.0;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).flag = 1;
    just_obj_no = i;
    FOBJ(i).w16 = 0;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
/* @0x54F740 (2336 B): the 伏特表 (a fact_3_15vbiao record, 144 B).
 * Six junction ids plus one dianxian wire between the +52 and +64
 * junctions; vleYiBiaoPan's getType() becomes the in-use flag and the
 * terminals come from initPuTongFuTeBiaoJieXianZhu. If all 500 wires
 * are in use the scan ends at 500 and the writes overrun (vendor, kept).
 * Notes 16 §77. */
struct F3Obj {           /* one fact_3_15vbiao record, 144 B */
    Str32 name;          /* +0 */
    int     w[35];       /* word k (+4k) is w[k - 1] */
};
static_assert(sizeof(F3Obj) == 144, "layout of the device record");
#define F3REC(i)    ((*(F3Obj (*)[200])fact_3_15vbiao)[i])
#define F3W(i, k)   (F3REC(i).w[(k) - 1])
int VLECanvasView::createPuTongFuTeBiao()
{
    int i;
    int* p = &F3W(0, 8);
    for (i = 0; i < 200; i++, p += 36)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            GB("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb7\xfc\xcc\xd8\xb1\xed"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的伏特表已经用完了。 */
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    F3W(i, 1) = m_icoords576[2];                        /* +4 x */
    F3W(i, 2) = m_icoords576[3];                        /* +8 y */
    int n;
    for (n = 1; judge_name(GB("\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10)); n++)
        ;                                               /* 伏特表 */
    F3REC(i).name = GB("\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10);
    int jd = jie_dot_no;
    F3W(i, 10) = jd + 1;                                /* +40 */
    F3W(i, 13) = jd + 2;                                /* +52 */
    F3W(i, 30) = jd + 3;                                /* +120 */
    F3W(i, 16) = jd + 4;                                /* +64 */
    F3W(i, 19) = jd + 5;                                /* +76 */
    int t = jd + 6;
    F3W(i, 31) = t;                                     /* +124 */
    jie_dot_no = t;
    int j;
    int* q = &DXW(0, 205);
    for (j = 0; j < 500; j++, q += 212)
        if (*q == 0)
            break;
    DXW(j, 205) = 2;                                    /* +820 the wire flag */
    DXW(j, 206) = jie_dot_no = t + 1;                   /* +824 */
    DXW(j, 2) = F3W(i, 13);
    DXW(j, 3) = F3W(i, 16);
    just_obj_no = i;
    vleYiBiaoPan dlg(YB_FUTEBIAO, parentWidget(), 0);
    if (dlg.exec() == 1) {
        F3W(i, 8) = dlg.getType();                      /* +32 the flag */
        initPuTongFuTeBiaoJieXianZhu(i);
        F3W(i, 9) = 4;                                  /* +36 */
        dingyibl(i, creat_key);
    } else {
        F3W(i, 8) = 0;
        adjust_key = 0;
        adjustObject(0);
    }
    creat_key = 0;
    return 1;
}
/* @0x550060 (2332 B): the 安培表 (0.6/3 A ammeter, a fact_06_3abiao
 * record), named 安培表N. The same as createPuTongFuTeBiao on the
 * sibling array: six junction ids, one internal wire (kind 2), then
 * vleYiBiaoPan(YB_ANPEIBIAO) picks the terminal layout. getType() becomes
 * the flag (+32), then initPuTongAnPeiBiaoJieXianZhu and dingyibl run.
 * Unlike the voltmeter it does not set +36. Notes 16 §91. */
#define F6REC(i)    ((*(F3Obj (*)[200])fact_06_3abiao)[i])
#define F6W(i, k)   (F6REC(i).w[(k) - 1])
int VLECanvasView::createPuTongAnPeiBiao()
{
    int i;
    int* p = &F6W(0, 8);
    for (i = 0; i < 200; i++, p += 36)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            GB("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb0\xb2\xc5\xe0\xb1\xed\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的安培表已经用完了。 */
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    F6W(i, 1) = m_icoords576[2];                        /* +4 x */
    F6W(i, 2) = m_icoords576[3];                        /* +8 y */
    int n;
    for (n = 1; judge_name(GB("\xb0\xb2\xc5\xe0\xb1\xed") + QString::number(n, 10)); n++)
        ;                                               /* 安培表 */
    F6REC(i).name = GB("\xb0\xb2\xc5\xe0\xb1\xed") + QString::number(n, 10);
    int jd = jie_dot_no;
    F6W(i, 10) = jd + 1;                                /* +40 */
    F6W(i, 13) = jd + 2;                                /* +52 */
    F6W(i, 30) = jd + 3;                                /* +120 */
    F6W(i, 16) = jd + 4;                                /* +64 */
    F6W(i, 19) = jd + 5;                                /* +76 */
    int t = jd + 6;
    F6W(i, 31) = t;                                     /* +124 */
    jie_dot_no = t;
    int j;
    int* q = &DXW(0, 205);
    for (j = 0; j < 500; j++, q += 212)
        if (*q == 0)
            break;
    DXW(j, 205) = 2;                                    /* +820 the wire flag */
    DXW(j, 206) = jie_dot_no = t + 1;                   /* +824 */
    DXW(j, 2) = F6W(i, 13);
    DXW(j, 3) = F6W(i, 16);
    just_obj_no = i;
    vleYiBiaoPan dlg(YB_ANPEIBIAO, parentWidget(), 0);
    if (dlg.exec() == 1) {
        F6W(i, 8) = dlg.getType();                      /* +32 the flag */
        initPuTongAnPeiBiaoJieXianZhu(i);
        dingyibl(i, creat_key);
    } else {
        F6W(i, 8) = 0;
        adjust_key = 0;
        adjustObject(0);
    }
    creat_key = 0;
    return 1;
}
/* @0x54ED84 (2492 B): the 灵敏电流计 (type 52). Vendor quirk: the
 * record's QImage is allocated after dingyibl and left blank (no
 * picture is copied). Notes 16 §77. */
int VLECanvasView::createDianLiuJi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            GB("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的灵敏电流计已经用完了。 */
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 52;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[32] = 30;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[35] = 27;
    FOBJ(i).pal[34] = 30;
    FOBJ(i).pal[33] = 27;
    int n;
    for (n = 1; judge_name(GB("\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6") + QString::number(n, 10)); n++)
        ;                                               /* 灵敏电流计 */
    FOBJ(i).name = GB("\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6") + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    FOBJ(i).d232 = 95.0;
    FOBJ(i).d256 = 1.0;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).w16 = 0;
    just_obj_no = i;
    vleYiBiaoPan dlg(YB_LINGMINDIANLIUJI, parentWidget(), 0);
    if (dlg.exec() == 1) {
        FOBJ(i).flag = dlg.getType();
        if (FOBJ(i).flag == 1) {
            FOBJ(i).pal[0] = -18;
            FOBJ(i).pal[1] = 25;
            FOBJ(i).pal[16] = 17;
            FOBJ(i).pal[17] = 25;
            FOBJ(i).pal[2] = -18;
            FOBJ(i).pal[18] = 17;
            FOBJ(i).pal[3] = 25;
            FOBJ(i).pal[19] = 25;
        } else if (FOBJ(i).flag == 2) {
            FOBJ(i).pal[0] = 17;
            FOBJ(i).pal[1] = 25;
            FOBJ(i).pal[16] = -18;
            FOBJ(i).pal[17] = 25;
            FOBJ(i).pal[2] = 17;
            FOBJ(i).pal[3] = 25;
            FOBJ(i).pal[18] = -18;
            FOBJ(i).pal[19] = 25;
            FOBJ(i).pal[4] = 17;
            FOBJ(i).pal[5] = 25;
            FOBJ(i).pal[20] = -18;
            FOBJ(i).pal[21] = 25;
        }
        dingyibl(i, creat_key);
        bmp_fact_two_obj[i] = new QImage;
    } else {
        FOBJ(i).flag = 0;
        adjust_key = 0;
        adjustObject(0);
    }
    creat_key = 0;
    return 1;
}
#define GBK_SHUZIOUMUBIAO \
    "\xca\xfd\xd7\xd6\xc5\xb7\xc4\xb7\xb1\xed" /* 数字欧姆表 @0x5CE12C — the digital ohmmeter name */

#define GBK_SHUZIOUMUBIAO_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xca\xfd\xd7\xd6\xc5\xb7\xc4\xb7\xb1\xed" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的数字欧姆表已经用完了。 @0x5D14D4 (已经用完了) */

/* @0x54C5EC: the 数字欧姆表 (type 53), named 数字欧姆表N. Picture: a copy of bmp_oumubiao; dingyibl. Notes 16 §84. */
int VLECanvasView::createShuZiOuMuBiao()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_SHUZIOUMUBIAO_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 53;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[32] = 18;
    FOBJ(i).pal[0] = -8;
    FOBJ(i).pal[1] = 15;
    FOBJ(i).pal[33] = 17;
    FOBJ(i).pal[16] = 9;
    FOBJ(i).pal[2] = -8;
    FOBJ(i).pal[17] = 15;
    FOBJ(i).pal[3] = 15;
    FOBJ(i).pal[18] = 9;
    FOBJ(i).pal[19] = 15;
    int n;
    for (n = 1; judge_name(GB(GBK_SHUZIOUMUBIAO) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_SHUZIOUMUBIAO) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).d240 = 1.0;
    just_obj_no = i;
    FOBJ(i).w16 = 0;
    FOBJ(i).d232 = 10.0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_oumubiao.copy();
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
#define GBK_WANYONGBIAO \
    "\xcd\xf2\xd3\xc3\xb1\xed" /* 万用表 @0x5D1114 — the multimeter name */

#define GBK_WANYONGBIAO_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xcd\xf2\xd3\xc3\xb1\xed" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的万用表已经用完了。 @0x5D10F4 */

/* @0x52EF50: the 万用表 (type 54). Picture: a copy of bmp_wanyongbiao. Notes 16 §84. */
int VLECanvasView::createWanYongBiao()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_WANYONGBIAO_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 54;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[18] = 74;
    FOBJ(i).pal[0] = 74;
    FOBJ(i).pal[16] = 74;
    FOBJ(i).pal[2] = 74;
    FOBJ(i).pal[46] = 78;
    FOBJ(i).pal[47] = 80;
    FOBJ(i).pal[3] = 33;
    FOBJ(i).pal[19] = 60;
    FOBJ(i).pal[32] = 78;
    FOBJ(i).pal[33] = 80;
    FOBJ(i).pal[34] = 78;
    FOBJ(i).pal[35] = 80;
    FOBJ(i).pal[36] = 78;
    FOBJ(i).pal[37] = 80;
    FOBJ(i).pal[38] = 78;
    FOBJ(i).pal[39] = 80;
    FOBJ(i).pal[40] = 78;
    FOBJ(i).pal[41] = 80;
    FOBJ(i).pal[42] = 78;
    FOBJ(i).pal[43] = 80;
    FOBJ(i).pal[44] = 78;
    FOBJ(i).pal[45] = 80;
    FOBJ(i).pal[1] = 33;
    FOBJ(i).pal[17] = 60;
    FOBJ(i).name = GB(GBK_WANYONGBIAO);
    int jd = jie_dot_no;
    FOBJ(i).d256 = 6.0;
    FOBJ(i).flag = 1;
    FOBJ(i).d240 = 0.0;
    FOBJ(i).jd[1] = jd + 2;
    FOBJ(i).d232 = 0.0;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).w16 = 1;
    just_obj_no = i;
    FOBJ(i).jd[0] = jd + 1;
    creat_key = 0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_wanyongbiao.copy();
    return 1;
}
/* @0x54E36C (2584 B): the 微安表 (type 55). Like createShuZiFuTeBiao,
 * but the terminals come from initWeiAnBiaoJieXianZhu. Vendor quirk:
 * the "used up" warning names the 灵敏电流计. Notes 16 §77. */
int VLECanvasView::createWeiAnBiao()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            GB("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的灵敏电流计已经用完了。 */
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 55;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[35] = 27;
    FOBJ(i).pal[32] = 30;
    FOBJ(i).pal[33] = 27;
    FOBJ(i).pal[34] = 30;
    FOBJ(i).y = m_icoords576[3];
    int n;
    for (n = 1; judge_name(GB("\xce\xa2\xb0\xb2\xb1\xed") + QString::number(n, 10)); n++)
        ;                                               /* 微安表 */
    FOBJ(i).name = GB("\xce\xa2\xb0\xb2\xb1\xed") + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).d240 = 0.0;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).d232 = 100.0;
    FOBJ(i).d256 = 1.0;
    just_obj_no = i;
    vleYiBiaoPan dlg(YB_WEIANBIAO, parentWidget(), 0);
    if (dlg.exec() != 1) {
        FOBJ(i).flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        FOBJ(i).flag = dlg.getType();
        initWeiAnBiaoJieXianZhu(i);
        QImage* img = new QImage;
        bmp_fact_two_obj[i] = img;
        if (FOBJ(i).flag == 1)
            *img = bmp_haoanbiao.copy();
        else if (FOBJ(i).flag == 2)
            *img = bmp_haoanbiao2.copy();
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}
#define GBK_XINHAODENG \
    "\xd0\xc5\xba\xc5\xb5\xc6" /* 信号灯 @0x5D1658 — the signal lamp name */

#define GBK_XINHAODENG_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd0\xc5\xba\xc5\xb5\xc6" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的信号灯已经用完了。 @0x5D1638 (已经用完了) */

/* @0x552C74: the 信号灯 (signal lamp, type 61), named 信号灯N.
 * Notes 16 §83. */
int VLECanvasView::createXinHaoDeng()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_XINHAODENG_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).type = 61;
    FOBJ(i).pal[41] = 9;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[1] = 0;
    FOBJ(i).pal[46] = 9;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[33] = 9;
    FOBJ(i).pal[34] = 20;
    FOBJ(i).pal[35] = 9;
    FOBJ(i).pal[18] = 10;
    FOBJ(i).pal[36] = 9;
    FOBJ(i).pal[39] = 20;
    FOBJ(i).pal[37] = 20;
    FOBJ(i).pal[38] = 9;
    FOBJ(i).pal[44] = 9;
    FOBJ(i).pal[32] = 20;
    FOBJ(i).pal[16] = 20;
    FOBJ(i).pal[2] = -12;
    FOBJ(i).pal[43] = 9;
    FOBJ(i).pal[40] = 20;
    FOBJ(i).pal[0] = -20;
    FOBJ(i).pal[42] = 20;
    FOBJ(i).pal[47] = 20;
    FOBJ(i).pal[45] = 20;
    FOBJ(i).pal[17] = 0;
    FOBJ(i).y = m_icoords576[3];
    int n;
    for (n = 1; judge_name(GB(GBK_XINHAODENG) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_XINHAODENG) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    jie_dot_no = jd + 3;
    FOBJ(i).w16 = 0;
    FOBJ(i).flag = 1;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).d232 = 1.0;
    FOBJ(i).d264 = 1.0;
    just_obj_no = i;
    FOBJ(i).d256 = 0.1;
    FOBJ(i).jd[1] = jd + 2;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}

#define GBK_DIANLING \
    "\xb5\xe7\xc1\xe5" /* 电铃 @0x5D1630 — the electric bell name */

#define GBK_DIANLING_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xc1\xe5" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电铃已经用完了。 @0x5D1614 */

/* @0x552404: the 电铃 (electric bell, type 62), named 电铃N.
 * Notes 16 §83. */
int VLECanvasView::createDianLing()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DIANLING_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 62;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[16] = 15;
    FOBJ(i).pal[32] = 21;
    FOBJ(i).pal[33] = 22;
    FOBJ(i).pal[35] = 22;
    FOBJ(i).pal[1] = -19;
    FOBJ(i).pal[36] = 22;
    FOBJ(i).pal[17] = -19;
    FOBJ(i).pal[37] = 21;
    FOBJ(i).pal[38] = 22;
    FOBJ(i).pal[0] = -14;
    FOBJ(i).pal[39] = 21;
    FOBJ(i).pal[18] = 8;
    FOBJ(i).pal[40] = 21;
    FOBJ(i).pal[41] = 22;
    FOBJ(i).pal[42] = 21;
    FOBJ(i).pal[34] = 21;
    FOBJ(i).pal[43] = 22;
    FOBJ(i).pal[44] = 22;
    FOBJ(i).pal[2] = -9;
    FOBJ(i).pal[46] = 22;
    FOBJ(i).pal[45] = 21;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[47] = 21;
    FOBJ(i).y = m_icoords576[3];
    int n;
    for (n = 1; judge_name(GB(GBK_DIANLING) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_DIANLING) + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[1] = jd + 2;
    FOBJ(i).d256 = 0.5;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).flag = 1;
    FOBJ(i).d232 = 20.0;
    just_obj_no = i;
    FOBJ(i).w16 = 0;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    make_fact_two_obj_pic(i);
    dingyibl(i, creat_key);
    creat_key = 0;
    return 1;
}
/* @0x777FD8 (6800 B = 50 × 136) — the relay (继电器 — "ji dian qi") slot
 * array: the fact_dcjdq global (the 8fL claim target of createJiDianQi). */
extern int fact_dcjdq[1700];

void new_all_data()
{
    /* @0x5912D4 (2976 B): reset the whole canvas data model
     * (np1501 notes 16 §48). */
    creat_key = 0;
    jie_dot_no = 0;
    for (int i = 0; i < 100; i++) {                 /* heihezi, 28 B */
        heihezi[i * 7 + 0] = 0;
        *(Str32*)(void*)(heihezi + i * 7 + 6) = "";
    }
    for (int i = 0; i < 100; i++) {                 /* notes, 56 B */
        zhu_shi_s[i * 14 + 0] = 0;
        ((StrList32*)(void*)(zhu_shi_s + i * 14 + 12))->clear();
        ((char*)zhu_shi_s)[i * 56 + 52] = 0;
    }
    for (int i = 0; i < 200; i++) {                 /* two-object, 312 B */
        FOBJ(i).name = "";
        FOBJ(i).type = 0;
        FOBJ(i).flag = 0;
        FOBJ(i).show = 0;
        FOBJ(i).w16 = 0;
        FOBJ(i).jd[0] = 0;
        FOBJ(i).jd[1] = 0;
        FOBJ(i).jd[2] = 0;
        FOBJ(i).d232 = 0;
        FOBJ(i).d240 = 0;
        FOBJ(i).d248 = 0;
        FOBJ(i).d256 = 0;
        FOBJ(i).d264 = 0;
        FOBJ(i).d272 = 0;
        FOBJ(i).d280 = 0;
        FOBJ(i).d288 = 0;
        FOBJ(i).d296 = 0;
        FOBJ(i).d304 = 0;
    }
    for (int i = 0; i < 500; i++) {                 /* wires, 848 B */
        *(Str32*)(void*)(dianxian + i * 212) = "";
        dianxian[i * 212 + 1] = 0xFF323296;          /* the vendor's word, kept as-is */
        dianxian[i * 212 + 2] = 0;
        dianxian[i * 212 + 3] = 0;
        for (int k = 0; k < 100; k++) {
            dianxian[i * 212 + 4 + 2 * k] = 0;
            dianxian[i * 212 + 5 + 2 * k] = 0;
        }
        dianxian[i * 212 + 204] = 0;
        dianxian[i * 212 + 205] = 0;
        dianxian[i * 212 + 206] = 0;
    }
    for (int i = 0; i < 50; i++) {                  /* relay switch, 104 B */
        fact_ddszkg[i * 26 + 3] = 0;
        fact_ddszkg[i * 26 + 5] = 0;
        fact_ddszkg[i * 26 + 4] = 0;
        fact_ddszkg[i * 26 + 6] = 0;
        fact_ddszkg[i * 26 + 9] = 0;
        fact_ddszkg[i * 26 + 13] = 0;
        fact_ddszkg[i * 26 + 14] = 0;
        fact_ddszkg[i * 26 + 12] = 0;
        fact_ddszkg[i * 26 + 17] = 0;
        fact_ddszkg[i * 26 + 7] = -24;
        fact_ddszkg[i * 26 + 8] = 4;
        fact_ddszkg[i * 26 + 10] = 0;
        fact_ddszkg[i * 26 + 11] = 13;
        fact_ddszkg[i * 26 + 15] = 23;
        fact_ddszkg[i * 26 + 16] = 4;
    }
    for (int i = 0; i < 50; i++) {                  /* relay, 136 B */
        fact_dcjdq[i * 34 + 3] = 0;
        fact_dcjdq[i * 34 + 5] = 0;
        fact_dcjdq[i * 34 + 4] = 0;
        fact_dcjdq[i * 34 + 6] = 0;
        fact_dcjdq[i * 34 + 7] = 0;
        fact_dcjdq[i * 34 + 8] = 0;
        fact_dcjdq[i * 34 + 9] = 0;
        fact_dcjdq[i * 34 + 10] = 0;
        fact_dcjdq[i * 34 + 13] = 0;
        fact_dcjdq[i * 34 + 17] = 0;
        fact_dcjdq[i * 34 + 20] = 0;
        fact_dcjdq[i * 34 + 16] = 0;
        fact_dcjdq[i * 34 + 23] = 0;
        fact_dcjdq[i * 34 + 11] = -17;
        fact_dcjdq[i * 34 + 12] = 12;
        fact_dcjdq[i * 34 + 14] = -5;
        fact_dcjdq[i * 34 + 15] = 12;
        fact_dcjdq[i * 34 + 18] = 19;
        fact_dcjdq[i * 34 + 19] = -2;
        fact_dcjdq[i * 34 + 21] = 19;
        fact_dcjdq[i * 34 + 22] = 6;
    }
    for (int i = 0; i < 50; i++) {                  /* rheostat, 224 B */
        fact_hdbzq[i * 56 + 3] = 0;
        fact_hdbzq[i * 56 + 4] = 0;
        fact_hdbzq[i * 56 + 24] = 0;
        fact_hdbzq[i * 56 + 27] = 0;
        fact_hdbzq[i * 56 + 28] = 0;
        fact_hdbzq[i * 56 + 31] = 0;
        fact_hdbzq[i * 56 + 32] = 0;
        fact_hdbzq[i * 56 + 35] = 0;
        fact_hdbzq[i * 56 + 36] = 0;
        fact_hdbzq[i * 56 + 39] = 0;
        if (show_sign == 0) {
            fact_hdbzq[i * 56 + 25] = -31;
            fact_hdbzq[i * 56 + 26] = -7;
            fact_hdbzq[i * 56 + 29] = 31;
            fact_hdbzq[i * 56 + 30] = -7;
            fact_hdbzq[i * 56 + 33] = -15;
            fact_hdbzq[i * 56 + 34] = 7;
            fact_hdbzq[i * 56 + 37] = 14;
            fact_hdbzq[i * 56 + 38] = 7;
        } else if (show_sign == 1) {
            fact_hdbzq[i * 56 + 25] = -31;
            fact_hdbzq[i * 56 + 26] = -7;
            fact_hdbzq[i * 56 + 29] = 31;
            fact_hdbzq[i * 56 + 30] = -7;
            fact_hdbzq[i * 56 + 33] = -31;
            fact_hdbzq[i * 56 + 34] = 3;
            fact_hdbzq[i * 56 + 37] = 31;
            fact_hdbzq[i * 56 + 38] = 3;
        }
    }
    for (int i = 0; i < 200; i++) {                 /* voltmeter, 144 B */
        *(Str32*)(void*)(fact_3_15vbiao + i * 36) = "";
        fact_3_15vbiao[i * 36 + 9] = 0;
        fact_3_15vbiao[i * 36 + 1] = 0;
        fact_3_15vbiao[i * 36 + 2] = 0;
        *(double*)(fact_3_15vbiao + i * 36 + 4) = 990.0;
        *(double*)(fact_3_15vbiao + i * 36 + 6) = 4000.0;
        fact_3_15vbiao[i * 36 + 8] = 0;
        fact_3_15vbiao[i * 36 + 10] = 0;
        fact_3_15vbiao[i * 36 + 13] = 0;
        fact_3_15vbiao[i * 36 + 16] = 0;
        fact_3_15vbiao[i * 36 + 19] = 0;
        fact_3_15vbiao[i * 36 + 30] = 0;
        fact_3_15vbiao[i * 36 + 31] = 0;
        fact_3_15vbiao[i * 36 + 22] = 0;
        fact_3_15vbiao[i * 36 + 23] = 0;
        fact_3_15vbiao[i * 36 + 24] = 0;
        fact_3_15vbiao[i * 36 + 25] = 0;
        fact_3_15vbiao[i * 36 + 26] = 0;
        fact_3_15vbiao[i * 36 + 27] = 0;
        fact_3_15vbiao[i * 36 + 28] = 0;
        fact_3_15vbiao[i * 36 + 29] = 0;
        initPuTongFuTeBiaoJieXianZhu(i);
    }
    for (int i = 0; i < 200; i++) {                 /* ammeter, 144 B */
        *(Str32*)(void*)(fact_06_3abiao + i * 36) = "";
        fact_06_3abiao[i * 36 + 1] = 0;
        fact_06_3abiao[i * 36 + 2] = 0;
        *(double*)(fact_06_3abiao + i * 36 + 4) = 0.025;
        *(double*)(fact_06_3abiao + i * 36 + 6) = 0.1;   /* @0x5CD208 (fixed 2026-12-19; was -0.000189) */
        fact_06_3abiao[i * 36 + 8] = 0;
        fact_06_3abiao[i * 36 + 9] = 0;
        fact_06_3abiao[i * 36 + 10] = 0;
        fact_06_3abiao[i * 36 + 13] = 0;
        fact_06_3abiao[i * 36 + 16] = 0;
        fact_06_3abiao[i * 36 + 19] = 0;
        fact_06_3abiao[i * 36 + 30] = 0;
        fact_06_3abiao[i * 36 + 31] = 0;
        fact_06_3abiao[i * 36 + 22] = 0;
        fact_06_3abiao[i * 36 + 23] = 0;
        fact_06_3abiao[i * 36 + 24] = 0;
        fact_06_3abiao[i * 36 + 25] = 0;
        fact_06_3abiao[i * 36 + 26] = 0;
        fact_06_3abiao[i * 36 + 27] = 0;
        fact_06_3abiao[i * 36 + 28] = 0;
        fact_06_3abiao[i * 36 + 29] = 0;
        initPuTongAnPeiBiaoJieXianZhu(i);
    }
    for (int i = 0; i < 500; i++) {                 /* resistors, 80 B: +4 kept */
        dianzu[i * 20 + 0] = 0;
        dianzu[i * 20 + 2] = 0;
        dianzu[i * 20 + 3] = 0;
        dianzu[i * 20 + 4] = 0;
        dianzu[i * 20 + 5] = 0;
        dianzu[i * 20 + 6] = 0;
        dianzu[i * 20 + 7] = 0;
        dianzu[i * 20 + 8] = 0;
        dianzu[i * 20 + 9] = 0;
        dianzu[i * 20 + 10] = 0;
        dianzu[i * 20 + 11] = 0;
        dianzu[i * 20 + 12] = 0;
        dianzu[i * 20 + 13] = 0;
        dianzu[i * 20 + 14] = 0;
        dianzu[i * 20 + 15] = 0;
        dianzu[i * 20 + 16] = 0;
        dianzu[i * 20 + 17] = 0;
        dianzu[i * 20 + 18] = 0;
        dianzu[i * 20 + 19] = 0;
    }
    myallbl.clear();
    for (int i = 0; i < 10; i++) {                  /* function graphs, 384 B */
        if (fun_graph[i * 96 + 17] == 1)
            fun_graph_map[i] = 0;
        fun_graph[i * 96 + 8] = -1;
        fun_graph[i * 96 + 10] = 0x00FF0000;
        fun_graph[i * 96 + 16] = 2;
        ((char*)fun_graph)[i * 384 + 60] = 1;
        ((char*)fun_graph)[i * 384 + 44] = 1;
        ((char*)fun_graph)[i * 384 + 45] = 1;
        ((char*)fun_graph)[i * 384 + 52] = 1;
        *(double*)(fun_graph + i * 96 + 2) = 1.0;   /* @0x5CD3B0 (fixed 2026-12-19; was 0.00857) */
        *(float*)(fun_graph + i * 96 + 5) = 30.0f;
        *(float*)(fun_graph + i * 96 + 6) = -60.0f;
        *(float*)(fun_graph + i * 96 + 7) = 60.0f;
        fun_graph[i * 96 + 17] = 0;
        *(double*)(fun_graph + i * 96 + 0) = 1.0;
        *(float*)(fun_graph + i * 96 + 4) = 30.0f;
        fun_graph[i * 96 + 9] = 0;
        *(Str32*)(void*)(fun_graph + i * 96 + 12) =
            GB("\xcd\xf8\xb8\xf1");        /* GBK "网格" */
        *(Str32*)(void*)(fun_graph + i * 96 + 14) =
            GB("\xb1\xea\xb3\xdf");        /* GBK "标尺" */
        fun_graph[i * 96 + 21] = 2;
        for (int k = 0; k < 5; k++) {
            fun_graph[i * 96 + 22 + k] = 0xFF000000;
            fun_graph[i * 96 + 27 + k] = 1;
            fun_graph[i * 96 + 42 + k] = 0;
            *(Str32*)(void*)(fun_graph + i * 96 + 32 + k) =
                GB("\xce\xde\xb1\xe4\xc1\xbf");  /* GBK "无变量" */
            *(double*)(fun_graph + i * 96 + 48 + 2 * k) = 0;
            *(double*)(fun_graph + i * 96 + 58 + 2 * k) = 0;
            fun_graph[i * 96 + 68 + k] = 0;
            *(Str32*)(void*)(fun_graph + i * 96 + 37 + k) =
                GB("\xce\xde\xb1\xe4\xc1\xbf");  /* GBK "无变量" */
            *(double*)(fun_graph + i * 96 + 74 + 2 * k) = 0;
            *(double*)(fun_graph + i * 96 + 84 + 2 * k) = 0;
        }
        *(double*)(fun_graph + i * 96 + 94) = 0;
    }
    for (int i = 0; i < 200; i++) {
        bmp_fact_two_obj[i] = 0;
        PIC(i).img = 0;
        PIC(i).flag = 0;
        PIC(i).x = 0;
        PIC(i).y = 0;
    }
    myallcx.clearmyallcx();
}

/* judge_name's six scan arrays (8fR) — the name-uniqueness check's targets.
 * ALL SIX now live in the globals area (fact_two_obj + fact_dcjdq at the
 * top; fact_hdbzq moved up in 8fa; fact_3_15vbiao/fact_06_3abiao in 8fg;
 * fact_ddszkg in 8fp — the create-family + the init functions +
 * procLongPress need them above this point). Sizes verified against the
 * vendor .bss: fact_ddszkg 5200 B (50 × 104). */

/* judge_name — @0x5900d0 (588 B) — the name-availability check the
 * createDianLing name-uniqueness loop polls. THE MACHINE: it scans SIX
 * object arrays; for each it GATES on the FIRST entry's scan-flag — the
 * s0 pointer is advanced ONLY on the flag==0 path, which exits the array,
 * so the gate is entry[0]'s flag (set iff the array holds any object; the
 * create* family fills slots contiguously from 0) — then compares `name`
 * against every entry's name (@+0) via QString::operator==
 * (_ZeqRK7QStringS1_). Returns 1 if any entry matches (the name is taken —
 * the `li v0,1` @0x5902f8), 0 if not (the `move v0,zero` @0x5902f4). The
 * per-array (count, stride, flag-offset), verified from the six unrolled
 * loops: fact_two_obj (200, 312, +8), fact_ddszkg (50, 104, +12),
 * fact_dcjdq (50, 136, +12), fact_hdbzq (50, 224, +12), fact_3_15vbiao
 * (200, 144, +32), fact_06_3abiao (200, 144, +32). The table below is
 * behaviourally identical to the vendor's six unrolled loops (the gate is
 * constant during a scan — entry[0]'s flag — so checking it once per array
 * ≡ the machine re-checking it each iteration). */
int judge_name(const QString& name)
{
    /* @0x5900d0 (588 B), 2026-12-18 (Ghidra + objdump). Six scans in
     * this order; each stops at the FIRST entry whose in-use flag is 0
     * and returns 1 if an in-use entry's name (QString at +0) equals
     * name. The old form tested only entry 0's flag and then compared
     * every entry, including stale names in freed slots.
     * Array (count, stride in ints, flag index): fact_two_obj (200, 78,
     * 2), fact_ddszkg (50, 26, 3), fact_dcjdq (50, 34, 3), fact_hdbzq
     * (50, 56, 3), fact_3_15vbiao (200, 36, 8), fact_06_3abiao (200,
     * 36, 8). Codegen: same size (588 B); the vendor's loop counter
     * steps by 1 where ours steps by the stride (IV choice; probably
     * struct-typed arrays in the vendor source). */
#define JUDGE_SCAN(arr, count, stride, flag) \
    for (int i = 0; i < (count); i++) { \
        if ((arr)[i * (stride) + (flag)] == 0) \
            break; \
        if (*(Str32*)&(arr)[i * (stride)] == name) \
            return 1; \
    }
    for (int i = 0; i < 200; i++) {
        if (FOBJ(i).flag == 0)
            break;
        if (FOBJ(i).name == name)
            return 1;
    }
    JUDGE_SCAN(fact_ddszkg, 50, 26, 3)
    JUDGE_SCAN(fact_dcjdq, 50, 34, 3)
    JUDGE_SCAN(fact_hdbzq, 50, 56, 3)
    JUDGE_SCAN(fact_3_15vbiao, 200, 36, 8)
    JUDGE_SCAN(fact_06_3abiao, 200, 36, 8)
#undef JUDGE_SCAN
    return 0;
}

#define GBK_DIANCI_JIDIANQI \
    "\xb5\xe7\xb4\xc5\xbc\xcc\xb5\xe7\xc6\xf7" /* 电磁继电器 @0x5CE9FC */

#define GBK_DIANCI_JIDIANQI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xb4\xc5\xbc\xcc" \
    "\xb5\xe7\xc6\xf7\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb" \
    "\xa1\xa3" /* 实验室中的电磁继电器已经用完了。 @0x5D1244 */

/* One fact_dcjdq relay record (136 B). */
struct DcjObj {
    Str32 name;          /* +0 */
    int     x, y;        /* +4/+8 */
    int     flag;        /* +12 */
    int     w16;         /* +16 */
    int     w20;         /* +20 */
    double  d24, d32;    /* +24/+32 */
    int     w40[24];     /* +40..+135 (word k at +40 + 4k) */
};
static_assert(sizeof(DcjObj) == 136, "layout of the device record");
#define DCJ(i)      ((*(DcjObj (*)[50])fact_dcjdq)[i])

/* @0x532F44: the 电磁继电器 (relay, a fact_dcjdq record). Six junction
 * ids; no dialog. Notes 16 §82. */
int VLECanvasView::createJiDianQi()
{
    int i;
    int* p = &DCJ(0).flag;
    for (i = 0; i < 50; i++, p += 34)
        if (*p == 0)
            break;
    if (i >= 49) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DIANCI_JIDIANQI_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    DCJ(i).x = m_icoords576[2];
    DCJ(i).y = m_icoords576[3];
    DCJ(i).name = GB(GBK_DIANCI_JIDIANQI);
    just_obj_no = i;
    DCJ(i).d24 = 1.0;
    int jd = jie_dot_no;
    DCJ(i).w20 = 0;
    DCJ(i).w40[13] = jd + 6;            /* +92 */
    DCJ(i).w40[7] = jd + 4;             /* +68 */
    DCJ(i).w40[3] = jd + 2;             /* +52 */
    DCJ(i).d32 = 0.1;
    DCJ(i).w40[6] = jd + 3;             /* +64 */
    jie_dot_no = jd + 6;
    DCJ(i).flag = 1;
    DCJ(i).w40[0] = jd + 1;             /* +40 */
    creat_key = 0;
    DCJ(i).w40[10] = jd + 5;            /* +80 */
    return 1;
}
#define GBK_SHUIWEIJI \
    "\xcb\xae\xce\xbb\xbc\xc6" /* 水位计 @0x5D160C — the water-level gauge name */

#define GBK_SHUIWEIJI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xcb\xae\xce\xbb\xbc\xc6" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的水位计已经用完了。 @0x5D15EC (已经用完了) */

/* @0x551AEC: the 水位计 (type 84), named 水位计N. Picture: a copy of bmp_shuiweiji. Capacity bound 199 (not 198). Notes 16 §84. */
int VLECanvasView::createShuiWeiJi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 199) {                    /* vendor: 199 here, not 198 */
        NK2MessageBox::warning(this, QString(""), GB(GBK_SHUIWEIJI_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    int n;
    for (n = 1; judge_name(GB(GBK_SHUIWEIJI) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_SHUIWEIJI) + QString::number(n, 10);
    /* vendor: the type and palette stores follow the name (after the
     * judge_name loop); only x/y come before it */
    FOBJ(i).pal[3] = -34;
    FOBJ(i).pal[36] = 36;
    FOBJ(i).pal[0] = -11;
    FOBJ(i).pal[38] = 36;
    FOBJ(i).pal[2] = -11;
    FOBJ(i).type = 84;
    FOBJ(i).pal[45] = 26;
    FOBJ(i).pal[39] = 26;
    FOBJ(i).pal[46] = 36;
    FOBJ(i).pal[17] = -34;
    FOBJ(i).pal[35] = 36;
    FOBJ(i).pal[47] = 26;
    FOBJ(i).pal[18] = 11;
    FOBJ(i).pal[41] = 36;
    FOBJ(i).pal[42] = 26;
    FOBJ(i).pal[43] = 26;
    FOBJ(i).pal[19] = -34;
    FOBJ(i).pal[44] = 36;
    FOBJ(i).pal[40] = 26;
    FOBJ(i).pal[32] = 26;
    FOBJ(i).pal[33] = 36;
    FOBJ(i).pal[34] = 26;
    FOBJ(i).pal[37] = 26;
    FOBJ(i).pal[1] = -34;
    FOBJ(i).pal[16] = 11;
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).d232 = 1e-80;
    FOBJ(i).d264 = 9.0;
    FOBJ(i).d256 = 2.0;
    just_obj_no = i;
    FOBJ(i).flag = 1;
    FOBJ(i).jd[2] = jd + 3;
    jie_dot_no = jd + 3;
    FOBJ(i).w16 = 1;
    FOBJ(i).jd[1] = jd + 2;
    creat_key = 0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_shuiweiji.copy();
    return 1;
}
#define GBK_WENDUJI \
    "\xce\xc2\xb6\xc8\xbc\xc6" /* 温度计 @0x5D15E4 — the thermometer name */

#define GBK_WENDUJI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xce\xc2\xb6\xc8\xbc\xc6" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的温度计已经用完了。 @0x5D15C4 (已经用完了) */

/* @0x5511D8: the 温度计 (type 85), named 温度计N. Picture: a copy of bmp_wenduji. Capacity bound 199 (not 198). Notes 16 §84. */
int VLECanvasView::createWenDuJi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 199) {                    /* vendor: 199 here, not 198 */
        NK2MessageBox::warning(this, QString(""), GB(GBK_WENDUJI_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    int n;
    for (n = 1; judge_name(GB(GBK_WENDUJI) + QString::number(n, 10)); n++)
        ;
    FOBJ(i).name = GB(GBK_WENDUJI) + QString::number(n, 10);
    /* vendor: the type and palette stores follow the name (after the
     * judge_name loop); only x/y come before it */
    FOBJ(i).pal[34] = 26;
    FOBJ(i).pal[40] = 26;
    FOBJ(i).pal[32] = 26;
    FOBJ(i).pal[42] = 26;
    FOBJ(i).pal[41] = 69;
    FOBJ(i).pal[36] = 69;
    FOBJ(i).pal[45] = 26;
    FOBJ(i).pal[38] = 69;
    FOBJ(i).pal[1] = -55;
    FOBJ(i).pal[39] = 26;
    FOBJ(i).type = 85;
    FOBJ(i).pal[33] = 69;
    FOBJ(i).pal[17] = 57;
    FOBJ(i).pal[46] = 69;
    FOBJ(i).pal[35] = 69;
    FOBJ(i).pal[47] = 26;
    FOBJ(i).pal[43] = 26;
    FOBJ(i).pal[2] = 26;
    FOBJ(i).pal[19] = 57;
    FOBJ(i).pal[16] = 26;
    FOBJ(i).pal[44] = 69;
    FOBJ(i).pal[3] = -55;
    FOBJ(i).pal[0] = 26;
    FOBJ(i).pal[37] = 26;
    FOBJ(i).pal[18] = 26;
    int jd = jie_dot_no;
    FOBJ(i).w16 = 1;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    just_obj_no = i;
    FOBJ(i).flag = 1;
    FOBJ(i).d256 = -15.0;
    FOBJ(i).d232 = 1e-80;
    FOBJ(i).d264 = 25.0;
    creat_key = 0;
    FOBJ(i).jd[0] = jd + 1;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_wenduji.copy();
    return 1;
}
#define GBK_XIANQUAN_CHITIE \
    "\xcf\xdf\xc8\xa6\xd3\xeb\xb4\xc5\xcc\xfa" /* 线圈与磁铁 @0x5CE6C0 — the coil-and-magnet name */

#define GBK_XIANQUAN_CHITIE_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xcf\xdf\xc8\xa6\xba\xcd\xb4\xc5\xcc\xfa" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中线圈和磁铁已经用完了。 @0x5D12CC — note: 实验室中 (no 的)
     * and 和 (not 与) — the vendor's literal wording */

/* @0x534FF0: the 线圈与磁铁 (type 91). Picture: a copy of bmp_xianquan0. Notes 16 §84. */
int VLECanvasView::createXianQuanChiTie()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_XIANQUAN_CHITIE_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[0] = 20;
    FOBJ(i).pal[32] = 22;
    FOBJ(i).pal[33] = 22;
    FOBJ(i).pal[34] = 22;
    FOBJ(i).pal[35] = 22;
    FOBJ(i).pal[16] = 20;
    FOBJ(i).pal[36] = 22;
    FOBJ(i).pal[1] = -15;
    FOBJ(i).pal[37] = 22;
    FOBJ(i).pal[38] = 22;
    FOBJ(i).pal[2] = 20;
    FOBJ(i).pal[39] = 22;
    FOBJ(i).pal[3] = -15;
    FOBJ(i).pal[40] = 22;
    FOBJ(i).pal[18] = 20;
    FOBJ(i).pal[41] = 22;
    FOBJ(i).pal[44] = 22;
    FOBJ(i).type = 91;
    FOBJ(i).pal[43] = 22;
    FOBJ(i).pal[45] = 22;
    FOBJ(i).pal[46] = 22;
    FOBJ(i).pal[17] = 11;
    FOBJ(i).pal[42] = 22;
    FOBJ(i).pal[47] = 22;
    FOBJ(i).pal[19] = 11;
    FOBJ(i).name = GB(GBK_XIANQUAN_CHITIE);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).w16 = 0;
    jie_dot_no = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).d240 = 0.0;
    FOBJ(i).d232 = 1.0;
    FOBJ(i).d264 = 6.0;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).d256 = 98.0;
    FOBJ(i).jd[1] = jd + 2;
    just_obj_no = i;
    FOBJ(i).d272 = 6.0;
    creat_key = 0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_xianquan0.copy();
    return 1;
}
/* the GENERIC device-full message (@0x5D1290 — the same bytes as
 * GBK_JIULIUFADIJI_FULL below; defined here because the 8fM functions
 * precede the 8fK block) */
#define GBK_DEVICE_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc6\xf7\xbc\xfe" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"

#define GBK_ZHILIU_DIANDONGJI \
    "\xd6\xb1\xc1\xf7\xb5\xe7\xb6\xaf\xbb\xfa" /* 直流电动机 @0x5D12AC */

/* @0x534608: the 直流电动机 (type 94). Picture: a blank QImage. Also bumps the +580 counter. Notes 16 §84. */
int VLECanvasView::createZhiLiuDianDongJi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DEVICE_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).type = 94;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[32] = 41;
    FOBJ(i).pal[47] = 28;
    FOBJ(i).pal[0] = 1;
    FOBJ(i).pal[3] = 36;
    FOBJ(i).pal[18] = -6;
    FOBJ(i).pal[33] = 28;
    FOBJ(i).pal[34] = 41;
    FOBJ(i).pal[35] = 28;
    FOBJ(i).pal[37] = 28;
    FOBJ(i).pal[1] = 36;
    FOBJ(i).pal[38] = 41;
    FOBJ(i).pal[39] = 28;
    FOBJ(i).pal[40] = 41;
    FOBJ(i).pal[36] = 41;
    FOBJ(i).pal[41] = 28;
    FOBJ(i).pal[42] = 41;
    FOBJ(i).pal[44] = 41;
    FOBJ(i).pal[46] = 41;
    FOBJ(i).pal[45] = 28;
    FOBJ(i).pal[2] = 1;
    FOBJ(i).pal[17] = 47;
    FOBJ(i).pal[16] = -6;
    FOBJ(i).pal[19] = 47;
    FOBJ(i).pal[43] = 28;
    FOBJ(i).name = GB(GBK_ZHILIU_DIANDONGJI);
    int jd = jie_dot_no;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).d232 = 1.0;
    FOBJ(i).d272 = 0.0;
    FOBJ(i).w16 = 0;
    FOBJ(i).d240 = 0.0;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).d256 = 0.0;
    FOBJ(i).d264 = 5.0;
    FOBJ(i).jd[0] = jd + 1;
    just_obj_no = i;
    creat_key = 0;
    QImage* img = new QImage;           /* a blank picture */
    m_icoords576[1]++;                  /* +580 */
    bmp_fact_two_obj[i] = img;
    return 1;
}

#define GBK_ZHILIU_FADIANJI \
    "\xd6\xb1\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa" /* 直流发电机 @0x5CE904 */

/* @0x53411C: the 直流发电机 (type 95). Picture: a blank QImage. Also bumps the +580 counter. Notes 16 §84. */
int VLECanvasView::createZhiLiuFaDianJi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DEVICE_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).type = 95;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[32] = 41;
    FOBJ(i).pal[47] = 28;
    FOBJ(i).pal[0] = 1;
    FOBJ(i).pal[3] = 36;
    FOBJ(i).pal[18] = -6;
    FOBJ(i).pal[33] = 28;
    FOBJ(i).pal[34] = 41;
    FOBJ(i).pal[35] = 28;
    FOBJ(i).pal[37] = 28;
    FOBJ(i).pal[1] = 36;
    FOBJ(i).pal[38] = 41;
    FOBJ(i).pal[39] = 28;
    FOBJ(i).pal[40] = 41;
    FOBJ(i).pal[36] = 41;
    FOBJ(i).pal[41] = 28;
    FOBJ(i).pal[42] = 41;
    FOBJ(i).pal[44] = 41;
    FOBJ(i).pal[46] = 41;
    FOBJ(i).pal[45] = 28;
    FOBJ(i).pal[2] = 1;
    FOBJ(i).pal[17] = 47;
    FOBJ(i).pal[16] = -6;
    FOBJ(i).pal[19] = 47;
    FOBJ(i).pal[43] = 28;
    FOBJ(i).name = GB(GBK_ZHILIU_FADIANJI);
    int jd = jie_dot_no;
    FOBJ(i).w16 = 0;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).d240 = 0.0;
    creat_key = 0;
    FOBJ(i).d256 = 0.0;
    FOBJ(i).d264 = 5.0;
    FOBJ(i).d272 = 5.0;
    FOBJ(i).flag = 1;
    FOBJ(i).d232 = 1.0;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    FOBJ(i).jd[0] = jd + 1;
    QImage* img = new QImage;           /* a blank picture */
    m_icoords576[1]++;                  /* +580 */
    bmp_fact_two_obj[i] = img;
    return 1;
}
/* @0x53259C (1196 B): a 注释 (note box). Claims a zhu_shi_s record
 * (100 × 56 B; flag +0, x/y +4/+8, the text lines +48), clears its
 * lines and opens vleNoteEdit on it (vleNoteEdit reads just_obj_no).
 * The vendor writes 0 to the flag here, not 1 (statement order after
 * clear() is what matches the register allocation). Notes 16 §78. */
int VLECanvasView::createZhuShi()
{
    int i;
    int* p = &ZSS(0).flag;
    for (i = 0; i < 100; i++, p += 14)
        if (*p == 0)
            break;
    if (i >= 98) {
        NK2MessageBox::warning(this, QString(""),
            GB("\xc4\xfa\xd2\xd1\xbe\xad\xca\xb9\xd3\xc3\xcd\xea\xc1\xcb" "100"
               "\xb8\xf6\xd7\xa2\xca\xcd\xbf\xf0\xa1\xa3"),   /* 您已经使用完了100个注释筐。 (sic) */
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    ZSS(i).lines.clear();
    ZSS(i).x = m_icoords576[2];
    just_obj_no = i;
    ZSS(i).y = m_icoords576[3];
    ZSS(i).flag = 0;
    vleNoteEdit dlg(parentWidget(), "");
    dlg.exec();
    creat_key = 0;
    return 1;
}

#define GBK_JIULIUFADIANJI \
    "\xbd\xbb\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa" /* 交流发电机 @0x5CE8F8 */

#define GBK_JIULIUFADIJI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc6\xf7\xbc\xfe" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的器件已经用完了。 @0x5D1290 — the GENERIC device warning */

#define GBK_ERJI_GUAN \
    "\xb6\xfe\xbc\xab\xb9\xdc" /* 二极管 @0x5D1268 — the diode name */

#define GBK_ERJI_GUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb6\xfe\xbc\xab" \
    "\xb9\xdc\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb" \
    "\xa1\xa3" /* 实验室中的二极管已经用完了。 @0x5D121C */

#define GBK_HEIHEZI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xba\xda\xba\xd0" \
    "\xd7\xd3\xd2\xd1\xbe\xad\xca\xb9\xd3\xc3\xcd\xea\xc1\xcb" \
    "\xa1\xa3" /* 实验中的黑盒子已经使用完了。 @0x5D11E0 */

int VLECanvasView::createHeiHeZi()
{
    /* @0x532328 (628 B — DECODED, 8fI REAL): the heihezi[] slot probe.
     * THE MACHINE: for (v1 = heihezi; v1 != heihezi+2800; v1 += 28)
     * — the FIRST free slot (flag@+0 == 0) → { make_heihezi = 1
     * (@0x532388); old_x = word584; old_y = word588; heihezi_x1 =
     * word584; heihezi_y1 = word588 (the raw m_coords576 words — the
     * type-confusion pattern); return 1 }; the array full → the
     * warning: NK2MessageBox::warning(this, "" , GB("实验中的黑盒子
     * 已经使用完了。" GBK @0x5D11E0), null×3, 0, -1) — the caption/
     * text slot pair ("" @sp+44, tr @sp+40 — the two destructor runs
     * @0x532428/0x532470 prove both constructed); then return 0. */
    int i;
    for (i = 0; i < 100; i++)
        if (heihezi[i * 7] == 0)       /* the in-use flag */
            break;
    if (i >= 100) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_HEIHEZI_FULL),
                               QString(), QString(), QString(),
                               0, -1);
        return 0;   /* traced 2026-12-18 (0x5324DC: move v0,zero) */
    }
    make_heihezi = 1;
    heihezi_x1 = m_icoords576[2];      /* +584 — raw */
    heihezi_y1 = m_icoords576[3];      /* +588 — raw */
    old_x = m_icoords576[2];
    old_y = m_icoords576[3];
    return 1;
}
/* @0x5319E0 (1572 B): a 图片 object. Claims a pic record (200 × 16 B:
 * QImage* +0, x/y +4/+8, flag +12), lets the user pick a picture under
 * VLE_PICTURE_DIR and loads it. Notes 16 §78. */
extern QString VLE_PICTURE_DIR;   /* vlfile.cpp, 0x6484AC */
int VLECanvasView::createTuPian()
{
    int i;
    for (i = 0; i < 200; i++)
        if (PIC(i).flag == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            GB("\xc4\xfa\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0"
               "\xb5\xc4\xcd\xbc\xc6\xac\xb6\xd4\xcf\xf3\xa1\xa3"),   /* 您已经用完了实验室中的图片对象。 */
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    /* The vendor opens its NMFileBrowser on the lab's picture folder (single selection,
     * "选择图片"). The port uses the picture folder with a plain file dialog until the
     * browser is ported. */
    QString path = QFileDialog::getOpenFileName(this, GB("\xd1\xa1\xd4\xf1\xcd\xbc\xc6\xac"),
                                                VLE_PICTURE_DIR,
                                                QString::fromLatin1("*.bmp *.png *.gif *.jpg"));
    if (!path.isEmpty()) {
        QImage* img = new QImage;
        PIC(i).img = img;
        img->load(path);
        PIC(i).flag = 1;
        PIC(i).x = m_icoords576[2];
        PIC(i).y = m_icoords576[3];
        just_obj_no = i;
    } else {
        adjust_key = 0;
        adjustObject(0);
    }
    creat_key = 0;
    return 1;
}

void VLECanvasView::changePictureOrSymbol()
{
    /* @0x5267fc (180 B — DECODED, 8fE REAL): the show_sign TOGGLE + the
     * pici loop + the redraw tail. THE MACHINE: if (show_sign != 0) →
     * path B @0x5268a8 { show_sign = 0 (the delay-slot store @0x5268ac);
     * b → the loop }; else { show_sign = 1 (@0x526840); fall into the
     * loop } — both paths run the SAME loop: for (i = 0; i < 200; ) {
     * f8 = fact_two_obj[i].field8 (s1 = fact_two_obj+8, +312/iter — the
     * stride-312 entries); i++; if (f8 == 0) → break (the delay-slot s1
     * advance is dead on this path); make_fact_two_obj_pic(i) (the 8fr
     * CORRECTION: a0 = i is LIVE — _Z21make_fact_two_obj_pici = the
     * 21-char name + the int param); if (i == 200) → break; } redraw(this) (tail
     * @0x526884). The skeleton's loop (the machine's rotated form
     * normalized): */
    if (show_sign == 0)
        show_sign = 1;
    else
        show_sign = 0;
    for (int i = 0; i < 200; i++) {
        if (FOBJ(i).flag == 0)   /* +8 */
            break;
        make_fact_two_obj_pic(i);   /* 8fr CORRECTION: a0 = i is LIVE — the
                                     * mangled _Z21...pici = the 21-char name
                                     * + the int param (the old "DEAD" reading
                                     * was the misparse) */
    }
    redraw();   /* the tail @0x526884 */
}

void VLECanvasView::update_t()
{
    /* @0x52f464 (508 B). The program clock: dt = (clock() - the float
     * base at this+612) / 1000000.0f (de+7132 = 0x5D1BDC; the earlier
     * "2.0f" note read 0x5D1BD8), i.e. seconds. dt is added to the time
     * variable myallbl.b[0] (its value text, via toDouble and
     * QString::number 'g' 6) and to the double at +376 of every live
     * fun_graph record (flag +68, at most 10). Then the base becomes
     * the new clock() and stepRepaint() is emitted. The vendor's
     * a0 = fun_graph+3908 is the loop's end pointer. Checked against
     * the disassembly only. */
    float now = (float)clock();
    float dt = (now - m_reserved612) / 1000000.0f;
    myallbl.b[0].value = QString::number(myallbl.b[0].value.toDouble() + dt);
    for (int n = 0; n < 10; n++) {
        int* g = fun_graph + n * 96;
        if (g[17] == 0)
            break;
        *(double*)(void*)(g + 94) += dt;
    }
    m_reserved612 = now;
    stepRepaint();
}

void VLECanvasView::haveAdjustedObject()
{
    /* @0x5233a8 (908 B — DECODED REAL 8fm — the adjust dispatcher). THE
     * MACHINE: moving = 0 ([gp-25124] = slot 0x6464BC → 0x64837C — THE
     * ENTRY STORE); x = raw584 ([+584]); if (x <= 0) x = 10 (the store
     * + the register); y = raw588; if (y <= 0) y = 10; the canvas-rect
     * clamps: w = [+84]-[+76]+1, h = [+88]-[+80]+1; if (x >= w) raw584 =
     * w-9; if (y >= h) raw588 = h-9 (the registers keep the OLD values —
     * the case paths RE-READ the memory, so the clamped values are what
     * the cases store). THEN the adjust_key dispatch (the delay-slot
     * slti tricks: the >= 56 path's bnez carries v0 = (ak < 82) in its
     * delay slot — ak >= 82 → the fact path):
     * - ak ∈ {1, 2} (the < 9 chain's ak-1 <u 2 test) → FACT
     * - ak ∈ {3..8, 9..11, 13..51} → RETURN (no-op)
     * - ak == 12 → fact_hdbzq[jon]: +4 = raw584-d_x, +8 = raw588-d_y
     *   (the 224-stride: jon<<8 - jon<<5)
     * - ak ∈ {52..55} → FACT
     * - ak >= 82 → FACT
     * - ak == 71 → fact_ddszkg[jon]: +4/+8 (the 104-stride: ((16j-4j)+j)<<3)
     * - ak ∈ {56..70} → FACT (the constant sltiu v0,1,2 quirk — always
     *   taken; 71 checked first)
     * - ak == 81 → fact_dcjdq[jon]: +4/+8 (the 136-stride: jon<<7+jon<<3)
     * - ak ∈ {72..80} → RETURN
     * FACT (52344c): fact_two_obj[jon]: +20 = raw584-d_x, +24 = raw588-d_y
     * (G1 = [gp-24960] → d_x @0x648370; G2 = [gp-29204] → d_y @0x648374;
     * the 312-stride). THE DEAD BLOCKS (documented, NOT reproduced —
     * unreachable through the live edges): ak == 1000 → zhu_shi_s+56j
     * (the ak>=82 → FACT edge preempts); ak >= 1001 → pic+16j; ak ∈
     * [91,96) → FACT; ak == 41 → fact_3_15vbiao+144j; ak == 51 →
     * fact_06_3abiao+144j; the 523524 chain internals (<13, <42). The
     * dead cases corroborate the array sizes (zhu_shi_s 5600 = 100×56,
     * pic 3200 = 200×16). The case paths all RE-READ just_obj_no and
     * raw584/588 from memory. */
    /* REWRITTEN 2026-12-18 from Ghidra's decompile, checked against
     * objdump. The old dispatch was wrong for most keys: it returned for
     * 4..8, sent all of 56..70 and everything >= 82 to fact_two_obj, and
     * lacked the 41/51/1000/4000 cases. The clamp was also off by one
     * (the vendor stores right - left - 9). */
#define HAO_X (m_icoords576[2])   /* +584 — raw584 */
#define HAO_Y (m_icoords576[3])   /* +588 — raw588 */
    moving = 0;
    if (HAO_X <= 0) HAO_X = 10;
    if (HAO_Y <= 0) HAO_Y = 10;
    if (HAO_X >= width()) HAO_X = width() - 10;     /* crect @+76 */
    if (HAO_Y >= height()) HAO_Y = height() - 10;
    int* e;
    switch (adjust_key) {
    case 1: case 2: case 4: case 5: case 6: case 7: case 8:
    case 13: case 14: case 21: case 22: case 23: case 24: case 25:
    case 52: case 53: case 54: case 55: case 61: case 62:
    case 82: case 83: case 84: case 85:
    case 91: case 92: case 93: case 94: case 95:
        e = FTO_I + just_obj_no * 78;     /* 312-B records */
        e[5] = HAO_X - d_x;                         /* +20 */
        e[6] = HAO_Y - d_y;                         /* +24 */
        return;
    case 12:
        e = fact_hdbzq + just_obj_no * 56;       /* 224-B records */
        e[1] = HAO_X - d_x;                         /* +4 (each case stores its own) */
        e[2] = HAO_Y - d_y;
        return;
    case 41:
        e = fact_3_15vbiao + just_obj_no * 36;   /* 144-B records */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 51:
        e = fact_06_3abiao + just_obj_no * 36;   /* 144-B records */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 71:
        e = fact_ddszkg + just_obj_no * 26;      /* 104-B records */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 81:
        e = fact_dcjdq + just_obj_no * 34;       /* 136-B records */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 1000:
        e = zhu_shi_s + just_obj_no * 14;        /* 56-B notes */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 4000:
        PIC(just_obj_no).x = HAO_X - d_x;        /* the pictures */
        PIC(just_obj_no).y = HAO_Y - d_y;
        return;
    default:
        return;
    }
#undef HAO_X
#undef HAO_Y
}

/* The VLStorage pair — defined in vlfile.cpp (the VLStorage round —
 * saveDataToFile @0x464860 1108/1096, readDataFromFile @0x46583C
 * 2416/2060 — both reconstructed there; the externs here link). */
void readDataFromFile(const QString& path, QStringList& list);
void saveDataToFile(const QString& path, QStringList& list);

void VLECanvasView::saveToFile(const QString& listFile, const char* blobFile)
{
    /* @0x541a90 (1668 B — DECODED, 8fF REAL): the TWO-output save. THE
     * MACHINE: if (!blobFile) → the tail; f1 = fopen(blobFile, "wb"
     * @0x5CDA60); long size = 0; char tmp[16] = "/tmp/tmpimg.png"
     * (@0x5CDB18, copied to the stack); if (!f1) → the tail; for (e =
     * pic+12; e != pic+3212;
     * e += 16) { if (!*e) → cleanup; ((QImage*)(e-12))->save(
     * QString(tmp), "PNG" @0x5CDAF4); f2 = fopen(tmp, "rb" @0x5D3A68);
     * if (!f2) → cleanup; fseek END; size = ftell;
     * fseek SET; buf = malloc(size); if (!buf) → cleanup; fread(buf,
     * size, 1, f2); fclose(f2); fwrite(&size, 4, 1, f1); fwrite(buf,
     * size, 1, f1); free(buf); } cleanup: fclose(f1); remove(tmp);
     * THE TAIL (@0x541d08 — even on the !blobFile path):
     * list = the empty QStringList (the vendor's QValueListPrivate
     * construction with the sentinel-data init — the vendor-QT patch
     * pattern); saveDataList(this, &list); saveDataToFile(listFile,
     * &list) (@0x464860 — the vlfile pair); m_bgFlag(+212) = 0
     * (@0x541db4); ~list (the machine's teardown walk = the QValueList
     * dtor — automatic).
     * 2026-12-18 fix (notes 16 §85): the format was misread as "" (it is
     * "PNG" @0x5CDAF4). With "" Qt 2 finds no format and the save fails,
     * so the embedded pictures were not written. */
    if (blobFile) {
        FILE* f1 = fopen(blobFile, "wb");
        long size = 0;
        char tmp[16] = "/tmp/tmpimg.png";
        if (f1) {
            PicObj* e = pic;
            PicObj* end = pic + 200;
            while (e != end) {
                if (e->flag == 0)
                    break;                       /* the B-field NULL → cleanup */
                /* the record's +0 holds a QImage* (openFromFile: rec[0] =
                 * new QImage): lw s1,-12(s2) @0x541B44 → a0. Corrected
                 * 2026-12-20: it called save() on the pointer slot itself. */
                e->img->save(QString(tmp), "PNG");
                FILE* f2 = fopen(tmp, "rb");
                if (!f2)
                    break;
                fseek(f2, 0, SEEK_END);
                size = ftell(f2);
                fseek(f2, 0, SEEK_SET);
                unsigned char* buf = (unsigned char*)malloc(size);
                if (!buf)
                    break;
                fread(buf, size, 1, f2);
                fclose(f2);
                fwrite(&size, 4, 1, f1);         /* the size prefix */
                fwrite(buf, size, 1, f1);        /* the image bytes */
                free(buf);
                e++;
            }
            fclose(f1);
            remove(tmp);
        }
    }
    /* THE TAIL @0x541d08 */
    QStringList list;
    saveDataList(list);
    saveDataToFile(listFile, list);
    m_bgFlag = 0;
}

void VLECanvasView::openFromFile(const QString& listFile, const char* blobFile)
{
    /* @0x535528 (1572 B — DECODED, 8fF REAL): { free_all_data()
     * (@0x535564); new_all_data() (@0x53557c); dianxian_lian1 = 0
     * (@0x5355c8); dianxian[jon*848+816] = 0 (the delay-slot store
     * @0x5355d0 — the stride jon*848); auto_make_dotxy() (@0x5355cc);
     * qt2Resize(m_original, 0, 0) (@0x5355dc); list = the empty QStringList;
     * readDataFromFile(listFile, &list) (@0x46583C @0x535678);
     * readDataList(this, &list) (@0x529834 @0x535690). THE BLOB
     * (Ghidra + objdump, 2026-12-18 — the old reading kept one local
     * QImage and discarded it): only when blobFile != 0; f = fopen(blobFile,
     * "rb"); for each pic[] record (16 B, 200 of them) whose +12 field is
     * set, in order: pic[i]+0 = new QImage; fread the 4-B size; buf =
     * malloc(size) (stop on failure); fread the data; loadFromData(buf,
     * size, "PNG"); free(buf). Then fclose(f).
     * auto_make_dotxy() again (@0x5357d0); doing(this) (@0x5357e8);
     * m_bgFlag = 0 (@0x535804); first_do = 1 (@0x535808 — the global
     * @0x648354); redraw(this) (@0x53580c); ~list (automatic). The
     * fopen-NULL guard: the skeleton keeps one (the machine's check
     * untraced — unobservable). } */
    free_all_data();
    new_all_data();
    dianxian_lian1 = 0;
    dianxian[just_obj_no * 212 + 204] = 0;  /* +816 — the vendor's
                                             * jon×847 + jon = jon×848
                                             * BYTES (the 847+1 split
                                             * AGAIN!) → [base +
                                             * jon×848 + 816]. 8gAW FIX:
                                             * the ×4 was a unit error
                                             * (bytes-vs-ints) — it read
                                             * 4× past the record. */
    auto_make_dotxy();
    qt2Resize(m_original, 0, 0);
    QStringList list;
    readDataFromFile(listFile, list);
    readDataList(list);
    if (blobFile) {
        FILE* f = fopen(blobFile, "rb");
        int size = 0;
        if (f) {
            for (int k = 0; k < 200; k++) {
                PicObj* rec = &pic[k];
                if (rec->flag == 0)
                    break;
                QImage* img = new QImage;
                size = 0;
                rec->img = img;
                fread(&size, 4, 1, f);
                unsigned char* buf = (unsigned char*)malloc(size);
                if (!buf)
                    break;
                fread(buf, size, 1, f);
                rec->img->loadFromData(buf, size, "PNG");
                free(buf);
            }
            fclose(f);
        }
    }
    auto_make_dotxy();
    doing();
    m_bgFlag = 0;
    first_do = 1;
    redraw();
}

void VLECanvasView::readDataList(QStringList& list)
{
    /* 2026-12-18 STATUS: REAL (np1501 notes 16 §47/§48; the multiset
     * differs only in GOT reloads and two inlined no-op stubs). The round
     * comments below predate that; where they say BLOCKED or
     * conditional, the code and §47 are authoritative.
     *
     * @0x529834 (19644 B — THE LIST-ENTRY PARSER); **THE 8gAH
     * STRUCTURAL MAP** (rdl.txt, 4836 lines — the full decode is the
     * multi-round arc; the map below is the REAL round's blueprint):
     *
     * THE SHAPE: **NO file I/O** — it PARSES the QStringList that
     * readDataFromFile already filled (openFromFile's caller). The
     * 622 calls / 4836 lines = a long FLAT sequence of parse blocks
     * (the big-three slots uniformly distributed ~10-33 per 600 lines)
     * — one section per array.
     *
     * THE SLOT TABLE (the dispatcher IDs):
     * - [gp−20468] = 0x55A0E8 (.text) ×192 — **the list-entry accessor
     *   = QValueList<QString>::operator[](uint)** — **RESOLVED 8gAU: the
     *   vendor symbol _ZN10QValueListI7QStringEixEj @0x55A0E8 — NOT
     *   at() — Qt 2.3.10's at() returns a NodePtr!; operator[] DETACHES
     *   (the COW) + returns T& — the transcription uses list[i]**.
     * - [gp−31056] = stub #622 (**selector 336**) ×133 — **the
     *   string→int conversion** (a0 = QString, a1 = 0, a2 = **10** —
     *   the base; the blez-consumed result = the int — toInt(&ok?,10)-
     *   shaped; the exact C form = the REAL round's open question —
     *   atoi(entry)-shaped is the stand-in candidate).
     * - [gp−26524] = **f = QString::operator=** (the 8ft resolution)
     *   ×209.
     * - [gp−24332] = the SHARED-NULL SLOT; [gp−25000] = the FACTORY
     *   (1850); stub #288 = **1851** (the attach variant — the
     *   preamble's lazy-init); [gp−25424] = the DESTRUCTOR (1744) ×14
     *   (the epilogue's detach); [gp−32160] = operator delete (60) ×6.
     * - [gp−24144] = #242 (**2064**) ×30; [gp−28168] = #462 (**1058**)
     *   ×8; [gp−32096] = #681 (**76**) ×4; [gp−24688] = 0x5C2FF4 (.text)
     *   ×3; [gp−27092] = #402 (**1327**) ×2.
     * - **8gAJ's two** (the max-tracker chain): [gp−31772] = 0x644AC4
     *   — **THE MAX-TRACKER DESTINATION** (an externally-initialized
     *   int* slot — readDataList stores the [sp+104] max THERE at
     *   0x52DC78, at the function END; heavy cross-function use:
     *   0x524478 / 0x52E5D4+ / 0x532BA0+ / 0x547DC4+...); [gp−32312] =
     *   0x6448A8 — the tail's per-record call target (0x52DC44:
     *   [gp−32312](i), s1 += 312 = the two_obj stride; also 0x526874 /
     *   0x5334C4 / 0x547E18+...). **8gAL's one**: [gp−29056] =
     *   0x645560 — the 3_15vbiao per-record call (0x52B4B8:
     *   [gp−29056](record counter); **only 3 refs in the whole
     *   binary**: 0x52B4B8 / 0x54FD60 / 0x59175C — both other sites in
     *   the not-yet-decoded regions). **8gAM's one**: [gp−27912] =
     *   0x6459D8 — the 06_3abiao per-record call (0x52B90C; **3 refs**:
     *   0x52B90C / 0x550680 / 0x591814 — the 0x59175C/0x591814 sites
     *   are 46 words apart → the two callbacks are likely a PAIR in
     *   one function).
     * - The preamble's others: [gp−29444] (the 'V' SEARCH — the sb-86
     *   pattern), [gp−20748] (the mid/length), [gp−29944] (the FLOAT
     *   conversion — mov.s-consumed), [gp−29820] (the de−3200 caller),
     *   [gp−30920], [gp−29988] (a global).
     *
     * THE PREAMBLE (0x529878): the shared-null ATTACH (slot → factory
     * 1850 if null → [obj] += 1 — the protect-increment, the dianxian
     * pattern); at(0) → the local (sp+72) + #288(1851) + s0 = [v0+12];
     * the 'V' search ([gp−29444](local, sp+42 {sb 86 'V', sb 0}, −1, 1))
     * + the mid ([gp−20748]) + the FLOAT conversion ([gp−29944] →
     * mov.s $f20) + cvt.d.s + **c.lt.d vs de+3872 = 2.1** — **THE
     * VERSION BRANCH**: x <= 2.1 → 52cec (the main parse); x > 2.1 →
     * 529c8 ([gp−29820](de−3200) + [gp−24688](de+4172) — the alternate
     * path); then the shared-null DETACH (ref--; slot clear +
     * destructor 1744 if null — the repeatable dance ×14).
     *
     * THE COUNT: at(2) → #622(336, base 10) → **blez → 52e2bc** (the
     * DEFAULT-CONSTANT path: li s0,4/a1,4 → b 52a5ac — the tail's
     * constant blocks write the sentinels **−15/15/−21/−16/−17/20/12**
     * into the record fields (+4/+8/+36/+40/+68/+100/+104) — the
     * missing-entry fallbacks).
     *
     * THE SECTION MAP (the array order + the rdl.txt line ranges):
     *   two_obj 324-880 (record 0: name = at(3) → f(record+0);
     *     type = at(4)→+4; flag = at(5)→+8; +12 = at(6); +16 = at(7);
     *     ... — the s0 = base+36 NEGATIVE-offset stores; the record
     *     stride ×312 via the 39<<3 trick; s4 = the record counter,
     *     s3 = the entry cursor (+1 per field))
     *   → hdbzq 884 (8gAJ — the own-count section) → dianxian 1353-
     *   1553 (8gAK — the points section; the record loop 0x52ADB4-
     *   0x52B0A0) → 3_15vbiao 1566-1842 (8gAL — DECODED; the preamble
     *   @0x52B0A4 = ALSO the dianxian count<=0 target AND the loop
     *   fall-through) → 06_3abiao 1843-2119 (8gAM — DECODED: **THE
     *   CLONE** of 3_15vbiao; the preamble @0x52B4F8 = the 3_15vbiao
     *   count<=0 target) → ddszkg 2120-2370 (8gAN — DECODED; the
     *   preamble @0x52B94C = the 06_3abiao count<=0 target) → dcjdq
     *   2371-2650 (8gAO — DECODED; the preamble @0x52BD38 = the ddszkg
     *   count<=0 target) → **note/zhu_shi 2651-3170** (8gAP — FULLY
     *   DECODED: the structure-builder = THE NOTE PARSER; [gp−32236] =
     *   the zhu_shi_s base; the circular 12-B-node refcounted list at
     *   record+48; the preamble @0x52C1BC = the dcjdq count<=0 target)
     *   → heihezi 3171-3323 (8gAQ — DECODED: **7 entries/record** —
     *   6 ints (+0 FLAG, +4..+20) + QString (+24); the preamble
     *   @0x52C9B8 = the note count<=0 target; s1 = base+20, s4 =
     *   base+24; NO tracker, NO callback, NO doubles — the simplest
     *   section) → **SECTION 9 (THREE PHASES) 3324-4350** (8gAQ
     *   DISCOVERY — phase 1: [gp−27840] (594 refs — THE CENTRAL
     *   GLOBAL) count@+0 + the stride-68 do-while (**8gAR — DECODED**);
     *   phase 2: [gp−25260] **stride 384 = THE FUN_GRAPH CANDIDATE** +
     *   [gp−31260] the parallel ptr array + #462(4) + [gp−29568] +
     *   the inner loop (**8gAS — DECODED: the 21-entry header + the
     *   5×10 inner loop + the "true" byte flags + the 512−128 stride
     *   split**); phase 3 =
     *   **THE PIC SECTION + THE MARKER GATES + THE PROGRAM SECTION +
     *   THE VERSION CHECK (8gAR — DECODED: "[图片]"/"[程序]" GBK tags
     *   via #402; 1.0f vs the version float)** →
     *   the tail 4350 (two_obj again + the default-constant blocks).
     *
     * THE BLOCK PATTERN (every section): at(i) → f(local, entry) →
     * [#622 conversion → sw record+X] OR f(record+X, local) — the
     * name fields via f (the +0 QString), the int fields via the
     * conversion + sw.
     *
     * **THE SECTION 1 DETAIL (the two_obj — 8gAI's full re-derivation,
     * rdl.txt 324-880): 65 ENTRIES PER RECORD** (s3 = the entry
     * cursor; s2 = s3 at the record top (0x529D54) + 33 → the Inner-1
     * bound):
     * - name: at(+0) → f(record+0) — the +0 QString.
     * - **9 ints** at(+1..+9) → #622 → record+4 (type), +8 (flag),
     *   +12, +16, +20, +24, +28, +32, **+36** — via the s0 =
     *   base+36 NEGATIVE-offset stores (−32..0(s0)).
     * - **7 doubles** at(+10..+16) → **#242 (2064) = the string→
     *   DOUBLE conversion** ($f0:$f1) → record dbl@232/240/248/256/
     *   264/272/280 (the 7 physics doubles — s0+196..248) — **THE
     *   TYPE-6 ZERO-COPY SPECIAL** (0x52A21C): if the parsed dbl@272
     *   == 0.0 AND type == 6 → dbl@272/276 = dbl@232/236.
     * - **THE FLOAT CHECK** (0x52A264): the preamble's $f20 (c.le.s —
     *   SINGLE precision) vs **de+7128 = 2.0f**: if $f20 <= 2.0 AND
     *   type == 6 → **52DCf0**: if record dbl@232 == **de+3880 = 8.3**
     *   → dbl@232/236 = **de+3888 = 8.333333333333334 (25/3)** (the
     *   unit-conversion default).
     * - at(+17... the cursor arithmetic) → dbl@280 (#242).
     * - **Inner-1** (0x52A2FC): while s3 != s2 (the record-start+33
     *   bound): the int PAIRS at(s3,s3+1) → #622 → record+40..+100
     *   (8 iterations — the s1 = record+44 cursor, −4/0 + 8/iter).
     * - **Inner-2a** (0x52A3B8): 8 iterations (s6 = 8): the pairs →
     *   record+104..+164 (the s1 = record+108 cursor).
     * - **Inner-2b** (0x52A478): 8 iterations: the pairs →
     *   record+168..+228 (the s1 = record+172 cursor).
     * - **THE MAX TRACKER** (0x52A518): [sp+104] = max([sp+104],
     *   record+36) — the +36 (the THIRD endpoint id) max across the
     *   records (the later sections' consumer = the REAL round's
     *   open question).
     * - **THE TYPE SWITCH** (0x52A534): type < 96 (sltiu) → **THE
     *   JUMP TABLE @de+7824** (gp-relative, 96 entries): type 0/3 →
     *   0x52A598 (the no-op — the record-loop continuation); types
     *   1/2/4/5/6/7/... → the SENTINEL DEFAULT BLOCKS (0x52E2xx-
     *   0x52E4xx — the −15/15/−21/−16/−17/20/12/7/−18/16 constants
     *   written into the record fields — e.g. type 7 (0x52A56C):
     *   +36 = −18, +100 = 16, +104 = 7, +4 = −18, +8 = 7, +68 = 16,
     *   +72 = 7, +40 = 7). Type >= 96 → no block.
     * - THE LOOP: s4++ → bne s5(count),s4 → 0x529D50 (the record top);
     *   s0 += 312 (the delay). THE RECORD = 312 B; words 72..77
     *   (+288..+311 — write_answer's A/B/C terminals) NOT written here.
     * - THE COUNT <= 0 PATH (0x52E2BC): li s0,4/a1,4 → b 0x52A5AC —
     *   skips to the NEXT section's start with the entry cursor = 4
     *   (the REAL round's open question).
     *
     * **THE SECTION 2 DETAIL (the hdbzq — 8gAJ's full decode, rdl.txt
     * 884-1372): THE OWN-COUNT SECTION** (unlike section 1's fixed
     * at(2)): the preamble (0x52A5A4): s0 = s3+1 (s3 = section 1's
     * final cursor); count = at(s0) → #622 → **blez → 0x52AD50** (the
     * DIANXIAN preamble — count <= 0 skips the section ENTIRELY, the
     * records untouched); s3 = count. **THE REGISTER ROLES GET REUSED**
     * (section 2: s3 = count, s4 = record counter, s5 = record ptr,
     * s1 = entry cursor, s0 = entry+1 lookahead, s2 = record+156 store
     * cursor — the 0x52A608 init; s5/s2 += 224 per iteration via the
     * 0x52AD44/0x52AD4C delay-slot pair). **24 ENTRIES PER RECORD**
     * (s1 += 24; the record = 224 B):
     * - K=0: name → f(record+0).
     * - K=1..4: ints (#622) → +4/+8/+12/+16.
     * - K=5..11: **7 doubles** (#242) → +24/+32/+40/+48/+56/+64/+72 —
     *   **+20 IS A GAP** (never written).
     * - K=12..16: ints → +80/+84/+88/+92/+96.
     * - K=17..23: ints → +108/+112/+124/+128/+140/+144/+156 — the
     *   GAPS +100/+116/+132/+148 (4 B each); **+160..+223 NEVER
     *   WRITTEN** (the runtime-computed tail — deal_* territory; +108
     *   = the wire-deletion coupling field from 8gAF).
     * - **THE MAX TRACKER** (0x52AD20): [sp+104] = max([sp+104],
     *   record+92) — the K=15 field. **THE FULL LIFECYCLE (8gAJ)**:
     *   init 0x529D44 (before section 1) + 0x52E2C8 (the count<=0
     *   path); updates (the slt/beqz max pattern): two_obj +36
     *   0x52A518, hdbzq +92 0x52AD20, dianxian 0x52B078 (the parsed
     *   value ALSO stored [s3] = record+824 — ONLY when it's a new
     *   max — a conditional store, section-3's open question),
     *   0x52B4CC + 0x52B91C (record+124), 0x52BD08 (the value ALSO
     *   stored record+68), 0x52C18C; **THE CONSUMER = 0x52DC70 (THE
     *   TAIL): the tracker → [gp−31772] (the global int* — 0x52DC78:
     *   sw a1,0(v1)) = THE PUBLISH, then the *[sp+72] refcount--
     *   detach (0x52DC80-0x52Dcb0) — THE FUNCTION END.** The loop
     *   before the consumer (0x52DC34-0x52DC60): [gp−32312](i) per
     *   two_obj record (s1 += 312) — the per-record post-process.
     *
     * **THE SECTION-BOUNDARY FILLER (8gAJ)**: after each section's
     * record block (or right after the count when empty), ONE entry is
     * SKIPPED and the next section's count = at(skip+1) — PROVEN for
     * hdbzq→dianxian (0x52AD50: count_dx = at(s1+1), s1 = the first
     * unconsumed; the same in both the count<=0 and count>0 paths);
     * the two_obj→hdbzq transition (count = at(s3+1)) is consistent
     * IF section 1 ends with s3 = the first unconsumed (= the filler)
     * — the REAL round verifies. **THE FORMAT SO FAR**: [hdr][hdr]
     * [count1][rec1×N1 (65e)][filler][count2][rec2×N2 (24e)][filler]
     * [count3]...
     *
     * **THE SECTION 3 DETAIL (the dianxian — 8gAK's full decode,
     * rdl.txt 1353-1553 / 0x52AD50-0x52B0A0): THE POINTS SECTION** —
     * the preamble: count = at(s1+1) → #622 → **blez → 0x52B0A4** (the
     * 3_15vbiao preamble — count <= 0 skips the section); s4 = count,
     * s7 = base, s5 = 0 (record index), s3 = base+824 (the
     * negative-offset store cursor), s6 = base, s8 = 0. **THE RECORD
     * PTR = s7 + s8 + s5** with s8 += 847 / s5 += 1 per iteration (=
     * 848 — **THE STRIDE SPLIT ACROSS TWO COUNTERS** — a vendor
     * quirk, 0x52B094/0x52B098). Per record (**7 + 2×count entries**;
     * s1 advances 5 + 2×count + 2):
     * - name = at(s1) → f(record+0).
     * - at(s1+1..+3) → #622 → record+4/+8/+12 (via s3: −820/−816/
     *   −812 — +8/+12 = end1/end2, the wire endpoints; the map's +4
     *   sentinel is OVERWRITTEN by the parse — it comes from elsewhere).
     * - at(s1+4) → #622 → **record+816 = the POINT COUNT** — the
     *   blez DELAY SLOT stores it even when <= 0; <= 0 → skip the
     *   points loop (0x52AF2C → 0x52AFE8).
     * - **THE POINTS LOOP** (0x52AF40-0x52AFE4; s0 = record+20, s2 =
     *   the point index REUSED): x = at(s1) → #622 → **[s0−4]**;
     *   y = at(s1+1) → #622 → **[s0]** (the 0x52AFDC delay slot);
     *   s1 += 2; s0 += 8 (the 0x52AFE4 delay slot); **THE BOUND IS
     *   RE-READ FROM record+816 EVERY ITERATION** (0x52AFCC: lw
     *   v1,-8(s3); slt: continue while index < count) — **THE QUIRK:
     *   count > 100 → point 100's x overwrites +816 (the count ITSELF)
     *   and its y overwrites +820 (mode) — the bound then becomes the
     *   stored x value: a SELF-REFERENTIAL OVERFLOW** (the writer
     *   presumably keeps count <= 100; saveDataList verifies).
     * - THE TAIL: at(s1) → #622 → **record+820 (mode)** (−4(s3));
     *   at(s1+1) → #622 → **THE MAX TRACKER (0x52B078): if value >
     *   [sp+104]: record+824 = value (THE CONDITIONAL STORE — only on
     *   a new max; otherwise +824 keeps its old content) AND tracker =
     *   value** [WRONG — 2026-12-18: the store is in the beqz delay
     *   slot, so +824 is always written] — the 8gAJ chain's dianxian site. s1 += 2.
     * - **NEVER WRITTEN: +828..+847** (the index + the write_hls
     *   region — the 8gAC territory).
     *
     * **THE SECTION 4 DETAIL (the 3_15vbiao — 8gAL's full decode,
     * rdl.txt 1566-1842 / 0x52B0A4-0x52B4F4): THE FLAT SECTION** (no
     * inner loops) — the preamble: count = at(s1+1) → #622 → **blez →
     * 0x52B4F8** (the 06_3abiao preamble — count <= 0 skips the
     * section); s2 = count, s1 = [gp−28992] (the base @0x7EDAA8),
     * s3 = 0 (record counter), s4 = base+4, s5 = base. **THE PARALLEL
     * RECORD POINTERS: s1 AND s5 BOTH += 144 per iteration (0x52B4E8/
     * 0x52B4EC) — ALWAYS IN SYNC (s1 == s5) — a vendor quirk** (the
     * name store uses s5, the field stores use s1, the +4 store uses
     * s4 = record+4). **13 ENTRIES PER RECORD** (s0 += 13 at
     * 0x52B498; the record = 144 B):
     * - s0+0: name → f(s5 = record+0).
     * - s0+1: int → +4 ([s4]).  s0+2: int → +8.
     * - s0+3: **double** (#242) → +16/+20.  s0+4: **double** → +24/+28.
     * - s0+5: int → **+32 (the FLAG — rec[8], the array map's
     *   "flag rec[8]=+32" ✓)**.
     * - s0+6..+7: ints → +36/+40.
     * - s0+8..+11: ints → **+52/+64/+76/+120** — the GAPS +44..+51/
     *   +56..+63/+68..+75/**+80..+119** (the 40-byte gap — the deal_*
     *   runtime territory?); s0+12: int → **+124**.
     * - **NEVER WRITTEN: +12..+15, +128..+143**.
     * - **THE PER-RECORD CALL (0x52B4B8): [gp−29056](s3)** — 0x645560,
     *   an externally-initialized call target, **only 3 refs in the
     *   WHOLE binary** (0x52B4B8 here + 0x54FD60 + 0x59175C — both in
     *   the not-yet-decoded regions) — called with the RECORD COUNTER
     *   (a per-record index-registration callback? identity = open).
     * - **THE MAX TRACKER (0x52B4CC): [sp+104] = max([sp+104],
     *   record+124)** — the tracker-ONLY update (NO conditional record
     *   store — unlike the dianxian +824 site: the dianxian store was
     *   special to dianxian).
     * - THE LOOP: s3++ → bne s2(count),s3 → 0x52B104; s5/s1/s4 += 144.
     *
     * **THE SECTION 5 DETAIL (the 06_3abiao — 8gAM's full decode,
     * rdl.txt 1843-2119 / 0x52B4F8-0x52B948): THE CLONE OF SECTION 4**
     * — the NORMALIZED DIFF (addresses/bytes stripped) is EXACTLY 6
     * differences: (1) the preamble's entry-cursor register (s1 vs s0
     * — post-preamble BOTH use s0 = cursor / s1 = base); (2) the
     * blez target (0x52B4F8 vs 0x52B94C — the next section's
     * preamble); (3) the base slot ([gp−28992] @0x7EDAA8 vs [gp−22064]
     * @0x7F4B28); (4) **THE PER-RECORD CALL SLOT ([gp−29056] vs
     * [gp−27912] = 0x6459D8 — ALSO only 3 refs binary-wide: 0x52B90C /
     * 0x550680 / 0x591814 — the 0x591814 site is 46 words from
     * [gp−29056]'s 0x59175C site → the two callbacks are likely a
     * PAIR in one function)**; (5) the tracker-compare temp register
     * (a0 vs a1 — same semantics); (6) the loop back-edge target.
     * EVERYTHING ELSE IDENTICAL: the 13 entries/record, the +0 name
     * (f(s5)), +4/+8 ints, +16/+24 doubles, +32 FLAG, +36/+40/+52/
     * +64/+76/+120/+124 ints, the tracker-only update from +124, the
     * parallel s1/s5 += 144 pointers, s0 += 13. **THE REAL-ROUND
     * CONSEQUENCE: sections 4+5 = ONE loop body instantiated twice**
     * (different base + callback) — transcribe once, call twice (or
     * two copies). The ddszkg preamble @0x52B94C: the same shape
     * (count = at(s0+1) → blez → 0x52BD38; s0 += 2; s2 = count;
     * s1 = [gp−27692]; s3 = 0; s4 = base+4) BUT the ddszkg record =
     * 104 B (not 144) — the loop body differs (next round).
     *
     * **THE SECTION 6 DETAIL (the ddszkg — 8gAN's full decode,
     * rdl.txt 2120-2370 / 0x52B94C-0x52BD34): THE ALL-INT SECTION** —
     * the preamble: count = at(s0+1) → #622 → **blez → 0x52BD38** (the
     * dcjdq preamble — count <= 0 skips the section); s2 = count,
     * s1 = [gp−27692] (the base @0x776B88), s3 = 0, s4 = base+4,
     * s5 = base. **12 ENTRIES PER RECORD** (s0 += 12 at 0x52BCF0; the
     * record = 104 B) — **NO doubles (#242 absent) AND NO per-record
     * callback slot** (unlike sections 4/5):
     * - s0+0: name → f(s5 = record+0).
     * - s0+1..+7: ints → +4/+8/+12/+16/+20/+24/**+36** (the 8gAF
     *   wire-deletion coupling field ✓).
     * - s0+8..+10: ints → **+52/+56/+48 — THE OUT-OF-ORDER STORES**
     *   (the +48 store comes AFTER +52/+56 — a source-order quirk,
     *   0x52BC88/0x52BCD0/0x52BCC0).
     * - s0+11: int → **THE MAX TRACKER, VARIANT A (0x52BD08): if
     *   value > [sp+104]: record+68 = value (THE CONDITIONAL STORE)
     *   AND tracker = value** [WRONG — 2026-12-18: delay-slot store,
     *   always written; the same for dianxian +824 and dcjdq +92] — the SAME two-variant pattern:
     *   **VARIANT A (conditional record store + update): dianxian
     *   +824, ddszkg +68; VARIANT B (tracker-only): two_obj +36,
     *   hdbzq +92, 3_15vbiao/06_3abiao +124.**
     * - GAPS (never written): +28..+35, +40..+47, +60..+67,
     *   **+72..+103** (32 B — the runtime tail).
     * - THE LOOP: the parallel s1/s5 += 104 + s4 += 104 (the delay
     *   slot) — the same in-sync pair as sections 4/5; s3++ → bne
     *   s2(count),s3 → 0x52B9AC.
     * - THE BOUNDARY: the dcjdq preamble @0x52BD38 (the same shape:
     *   count = at(s0+1) → blez → 0x52C1BC; s1 = [gp−27356] @0x777FD8;
     *   the record = 136 B; its tracker site ≈ 0x52C18C).
     *
     * **THE SECTION 7 DETAIL (the dcjdq — 8gAO's full decode,
     * rdl.txt 2371-2650 / 0x52BD38-0x52C1B8): 14 ENTRIES PER RECORD**
     * (s0 += 14 at 0x52C174; the record = 136 B; the loop 0x52BD98-
     * 0x52C1B4, the parallel s1/s5/s4 += 136):
     * - s0+0: name → f(s5 = record+0).
     * - s0+1..+5: ints → +4/+8/+12/+16/+20.
     * - s0+6..+7: **2 doubles** (#242) → +24/+28, +32/+36.
     * - s0+8..+11: ints → +40/+52/+68/+80.
     * - s0+12: int → **+64 — THE OUT-OF-ORDER STORE (AFTER +80 — the
     *   SAME quirk as the ddszkg +48; 0x52C144)**.
     * - s0+13: int → **THE MAX TRACKER, VARIANT A (0x52C18C): if
     *   value > [sp+104]: record+92 = value (the conditional store,
     *   0x52C1A0) AND tracker = value**. The pattern now: **A
     *   (conditional store + update): dianxian +824, ddszkg +68,
     *   dcjdq +92; B (tracker-only): two_obj +36, hdbzq +92 (the same
     *   offset, a DIFFERENT variant!), 3_15vbiao/06_3abiao +124.**
     * - GAPS (never written): +44..+51, +56..+63, +72..+79,
     *   **+96..+135** (40 B — the runtime tail).
     *
     * **THE SECTION 7B DETAIL (the note/zhu_shi — 8gAP's FULL decode
     * of the 8gAO-discovered "mystery" region, rdl.txt 2651-3170 /
     * 0x52C1BC-0x52C9B4): THE IDENTITY = zhu_shi_s (@0x7661E8,
     * 100×56) — [gp−32236] = 0x6448F4 = THE NOTE_ARRAY BASE** (the
     * stride-56 computations at 0x52C410/0x52C578/0x52C700 are
     * DECISIVE — and the field map matches the runtime zhu_shi_s map
     * EXACTLY: flag +0, QStrings +20/+32/+40/+44, the refcounted
     * container +48; the .got slot is externally-initialized — the
     * runtime value not directly verified). **THE STRUCTURE BUILDER =
     * THE NOTE PARSER**: the count → **[sp+80]**; [sp+84] = idx;
     * [sp+92] = base+36 (the record+36 store cursor); count <= 0 →
     * 0x52C9B8 (the heihezi preamble). **THE OUTER LOOP** (0x52C21C-
     * 0x52C9B0: bne [sp+80], [sp+84]+1; **[sp+92] += 56 in the delay
     * slot** — the [sp+92] update mystery resolved): per note
     * (**6 + 7 + N entries**; the record = 56 B = base + idx×56):
     * - **6 entries (s8+0..s8+5)**: 5 ints → +0/+4/+8/+12/+16 (via
     *   [sp+92] = record+36: −36/−32/−28/−24/−20); s8+5 → **the +20
     *   QString**: the parsed int → the byte buffer (sp+41 = v0, sp+40
     *   = 0) → **[gp−21084](sp+44, sp+40)** (a QString-CONSTRUCTION
     *   helper — 0x647484, 6 refs binary-wide, ALL calls — the exact
     *   signature = open) → f(record+20, sp+44) → the local's
     *   refcount-- DETACH (the standard dance, 0x52C450-0x52C498).
     * - **7 entries (s1 = s8+6..s1+6)**: int → +24 ([sp+92]−12); int
     *   → +28 ([sp+92]−8); **QString → +32** (the record ptr
     *   RECOMPUTED: [sp+120]−[sp+116]+32+base = idx×56+32+base —
     *   0x52C578); int → +36 ([sp+92]+0); **QString → +40** (s2 =
     *   record+40, 0x52C624); **QString → +44** (s2+4); s1+6 → **the
     *   inner count N** → [sp+100] (blez → 0x52C998 skip; [sp+88] = i).
     * - **THE INNER LOOP (N iterations; s8 += 1/iter; [sp+108] =
     *   at(s8) = the node payload): THE CIRCULAR DOUBLY-LINKED LIST OF
     *   12-BYTE REFCOUNTED NODES AT record+48** — head = [record+48]
     *   (s7 = record+48, 0x52C700); head+0 = the refcount. **refcount
     *   < 2 (sltiu, 0x52C71C) → THE APPEND PATH (0x52C928): #462(12)
     *   = THE FACTORY (a0 = the size!) → the new node; #288/1851
     *   (node+8, payload) = THE ATTACH (refcount++); the links
     *   ([s1] = s2; [s2+4] = s1; ...). refcount >= 2 → **THE COW
     *   DEEP-COPY DETACH PATH (0x52C728-0x52C927)**: refcount--; the
     *   rebuild via #462(12) ×2 + the traverse-copy (#462 + #288 per
     *   old node — the s4/s1 + s6/s3 loop pairs); **THE SHARED-NULL
     *   TEMPLATE at [gp−24332] gets the protect-increment ([v1] += 1,
     *   [s0+8] = template)** — and when the template is NULL →
     *   **factory 1850 ([gp−25000]) LAZY-CREATES it** (the cold blocks
     *   0x52DDA0/0x52DDBC — the SAME mechanism as the preamble;
     *   0x52DD98 = the rejoin `b 0x52C928`).
     * - **THE NODE = 12 B: {link, link, refcounted-payload}** (the
     *   circular self-link [s0] = s0/[s0+4] = s0 on the template
     *   node; +8 = the payload slot — #288 attaches).
     * - **NEVER WRITTEN: +52** (the map's "byte +52" — the parser
     *   doesn't touch it; runtime/deal_* — open).
     * - **THE DEAL COUNTERPART**: deal_zhu_shi_s_data (comment-only,
     *   8gAG) — its "ref-counted container at +48" = THIS structure.
     * - THE SLOTS, FINAL: **#462 = the FACTORY (a0 = size)**;
     *   **#288/1851 = the ATTACH/refcount++**; [gp−21084] = the
     *   QString-construction helper; **[gp−32236] = the zhu_shi_s
     *   base**; [gp−24332] = the shared-null TEMPLATE slot (the
     *   factory-1850 lazy-init inside the section too).
     *
     * **THE SECTION 8 DETAIL (the heihezi — 8gAQ's full decode,
     * rdl.txt 3171-3323 / 0x52C9B8-0x52CC18): THE SIMPLEST SECTION** —
     * **7 ENTRIES PER RECORD** (the record = 28 B ✓ the map):
     * - the preamble: count = at(s8+1) → #622 → **blez → 0x52CC1C**
     *   (section 9 phase 1 — count <= 0 skips); s0 = s8+2; s2 = count;
     *   s3 = 0; **s1 = base+20** (the store cursor: −20..0 = +0..+20);
     *   **s4 = base+24** (the QString name cursor); s1/s4 += 28 per
     *   record (0x52CC10/0x52CC18 — the delay slot).
     * - at(s0+0..+5) → #622 → **+0 (the FLAG) / +4 / +8 / +12 / +16 /
     *   +20** (6 ints).
     * - at(s0+6) → **f(s4 = record+24) — the QString name**.
     * - s0 += 7 (0x52CBF4); the loop bne s2,s3 → 0x52CA18.
     * - **NO max-tracker update, NO callback, NO doubles** — and the
     *   **8gAE `heihezi[i*7]` scan stride CORROBORATES the 7-entries-
     *   per-record layout** (the deal-side scan matches).
     *
     * **SECTION 9 (THREE PHASES) — 8gAQ DISCOVERY (rdl.txt 3324-4350
     * / 0x52CC1C-0x52DA38+): THE MULTI-PHASE REGION** (the full decode
     * = round 8gAR — the most tangled part of readDataList):
     * - **PHASE 1 (0x52CC1C-0x52CEA4): [gp−27840] = 0x645A20 — 594
     *   refs BINARY-WIDE — THE CENTRAL GLOBAL OBJECT** (0x46BE9C/
     *   0x49E254/0x4A922C/0x4AC4BC+...). The preamble: count = at(s0+1)
     *   → #622 → **blez → 0x52CEA8**; **sw v0,0(s1) — THE COUNT IS
     *   STORED INTO [base+0]** (the object's own count field!); s7 =
     *   base+56, s2 = 0, s3 = base+12, s4 = base, s5 = base+44, s6 =
     *   base+68, s8 = s7. The loop (0x52CC90-0x52CEA4): **bnez v0 →
     *   0x52CC90** (a do-while — the condition register-computed, NOT
     *   the s2/s3 pattern); the tail: s2 += 1 + **s3/s6/s7/s8 += 68**
     *   (the STRIDE-68 records); the stores so far: +8/+12 ints
     *   (−4/0 from s3 = record+12) — the rest = 8gAR.
     * - **PHASE 2 (0x52CF10-0x52D944)**: count2 → **blez → 0x52D948**;
     *   s6 = count2; s7 = 0; **s3 = [gp−25260]+84** (0x646434 — the
     *   base; **s3 += 384 per outer iteration (0x52D93C) — THE 384
     *   STRIDE = THE FUN_GRAPH ARRAY CANDIDATE (9×384 @0x7FBBA8!)**);
     *   **s8 = [gp−31260] (+= 4 per iteration — A PARALLEL POINTER
     *   ARRAY — the fun_graph_map candidate!)**; the outer loop (bne
     *   s6,s7 → 0x52CF28): per iteration **[#462(4) — THE FACTORY,
     *   4-BYTE objects] → s0; [gp−29568] (0x645360) call; [s8] = s0
     *   (the pointer store)**; 4 doubles (s3−84..−56 = base+0..+31) +
     *   ints (base+32..+40, base+64..+84 — **+68 = the flag candidate
     *   (the anon fn's "flag +68")**); **THE INNER LOOP (0x52D604-
     *   0x52D904: bne v1,v0 → 0x52D604; s2 += 8/iter)** with stores at
     *   s0+88/+108/+168 (s0 REASSIGNED inside — the 4-B factory object
     *   can't hold +168 — 8gAR); **THE 4-WAY beqz TYPE-DISPATCH CHAIN**
     *   (0x52D24C/0x52D2A0/0x52D350/0x52D3F8 → the 0x52DF8C-0x52DFA4
     *   cold blocks — the type switch?); [gp−25260] ×5 uses.
     * - **PHASE 3 (~0x52D948+): THE PIC SECTION** (0x52D948 = the
     *   phase-2 blez target; s2 = sp+52 (0x52D95C); **the pic base
     *   [gp−21540] @0x52DA38**; the beqz s0/blez → 0x52DB2C cluster
     *   (0x52D9E0/0x52DA30) — the pic record = 16 B (QImage* +0, cx
     *   +4, cy +8, B-flag +12) — 8gAR).
     *
     * **THE PHASE 1 DETAIL (8gAR — FULL DECODE, 0x52CC1C-0x52CEA4):
     * THE STRIDE-68 DO-WHILE** — the preamble: count = at(s0+1) →
     * #622 → **blez → 0x52CEA8** (the count<=0 path — BELOW);
     * **sw v0,0(s1) — THE COUNT GOES INTO [base+0]** (the object's own
     * field); s2 = 0; s3 = base+12; s4 = base; s5 = base+44; s6 =
     * base+68; s7 = s8 = base+56. THE LOOP (0x52CC90-0x52CEA4):
     * **bnez v0 → 0x52CC90** where v0 = [s4] = [base+0] = the count
     * (RELOADED EVERY ITERATION, 0x52CE80) vs s2+1 (slt) — a do-while
     * over count; **7 ENTRIES PER ITERATION** (s0 += 7):
     * - s0+0/+1: ints → **+8/+12** ([s3−4]/[s3], s3 = record+12).
     * - s0+2..+6: **5 QStrings** → [s8] (+56), [s7+4] (+60), [s7+8]
     *   (+64), **[s6] (base+68+68i — THE ±4 AMBIGUITY: record_i+64 if
     *   the records start at base+4, or record_{i+1}+0 if at base+0 —
     *   the latter makes the LAST iteration write base+68×count (ONE
     *   PAST the count records) — the structure's identity ([gp−27840]
     *   = 594 refs) decides; OPEN)**, [s5] (+44/+40).
     * - The tail: s2 += 1 + s3/s5/s6/s7/s8 += 68 (0x52CE84-0x52CEA4).
     * - **THE COUNT<=0 PATH (0x52CEA8): [gp−30896](base+64, de−8060)**
     *   — a constant-init of base+64 ([gp−30896] = 0x644E30, **110
     *   refs** — a common utility; de−8060 = the bytes 30 00 00 00 'X
     *   1000' 00 00 — identity OPEN), then FALLS THROUGH to the phase
     *   2 count read (0x52CEC4) — the phases CHAIN on count<=0.
     *
     * **THE PIC SECTION + THE MARKER GATES (8gAR — FULL DECODE of the
     * GATE STRUCTURE, 0x52D948-0x52DB28 + 0x52DBCC-0x52DC20): THE
     * FILE FORMAT IS TAG-BASED!** The gates match the entry against
     * **GBK CHINESE MARKER STRINGS**:
     * - **GATE 1 (0x52D948)**: [gp−24688](sp+52, **de+4200**) — the
     *   QString-from-bytes constructor ([gp−24688] = 0x5C2FF4; de+4200
     *   = **"[图片]" = "[PICTURE]"** in GBK!); **#402/1327(entry,
     *   local)** — the MARKER MATCH; the local's refcount-- detach;
     *   **beqz result → GATE 2**.
     * - **GATE 1 HIT**: the count = at(s1+1) → #622 → **blez → GATE 2**;
     *   s2 = count; s1 += 2. **THE PIC LOOP (0x52DA44-0x52DB28)**:
     *   s3 = 0; s0 = pic base+12; per record (**3 ENTRIES**, s1 += 3):
     *   cx = at(s1) → +4 ([s0−8]); cy = at(s1+1) → +8 ([s0−4]);
     *   B-flag = at(s1+2) → +12 ([s0]); s0 += 16 (the 16-B record ✓);
     *   the loop EXIT FALLS THROUGH INTO GATE 2 (the sections CHAIN).
     * - **GATE 2 (0x52DB2C)**: the same shape with **de+4208 = "[程序]"
     *   = "[PROGRAM]"**; **bnez result → 0x52E010 = THE PROGRAM
     *   SECTION**; else FALL THROUGH to the version check.
     * - **THE VERSION CHECK (0x52DBCC)**: lwc1 $f0,−9736(de) =
     *   **de−9736 = 1.0f** (0x3F800000!); **c.lt.s $f0,$f20** (the
     *   preamble's VERSION FLOAT) — **if 1.0 < version**: at(s1) →
     *   #622 → **[[sp+176]+608] = the value** (the +608 field of the
     *   [sp+176] object — the newer-format extra); then → **THE TAIL
     *   (0x52DC24: s1 = [gp−29872]+8, s2 = 200 — the two_obj
     *   re-walk; [gp−29872] = 0x645230, 262 refs — a CENTRAL global)**.
     * - **THE PROGRAM SECTION (0x52E010 — FIRST LOOK)**: count = at(s1+1)
     *   → #622 → **blez → 0x52DBCC (the version check!)**; **s5 =
     *   [gp−29448]** (0x6453D8 — 20 refs — the program array base);
     *   **sw v0,0(s5) — THE COUNT → [base+0]** (the phase-1 pattern!);
     *   s3 = base+16; the stores so far: +4/+8 (−12/−8(s3)) — stride
     *   16 — **THE FULL DECODE = 8gAS**.
     * - **THE GBK CONSTANTS (8gAR)**: de+4172 = **"文件版本过高，请"**
     *   ("File version too high, please...") — **THE VERSION-BRANCH
     *   WARNING MESSAGE** (the 8gAH alternate path constructs it!);
     *   de+4200 = "[图片]"; de+4208 = "[程序]"; de−3200 = "it.node != n"
     *   (an assert-style string); de−9736 = 1.0f. **THE FILE FORMAT'S
     *   OPTIONAL SECTIONS ARE MARKED BY GBK CHINESE TAGS MATCHED VIA
     *   #402 — THE POSITIONAL SECTIONS (1-8) PRECEDE THEM.**
     *
     * **THE PHASE 2 DETAIL (8gAS — FULL DECODE, 0x52CF10-0x52D944):
     * THE FUN_GRAPH-CANDIDATE RECORDS** — the preamble: count2 = at(s0+1)
     * → #622 → **blez → 0x52D948** (the pic gate — the phases CHAIN);
     * s6 = count2; s7 = 0 (i); **s3 = [gp−25260]+84** (the store
     * cursor); **s8 = [gp−31260]** (0x644CC4 — 6 refs — THE PARALLEL
     * ARRAY). **THE OUTER LOOP** (0x52CF28-0x52D944; bne s6,s7 →
     * 0x52CF28; s7 += 1; s3 += 384; s8 += 4 — the delay slot):
     * - **[#462(4) → s0 — THE FACTORY, a 4-BYTE object; [gp−29568](s0)
     *   (0x645360 — 107 refs — the common object-init); [s8] = s0
     *   (the object → the parallel array)]** — per record.
     * - **THE 21-ENTRY HEADER** (the record = 384 B; s3 = record+84):
     *   2 doubles → +0/+8; **4 FLOATS (#242 + cvt.s.d — double→float
     *   conversions!)** → +16/+20/+24/+28; 3 ints → +32/+36/+40;
     *   **THE "true" BYTE FLAGS: K=9/10/12/14 → #681/76 ([gp−32096] —
     *   QString operator==, 80 refs) vs de−1508 = "true"** → **bytes
     *   +44/+45/+52/+60 = 1 on match, 0 on mismatch** (THE 4 beqz =
     *   THE 4 "true" CHECKS — NOT a type dispatch (the 8gAQ guess
     *   corrected); the mismatch cold blocks 0x52DF8C-0x52DFA8 do
     *   `sb zero` in the delay slots); QStrings → +48/+56; 6 ints →
     *   +64/+68/+72/+76/+80/+84 (+68 = an INT — the anon fn's "flag
     *   +68" = this int, not a byte).
     * - **THE INNER LOOP (5 iterations × 10 entries = 50 entries;
     *   k=0..4; the bound: [sp+96]++ vs li v0,5)** — per iteration:
     *   int → +88+4k; int → +108+4k; **QString → +128+4k (f(s5))**;
     *   **QString → +148+4k (f(s4))**; int → +168+4k; double →
     *   +192+8k; double → +232+8k; int → +272+4k; double → +296+8k;
     *   double → +336+8k — with **s0/s4/s5 += 4 + s2 += 8 per
     *   iteration** (0x52D8F8-0x52D908; s2's += 8 is the bne DELAY
     *   slot). **THE STRIDE SPLIT: s4 = s7<<7 (128i), s5 = s7<<9
     *   (512i) — 512−128 = 384 (0x52D2DC-0x52D2F0) — THE 847+1 QUIRK
     *   AGAIN (the stride across two shifted counters)!**
     * - **THE PER-RECORD CALLS: [gp−21472](i) (0x647300 — 3 refs) +
     *   [gp−28476](i) (0x6457A4 — 3 refs)** (0x52D90C-0x52D930) — the
     *   CALLBACK-PAIR family (3 refs each, like [gp−29056]/[gp−27912]).
     * - **THE GAPS (never written)**: +46..+51, +53..+55, +57..+59,
     *   +61..+63, +85..+87, +376..+383.
     * - **THE IDENTITY**: stride 384 + the inner-loop doubles at
     *   +192..+375 — **THE FUN_GRAPH ARRAY CANDIDATE (9×384 @0x7FBBA8)
     *   stands** — the full confirmation needs the 0x7FBBA8 runtime
     *   dump cross-check; [gp−31260] = the fun_graph_map candidate
     *   (the parallel 4-byte handles).
     *
     * **THE PROGRAM SECTION (8gAT — FULL DECODE, 0x52E010-0x52E22C):
     * THE "[程序]" TARGET** — reached from GATE 2's bnez; the preamble:
     * count = at(s1+1) → #622 → **blez → 0x52DBCC** (the version
     * check); **sw v0,0(s5) — THE COUNT → [[gp−29448]+0]** (0x6453D8 —
     * 20 refs — the program array base — the phase-1 pattern); s3 =
     * base+16; s4 = 0; s6 = 0. **THE OUTER LOOP** (0x52E074-0x52E228;
     * the bound: [s5] = [base+0] RELOADED, slt s4+1 < count; s4 += 1;
     * **s3 += 2016 + s6 += 504 — THE REDUNDANT PARALLEL COUNTERS
     * (504×4 = 2016 — ANOTHER STRIDE SPLIT!)**): per record (the
     * record = **2016 B**; 4 + N entries):
     * - 4 ints → **+4/+8/+12/+16** (via s3 = record+16: −12/−8/−4/0).
     * - **record+4 = N (the QSTRING COUNT) — the blez GATE** (N ≤ 0 →
     *   0x52E214 skip; the field RE-READ every inner iteration).
     * - **THE INNER LOOP (N iterations)**: **f(s0 = record+20+4k,
     *   at(s1)) — N QStrings → +20+4k** (s0 = base+4×s6+20 — the s6
     *   path; s1 += 1; s2 = the counter; slt s2 < N).
     * - THE EXIT: **b 0x52DBCC** (the version check — the program
     *   section CHAINS into it).
     *
     * **THE TAIL CONTINUATION + THE COLD BLOCKS (8gAT, 0x52DCB4-
     * 0x52DFA8)**:
     * - **0x52DCB4-0x52DCEC: THE [sp+68] DETACH** — the SAME
     *   refcount-- dance, jumping INTO the preamble's detach machinery
     *   (0x529B50/0x529B64) — the tail performs TWO detaches
     *   ([sp+72] @0x52DC84 + [sp+68] @0x52DCB4).
     * - **0x52DCF0-0x52DD94: THE TYPE-6 SPECIAL (0x52DCF0 = THE 8gAI
     *   "52DCf0" TARGET!)**: record dbl@232 ([s0+196], s0 = record+36)
     *   == **de+3880 = 8.3** → dbl@232/236 AND dbl@272/276 = **de+3888
     *   = 8.3333 (25/3)** → **b 0x52A294** (the section-1 continuation);
     *   0x52DD44: the SECOND check (de+3896/de+3900 pair) → the same
     *   stores → 0x52DEE4 path. **THE 8gAI FLOAT-CHECK SPECIAL, NOW
     *   FULLY PLACED.**
     * - 0x52DD98: the note-template rejoin (b 0x52C928 — 8gAP);
     *   0x52DDA0/0x52DDBC: the template factory-1850 paths (8gAP);
     *   0x52DDC0-0x52DF8C: the detach paths ([sp+48] etc. → operator
     *   delete → b 0x529C34); **0x52DF8C-0x52DFA8: THE "true" MISMATCH
     *   BLOCKS** (the 8gAS `sb zero` delay slots).
     *
     * **THE DEFAULT-CONSTANT BLOCKS (8gAT CATALOG, 0x52E244-0x52E3B4)**
     * — the two_obj TYPE-SWITCH sentinels (the 96-entry table @de+7824
     * targets): the sets **{−15,−6} / {13,−16,−9} / {−12,11} /
     * {−7,9,4} / {−12,12} / {−1,−15} / {−14,14} / {−20,−17,−15,15} /
     * {−1,−21} / {20,−16,−17,12} / {−24}...** written into the record
     * fields +4/+8/+36/+40/+68/+72/+100/+104 → **b 0x52A598** (the
     * record-loop continuation) / 0x52A5AC / 0x52A578 / 0x52E30C;
     * 0x52E2BC = THE COUNT<=0 PATH (li s0,4/a1,4 → b 52a5ac — 8gAH);
     * 0x52E234 = the [sp+48] detach. **THE FUNCTION'S RETURN runs
     * through the preamble's detach machinery (the last instruction =
     * 0x52E3B4: li v0,-24; b 0x52E30C).**
     *
     * **THE COMPLETE readDataList FLOW MAP (8gAT — ALL 21 BLOCKS,
     * address = flow order)**: ① preamble+detach+version (0x529834-
     * 0x529CEC) → ② two_obj 65e (0x529CEC-0x52A5AC + the type-switch
     * table) → ③ hdbzq 24e (0x52A5AC) → ④ dianxian 7+2N e (0x52AD50)
     * → ⑤ 3_15vbiao 13e + [gp−29056] (0x52B0A4) → ⑥ 06_3abiao CLONE +
     * [gp−27912] (0x52B4F8) → ⑦ ddszkg 12e (0x52B94C) → ⑧ dcjdq 14e
     * (0x52BD38) → ⑨ NOTE 6+7+N e + COW (0x52C1BC) → ⑩ heihezi 7e
     * (0x52C9B8) → ⑪ phase 1 stride-68 7e (0x52CC1C) → ⑫ phase 2
     * 21+50e fun_graph-candidate (0x52CEC4) → ⑬ pic "[图片]"-gated 3e
     * (0x52D948) → ⑭ gate 2 "[程序]" (0x52DB2C) → ⑮ version check 1.0f
     * (0x52DBCC) → ⑯ tail: two_obj re-walk [gp−32312] + consumer
     * tracker→[gp−31772] + 2 detaches (0x52DC24) → ⑰ cold: type-6
     * special + note template + detaches + "true" mismatch (0x52DCF0)
     * → ⑱ PROGRAM stride-2016 4+N e (0x52E010) → ⑲ detach (0x52E230)
     * → ⑳ default-constant blocks (0x52E244) → ㉑ the return via the
     * preamble detach (0x52E3B4). **READATAList IS NOW FULLY MAPPED —
     * THE REAL TRANSCRIPTION = THE NEXT ARC.**
     *
     * THE REAL PLAN: section-by-section (10 sections + the tail —
     * **ALL DECODED + THE COMPLETE 21-BLOCK FLOW MAP (8gAT) — THE REAL
     * TRANSCRIPTION = THE NEXT ARC**;
     * the note section is a STRUCTURE BUILDER (the COW circular list),
     * not a flat parse); the open questions: ~~the #622 C form~~
     * **RESOLVED 8gAU: #622 = QString::toInt(0,10), #242 =
     * QString::toDouble(0), [gp−29944] = QString::toFloat(0)** (the
     * exact argument-shape matches — qstring.h:457/462/463); the
     * at(0)/at(1) header semantics
     * (the 2.1 version branch), the count<=0 path's entry, the
     * 96-entry type table's full mapping, the boundary-filler
     * verification (section 1's final s3), the [gp−31772] target's
     * identity + consumers (the update_v/saveDataList arc), the
     * [gp−32312] tail-call identity, **[gp−32236]'s runtime value
     * (the zhu_shi_s stride is decisive — direct verification pending)
     * + the [gp−21084] QString-helper signature + the note +52
     * origin**, the dianxian +4 sentinel's
     * (0xff9696fa) origin (the parse OVERWRITES it — runtime/deal_*
     * or file value?), the points-count <= 100 guarantee (the
     * saveDataList verifies), **the fun_graph confirmation (the 0x7FBBA8
     * runtime-dump cross-check) + the #462(4) object's purpose + the
     * [gp−21472]/[gp−28476]/[gp−29568] identities**, phase 1's ±4
     * record-origin ambiguity + [gp−27840]'s object identity (594
     * refs), the program array's identity ([gp−29448]) + the program
     * loop's full map, the #402 marker-match semantics, the
     * [[sp+176]+608] store's target, the de−8060 constant's identity**.
     * The gate-inert status:
     * openFromFile calls it — the gate never reaches it (main fails
     * first — "decode bad"). */

    /* --- TRANSCRIPTION (8gAU — BEGINS): THE SLOT C FORMS RESOLVED by
     * the EXACT argument-shape matches: **#622 (str, 0, 10) =
     * QString::toInt(bool* ok=0, int base=10)** (qstring.h:457);
     * **#242 (str, 0) = QString::toDouble(bool* ok=0)** (qstring.h:462);
     * **[gp−29944] (→ mov.s $f20) = QString::toFloat(bool* ok=0)**
     * (qstring.h:463 — the preamble's FLOAT); **at(i) =
     * QValueList<QString>::operator[](uint)** (RESOLVED 8gAU: the
     * vendor symbol _ZN10QValueListI7QStringEixEj @0x55A0E8 — NOT
     * at() — Qt 2.3.10's at() returns a NodePtr!; operator[] DETACHES
     * (the COW) + returns T& — the transcription uses list[i]);
     * f = QString::operator=. ROUNDS 8gAU-B2 — **THE TRANSCRIPTION ARC
     * COMPLETE (as far as faithfully possible)**: the preamble's count
     * read + SECTIONS 1 (two_obj) + 2 (hdbzq) + 3 (dianxian) + 4+5
     * (3_15vbiao/06_3abiao — THE CLONE PAIR) + 6 (ddszkg) + 7 (dcjdq)
     * + the NOTE section (PARTIAL — the +20 QString helper + the +48
     * COW list BLOCKED) + 8 (heihezi) + PHASE 1 (CONSUMPTION-ONLY) +
     * PHASE 2 (the fun_graph fields REAL) REAL. **THE BLOCKED REGION
     * (documented below — NO faithful code possible)**: the version
     * branch + the section-1 type switch [both REAL since 2026-12-18] +
     * the per-record callbacks + the pic/program GATES (the #402 marker
     * semantics + the [gp−24688] GBK constructor — unresolved) + the
     * program fields (the [gp−29448] identity open) + the tail (the
     * external callbacks + the [gp−31772] publish + the shared-null
     * detaches) + the epilogue. 8gAW FIXED the openFromFile stride bug
     * (the ×4 unit error → dianxian[just_obj_no*212 + 204]). */

    /* 2026-12-18: the version gate, the scratch-string pattern, the
     * type-6 fix-ups and the section-1 type switch are now real (the
     * "[gp−29444]/[gp−20748]" slots were findRev/right/toFloat). */
    QString tmp;               /* the vendor's one scratch string: every
                                * entry goes list[i] → tmp → field */
    /* THE VERSION GATE (0x529834..): list[0] = "NOAH VLC V<x>"; the text
     * after the last 'V' is the version. A file newer than 2.1 → the
     * warning box and return (nothing parsed). */
    QString head = list[0];
    int len = head.length();
    int pos = head.lastIndexOf('V');
    float ver = head.right(len - pos - 1).toFloat(0);
    if (ver > 2.1) {
        NK2MessageBox::warning(this, QString(""),
                               GB("\xce\xc4\xbc\xfe\xb0\xe6\xb1\xbe\xb9\xfd\xb8\xdf\xa3\xac\xc7\xeb\xc9\xfd\xbc\xb6\xb3\xcc\xd0\xf2"),  /* GBK "文件版本过高，请升级程序" */
                               QString(), QString(), QString());
        return;
    }
    tmp = list[2];
    int count = tmp.toInt(0, 10);
    int cur = 3;               /* the section-1 entry cursor (starts 3) */
    int maxTrack = 0;          /* [sp+104] — the max tracker (0x529D44
                                * init) — the SHARED slot (the section
                                * 1 +36 / section 2 +92 / ... sites) */
    if (count > 0) {
        /* SECTION 1 (two_obj, 0x529CEC-0x52A5AC): 65 entries/record. */
        for (int rec = 0; rec < count; rec++) {
            FtoObj& o = FOBJ(rec);   /* the 312-B record */
            int* r = (int*)(void*)&o;
            /* name: at(cur) → f(record+0) */
            tmp = list[cur];
            o.name = tmp;
            /* 9 ints: at(cur+1..+9) → +4..+36 (the s0 = base+36
             * negative-offset stores) */
            tmp = list[cur + 1];
            o.type = tmp.toInt(0, 10);
            tmp = list[cur + 2];
            o.flag = tmp.toInt(0, 10);
            tmp = list[cur + 3];
            o.show = tmp.toInt(0, 10);
            tmp = list[cur + 4];
            o.w16 = tmp.toInt(0, 10);
            tmp = list[cur + 5];
            o.x = tmp.toInt(0, 10);
            tmp = list[cur + 6];
            o.y = tmp.toInt(0, 10);
            tmp = list[cur + 7];
            o.jd[0] = tmp.toInt(0, 10);
            tmp = list[cur + 8];
            o.jd[1] = tmp.toInt(0, 10);
            tmp = list[cur + 9];
            o.jd[2] = tmp.toInt(0, 10);
            /* 7 doubles: at(cur+10..+16) → +232..+280 (toDouble(0));
             * the type-6 fix-ups run after the 6th, before the 7th */
            tmp = list[cur + 10];
            o.d232 = tmp.toDouble(0);
            tmp = list[cur + 11];
            o.d240 = tmp.toDouble(0);
            tmp = list[cur + 12];
            o.d248 = tmp.toDouble(0);
            tmp = list[cur + 13];
            o.d256 = tmp.toDouble(0);
            tmp = list[cur + 14];
            o.d264 = tmp.toDouble(0);
            tmp = list[cur + 15];
            o.d272 = tmp.toDouble(0);
            double& d0 = *(double*)((char*)r + 232);
            double& d5 = *(double*)((char*)r + 272);
            /* type 6 with dbl@272 == 0 → copy dbl@232 (0x52A21C) */
            if (d5 == 0.0 && r[1] == 6)
                d5 = d0;
            /* files from version <= 2.0: type 6's rounded values become
             * the exact thirds; dbl@272 always takes dbl@232 (0x52DCF0) */
            if (ver <= 2.0 && r[1] == 6) {
                if (d0 == 8.3)
                    d0 = 8.333333333333334;
                else if (d0 == 12.7)
                    d0 = 12.666666666666666;
                else if (d0 == 42.0)
                    d0 = 41.77894736842105;
                else if (d0 == 806.7)
                    d0 = 806.6666666666666;
                d5 = d0;
            }
            tmp = list[cur + 16];
            *(double*)((char*)r + 280) = tmp.toDouble(0);
            /* Inner-1 (0x52A2FC): 8 pairs at(cur+17..+32) → +40..+100
             * (the record-start+33 bound) */
            for (int k = 0; k < 8; k++) {
                tmp = list[cur + 17 + 2 * k];
                r[10 + 2 * k]     = tmp.toInt(0, 10);
                tmp = list[cur + 18 + 2 * k];
                r[10 + 2 * k + 1] = tmp.toInt(0, 10);
            }
            /* Inner-2a (0x52A3B8): 8 pairs at(cur+33..+48) → +104..+164 */
            for (int k = 0; k < 8; k++) {
                tmp = list[cur + 33 + 2 * k];
                r[26 + 2 * k]     = tmp.toInt(0, 10);
                tmp = list[cur + 34 + 2 * k];
                r[26 + 2 * k + 1] = tmp.toInt(0, 10);
            }
            /* Inner-2b (0x52A478): 8 pairs at(cur+49..+64) → +168..+228 */
            for (int k = 0; k < 8; k++) {
                tmp = list[cur + 49 + 2 * k];
                r[42 + 2 * k]     = tmp.toInt(0, 10);
                tmp = list[cur + 50 + 2 * k];
                r[42 + 2 * k + 1] = tmp.toInt(0, 10);
            }
            /* THE MAX TRACKER (0x52A518): [sp+104] = max(..., +36) */
            if (maxTrack < r[9])
                maxTrack = r[9];
            /* THE TYPE SWITCH (0x52A534; table @0x5D1E90): the pin
             * offsets of the end points (+40/+44, +72/+76, +104/+108,
             * +136/+140) per component type; 92 and 93..95 count into
             * this+576/+580. Other types keep the parsed values. */
            switch (r[1]) {
            case 7:
                r[18] = -18; r[34] = 16; r[35] = 7; r[10] = -18;
                r[11] = 7; r[26] = 16; r[27] = 7; r[19] = 7;
                break;
            case 1: case 8:
                r[18] = -15; r[34] = 14; r[35] = -1; r[10] = -15;
                r[11] = -1; r[26] = 14; r[27] = -1; r[19] = -1;
                break;
            case 2:
                r[10] = -15; r[11] = -6; r[26] = 13; r[27] = -16;
                r[18] = -12; r[34] = 11; r[35] = -9; r[19] = -9;
                break;
            case 4: case 5: case 53:
                r[18] = -8; r[34] = 8; r[35] = 14; r[10] = -8;
                r[11] = 14; r[26] = 8; r[27] = 14; r[19] = 14;
                break;
            case 6:
                r[10] = -7; r[26] = 9; r[27] = 4; r[18] = -12;
                r[34] = 12; r[11] = 4; r[19] = 0; r[35] = 0;
                break;
            case 13:
                r[18] = -14; r[34] = 14; r[10] = -14; r[11] = 0;
                r[26] = 14; r[27] = 0; r[19] = 0; r[35] = 0;
                break;
            case 14:
                r[11] = -7; r[27] = 8; r[26] = -20; r[19] = -15;
                r[34] = -17; r[35] = 15; r[10] = -20; r[18] = -17;
                break;
            case 21:
                r[18] = -21; r[34] = 20; r[35] = -1; r[10] = -21;
                r[11] = -1; r[26] = 20; r[27] = -1; r[19] = -1;
                break;
            case 22:
                r[18] = -16; r[19] = -17; r[34] = 12; r[35] = -15;
                r[10] = -16; r[11] = -17; r[26] = 12; r[27] = -15;
                break;
            case 23:
                r[18] = -24; r[34] = 24; r[10] = -24; r[11] = 0;
                r[26] = 24; r[27] = 0; r[19] = 0; r[35] = 0;
                break;
            case 24:
                r[11] = -12; r[27] = -19; r[34] = 17; r[26] = 15;
                r[18] = -17; r[35] = -14; r[10] = -17; r[19] = -14;
                /* dbl@240 / dbl@256 == 1.5 → dbl@240 = 2 × dbl@256 */
                if (*(double*)((char*)r + 240) / *(double*)((char*)r + 256) == 1.5)
                    *(double*)((char*)r + 240) = *(double*)((char*)r + 256) * 2;
                break;
            case 25:
                r[18] = -4; r[34] = 4; r[35] = -17; r[10] = -4;
                r[11] = -17; r[26] = 4; r[27] = -17; r[19] = -17;
                break;
            case 52:
                r[18] = -18; r[34] = 16; r[35] = 25; r[10] = -18;
                r[11] = 25; r[26] = 16; r[27] = 25; r[19] = 25;
                break;
            case 61:
                r[18] = -20; r[34] = 20; r[10] = -20; r[11] = 0;
                r[26] = 20; r[27] = 0; r[19] = 0; r[35] = 0;
                break;
            case 62:
                r[10] = -15; r[26] = 15; r[27] = -20; r[18] = -9;
                r[34] = 8; r[35] = -14; r[11] = -20; r[19] = -14;
                break;
            case 82:
                r[18] = -13; r[34] = 14; r[35] = -1; r[10] = -13;
                r[11] = -1; r[26] = 14; r[27] = -1; r[19] = -1;
                break;
            case 92:
                m_icoords576[0]++;
                break;
            case 93: case 94: case 95:
                m_icoords576[1]++;
                break;
            }
            cur += 65;
        }
    } else {
        /* THE COUNT <= 0 PATH (0x52E2BC): li s0,4 → b 0x52A5AC — the
         * hdbzq count = list[4] read DIRECTLY. The unified model
         * (8gAV BOUNDARY RESOLUTION): each section = [count][records×N]
         * [filler], the next count = at(filler+1) — here N = 0 → the
         * filler = 3 → cur = 3 (the vendor's li s0,4 ≡ count =
         * list[cur+1]). */
        cur = 3;
    }

    /* SECTION 2 (hdbzq, 0x52A5AC-0x52AD50): 24 entries per record (the
     * record = 224 B = 56 ints). The filler at list[cur] skipped;
     * count = list[cur+1]; count <= 0 → skip the section ENTIRELY (the
     * records untouched) → section 3 (the 8gAJ own-count shape). */
    tmp = list[cur + 1];
    int hdbzq_count = tmp.toInt(0, 10);
    cur += 2;
    if (hdbzq_count > 0) {
        for (int rec = 0; rec < hdbzq_count; rec++) {
            int* r = fact_hdbzq + rec * 56;   /* the 224-B record */
            tmp = list[cur];
            *(Str32*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);   /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);   /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);   /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);   /* +16 */
            tmp = list[cur + 5];
            *(double*)((char*)r + 24) = tmp.toDouble(0);
            tmp = list[cur + 6];
            *(double*)((char*)r + 32) = tmp.toDouble(0);
            tmp = list[cur + 7];
            *(double*)((char*)r + 40) = tmp.toDouble(0);
            tmp = list[cur + 8];
            *(double*)((char*)r + 48) = tmp.toDouble(0);
            tmp = list[cur + 9];
            *(double*)((char*)r + 56) = tmp.toDouble(0);
            tmp = list[cur + 10];
            *(double*)((char*)r + 64) = tmp.toDouble(0);
            tmp = list[cur + 11];
            *(double*)((char*)r + 72) = tmp.toDouble(0);
            tmp = list[cur + 12];
            r[20] = tmp.toInt(0, 10);   /* +80 */
            tmp = list[cur + 13];
            r[21] = tmp.toInt(0, 10);   /* +84 */
            tmp = list[cur + 14];
            r[22] = tmp.toInt(0, 10);   /* +88 */
            tmp = list[cur + 15];
            r[23] = tmp.toInt(0, 10);   /* +92 */
            tmp = list[cur + 16];
            r[24] = tmp.toInt(0, 10);   /* +96 */
            tmp = list[cur + 17];
            r[27] = tmp.toInt(0, 10);      /* +108 (the 8gAF coupling) */
            tmp = list[cur + 18];
            r[28] = tmp.toInt(0, 10);      /* +112 */
            tmp = list[cur + 19];
            r[31] = tmp.toInt(0, 10);      /* +124 */
            tmp = list[cur + 20];
            r[32] = tmp.toInt(0, 10);      /* +128 */
            tmp = list[cur + 21];
            r[35] = tmp.toInt(0, 10);      /* +140 */
            tmp = list[cur + 22];
            r[36] = tmp.toInt(0, 10);      /* +144 */
            tmp = list[cur + 23];
            r[39] = tmp.toInt(0, 10);      /* +156 */
            /* THE MAX TRACKER (0x52AD20): [sp+104] = max(..., +92 = r[23]) */
            if (maxTrack < r[23])
                maxTrack = r[23];
            cur += 24;
        }
    }
    /* cur = the first unconsumed (the filler); section 3 (dianxian)'s
     * count = list[cur+1] — the filler pattern continues. */

    /* SECTION 3 (dianxian, 0x52AD50-0x52B0A4): 7 + 2×count entries per
     * record (the record = 848 B = 212 ints; the stride-212 pattern =
     * the established `dianxian + i * 212`). The filler at list[cur]
     * skipped; count = list[cur+1]; count <= 0 → skip the section →
     * section 4 (the 8gAK own-count shape). */
    tmp = list[cur + 1];
    int dianxian_count = tmp.toInt(0, 10);
    cur += 2;
    if (dianxian_count > 0) {
        for (int rec = 0; rec < dianxian_count; rec++) {
            int* r = dianxian + rec * 212;   /* the 848-B record */
            tmp = list[cur];
            *(Str32*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 (the map's
                                                         * sentinel is
                                                         * OVERWRITTEN) */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 (end1) */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);         /* +12 (end2) */
            tmp = list[cur + 4];
            int pcount = tmp.toInt(0, 10);   /* +816 = the POINT
                                                         * COUNT */
            r[204] = pcount;                           /* the blez DELAY
                                                         * SLOT — stored
                                                         * even when <= 0 */
            cur += 5;
            /* THE POINTS LOOP (0x52AF40-0x52AFE4): x → +16+8k, y →
             * +20+8k; **THE BOUND IS RE-READ FROM record+816 (r[204])
             * EVERY ITERATION** — the self-referential overflow quirk
             * (count > 100 → point 100's x overwrites +816, its y
             * overwrites +820 → the bound becomes the stored x). */
            if (pcount > 0) {
                for (int k = 0; ; k++) {
                    int* px = (int*)((char*)r + 16 + 8 * k);
                    tmp = list[cur];
                    *px = tmp.toInt(0, 10);           /* x → [s0−4] */
                    tmp = list[cur + 1];
                    *(px + 1) = tmp.toInt(0, 10); /* y → [s0] */
                    cur += 2;
                    if (k + 1 >= r[204])                    /* the re-read bound */
                        break;
                }
            }
            /* THE TAIL: mode → +820; +824 = value, then the max
             * tracker (0x52B078). */
            tmp = list[cur];
            r[205] = tmp.toInt(0, 10);             /* +820 (mode) */
            tmp = list[cur + 1];
            r[206] = tmp.toInt(0, 10);   /* +824 — stored unconditionally (the
                                         * sw sits in the beqz delay slot) */
            if (maxTrack < r[206])
                maxTrack = r[206];
            cur += 2;
        }
    }
    /* cur = the first unconsumed (the filler); section 4 (3_15vbiao)'s
     * count = list[cur+1] — the filler pattern continues (the vendor:
     * 0x52B0A4 reads at(s1+1); the count<=0 path lands here too with
     * s1 = the count entry + 1 — consistent). */

    /* SECTION 4 (3_15vbiao, 0x52B0A4-0x52B4F8): 13 entries per record
     * (the record = 144 B = 36 ints). The filler at list[cur] skipped;
     * count = list[cur+1]; count <= 0 → skip → section 5. */
    tmp = list[cur + 1];
    int vbiao3_count = tmp.toInt(0, 10);
    cur += 2;
    if (vbiao3_count > 0) {
        for (int rec = 0; rec < vbiao3_count; rec++) {
            int* r = fact_3_15vbiao + rec * 36;   /* the 144-B record */
            tmp = list[cur];
            *(Str32*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 */
            tmp = list[cur + 3];
            *(double*)((char*)r + 16) = tmp.toDouble(0);  /* +16/+20 */
            tmp = list[cur + 4];
            *(double*)((char*)r + 24) = tmp.toDouble(0);  /* +24/+28 */
            tmp = list[cur + 5];
            r[8] = tmp.toInt(0, 10);         /* +32 (the FLAG — rec[8]) */
            tmp = list[cur + 6];
            r[9] = tmp.toInt(0, 10);         /* +36 */
            tmp = list[cur + 7];
            r[10] = tmp.toInt(0, 10);        /* +40 */
            tmp = list[cur + 8];
            r[13] = tmp.toInt(0, 10);        /* +52 */
            tmp = list[cur + 9];
            r[16] = tmp.toInt(0, 10);        /* +64 */
            tmp = list[cur + 10];
            r[19] = tmp.toInt(0, 10);       /* +76 */
            tmp = list[cur + 11];
            r[30] = tmp.toInt(0, 10);       /* +120 */
            tmp = list[cur + 12];
            r[31] = tmp.toInt(0, 10);       /* +124 */
            initPuTongFuTeBiaoJieXianZhu(rec);
            /* THE MAX TRACKER (0x52B4CC): the TRACKER-ONLY update from
             * record+124 (NO conditional store — the dianxian/ddszkg
             * variant-A pattern is NOT here). */
            if (maxTrack < r[31])
                maxTrack = r[31];
            cur += 13;
        }
    }
    /* cur = the first unconsumed (the filler); section 5's count =
     * list[cur+1]. */

    /* SECTION 5 (06_3abiao, 0x52B4F8-0x52B94C): **THE CLONE OF SECTION
     * 4** (the 8gAM normalized diff = EXACTLY 6 differences — the base
     * + the callback slot + the cursor register + the branch targets;
     * the tracker temp semantically identical). 13 entries/record, the
     * SAME offsets — the ONLY differences: the base + the callback. */
    tmp = list[cur + 1];
    int vbiao06_count = tmp.toInt(0, 10);
    cur += 2;
    if (vbiao06_count > 0) {
        for (int rec = 0; rec < vbiao06_count; rec++) {
            int* r = fact_06_3abiao + rec * 36;   /* the 144-B record */
            tmp = list[cur];
            *(Str32*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 */
            tmp = list[cur + 3];
            *(double*)((char*)r + 16) = tmp.toDouble(0);  /* +16/+20 */
            tmp = list[cur + 4];
            *(double*)((char*)r + 24) = tmp.toDouble(0);  /* +24/+28 */
            tmp = list[cur + 5];
            r[8] = tmp.toInt(0, 10);         /* +32 (the FLAG — rec[8]) */
            tmp = list[cur + 6];
            r[9] = tmp.toInt(0, 10);         /* +36 */
            tmp = list[cur + 7];
            r[10] = tmp.toInt(0, 10);        /* +40 */
            tmp = list[cur + 8];
            r[13] = tmp.toInt(0, 10);        /* +52 */
            tmp = list[cur + 9];
            r[16] = tmp.toInt(0, 10);        /* +64 */
            tmp = list[cur + 10];
            r[19] = tmp.toInt(0, 10);       /* +76 */
            tmp = list[cur + 11];
            r[30] = tmp.toInt(0, 10);       /* +120 */
            tmp = list[cur + 12];
            r[31] = tmp.toInt(0, 10);       /* +124 */
            initPuTongAnPeiBiaoJieXianZhu(rec);
            /* THE MAX TRACKER (0x52B91C): the tracker-only update from
             * record+124. */
            if (maxTrack < r[31])
                maxTrack = r[31];
            cur += 13;
        }
    }
    /* cur = the first unconsumed (the filler); section 6 (ddszkg)'s
     * count = list[cur+1] — the filler pattern continues. */

    /* SECTION 6 (ddszkg, 0x52B94C-0x52BD38): 12 entries per record
     * (the record = 104 B = 26 ints) — THE ALL-INT SECTION (no
     * doubles, no callback). The filler at list[cur] skipped; count =
     * list[cur+1]; count <= 0 → skip → section 7. */
    tmp = list[cur + 1];
    int ddszkg_count = tmp.toInt(0, 10);
    cur += 2;
    if (ddszkg_count > 0) {
        for (int rec = 0; rec < ddszkg_count; rec++) {
            int* r = fact_ddszkg + rec * 26;   /* the 104-B record */
            tmp = list[cur];
            *(Str32*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);         /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);         /* +16 */
            tmp = list[cur + 5];
            r[5] = tmp.toInt(0, 10);         /* +20 */
            tmp = list[cur + 6];
            r[6] = tmp.toInt(0, 10);         /* +24 */
            tmp = list[cur + 7];
            r[9] = tmp.toInt(0, 10);         /* +36 (the 8gAF
                                                         * wire-deletion coupling) */
            tmp = list[cur + 8];
            r[13] = tmp.toInt(0, 10);        /* +52 */
            tmp = list[cur + 9];
            r[14] = tmp.toInt(0, 10);        /* +56 */
            tmp = list[cur + 10];
            r[12] = tmp.toInt(0, 10);       /* +48 — THE
                                                         * OUT-OF-ORDER STORE
                                                         * (AFTER +52/+56 —
                                                         * the source-order
                                                         * quirk) */
            /* +68 = value, then the max tracker (0x52BD08). */
            tmp = list[cur + 11];
            r[17] = tmp.toInt(0, 10);   /* +68 — stored unconditionally (the
                                         * sw sits in the beqz delay slot) */
            if (maxTrack < r[17])
                maxTrack = r[17];
            cur += 12;
        }
    }
    /* cur = the first unconsumed (the filler); section 7 (dcjdq)'s
     * count = list[cur+1] — the filler pattern continues. */

    /* SECTION 7 (dcjdq, 0x52BD38-0x52C1B8): 14 entries per record
     * (the record = 136 B = 34 ints). The filler at list[cur] skipped;
     * count = list[cur+1]; count <= 0 → skip → the NOTE section. */
    tmp = list[cur + 1];
    int dcjdq_count = tmp.toInt(0, 10);
    cur += 2;
    if (dcjdq_count > 0) {
        for (int rec = 0; rec < dcjdq_count; rec++) {
            int* r = fact_dcjdq + rec * 34;   /* the 136-B record */
            tmp = list[cur];
            *(Str32*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);         /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);         /* +16 */
            tmp = list[cur + 5];
            r[5] = tmp.toInt(0, 10);         /* +20 */
            tmp = list[cur + 6];
            *(double*)((char*)r + 24) = tmp.toDouble(0);  /* +24/+28 */
            tmp = list[cur + 7];
            *(double*)((char*)r + 32) = tmp.toDouble(0);  /* +32/+36 */
            tmp = list[cur + 8];
            r[10] = tmp.toInt(0, 10);        /* +40 */
            tmp = list[cur + 9];
            r[13] = tmp.toInt(0, 10);        /* +52 */
            tmp = list[cur + 10];
            r[17] = tmp.toInt(0, 10);       /* +68 */
            tmp = list[cur + 11];
            r[20] = tmp.toInt(0, 10);       /* +80 */
            tmp = list[cur + 12];
            r[16] = tmp.toInt(0, 10);       /* +64 — THE
                                                         * OUT-OF-ORDER STORE
                                                         * (AFTER +80 — the
                                                         * same quirk as the
                                                         * ddszkg +48) */
            /* +92 = value, then the max tracker (0x52C18C). */
            tmp = list[cur + 13];
            r[23] = tmp.toInt(0, 10);   /* +92 — stored unconditionally (the
                                         * sw sits in the beqz delay slot) */
            if (maxTrack < r[23])
                maxTrack = r[23];
            cur += 14;
        }
    }
    /* cur = the first unconsumed (the filler); the NOTE section's
     * count = list[cur+1]. */

    /* THE NOTE SECTION (0x52C1BC-0x52C9B4): 6 + 7 + N entries per note
     * (the note = 56 B = 14 ints). The filler at list[cur] skipped;
     * count = list[cur+1]; count <= 0 → skip → heihezi.
     * REAL (2026-12-18): +20 = QString(QChar) ([gp−21084] is
     * QString::QString(QChar)), +48 = a QStringList (the "COW
     * 12-byte-node list" was QValueList's inlined detach/append). The deal_zhu_shi_s_data counterpart (8gAG
     * comment-only) = THIS structure. */
    tmp = list[cur + 1];
    int note_count = tmp.toInt(0, 10);
    cur += 2;
    if (note_count > 0) {
        for (int idx = 0; idx < note_count; idx++) {
            int* r = zhu_shi_s + idx * 14;   /* the 56-B note */
            /* 6 entries: 5 ints → +0..+16 (+20 QString BLOCKED) */
            tmp = list[cur];
            r[0] = tmp.toInt(0, 10);       /* +0 (the flag) */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);   /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);   /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);   /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);   /* +16 */
            /* +20 = a one-character string: list[cur+5] is the
             * character code (QChar(uchar): row 0) */
            tmp = list[cur + 5];
            *(Str32*)(void*)((char*)r + 20) =
                QString(QChar((uchar)tmp.toInt(0, 10)));
            cur += 6;
            /* 7 entries: 2 ints → +24/+28; QString → +32; int → +36;
             * QString → +40; QString → +44; the inner count N */
            tmp = list[cur];
            r[6] = tmp.toInt(0, 10);       /* +24 */
            tmp = list[cur + 1];
            r[7] = tmp.toInt(0, 10);   /* +28 */
            tmp = list[cur + 2];
            *(Str32*)(void*)((char*)r + 32) = tmp;  /* +32 */
            tmp = list[cur + 3];
            r[9] = tmp.toInt(0, 10);   /* +36 */
            tmp = list[cur + 4];
            *(Str32*)(void*)((char*)r + 40) = tmp;  /* +40 */
            tmp = list[cur + 5];
            *(Str32*)(void*)((char*)r + 44) = tmp;  /* +44 */
            tmp = list[cur + 6];
            int n_inner = tmp.toInt(0, 10);   /* the inner N */
            cur += 7;
            /* THE INNER LOOP: N lines appended to the QStringList at
             * +48 (straight from list[], no tmp; Qt's inline append
             * detaches twice) */
            for (int j = 0; j < n_inner; j++) {
                ((StrList32*)(void*)((char*)r + 48))->append(list[cur]);
                cur++;
            }
            /* +52 NEVER WRITTEN (the map's "byte +52" — open). */
        }
    }
    /* cur = the first unconsumed (the filler); heihezi's count =
     * list[cur+1]. */

    /* SECTION 8 (heihezi, 0x52C9B8-0x52CC18): THE SIMPLEST SECTION —
     * 7 entries per record (the record = 28 B = 7 ints): 6 ints → +0
     * (the flag)..+20 + the QString → +24. The 8gAE heihezi[i*7] scan
     * stride CORROBORATES. NO tracker, NO callback, NO doubles. */
    tmp = list[cur + 1];
    int heihezi_count = tmp.toInt(0, 10);
    cur += 2;
    if (heihezi_count > 0) {
        for (int rec = 0; rec < heihezi_count; rec++) {
            int* r = heihezi + rec * 7;   /* the 28-B record */
            tmp = list[cur];
            r[0] = tmp.toInt(0, 10);       /* +0 (the flag) */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);   /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);   /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);   /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);   /* +16 */
            tmp = list[cur + 5];
            r[5] = tmp.toInt(0, 10);   /* +20 */
            tmp = list[cur + 6];
            *(Str32*)(void*)((char*)r + 24) = tmp;  /* +24 name */
            cur += 7;
        }
    }
    /* cur = the first unconsumed (the filler); phase 1's count =
     * list[cur+1]. */

    /* PHASE 1 (0x52CC1C-0x52CEA8): CONSUMPTION-ONLY — the field writes
     * are BLOCKED: [gp−27840] (0x645A20 — 594 refs — THE CENTRAL
     * GLOBAL OBJECT) identity open (the stride-68 records — no matching
     * array in the reconstruction; the ±4 record-origin ambiguity).
     * The vendor also runs [gp−30896](base+64, de−8060) on the count<=0
     * path (the constant-init — BLOCKED). 7 entries/iteration × count1
     * (the preamble s0 += 2 — re-verified 8gB1: `addiu s0,s0,2`, NOT
     * s8 — + 7/iter; the unified model holds: count = list[cur+1],
     * cur += 2, consume 7×count). */
    /* THE PROGRAM VARIABLES (0x52CC68): count → myallbl.num (the loop
     * re-reads it); 7 entries per variable. Afterwards, unconditionally,
     * variable 0 (the time variable "t") gets the value "0". */
    tmp = list[cur + 1];
    myallbl.num = tmp.toInt(0, 10);
    cur += 2;
    for (int i = 0; i < myallbl.num; i++) {
        tmp = list[cur];
        myallbl.b[i].i4 = tmp.toInt(0, 10);
        tmp = list[cur + 1];
        myallbl.b[i].i8 = tmp.toInt(0, 10);
        tmp = list[cur + 2];
        myallbl.b[i].name = tmp;
        tmp = list[cur + 3];
        myallbl.b[i].text = tmp;
        tmp = list[cur + 4];
        myallbl.b[i].value = tmp;
        tmp = list[cur + 5];
        myallbl.b[i].s64 = tmp;
        tmp = list[cur + 6];
        myallbl.b[i].s40 = tmp;
        cur += 7;
    }
    myallbl.b[0].value = "0";

    /* PHASE 2 (0x52CEC4-0x52D944): THE FUN_GRAPH-CANDIDATE RECORDS —
     * 71 entries/record (the 21-entry header + the 5×10 inner); the
     * record = 384 B = 96 ints → **fun_graph[960] (10×384) — the
     * stride-384 target**. The preamble: count2 = list[cur+1];
     * count2 <= 0 → skip → the pic gate. THE REGISTRATION (#462(4) +
     * [gp−29568](s0) + [s8] = s0 — the parallel array [gp−31260]) and
     * THE PER-RECORD CALLBACKS ([gp−21472](rec) + [gp−28476](rec)) =
     * BLOCKED (external). */
    tmp = list[cur + 1];
    int phase2_count = tmp.toInt(0, 10);
    cur += 2;
    if (phase2_count > 0) {
        for (int rec = 0; rec < phase2_count; rec++) {
            int* r = fun_graph + rec * 96;   /* the 384-B record */
            fun_graph_map[rec] = new QImage;   /* 0x52CF1C */
            /* --- THE 21-ENTRY HEADER --- */
            tmp = list[cur];
            *(double*)((char*)r + 0) = tmp.toDouble(0);       /* +0/+4 */
            tmp = list[cur + 1];
            *(double*)((char*)r + 8) = tmp.toDouble(0);   /* +8/+12 */
            /* the 4 FLOATs (#242 toDouble + cvt.s.d — double→float): */
            tmp = list[cur + 2];
            *(float*)((char*)r + 16) = (float)tmp.toDouble(0);
            tmp = list[cur + 3];
            *(float*)((char*)r + 20) = (float)tmp.toDouble(0);
            tmp = list[cur + 4];
            *(float*)((char*)r + 24) = (float)tmp.toDouble(0);
            tmp = list[cur + 5];
            *(float*)((char*)r + 28) = (float)tmp.toDouble(0);
            tmp = list[cur + 6];
            r[8] = tmp.toInt(0, 10);    /* +32 */
            tmp = list[cur + 7];
            r[9] = tmp.toInt(0, 10);    /* +36 */
            tmp = list[cur + 8];
            r[10] = tmp.toInt(0, 10);   /* +40 */
            /* THE "true" BYTE FLAGS (#681/76 = QString operator== vs
             * de−1508 = "true"): 1 on match, 0 on mismatch (the cold
             * blocks' `sb zero`): */
            tmp = list[cur + 9];
            ((char*)r)[44] = (tmp == "true") ? 1 : 0;
            tmp = list[cur + 10];
            ((char*)r)[45] = (tmp == "true") ? 1 : 0;
            tmp = list[cur + 11];
            *(Str32*)(void*)((char*)r + 48) = tmp;  /* +48 */
            tmp = list[cur + 12];
            ((char*)r)[52] = (tmp == "true") ? 1 : 0;
            tmp = list[cur + 13];
            *(Str32*)(void*)((char*)r + 56) = tmp;  /* +56 */
            tmp = list[cur + 14];
            ((char*)r)[60] = (tmp == "true") ? 1 : 0;
            tmp = list[cur + 15];
            r[16] = tmp.toInt(0, 10);  /* +64 */
            tmp = list[cur + 16];
            r[17] = tmp.toInt(0, 10);  /* +68 (an INT — the
                                                     * anon fn's "flag +68") */
            tmp = list[cur + 17];
            r[18] = tmp.toInt(0, 10);  /* +72 */
            tmp = list[cur + 18];
            r[19] = tmp.toInt(0, 10);  /* +76 */
            tmp = list[cur + 19];
            r[20] = tmp.toInt(0, 10);  /* +80 */
            tmp = list[cur + 20];
            r[21] = tmp.toInt(0, 10);  /* +84 */
            cur += 21;
            /* --- THE INNER LOOP (5 iterations × 10 entries; the bound:
             * the counter vs 5 — the s0/s4/s5 += 4 + s2 += 8 stride
             * split (512−128 = 384) = the record arithmetic) --- */
            for (int k = 0; k < 5; k++) {
                tmp = list[cur];
                r[22 + k] = tmp.toInt(0, 10);          /* +88+4k */
                tmp = list[cur + 1];
                r[27 + k] = tmp.toInt(0, 10);      /* +108+4k */
                tmp = list[cur + 2];
                *(Str32*)(void*)((char*)r + 128 + 4 * k) = tmp;   /* +128+4k */
                tmp = list[cur + 3];
                *(Str32*)(void*)((char*)r + 148 + 4 * k) = tmp;   /* +148+4k */
                tmp = list[cur + 4];
                r[42 + k] = tmp.toInt(0, 10);      /* +168+4k */
                tmp = list[cur + 5];
                *(double*)((char*)r + 192 + 8 * k) = tmp.toDouble(0);  /* +192+8k */
                tmp = list[cur + 6];
                *(double*)((char*)r + 232 + 8 * k) = tmp.toDouble(0);  /* +232+8k */
                tmp = list[cur + 7];
                r[68 + k] = tmp.toInt(0, 10);      /* +272+4k */
                tmp = list[cur + 8];
                *(double*)((char*)r + 296 + 8 * k) = tmp.toDouble(0);  /* +296+8k */
                tmp = list[cur + 9];
                *(double*)((char*)r + 336 + 8 * k) = tmp.toDouble(0);  /* +336+8k */
                cur += 10;
            }
            make_fun_graph_bitmap(rec);
            prepar_fun_graph(rec);
        }
    }
    /* cur = the first unconsumed (the filler); THE PIC GATE entry =
     * list[cur] (the gate reads at(s1) DIRECTLY — not a filler skip). */

    /* THE PICTURE SECTION (0x52D948): only when the entry at cur is
     * GB("[图片]") (compared straight off list[]); 3 ints per picture
     * → pic[i] +4/+8/+12. */
    if (list[cur] == GB("[\xcd\xbc\xc6\xac]")) {     /* GBK "[图片]" */
        tmp = list[cur + 1];
        int n = tmp.toInt(0, 10);
        cur += 2;
        for (int i = 0; i < n; i++) {
            tmp = list[cur];
            PIC(i).x = tmp.toInt(0, 10);
            tmp = list[cur + 1];
            PIC(i).y = tmp.toInt(0, 10);
            tmp = list[cur + 2];
            PIC(i).flag = tmp.toInt(0, 10);
            cur += 3;
        }
    }
    /* THE PROGRAM SECTION (0x52DB2C): only when the entry is
     * GB("[程序]"); count → myallcx.num; per program 4 ints (the first =
     * its line count n) then n lines. Both loop bounds are re-read from
     * memory. */
    if (list[cur] == GB("[\xb3\xcc\xd0\xf2]")) {     /* GBK "[程序]" */
        tmp = list[cur + 1];
        myallcx.num = tmp.toInt(0, 10);
        cur += 2;
        for (int i = 0; i < myallcx.num; i++) {
            tmp = list[cur];
            myallcx.c[i].n = tmp.toInt(0, 10);
            tmp = list[cur + 1];
            myallcx.c[i].i4 = tmp.toInt(0, 10);
            tmp = list[cur + 2];
            myallcx.c[i].i8 = tmp.toInt(0, 10);
            tmp = list[cur + 3];
            myallcx.c[i].i12 = tmp.toInt(0, 10);
            cur += 4;
            for (int j = 0; j < myallcx.c[i].n; j++) {
                tmp = list[cur];
                cur++;
                myallcx.c[i].line[j] = tmp;
            }
        }
    }
    /* files newer than 1.0 end with the background colour (read
     * straight off list[], no tmp) */
    if (ver > 1.0)
        m_bgColor = list[cur].toInt(0, 10);
    for (int i = 0; i < 200; i++) {
        if (FOBJ(i).flag == 0)
            break;
        make_fact_two_obj_pic(i);
    }
    jie_dot_no = maxTrack;

}

void VLECanvasView::saveDataList(QStringList& list)
{
    /* @0x535b4c (48964 B), the largest function in VLE: serialises the
     * whole experiment into list, one string per value. The reader is
     * readDataList. Layout: the version "NOAH VLC V2.1", then each
     * section as [marker] count records...; component counts are the
     * first record whose in-use word is 0 (max 200/50/500/100/10/200).
     * Sections in order: 两端元件 (fact_two_obj), 滑动变阻器 (fact_hdbzq),
     * 电线 (dianxian), 3~15v伏特表, 0.6~3A安培表, 单刀双掷开关, 电磁继电器,
     * 多行注释 (zhu_shi_s), 黑盒子, 变量 (myallbl), 曲线 (fun_graph),
     * 图片 (pic), 程序 (myallcx); then the background colour and "over".
     * Every value goes through one QString s and the out-of-line
     * QValueList<QString>::append, as in the vendor. Doubles use
     * QString::number(double) ('g', 6).
     *
     * This replaces an earlier mirror of the reader that omitted the
     * 多行注释 section and the final "over", so notes were lost on save.
     * Checked against the disassembly only; never run. */
    list.clear();
    QString s;
    int n, i, j;

    QString ver = GB("NOAH VLC V%1").arg(2.1);
    list.append(ver);

    list.append(GB("[\xc1\xbd\xb6\xcb\xd4\xaa\xbc\xfe]"));        /* [两端元件] */
    for (n = 0; n < 200; n++)
        if (FOBJ(n).flag == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = FOBJ(i).name;
        list.append(s);
        s = QString::number(FOBJ(i).type);
        list.append(s);
        s = QString::number(FOBJ(i).flag);
        list.append(s);
        s = QString::number(FOBJ(i).show);
        list.append(s);
        s = QString::number(FOBJ(i).w16);
        list.append(s);
        s = QString::number(FOBJ(i).x);
        list.append(s);
        s = QString::number(FOBJ(i).y);
        list.append(s);
        s = QString::number(FOBJ(i).jd[0]);
        list.append(s);
        s = QString::number(FOBJ(i).jd[1]);
        list.append(s);
        s = QString::number(FOBJ(i).jd[2]);
        list.append(s);
        s = QString::number(FOBJ(i).d232);
        list.append(s);
        s = QString::number(FOBJ(i).d240);
        list.append(s);
        s = QString::number(FOBJ(i).d248);
        list.append(s);
        s = QString::number(FOBJ(i).d256);
        list.append(s);
        s = QString::number(FOBJ(i).d264);
        list.append(s);
        s = QString::number(FOBJ(i).d272);
        list.append(s);
        s = QString::number(FOBJ(i).d280);
        list.append(s);
        for (j = 0; j < 8; j++) {
            s = QString::number(FOBJ(i).pal[j * 2]);
            list.append(s);
            s = QString::number(FOBJ(i).pal[j * 2 + 1]);
            list.append(s);
        }
        for (j = 0; j < 8; j++) {
            s = QString::number(FOBJ(i).pal[16 + j * 2]);
            list.append(s);
            s = QString::number(FOBJ(i).pal[16 + j * 2 + 1]);
            list.append(s);
        }
        for (j = 0; j < 8; j++) {
            s = QString::number(FOBJ(i).pal[32 + j * 2]);
            list.append(s);
            s = QString::number(FOBJ(i).pal[32 + j * 2 + 1]);
            list.append(s);
        }
    }

    list.append(GB("[\xbb\xac\xb6\xaf\xb1\xe4\xd7\xe8\xc6\xf7]"));  /* [滑动变阻器] */
    for (n = 0; n < 50; n++)
        if (fact_hdbzq[n * 56 + 3] == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        int* r = fact_hdbzq + i * 56;
        s = *(Str32*)(void*)r;
        list.append(s);
        s = QString::number(r[1]);
        list.append(s);
        s = QString::number(r[2]);
        list.append(s);
        s = QString::number(r[3]);
        list.append(s);
        s = QString::number(r[4]);
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 6));
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 8));
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 10));
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 12));
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 14));
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 16));
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 18));
        list.append(s);
        s = QString::number(r[20]);
        list.append(s);
        s = QString::number(r[21]);
        list.append(s);
        s = QString::number(r[22]);
        list.append(s);
        s = QString::number(r[23]);
        list.append(s);
        s = QString::number(r[24]);
        list.append(s);
        s = QString::number(r[27]);
        list.append(s);
        s = QString::number(r[28]);
        list.append(s);
        s = QString::number(r[31]);
        list.append(s);
        s = QString::number(r[32]);
        list.append(s);
        s = QString::number(r[35]);
        list.append(s);
        s = QString::number(r[36]);
        list.append(s);
        s = QString::number(r[39]);
        list.append(s);
    }

    list.append(GB("[\xb5\xe7\xcf\xdf]"));                        /* [电线] */
    for (n = 0; n < 500; n++)
        if (dianxian[n * 212 + 205] == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        int* r = dianxian + i * 212;
        s = *(Str32*)(void*)r;
        list.append(s);
        s = QString::number(r[1]);
        list.append(s);
        s = QString::number(r[2]);
        list.append(s);
        s = QString::number(r[3]);
        list.append(s);
        s = QString::number(r[204]);
        list.append(s);
        for (j = 0; j < r[204]; j++) {
            s = QString::number(r[4 + j * 2]);
            list.append(s);
            s = QString::number(r[5 + j * 2]);
            list.append(s);
        }
        s = QString::number(r[205]);
        list.append(s);
        s = QString::number(r[206]);
        list.append(s);
    }

    list.append(GB("[3~15v\xb7\xfc\xcc\xd8\xb1\xed]"));           /* [3~15v伏特表] */
    for (n = 0; n < 200; n++)
        if (fact_3_15vbiao[n * 36 + 8] == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        int* r = fact_3_15vbiao + i * 36;
        s = *(Str32*)(void*)r;
        list.append(s);
        s = QString::number(r[1]);
        list.append(s);
        s = QString::number(r[2]);
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 4));
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 6));
        list.append(s);
        s = QString::number(r[8]);
        list.append(s);
        s = QString::number(r[9]);
        list.append(s);
        s = QString::number(r[10]);
        list.append(s);
        s = QString::number(r[13]);
        list.append(s);
        s = QString::number(r[16]);
        list.append(s);
        s = QString::number(r[19]);
        list.append(s);
        s = QString::number(r[30]);
        list.append(s);
        s = QString::number(r[31]);
        list.append(s);
    }

    list.append(GB("[0.6~3A\xb0\xb2\xc5\xe0\xb1\xed]"));          /* [0.6~3A安培表] */
    for (n = 0; n < 200; n++)
        if (fact_06_3abiao[n * 36 + 8] == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        int* r = fact_06_3abiao + i * 36;
        s = *(Str32*)(void*)r;
        list.append(s);
        s = QString::number(r[1]);
        list.append(s);
        s = QString::number(r[2]);
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 4));
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 6));
        list.append(s);
        s = QString::number(r[8]);
        list.append(s);
        s = QString::number(r[9]);
        list.append(s);
        s = QString::number(r[10]);
        list.append(s);
        s = QString::number(r[13]);
        list.append(s);
        s = QString::number(r[16]);
        list.append(s);
        s = QString::number(r[19]);
        list.append(s);
        s = QString::number(r[30]);
        list.append(s);
        s = QString::number(r[31]);
        list.append(s);
    }

    list.append(GB("[\xb5\xa5\xb5\xb6\xcb\xab\xd6\xc0\xbf\xaa\xb9\xd8]"));  /* [单刀双掷开关] */
    for (n = 0; n < 50; n++)
        if (fact_ddszkg[n * 26 + 3] == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        int* r = fact_ddszkg + i * 26;
        s = *(Str32*)(void*)r;
        list.append(s);
        s = QString::number(r[1]);
        list.append(s);
        s = QString::number(r[2]);
        list.append(s);
        s = QString::number(r[3]);
        list.append(s);
        s = QString::number(r[4]);
        list.append(s);
        s = QString::number(r[5]);
        list.append(s);
        s = QString::number(r[6]);
        list.append(s);
        s = QString::number(r[9]);
        list.append(s);
        s = QString::number(r[13]);
        list.append(s);
        s = QString::number(r[14]);
        list.append(s);
        s = QString::number(r[12]);
        list.append(s);
        s = QString::number(r[17]);
        list.append(s);
    }

    list.append(GB("[\xb5\xe7\xb4\xc5\xbc\xcc\xb5\xe7\xc6\xf7]"));  /* [电磁继电器] */
    for (n = 0; n < 50; n++)
        if (fact_dcjdq[n * 34 + 3] == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        int* r = fact_dcjdq + i * 34;
        s = *(Str32*)(void*)r;
        list.append(s);
        s = QString::number(r[1]);
        list.append(s);
        s = QString::number(r[2]);
        list.append(s);
        s = QString::number(r[3]);
        list.append(s);
        s = QString::number(r[4]);
        list.append(s);
        s = QString::number(r[5]);
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 6));
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 8));
        list.append(s);
        s = QString::number(r[10]);
        list.append(s);
        s = QString::number(r[13]);
        list.append(s);
        s = QString::number(r[17]);
        list.append(s);
        s = QString::number(r[20]);
        list.append(s);
        s = QString::number(r[16]);
        list.append(s);
        s = QString::number(r[23]);
        list.append(s);
    }

    list.append(GB("[\xb6\xe0\xd0\xd0\xd7\xa2\xca\xcd]"));        /* [多行注释] */
    for (n = 0; n < 100; n++)
        if (ZSS(n).flag == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = QString::number(ZSS(i).flag);
        list.append(s);
        s = QString::number(ZSS(i).x);
        list.append(s);
        s = QString::number(ZSS(i).y);
        list.append(s);
        s = QString::number(ZSS(i).w12);
        list.append(s);
        s = QString::number(ZSS(i).w16);
        list.append(s);
        s = ZSS(i).s20;
        list.append(s);
        s = QString::number(ZSS(i).w24);
        list.append(s);
        s = QString::number(ZSS(i).w28);
        list.append(s);
        s = ZSS(i).s32;
        list.append(s);
        s = QString::number(ZSS(i).w36);
        list.append(s);
        s = ZSS(i).s40;
        list.append(s);
        s = ZSS(i).s44;
        list.append(s);
        s = QString::number(ZSS(i).lines.count());
        list.append(s);
        for (uint k = 0; k < ZSS(i).lines.count(); k++)
            list.append(ZSS(i).lines[k]);
    }

    list.append(GB("[\xba\xda\xba\xd0\xd7\xd3]"));                /* [黑盒子] */
    for (n = 0; n < 100; n++)
        if (heihezi[n * 7] == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        int* r = heihezi + i * 7;
        s = QString::number(r[0]);
        list.append(s);
        s = QString::number(r[1]);
        list.append(s);
        s = QString::number(r[2]);
        list.append(s);
        s = QString::number(r[3]);
        list.append(s);
        s = QString::number(r[4]);
        list.append(s);
        s = QString::number(r[5]);
        list.append(s);
        s = *(Str32*)(void*)(r + 6);
        list.append(s);
    }

    list.append(GB("[\xb1\xe4\xc1\xbf]"));                        /* [变量] */
    s = QString::number(myallbl.num);
    list.append(s);
    for (i = 0; i < myallbl.num; i++) {
        s = QString::number(myallbl.b[i].i4);
        list.append(s);
        s = QString::number(myallbl.b[i].i8);
        list.append(s);
        s = myallbl.b[i].name;
        list.append(s);
        s = myallbl.b[i].text;
        list.append(s);
        s = myallbl.b[i].value;
        list.append(s);
        s = myallbl.b[i].s64;
        list.append(s);
        s = myallbl.b[i].s40;
        list.append(s);
    }

    list.append(GB("[\xc7\xfa\xcf\xdf]"));                        /* [曲线] */
    for (n = 0; n < 10; n++)
        if (fun_graph[n * 96 + 17] == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        int* r = fun_graph + i * 96;
        char* b = (char*)r;
        s = QString::number(*(double*)(void*)r);
        list.append(s);
        s = QString::number(*(double*)(void*)(r + 2));
        list.append(s);
        s = QString::number(*(float*)(void*)(r + 4));
        list.append(s);
        s = QString::number(*(float*)(void*)(r + 5));
        list.append(s);
        s = QString::number(*(float*)(void*)(r + 6));
        list.append(s);
        s = QString::number(*(float*)(void*)(r + 7));
        list.append(s);
        s = QString::number(r[8]);
        list.append(s);
        s = QString::number(r[9]);
        list.append(s);
        s = QString::number(r[10]);
        list.append(s);
        if (b[44])
            list.append("true");
        else
            list.append("false");
        if (b[45])
            list.append("true");
        else
            list.append("false");
        s = *(Str32*)(void*)(r + 12);
        list.append(s);
        if (b[52])
            list.append("true");
        else
            list.append("false");
        s = *(Str32*)(void*)(r + 14);
        list.append(s);
        if (b[60])
            list.append("true");
        else
            list.append("false");
        s = QString::number(r[16]);
        list.append(s);
        s = QString::number(r[17]);
        list.append(s);
        s = QString::number(r[18]);
        list.append(s);
        s = QString::number(r[19]);
        list.append(s);
        s = QString::number(r[20]);
        list.append(s);
        s = QString::number(r[21]);
        list.append(s);
        for (j = 0; j < 5; j++) {
            s = QString::number(r[22 + j]);
            list.append(s);
            s = QString::number(r[27 + j]);
            list.append(s);
            s = *(Str32*)(void*)(r + 32 + j);
            list.append(s);
            s = *(Str32*)(void*)(r + 37 + j);
            list.append(s);
            s = QString::number(r[42 + j]);
            list.append(s);
            s = QString::number(*(double*)(void*)(r + 48 + j * 2));
            list.append(s);
            s = QString::number(*(double*)(void*)(r + 58 + j * 2));
            list.append(s);
            s = QString::number(r[68 + j]);
            list.append(s);
            s = QString::number(*(double*)(void*)(r + 74 + j * 2));
            list.append(s);
            s = QString::number(*(double*)(void*)(r + 84 + j * 2));
            list.append(s);
        }
    }

    list.append(GB("[\xcd\xbc\xc6\xac]"));                        /* [图片] */
    for (n = 0; n < 200; n++)
        if (PIC(n).flag == 0)
            break;
    s = QString::number(n);
    list.append(s);
    for (i = 0; i < n; i++) {
        s = QString::number(PIC(i).x);
        list.append(s);
        s = QString::number(PIC(i).y);
        list.append(s);
        s = QString::number(PIC(i).flag);
        list.append(s);
    }

    list.append(GB("[\xb3\xcc\xd0\xf2]"));                        /* [程序] */
    s = QString::number(myallcx.num);
    list.append(s);
    for (i = 0; i < myallcx.num; i++) {
        s = QString::number(myallcx.c[i].n);
        list.append(s);
        s = QString::number(myallcx.c[i].i4);
        list.append(s);
        s = QString::number(myallcx.c[i].i8);
        list.append(s);
        s = QString::number(myallcx.c[i].i12);
        list.append(s);
        for (j = 0; j < myallcx.c[i].n; j++) {
            s = myallcx.c[i].line[j];
            list.append(s);
        }
    }

    list.append(GB("%1").arg((int)m_bgColor));
    list.append("over");
}

void VLECanvasView::do_found_lian1(int x, int y)
{
    /* @0x526b98 (780 B — DECODED, 8fG REAL): the wire-connection dot
     * placer. THE MACHINE (the CFG merge @0x526c04 — both paths):
     * if (dianxian_lian1 == 1) → the SECOND call: m_back = m_screen;
     * VLPainter painter(&m_screen) (@0x4633EC — VLPainter : QPainter);
     * QColor::setRgb(150, 150, 250) (the light-blue); QPen(color, 2,
     * SolidLine); painter.setPen; ~pen; painter.drawLine(dot_x, dot_y,
     * word584, word588) — THE TYPE CONFUSION: +584/+588 = m_coords576
     * [2]/[3] — moveHuaPian reads them as FLOAT (lwc1) but drawLine
     * takes the RAW WORDS (lw → int args — the vendor's type confusion,
     * kept literally via the int* casts); old_x = word584; old_y =
     * word588; painter.end(); m_original = m_screen; THEN the merge:
     * else (the FIRST call): straight to the merge. THE MERGE
     * (@0x526c04): data = [m_original+12] (the QPixmap data — the
     * offset cast — the paintEvent back-buffer check's offset); if
     * (data) { dianxian_lian1 = 1; if ([data+4] (the w)) { the adopt:
     * m_screen = m_original; m_back = m_screen; qt2Resize(m_original, 0,
     * 0); repaint(0, 0, r[2]-r[0]+1, r[3]-r[1]+1, FALSE) — the +76
     * rect (newProject's) } }. THE STORE (@0x526c24 — both paths):
     * old_x = x; old_y = y; dot_x = x; dot_y = y. */
    if (dianxian_lian1 == 1) {
        /* The second call — the wire segment */
        m_back = m_screen;
        VLPainter painter((QPaintDevice*)&m_screen);
        QColor color(150, 150, 250);
        painter.setPen(QPen(color, 2, Qt::SolidLine));
        painter.drawLine(dot_x, dot_y,
                         *(int*)&m_coords576[2], *(int*)&m_coords576[3]);
        old_x = *(int*)&m_coords576[2];
        old_y = *(int*)&m_coords576[3];
        painter.end();
        m_original = m_screen;
    }
    /* THE MERGE @0x526c04 — the adoption check */
    void* data = *(void**)((char*)&m_original + 12);   /* the [m_original+12] */
    dianxian_lian1 = 1;      /* unconditional (Ghidra + objdump, 2026-12-18;
                                ours set it only for non-null data) */
    if (data) {
        if (*(int*)((char*)data + 4)) {                /* the [data+4] = w */
            m_screen = m_original;
            m_back = m_screen;
            qt2Resize(m_original, 0, 0);
            int r[4] = { rect().left(), rect().top(), rect().right(), rect().bottom() };   /* Qt 2 QWidget crect */
            repaint(0, 0, r[2] - r[0] + 1, r[3] - r[1] + 1);
        }
    }
    /* THE STORE @0x526c24 */
    old_x = x;
    old_y = y;
    dot_x = x;
    dot_y = y;
}

void prepar_fun_graph(int i)
{
    /* Record fields are re-addressed on each use, as in the vendor
     * (2026-12-19). NV is the GBK text "无变量" (no variable). */
#define R (*(FunGraphRec (*)[10])fun_graph)[i]
#define NV GB("\xce\xde\xb1\xe4\xc1\xbf")
    R.t = 0;
    if (R.inUse != 0 && R.runState != 2) {
        for (int k = 0; k < 5; k++) {
            if (myallbl.nametoindex(R.xName[k]) == -1)
                R.xName[k] = NV;
            if (myallbl.nametoindex(R.yName[k]) == -1)
                R.yName[k] = NV;
            bool bothNone = R.xName[k] == NV && R.yName[k] == NV;
            if (!bothNone) {
                if (R.xName[k] == NV)
                    R.prevX[k] = 0;
                else
                    R.prevX[k] = myallbl.b[myallbl.nametoindex(R.xName[k])].value.toDouble(0);
                if (R.yName[k] == NV)
                    R.prevY[k] = 0;
                else
                    R.prevY[k] = myallbl.b[myallbl.nametoindex(R.yName[k])].value.toDouble(0);
            }
        }
    }
#undef NV
#undef R
}

#define GBK_QUXIAN_FULL \
    "\xc4\xfa\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xca\xb5" \
    "\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xba\xaf\xca\xfd\xb6\xd4" \
    "\xcf\xf3\xa1\xa3" /* 您已经用完了实验室中的函数对象。 @0x5D11BC */

/* @0x532004: a function curve (fun_graph record, 384 B; 8 usable of
 * 10). Default x range -60..60 (the floats at +24/+28). Notes 16 §85. */
int VLECanvasView::createQuXian()
{
    int i;
    int* p = &fun_graph[17];
    for (i = 0; i < 10; i++, p += 96)
        if (*p == 0)
            break;
    if (i >= 8) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_QUXIAN_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    fun_graph[i * 96 + 17] = 1;                     /* +68 the in-use flag */
    fun_graph[i * 96 + 18] = m_icoords576[2];       /* +72 */
    fun_graph[i * 96 + 19] = m_icoords576[3];       /* +76 */
    ((float*)fun_graph)[i * 96 + 6] = -60.0f;       /* +24 x min */
    ((float*)fun_graph)[i * 96 + 7] = 60.0f;        /* +28 x max */
    fun_graph_map[i] = new QImage;
    just_obj_no = i;
    make_fun_graph_bitmap(i);
    creat_key = 0;
    return 1;
}

#define GBK_YINCHUXIAN \
    "\xd2\xfd\xb3\xf6\xcf\xdf" /* 引出线 @0x5D123C */

/* @0x532A48 (1276 B): the 引出线 (lead, type 83). The name is plain
 * 引出线, with no number and no dingyibl. Its picture is a copy of
 * bmp_yinchuxian. Vendor quirk kept: when the table is full it reports
 * the diode's message (实验室中的二极管已经用完了。). Notes 16 §91. */
int VLECanvasView::createDaoXian()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_ERJI_GUAN_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 83;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[32] = 21;
    FOBJ(i).pal[33] = 3;
    FOBJ(i).pal[34] = 21;
    FOBJ(i).pal[35] = 3;
    FOBJ(i).pal[36] = 3;
    FOBJ(i).pal[37] = 21;
    FOBJ(i).pal[38] = 3;
    FOBJ(i).pal[39] = 21;
    FOBJ(i).pal[40] = 21;
    FOBJ(i).pal[41] = 3;
    FOBJ(i).pal[42] = 21;
    FOBJ(i).pal[43] = 21;
    FOBJ(i).pal[44] = 3;
    FOBJ(i).pal[0] = -18;
    FOBJ(i).pal[45] = 21;
    FOBJ(i).pal[46] = 3;
    FOBJ(i).pal[47] = 21;
    FOBJ(i).pal[1] = 0;
    FOBJ(i).pal[16] = 18;
    FOBJ(i).pal[2] = -18;
    FOBJ(i).pal[17] = 0;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[18] = 18;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).name = GB(GBK_YINCHUXIAN);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).w16 = 0;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    creat_key = 0;
    FOBJ(i).d232 = 0.0;
    FOBJ(i).d240 = 0.0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = img;
    *img = bmp_yinchuxian.copy();
    return 1;
}

/* @0x533328: the 二极管 (type 82). Picture: make_fact_two_obj_pic. Notes 16 §84. */
int VLECanvasView::createErJiGuan()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_ERJI_GUAN_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).type = 82;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[46] = 4;
    FOBJ(i).pal[32] = 16;
    FOBJ(i).pal[43] = 17;
    FOBJ(i).pal[2] = -13;
    FOBJ(i).pal[18] = 14;
    FOBJ(i).pal[33] = 4;
    FOBJ(i).pal[34] = 16;
    FOBJ(i).pal[35] = 4;
    FOBJ(i).pal[36] = 4;
    FOBJ(i).pal[38] = 4;
    FOBJ(i).pal[37] = 17;
    FOBJ(i).pal[40] = 16;
    FOBJ(i).pal[41] = 4;
    FOBJ(i).pal[39] = 17;
    FOBJ(i).pal[1] = 0;
    FOBJ(i).pal[42] = 16;
    FOBJ(i).pal[17] = 0;
    FOBJ(i).pal[45] = 17;
    FOBJ(i).pal[44] = 4;
    FOBJ(i).pal[0] = -13;
    FOBJ(i).pal[16] = 14;
    FOBJ(i).pal[47] = 17;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).name = GB(GBK_ERJI_GUAN);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).w16 = 0;
    FOBJ(i).d232 = 0.0;
    just_obj_no = i;
    creat_key = 0;
    make_fact_two_obj_pic(i);
    return 1;
}

/* @0x533C30: the 交流发电机 (type 93). Picture: a blank QImage. Also bumps the +580 counter. Notes 16 §84. */
int VLECanvasView::createJiuLiuFaDianJi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DEVICE_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).type = 93;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[32] = 41;
    FOBJ(i).pal[47] = 28;
    FOBJ(i).pal[0] = 3;
    FOBJ(i).pal[3] = 33;
    FOBJ(i).pal[18] = -6;
    FOBJ(i).pal[33] = 28;
    FOBJ(i).pal[34] = 41;
    FOBJ(i).pal[35] = 28;
    FOBJ(i).pal[37] = 28;
    FOBJ(i).pal[1] = 33;
    FOBJ(i).pal[38] = 41;
    FOBJ(i).pal[39] = 28;
    FOBJ(i).pal[40] = 41;
    FOBJ(i).pal[36] = 41;
    FOBJ(i).pal[41] = 28;
    FOBJ(i).pal[42] = 41;
    FOBJ(i).pal[44] = 41;
    FOBJ(i).pal[46] = 41;
    FOBJ(i).pal[45] = 28;
    FOBJ(i).pal[2] = 3;
    FOBJ(i).pal[17] = 47;
    FOBJ(i).pal[16] = -6;
    FOBJ(i).pal[19] = 47;
    FOBJ(i).pal[43] = 28;
    FOBJ(i).name = GB(GBK_JIULIUFADIANJI);
    int jd = jie_dot_no;
    FOBJ(i).w16 = 0;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).d240 = 0.0;
    creat_key = 0;
    FOBJ(i).d256 = 0.0;
    FOBJ(i).d264 = 5.0;
    FOBJ(i).d272 = 5.0;
    FOBJ(i).flag = 1;
    FOBJ(i).d232 = 1.0;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    FOBJ(i).jd[0] = jd + 1;
    QImage* img = new QImage;           /* a blank picture */
    m_icoords576[1]++;                  /* +580 */
    bmp_fact_two_obj[i] = img;
    return 1;
}

#define GBK_CHILIXIAN \
    "\xbd\xf0\xca\xf4\xb8\xcb\xc7\xd0\xb8\xee\xb4\xc5\xc1\xa6\xcf\xdf" /* 金属杆切割磁力线 @0x5D12B8 */

/* @0x534AF4 (1276 B): the 金属杆切割磁力线 (rod cutting the field
 * lines, type 92), drawn by Draw_qiege_and_jinshugan. The rod starts at
 * d256 = 68 with field d264 = 0.1 (d232 = 0.1 too), length d280 = 0.5,
 * speed d272 = 0. The picture is a blank QImage, and the +576 counter is
 * bumped. Plain name, no dingyibl. Notes 16 §91. */
int VLECanvasView::createChiLiXian()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""), GB(GBK_DEVICE_FULL),
            QString(), QString(), QString(), 0, -1);
        return 0;
    }
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).pal[45] = 68;
    FOBJ(i).type = 92;
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[0] = 63;
    FOBJ(i).pal[2] = 63;
    FOBJ(i).pal[3] = -19;
    FOBJ(i).pal[19] = 20;
    FOBJ(i).pal[17] = 20;
    FOBJ(i).pal[1] = -19;
    FOBJ(i).pal[32] = 68;
    FOBJ(i).pal[33] = 22;
    FOBJ(i).pal[16] = 63;
    FOBJ(i).pal[34] = 68;
    FOBJ(i).pal[39] = 68;
    FOBJ(i).pal[35] = 22;
    FOBJ(i).pal[36] = 22;
    FOBJ(i).pal[37] = 68;
    FOBJ(i).pal[18] = 63;
    FOBJ(i).pal[38] = 22;
    FOBJ(i).pal[40] = 68;
    FOBJ(i).pal[41] = 22;
    FOBJ(i).pal[42] = 68;
    FOBJ(i).pal[43] = 22;
    FOBJ(i).pal[44] = 22;
    FOBJ(i).pal[46] = 22;
    FOBJ(i).pal[47] = 68;
    FOBJ(i).name = GB(GBK_CHILIXIAN);
    int jd = jie_dot_no;
    FOBJ(i).w16 = 0;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    FOBJ(i).d232 = 0.1;
    FOBJ(i).d240 = 0.0;
    FOBJ(i).flag = 1;
    FOBJ(i).d256 = 68.0;
    just_obj_no = i;
    creat_key = 0;
    FOBJ(i).d272 = 0.0;
    FOBJ(i).d264 = 0.1;
    FOBJ(i).d280 = 0.5;
    QImage* img = new QImage;           /* a blank picture */
    m_icoords576[0]++;                  /* +576 */
    bmp_fact_two_obj[i] = img;
    return 1;
}


/* round 8fB — the .moc include (MOCGROUPS): Q_OBJECT; the 2 signals
 * (adjustObject(int)/stepRepaint() — the moc-generated Qt2 activate bodies)
 * + the 10 slots (initGlobalVar/initUI/newProject/procLongPress/
 * procObjectAttribute/redraw/doing/setKey(E_CREATE_KEY)/loadOriginalImage/
 * toCreateObject) → className @0x?, staticMetaObject (the vendor 1036 B —
 * the big signal/slot table), initMetaObject (176 B), metaObject (28 B),
 * tr (92 B), metaObjE (4 B) — the surface matches; the moc DATA (the
 * string table @0x5D3F38 "VLECanvasView" + the names) matches via the
 * declarations. NO Q_ENUMS (the vendor's moc block carries no enum strings
 * — consistent). */
