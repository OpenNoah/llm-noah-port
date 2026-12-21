/*
 * vlallbl.h — VLE's program variables (allbl) and programs (allcx).
 *
 * Reconstructed from the vendor VLE (np1501 notes 16 §48). The vendor
 * translation unit sits between vledraw and the meter-pin helpers
 * (0x5893A0..0x58BE7C): allcx::clearmyallcx, an unnamed allcx method,
 * allbl::deletebl/nametoindex/clear, the allbl ctor/dtor (C1/C2/D1/D2
 * copies) and the static init that builds myallbl and myallcx.
 *
 * Field names are ours; offsets are the vendor's. Only C1, D1 and the
 * referenced methods are in the vendor .dynsym (on MIPS only symbols
 * with a global GOT entry are), so the unreferenced variants exist in
 * the binary without names.
 */
#ifndef VLALLBL_H
#define VLALLBL_H

#include <qstring.h>

/* one program variable — 68 B */
struct bl {
    int     i0;         /* +0 */
    int     i4;         /* +4  (file field 1) */
    int     i8;         /* +8  (file field 2) */
    int     i12;        /* +12 */
    int     i16;        /* +16..+36: cleared by allbl::clear */
    int     i20;
    int     i24;
    int     i28;
    int     i32;
    int     i36;
    QString s40;        /* +40 */
    QString s44;        /* +44 */
    QString s48;        /* +48 */
    QString name;       /* +52 — nametoindex's key; "" ends the list */
    QString text;       /* +56 — b[0]: tr("时间变量") */
    QString value;      /* +60 — "0" after clear and after loading */
    QString s64;        /* +64 — "0" after clear */
};

class allbl {
public:
    allbl();
    ~allbl();
    void deletebl(int i);
    int  nametoindex(const QString& name);
    void clear();

    int num;            /* +0 */
    bl  b[10000];       /* +4 */
};

/* one program — 2016 B */
struct cx {
    int     n;          /* +0 — the line count */
    int     i4;
    int     i8;
    int     i12;
    QString line[500];  /* +16 */
};

class allcx {
public:
    void clearmyallcx();
    void deletecx(int i);   /* @0x5893D0 — the name is ours (never
                             * called, so it has no symbol) */

    int num;            /* +0 */
    cx  c[110];         /* +4 */
};

extern allbl myallbl;   /* @0x6498F0 (0xA6044 B) */
extern allcx myallcx;   /* @0x6EF934 (0x36244 B) */

#endif /* VLALLBL_H */
