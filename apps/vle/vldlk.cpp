/* vldlk.cpp — the vendor's last free-function TU (0x5C4774..0x5C8570 in
 * bin/VLE): found_first_jie, write_hls, write_answer, auto_make_dotxy,
 * the deal_*_data family, fact_to_obj, make_dlk_link/make_dlk_apart and
 * deal_zhu_shi_s_data. The vendor has no .eh_frame entries for any of
 * them, so this TU is built with -fno-exceptions (see the Makefile).
 * Moved here from vlecanvasview.cpp unchanged. Notes 16 §86. */
/* vlecanvasview.cpp — VLECanvasView (the electrical-lab canvas) — round
 * 8fB (§38el, 2026-12-17). See vlecanvasview.h for the class map, the
 * layout, the decoded methods and the stub blueprints. The eight decoded
 * methods: C1, D1, run, stop, paintEvent, setBackgroundColor, stepRepaint,
 * adjustObject (+ the moc surface). initGlobalVar/initUI/redraw/setKey/
 * doing/newProject/procLongPress/procObjectAttribute/loadOriginalImage/
 * toCreateObject/mouse×3 = stubs (the following rounds). */

#include "qt2compat.h"
#include "vlallbl.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define VL_DATA_DEFINITIONS   /* this TU defines the record arrays */
#include "vlcanvasdata.h"
#include "vlfungraph.h"   /* FunGraphRec (the fun_graph definition) */

/* Copy views of the fact records, as the deal_* compactions copy them
 * (implicit operator=: the QString name by its operator=, the rest
 * member by member). The layouts, including the padding words the
 * vendor skips, follow from which offsets the vendor copies and which
 * it copies with lwc1/swc1 (the doubles). Notes 16 §86. */
struct HhzRec {                      /* heihezi, 28 B */
    int     w0;                      /* +0 the in-use flag */
    int     w4, w8, w12, w16, w20;
    Str32 s24;                     /* +24 */
};
struct DcjRec {                     /* 136 B */
    Str32 name;                    /* +0 */
    int     w4;
    int     w8;
    int     w12;    /* the in-use flag */
    int     w16;
    int     w20;
    double  d24;
    double  d32;
    int     w40;
    int     w44;
    int     w48;
    int     w52;
    int     w56;
    int     w60;
    int     w64;
    int     w68;
    int     w72;
    int     w76;
    int     w80;
    int     w84;
    int     w88;
    int     w92;
    double  d96;
    double  d104;
    double  d112;
    double  d120;
    double  d128;
};
struct F3Rec {                     /* 144 B */
    Str32 name;                    /* +0 */
    int     w4;
    int     w8;
    double  d16;
    double  d24;
    int     w32;    /* the in-use flag */
    int     w36;
    int     w40;
    int     w44;
    int     w48;
    int     w52;    /* the wire id */
    int     w56;
    int     w60;
    int     w64;
    int     w68;
    int     w72;
    int     w76;
    int     w80;
    int     w84;
    double  d88;
    double  d96;
    double  d104;
    double  d112;
    int     w120;
    int     w124;
    double  d128;
    double  d136;
};
struct HdbRec {                     /* 224 B */
    Str32 name;                    /* +0 */
    int     w4;
    int     w8;
    int     w12;    /* the in-use flag */
    int     w16;
    double  d24;
    double  d32;
    double  d40;
    double  d48;
    double  d56;
    double  d64;
    double  d72;
    int     w80;
    int     w84;
    int     w88;
    int     w92;
    int     w96;
    int     w100;
    int     w104;
    int     w108;    /* the wire id */
    int     w112;
    int     w116;
    int     w120;
    int     w124;
    int     w128;
    int     w132;
    int     w136;
    int     w140;
    int     w144;
    int     w148;
    int     w152;
    int     w156;
    double  d160;
    double  d168;
    double  d176;
    double  d184;
    double  d192;
    double  d200;
    double  d208;
    double  d216;
};
struct DdsRec {                     /* 104 B */
    Str32 name;                    /* +0 */
    int     w4;
    int     w8;
    int     w12;    /* the in-use flag */
    int     w16;
    int     w20;
    int     w24;
    int     w28;
    int     w32;
    int     w36;    /* the wire id */
    int     w40;
    int     w44;
    int     w48;
    int     w52;
    int     w56;
    int     w60;
    int     w64;
    int     w68;
    double  d72;
    double  d80;
    double  d88;
    double  d96;
};
/* One dianxian wire record (848 B) as deal_dianxian_data copies it: the
 * implicit operator= assigns the QString name and block-copies the rest
 * (the 800-byte point block in 16-byte chunks). */
struct DxPt { int w[4]; };
struct DxRec {
    Str32 name;        /* +0 */
    int     w4, w8, w12; /* +4..+12 */
    DxPt    pts[50];     /* +16..+815 */
    int     w816;        /* +816 */
    int     mode;        /* +820 the in-use flag (DXW(j, 205)) */
    int     w824, w828;  /* +824/+828 */
    double  d832, d840;  /* +832/+840 (copied with lwc1/swc1) */
};

/* The record arrays, under the vendor names (defined below, in the
 * vendor's order). The other TUs declare most of them as int arrays
 * (vlcanvasdata.h); the code in this file reads them through int views
 * where the vendor's arithmetic is word-indexed. */
extern QString     now_file;
extern HhzRec      heihezi[100];
extern ZHU_SHI_S   zhu_shi_s[100];
extern FtoRec      fact_two_obj[200];
extern DdsRec      fact_ddszkg[50];
extern DcjRec      fact_dcjdq[50];
extern HdbRec      fact_hdbzq[50];
extern DxRec       dianxian[500];
extern F3Rec       fact_3_15vbiao[200];
extern F3Rec       fact_06_3abiao[200];
extern FunGraphRec fun_graph[10];

#define HHZ(i)      ((*(HhzRec (*)[100])heihezi)[i])
#define DCJR(i)     ((*(DcjRec (*)[50])fact_dcjdq)[i])
#define F3A(i)      ((*(F3Rec (*)[200])fact_06_3abiao)[i])
#define F3V(i)      ((*(F3Rec (*)[200])fact_3_15vbiao)[i])
#define HDBR(i)     ((*(HdbRec (*)[50])fact_hdbzq)[i])
#define DDSR(i)     ((*(DdsRec (*)[50])fact_ddszkg)[i])


/* deal_heihezi_data — @0x5C5CBC (232 B — DECODED REAL 8ft — the
 * black-box data COMPACTION). THE MACHINE (called by openHeiHeZi after
 * it clears a deleted heihezi's flag): (1) THE SCAN — walk the 100
 * heihezi entries (28-B stride) for the FIRST FREE slot (flag @+0 ==
 * 0): the non-empty path advances i and the byte offset (a0 = 28*i —
 * the machine's dual counters), i == 100 (all full) → return (no
 * compaction); the free slot found → if (i >= 99) return (the slti 99
 * gate — a hole too late to compact). (2) THE COMPACTION — shift every
 * entry from the hole up to slot 98 DOWN by one (dst = e_k, src =
 * e_k+1, k = i..98): the six ints +0/+4/+8/+12/+16/+20 copied
 * field-by-field (the machine reads dst+28..+48 = src's +0..+20 and
 * writes dst's +0..+20 — read-before-write per field is irrelevant,
 * the fields don't overlap) + the +24 QString via
 * QString::operator=(dst+24, src+24). The hole closes; the last
 * entry's old content survives at 99 (duplicated — the machine's
 * bound). THE heihezi LAYOUT (28 B): flag@+0, x@+4, y@+8, w@+12,
 * h@+16, ?@+20, QString name@+24 (the 8fo/8fo maps). */
/* 2026-12-18 (notes 16 §86): rewritten as the implicit record copy on a
 * copy view. The old word loops skipped the QString, so names went
 * stale when a record was deleted. */
void deal_heihezi_data()
{
    for (int i = 0; i < 100; i++) {
        if (HHZ(i).w0 == 0) {
            for (int j = i; j < 99; j++)
                HHZ(j) = HHZ(j + 1);
            break;
        }
    }
}

/* auto_make_dotxy — @0x5C5998 (348 B — DECODED REAL 8fg — the dot
 * SYMMETRY generator). THE MACHINE: walks fact_two_obj from entry 0;
 * **the flag (+8) == 0 ENDS THE SCAN** (the contiguous-claim assumption
 * — the first FREE entry = the end of the used region → epilogue). Per
 * entry: type = +4.
 * - type 22/24 (the GDCZ/XDCZ battery packs) → THE SPECIAL BLOCK (the
 *   PURE copies — no negation; the 8 sources read BEFORE the writes):
 *   +56=+104, +60=+44, +120=+40, +124=+108, +64=+112, +68=+52,
 *   +128=+48, +132=+116.
 * - type 4/5/52 → SKIP (the (type-4) <u 2 test + the == 52 test).
 * - else → THE NEGU CASCADE: **3 iterations** of 16-byte chunks (the
 *   machine's t4 = 2→8 loop; base = entry+44+16c); per iteration the
 *   8 fields load FIRST, then the writes: base+12 = base; base+16 =
 *   -(base-4); base+76 = base+64; base+80 = -(base+60); base+20 =
 *   base+8; base+24 = -(base+4); base+84 = base+72; base+88 =
 *   -(base+68). **THE ITERATIONS CHAIN** (iteration 2's reads include
 *   iteration 1's writes — +60/+76/+120/+124/+68/+84/+128/+132 feed
 *   +72/+76/+136/+140/+80/+84/+144/+148; iteration 3 continues).
 * 2026-12-19: written as pal[] point pairs with the vendor's j = 2, 4, 6
 * counter (identical). */
