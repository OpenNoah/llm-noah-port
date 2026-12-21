/*
 * vlcal.cpp — VLE's program interpreter translation unit.
 *
 * The vendor TU at 0x592168..0x5ADC80 holds, in this order:
 * str_bl_to_str, dingyibl, pantrim, sheadhave, stotree, allstotree,
 * alltreecal, pancal, sto01, nowzx, jdpd, pd and runcx, followed by
 * its static init/fini at 0x5ADC80 (np1501 notes 16 §49/§50).
 * Keeping the interpreter in its own TU matters: GCC 4.1's unit
 * inline-growth budget decides which of dingyibl's 60 name + "suffix"
 * sites stay out-of-line calls, as in the vendor.
 *
 * How a program runs (runcx): each line of myallcx.c[p] is stripped
 * of spaces and dispatched on its keyword. "判断<label>:(cond)" and
 * "循环<label>:(cond)" evaluate cond with pd and, when it is false,
 * skip to the line starting "结束" + the label; "结束循环<label>"
 * jumps back to the loop head. Comment and media keywords are
 * ignored, "退出" quits the application, and anything else is an
 * assignment "name=expr" (nowzx). pd splits on 和/或 and hands each
 * comparison to jdpd, which evaluates both sides with pancal. pancal
 * substitutes variable values into the text and evaluates it with
 * alltreecal, which parses it into myallcaltree (allstotree/stotree)
 * and folds the tree bottom-up.
 *
 * All text goes through the "GBK" codec. The string buffers are
 * fixed-size and unchecked, as in the vendor.
 */
#include <QString>
#include <QCoreApplication>
#include "qt2compat.h"
#include "str32.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "vlallbl.h"
#include "vlmath.h"

extern int fact_two_obj[];     /* vlecanvasview.cpp */
extern int fact_hdbzq[];
extern int fact_3_15vbiao[];
extern int fact_06_3abiao[];
extern int zhu_shi_s[];
extern int just_obj_no;

/* The TU's own copy of the shared file-scope picture directory
 * (unused here). Its init runs first in the TU's static init. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* One parsed sub-expression — 520 B. */
struct caltreenode {
    int  i0;            /* +0  (unused) */
    int  parent;        /* +4  the node whose text receives this
                         *     group's value */
    int  level;         /* +8  nesting depth; a group is a run of
                         *     consecutive nodes on one level */
    int  op;            /* +12 '+', '-', '*', '/', or a function code:
                         *     0x96..0xa4, 0xc9 (clock), 200 (geta) */
    int  i16;           /* +16 (unused) */
    char text[500];     /* +20 */
};

struct caltree {
    int         num;    /* +0 */
    int         level;  /* +4 */
    caltreenode node[500];
};

/* The statement nowzx is executing — 20 B. */
struct zx {
    int     i0;
    int     idx;        /* +4  myallbl index of the assigned variable */
    QString stmt;       /* +8  "name=expr" */
    QString lhs;        /* +12 */
    QString rhs;        /* +16 */
};

int errortype;          /* @0x725BA0 — runcx's error code */
int errorbh;            /* @0x725BA4 — the failing program */
int errorhs;            /* @0x725BA8 — the failing line */
int runbh;              /* @0x725BAC — the program being run */
caltree myallcaltree;   /* @0x725BB0 (0x3F7A8 B) */
zx myzx;                /* @0x765358 */

int stotree(int n);
int allstotree(char* s);
int alltreecal(const char* str, float* result);
int pancal(QString st, float* result);
int sto01();
int nowzx(QString st);
int jdpd(char* str);
int pd(QString st);

QString str_bl_to_str(const QString& s)
{
    /* @0x592168 (1668 B): replace every "{name}" that names a variable
     * with its value. The note record's +52 byte
     * (zhu_shi_s[just_obj_no]) is set when anything was substituted.
     * Unknown names are left as is; each search restarts one past the
     * last '{'. */
    QString r = s;
    QString name;
    int a, b, from = 0;
    ((char*)zhu_shi_s)[just_obj_no * 56 + 52] = 0;
    while (from >= 0) {
        a = s.indexOf(QChar('{'), from);
        b = s.indexOf(QChar('}'), a);
        if (a < 0 || b < 0)
            break;
        from = a + 1;
        name = s.mid(a + 1, b - a - 1);
        int k = myallbl.nametoindex(name);
        if (k >= 0) {
            ((char*)zhu_shi_s)[just_obj_no * 56 + 52] = 1;
            r.replace("{" + name + "}", myallbl.b[k].value);
        }
    }
    return r;
}

