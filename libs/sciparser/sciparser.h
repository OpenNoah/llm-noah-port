/*
 * libsciparser.so: SciCal expression parser and number formatter (NP1501).
 *
 * Exported globals are used by libscical.so (NEEDED libsciparser.so, unversioned).
 * Names and types follow the vendor's use from libscical; "RE:" marks a guess.
 */
#ifndef SCIPARSER_H
#define SCIPARSER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Calculator state shared with the UI (libscical). Types verified against the vendor's
 * exported symbol sizes (round 7: 4-byte int, 8-byte double, 1-byte char as declared
 * here; _CalcErr lives in .bss, the rest in .sbss -- a linker alignment detail, both
 * zero-started). Meanings follow the vendor's own use sites: the C-level state machine
 * (difftest-verified against the vendor) and the nk2scical decompiles. */
extern int iCalTm;       /* angle mode: 0 deg, 1 rad, 2 grad (3 = menu-only value);
                          * copied into the parser's CalcTrigMode by libscical's
                          * scical_set_TrigMode -> CalcSetTrigMode (clamped to 0..2). */
extern double fCalMNum;   /* the memory register's value (MC clears it; M+/M- update it). */
extern int iShift;        /* shift state: -1 off, +1 armed; CalKeyTransC toggles it on
                           * key 0x10 and every other key clears it. */
extern int iCalOpIndex;   /* index of the pending operator in sCalOp (CalEqual/CalDOpr). */
extern int iCalInv;       /* trig inverse flag: -1 normal, +1 inverse, 0 = trig no-op
                           * reset (the trig family resets both flags to -1 after use). */
extern int iCalCurKey;    /* the key code the last CalButton action handled. */
extern int iCalSort;      /* number base: 1 decimal, 0 hex, 2 octal, 3 binary (also
                           * gates digit entry and some key translations). */
extern int iCalHyp;       /* hyperbolic flag: -1 plain, +1 hyperbolic, 0 = no-op reset. */
extern int iCalState;     /* display edit state: 0 = editing the display buffer,
                           * 1 = an operator is pending (CalEqual/CalDOpr). */
extern int iCalType;      /* 0 normal mode, 1 formula mode (keys go to FormulaButton). */
extern char iCalMState;   /* memory flag: 1 after M+/M-, 0 after MC. */
extern double iResult;    /* the last CalcParser/FormulationCalcParser result. */
extern int IsResult;      /* 1 while the display shows a result (cleared on digit entry
                           * and binary-operator keys). */
extern double fCalEquOpd; /* left operand kept for a repeated '=' (CalEqual swaps it
                           * back into the operator slot when tagA == 0x2e). */
extern char *pCalBufTmp;  /* 0x400-byte scratch buffer (allocated by FormulationCalcParser). */
/* 0x400-byte display buffer (the calculator's live display). The vendor C code treats it
 * as unsigned char (lbu loads in libscical's C functions); the C++ side uses char. */
#ifdef __cplusplus
extern char *pCalDspBuf;
#else
extern unsigned char *pCalDspBuf;
#endif
extern char _CalcErr;     /* last error code: 0 ok, -3 undefined/overflow, -4..-6 syntax,
                           * -7 not parsed, -8 domain error. */

/* Token item (16 bytes, passed and returned by value): type 0 number (val), 1 '(',
 * 2 ')' or the end marker, 3.. operator codes (see strtoop); pop gives type -1 on an
 * empty stack. aux is copied with the item but never set or read by the vendor code
 * that builds items (left uninitialised). */
typedef struct CalcItem {
    char type;
    int aux;
    double val;
} CalcItem;

/* List node: the item, then the links. A list starts with a sentinel node. */
typedef struct CalcNode {
    CalcItem d;
    struct CalcNode *prev;
    struct CalcNode *next;
} CalcNode;

typedef struct CalcStack {
    CalcNode *head;
    CalcNode *tail;
} CalcStack;

void push(CalcStack *s, CalcItem it);
CalcItem pop(CalcStack *s);
CalcItem pop_front(CalcStack *s);
void stackinit(CalcStack *s);
void stackdestroy(CalcStack *s);
int strtoop(unsigned char *s, unsigned char **consumed);
CalcStack strtoin(unsigned char *s);
double calpost(CalcStack *s);
CalcStack intopost(CalcStack *in);
double CalcParser(const char *s);
double FormulationCalcParser(const char *s);
void SciConverSort(char *in, char *out);
int CalcGetLastError(void);

void CalcSetTrigMode(unsigned char m);
unsigned char CalcGetTrigMode(void);
void CalcSetDispMode(unsigned char m);
unsigned char CalcGetDispMode(void);
void CalcSetSignif(unsigned char p);
unsigned char CalcGetSignif(void);
void CalcSetSep(unsigned char p);
/* o32 hard-float: x is in $f12 and occupies the first two integer slots, so out is $a2. */
void CalcDouble2Str(double x, unsigned char *out);
double CalcStr2Double(const char *s);

double CalcPercent(double x);
double CalcRound(double x);
double CalcNeg(double x);
double CalcInverse(double x);
double CalcCube(double x);
int CalcParamOk(double a, double b);
double CalcDeg(double x);
double CalcSquare(double x);
double CalcMod(double a, double b);
double CalcDivide(double a, double b);
double CalcMultiply(double a, double b);
double CalcPlus(double a, double b);
double CalcMinus(double a, double b);
double CalcLog10(double x);
double CalcLog(double x);
double CalcLogY(double a, double b);
double CalcExp(double x);
double CalcExp10(double x);
double CalcExpY(double a, double b);
double CalcExp1Y(double a, double b);
double CalcFact(double x);
void factorial(void);
double CalcCbrt(double x);
double CalcHypot(double a, double b);
double CalcAtanh(double x);
double CalcAcosh(double x);
double CalcAsinh(double x);
double CalcTanh(double x);
double CalcCosh(double x);
double CalcSinh(double x);
double CalcAtan(double x);
double CalcAcos(double x);
double CalcAsin(double x);
double CalcTan(double x);
double CalcCos(double x);
double CalcSin(double x);
double CalcSqrt(double x);

#ifdef __cplusplus
}
#endif

#endif