void auto_make_dotxy()
{
    for (int i = 0; i < 200; i++) {
        /* type (+4) and flag (+8) read straight from the record array;
         * the FOBJ (cast) form gives a different induction variable. */
        if (fact_two_obj[i].flag == 0)
            break;                   /* the first free record ends the scan */
        if (fact_two_obj[i].type == 22 || fact_two_obj[i].type == 24) {
            FOBJ(i).pal[4] = FOBJ(i).pal[16];
            FOBJ(i).pal[5] = FOBJ(i).pal[1];
            FOBJ(i).pal[20] = FOBJ(i).pal[0];
            FOBJ(i).pal[21] = FOBJ(i).pal[17];
            FOBJ(i).pal[6] = FOBJ(i).pal[18];
            FOBJ(i).pal[7] = FOBJ(i).pal[3];
            FOBJ(i).pal[22] = FOBJ(i).pal[2];
            FOBJ(i).pal[23] = FOBJ(i).pal[19];
            continue;
        }
        if (fact_two_obj[i].type == 4 || fact_two_obj[i].type == 5 || fact_two_obj[i].type == 52)
            continue;                /* the skipped types */
        /* Points j and j+1 (x, y pairs in both 16-int arrays) are points
         * j-2 and j-1 rotated by 90 degrees: (x, y) -> (y, -x). */
        for (int j = 2; j < 8; j += 2) {
            FOBJ(i).pal[2 * j]      =  FOBJ(i).pal[2 * j - 3];
            FOBJ(i).pal[2 * j + 1]  = -FOBJ(i).pal[2 * j - 4];
            FOBJ(i).pal[2 * j + 16] =  FOBJ(i).pal[2 * j + 13];
            FOBJ(i).pal[2 * j + 17] = -FOBJ(i).pal[2 * j + 12];
            FOBJ(i).pal[2 * j + 2]  =  FOBJ(i).pal[2 * j - 1];
            FOBJ(i).pal[2 * j + 3]  = -FOBJ(i).pal[2 * j - 2];
            FOBJ(i).pal[2 * j + 18] =  FOBJ(i).pal[2 * j + 15];
            FOBJ(i).pal[2 * j + 19] = -FOBJ(i).pal[2 * j + 14];
        }
    }
}

void deal_dianxian_data();   /* the fwd (the definition + the 8gL stub @
                               the deleteObject area — make_dlk_apart's) */
