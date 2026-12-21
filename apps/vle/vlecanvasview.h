#ifndef VLECANVASVIEW_H
#define VLECANVASVIEW_H

#include "qt2compat.h"
#include "nk2mp3.h"
#include "vledraw.h"

class QTimer;
class QPaintEvent;
class QMouseEvent;

/* VLECanvasView — the vendor's electrical-lab CANVAS (the circuit drawing
 * surface — 320×214 px per initUI's setFixedSize; the largest VLE class:
 * 96 vendor-only symbols, ~150 KB of code).
 *
 * ROUND 8fB (§38el, 2026-12-17) — SKELETON + the first EIGHT methods
 * RECONSTRUCTED (C1 @0x559678 508 B, D1 @0x525890 608 B, D0 @0x? 632 B,
 * stop @0x525590 32 B, run @0x5255b0 32 B, paintEvent @0x525d50 196 B,
 * setBackgroundColor @0x526a64 56 B, stepRepaint @0x5c2b6c 32 B,
 * adjustObject @0x5c2b48 36 B); initGlobalVar + the 8 slots + the 3 mouse
 * virtuals + initUI STUBBED + blueprinted (the createX/find/move/save/load
 * family = the following rounds).
 *
 * BASE: VLECanvasView : QWidget — and QWidget : QObject, QPaintDevice in
 * this tree (qwidget.h:61) → the MI: the QObject vptr @+0, the QPaintDevice
 * vptr @+36 (= _ZTV13VLECanvasView+416 — the secondary vtable {offset-to-top
 * -36, typeinfo NULL (no RTTI), D1/D0 thunks only — QPaintDevice's virtual
 * surface = the destructor alone}). The +36 secondary = the SAME pattern as
 * NK2Dialog's "+36 (QPD)" thunks (8eY) — automatic via the QWidget base.
 * sizeof(VLECanvasView) = **616** (the VLEMainWindow::initUI caller
 * @0x51d8b4: new(616) → C1(obj, parent, 0, 0) → [mainWindow+288]).
 *
 * THE LAYOUT (the offsets proven by C1/D1/setKey/setBackgroundColor/run/
 * stop/paintEvent):
 *   +0..+35   the QObject subobject (QObject : Qt — sizeof(QObject) = 36 in
 *             this toolchain — 8fB §38el: proven by the VLECanvasView C1
 *             member placement + the QWidget MI)
 *   +36       QPaintDevice vptr (the secondary — automatic; its subobject
 *             +36..+155 region + the QWidget members — the vendor's
 *             QWidget = 156 B total, EXACT like ours)
 *   +156      QPixmap m_screen — the SCREEN image (paintEvent bitBlts it)
 *   +172      QPixmap m_back — the PENDING back buffer (paintEvent adopts
 *             it when !isNull() then resize(0,0) — the double-buffer)
 *   +188      QPixmap m_original — the original image (setKey's resize
 *             target; loadOriginalImage's product — TBD)
 *   +204      void* — a heap object (D1 deletes via vtable D0 — the type
 *             TBD: initUI allocates; NOT initialized by C1 — literal)
 *   +208      void* — a heap object (D1 deletes via vtable D0 — TBD; C1
 *             zeroes it @0x55971c)
 *   +212      int m_bgFlag — setBackgroundColor sets 1 (@0x526a90); C1
 *             zeroes (@0x559720)
 *   +216      VLEDraw m_draw — 304 B (QObject 36 + the 268-B placeholder
 *             reserve — vledraw.h LOCKS the size; +216..+519)
 *   +520      QTimer* m_timer — run(): start(50, FALSE); stop(): stop()
 *   +524      NK2Mp3 m_mp3 — 52 B (the 8eZ class — C1 @0x4bccc8 here)
 *   +576..+607 32 B reserved (undecoded — initUI/update family may use)
 *   +608      QRgb m_bgColor — setBackgroundColor stores ([c+4] = rgbVal |
 *             0xff000000) & 0x00FFFFFF (@0x526a98)
 *   +612..+615 4 B reserved
 *
 * C1 (508 B — DECODED): QWidget(parent, name, wflags) → the vptr pair →
 * QPixmap×3 (default ctors @+156/+172/+188) → +208/+212 = 0 → VLEDraw ctor
 * @+216 → NK2Mp3 ctor @+524 → initUI() (@0x559208 1136 B — STUBBED: the
 * partial decode = setFixedSize(320, 214) + QString building (fromLatin1 +
 * operator+=) + a 12-pt QFont + setFont + several widget creations + the
 * anchor+6928 string — the full map = the initUI round). NOTE: the skeleton
 * C1 ALSO zeroes +204/+520 (the vendor leaves them for initUI — the stub
 * initUI never sets them → the zero-init prevents a D1 crash; documented
 * deviation).
 *
 * D1 (608 B — DECODED): vptr re-store → stop() → delete [+520] (the timer
 * via vtable D0... actually QTimer::stop... no — D1 deletes the three heap
 * pointers via vtable slot 1 = D0: [+520], [+204], [+208]) →
 * free_all_data() (@0x58d420 284 B — the free-function round; an empty
 * stub here) → ~NK2Mp3(+524) → ~VLEDraw(+216) → ~QPixmap(+188/+172/+156)
 * → ~QWidget. The skeleton SKIPS the [+204]/[+208] deletes (the types TBD
 * — deleting void* wrongly would crash; documented deviation; the timer
 * delete is kept).
 *
 * run (32 B — EXACT): m_timer->start(50, FALSE) — the 50-ms canvas tick
 * (the SAME pattern as NK2WaitDialog 8eU).
 * stop (32 B — EXACT): m_timer->stop() (tail).
 *
 * paintEvent (196 B — DECODED): bitBlt(this, 0, 0, &m_screen, 0, 0, -1, -1,
 * Qt::CopyROP, FALSE) — the a0 = this+36 = the QPaintDevice upcast (the MI!);
 * then if (!m_back.isNull()) m_screen = m_back — the machine check
 * ([pixmap+12] = data; [data+4] = w — EXACTLY the patched isNull()
 * (qpixmap.h:234: !data || data->w == 0)); then m_back.resize(0, 0) (tail —
 * the pending buffer cleared after the blit).
 *
 * setBackgroundColor (56 B — DECODED): m_bgFlag = 1; m_bgColor = (c.rgb() |
 * 0xff000000) & 0x00FFFFFF — the machine reads [c+4] = QColor::rgbVal
 * (qcolor.h private: {uint pix@0; QRgb rgbVal@4}) and the OR/AND pair
 * cancels (= rgbVal & 0xFFFFFF — literal kept); then the TAIL call
 * redraw() (@0x525e14).
 *
 * stepRepaint (32 B) / adjustObject (36 B) — SIGNALS (the moc-generated
 * Qt2 activate bodies): emit "stepRepaint()" / "adjustObject(int)" — the
 * activate_signal calls carry the name strings @0x5D3F5C/0x5D3F48 (the moc
 * block @0x5D3F38 "VLECanvasView": adjustObject(int), stepRepaint() = the
 * signals; newProject(), procLongPress(), procObjectAttribute(), redraw(),
 * doing(), setKey(E_CREATE_KEY), loadOriginalImage(), toCreateObject() =
 * the slots).
 *
 * initGlobalVar (128 B — DECODED, STUBBED): four memsets zeroing the
 * canvas data model .bss globals — memset(0x9E95A0, 0, 4008);
 * memset(0x9E8DC8, 0, 2004); memset(0x9E7E20, 0, 4008 — the §38eg HLS FP
 * global!); memset(0x7FDA58, 0, 0x1EA3C8 = 2008008). The globals belong to
 * the canvas data model / HLS rounds (the skeleton binary's .bss differs —
 * the stub + blueprint; the addresses/sizes recorded here).
 *
 * setKey (252 B — PARTIAL): qDebug("...ick: %d" @0x5D0FE8 — the mid-string
 * pointer into "cAick: %d" @0x5D0FE6 — vendor oddity); the key global
 * @0x7656E8 (.bss); if (key == current) return; the current == -1 path =
 * a global stride computation (0x526b1c+: sll/subu/addu — the canvas data
 * model arrays); the resize setup (pixmap188, 0, 0) is a DEAD LOAD on the
 * main path (t9/a0-a2 set, never called — vendor codegen artifact). The
 * E_CREATE_KEY values = the create-family rounds.
 *
 * redraw (208 B — PARTIAL): local 0x5255d0 call + QPixmap::fill(color) +
 * local 0x588fe8 call + QWidget::repaint(0, 0, ...) — the initUI/update
 * rounds.
 *
 * The remaining family (the following rounds): the 30+ create* methods
 * (createDianZhu/createDianYuan/createDianChi9V/createXuDianChi/
 * createGanDianChi/createWeiAnBiao/createWenDuJi/createShuiWeiJi/
 * createDianLiuJi/createDengPao/createXinHaoDeng/createDianLing/
 * createBianZhuQi/createBianZhuXiang/createBaoXianShi/createErJiGuan/
 * createJiDianQi/createWanYongBiao/createHeiHeZi/createTuPian/
 * createZhuShi/createQuXian/createDaoXian/createChiLiXian/
 * createDanDanKaiGuan/createDanShuangKaiGuan/createShuZiFuTeBiao/
 * createShuZiOuMuBiao/createPuTongFuTeBiao/createShuZiAnPeiBiao/
 * createPuTongAnPeiBiao/createXianQuanChiTie/createZhiLiuFaDianJi/
 * createZhiLiuDianDongJi/createGanDianChiZhu/createXuDianChiZhu...),
 * find/move (find_dianxian_xy 3216, find_obj_to_move 3836,
 * do_found_lian1/2, findObject 1944, findHeiHeZi 156, moveCiTie/moveOther/
 * moveHuaPian/moveWenDuJiYeMian/moveShuiWeiJiYeMian — the §38eg HLS
 * callers), deleteObject 9264, repairObject, turnObject, newProject 436,
 * createObject 1108, do_creat_dianxian 5936, the save/load monsters
 * (saveDataList 48964, readDataList 19644, saveToFile 1668, openFromFile
 * 1572, loadOriginalImage 15512), run-family (doing 932, procTiming 3008,
 * procLongPress 884, procObjectAttribute, update_t 508, update_v 12604,
 * haveAdjustedObject 908, changePictureOrSymbol), toCreateObject/toCreate
 * HeiHeZi, initPopupMenu 2824, openHeiHeZi 304, the mouse×3 virtuals
 * (624/696/1764), free_all_data (284).
 */