void dingyibl(int i, int type)
{
    /* @0x5927EC (91592 B): define object i's simulation variables in
     * myallbl by its type: "<name>.u/.i/.p" (and the rheostat's
     * left/right set), each with i4 = 1, i8 = 0 and the description
     * "<name> <tr(...)>" in both +56 and +40 (np1501 notes 16 §49).
     * Types without a case define nothing. */
    switch (type) {
    case 1: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 4: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        break;
    }
    case 6: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 12: {
        const QString& nm = *(Str32*)(void*)(fact_hdbzq + i * 56);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".lu";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xd7\xf3\xb5\xe7\xd1\xb9");   /* " 左电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xd7\xf3\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".li";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xd7\xf3\xb5\xe7\xc1\xf7");   /* " 左电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xd7\xf3\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".lr";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xd7\xf3\xb5\xe7\xd7\xe8");   /* " 左电阻" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xd7\xf3\xb5\xe7\xd7\xe8");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".ru";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xd3\xd2\xb5\xe7\xd1\xb9");   /* " 右电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xd3\xd2\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".ri";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xd3\xd2\xb5\xe7\xc1\xf7");   /* " 右电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xd3\xd2\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".rr";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xd3\xd2\xb5\xe7\xd7\xe8");   /* " 右电阻" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xd3\xd2\xb5\xe7\xd7\xe8");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xd7\xdc\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 总消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xd7\xdc\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 13: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 14: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 21: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 22: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 23: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 24: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 25: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 53: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 55: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 61: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 51: {
        const QString& nm = *(Str32*)(void*)(fact_06_3abiao + i * 36);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 52: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 62: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 41: {
        const QString& nm = *(Str32*)(void*)(fact_3_15vbiao + i * 36);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 2: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 5: {
        const QString& nm = *(Str32*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + GB("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + GB("\x20\xb5\xe7\xc1\xf7");
        break;
    }
    }
}

void pantrim(char* s)
{
    /* @0x5A8DC0 (104 B): delete every space in place. */
    int i = 0, j;
    while (s[i] != 0) {
        if (s[i] == ' ') {
            for (j = i; s[j] != 0; j++)
                s[j] = s[j + 1];
        } else {
            i++;
        }
    }
}

bool sheadhave(const char* s, const char* head)
{
    /* @0x5A8E28 (160 B): does s start with head? Copies strlen(head)
     * chars of s into a 20-byte buffer (unchecked) and compares. */
    char buf[20];
    int n = strlen(head), i;
    for (i = 0; i < n; i++)
        buf[i] = s[i];
    buf[i] = 0;
    return strcmp(head, buf) == 0;
}

int stotree(int n)
{
    /* @0x5A8EC8 (3732 B): split node n's text into child nodes.
     * Outer parentheses around the whole text are dropped first. Then
     * the text is split at top-level '+'/'-' (not after 'e'/'E'), or
     * else at top-level '*'/'/': each operand becomes a node on the
     * next level whose op is the operator before it ('+' or '*' for
     * the first). Otherwise a function call "name(arg)" becomes one
     * node holding arg with the function's code; geta(a,b) and
     * pow(a,b) give two nodes. Returns 1 if node n was split.
     *
     * Vendor quirks kept: the closing ')' is dropped by cutting the
     * last char, and an empty argument writes buf[-1]; geta has no
     * return, so it falls into the one-argument tail and adds its
     * second argument a third time. */
    char s[500];
    char buf[500];
    int len, depth, i, j, k, cnt, start, op;

    strcpy(s, myallcaltree.node[n].text);
    len = strlen(s) - 1;
    if (s[0] == '(' && s[len] == ')') {
        depth = 1;
        for (i = 1; s[i] != 0; i++) {
            if (s[i] == '(')
                depth++;
            else if (s[i] == ')')
                depth--;
            if (depth == 0)
                break;
        }
        if (i == len) {
            for (j = 1; j < i; j++)
                s[j - 1] = s[j];
            s[i - 1] = 0;
        }
    }

    cnt = 0;
    depth = 0;
    start = 0;
    op = '+';
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '(')
            depth++;
        else if (s[i] == ')')
            depth--;
        else if ((i < 1 || ((s[i] == '+' || s[i] == '-') && s[i - 1] != 'e' && s[i - 1] != 'E'))
                 && (s[i] == '+' || s[i] == '-') && depth == 0) {
            cnt++;
            for (j = start; j < i; j++)
                buf[j - start] = s[j];
            myallcaltree.num++;
            if (cnt == 1)
                myallcaltree.level++;
            myallcaltree.node[myallcaltree.num - 1].parent = n;
            myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
            buf[i - start] = 0;
            strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
            myallcaltree.node[myallcaltree.num - 1].op = op;
            start = i + 1;
            op = s[i];
        }
    }
    if (cnt > 0) {
        for (j = start; j < i; j++)
            buf[j - start] = s[j];
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[i - start] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = op;
        return 1;
    }

    cnt = 0;
    depth = 0;
    start = 0;
    op = '*';
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '(')
            depth++;
        else if (s[i] == ')')
            depth--;
        else if ((s[i] == '*' || s[i] == '/') && depth == 0) {
            cnt++;
            for (j = start; j < i; j++)
                buf[j - start] = s[j];
            myallcaltree.num++;
            if (cnt == 1)
                myallcaltree.level++;
            myallcaltree.node[myallcaltree.num - 1].parent = n;
            myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
            buf[i - start] = 0;
            strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
            myallcaltree.node[myallcaltree.num - 1].op = op;
            start = i + 1;
            op = s[i];
        }
    }
    if (cnt > 0) {
        for (j = start; j < i; j++)
            buf[j - start] = s[j];
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[i - start] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = op;
        return 1;
    }

    if (sheadhave(s, "clock")) {
        k = 6; op = 0xc9;
    } else if (sheadhave(s, "geta")) {
        myallcaltree.level++;
        for (j = 5; s[j] != ',' && s[j] != 0; j++)
            buf[j - 5] = s[j];
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[j - 5] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = 200;
        k = j + 1;
        for (j = k; s[j] != 0; j++)
            buf[j - k] = s[j];
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[j - k - 1] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = 200;
        op = 200;
    } else if (sheadhave(s, "cos")) {
        k = 4; op = 0x96;
    } else if (sheadhave(s, "acos")) {
        k = 5; op = 0xa0;
    } else if (sheadhave(s, "arccos")) {
        k = 7; op = 0xa0;
    } else if (sheadhave(s, "sin")) {
        k = 4; op = 0x97;
    } else if (sheadhave(s, "asin")) {
        k = 5; op = 0xa1;
    } else if (sheadhave(s, "arcsin")) {
        k = 7; op = 0xa1;
    } else if (sheadhave(s, "tan")) {
        k = 4; op = 0xa2;
    } else if (sheadhave(s, "tg")) {
        k = 3; op = 0xa2;
    } else if (sheadhave(s, "atan")) {
        k = 5; op = 0xa3;
    } else if (sheadhave(s, "arctan")) {
        k = 7; op = 0xa3;
    } else if (sheadhave(s, "signum")) {
        k = 7; op = 0xa4;
    } else if (sheadhave(s, "fd")) {
        k = 3; op = 0xa4;
    } else if (sheadhave(s, "exp")) {
        k = 4; op = 0x98;
    } else if (sheadhave(s, "fabs")) {
        k = 5; op = 0x99;
    } else if (sheadhave(s, "abs")) {
        k = 4; op = 0x99;
    } else if (sheadhave(s, "log10")) {
        k = 6; op = 0x9b;
    } else if (sheadhave(s, "log")) {
        k = 4; op = 0x9a;
    } else if (sheadhave(s, "random")) {
        k = 7; op = 0x9e;
    } else if (sheadhave(s, "sqrt")) {
        k = 5; op = 0x9c;
    } else if (sheadhave(s, "pow")) {
        myallcaltree.level++;
        for (j = 4; s[j] != ',' && s[j] != 0; j++)
            buf[j - 4] = s[j];
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[j - 4] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = 0x9d;
        k = j + 1;
        for (j = k; s[j] != 0; j++)
            buf[j - k] = s[j];
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[j - k - 1] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = 0x9d;
        return 1;
    } else {
        return 0;
    }
    myallcaltree.level++;
    for (j = k; s[j] != 0; j++)
        buf[j - k] = s[j];
    myallcaltree.num++;
    myallcaltree.node[myallcaltree.num - 1].parent = n;
    myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
    buf[j - k - 1] = 0;
    strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
    myallcaltree.node[myallcaltree.num - 1].op = op;
    return 1;
}