void fact_to_obj()
{
    /* @0x5C5DA4 (2260 B — DECODED 8gQ, decode-completed 8gX/8gZ,
     * **REAL 8gAA** — the full transcription; every field map
     * RE-DERIVED from the disasm (fto.txt, 528 lines) per the
     * decode-first discipline — the 8gY/8gZ scope finding: the
     * checkpoint maps carried THREE errors, now corrected here:
     * (a) the ddszkg "entry chain" + "s3 += 1" (WRONG — s3 += 2,
     * TWO entries per record, no chain; the 0x5C5F1C delay-slot
     * store makes e1's +0 = 1 UNCONDITIONAL); (b) the 0x5C62D4
     * block's attribution to phase 4 (WRONG — it is the type-54
     * cases 3/4/5 jump target, NOT dcjdq); (c) the type-54 case-6
     * target "anon+16 = 1" (WRONG — it is **rec[16] = 1**, which
     * arms the default continuation's QUIRK).
     *
     * THE SEMANTICS: **"rebuild dianzu from the six fact arrays
     * (the jiei endpoint graph — make_dlk_link/found_first_jie's
     * input) + recompute the citie (type-92/93/95) force dbl@240 +
     * the multimeter (type-54) range constants + MUTATE the hdbzq
     * records"** — the doing()-prelude's state-refresh step (the
     * prelude + the move* family call it).
     *
     * THE CONVENTION (RESOLVED 8gX; RE-VERIFIED 8gAA — the cvtconv.c
     * static probe): plain C doubles — (int)(x+0.5) → the vendor's
     * EXACT cfc1×2/ori/xori/ctc1 FCR dance + cvt.w.d (the dance =
     * gcc's round-toward-zero fixup for the C cast); −a×b×c →
     * neg.d/mul.d/mul.d; sin(x−π/2)×a×b/10 → jalr + delay-slot
     * sub.d + mul.d/mul.d/div.d; −fabs(...) → abs.d/neg.d FIRST;
     * a−a×b → mul.d/sub.d. ALL EXACT SEQUENCE MATCHES.
     *
     * THE ANON INDEX s3 CARRIES ACROSS ALL SEVEN PHASES (the
     * vendor's s3). THE OVERFLOW: the theoretical max = 100
     * (ddszkg) + 200 (two_obj) + 100 (dcjdq) + 200 (hdbzq) + 800
     * (the meters) = 1400 entries × 80 B = 112000 B > dianzu's
     * 40000 B — and the arrays are CONTIGUOUS (dianzu ends
     * @0x7EDAA8 = fact_3_15vbiao's base) → at full population the
     * vendor OVERFLOWS into the meter arrays (the SAME flaw —
     * transcribed faithfully, NO bounds check; the gate's arrays
     * are empty).
     *
     * PHASE 0 (0x5C5DDC): dianzu fully zeroed (the 20-word
     * unrolled clear × 500 entries).
     * PHASE 2 (0x5C5E48): fact_ddszkg — the terminated scan ([rec+12]
     * flag; rec = fact_ddszkg + i*26 — the walker @+12, the
     * find_obj_to_move phase-9 convention); TWO entries/rec, s3 += 2;
     * t3 = [rec+20]: e1's +8/+12 = 0 iff t3 == 1 else 1e+30; e2's
     * +8/+12 = 0 iff t3 == 2 else 1e+30; both +0 = 1; e1's +24/+28/
     * +32 = [rec+24]/[rec+36]/[rec+48]; e2's = [rec+40]/[rec+44]/
     * [rec+56]; the +16/+20 = 0.
     * PHASE 3 (0x5C5F70): fact_two_obj — the terminated scan ([rec+8]
     * flag); ≤200 recs; ONE entry/rec, s3 += 1; THE TYPE DISPATCH
     * ([rec+4]) recomputes dbl@240 (92/93/95) or the range constants
     * (54 — the jump table @0x5D4040, the 8gZ decode: the multimeter's
     * decades 148.0/14.8/1e-12/1e8/1480.0 + 1.0/0); THE DEFAULT
     * CONTINUATION (0x5C5FB4 — every path merges) copies to the anon
     * + THE QUIRK ([rec+16] == 1 → the anon's +8/+12 = 1e+30, the
     * 0x5C61D0 overwrite).
     * PHASE 4 (0x5C621C): fact_dcjdq — the terminated scan ([rec+12]);
     * ≤50 recs; TWO entries/rec, s3 += 2; the [rec+20] sub-flag gate
     * (e2's +0 = 1 on both paths — corrected 2026-12-20, see below; e2's
     * +8/+12 = 1e+30 when 0, 0 when ≠0).
     * PHASE 5 (0x5C6308): fact_hdbzq — the terminated scan ([rec+12]);
     * ≤50 recs; FOUR entries/rec (the 320-B span), s3 += 4; f0 =
     * dbl@24 × dbl@40; f2 = dbl@24 − f0; **THE RECORD WRITE-BACK**
     * ([rec+48..60] = 0; rec's dbl@64 = f0; rec's dbl@72 = f2 — the
     * 0x5C638C-0x5C63A8 block; the conversion MUTATES the source).
     * PHASES 6-7 (0x5C6440/0x5C64F8): fact_3_15vbiao /
     * fact_06_3abiao — the IDENTICAL shapes: the terminated scan
     * ([rec+32] flag); ≤200 recs; TWO entries/rec, s3 += 2; e1's
     * +8/+12 = dbl@(rec+16), +24/+28/+32 = [rec+40]/[rec+52]/
     * [rec+120]; e2's +8/+12 = dbl@(rec+24), +24/+28/+32 =
     * [rec+64]/[rec+76]/[rec+124]; both +0 = 1, +16/+20 = 0. (THE
     * VENDOR QUIRK: phase 7's s3 += 2 is DCE'd in the binary — s3 is
     * DEAD after phase 7 (the t0/t2 pointers carry the position);
     * kept here for the source-level symmetry.)
     *
     * THE RETURN: void (the single 0x5C65C4 jr ra). */

    int i, s3 = 0;               /* the anon index — CARRIES across the phases */
    int* r;                      /* the current fact record */
    int* a;                      /* the current anon entry */

    /* PHASE 0 — dianzu zeroed entry by entry, 20 stores each
     * (0x5C5DDC) */
    for (i = 0; i < 500; i++) {
        a = dianzu + i * 20;
        a[0] = 0;  a[1] = 0;  a[2] = 0;  a[3] = 0;  a[4] = 0;
        a[5] = 0;  a[6] = 0;  a[7] = 0;  a[8] = 0;  a[9] = 0;
        a[10] = 0; a[11] = 0; a[12] = 0; a[13] = 0; a[14] = 0;
        a[15] = 0; a[16] = 0; a[17] = 0; a[18] = 0; a[19] = 0;
    }

    /* PHASE 2 — fact_ddszkg → anon (0x5C5E48): the terminated scan;
     * TWO entries per record; t3 = [rec+20] selects the 1e+30-vs-0 at
     * the +8/+12 of each entry */
    for (i = 0; i < 50; i++) {
        int* e1; int* e2; int t3;
        r = ((int*)fact_ddszkg) + i * 26;          /* the walker @+12: flag = r[3] */
        if (r[3] == 0)
            break;                          /* the terminated scan */
        e1 = dianzu + s3 * 20;           /* the 80-B stride */
        e2 = e1 + 20;
        e1[0] = 1;                          /* the 0x5C5F1C delay-slot store —
                                             * UNCONDITIONAL (both paths) */
        e1[6] = r[6];  e1[7] = r[9];  e1[8] = r[12];   /* +24/+28/+32 = [rec+24]/[rec+36]/[rec+48] */
        e1[4] = 0;    e1[5] = 0;                       /* +16/+20 */
        e2[0] = 1;                          /* the 0x5C5E94/0x5F44 store */
        e2[6] = r[13]; e2[7] = r[14]; e2[8] = r[17];  /* +24/+28/+32 = [rec+40]/[rec+44]/[rec+56] */
        e2[4] = 0;    e2[5] = 0;                       /* +16/+20 */
        t3 = r[5];                          /* [rec+20] — the 1/2 selector */
        if (t3 == 1)
            *(double*)((char*)e1 + 8) = 0.0;  /* the 0x5C5F50/54 (path A) */
        else
            *(double*)((char*)e1 + 8) = 1e+30; /* the 0x5C5E98/9c — the sentinel */
        if (t3 == 2)
            *(double*)((char*)e2 + 8) = 0.0;  /* the 0x5C5F64/6c */
        else
            *(double*)((char*)e2 + 8) = 1e+30; /* the 0x5C5EB4/b8 tail */
        s3 += 2;
    }

    /* PHASE 3 — fact_two_obj → anon + THE FORCE (0x5C5F70): the
     * terminated scan; ONE entry per record; the type dispatch */
    for (i = 0; i < 200; i++) {
        int type;
        r = ((int*)fact_two_obj) + i * 78;          /* the 312-B stride */
        if (r[2] == 0)
            break;                          /* the terminated scan ([rec+8]) */
        type = r[1];                        /* [rec+4] — the TYPE (0x5C6038) */
        if (type == 92)
            /* 0x5C6048: dbl@240 = −dbl@264 × dbl@272 × dbl@280
             * (the neg.d/mul.d/mul.d chain) */
            *(double*)((char*)r + 240) =
                -*(double*)((char*)r + 264)
                * *(double*)((char*)r + 272) * *(double*)((char*)r + 280);
        else if (type == 93)
            /* 0x5C6080: dbl@240 = sin(dbl@256 − π/2) × dbl@264 ×
             * dbl@272 / 10.0 — the π/2 = 1.5707963267948966 (the
             * de−11800/−11796 pair — the 8gX CORRECTION); the 10.0 =
             * the de−8760/−8756 pair */
            *(double*)((char*)r + 240) =
                sin(*(double*)((char*)r + 256) - 1.5707963267948966)
                * *(double*)((char*)r + 264) * *(double*)((char*)r + 272) / 10.0;
        else if (type == 95)
            /* 0x5C60E4: the abs.d/neg.d variant — dbl@240 =
             * −|sin(dbl@256 − π/2)| × dbl@264 × dbl@272 / 10.0 */
            *(double*)((char*)r + 240) =
                -fabs(sin(*(double*)((char*)r + 256) - 1.5707963267948966))
                * *(double*)((char*)r + 264) * *(double*)((char*)r + 272) / 10.0;
        else if (type == 54) {
            /* 0x5C6150: THE MULTIMETER — the range selection: idx =
             * (int)(dbl@256 + 0.5) (the 0.5 = the de−11696/−11692
             * pair; the (int) cast → the vendor's EXACT FCR dance +
             * cvt.w.d — the cvtconv.c probe) */
            int idx = (int)(*(double*)((char*)r + 256) + 0.5);
            r[4] = 0;                       /* the 0x5C61A4 delay slot —
                                             * UNCONDITIONAL (both paths) */
            if ((unsigned)idx < 8)          /* the 0x5C619C sltiu — the jump
                                             * table @0x5D4040 (8gZ decode) */
                switch (idx) {
                case 0:  /* 0x5C662C → 0x5C6604: 148.0 (de+9304) + **1.0**
                          * (de−11344 = 0x5CD3B0 — the 8gAC-fix CORRECTION:
                          * the 8gZ/8gAA "0.15857" was the checkpoint's
                          * MISLABELED address — 0.15857 lives at de−11440
                          * (0x5CD350) and is used ONLY by vlsind!) */
                    *(double*)((char*)r + 232) = 148.0;
                    *(double*)((char*)r + 240) = 1.0;
                    break;
                case 1:  /* 0x5C65F0 → 0x5C6604: 14.8 (de+9312) + 1.0 (de−11344 — 8gAC-fix) */
                    *(double*)((char*)r + 232) = 14.8;
                    *(double*)((char*)r + 240) = 1.0;
                    break;
                case 2:  /* 0x5C65CC: 1e-12 (de+16432) + 0 */
                    *(double*)((char*)r + 240) = 0.0;
                    *(double*)((char*)r + 232) = 1e-12;
                    break;
                case 3:
                case 4:
                case 5:  /* 0x5C62D4: 1e8 (de−7728) + 0 — **NOT phase 4**
                          * (the 8gZ correction: the type-54 cases 3/4/5
                          * jump target) */
                    *(double*)((char*)r + 240) = 0.0;
                    *(double*)((char*)r + 232) = 1e8;
                    break;
                case 6:  /* 0x5C6648: **rec[16] = 1** — arms the QUIRK
                          * (the 8gZ correction: NOT "anon+16") + dbl@240 = 0 */
                    r[4] = 1;
                    *(double*)((char*)r + 240) = 0.0;
                    break;
                case 7:  /* 0x5C665C → 0x5C6604: 1480.0 (de+9328) + 1.0 (de−11344 — 8gAC-fix) */
                    *(double*)((char*)r + 232) = 1480.0;
                    *(double*)((char*)r + 240) = 1.0;
                    break;
                }
        }
        /* THE DEFAULT CONTINUATION (0x5C5FB4 — every dispatch path
         * merges here): the anon copy + THE QUIRK */
        a = dianzu + s3 * 20;
        *(double*)((char*)a + 8)  = *(double*)((char*)r + 232);  /* +8/+12 = dbl@232 */
        *(double*)((char*)a + 16) = -*(double*)((char*)r + 240); /* +16/+20 = −dbl@240 — THE FORCE */
        a[6] = r[7];  a[7] = r[8];  a[8] = r[9];  /* +24/+28/+32 = [rec+28]/[rec+32]/[rec+36] */
        a[0] = 1;                                 /* the activation */
        r[76] = 0;  r[77] = 0;                    /* +304/+308 — the short-circuit clear */
        if (r[4] == 1)                            /* THE QUIRK (0x5C61D0) */
            *(double*)((char*)a + 8) = 1e+30;     /* the +8/+12 overwrite */
        s3++;
    }

    /* PHASE 4 — fact_dcjdq → anon (0x5C621C): the terminated scan;
     * TWO entries per record; the [rec+20] sub-flag gate on e2 */
    for (i = 0; i < 50; i++) {
        int* e1; int* e2;
        r = ((int*)fact_dcjdq) + i * 34;          /* the 136-B stride; flag = r[3] */
        if (r[3] == 0)
            break;
        e1 = dianzu + s3 * 20;
        e2 = e1 + 20;
        e1[0] = 1;
        *(double*)((char*)e1 + 8) = *(double*)((char*)r + 24);  /* +8/+12 = dbl@(rec+24) */
        e1[6] = r[10]; e1[7] = r[13]; e1[8] = r[16]; /* +24/+28/+32 = [rec+40]/[rec+52]/[rec+64] */
        e1[4] = 0;    e1[5] = 0;                       /* +16/+20 */
        /* the 0x5C62C4 store sits in the delay slot of the beqz at
         * 0x5C62C0, so it runs on both paths. Corrected 2026-12-20: e2[0]
         * was left 0 when [rec+20] == 0. */
        e2[0] = 1;                                     /* the 0x5C62C4 */
        if (r[5] != 0) {                               /* the [rec+20] sub-flag (0x5C62C0) */
            *(double*)((char*)e2 + 8) = 0.0;           /* e2's +8/+12 = 0 */
        } else {
            *(double*)((char*)e2 + 8) = 1e+30;         /* e2's +8/+12 = the sentinel */
        }
        e2[6] = r[17]; e2[7] = r[20]; e2[8] = r[23];  /* +24/+28/+32 = [rec+68]/[rec+80]/[rec+92] */
        e2[4] = 0;    e2[5] = 0;                       /* +16/+20 */
        s3 += 2;
    }

    /* PHASE 5 — fact_hdbzq → anon + THE RECORD WRITE-BACK (0x5C6308):
     * the terminated scan; FOUR entries per record (the 320-B span);
     * f0 = dbl@24 × dbl@40; f2 = dbl@24 − f0; the record is MUTATED */
    for (i = 0; i < 50; i++) {
        int* e;
        double f0, f2;
        r = ((int*)fact_hdbzq) + i * 56;          /* the 224-B stride; flag = r[3] */
        if (r[3] == 0)
            break;
        f0 = *(double*)((char*)r + 24) * *(double*)((char*)r + 40);  /* the 0x5C6334 mul.d */
        f2 = *(double*)((char*)r + 24) - f0;                          /* the 0x5C6358 sub.d */
        /* THE WRITE-BACK (0x5C638C-0x5C63A8 — the conversion MUTATES
         * the source record) */
        r[12] = 0; r[13] = 0; r[14] = 0; r[15] = 0;      /* +48..+60 */
        *(double*)((char*)r + 64) = f0;                  /* the rec's dbl@64 */
        *(double*)((char*)r + 72) = f2;                  /* the rec's dbl@72 */
        e = dianzu + s3 * 20;          /* the FOUR entries (the 80-B each) */
        e[0]  = 1;  e[20] = 1;  e[40] = 1;  e[60] = 1;   /* all the +0 = 1 */
        *(double*)((char*)e + 8)        = 0.0;           /* E1's +8/+12 */
        *(double*)((char*)(e + 20) + 8) = 0.0;           /* E2's +8/+12 */
        *(double*)((char*)(e + 40) + 8) = f0;            /* E3's +8/+12 = f0 */
        *(double*)((char*)(e + 60) + 8) = f2;            /* E4's +8/+12 = f2 */
        e[4] = 0; e[5] = 0;  e[24] = 0; e[25] = 0;       /* the +16/+20 = 0 */
        e[44] = 0; e[45] = 0; e[64] = 0; e[65] = 0;
        e[6] = r[24]; e[7] = r[27]; e[8] = r[20];   /* E1's +24/+28/+32 = [rec+96]/[rec+108]/[rec+80] */
        e[26] = r[28]; e[27] = r[31]; e[28] = r[21]; /* E2 = [rec+112]/[rec+124]/[rec+84] */
        e[46] = r[32]; e[47] = r[35]; e[48] = r[22];  /* E3 = [rec+128]/[rec+140]/[rec+88] */
        e[66] = r[36]; e[67] = r[39]; e[68] = r[23];  /* E4 = [rec+144]/[rec+156]/[rec+92] */
        s3 += 4;
    }

    /* PHASE 6 — fact_3_15vbiao → anon (0x5C6440): the terminated scan
     * ([rec+32] flag); TWO entries per record */
    for (i = 0; i < 200; i++) {
        int* e1; int* e2;
        r = ((int*)fact_3_15vbiao) + i * 36;      /* the 144-B stride */
        if (r[8] == 0)
            break;
        e1 = dianzu + s3 * 20;
        e2 = e1 + 20;
        e1[0] = 1;
        *(double*)((char*)e1 + 8) = *(double*)((char*)r + 16);  /* E1's +8/+12 = dbl@(rec+16) */
        e1[6] = r[10]; e1[7] = r[13]; e1[8] = r[30]; /* +24/+28/+32 = [rec+40]/[rec+52]/[rec+120] */
        e1[4] = 0;    e1[5] = 0;                       /* +16/+20 */
        e2[0] = 1;
        *(double*)((char*)e2 + 8) = *(double*)((char*)r + 24);  /* E2's +8/+12 = dbl@(rec+24) */
        e2[6] = r[16]; e2[7] = r[19]; e2[8] = r[31]; /* +24/+28/+32 = [rec+64]/[rec+76]/[rec+124] */
        e2[4] = 0;    e2[5] = 0;                       /* +16/+20 */
        s3 += 2;
    }

    /* PHASE 7 — fact_06_3abiao → anon (0x5C64F8 — the IDENTICAL shape,
     * the vendor's duplicated code) */
    for (i = 0; i < 200; i++) {
        int* e1; int* e2;
        r = ((int*)fact_06_3abiao) + i * 36;
        if (r[8] == 0)
            break;
        e1 = dianzu + s3 * 20;
        e2 = e1 + 20;
        e1[0] = 1;
        *(double*)((char*)e1 + 8) = *(double*)((char*)r + 16);
        e1[6] = r[10]; e1[7] = r[13]; e1[8] = r[30];
        e1[4] = 0;    e1[5] = 0;
        e2[0] = 1;
        *(double*)((char*)e2 + 8) = *(double*)((char*)r + 24);
        e2[6] = r[16]; e2[7] = r[19]; e2[8] = r[31];
        e2[4] = 0;    e2[5] = 0;
        s3 += 2;
    }
}