/* The E_CREATE_KEY enum is at global scope: the vendor mangles
 * setKey(E_CREATE_KEY) with the unqualified name. The enumerator names
 * are ours (the vendor's are not recoverable); the 38 values are the
 * cases of createObject's decision tree at 0x553f2c, read with the
 * branch delay slots followed. (The §38em trace ignored the delay slots
 * and found only 26 of them; notes 16 §91.) */
enum E_CREATE_KEY {
    E_KEY_1 = 1,        /* createDianZhu */
    E_KEY_2 = 2,        /* createDianYuan */
    E_KEY_4 = 4,        /* createShuZiFuTeBiao */
    E_KEY_5 = 5,        /* createShuZiAnPeiBiao */
    E_KEY_6 = 6,        /* createDengPao */
    E_KEY_7 = 7,        /* createDanDanKaiGuan */
    E_KEY_8 = 8,        /* createBaoXianShi */
    E_KEY_12 = 12,      /* createBianZhuQi */
    E_KEY_13 = 13,      /* createDianZhuShi */
    E_KEY_14 = 14,      /* createBianZhuXiang */
    E_KEY_21 = 21,      /* createGanDianChi */
    E_KEY_22 = 22,      /* createXuDianChi */
    E_KEY_23 = 23,      /* createGanDianChiZhu */
    E_KEY_24 = 24,      /* createXuDianChiZhu */
    E_KEY_25 = 25,      /* createDianChi9V */
    E_KEY_41 = 41,      /* createPuTongFuTeBiao */
    E_KEY_51 = 51,      /* createPuTongAnPeiBiao */
    E_KEY_52 = 52,      /* createDianLiuJi */
    E_KEY_53 = 53,      /* createShuZiOuMuBiao */
    E_KEY_54 = 54,      /* createWanYongBiao */
    E_KEY_55 = 55,      /* createWeiAnBiao */
    E_KEY_61 = 61,      /* createXinHaoDeng */
    E_KEY_62 = 62,      /* createDianLing */
    E_KEY_71 = 71,      /* createDanShuangKaiGuan */
    E_KEY_81 = 81,      /* createJiDianQi */
    E_KEY_82 = 82,      /* createErJiGuan */
    E_KEY_83 = 83,      /* createDaoXian */
    E_KEY_84 = 84,      /* createShuiWeiJi */
    E_KEY_85 = 85,      /* createWenDuJi */
    E_KEY_91 = 91,      /* createXianQuanChiTie */
    E_KEY_92 = 92,      /* createChiLiXian */
    E_KEY_93 = 93,      /* createJiuLiuFaDianJi */
    E_KEY_94 = 94,      /* createZhiLiuDianDongJi */
    E_KEY_95 = 95,      /* createZhiLiuFaDianJi */
    E_KEY_1000 = 1000,  /* createZhuShi */
    E_KEY_2000 = 2000,  /* createHeiHeZi */
    E_KEY_3000 = 3000,  /* createQuXian */
    E_KEY_4000 = 4000,  /* createTuPian */
    E_KEY_NONE = 0          /* the default (the vendor's creat_key init) */
    /* The 38 keys of the vendor's createObject (0x553F2C) decision tree,
     * read from its disassembly with the delay slots followed (notes 16 §91). */
};