int allstotree(char* s)
{
    /* @0x5A9D5C (156 B): parse s into myallcaltree: node 0 holds s,
     * and every node (including the ones stotree appends) is split
     * in turn. */
    int i;
    myallcaltree.num = 0;
    myallcaltree.level = 0;
    strcpy(myallcaltree.node[0].text, s);
    myallcaltree.level = 1;
    myallcaltree.num++;
    for (i = 0; i < myallcaltree.num; i++)
        stotree(i);
    return 0;
}

void renamebl(const QString& oldname, const QString& newname)
{
    /* @0x5A9DF8 (516 B): rename an object's variables. For every
     * variable after "t" whose name has a '.', replace the part before
     * it with newname if it equals oldname. Nothing calls it, so the
     * vendor has no symbol for it; the name is ours. (The live
     * changeBlName @0x46BE60 is in vletablabel.cpp.) */
    int i, k;
    for (i = 1; i < myallbl.num; i++) {
        k = myallbl.b[i].name.indexOf(QChar('.'), 0);
        if (k != -1 && myallbl.b[i].name.left(k) == oldname)
            myallbl.b[i].name.replace(0, k, newname);
    }
}

int alltreecal(const char* str, float* result)
{
    /* @0x5A9FFC (3032 B): evaluate str. Walking the nodes from the
     * last one back, each group of consecutive same-level nodes is
     * folded left to right (the first node's value, then op value for
     * the rest; pow for 0x9d) after applying the first node's
     * function code, and the result is written as text into the
     * group's parent. Node 0's text is the answer. Text that is empty
     * or starts with '"' counts as 0. Returns 0 on a domain error:
     * acos/asin of |x| > 1, log/log10 of x <= 1e-100, sqrt of x < 0.
     * In float arithmetic, as in the vendor. The try/catch blocks are
     * the vendor's (its two __cxa_begin_catch pairs): an exception in
     * a group's first node returns 0, and one in its toDouble keeps
     * the previous v. Nothing here throws in practice. */
    QString st;
    char s[1000];
    char tmp[1000];
    float v = 0;
    int parent = 0;
    int i, j, k, lv, op;

    strcpy(s, str);
    allstotree(s);
    i = myallcaltree.num - 1;
    while (i > 0) {
        lv = myallcaltree.node[i].level;
        do {
            j = i;
            i--;
        } while (myallcaltree.node[i].level == lv);
        for (k = j; myallcaltree.node[k].level == lv && k < myallcaltree.num; k++) {
            if (k == j) {
                parent = myallcaltree.node[k].parent;
                try {
                    st = QTextCodec::codecForName("GBK")->toUnicode(myallcaltree.node[k].text);
                    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
                    strcpy(tmp, cs.data());
                    if (!(st == "") && tmp[0] != '"') {
                        try {
                            v = st.toDouble();
                        } catch (...) {
                        }
                    } else
                        v = 0;
                    op = myallcaltree.node[j].op;
                    if (op == 0xc9) {
                        /* clock: nothing */
                    } else if (op == 0x96) {
                        v = vlcos(v);
                    } else if (op == 0xa0) {
                        if (fabsf(v) > 1.0f)
                            return 0;
                        v = acosf(v);
                    } else if (op == 0x97) {
                        v = vlsin(v);
                    } else if (op == 0xa1) {
                        if (fabsf(v) > 1.0f)
                            return 0;
                        v = vlasin(v);
                    } else if (op == 0xa2) {
                        v = vltan(v);
                    } else if (op == 0xa3) {
                        v = atanf(v);
                    } else if (op == 0xa4) {
                        if (v == 0)
                            v = 0;
                        else if (v > 0)
                            v = 1;
                        else if (v < 0)
                            v = -1;
                    } else if (op == 0x98) {
                        v = expf(v);
                    } else if (op == 0x99) {
                        v = fabsf(v);
                    } else if (op == 0x9a) {
                        if (v > 1e-100)
                            v = logf(v);
                        else
                            return 0;
                    } else if (op == 0x9b) {
                        if (v > 1e-100)
                            v = log10f(v);
                        else
                            return 0;
                    } else if (op == 0x9e) {
                        v = random((int)v);
                    } else if (op == 0x9c) {
                        if (v >= 0)
                            v = sqrtf(v);
                        else
                            return 0;
                    }
                } catch (...) {
                    return 0;
                }
            } else {
                st = QTextCodec::codecForName("GBK")->toUnicode(myallcaltree.node[k].text);
                op = myallcaltree.node[k].op;
                if (op == '+')
                    v = v + st.toDouble();
                else if (op == '-')
                    v = v - st.toDouble();
                else if (op == '*')
                    v = v * st.toDouble();
                else if (op == '/')
                    v = v / st.toDouble();
                else if (op == 0x9d)
                    v = pow(v, (float)st.toDouble());
            }
        }
        st = QString::number(v);
        strcpy(myallcaltree.node[parent].text,
               QTextCodec::codecForName("GBK")->fromUnicode(st).data());
    }
    st = QTextCodec::codecForName("GBK")->toUnicode(myallcaltree.node[0].text);
    *result = st.toDouble();
    return 1;
}