/* found_first_jie — @0x5C4774 (864 B — DECODED REAL 8gM/8gN: **THE
 * MANGLED NAME IS _Z15found_first_jiei = "found_first_jie" (15 chars)
 * + the trailing i = the INT param** — the mangled-name rule). THE
 * RECURSIVE ENDPOINT-REACHABILITY DFS — "does entry n connect (via the
 * wires + the anon endpoint graph) to entry0's endpoints?":
 * - THE GATES: anon[entry0].+0 == 0 → 0; **anon[n].+4 == 1 → 0** (the
 *   VISITED flag — the recursion guard); then **anon[n].+4 = 1** (the
 *   0x5C47E8 delay-slot mark).
 * - X = anon[n].+24, Y = anon[n].+28 (the entry's TWO endpoint
 *   fields); A24/A28 = anon[entry0].+24/+28 (the target pair).
 * - THE WIRE SCAN (all 500 — the mode == 0 → return 0 terminated-list
 *   style; the s2 bound = dianxian+0x67B74 = &dianxian[500].+820):
 *   per wire (e1 = +8, e2 = +12) the FOUR BLOCKS in the machine's
 *   chain order (the fall-through DAG @0x5C47F0-0x5C4A18):
 *   A (e1 == X): e2 ∈ {A24,A28} → 1; else the scan-recurse on e2;
 *   then e2 == X → B; else the C-chain.
 *   B (e2 == X): e1 ∈ {A24,A28} → 1; else the scan-recurse on e1;
 *   then e1 == Y → C'; else the D-check.
 *   C' (e1 == Y): e2 ∈ {A24,A28} → 1; else the scan-recurse on e2;
 *   then e2 == Y → D; else the next wire.
 *   D (e2 == Y): e1 ∈ {A24,A28} → 1; else the scan-recurse on e1;
 *   then the next wire.
 * - THE SCAN (inline in each block): j = 0..499 (the anon[j].+0 == 0 terminator /
 *   the 500 bound); the FIRST j with anon[j].+28 or +24 == otherEnd →
 *   **found_first_jie(j)** (the RECURSION — its 0 → the scan STOPS
 *   (the block's exit — NOT j+1); its 1 → return 1). (The a0 = j at
 *   the 0x5C48C0/0x5C4958/0x5C49F0/0x5C4A88 jalrs.)
 * - THE RETURNS: 1 = "found/connects" (the 0x5C4AAC li v0,1); 0 = the
 *   0x5C4AB8 move v0,zero epilogue. (make_dlk_link's bnez → the
 *   skip-creation.) */
/* Source shape (2026-12-19): four sequential ifs, each with its own
 * inline j-scan, every field re-read from the arrays (the vendor reloads
 * after each recursive call); wires through a row view, dianzu through a
 * whole-array view. Same behaviour as the earlier helper/goto version.
 * Remaining diff: the vendor reloads the dianzu GOT entry instead of
 * keeping it in s2 (one extra saved register in ours). */
#define DX ((int (*)[212])dianxian)
#define DZ (*(int (*)[500][20])dianzu)
int found_first_jie(int n)
{
    int i, j;
    if (dianzu[0] == 0 || DZ[n][1] == 1)
        return 0;
    DZ[n][1] = 1;            /* visited */
    for (i = 0; i < 500; i++) {
        if (DX[i][205] == 0)
            return 0;
        if (DX[i][2] == DZ[n][6]) {
            if (DX[i][3] == DZ[0][6] ||
                DX[i][3] == DZ[0][7])
                return 1;
            for (j = 0; j < 500; j++) {
                if (DZ[j][0] == 0)
                    break;
                if (DX[i][3] == DZ[j][6] ||
                    DX[i][3] == DZ[j][7]) {
                    if (found_first_jie(j))
                        return 1;
                    break;
                }
            }
        }
        if (DX[i][3] == DZ[n][6]) {
            if (DX[i][2] == DZ[0][6] ||
                DX[i][2] == DZ[0][7])
                return 1;
            for (j = 0; j < 500; j++) {
                if (DZ[j][0] == 0)
                    break;
                if (DX[i][2] == DZ[j][6] ||
                    DX[i][2] == DZ[j][7]) {
                    if (found_first_jie(j))
                        return 1;
                    break;
                }
            }
        }
        if (DX[i][2] == DZ[n][7]) {
            if (DX[i][3] == DZ[0][6] ||
                DX[i][3] == DZ[0][7])
                return 1;
            for (j = 0; j < 500; j++) {
                if (DZ[j][0] == 0)
                    break;
                if (DX[i][3] == DZ[j][6] ||
                    DX[i][3] == DZ[j][7]) {
                    if (found_first_jie(j))
                        return 1;
                    break;
                }
            }
        }
        if (DX[i][3] == DZ[n][7]) {
            if (DX[i][2] == DZ[0][6] ||
                DX[i][2] == DZ[0][7])
                return 1;
            for (j = 0; j < 500; j++) {
                if (DZ[j][0] == 0)
                    break;
                if (DX[i][2] == DZ[j][6] ||
                    DX[i][2] == DZ[j][7]) {
                    if (found_first_jie(j))
                        return 1;
                    break;
                }
            }
        }
    }
    return 0;
}
#undef DX
#undef DZ

int make_dlk_link()
{
    /* 2026-12-18 (Ghidra + objdump): the visited reset stops at the
     * first inactive entry (ours skipped gaps and cleared past them);
     * the vendor holds an unused QString local (the shared_null
     * ref/deref around the body) and returns 0. */
    QString unused;
    if (dianzu[0] != 0) {
        for (int k = 1; k < 500; k++) {
            int* ek = dianzu + k * 20;   /* the 80-B stride = 20 words */
            if (ek[0] == 0)              /* the terminator */
                break;
            for (int j = 0; j < 500; j++) {
                int* e = dianzu + j * 20;
                if (e[0] == 0)
                    break;
                e[1] = 0;                /* +4 — the VISITED reset */
            }
            if (found_first_jie(k) == 0) {
                int i;
                for (i = 0; i < 500; i++)
                    if (dianxian[i].mode == 0)
                        break;
                int* w = ((int*)dianxian) + i * 212;
                jie_dot_no = jie_dot_no + 1;
                w[206] = jie_dot_no;     /* +824 */
                w[2] = dianzu[6];        /* +8 = entry0.+24 */
                w[3] = ek[6];            /* +12 = entry[k].+24 */
                w[205] = 3;              /* +820 = MODE 3 */
            }
        }
    }
    return 0;
}

