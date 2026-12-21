/* vlcanvasdata.h — the experiment data arrays shared by the canvas TU
 * (vlecanvasview.cpp) and the vendor's separate free-function TU
 * (vldlk.cpp, which defines them: the record arrays there are typed so
 * that its static initializer constructs their QString members; this
 * header gives everyone the int views). Notes 16 §86, §105. */
#ifndef VLCANVASDATA_H
#define VLCANVASDATA_H

#include "str32.h"

extern int jie_dot_no;
/* The record arrays as int views. vldlk.cpp, which defines them with
 * their record types, defines VL_DATA_DEFINITIONS and declares them
 * itself. */
#ifndef VL_DATA_DEFINITIONS
extern int heihezi[700];
extern int fact_hdbzq[2800];
extern int fact_3_15vbiao[7200];
extern int fact_06_3abiao[7200];
extern int fact_ddszkg[1300];
extern int dianxian[106000];
extern int zhu_shi_s[1400];
#ifndef VL_FTO_AS_RECORD
extern int fact_two_obj[15600];
#endif
extern int fact_dcjdq[1700];
#endif
extern int dianzu[10000];
extern int I;
extern int J;
extern int bianliang_no[4002];
extern int answer[1002];
extern int over[501];
extern int b[1002];
extern int a[502002];   /* 2008008 B = 501 x 501 doubles */

/* One zhu_shi_s note record (56 B). The vendor's name is ZHU_SHI_S
 * (VLEDraw::drawZhuShi(ZHU_SHI_S&, bool, int, int) in .dynsym).
 * deal_zhu_shi_s_data copies records
 * with the implicit operator=, which fixes the member types: the four
 * QStrings and the QStringList are copied by their operator=, the rest
 * as plain words/bytes. */
struct ZHU_SHI_S {
    int         flag;    /* +0 */
    int         x, y;    /* +4/+8 */
    int         w12;     /* +12 */
    int         w16;     /* +16 */
    Str32     s20;     /* +20 */
    int         w24;     /* +24 */
    int         w28;     /* +28 */
    Str32     s32;     /* +32 */
    int         w36;     /* +36 */
    Str32     s40;     /* +40 */
    Str32     s44;     /* +44 */
    StrList32 lines;   /* +48 the note text */
    unsigned char b52;   /* +52 (procTiming tests it with lbu) */
};
static_assert(sizeof(ZHU_SHI_S) == 56, "layout of the device record");
#define ZSS(i)      ((*(ZHU_SHI_S (*)[100])zhu_shi_s)[i])

/* A typed view of one fact_two_obj record (312 B) for the create
 * functions rebuilt at the dialog standard (notes 16 §75). The doubles
 * are real doubles; GCC copies double constants as two words, which
 * the older notes read as "type-confused float words". */
struct FtoObj {
    Str32 name;       /* +0 */
    int     type;       /* +4 */
    int     flag;       /* +8 the in-use flag */
    int     show;       /* +12 */
    int     w16;        /* +16 */
    int     x, y;       /* +20/+24 */
    int     jd[3];      /* +28/+32/+36 the junction ids */
    int     pal[48];    /* +40..+228 the terminal/size palette */
    double  d232, d240, d248, d256, d264, d272;
    double  d280;       /* +280 */
    double  d288, d296; /* +288/+296 the terminal potentials (Draw_dianyabiao
                           shows d296 - d288) */
    double  d304;       /* +304 the current (procTiming's overload test) */
};
#ifdef VL_FTO_AS_RECORD
extern FtoObj fact_two_obj[200];
#define FOBJ(i)     (fact_two_obj[i])
#define FTO_I       ((int*)(void*)fact_two_obj)   /* the int view */
#else
#define FOBJ(i)     ((*(FtoObj (*)[200])fact_two_obj)[i])
#endif
static_assert(sizeof(FtoObj) == 312, "layout of the device record");

/* The same 312-B record as the vendor's whole-record copy sees it
   (deal_fact_two_obj_data): its implicit operator= copies +4..+36 as
   nine scalar words and +40..+231 as three separate 64-B blocks, so the
   palette is three int[16] arrays there. FtoObj keeps pal[48] because
   other code indexes across the 16-int boundaries. */
struct FtoRec {
    Str32 name;
    int     type, flag, show, w16, x, y, j0, j1, j2;
    int     pal0[16], pal1[16], pal2[16];
    double  d232, d240, d248, d256, d264, d272, d280, d288, d296, d304;
};
#define FREC(i)     ((*(FtoRec (*)[200])fact_two_obj)[i])

/* One picture record (createTuPian, moveOther, Draw_pic). The device record is 16 bytes with
 * a 4-byte QImage* first; here the pointer is a real pointer. */
class QImage;
struct PicObj {
    QImage* img;
    int     x, y;   /* the centre */
    int     flag;   /* in use */
};
extern PicObj pic[200];
#define PIC(i)      (pic[i])

#endif /* VLCANVASDATA_H */