int pancal(QString st, float* result)
{
    /* @0x5AABD4 (3644 B): evaluate an expression with variables. Each
     * identifier that is not a function name is replaced in the text
     * by its variable's value: |value| < 1e-8 becomes "0.0", and a
     * negative value is wrapped as "(0<value>)". Unknown names are
     * kept. Then alltreecal does the arithmetic. The try/catch around
     * the substitution and the per-branch named QCString are the
     * vendor's: the shared stack slot is what lets GCC merge the two
     * fromUnicode/strcpy tails, as in the vendor.
     *
     * Vendor quirk kept: "log" is tested before "log10". */
    QString name, val;
    char nm[100];
    char s[1000];
    char rest[1000];
    int i, j, k;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
    strcpy(s, cs.data());
    for (i = 0; s[i] != 0; i++) {
        if (i > 0 && (s[i] == 'e' || s[i] == 'E') && (s[i - 1] >= '0' && s[i - 1] <= '9')
            && (s[i + 1] == '+' || s[i + 1] == '-'))
            i++;
        if (!(s[i] >= '0' && s[i] <= '9') && s[i] != '>' && s[i] != '<' && s[i] != '='
            && s[i] != ',' && s[i] != '.' && s[i] != '+' && s[i] != '-' && s[i] != '*'
            && s[i] != '/' && s[i] != '(' && s[i] != ')' && s[i] != ' ') {
            if (sheadhave(s + i, "clock")) i += 5;
            else if (sheadhave(s + i, "geta")) i += 4;
            else if (sheadhave(s + i, "cos")) i += 3;
            else if (sheadhave(s + i, "acos")) i += 4;
            else if (sheadhave(s + i, "arccos")) i += 6;
            else if (sheadhave(s + i, "sin")) i += 3;
            else if (sheadhave(s + i, "asin")) i += 4;
            else if (sheadhave(s + i, "arcsin")) i += 6;
            else if (sheadhave(s + i, "tan")) i += 3;
            else if (sheadhave(s + i, "tg")) i += 2;
            else if (sheadhave(s + i, "atan")) i += 4;
            else if (sheadhave(s + i, "arctan")) i += 6;
            else if (sheadhave(s + i, "signum")) i += 6;
            else if (sheadhave(s + i, "fd")) i += 2;
            else if (sheadhave(s + i, "pd")) i += 2;
            else if (sheadhave(s + i, "exp")) i += 3;
            else if (sheadhave(s + i, "fabs")) i += 4;
            else if (sheadhave(s + i, "abs")) i += 3;
            else if (sheadhave(s + i, "log")) i += 3;
            else if (sheadhave(s + i, "log10")) i += 5;
            else if (sheadhave(s + i, "random")) i += 6;
            else if (sheadhave(s + i, "sqrt")) i += 4;
            else if (sheadhave(s + i, "pow")) i += 3;
            else {
                for (j = 0; s[i + j] != '>' && s[i + j] != '<' && s[i + j] != '='
                     && s[i + j] != ',' && s[i + j] != '+' && s[i + j] != '-'
                     && s[i + j] != '*' && s[i + j] != '/' && s[i + j] != '('
                     && s[i + j] != ')' && s[i + j] != ' ' && s[i + j] != 0; j++)
                    nm[j] = s[i + j];
                nm[j] = 0;
                name = QTextCodec::codecForName("GBK")->toUnicode(nm);
                k = myallbl.nametoindex(name);
                if (k != -1) {
                    val = myallbl.b[k].value;
                    try {
                        if (fabs(val.toDouble()) < 1e-08)
                            val = "0.0";
                        if (val.toDouble() >= 0) {
                            QCString c = QTextCodec::codecForName("GBK")->fromUnicode(val);
                            strcpy(nm, c.data());
                        } else {
                            val = "(0" + val + ")";
                            QCString c = QTextCodec::codecForName("GBK")->fromUnicode(val);
                            strcpy(nm, c.data());
                        }
                    } catch (...) {
                    }
                }
                strcpy(rest, s + i + j);
                s[i] = 0;
                strcat(s, nm);
                strcat(s, rest);
            }
        }
    }
    return alltreecal(s, result);
}