void write_hls()
{
    /* @0x5C4AD4 (1664 B — DECODED 8gO, **REAL 8gAC** — the full
     * transcription; every field map RE-DERIVED from whls.txt (389
     * lines) per the decode-first discipline — **THREE map errors
     * corrected + THE constant correction**:
     * (a) phase 4 rewrites **wire.+828** (the INDEX field — the
     *     cursor-form "8(a1)"), NOT "wire.+8/end1";
     * (b) phase 7's store pairing: t7→**1.0**, wire[828]→**−1e-08**,
     *     t6→**−1.0** (the map had the pairs crossed);
     * (c) phase 8: end1 match → **1.0**, end2 match → **−1.0** (the
     *     map said "OR → −1.0"); the tail's zero loop runs when
     *     I **>= 2** (the bnez SKIPS it below — the map had the
     *     condition REVERSED);
     * (d) **THE de−11344 constant = 1.0** ({0x00000000,0x3FF00000}
     *     @0x5CD3B0) — NOT 0.1585732123388423 (the 8gAC-fix: 0.15857
     *     lives at de−11440 @0x5CD350, used ONLY by vlsind).
     *
     * THE PHASE-6 ROW COUNTER (corrected 2026-12-18): the
     * `a2 += 501` (0x5C4D6C) is the delay slot of the bnez back-edge
     * at 0x5C4D68, so it runs before every body: entry k paints row
     * k+1 (the old "row 0, dead increment" reading ignored the delay
     * slot). Phases 7/8/9 also increment their row counters in
     * the body (0x5C4DE0/0x5C4EF0 — rows (I+1)...).
     *
     * THE SEMANTICS: **"build the model matrix `a` (the 501-double
     * rows) + the RHS `b` + clear `answer` from the bianliang_no endpoint graph
     * (the anon/wire id assignment) — the input for NK2_HLS_fun's
     * Gaussian-elimination solver"** — the doing()-prelude's THIRD
     * step (NK2_Write_hls's tail target).
     *
     * THE PHASES:
     * 1 (0x5C4AE0): J = 0; I = 0 (the 0x5C4B0C delay); the
     *    terminated wire scan (mode == 0 ends): clear +832/+836/
     *    +840/+844.
     * 2 (0x5C4B3C): the terminated anon scan: clear +36/+40/+48..+76
     *    — **SKIP +44** (the quirk — +44 survives until phase 3
     *    rewrites it).
     * 3 (0x5C4B90): the bianliang_no builder — the terminated anon scan: the
     *    24-B entry {id, anon+24, id+1, anon+28, id+2, anon+32} at
     *    bianliang_no+8+24k; the ids **written BACK** to anon +36/+40/+44;
     *    id = 1 += 3; the 1501 cap (= 500×3+1).
     * 4 (0x5C4BF8): the terminated wire scan: **wire.+828 = id** (the
     *    counter CONTINUES — REWRITTEN); the bianliang_no wire entry {id,
     *    wire.+824} (8 B — the cursor = bianliang_no + id×8, contiguous with
     *    the anon region: (1+3n)×8 = 8+24n); id += 1.
     * 5 (0x5C4C48, id > 0 — ALWAYS (id ≥ 1; the vendor's blez + the
     *    0x5C5144 skip path are DEAD)): the reset — for i = 0..id−1:
     *    zero id×8 bytes at a + 4008·i (the row's first id doubles);
     *    zero b's 8 B (b[2i]/b[2i+1]); zero answer's 8 B.
     * 6 (0x5C4CB8): the constant paint — the terminated anon scan,
     *    **ROW 0** (a2 ≡ 0 — the dead increment): per active entry
     *    (the counter cnt): a[id1] = **1.0**; b_dbl[cnt+1] =
     *    dbl@(anon+16/+20) (the a3 cursor from b+8); a[id2] = −1.0;
     *    a[id3] = −dbl@(anon+8) (the neg.d); I = cnt.
     * 7 (0x5C4D70): the wire paint — the terminated wire scan, rows
     *    (I+1)... (+501 per wire BEFORE the paint — 0x5C4DE0):
     *    the bianliang_no SEARCH (the 501-bound walks — the value fields
     *    bianliang_no+12+8k vs the id fields bianliang_no+8+8k, paired): end1 (wire.+8)
     *    → t7; end2 (wire.+12) → t6 (**NOT-FOUND → the STALE
     *    REGISTER — the vendor's quasi-UB; the 0 stand-in,
     *    documented**); the stores, in the vendor's order: a[(row+t7)]
     *    = **1.0**; a[(row+t6)] = **−1.0**; a[(row+wire[828])] =
     *    **−1e-08** (the order matters when the cells alias);
     *    I = the wire counter.
     * 8 (0x5C4E90): the anon×wire matrix (the key **anon.+24**) —
     *    rows (I+1)...: the terminated wire scan: end1 == anon.+24
     *    → a[(row+wire[828])] = 1.0; else end2 == anon.+24 →
     *    a[(row+wire[828])] = −1.0; then the entry's OWN: a[(row+
     *    anon.+44)] = 1.0; I = the counter.
     * 9 (0x5C4F90): the MIRROR (the key **anon.+28**; the own entry =
     *    **−1.0**; end1 → 1.0 / end2 → −1.0 — the same values as 8).
     * TAIL (0x5C5090): a[(I×501)+1] = 1.0; **if (I >= 2)**:
     *    zero (I−1) 8-B pairs at a + I×4008 + 16 (the
     *    0x5C50E0 loop); return (the vendor's v0 = 0 — void here).
     *
     * THE ROW STRIDE: 501 words = 4008 B (the answer size — the model
     * matrix `a` = the 501-double rows; the vendor's ×501 via the
     * gcc ×128−×4/×125/<<2/+a0 sequence). THE CONSTANTS: **1.0**
     * (de−11344/−11340), **−1.0** (de+16416/16420), **−1e-08** (de+
     * 9520/9524 = {0xE2308C3A,0xBE45798E} — 8gAC-verified bit-exact).
     * THE OVERFLOW: the theoretical row count (I ≤ 3×500+500 =
     * 2000) exceeds `a`'s 499.5 rows — the vendor has the SAME flaw
     * (no bounds check; transcribed faithfully; the gate's arrays are
     * empty). */

    int i, k, id, cnt, row;
    int* e;              /* the anon entry cursor */
    int* wb;             /* the wire base cursor */
    int end1, end2, idx, t7, t6;

    /* PHASE 1 — J = 0; I = 0; the wire clear (0x5C4AE0) */
    J = 0;
    I = 0;                        /* the 0x5C4B0C delay-slot store */
    for (i = 0; i < 500; i++) {
        wb = ((int*)dianxian) + i * 212;
        if (wb[205] == 0)             /* the mode ([wire+820]) — terminated */
            break;
        wb[208] = 0;                  /* wire.+832 */
        wb[209] = 0;                  /* wire.+836 */
        wb[210] = 0;                  /* wire.+840 */
        wb[211] = 0;                  /* wire.+844 */
    }

    /* PHASE 2 — the anon clear (0x5C4B3C): +36/+40/+48..+76 —
     * **SKIP +44 (e[11]) — THE QUIRK** */
    for (i = 0; i < 500; i++) {
        e = dianzu + i * 20;
        if (e[0] == 0)
            break;                    /* the terminated scan */
        e[12] = 0; e[13] = 0;         /* +48/+52 */
        e[14] = 0; e[15] = 0;         /* +56/+60 */
        e[16] = 0; e[17] = 0;         /* +64/+68 */
        e[18] = 0; e[19] = 0;         /* +72/+76 */
        e[9]  = 0;                    /* +36 */
        e[10] = 0;                    /* +40 — NOT +44! */
    }

    /* PHASE 3 — the bianliang_no builder (0x5C4B90): the 24-B entries + the
     * id write-backs to anon +36/+40/+44 */
    id = 1;
    {
        int* t = (int*)((char*)bianliang_no + 8);    /* the builder cursor */
        for (i = 0; i < 500; i++) {
            e = dianzu + i * 20;
            if (e[0] == 0)
                break;
            t[0] = id;                /* the +0 = id */
            e[9] = id;                /* anon.+36 = id (write-back) */
            t[1] = e[6];              /* bianliang_no+4 = anon.+24 */
            t[3] = e[7];              /* bianliang_no+12 = anon.+28 */
            e[10] = id + 1;           /* anon.+40 */
            t[5] = e[8];              /* bianliang_no+20 = anon.+32 */
            e[11] = id + 2;           /* anon.+44 */
            t[2] = id + 1;            /* bianliang_no+8 = id+1 */
            t[4] = id + 2;            /* bianliang_no+16 = id+2 */
            id += 3;
            if (id == 1501)           /* the 0x5C4BE0 bound (= 500 entries) */
                break;
            t += 6;                   /* 24 B */
        }
    }

    /* PHASE 4 — the wire counter + the bianliang_no wire region (0x5C4BF8):
     * wire.+828 = id (REWRITTEN — NOT +8/end1!); {id, wire.+824} */
    {
        int* t = (int*)((char*)bianliang_no + id * 8);   /* contiguous: (1+3n)×8 = 8+24n */
        for (i = 0; i < 500; i++) {
            wb = ((int*)dianxian) + i * 212;
            if (wb[205] == 0)
                break;                /* the mode — terminated */
            idx = wb[206];            /* wire.+824 — the sentinel value */
            wb[207] = id;             /* wire.+828 = id — REWRITTEN */
            t[0] = id;
            t[1] = idx;
            id += 1;
            t += 2;
        }
    }

    /* PHASE 5 — the RESET (0x5C4C48; id > 0 — ALWAYS (id ≥ 1; the
     * vendor's blez + the 0x5C5144 skip path DEAD) */
    for (i = 0; i < id; i++) {
        int* rowp = (int*)((char*)a + i * 4008);
        int j;
        for (j = 0; j < id; j++) {
            rowp[0] = 0; rowp[1] = 0;     /* the 8-B pair (id×8 B total) */
            rowp += 2;
        }
        b[2*i] = 0; b[2*i+1] = 0;         /* b: the 8 B */
        answer[2*i] = 0; answer[2*i+1] = 0;   /* answer: the 8 B */
    }

    /* PHASE 6 — the constant paint (0x5C4CB8): rows 1..I. The
     * `a2 += 501` @0x5C4D6C is the delay slot of the loop's bnez
     * back-edge, so it runs before every body (corrected 2026-12-18; the
     * 8gAC reading put every entry on row 0, leaving rows 1..I empty). */
    cnt = 0;
    row = 0;
    for (i = 0; i < 500; i++) {
        e = dianzu + i * 20;
        if (e[0] == 0)
            break;
        row += 501;
        *(double*)((char*)a + (row + e[9]) * 8) = 1.0;    /* de−11344 = 1.0 */
        *(double*)((char*)b + 8 + cnt * 8) =
            *(double*)((char*)e + 16);            /* b_dbl[cnt+1] = anon+16/+20 */
        *(double*)((char*)a + (row + e[10]) * 8) = -1.0;  /* de+16416 */
        *(double*)((char*)a + (row + e[11]) * 8) =
            -*(double*)((char*)e + 8);            /* −dbl@(anon+8) — neg.d */
        cnt++;
    }
    I = cnt;

    /* PHASE 7 — the wire paint (0x5C4D70): rows (I+1)...; the bianliang_no
     * searches (the 501-bound paired walks) */
    row = I * 501;
    cnt = I;
    t7 = 0; t6 = 0;                   /* THE STALE-REGISTER STAND-IN
                                       * (the vendor's not-found path —
                                       * documented) */
    for (i = 0; i < 500; i++) {
        int* pp; int* pi; int c2;
        wb = ((int*)dianxian) + i * 212;
        if (wb[205] == 0)
            break;                    /* the mode — terminated */
        row += 501;                   /* BEFORE the paint (0x5C4DE0) */
        end1 = wb[2];                 /* wire.+8 */
        end2 = wb[3];                 /* wire.+12 */
        idx  = wb[207];               /* wire.+828 */
        /* the end1 search (0x5C4DE4): the value fields bianliang_no+12+8k vs
         * the id fields bianliang_no+8+8k */
        pp = (int*)((char*)bianliang_no + 12);
        pi = (int*)((char*)bianliang_no + 8);
        c2 = 1;
        for (;;) {
            int v0 = *pp;
            c2++;
            if (v0 == end1) { t7 = *pi; break; }
            pp += 2;
            if (c2 == 501) break;     /* the bound — not-found → t7 stale */
            pi += 2;
        }
        /* the end2 search (0x5C4E10) → t6 */
        pp = (int*)((char*)bianliang_no + 12);
        pi = (int*)((char*)bianliang_no + 8);
        c2 = 1;
        for (;;) {
            int v0 = *pp;
            c2++;
            if (v0 == end2) { t6 = *pi; break; }
            pp += 2;
            if (c2 == 501) break;
            pi += 2;
        }
        /* the vendor's store order is t7, t6, idx (0x5C4E70..0x5C4E88;
         * the cells can alias, so the order decides the final value
         * when idx == t6 or t7 — corrected 2026-12-20, it was
         * t7, idx, t6) */
        *(double*)((char*)a + (row + t7) * 8)  = 1.0;
        *(double*)((char*)a + (row + t6) * 8)  = -1.0;
        *(double*)((char*)a + (row + idx) * 8) = -1e-08;
        cnt++;
    }
    I = cnt;

    /* PHASE 8 — the anon×wire matrix, the key anon.+24 (0x5C4E90) */
    row = I * 501;
    cnt = I;
    for (i = 0; i < 500; i++) {
        e = dianzu + i * 20;
        if (e[0] == 0)
            break;
        row += 501;                   /* BEFORE the paint (0x5C4EF0) */
        cnt++;
        for (k = 0; k < 500; k++) {
            wb = ((int*)dianxian) + k * 212;
            if (wb[205] == 0)
                break;                /* the mode — terminated */
            if (wb[2] == e[6])        /* end1 == anon.+24 */
                *(double*)((char*)a + (row + wb[207]) * 8) = 1.0;
            else if (wb[3] == e[6])   /* end2 == anon.+24 */
                *(double*)((char*)a + (row + wb[207]) * 8) = -1.0;
        }
        *(double*)((char*)a + (row + e[11]) * 8) = 1.0;   /* own: anon.+44 → 1.0 */
    }
    I = cnt;

    /* PHASE 9 — the MIRROR: the key anon.+28; the own entry → −1.0
     * (0x5C4F90) */
    row = I * 501;
    cnt = I;
    for (i = 0; i < 500; i++) {
        e = dianzu + i * 20;
        if (e[0] == 0)
            break;
        row += 501;
        cnt++;
        for (k = 0; k < 500; k++) {
            wb = ((int*)dianxian) + k * 212;
            if (wb[205] == 0)
                break;
            if (wb[2] == e[7])        /* end1 == anon.+28 */
                *(double*)((char*)a + (row + wb[207]) * 8) = 1.0;
            else if (wb[3] == e[7])   /* end2 == anon.+28 */
                *(double*)((char*)a + (row + wb[207]) * 8) = -1.0;
        }
        *(double*)((char*)a + (row + e[11]) * 8) = -1.0;  /* own → −1.0 */
    }
    I = cnt;

    /* THE TAIL (0x5C5090): the final 1.0 store + the conditional
     * zero loop (I >= 2 — the map had it REVERSED) */
    *(double*)((char*)a + I * 4008 + 8) = 1.0;
    if (I >= 2) {
        int* p = (int*)((char*)a + I * 4008 + 16);
        int c = 2, endv = I + 1;
        while (c != endv) {
            c++;
            p[0] = 0; p[1] = 0;
            p += 2;
        }
    }
    /* return — the vendor's v0 = 0 (move v0,zero @0x5C50F8); void here */
}

