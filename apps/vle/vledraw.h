#ifndef VLEDRAW_H
#define VLEDRAW_H

#include "qt2compat.h"
#include "vlpainter.h"
struct ZHU_SHI_S;        /* vlcanvasdata.h — one note record */   /* 8gBH — the VLPainter member @+40 (the vendor's
                          * C1 @0x567dd4 constructs it; D1 @0x567efc
                          * destructs it via QPainter::~QPainter). */

/* VLEDraw — PLACEHOLDER (round 8fB §38el): the VLECanvasView member @+216
 * (the vendor's VLEDraw::C1 @0x567d9c constructs it there; VLEDraw::D1
 * @0x567ecc (144 B) destructs it).
 * sizeof(VLEDraw) = 304 LOCKED by the VLECanvasView layout (+216..+519 — the
 * next known member is +520 = m_timer). The vendor's VLEDraw : QObject (its
 * C1 @0x567d9c calls QObject::QObject(QObject*, char const*) and constructs
 * something @+40 — @0x567dd4).
 *
 * FULL RECONSTRUCTION = the VLEDraw round (53 symbols — Draw_baoxiansi and
 * the drawing family; it is also the caller of NK2Mp3::playMp3
 * (Draw_baoxiansi @0x584390 — 8eZ/§38ej)). This placeholder exists so the
 * VLECanvasView member offsets land; its C1/D1 are name-matched stubs until
 * then (VLEDrawC1Ev/VLEDrawD1Ev are vendor-only now — they match here). */
class VLEDraw : public QObject
{
    Q_OBJECT    /* the 8fz addition — the vendor's VLEDraw HAS Q_OBJECT
                   (the doing() signal — initUI's connect(&m_draw,
                   '2doing()', this, '1doing()') @0x559474; the vendor's
                   VLEDraw::doing @0x5C3C88, 32 B — the moc emitter
                   trampoline). Qt2's Q_OBJECT adds NO instance data (the
                   meta object is static) — the 304-B lock holds. */
public:
    VLEDraw(QObject *parent = nullptr);      /* @0x567d9c — STUB (the round will fill: QObject base +
                       the +40 construction + the rest) */
    ~VLEDraw();     /* @0x567ecc (144 B) — STUB */

    void redraw(QPixmap&); /* @0x588FE8 (688 B) — STUB (8fl — the name-matched
                              stub VLECanvasView::redraw calls; the VLEDraw
                              round will fill it — the 53-symbol drawing
                              family's hub) */
    void redrawFunGraph(QPixmap&); /* @0x56EBC0 (200 B) — STUB (the 8gC:
                              mouseMove's fun_graph-drag target — the
                              VLEDraw round will fill) */

signals:
    void doing();   /* @0x5C3C88 (32 B) — the moc signal emitter (the
                       vendor's trampoline tail-calls the activate with
                       '2doing()'; initUI connects it → VLECanvasView::
                       doing) */

private:
    VLPainter m_painter;

    /* THE 15 Draw_* MEMBERS redraw() calls (8gBJ — the drawing family's
     * entry points; the OTHER ~38 Draw_* members are called from
     * Draw_two_obj's type dispatch — future rounds). PRIVATE (only redraw()
     * calls them — VLECanvasView calls only m_draw.redraw/redrawFunGraph).
     * STUBBED for now (the bottom-up reconstruction: the leaf helpers +
     * the members' bodies land in the VLEDraw rounds). */
    void Draw_pic();                    /* @0x55d7d8 (416 B) */
    void Draw_xianquan_and_citie(int);  /* @0x55d510 (712 B) — the type-91 */
    void Draw_qiege_and_jinshugan(int); /* @0x5756c8 (20380 B!) — the type-92 */
    void Draw_two_obj();                /* @0x588a64 (1412 B) */
    void Draw_ddszkg();                 /* @0x5626b0 (1924 B) */
    void Draw_dcjdq();                  /* @0x573f48 (6016 B) */
    void Draw_hdbzq();                  /* @0x572978 (5584 B) */
    void Draw_3_15vbiao();              /* @0x56f5e0 (2404 B) */
    void Draw_06_3abiao();              /* @0x56ec88 (2392 B) */
    void Draw_JLFDJ(int);               /* @0x55f7a4 (12044 B) — the type-93 */
    void Draw_ZLDDJ(int);               /* @0x565dbc (7992 B) — the type-94 */
    void Draw_ZLFDJ(int);               /* @0x562e34 (12168 B) — the type-95 */
    void Draw_zhu_shi_s();              /* @0x56eabc (260 B) */
    void drawDianXian();                /* @0x56848c (7548 B) */
    void Draw_heihezi();                /* @0x55f638 (364 B) */

    /* The per-component renderers (Draw_two_obj's type switch) and their
     * helpers, in vendor address order. */
    void Draw_yinchuxian(int);                  /* @0x55d2f8 — type 83 */
    void Draw_wenduji(int);                     /* @0x55d978 — type 85 */
    void Draw_erjiguan(int);                    /* @0x55dd30 — type 82 */
    void Draw_baoxiansi_sign(int, long);        /* @0x55df58 */
    void Draw_dddzkg_sign(int, bool);           /* @0x55e2d8 */
    void Draw_dddzkg(int);                      /* @0x55e6d8 — type 7 */
    void Draw_wanyongbiao(int);                 /* @0x55e9fc — type 54 */
    void Draw_shuiweiji(int);                   /* @0x567fec — type 84 */
    void DrawWeiAnBiao(int);                    /* @0x56a208 — type 55 */
    void Draw_oumubiao(int);                    /* @0x56b92c — type 53 */
    void Draw_lmdlj(int);                       /* @0x56c138 — type 52 */
    void Draw_dianliubiao(int);                 /* @0x56c8f4 — type 5 */
    void Draw_dianyabiao(int);                  /* @0x56d098 — type 4 */
    void drawZhuShi(ZHU_SHI_S&, bool, int, int);/* @0x56d85c — one note */
    void Draw_diandeng(int);                    /* @0x570ea0 — type 6 */
    void Draw_dianyuan(int);                    /* @0x57a664 — type 2 */
    void Draw_bianzuxiang(int);                 /* @0x57b8d8 — type 14 */
    void Draw_dianzusi(int);                    /* @0x57c4d0 — type 13 */
    void Draw_dianzu(int);                      /* @0x57de50 — type 1 */
    void Draw_9vdianchi(int);                   /* @0x57e918 — type 25 */
    void Draw_xudianchizu(int);                 /* @0x57fb8c — type 24 */
    void Draw_gandianchizu(int);                /* @0x5814fc — type 23 */
    void Draw_xudianchi(int);                   /* @0x582e64 — type 22 */
    void Draw_baoxiansi(int);                   /* @0x5840d8 — type 8 */
    void Draw_dianling(int);                    /* @0x584f74 — type 62 */
    void Draw_xinhaodeng(int);                  /* @0x5862c8 — type 61 */
    void Draw_gandianchi(int);                  /* @0x5877f0 — type 21 */
};

#endif /* VLEDRAW_H */