int sto01()
{
    /* @0x5ABA10 (832 B): split myzx.stmt at the first '=' into
     * myzx.lhs/rhs. Returns whether lhs names a variable; if so its
     * index goes to myzx.idx. */
    char s[100];
    char lhs[100];
    char rhs[100];
    int i;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(myzx.stmt);
    strcpy(s, cs.data());
    for (i = 0; s[i] != '=' && s[i] != 0; i++)
        lhs[i] = s[i];
    lhs[i] = 0;
    strcpy(rhs, s + i + 1);
    myzx.lhs = QTextCodec::codecForName("GBK")->toUnicode(lhs);
    myzx.rhs = QTextCodec::codecForName("GBK")->toUnicode(rhs);
    int k = myallbl.nametoindex(myzx.lhs);
    if (k >= 0) {
        myzx.idx = k;
        return 1;
    }
    return 0;
}

int nowzx(QString st)
{
    /* @0x5ABD50 (560 B): execute the assignment st. Returns 0 if the
     * target is not a variable or the expression fails. */
    float f;
    myzx.stmt = st;
    if (sto01()) {
        if (pancal(myzx.rhs, &f)) {
            myallbl.b[myzx.idx].value = QString::number(f);
            return 1;
        }
    }
    return 0;
}

int jdpd(char* str)
{
    /* @0x5ABF80 (1528 B): evaluate one comparison: >=, <=, != (two
     * chars) or >, <, = (one char; '=' means |a - b| < 0.01). Returns
     * 1 or 0, and -1 when a side fails to evaluate. With no operator
     * the result is 0. */
    char s[100];
    char l[100];
    char r[100];
    float a, b;
    int len, depth, i, j, op, ra, rb;

    strcpy(s, str);
    len = strlen(s);
    if (s[0] == '(' && s[len - 1] == ')') {
        depth = 1;
        for (i = 1; s[i] != 0; i++) {
            if (s[i] == '(')
                depth++;
            else if (s[i] == ')')
                depth--;
            if (depth == 0)
                break;
        }
        if (i == len - 1) {
            for (j = 1; j < i; j++)
                s[j - 1] = s[j];
            s[i - 1] = 0;
        }
    }
    op = 0;
    for (i = 0; s[i] != 0; i++) {
        if ((s[i] == '>' || s[i] == '<' || s[i] == '!') && s[i + 1] == '=') {
            for (j = 0; j < i; j++)
                l[j] = s[j];
            l[j] = 0;
            strcpy(r, s + i + 2);
            if (s[i] == '>')
                op = 4;
            else if (s[i] == '<')
                op = 5;
            else if (s[i] == '!')
                op = 6;
            break;
        }
        if (s[i] == '>' || s[i] == '<' || s[i] == '=') {
            for (j = 0; j < i; j++)
                l[j] = s[j];
            l[j] = 0;
            for (j = i + 1; s[j] != 0; j++)
                r[j - i - 1] = s[j];
            r[j - i - 1] = 0;
            if (s[i] == '>')
                op = 1;
            else if (s[i] == '<')
                op = 2;
            else if (s[i] == '=')
                op = 3;
            break;
        }
    }
    ra = pancal(QTextCodec::codecForName("GBK")->toUnicode(l), &a);
    if (ra == -1)
        return 0;
    if (ra == 0)
        return -1;
    rb = pancal(QTextCodec::codecForName("GBK")->toUnicode(r), &b);
    if (rb == -1)
        return 0;
    if (rb == 0)
        return -1;
    if (op == 1)
        return a > b;
    if (op == 2)
        return a < b;
    if (op == 3)
        return fabs(a - b) < 0.01;
    if (op == 4)
        return a >= b;
    if (op == 5)
        return a <= b;
    if (op == 6)
        return a != b;
    return 0;
}