extern int answer[];    /* the 8gAB fwd — the definition sits in the
                           initGlobalVar-target block BELOW (the
                           fact_dcjdq pattern); write_answer reads the
                           answer_dbl[id] triples */
void write_answer()
{
    /* @0x5C515C (2108 B — DECODED 8gR, **REAL 8gAB** — the full
     * transcription; every field map RE-DERIVED from wans.txt (659
     * lines) per the decode-first discipline — **FOUR MORE MAP ERRORS
     * corrected**: (a) phase 1's index source is **wire.+828** (the
     * index field), NOT wire.+8 (end1); (b) phase 2's sub.d is
     * **pair1 − pair2** (answer[id1] − answer[id2]), NOT pair1 −
     * pair3; (c) phase 6 hdbzq has **8 terminals** (rec+96/108/112/
     * 124/128/140/144/156 — the 4 anon entries × 2 ids), NOT 4;
     * (d) phases 7-8 the meters have **4 terminals** each, NOT 3.
     * AND — phase 3's cursor a1 = **rec+8**, so the C block's
     * `288(a1)` = **rec+296/+300** (NOT rec+288/+292): the three
     * two_obj terminals write DISJOINT fields (A: 304/308, B: 288/292,
     * C: 296/300) — no overwrite.).
     *
     * THE SEMANTICS: **"rebuild the six fact arrays' terminal-point
     * pairs from dianzu's answer-derived values (the +48..+76
     * zone — phase 2's answer[3-id] triple + the sub.d) + the wires'
     * +832/+836 = answer_dbl[wire.+828]"** — the prelude's
     * state-writeback step (fact_to_obj reads the facts → anon;
     * write_answer writes anon → the facts — THE INVERSE).
     *
     * THE CONVENTION: plain C doubles (8gX/8gAA — the sub.d/mul.d
     * round-trip exactly); the answer's id×8 indexing = the double
     * view of answer (int[1002] = 501 doubles).
     *
     * THE MATCH CHAINS (phases 3-8): the vendor's bne/beq
     * fall-through chains are **INDEPENDENT TESTS** (the compiler's
     * layout of N ifs — a miss skips that store but still evaluates
     * the next test); each hit stores ONE double pair (the store pair
     * split around the test branch — the delay-slot store ALWAYS
     * fires). THE CURSORS: phase 3 a1 = rec+8; phases 4-6 a0 =
     * **rec+12** (the walker); phases 7-8 a0 = **rec+32** (the meter
     * flag offset). THE SCANS: the outer terminated ([flag] == 0 →
     * the next phase), the inner anon scans terminated (anon.+0 == 0
     * → the next record), bounded 500/500/200/50/50/50/200/200.
     *
     * PHASE 1 (0x5C5168): wire.+832/+836 = answer_dbl[wire.+828] —
     *   the terminated mode scan ([wire+820] == 0), ≤500.
     * PHASE 2 (0x5C51C8): anon's +48/+52 = answer_dbl[anon.+36],
     *   +56/+60 = answer_dbl[anon.+40], +64/+68 = answer_dbl[anon.+44],
     *   **+72/+76 = pair1 − pair2** (the sub.d) — the terminated scan,
     *   ≤500.
     * PHASE 3 (0x5C5258): fact_two_obj ← anon — THE 3 TERMINALS:
     *   [rec+36]==anon.+32 → rec+304/+308 = anon.+64/+68;
     *   [rec+28]==anon.+24 → rec+288/+292 = anon.+48/+52;
     *   [rec+32]==anon.+28 → rec+296/+300 = anon.+56/+60.
     * PHASE 4 (0x5C534C): fact_ddszkg ← anon — 4 TERMINALS:
     *   +24/+24 → rec+72/+76 = +48/+52; +36/+28 → rec+80/+84 =
     *   +56/+60; +52/+24 → rec+88/+92 = +48/+52; +56/+28 → rec+96/
     *   +100 = +56/+60.
     * PHASE 5 (0x5C5460): fact_dcjdq ← anon — 5 TERMINALS: +64/+32 →
     *   rec+128/+132 = +64/+68; +40/+24 → rec+96/+100 = +48/+52;
     *   +52/+28 → rec+104/+108 = +56/+60; +68/+24 → rec+112/+116 =
     *   +48/+52; +80/+28 → rec+120/+124 = +56/+60.
     * PHASE 6 (0x5C55A4): fact_hdbzq ← anon — **8 TERMINALS** (the 4
     *   anon entries × 2 ids — the +48/+52 and +56/+60 ALTERNATING):
     *   +96/+24 → rec+160/+164; +108/+28 → rec+168/+172; +112/+24 →
     *   rec+176/+180; +124/+28 → rec+184/+188; +128/+24 → rec+192/
     *   +196; +140/+28 → rec+200/+204; +144/+24 → rec+208/+212;
     *   +156/+28 → rec+216/+220.
     * PHASES 7-8 (0x5C5768/0x5C587C): fact_3_15vbiao /
     *   fact_06_3abiao ← anon — **4 TERMINALS** each (the 2 entries ×
     *   2 ids): +40/+24 → rec+88/+92 = +48/+52; +52/+28 → rec+96/
     *   +100 = +56/+60; +64/+24 → rec+104/+108; +76/+28 → rec+112/
     *   +116.
     *
     * THE RETURN: void (the single 0x5C5990 jr ra). */

    int i, id;
    int* w;                 /* the wire cursor (the wire+820 form) */
    int* r;                 /* the record cursor */
    int* a;                 /* the anon entry cursor */
    double *p1, *p2, *p3;

    /* PHASE 1 — wire.+832/+836 = answer_dbl[wire.+828] (0x5C5168):
     * the terminated mode scan */
    for (i = 0; i < 500; i++) {
        w = ((int*)dianxian) + i * 212 + 205;    /* the wire+820 cursor form */
        if (w[0] == 0)
            break;                        /* the mode — terminated */
        id = w[2];                        /* wire.+828 — THE INDEX (not +8!) */
        *(double*)((char*)w + 12) = *(double*)((char*)answer + id * 8);
    }

    /* PHASE 2 — the anon's +48..+76 ← the answer triple + the sub.d
     * (0x5C51C8): the terminated scan */
    for (i = 0; i < 500; i++) {
        a = dianzu + i * 20;
        if (a[0] == 0)
            break;                        /* the terminated scan */
        p1 = (double*)((char*)answer + a[9] * 8);    /* id1 = anon.+36 */
        p2 = (double*)((char*)answer + a[10] * 8);   /* id2 = anon.+40 */
        p3 = (double*)((char*)answer + a[11] * 8);   /* id3 = anon.+44 */
        *(double*)((char*)a + 48) = *p1;
        *(double*)((char*)a + 56) = *p2;
        *(double*)((char*)a + 64) = *p3;
        *(double*)((char*)a + 72) = *p1 - *p2;       /* sub.d — pair1 − pair2 */
    }

    /* PHASE 3 — fact_two_obj ← anon (0x5C5258): THE 3 TERMINALS
     * (the cursor a1 = rec+8; the independent tests) */
    for (i = 0; i < 200; i++) {
        r = ((int*)fact_two_obj) + 2 + i * 78;    /* the rec+8 cursor */
        if (r[0] == 0)
            break;                        /* [rec+8] — terminated */
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;                    /* the anon terminated */
            if (r[7] == a[8])             /* A: [rec+36] == anon.+32 */
                *(double*)((char*)r + 296) = *(double*)((char*)a + 64); /* 304/308 = +64/+68 */
            if (r[5] == a[6])             /* B: [rec+28] == anon.+24 */
                *(double*)((char*)r + 280) = *(double*)((char*)a + 48); /* 288/292 = +48/+52 */
            if (r[6] == a[7])             /* C: [rec+32] == anon.+28 */
                *(double*)((char*)r + 288) = *(double*)((char*)a + 56); /* 296/300 = +56/+60 */
        }
    }

    /* PHASE 4 — fact_ddszkg ← anon (0x5C534C): 4 TERMINALS (the
     * cursor a0 = rec+12 — the walker) */
    for (i = 0; i < 50; i++) {
        r = ((int*)fact_ddszkg) + 3 + i * 26;     /* the rec+12 cursor */
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[3] == a[6])             /* rec+24 vs anon.+24 */
                *(double*)((char*)r + 60) = *(double*)((char*)a + 48);  /* 72/76 = +48/+52 */
            if (r[6] == a[7])             /* rec+36 vs anon.+28 */
                *(double*)((char*)r + 68) = *(double*)((char*)a + 56);  /* 80/84 = +56/+60 */
            if (r[10] == a[6])            /* rec+52 vs anon.+24 */
                *(double*)((char*)r + 76) = *(double*)((char*)a + 48);  /* 88/92 = +48/+52 */
            if (r[11] == a[7])            /* rec+56 vs anon.+28 */
                *(double*)((char*)r + 84) = *(double*)((char*)a + 56);  /* 96/100 = +56/+60 */
        }
    }

    /* PHASE 5 — fact_dcjdq ← anon (0x5C5460): 5 TERMINALS */
    for (i = 0; i < 50; i++) {
        r = ((int*)fact_dcjdq) + 3 + i * 34;      /* the rec+12 cursor */
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[13] == a[8])            /* rec+64 vs anon.+32 */
                *(double*)((char*)r + 116) = *(double*)((char*)a + 64); /* 128/132 = +64/+68 */
            if (r[7] == a[6])             /* rec+40 vs anon.+24 */
                *(double*)((char*)r + 84) = *(double*)((char*)a + 48);  /* 96/100 = +48/+52 */
            if (r[10] == a[7])            /* rec+52 vs anon.+28 */
                *(double*)((char*)r + 92) = *(double*)((char*)a + 56);  /* 104/108 = +56/+60 */
            if (r[14] == a[6])            /* rec+68 vs anon.+24 */
                *(double*)((char*)r + 100) = *(double*)((char*)a + 48); /* 112/116 = +48/+52 */
            if (r[17] == a[7])            /* rec+80 vs anon.+28 */
                *(double*)((char*)r + 108) = *(double*)((char*)a + 56); /* 120/124 = +56/+60 */
        }
    }

    /* PHASE 6 — fact_hdbzq ← anon (0x5C55A4): **8 TERMINALS** (the 4
     * anon entries × 2 ids — the +48/+52 and +56/+60 ALTERNATING) */
    for (i = 0; i < 50; i++) {
        r = ((int*)fact_hdbzq) + 3 + i * 56;      /* the rec+12 cursor */
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[21] == a[6])            /* rec+96 vs anon.+24 */
                *(double*)((char*)r + 148) = *(double*)((char*)a + 48); /* 160/164 = +48/+52 */
            if (r[24] == a[7])            /* rec+108 vs anon.+28 */
                *(double*)((char*)r + 156) = *(double*)((char*)a + 56); /* 168/172 = +56/+60 */
            if (r[25] == a[6])            /* rec+112 vs anon.+24 */
                *(double*)((char*)r + 164) = *(double*)((char*)a + 48); /* 176/180 = +48/+52 */
            if (r[28] == a[7])            /* rec+124 vs anon.+28 */
                *(double*)((char*)r + 172) = *(double*)((char*)a + 56); /* 184/188 = +56/+60 */
            if (r[29] == a[6])            /* rec+128 vs anon.+24 */
                *(double*)((char*)r + 180) = *(double*)((char*)a + 48); /* 192/196 = +48/+52 */
            if (r[32] == a[7])            /* rec+140 vs anon.+28 */
                *(double*)((char*)r + 188) = *(double*)((char*)a + 56); /* 200/204 = +56/+60 */
            if (r[33] == a[6])            /* rec+144 vs anon.+24 */
                *(double*)((char*)r + 196) = *(double*)((char*)a + 48); /* 208/212 = +48/+52 */
            if (r[36] == a[7])            /* rec+156 vs anon.+28 */
                *(double*)((char*)r + 204) = *(double*)((char*)a + 56); /* 216/220 = +56/+60 */
        }
    }

    /* PHASE 7 — fact_3_15vbiao ← anon (0x5C5768): 4 TERMINALS (the
     * cursor a0 = rec+32 — the meter flag offset) */
    for (i = 0; i < 200; i++) {
        r = ((int*)fact_3_15vbiao) + 8 + i * 36;
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[2] == a[6])             /* rec+40 vs anon.+24 */
                *(double*)((char*)r + 56) = *(double*)((char*)a + 48);  /* 88/92 = +48/+52 */
            if (r[5] == a[7])             /* rec+52 vs anon.+28 */
                *(double*)((char*)r + 64) = *(double*)((char*)a + 56);  /* 96/100 = +56/+60 */
            if (r[8] == a[6])             /* rec+64 vs anon.+24 */
                *(double*)((char*)r + 72) = *(double*)((char*)a + 48);  /* 104/108 = +48/+52 */
            if (r[11] == a[7])            /* rec+76 vs anon.+28 */
                *(double*)((char*)r + 80) = *(double*)((char*)a + 56);  /* 112/116 = +56/+60 */
        }
    }

    /* PHASE 8 — fact_06_3abiao ← anon (0x5C587C — the IDENTICAL
     * shape, the vendor's duplicated code) */
    for (i = 0; i < 200; i++) {
        r = ((int*)fact_06_3abiao) + 8 + i * 36;
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[2] == a[6])
                *(double*)((char*)r + 56) = *(double*)((char*)a + 48);
            if (r[5] == a[7])
                *(double*)((char*)r + 64) = *(double*)((char*)a + 56);
            if (r[8] == a[6])
                *(double*)((char*)r + 72) = *(double*)((char*)a + 48);
            if (r[11] == a[7])
                *(double*)((char*)r + 80) = *(double*)((char*)a + 56);
        }
    }
}