class VLECanvasView : public QWidget
{
    Q_OBJECT
public:
    VLECanvasView(QWidget* parent = 0);
    ~VLECanvasView();

    void run();               /* @0x5255b0 (32 B) — m_timer->start(50, FALSE) */
    void stop();              /* @0x525590 (32 B) — m_timer->stop() */
    void setBackgroundColor(const QColor&);  /* @0x526a64 (56 B) — the virtual override */
    QColor backgroundColor() const;  /* @0x5255d0 (72 B) — the BY-VALUE hider of
                                        QWidget's const QColor& version (the
                                        Q_PROPERTY READ pair — qwidget.h:92 —
                                        the sret convention proves the by-value
                                        return: a0 = &ret, a1 = this) */
    int createObject();       /* @0x553f2c (1108 B) — the creat_key dispatcher
                                 (38 cases; the default returns 0, and
                                 toCreateObject branches on the result).
                                 IDENTICAL. Notes 16 §91. */
    int findHeiHeZi(int x, int y);  /* @0x52373c (156 B) — the heihezi[] hit test (8fC) */
    int findObject(int x, int y);   /* @0x530d90 (1944 B) — the 8gD REAL (the hit-test hub — the hdbzq show_sign branch + the type 84/85/91 scans + the creat_key==−1 wire tail) */
    int find_obj_to_move(int x, int y);
        /* @0x5244e4 (3836 B): what a click grabs (wire point, wire
         * segment, note, components, pictures) and the drag setup;
         * adjust_key = 0 on a miss */
    void find_dianxian_xy(int n, int end);
        /* @0x5237d8 (3216 B): dianxian_x/y = the position of wire n's
         * end terminal (end 1 or 2) */
    int do_creat_dianxian(int x, int y);
        /* @0x52f660 (5936 B): findObject's wire tool (start a wire on a
         * free slot / end it on a terminal / add a bend point) */
    void moveHuaPian();        /* @0x526448 (456 B) — the 8gH REAL (the hdbzq slider drag — dbl@40 = the findObject hitbox driver) */
    void moveCiTie();          /* @0x525ee4 (516 B) — the 8gH REAL (the 磁贴 drag — dbl256 −= dy + the 97.5/97.0/60.0 clamp + the dbl240 formula) */
    void moveOther();          /* @0x526ea4 (2140 B) — the generic drag preview (notes 16 §87) */
    void moveShuiWeiJiYeMian();/* @0x5262a8 (416 B) — the 8gH REAL (the 水位计 drag — clamp(−19,34) + the K-shifted flag) */
    void moveWenDuJiYeMian();  /* @0x5260e8 (448 B) — the 8gH REAL (the 温度计 drag — clamp(−45,46) + the flag) */
    void repairObject();      /* @0x528c88 (164 B) — the 8fD REAL (adjust_key 6/8) */
    void do_found_lian2();    /* @0x524468 (124 B) — the 8fD REAL (dianxian marker + jie_dot_no) */
    void turnObject();        /* @0x526610 (492 B) — the 8fj REAL (the rotation — the jump-table paths A/B + the state swap/cycle) */
    void openHeiHeZi();       /* @0x5253e0 (304 B) — IDENTICAL */
    void toCreateHeiHeZi();   /* @0x531580 (1120 B) — DECODED 8fo, COMMENT-ONLY (the vleHeiHeZi dialog-gated black-box create — the full machine documented) */
    void changePictureOrSymbol(); /* @0x5267fc (180 B) — the 8fE REAL (the show_sign toggle + the pici loop) */
    void update_t();          /* @0x52f464 (508 B) — the clock/elapsed update (matches; only rodata addresses differ) */
    void saveToFile(const QString& listFile, const char* blobFile);
        /* @0x541a90 (1668 B) — the 8fF REAL: the TWO-output save — blobFile =
         * the image blob (the pic[] entries' QImage::save → "/tmp/tmpimg.png"
         * → size+bytes per entry), listFile = the data list (saveDataList +
         * saveDataToFile) */
    void openFromFile(const QString& listFile, const char* blobFile);
        /* @0x535528 (1572 B) — the 8fF REAL: free_all_data + new_all_data +
         * the dianxian cleanup + readDataFromFile/readDataList + the blob's
         * QImage::loadFromData + doing/first_do = 1/redraw */
    int createJiuLiuFaDianJi(); /* @0x533c30 (1260 B) — the 8fK REAL: the
                                   AC-generator (交流发电机) creation — the
                                   fact_two_obj claim (type@4 = 93) + the
                                   float constants (0.0/1.875/2.3125 @232/
                                   236/264/268/272/276) + bmp_fact_two_obj[i]
                                   = new QImage + the +580 counter */
    int createErJiGuan();      /* @0x533328 (1096 B) — the 8fJ REAL: the
                                  diode (二极管) creation — the fact_two_obj
                                  slot claim (200 scan, i<198) + the
                                  attribute block + tr("二极管") name +
                                  jie_dot_no += 3 + just_obj_no = i +
                                  creat_key = 0 + pici(i) + return 1 */
    int createQuXian();          /* @0x532004 (804 B) — the 8fH REAL: the
                                    fun_graph slot claim (10×384, flag@+68,
                                    i<8 → claim + return 1; else the
                                    NK2MessageBox::warning "你已经用完了实验
                                    中的函数对象。") */
    void do_found_lian1(int x, int y);
        /* @0x526b98 (780 B) — the 8fG REAL: the wire-connection dot placer
         * (first call: the point + the screen adoption; second call
         * (dianxian_lian1 == 1): the wire segment dot→current + the
         * adoption + the new dot) */
    void readDataList(QStringList& list);   /* @0x529834 (19644 B) — REAL (multiset equal bar GOT reloads/inlined stubs) */
    void saveDataList(QStringList& list);   /* @0x535b4c (48964 B) — PARTIAL (refm=443) */
    void haveAdjustedObject();/* @0x5233a8 (908 B) — the 8fm REAL (the adjust dispatcher — moving=0 + the clamps + the case paths) */
    void update_v();          /* @0x542114 (12604 B) — the voltage update (implemented;
                                 toCreateObject and procTiming call it) */