int pd(QString st)
{
    /* @0x5AC578 (2224 B): evaluate a condition. Outer parentheses are
     * dropped; without a top-level 和 (and) or 或 (or) it is a
     * single comparison (jdpd). Otherwise the parts are evaluated
     * recursively and combined left to right with no precedence.
     * Returns -1 if any part fails. */
    char s[100];
    char t[100];
    int len, depth, i, j, res, r, flag;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
    strcpy(s, cs.data());
    len = strlen(s);
    if (s[0] == '(' && s[len - 1] == ')') {
        depth = 1;
        for (i = 1; s[i] != 0; i++) {
            if (s[i] == '(')
                depth++;
            else if (s[i] == ')')
                depth--;
            if (depth == 0)
                break;
        }
        if (i == len - 1) {
            for (j = 1; j < i; j++)
                s[j - 1] = s[j];
            s[i - 1] = 0;
        }
    }
    for (i = 0; s[i] != 0; i++)
        if (sheadhave(s + i, "\xba\xcd") || sheadhave(s + i, "\xbb\xf2"))
            break;
    if (s[i] == 0)
        return jdpd(s);

    res = 1;
    flag = 0;
    depth = 0;
    j = 0;
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '(')
            depth++;
        else if (s[i] == ')')
            depth--;
        t[j++] = s[i];
        if (depth == 0) {
            if (sheadhave(s + i, "\xba\xcd")) {
                t[j - 1] = 0;
                if (flag == 0) {
                    r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
                    if (r == -1)
                        return -1;
                    res = res && r;
                } else if (flag == 1) {
                    r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
                    if (r == -1)
                        return -1;
                    res = res || r;
                }
                i++;
                j = 0;
                flag = 0;
            }
            if (sheadhave(s + i, "\xbb\xf2")) {
                t[j - 1] = 0;
                if (flag == 0) {
                    r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
                    if (r == -1)
                        return -1;
                    res = res && r;
                } else if (flag == 1) {
                    r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
                    if (r == -1)
                        return -1;
                    res = res || r;
                }
                i++;
                j = 0;
                flag = 1;
            }
        }
    }
    t[j] = 0;
    if (flag == 0) {
        r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
        if (r == -1)
            return -1;
        res = res && r;
    } else if (flag == 1) {
        r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
        if (r == -1)
            return -1;
        res = res || r;
    }
    return res;
}