int make_dlk_apart()
{
    /* @0x5C7228 (176 B — DECODED REAL 8gM: THE MODE-3 WIRE REMOVER —
     * the doing()-prelude + the move* family's LAST step (after
     * write_answer, before redraw's tail). THE MACHINE (the s0 = i /
     * s1 = 847·i split — v0 = s3 + s1 + s0 = &dianxian[i], the 848i
     * across two registers): scan from wire 0; **mode ([w+820]) == 0
     * → RETURN** (the terminated-list end — NOT a skip); **mode != 3 →
     * i++**; **mode == 3 → [w+820] = 0 + deal_dianxian_data() + i
     * UNCHANGED** (the 0x5C7294/0x5C72A0 s0−1/+1 + the 0x5C72A4/0x5C72B4
     * s1∓847 net-zero pairs — the RE-VISIT of the same wire finds
     * mode == 0 → the loop EXITS). **SO: the function clears AT MOST
     * ONE mode-3 wire — the FIRST one — then returns** (the make_dlk_link
     * pair: link CREATES the mode-3 wires, apart removes the first —
     * the vendor's asymmetry, transcribed literally). (The 500-bound
     * (slti @0x5C7268/0x5C72A8) — the mode-3 path's re-check is
     * vacuous; the mode!=3 path's fires only if ALL 500 wires are
     * non-zero-mode.) */
    int i = 0;
    while (i < 500) {
        int* w = ((int*)dianxian) + i * 212;   /* the 848-B stride */
        int mode = w[205];             /* +820 */
        if (mode == 0)
            break;                     /* the terminated list — RETURN */
        if (mode == 3) {
            w[205] = 0;
            deal_dianxian_data();
            continue;                  /* i UNCHANGED — the re-visit
                                          finds mode == 0 → break */
        }
        i++;
    }
    return 0;
}

#define DXR(j)      ((*(DxRec (*)[500])dianxian)[j])

