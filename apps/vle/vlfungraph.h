#ifndef VLFUNGRAPH_H
#define VLFUNGRAPH_H

/* fun_graph is 10 records of 384 B, defined in vldlk.cpp as
 * FunGraphRec[10] (so its QString members are constructed) and seen
 * everywhere else as int[960]. The variable-curve windows (VLEVarbCurve,
 * VLEBaseAttr, VLERelatedVarb, VLECurveSetup) only use record 0, viewed
 * through FunGraphRec. Notes 16 §55, §105. */

#include "str32.h"

#ifndef VL_DATA_DEFINITIONS   /* vldlk.cpp defines it as FunGraphRec[10] */
extern int fun_graph[960];
#endif
void prepar_fun_graph(int i);

struct FunGraphRec {
    double  xScale;        /* +0 */
    double  yScale;        /* +8 */
    int     pad16[2];
    float   originX;       /* +24 */
    float   originY;       /* +28 */
    int     bgRgb;         /* +32 */
    int     lineRgb;       /* +36 */
    int     pad40[2];
    Str32 s48;           /* +48 (new_all_data sets it; vldlk.cpp's static
                              initializer constructs it) */
    int     w52;
    Str32 s56;           /* +56 (likewise) */
    int     pad60[2];
    int     inUse;         /* +68 */
    int     pad72[2];
    int     bgIsNull;      /* +80 */
    int     runState;      /* +84: 1 recording, 2 stopped, 3 cleared */
    int     color[5];      /* +88: curve k's RGB */
    int     pad108[5];
    Str32 xName[5];      /* +128: curve k's x variable, or 无变量 */
    Str32 yName[5];      /* +148 */
    int     pad168[6];
    double  prevX[5];      /* +192 */
    double  curX[5];       /* +232 */
    int     pad272[6];
    double  prevY[5];      /* +296 */
    double  curY[5];       /* +336 */
    double  t;             /* +376: the value used for "t" */
};
#define FG (*(FunGraphRec*)(void*)fun_graph)

#endif /* VLFUNGRAPH_H */