int runcx(int p)
{
    /* @0x5ACE28 (3672 B): run program p (myallcx.c[p]) once. Returns
     * 1, or 0 with errortype/errorbh/errorhs set: 1 = an exception
     * while running a line, 5 = a bad statement, 30/40 = a bad 判断/循环
     * condition, 31/41 = its end label is missing. The skip searches compare whitespace-stripped lines
     * against "结束" + the full label line prefix; the loop's jump back
     * searches unstripped lines for the label without "结束". */
    char s[100];
    char lbl[100];
    char cond[100];
    char tmp[100];
    char head[100];
    int i, k, r;
    int code;
    QCString cs;

    runbh = p;
    i = 0;
    while (i < myallcx.c[p].n) {
        memset(s, 0, 100);
        try {
            cs = QTextCodec::codecForName("GBK")->fromUnicode(myallcx.c[p].line[i]);
            strcpy(s, cs.data());
            pantrim(s);
            if (sheadhave(s, "\xc5\xd0\xb6\xcf")) {
                for (k = 0; s[k] != ':'; k++)
                    lbl[k] = s[k];
                lbl[k] = 0;
                strcpy(tmp, lbl);
                strcpy(lbl, "\xbd\xe1\xca\xf8");
                strcat(lbl, tmp);
                while (s[k] != '(')
                    k++;
                strcpy(cond, s + k + 1);
                for (k = 0; cond[k] != 0; k++)
                    ;
                do {
                    cond[k] = 0;
                    k--;
                } while (cond[k] != ')');
                cond[k] = 0;
                r = pd(QTextCodec::codecForName("GBK")->toUnicode(cond));
                if (r == -1) {
                    code = 30;
                    goto fail;
                }
                if (r != 1) {
                    while (!sheadhave(QTextCodec::codecForName("GBK")->fromUnicode(
                                          myallcx.c[p].line[i].trimmed()).data(), lbl)
                           && i < myallcx.c[p].n)
                        i++;
                    if (i >= myallcx.c[p].n) {
                        code = 31;
                        goto fail;
                    }
                }
            } else if (sheadhave(s, "\xd1\xad\xbb\xb7")) {
                for (k = 0; s[k] != ':'; k++)
                    lbl[k] = s[k];
                lbl[k] = 0;
                strcpy(tmp, lbl);
                strcpy(lbl, "\xbd\xe1\xca\xf8");
                strcat(lbl, tmp);
                while (s[k] != '(')
                    k++;
                strcpy(cond, s + k + 1);
                for (k = 0; cond[k] != 0; k++)
                    ;
                do {
                    cond[k] = 0;
                    k--;
                } while (cond[k] != ')');
                cond[k] = 0;
                r = pd(QTextCodec::codecForName("GBK")->toUnicode(cond));
                if (r == -1) {
                    code = 40;
                    goto fail;
                }
                if (r != 1) {
                    while (!sheadhave(QTextCodec::codecForName("GBK")->fromUnicode(
                                          myallcx.c[p].line[i].trimmed()).data(), lbl)
                           && i < myallcx.c[p].n)
                        i++;
                    if (i >= myallcx.c[p].n) {
                        code = 41;
                        goto fail;
                    }
                }
            } else if (sheadhave(s, "\xbd\xe1\xca\xf8\xc5\xd0\xb6\xcf")) {
                /* nothing */
            } else if (sheadhave(s, "\xbd\xe1\xca\xf8\xd1\xad\xbb\xb7")) {
                strcpy(head, s + 4);
                while (!sheadhave(QTextCodec::codecForName("GBK")->fromUnicode(
                                      myallcx.c[p].line[i]).data(), head)
                       && i >= 1)
                    i--;
                continue;
            } else if (sheadhave(s, "//") || sheadhave(s, "\xd7\xa2\xca\xcd")
                       || sheadhave(s, "\xb2\xa5\xb7\xc5\xc9\xf9\xd2\xf4") || sheadhave(s, "\xb4\xf2\xbf\xaa")
                       || sheadhave(s, "\xc9\xc1\xd5\xd5") || sheadhave(s, "\xbc\xf2\xb5\xa5\xb7\xa2\xc9\xf9")
                       || sheadhave(s, "\xd4\xdd\xcd\xa3") || sheadhave(s, "\xcd\xa3\xd6\xb9")
                       || sheadhave(s, "\xd4\xcb\xd0\xd0") || sheadhave(s, "\xbc\xcc\xd0\xf8\xd4\xcb\xd0\xd0")) {
                /* handled elsewhere */
            } else if (sheadhave(s, "\xcd\xcb\xb3\xf6")) {
                QCoreApplication::quit();
            } else if (s[0] != 0) {
                if (!nowzx(QTextCodec::codecForName("GBK")->toUnicode(s))) {
                    code = 5;
                    goto fail;
                }
            }
        } catch (...) {
            errortype = 1;
            errorbh = p;
            errorhs = i;
            return 0;
        }
        i++;
    }
    return 1;
fail:                       /* the shared failure tail */
    errortype = code;
    errorbh = p;
    errorhs = i;
    return 0;
}