/* ================= THE DATA-MODEL DEFINITIONS (notes 16 §105) =========
 * The vendor's .bss block @0x7656E0..0x9E7E20 belongs to this TU. Its
 * static initializer (@0x5C72D8, emitted after make_dlk_apart; entered
 * from .ctors @0x5C8090) constructs, in this order: now_file; the
 * QString @+24 of each heihezi record; the four QStrings and the
 * QStringList of each zhu_shi_s note; the QString name @+0 of each
 * fact_two_obj, fact_ddszkg, fact_dcjdq, fact_hdbzq, dianxian,
 * fact_3_15vbiao and fact_06_3abiao record; and fun_graph's QStrings
 * @+48, @+56, @+128..+144 and @+148..+164. The exit path destroys them
 * in reverse. new_all_data (VLECanvasView::initUI) then assigns into
 * those members, so they must be constructed: with plain int arrays
 * (as this source had them before 2026-12-19) the "create new
 * experiment" button crashed in QString::operator= (found on the
 * noah-virt VM).
 *
 * This TU declares them with their record types under the vendor
 * names (above, VL_DATA_DEFINITIONS); the other TUs see int views
 * (vlcanvasdata.h, vlfungraph.h) or FtoObj[200] (VL_FTO_AS_RECORD).
 * Plain C++ since 2026-12-20 (the asm labels are gone). Cost: GCC
 * chooses different induction variables for some int-view loops here
 * (write_answer, write_hls, deal_zhu_shi_s_data); several deal_*
 * became byte-identical.
 * Sizes are the vendor's, except bianliang_no (oversized on purpose;
 * see vlecanvasview.cpp) and a (the vendor object is 2008008 B). */
QString     now_file;  /* unused vendor global */
int show_sign;
int creat_key;
int adjust_key;
int jie_dot_no;
int just_obj_no;
HhzRec      heihezi[100];
ZHU_SHI_S   zhu_shi_s[100];
FtoRec      fact_two_obj[200];
DdsRec      fact_ddszkg[50];
DcjRec      fact_dcjdq[50];
HdbRec      fact_hdbzq[50];
DxRec       dianxian[500];
int dianzu[10000];
F3Rec       fact_3_15vbiao[200];
F3Rec       fact_06_3abiao[200];
FunGraphRec fun_graph[10];
int bianliang_no[4002];
int I;
int J;
/* 2008008 B = 501 x 501 doubles, the vendor's st_size and memset length
   (0x1EA3C8; corrected 2026-12-19 from 2000008, a misread of that hex). The
   solver addresses a as rows of 501 doubles, so the old size left the last
   rows, near I = 500, running into the next global. */
int a[502002];

/* deal_dianxian_data — @0x5C6678 (536 B). Closes the gap left by a
 * deleted wire: from the first free record (mode == 0) on, each record
 * takes the next one's contents. Vendor quirks: record 499 is never
 * tested or cleared, and an unused QString local is constructed.
 * Called by deleteObject, make_dlk_apart and the deal_* scans.
 * Notes 16 §86. */
void deal_dianxian_data()
{
    QString unused;
    int i;
    int* p = &DXR(0).mode;
    for (i = 0; i < 499; i++, p += 212) {
        if (*p == 0) {
            for (int j = i; j < 499; j++)
                DXR(j) = DXR(j + 1);
            break;
        }
    }
}

/* deal_fact_dcjdq_data — @0x5C5AF4 (456 B per dynsym) — **8gAE REAL**:
 * the **dcjdq ARRAY COMPACTION** handler — deleteObject's dcjdq-
 * deletion path calls it. THE MACHINE (the full re-derivation):
 * - THE SCAN: the walker v1 = fact_dcjdq+12; per record the flag =
 *   [rec+12]: flag != 0 → SKIP (s0++, a1 += 136, a0 += 136; s0 == 50 →
 *   the epilogue); flag == 0 → (v1 += 136 delay) s0 >= 49 → the
 *   epilogue; else THE COMPACTION LOOP at s2 = rec_s0 (the first
 *   inactive), s3 = rec_{s0+1}:
 *     **f(s2, s3) FIRST** (the 0x5C5B78 — call-THEN-copy — **THE ORDER
 *     ASYMMETRY vs heuhezi** (copy-then-call)); f = the +0 QString via
 *     QString::operator= (the 8ft resolution — **dcjdq's +0..+3 = the
 *     QString field**: NOT copied by the word loop + f's target);
 *     the copy rec_{j+1} → rec_j: **+4..+132 ← the next record's
 *     +4..+132** (the 33 words — the 19 ints +4/../+92 + the 7 doubles
 *     @+24/+32/+96/+104/+112/+120/+128 — transcribed as the WORD
 *     copies (bit-exact; the vendor's swc1 pairs));
 *     s2/s3 += 136; the counter: slti(s0,49) @0x5C5C44 (the 0/1 flag
 *     trick — the a2 = s0 save + the s0 = a2+1 delay restore) → the
 *     loop while counter < 49.
 *   THE NET: recs k..48 ← recs k+1..49; **rec_49 STALE (never
 *   cleared — the vendor quirk** — the old rec_49 duplicated; the same
 *   quirk as heuhezi's rec_99).
 * - THE CALLER: **deleteObject @0x547614-0x54763c**: a0 = &just_obj_no
 *   ([gp−26912] = [0x645DC0] = 0x7656F4 ✓); v0 = s3 + just_obj_no×136;
 *   jalr deal_fact_dcjdq_data; **the delay slot: [v0+12] = 0** (the
 *   flag-clear of the doomed record — THEN the compaction). */
/* 2026-12-18 (notes 16 §86): rewritten as the implicit record copy on a
 * copy view. The old word loops skipped the QString, so names went
 * stale when a record was deleted. */
void deal_fact_dcjdq_data()
{
    for (int i = 0; i < 50; i++) {
        if (DCJR(i).w12 == 0) {
            for (int j = i; j < 49; j++)
                DCJR(j) = DCJR(j + 1);
            break;
        }
    }
}

/* deal_fact_06_3abiao_data — @0x5C6890 (568 B) — 8gAF REAL: the meter
 * compaction (the flag @+32; the hole's +52 wire match; the words
 * 1/2/4..35 — word 3 excluded). THE MIRROR of deal_fact_3_15vbiao_data
 * (the vendor's duplicated code — the two meters' siblings). */
/* 2026-12-18 (notes 16 §86): rewritten as the implicit record copy on a
 * copy view. The old word loops skipped the QString, so names went
 * stale when a record was deleted. */
void deal_fact_06_3abiao_data()
{
    for (int i = 0; i < 199; i++) {
        if (F3A(i).w32 == 0) {
            for (int k = 0; k < 500; k++) {
                if (DXR(k).mode == 0)
                    break;
                if (DXR(k).w8 == F3A(i).w52) {
                    DXR(k).mode = 0;
                    deal_dianxian_data();
                    break;
                }
            }
            for (int j = i; j < 199; j++)
                F3A(j) = F3A(j + 1);
            return;
        }
    }
}

/* deal_fact_3_15vbiao_data — @0x5C6AC8 (568 B) — 8gAF REAL: the meter
 * compaction (the IDENTICAL shape — the vendor's duplicated code). */
/* 2026-12-18 (notes 16 §86): rewritten as the implicit record copy on a
 * copy view. The old word loops skipped the QString, so names went
 * stale when a record was deleted. */
void deal_fact_3_15vbiao_data()
{
    for (int i = 0; i < 199; i++) {
        if (F3V(i).w32 == 0) {
            for (int k = 0; k < 500; k++) {
                if (DXR(k).mode == 0)
                    break;
                if (DXR(k).w8 == F3V(i).w52) {
                    DXR(k).mode = 0;
                    deal_dianxian_data();
                    break;
                }
            }
            for (int j = i; j < 199; j++)
                F3V(j) = F3V(j + 1);
            return;
        }
    }
}

/* deal_fact_hdbzq_data — @0x5C6D00 (792 B) — 8gAF REAL: the hdbzq
 * compaction (the flag @+12, the 50/49 gates; the hole's **+108** wire
 * match → **THREE× deal_dianxian_data + mode clear — the vendor
 * quirk**; the words 1..4 + 6..55 — **word 5 (+20..+23) NOT copied** —
 * the vendor quirk; recs i..48 ← recs i+1..49, rec_49 STALE). */
/* 2026-12-18 (notes 16 §86): rewritten as the implicit record copy on a
 * copy view. The old word loops skipped the QString, so names went
 * stale when a record was deleted. */
void deal_fact_hdbzq_data()
{
    for (int i = 0; i < 50; i++) {
        if (((int*)fact_hdbzq)[i * 56 + 3] == 0) {
            for (int k = 0; k < 500; k++) {
                if (DXR(k).mode == 0)
                    break;
                if (DXR(k).w8 == HDBR(i).w108) {
                    DXR(k).mode = 0;
                    deal_dianxian_data();
                    DXR(k).mode = 0;
                    deal_dianxian_data();
                    DXR(k).mode = 0;
                    deal_dianxian_data();
                    break;
                }
            }
            for (int j = i; j < 49; j++)
                HDBR(j) = HDBR(j + 1);
            return;
        }
    }
}

/* deal_fact_ddszkg_data — @0x5C7018 (528 B) — 8gAF REAL: the ddszkg
 * compaction (the flag @+12, the 50/49 gates; the hole's **+36** wire
 * match → ONE× the call+clear; the words 1..25 — **no gaps** (the
 * entire record except the +0..+3 QString); recs i..48 ← recs i+1..49,
 * rec_49 STALE). */
/* 2026-12-18 (notes 16 §86): rewritten as the implicit record copy on a
 * copy view. The old word loops skipped the QString, so names went
 * stale when a record was deleted. */
void deal_fact_ddszkg_data()
{
    for (int i = 0; i < 50; i++) {
        if (((int*)fact_ddszkg)[i * 26 + 3] == 0) {
            for (int k = 0; k < 500; k++) {
                if (DXR(k).mode == 0)
                    break;
                if (DXR(k).w8 == DDSR(i).w36) {
                    DXR(k).mode = 0;
                    deal_dianxian_data();
                    break;
                }
            }
            for (int j = i; j < 49; j++)
                DDSR(j) = DDSR(j + 1);
            return;
        }
    }
}

/* deal_zhu_shi_s_data — @0x5C82A8 (700 B). Closes the gap left by a
 * deleted note: from the first free record on, each record takes the
 * next one's contents (record 99 is left as it was). Called by
 * deleteObject. Notes 16 §81. */
void deal_zhu_shi_s_data()
{
    for (int i = 0; i < 100; i++) {
        if (ZSS(i).flag == 0) {
            for (int j = i; j < 99; j++)
                ZSS(j) = ZSS(j + 1);
            break;
        }
    }
}