    /* The 26 create* stubs (the createObject dispatch targets — the bodies
     * land in the create-family rounds; the stubs name-match now). */
    int createDaoXian();         /* @0x532a48 (1276 B) — type 83 */
    int createChiLiXian();       /* @0x534af4 (1276 B) — type 92 */
    int createDanShuangKaiGuan();/* @0x52e4f0 (1460 B) — fact_ddszkg, key 71 */
    int createShuZiAnPeiBiao();  /* @0x54d91c (2640 B) — type 5 */
    int createPuTongAnPeiBiao(); /* @0x550060 (2332 B) — fact_06_3abiao, key 51 */
    int createDianZhu();         /* @0x548b64 (2136 B) — type 1 */
    int createDianYuan();        /* @0x5493bc (2148 B) — type 2 */
    int createXuDianChi();       /* @0x54acf0 (2108 B) — type 22 */
    int createGanDianChi();      /* @0x54bd9c (2120 B) — type 21 */
    int createDianZhuShi();      /* @0x5479f4 (2164 B) */
    int createShuZiFuTeBiao();   /* @0x54cecc (3152 B) */
    int createDengPao();         /* @0x5534e4 (2632 B) */
    int createDanDanKaiGuan();   /* @0x52eaa4 — implemented (notes 16 §82) */
    int createBaoXianShi();      /* @0x533770 (1216 B) */
    int createBianZhuQi();       /* @0x548268 (2300 B) */
    int createBianZhuXiang();    /* @0x55097c (2140 B) */
    int createGanDianChiZhu();   /* @0x54b52c (2160 B) */
    int createXuDianChiZhu();    /* @0x54a474 (2172 B) */
    int createDianChi9V();       /* @0x549c20 (2132 B) */
    int createPuTongFuTeBiao();  /* @0x54f740 (2336 B) */
    int createDianLiuJi();       /* @0x54ed84 (2492 B) */
    int createShuZiOuMuBiao();   /* @0x54c5ec (2272 B) */
    int createWanYongBiao();     /* @0x52ef50 (1300 B) */
    int createWeiAnBiao();       /* @0x54e36c (2584 B) */
    int createXinHaoDeng();      /* @0x552c74 (2160 B) */
    int createDianLing();        /* @0x552404 (2160 B) */
    int createJiDianQi();        /* @0x532f44 (996 B) */
    int createShuiWeiJi();       /* @0x551aec (2328 B) */
    int createWenDuJi();         /* @0x5511d8 (2324 B) */
    int createXianQuanChiTie();  /* @0x534ff0 (1336 B) */
    int createZhiLiuDianDongJi();/* @0x534608 (1260 B) */
    int createZhiLiuFaDianJi();  /* @0x53411c (1260 B) */
    int createZhuShi();          /* @0x53259c (1196 B) */
    int createHeiHeZi();         /* @0x532328 (628 B) */
    int createTuPian();          /* @0x5319e0 (1572 B) */

    void mousePressEvent(QMouseEvent*) override;    /* @0x554740 (624 B) — the 8gA REAL (the press hub — findHeiHeZi/findObject + the toCreateObject tail + the m_ptr204 timer) */
    void mouseReleaseEvent(QMouseEvent*) override;  /* @0x554488 (696 B) — the 8gB REAL (the release hub — the timer stop + the ck dispatch + adjustObject + the type-54 double op) */
    void mouseMoveEvent(QMouseEvent*) override;     /* @0x527700 (1764 B) — the 8gC REAL (the drag hub — the 22.523 threshold + the fun_graph/wire/hhz preview paths + the move* dispatch) */

public slots:
    void newProject();        /* @0x5268b0 (436 B) — the 8fC+8fk REAL (the full machine — the tail filled 8fk, the +612 miss fixed) */
    void procLongPress();     /* @0x547680 (884 B) — the 8fp REAL (the long-press menu — the 9-case jump table + the negative-ID quirk documented) */
    void startLongPress(QMouseEvent* e);   /* left press: the 300 ms timer; right click: the menu at once */
    void procObjectAttribute();/* @0x528188 (2816 B) — the attribute dialog for adjust_key (notes 16 §74) */
    void redraw();            /* @0x525e14 (208 B) — the 8fl REAL (fill + VLEDraw::redraw + repaint) */
    void doing();             /* @0x527DE4 (932 B) — the solve run (IDENTICAL) */
    void setKey(E_CREATE_KEY);/* @0x526a9c (252 B) — the 8fq REAL (the qDebug quirk + the -1-path wire cleanup + the resize) */

private slots:
    void procTiming();       /* @0x558648 (3008 B) — the m_timer tick (notes 16 §87) */
    void loadOriginalImage(); /* @0x5549b0 (15512 B) — the component bitmaps */
    void toCreateObject();    /* @0x554380 (264 B) — implemented */

signals:
    void stepRepaint();       /* @0x5c2b6c (32 B) — the moc activate body */
    void adjustObject(int);   /* @0x5c2b48 (36 B) — the moc activate body */

public:
    void initGlobalVar();     /* @0x525510 (128 B) — implemented (the 4 memsets) */
    void initUI();            /* @0x559208 (1136 B) — the 8fz REAL (the construction tail — setFixedSize + new_all_data + the obj/ path globals + show_sign=0 + the 12-pt font + the TWO QTimers + the 3 connects + setBackgroundMode(NoBackground) + newProject + singleShot) */
    void initPopupMenu();     /* @0x528D2C (2824 B) — the long-press menu builder (IDENTICAL) */
    void deleteObject();      /* @0x545250 (9264 B) — the 删除 action (notes 16 §88) */

protected:
    void paintEvent(QPaintEvent*) override;   /* @0x525d50 (196 B) — DECODED (above) */

private:
    friend class VLEMainWindow;   /* reads/clears m_bgFlag (the modified flag) */
    QPixmap m_screen;      /* +156 */
    QPixmap m_back;        /* +172 */
    QPixmap m_original;    /* +188 */
    QTimer* m_ptr204;      /* +204 — the QTimer* (NAMED 8fz: initUI news
                              it — the procTiming source; D1 deletes) */
    QPopupMenu* m_ptr208;  /* +208 — the QPopupMenu* (244 B — NAMED 8fx:
                              initPopupMenu news it with parent=this, name=0,
                              setFont(font()) at creation; initUI allocates;
                              D1 deletes via vtable D0) */
    int     m_bgFlag;      /* +212: in effect the "modified" flag.
                              VLEMainWindow::saveCurrentFile asks to save when
                              it is set; procSave clears it and the
                              variable/program editors set it */
    VLEDraw m_draw;        /* +216 — 304 B (QObject 36 + 268 reserve — the placeholder locks it) */
    QTimer* m_timer;       /* +520 */
    NK2Mp3  m_mp3;         /* +524 — 52 B */
    union {   /* 2026-12-18: an int view of the same words — the vendor
               * reads +584/+588 as plain int members (haveAdjustedObject) */
    float   m_coords576[8];
    int     m_icoords576[8];
    };        /* +576..+607 — the FLOAT coordinate set (8fE:
                                 moveHuaPian's lwc1 $f6,584(a0) @0x526470;
                                 newProject's +576/+580 int stores + the +601
                                 BYTE store land here via casts) */
    QRgb    m_bgColor;     /* +608 */
    float   m_reserved612; /* +612..+615 — the FLOAT clock field (update_t's
                              [this+612] — the elapsed-time base — 8fE) */
};

#endif /* VLECANVASVIEW_H */
