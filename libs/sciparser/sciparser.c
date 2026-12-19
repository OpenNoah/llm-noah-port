/*
 * libsciparser.so reconstruction (NP1501, JZ4740, MIPS o32).
 *
 * Expression parser for the SciCal calculator:
 *   strtoin   text -> token list (numbers, operators, end marker tag 2)
 *   intopost  infix token list -> postfix token list (shunting yard)
 *   calpost   postfix evaluation (switch on the token code)
 * plus the number formatter CalcDouble2Str and the libm wrappers, which set _CalcErr.
 *
 * _CalcErr (signed char): 0 ok, -3 (0xfd) undefined or overflow, -7 (0xf9) not
 * parsed, -8 (0xf8) domain error.
 *
 * RE: marks behaviour recovered from Ghidra output and disassembly without a test
 * vector. Vendor quirks are kept and marked "RE: vendor".
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include "sciparser.h"

/* Globals of the calculator UI (exported, used by libscical). Types verified against
 * the vendor's symbol sizes (round 7); meanings per the vendor's use sites -- see
 * sciparser.h for the per-variable table. */
int iCalTm;
double fCalMNum;
int iShift;
int iCalOpIndex;
int iCalInv;
int iCalCurKey;
int iCalSort;
int iCalHyp;
int iCalState;
int iCalType;
char iCalMState;
double iResult;
int IsResult;
double fCalEquOpd;
char *pCalBufTmp;
unsigned char *pCalDspBuf;
char _CalcErr;

/* Display settings (not exported). Defaults from .data: disp mode 3, separator on. */
static unsigned char CalcTrigMode;     /* 0 deg, 1 rad, 2 grad */
static unsigned char CalcSignif;      /* significant digits, < 15 */
static unsigned char CalcDispMode = 3; /* 0 normal, 1 fixed, 2 sci, 3 eng */
static unsigned char CalcSepFlag = 1;  /* 0: apostrophe every three digits; 1: no grouping */

/* ---- token items and the operator stack ------------------------------- */

void push(CalcStack *s, CalcItem it)
{
    CalcNode *n = (CalcNode *)malloc(sizeof(CalcNode));
    CalcNode *t = s->tail;
    t->next = n;
    n->d = it;
    n->prev = t;
    n->next = NULL;
    s->tail = n;
}

void stackinit(CalcStack *s)
{
    CalcNode *n = (CalcNode *)malloc(sizeof(CalcNode));
    s->head = n;
    s->tail = n;
    n->d.val = 0.0;
    n->prev = NULL;
    n->next = NULL;
    n->d.type = 0;
}

/* Pops the front (FIFO). An empty list gives type -1, the other fields unset.
 * RE: vendor bug kept: when the popped node is the tail, the tail pointer is left
 * pointing at the freed node. */
CalcItem pop_front(CalcStack *s)
{
    CalcItem it;
    CalcNode *n = s->head->next;
    it.type = -1;
    if (n) {
        it = n->d;
        if (n == s->tail) {
            s->head->next = NULL;
        } else {
            s->head->next = n->next;
            s->head->next->prev = s->head;
        }
        free(n);
    }
    return it;
}

/* Pops the back (LIFO). An empty list gives type -1 and value 0. */
CalcItem pop(CalcStack *s)
{
    CalcItem it;
    CalcNode *n = s->tail;
    it.type = -1;
    it.val = 0.0;
    if (s->head->next) {
        it = n->d;
        s->tail = n->prev;
        s->tail->next = NULL;
        free(n);
    }
    return it;
}

/* RE: vendor. Frees the predecessor of each node after the head; the last node is not
 * freed, and free(NULL) is the final call. */
void stackdestroy(CalcStack *s)
{
    CalcNode *n;
    for (n = s->head->next; n; n = n->next)
        free(n->prev);
    free(NULL);
}

/* ---- trig / display settings ------------------------------------------ */

int CalcGetLastError(void)
{
    return (int)_CalcErr;
}

void CalcSetTrigMode(unsigned char m)
{
    if (m == 3) {
        switch (CalcTrigMode) {
        case 0:
            CalcTrigMode = 1;
            break;
        case 1:
            CalcTrigMode = 2;
            break;
        case 2:
            CalcTrigMode = 0;
            break;
        default:
            CalcTrigMode = 0;
            break;
        }
    } else if (CalcTrigMode < 3) {
        /* RE: vendor tests the current mode, not m */
        CalcTrigMode = m;
    }
}

unsigned char CalcGetTrigMode(void)
{
    return CalcTrigMode;
}

void CalcSetDispMode(unsigned char m)
{
    if (m == 4) {
        switch (CalcDispMode) {
        case 0:
            CalcDispMode = 1;
            break;
        case 1:
            CalcDispMode = 2;
            break;
        case 2:
            CalcDispMode = 3;
            break;
        case 3:
            CalcDispMode = 0;
            break;
        default:
            CalcDispMode = 0;
            break;
        }
    } else if (CalcDispMode < 4) {
        /* RE: vendor tests the current mode, not m */
        CalcDispMode = m;
    }
}

unsigned char CalcGetDispMode(void)
{
    return CalcDispMode;
}

void CalcSetSignif(unsigned char p)
{
    if (p < 0xf)
        CalcSignif = p;
}

unsigned char CalcGetSignif(void)
{
    return CalcSignif;
}

void CalcSetSep(unsigned char p)
{
    if (p)
        CalcSepFlag = 1;
    else
        CalcSepFlag = 0;
}

/* Converts an angle between the trig mode and radians. RE: static helper. */
static void CalcAngle(double *x, char inverse)
{
    if (!inverse) {
        if (CalcTrigMode == 0) { *x = *x * 0.017453292519943295; return; }
        if (CalcTrigMode == 2) { *x = *x * 0.015707963267948967; return; }
    } else {
        if (CalcTrigMode == 0) { *x = *x * 57.29577951308232; return; }
        if (CalcTrigMode == 2) { *x = *x * 63.66197723675813; return; }
    }
}

/* ---- arithmetic -------------------------------------------------------- */

double CalcPercent(double x)
{
    return x / 100.0;
}

int CalcParamOk(double a, double b)
{
    if (isnan(a) || isinf(a) || isnan(b))
        return 0;
    return !isinf(b);
}

double CalcNeg(double x)
{
    double r = 0.0;
    if (x == 0.0)
        return r;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -8;
        return r;
    }
    r = -x;
    _CalcErr = 0;
    return r;
}

double CalcInverse(double x)
{
    if (isnan(x) || isinf(x)) {
        _CalcErr = -8;
        return 0.0;
    }
    if (x == 0.0) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    x = 1.0 / x;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    return x;
}

double CalcCube(double x)
{
    _CalcErr = 0;
    x = x * x * x;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        x = 0.0;
    }
    return x;
}

/* RE: the constant at .rodata 0x7690 is 3.1415926535898 (not the true pi; 0x7710 is). */
double CalcDeg(double x)
{
    double r = 0.0;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    r = (x / 3.1415926535898) * 180.0;
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcSquare(double x)
{
    double r = 0.0;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    r = x * x;
    _CalcErr = 0;
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcMod(double a, double b)
{
    double r = 0.0;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -8;
        return r;
    }
    if (b == 0.0) {
        _CalcErr = -3;
        return r;
    }
    _CalcErr = 0;
    r = fmod(a, b);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        r = 0.0;
    }
    return r;
}

double CalcDivide(double a, double b)
{
    double r = 0.0;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -8;
        return r;
    }
    if (b == 0.0) {
        _CalcErr = -3;
        return r;
    }
    r = a / b;
    _CalcErr = 0;
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        r = 0.0;
    }
    return r;
}

double CalcMultiply(double a, double b)
{
    double r = 0.0;
    if (a == 0.0 || b == 0.0)
        return 0.0;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -8;
        return r;
    }
    r = a * b;
    _CalcErr = 0;
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        r = 0.0;
    }
    return r;
}

/* Sum rounded to 14 digits below the larger decimal exponent em of the operands:
 * p = 10^(em-14); |s| < p gives 0; when the sum's exponent is below em (a carry did not
 * raise it), s is scaled by 10^(14-em), rounded half away from zero and scaled back.
 * Otherwise (or p NaN/inf) the raw sum is returned, -3 and 0 if it is NaN/inf. Checked
 * against the vendor under qemu (tests/cases-num.txt): 1 + (-1e-15) = 1,
 * 1 + 1e-15 = 1.0000000000000011. The vendor reuses b for p and for the rounded value. */
double CalcPlus(double a, double b)
{
    int ea, eb, e, es;
    double t;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -8;
        return 0.0;
    }
    _CalcErr = 0;
    if (a == 0.0)
        return b;
    if (b == 0.0)
        return a;
    ea = (int)floor(log10(fabs(a)));
    eb = (int)floor(log10(fabs(b)));
    if (ea < eb)
        ea = eb;
    e = ea - 14;
    a = a + b;
    b = pow(10.0, (double)e);
    if (!isnan(b) && !isinf(b)) {
        if (fabs(a) < b)
            return 0.0;
        es = (int)floor(log10(fabs(a)));
        if (es - e < 14) {
            t = pow(10.0, (double)-e);
            if (isnan(t) || isinf(t))
                return a;
            t = a * t;
            if (isnan(t) || isinf(t))
                return a;
            if (a > 0.0)
                b = t + 0.5;
            else
                b = t - 0.5;
            if (isnan(b) || isinf(b))
                return a;
            modf(b, &b);
            return pow(10.0, (double)e) * b;
        }
    }
    if (isnan(a) || isinf(a)) {
        _CalcErr = -3;
        return 0.0;
    }
    return a;
}

double CalcMinus(double a, double b)
{
    if (b != 0.0)
        b = -b;
    return CalcPlus(a, b);
}

/* Round half away from zero: floor or ceil of |x| by the fraction, then the sign.
 * FIXED (round 2): the vendor keeps the sign (a negative x sets s0 and the result is
 * negated at the end, disassembly 0x1c10..0x1cf4; tested: CalcRound(-1.5) = -2). */
double CalcRound(double x)
{
    int neg = 0;
    double r;
    if (x < 0.0) {
        x = -x;
        neg = 1;
    }
    if (fmod(x, 1.0) >= 0.5)
        r = ceil(x);
    else
        r = floor(x);
    if (neg == 1)
        r = -r;
    return r;
}

double CalcExp(double x)
{
    double r;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = exp(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcExp10(double x)
{
    double r;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = pow(10.0, x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcExpY(double a, double b)
{
    double r;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = pow(a, b);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

/* a to the power 1/b (the root of order b of a). FIXED (round 2) from the disassembly of
 * the vendor CalcExp1Y (0x31e0): the base is the first argument and the order the second;
 * for a < 0 the vendor tests fmod(b, 2) == 0 (error -3), then returns -pow(-a, 1/b).
 * Checked against the vendor under qemu (cases-num.txt). */
double CalcExp1Y(double a, double b)
{
    if (b == 0.0 || (a == 0.0 && b <= 0.0)) {
        _CalcErr = -3;
        return 0.0;
    }
    if (a < 0.0 && fmod(b, 2.0) == 0.0) {
        _CalcErr = -3;
        return 0.0;
    }
    if (_CalcErr != 0)
        return 0.0;
    _CalcErr = 0;
    if (a < 0.0)
        return -pow(-a, 1.0 / b);
    return pow(a, 1.0 / b);
}

/* Factorial: integers below 21 by product, larger integers by Stirling's series
 * exp(1/12x - 1/360x^3 + 1/1260x^5 - 1/1680x^7) * (x/e)^x * sqrt(2*pi*x).
 * Negative or non-integer x: -8. */
double CalcFact(double x)
{
    double ip, r;
    int i, n;
    if (x == 0.0)
        return 1.0;
    if (x < 0.0) {
        _CalcErr = -8;
        return 0.0;
    }
    _CalcErr = 0;
    modf(x, &ip);
    if (x - ip != 0.0) {
        _CalcErr = -8;
        return 0.0;
    }
    if (ip < 21.0) {
        n = (int)ip;
        r = 1.0;
        for (i = 1; i <= n; i++)
            r = r * i;
        return r;
    }
    r = 1.0 / ip / 12.0;
    r = r + pow(ip, -3.0) / -360.0;
    r = r + pow(ip, -5.0) / 1260.0;
    r = r + pow(ip, -7.0) / -1680.0;
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    r = exp(r);
    r = r * pow(ip / 2.718281828459045, ip);
    r = r * pow(ip * 6.283185307179586, 0.5);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

/* Exported, unused, empty in the vendor (no return value is set). */
void factorial(void)
{
}

double CalcCbrt(double x)
{
    _CalcErr = 0;
    return cbrt(x);
}

double CalcHypot(double a, double b)
{
    double r = 0.0;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -3;
        return r;
    }
    _CalcErr = 0;
    r = hypot(a, b);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        r = 0.0;
    }
    return r;
}

double CalcLogY(double a, double b)
{
    _CalcErr = 0;
    return log(a) / log(b);
}

double CalcLog10(double x)
{
    double r = 0.0;
    if (_CalcErr == -3)
        return r;
    if (isnan(x) || isinf(x) || x <= 0.0) {
        _CalcErr = -3;
        return r;
    }
    _CalcErr = 0;
    r = log10(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        r = 0.0;
    }
    return r;
}

double CalcLog(double x)
{
    double r = 0.0;
    if (isnan(x) || isinf(x) || x <= 0.0) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    r = log(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        r = 0.0;
    }
    return r;
}

double CalcAtanh(double x)
{
    double r = 0.0;
    if (x <= -1.0 || x >= 1.0) {
        _CalcErr = -3;
        return r;
    }
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return r;
    }
    _CalcErr = 0;
    r = atanh(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        r = 0.0;
    }
    return r;
}

double CalcAcosh(double x)
{
    double r = 0.0;
    if (x < 1.0) {
        _CalcErr = -3;
        return r;
    }
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return r;
    }
    _CalcErr = 0;
    r = acosh(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        r = 0.0;
    }
    return r;
}

double CalcAsinh(double x)
{
    double r;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = asinh(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcTanh(double x)
{
    double r;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = tanh(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcCosh(double x)
{
    double r;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = cosh(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcSinh(double x)
{
    double r;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = sinh(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcAtan(double x)
{
    double r = 0.0;
    if (isnan(x) || isinf(x)) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    x = atan(x);
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    CalcAngle(&x, 1);
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    return x;
}

double CalcAcos(double x)
{
    double r = 0.0;
    if (x < -1.0 || x > 1.0) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    x = acos(x);
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    CalcAngle(&x, 1);
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    return x;
}

double CalcAsin(double x)
{
    double r = 0.0;
    if (x < -1.0 || x > 1.0) {
        _CalcErr = -3;
        return r;
    }
    _CalcErr = 0;
    x = asin(x);
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    CalcAngle(&x, 1);
    if (isnan(x) || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    return x;
}

/* RE: the decompile lost the modf results that drive the pole checks; the pole checks
 * are kept as in the decompile (distance to pi/2 and to multiples of pi, 1e-14). */
double CalcTan(double x)
{
    double r = 0.0, ip, frac;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    CalcAngle(&x, 0);
    frac = modf(fabs(x - 1.5707963267948966) / 3.141592653589793, &ip);
    if (frac < 1e-14) {
        _CalcErr = -3;
        return r;
    }
    frac = modf(fabs(x) / 3.141592653589793, &ip);
    if (frac < 1e-14)
        return 0.0;
    r = tan(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

/* FIXED (round 2): the vendor returns 0 at the poles x = pi/2 + k*pi (modf of
 * |x - pi/2|/pi below 1e-14, no error code); the test was missing here. Disassembly
 * 0x4d08..0x4e74; tested at 90 degrees (cases-num.txt). */
double CalcCos(double x)
{
    double r = 0.0, ip, frac;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    CalcAngle(&x, 0);
    frac = modf(fabs(x - 1.5707963267948966) / 3.141592653589793, &ip);
    if (frac < 1e-14)
        return 0.0;
    r = cos(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

/* FIXED (round 2): zero at the multiples of pi (modf of |x|/pi below 1e-14), as the
 * vendor (disassembly 0x4e78..0x4fd4). */
double CalcSin(double x)
{
    double r = 0.0, ip, frac;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    CalcAngle(&x, 0);
    frac = modf(fabs(x) / 3.141592653589793, &ip);
    if (frac < 1e-14)
        return 0.0;
    r = sin(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcSqrt(double x)
{
    double r = 0.0;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    if (x < 0.0) {
        _CalcErr = -3;
        return r;
    }
    _CalcErr = 0;
    r = sqrt(x);
    if (isnan(r) || isinf(r)) {
        _CalcErr = -3;
        r = 0.0;
    }
    return r;
}

/* ---- number formatting ------------------------------------------------- */

/* Decimal number to text, by the display settings: CalcDispMode 0 normal, 1 fixed
 * (CalcSignif decimals), 2 scientific, 3 engineering; CalcSepFlag 0 inserts an apostrophe
 * every three digits (both sides of the point, and as the '+' of a positive exponent);
 * CalcSignif 0 means 14 significant digits and no zero padding. Normal and fixed mode
 * switch to scientific when the integer part has sig digits or more, and normal mode
 * also for small numbers (more than 4 leading zeros after the point, or below 1e-6).
 * Checked against the vendor machine code under qemu-mipsel (tests/fmt-diff.sh: 275968
 * cases, 0 mismatches).
 * o32 hard-float passes x in $f12 and the double also takes the first two integer slots,
 * so out arrives in $a2. */
void CalcDouble2Str(double x, unsigned char *out)
{
    unsigned char mode = CalcDispMode;
    double a, r, h, v, ip;
    int e, n, sig, nd, eneg, lead, ex, exneg, pos, ndig, fidx, i;
    unsigned char dig[16];

    _CalcErr = 0;
    if (isnan(x)) {
        out[0] = 'N';
        out[1] = 'a';
        out[2] = 'N';
        out[3] = '\0';
        return;
    }
    if (isinf(x)) {
        out[0] = 'I';
        out[1] = 'n';
        out[2] = 'f';
        out[3] = '\0';
        return;
    }
    if (x == 0.0) {
        out[0] = '0';
        out[1] = '\0';
        return;
    }
    /* mantissa in [1, 10): one division (or multiplication) by 10 per step */
    a = fabs(x);
    e = (int)floor(log10(a));
    for (n = abs(e); n != 0; n--) {
        if (e > 0)
            a = a / 10.0;
        else
            a = a * 10.0;
    }
    sig = CalcSignif;
    if (CalcDispMode == 1)
        sig = sig + e + 1;
    if (sig < 1 || sig > 14)
        sig = 14;
    /* rounding: add 5 at the digit after the last one; r is the weight of the last digit */
    r = 10.0;
    h = 5.0;
    for (i = sig; i > 0; i--) {
        h = h / 10.0;
        r = r / 10.0;
    }
    v = h + a;
    if (v >= 10.0) {
        v = v / 10.0;
        e++;
    }
    eneg = e < 0;
    /* the digits, while they are significant */
    nd = 0;
    while (nd < sig && r < v) {
        v = modf(v, &ip);
        dig[nd] = (int)ip + '0';
        dig[nd + 1] = '\0';
        nd++;
        v = v * 10.0;
        r = r * 10.0;
    }

    /* layout: lead = position of the last integer digit, ex = exponent shown */
    if (mode < 2) {
        if (!eneg) {
            if (e >= sig)
                mode = 2;
        } else if (mode == 0) {
            if (nd - e - sig >= 5 || e < -6)
                mode = 2;
        }
    }
    if (mode < 2) {
        lead = e;
        ex = 0;
    } else {
        if (mode == 3) {
            lead = (e < 0 ? -e : e) % 3;
            if (eneg && lead != 0)
                lead = 3 - lead;
        } else {
            lead = 0;
        }
        ex = e - lead;
    }
    exneg = ex < 0;

    pos = 0;
    if (x < 0.0)
        out[pos++] = '-';
    if (lead < 0) {
        /* "0." and -lead-1 zeros */
        out[pos++] = '0';
        out[pos++] = '.';
        fidx = 1;
        for (i = -1; i > lead; i--) {
            out[pos++] = '0';
            if (CalcSepFlag == 0 && fidx % 3 == 0)
                out[pos++] = '\'';
            if (mode == 1 && fidx >= (CalcSignif ? CalcSignif : 14)) {
                out[pos] = '\0';
                return;
            }
            fidx++;
        }
        ndig = 0;
    } else {
        /* integer digits (zeros past the last digit) */
        for (i = 0, n = lead;; i++, n--) {
            out[pos++] = i < nd ? dig[i] : '0';
            if (CalcSepFlag == 0 && n != 0 && n % 3 == 0)
                out[pos++] = '\'';
            if (n == 0)
                break;
        }
        ndig = lead + 1;
        fidx = 1;
        if (ndig < nd || (ndig < sig && (mode == 1 || (CalcSignif != 0 && CalcDispMode != 0))))
            out[pos++] = '.';
    }
    /* fraction digits */
    for (; ndig < nd; ndig++, fidx++) {
        out[pos++] = dig[ndig];
        if (CalcSepFlag == 0 && fidx % 3 == 0)
            out[pos++] = '\'';
    }
    /* zero padding to sig digits (fixed mode, or a set precision outside normal mode) */
    if (mode == 1 || (CalcSignif != 0 && CalcDispMode != 0)) {
        for (; ndig < sig; ndig++, fidx++) {
            out[pos++] = '0';
            if (CalcSepFlag == 0 && fidx % 3 == 0)
                out[pos++] = '\'';
        }
    }
    if (ex != 0 || mode == 3 || mode == 2) {
        out[pos++] = 'E';
        if (exneg) {
            out[pos++] = '-';
            ex = -ex;
        } else if (CalcSepFlag == 0) {
            out[pos++] = '\'';
        }
        if (ex >= 100) {
            out[pos++] = ex / 100 + '0';
            ex = ex % 100;
        }
        out[pos++] = ex / 10 + '0';
        out[pos++] = ex % 10 + '0';
    }
    out[pos] = '\0';
    if (out[0] == '0' && out[1] == 'E') {
        out[1] = '.';
        out[2] = '\0';
    }
}

/* Decimal text to double: a switch on each character (vendor jump table, ' '..'e').
 *   - states: 0 start, 1 integer part (after a sign or a digit), 2 fraction (after '.'
 *     or ','), 3 after 'e' / 'E' / '/', 4 exponent (after its sign or a digit).
 *   - ' ' and '\'' (the digit-group separator) are skipped everywhere.
 *   - '+' / '-' only in state 0 or 3 (else -4); '.' / ',' only in state 0 or 1 (else
 *     -5); 'e', 'E' and '/' only in state 1 or 2 (else -6); any other character -7.
 *   - the value is accumulated as the vendor does, not with strtod: integer digits by
 *     Horner (v = 10 v + d), the k-th fraction digit as d divided by 10 k times and
 *     added, the sign (only for a nonzero value), then the exponent applied as repeated
 *     multiplication (or division). Results differ from strtod by a few ulps for about a
 *     third of random decimals; the vendor's values are kept.
 *   - a NaN or infinite result gives -3 and 0. Empty text gives 0 with no error.
 * RE: vendor quirks reproduced: the exponent is accumulated without an overflow check,
 * and the exponent loop counter is an unsigned short, so an exponent of 65536 or more
 * never ends (k wraps before reaching it). */
double CalcStr2Double(const char *s)
{
    double v = 0.0, d;
    int neg = 0, eneg = 0;
    unsigned char state = 0;
    int ex = 0;
    unsigned short nfrac = 0;
    unsigned short len, i, k;
    len = strlen(s);
    _CalcErr = 0;
    for (i = 0; i < len; i++) {
        unsigned char c = s[i];
        switch (c) {
        case ' ':
        case '\'':
            break;
        case '+':
            if (state == 0 || state == 3) {
                state++;
            } else {
                _CalcErr = -4;
                return 0.0;
            }
            break;
        case '-':
            if (state == 0) {
                neg = 1;
            } else if (state == 3) {
                eneg = 1;
            } else {
                _CalcErr = -4;
                return 0.0;
            }
            state++;
            break;
        case '.':
        case ',':
            if (state < 2) {
                state = 2;
            } else {
                _CalcErr = -5;
                return 0.0;
            }
            break;
        case 'e':
        case 'E':
        case '/':
            if (state == 1 || state == 2) {
                state = 3;
            } else {
                _CalcErr = -6;
                return 0.0;
            }
            break;
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            if (state == 0 || state == 3)
                state++;
            if (state == 2) {
                nfrac++;
                d = c - '0';
                for (k = 0; k < nfrac; k++)
                    d = d / 10.0;
                v = v + d;
            } else if (state == 4) {
                ex = ex * 10 + c - '0';
            } else if (state == 1) {
                v = v * 10.0 + (c - '0');
            }
            break;
        default:
            _CalcErr = -7;
            return 0.0;
        }
    }
    if (neg && v != 0.0)
        v = -v;
    for (k = 0; k < ex; k++) {
        if (eneg)
            v = v / 10.0;
        else
            v = v * 10.0;
    }
    if (isnan(v) || isinf(v)) {
        _CalcErr = -3;
        return 0.0;
    }
    return v;
}

/* ---- string tokens ----------------------------------------------------- */

/* SciConverSort: copies the expression into out, replacing the GBK pi (0xa6 0xd0) by
 * its digits and "e" (not before x or g) by the digits of e. The decompile shows the
 * replacement strings at .rodata 0x7724 and 0x773c (22 characters each). */
void SciConverSort(char *in, char *out)
{
    unsigned char *p = (unsigned char *)in;
    unsigned char *q;
    char *o = out;
    unsigned char c;
    while ((c = *p) != '\0') {
        if ((c >= 'A' && c <= 'F') || (c >= '0' && c <= '9')) {
            q = p + 1;
            while ((*q >= 'A' && *q <= 'F') || (*q >= '0' && *q <= '9'))
                q++;
            c = *q;
            *q = '\0';
            strcpy(o, (char *)p);
            p = q;
            o += strlen(o);
            *q = c;
        } else if (memcmp(p, "\xa6\xd0", 2) == 0) {
            p += 2;
            strcpy(o, "3.14159265358979323846");
            o += 22;
        } else if (c == 'e') {
            p++;
            if (*p == 'x' || *p == 'g') {
                *o++ = c;
            } else {
                strcpy(o, "2.71828182845904523535");
                o += 22;
            }
        } else {
            p++;
            *o++ = c;
        }
    }
    *o = '\0';
    strcpy(in, out);
}

/* Operator names (RE: .rodata at 0x7750..0x7830; codes from calpost). */
/* Reads one token at s; *consumed is advanced by its length. Returns the token code
 * (0 when no name matches before the end of the text).
 * Vendor 0x51a4, reproduced literally: the 5-letter names, then the 4-letter names,
 * then the token grows one character at a time (strncpy into a 100-byte malloc'd
 * buffer, *consumed advanced each step) and is compared with each name in this
 * order. The first exact match is the shortest name that is a prefix of s. The buffer
 * is never freed (a vendor leak of 100 bytes per call, reproduced). The short
 * strcmp() calls are expanded inline by glibc's string2.h, as in the vendor. */
int strtoop(unsigned char *s, unsigned char **consumed)
{
    char *buf = (char *)malloc(100);
    int len, i, n = 0, op = 0;
    memset(buf, 0, 100);
    len = strlen(s);
    if (len >= 5) {
        if (memcmp(s, "acosh", 5) == 0) { op = 8; n = 5; }
        else if (memcmp(s, "asinh", 5) == 0) { op = 12; n = 5; }
        else if (memcmp(s, "atanh", 5) == 0) { op = 16; n = 5; }
        else if (memcmp(s, "round", 5) == 0) { op = 40; n = 5; }
    }
    if (op == 0 && len >= 4) {
        if (memcmp(s, "cosh", 4) == 0) { op = 10; n = 4; }
        else if (memcmp(s, "sinh", 4) == 0) { op = 14; n = 4; }
        else if (memcmp(s, "tanh", 4) == 0) { op = 18; n = 4; }
    }
    if (op != 0) {
        *consumed += n;
        return op;
    }
    for (i = 0; s[i]; ) {
        i++;
        strncpy(buf, s, i);
        (*consumed)++;
        if (!strcmp(buf, "-")) return 4;
        if (!strcmp(buf, "+")) return 3;
        if (!strcmp(buf, "(")) return 1;
        if (!strcmp(buf, ")")) return 2;
        if (!strcmp(buf, "*")) return 5;
        if (!strcmp(buf, "x")) return 5;
        if (!strcmp(buf, "/")) return 6;
        if (!strcmp(buf, "acos")) return 7;
        if (!strcmp(buf, "cos")) return 9;
        if (!strcmp(buf, "asin")) return 11;
        if (!strcmp(buf, "sin")) return 13;
        if (!strcmp(buf, "atan")) return 15;
        if (!strcmp(buf, "tan")) return 17;
        if (!strcmp(buf, "exp")) return 20;
        if (!strcmp(buf, "abs")) return 21;
        if (!strcmp(buf, "mod")) return 22;
        if (!strcmp(buf, "ceil")) return 27;
        if (!strcmp(buf, "floor")) return 28;
        if (!strcmp(buf, "ln")) return 30;
        if (!strcmp(buf, "log")) return 31;
        if (!strcmp(buf, "sqrt")) return 32;
        if (!strcmp(buf, "inv")) return 33;
        if (!strcmp(buf, "^")) return 34;
        if (!strcmp(buf, "neg")) return 35;
        if (!strcmp(buf, "!")) return 29;
        if (!strcmp(buf, "int")) return 37;
        if (!strcmp(buf, "\xa1\xcc")) return 36;
        if (!strcmp(buf, "%")) return 39;
        if (!strcmp(buf, "or")) return 23;
        if (!strcmp(buf, "and")) return 24;
        if (!strcmp(buf, "xor")) return 25;
        if (!strcmp(buf, "not")) return 38;
        if (!strcmp(buf, "lsh")) return 26;
        if (!strcmp(buf, "deg")) return 19;
    }
    return 0;
}

/* Text to token list: a '(' item, the tokens, then the end item (type 2). A lone "-"
 * gives an empty list (no '(' and no end item). A '-' after a digit, ')' or '!' is the
 * operator; elsewhere strtod reads it as the sign of a number. */
CalcStack strtoin(unsigned char *s)
{
    CalcItem it;
    CalcStack st;
    unsigned char *p = s;
    stackinit(&st);
    if (*p == '-' && p[1] == '\0')
        return st;
    it.val = 0.0;
    it.type = 1;
    push(&st, it);
    if (*p == '-') {
        it.val = strtod((char *)p, (char **)&p);
        it.type = 0;
        push(&st, it);
    }
    while (*p != '\0') {
        while (*p == ' ')
            p++;
        if (*p == '-') {
            /* RE: vendor reads p[-1] without a bounds check (the byte before the text
             * when the text starts with "--") */
            if (isdigit(p[-1]) || p[-1] == ')' || p[-1] == '!') {
                it.type = strtoop(p, &p);
                it.val = 0.0;
            } else {
                it.val = strtod((char *)p, (char **)&p);
                it.type = 0;
            }
        } else if (isdigit(*p) || *p == '.') {
            it.val = strtod((char *)p, (char **)&p);
            it.type = 0;
        } else {
            it.type = strtoop(p, &p);
            it.val = 0.0;
        }
        push(&st, it);
    }
    it.val = 0.0;
    it.type = 2;
    push(&st, it);
    return st;
}

/* Infix to postfix (shunting yard). An operator pops the operators of higher or equal
 * code down to a '(' (the right-associative '^', 34, does not pop another '^'); ')' and
 * the end item pop down to the matching '('. strtoin's leading '(' is what stops the
 * final flush.
 * RE: vendor defect reproduced: the ')' loop has no empty-stack check. On an unmatched
 * ')' it pops the leading '(' too, and the next ')' or the end item then pops an empty
 * stack (type -1) forever, pushing each item onto the output list until malloc fails;
 * push does not check malloc and writes through NULL (qemu -strace on "1+2)": ENOMEM,
 * then SIGSEGV at address 0). */
CalcStack intopost(CalcStack *in)
{
    CalcStack post, ops;
    CalcItem top;
    CalcNode *p;
    stackinit(&post);
    stackinit(&ops);
    for (p = in->head->next; p; p = p->next) {
        if (p->d.type == 2) {
            /* RE: vendor: no empty-stack check here (see above) */
            top = pop(&ops);
            while (top.type != 1) {
                push(&post, top);
                top = pop(&ops);
            }
        } else if (p->d.type == 1) {
            push(&ops, p->d);
        } else if (p->d.type == 0) {
            push(&post, p->d);
        } else {
            top = pop(&ops);
            while (top.type != -1) {
                if (p->d.type - top.type > 0 || top.type == 1 ||
                    (p->d.type == 34 && top.type == 34)) {
                    push(&ops, top);
                    break;
                }
                push(&post, top);
                top = pop(&ops);
            }
            push(&ops, p->d);
        }
    }
    stackdestroy(&ops);
    return post;
}

/* Postfix evaluation: numbers are pushed; an operator pops its operands (the top
 * first) and pushes the result. Stops after the first item that leaves _CalcErr < 0;
 * returns the value popped from the top of the result stack (0 when it is empty).
 * The bitwise operators (or, and, xor, lsh, not) convert with plain (int) casts
 * (truncation); lsh shifts the top operand: "x lsh y" is (int)y << (int)x. */
double calpost(CalcStack *s)
{
    CalcStack st;
    CalcItem it;
    double x;
    _CalcErr = 0;
    stackinit(&st);
    while (s->head->next != NULL) {
        it = pop_front(s);
        if (it.type == 3) {
            it.type = 0;
            x = pop(&st).val;
            it.val = CalcPlus(x, pop(&st).val);
        } else if (it.type == 4) {
            it.type = 0;
            x = pop(&st).val;
            it.val = CalcMinus(pop(&st).val, x);
        } else if (it.type == 6) {
            it.type = 0;
            x = pop(&st).val;
            it.val = CalcDivide(pop(&st).val, x);
        } else if (it.type == 5) {
            it.type = 0;
            x = pop(&st).val;
            it.val = CalcMultiply(x, pop(&st).val);
        } else if (it.type == 7) {
            it.type = 0;
            it.val = CalcAcos(pop(&st).val);
        } else if (it.type == 8) {
            it.type = 0;
            it.val = CalcAcosh(pop(&st).val);
        } else if (it.type == 9) {
            it.type = 0;
            it.val = CalcCos(pop(&st).val);
        } else if (it.type == 10) {
            it.type = 0;
            it.val = CalcCosh(pop(&st).val);
        } else if (it.type == 11) {
            it.type = 0;
            it.val = CalcAsin(pop(&st).val);
        } else if (it.type == 12) {
            it.type = 0;
            it.val = CalcAsinh(pop(&st).val);
        } else if (it.type == 13) {
            it.type = 0;
            it.val = CalcSin(pop(&st).val);
        } else if (it.type == 14) {
            it.type = 0;
            it.val = CalcSinh(pop(&st).val);
        } else if (it.type == 15) {
            it.type = 0;
            it.val = CalcAtan(pop(&st).val);
        } else if (it.type == 16) {
            it.type = 0;
            it.val = CalcAtanh(pop(&st).val);
        } else if (it.type == 17) {
            it.type = 0;
            it.val = CalcTan(pop(&st).val);
        } else if (it.type == 18) {
            it.type = 0;
            it.val = CalcTanh(pop(&st).val);
        } else if (it.type == 20) {
            it.type = 0;
            it.val = CalcExp(pop(&st).val);
        } else if (it.type == 21) {
            it.type = 0;
            it.val = fabs(pop(&st).val);
        } else if (it.type == 22) {
            it.type = 0;
            x = pop(&st).val;
            it.val = CalcMod(pop(&st).val, x);
        } else if (it.type == 27) {
            it.type = 0;
            it.val = ceil(pop(&st).val);
        } else if (it.type == 28) {
            it.type = 0;
            it.val = floor(pop(&st).val);
        } else if (it.type == 29) {
            it.type = 0;
            it.val = CalcFact(pop(&st).val);
        } else if (it.type == 30) {
            /* ln as log10(x) / log10(e) */
            it.type = 0;
            it.val = CalcLog10(pop(&st).val) / CalcLog10(2.718281828459045);
        } else if (it.type == 31) {
            it.type = 0;
            it.val = CalcLog10(pop(&st).val);
        } else if (it.type == 32) {
            it.type = 0;
            it.val = CalcSqrt(pop(&st).val);
        } else if (it.type == 33) {
            it.type = 0;
            it.val = CalcInverse(pop(&st).val);
        } else if (it.type == 34) {
            it.type = 0;
            x = pop(&st).val;
            it.val = CalcExpY(pop(&st).val, x);
        } else if (it.type == 35) {
            it.type = 0;
            it.val = CalcNeg(pop(&st).val);
        } else if (it.type == 37) {
            it.type = 0;
            modf(pop(&st).val, &it.val);
        } else if (it.type == 36) {
            it.type = 0;
            x = pop(&st).val;
            it.val = CalcExp1Y(x, pop(&st).val);
        } else if (it.type == 40) {
            it.type = 0;
            it.val = CalcRound(pop(&st).val);
        } else if (it.type == 39) {
            it.type = 0;
            it.val = CalcDivide(pop(&st).val, 100.0);
        } else if (it.type == 23) {
            it.type = 0;
            x = pop(&st).val;
            it.val = (int)x | (int)pop(&st).val;
        } else if (it.type == 24) {
            it.type = 0;
            x = pop(&st).val;
            it.val = (int)x & (int)pop(&st).val;
        } else if (it.type == 25) {
            it.type = 0;
            x = pop(&st).val;
            it.val = (int)x ^ (int)pop(&st).val;
        } else if (it.type == 38) {
            it.type = 0;
            it.val = ~(int)pop(&st).val;
        } else if (it.type == 26) {
            it.type = 0;
            x = pop(&st).val;
            it.val = (int)x << (int)pop(&st).val;
        } else if (it.type == 19) {
            it.type = 0;
            it.val = CalcDeg(pop(&st).val);
        }
        push(&st, it);
        if (_CalcErr < 0)
            break;
    }
    it = pop(&st);
    stackdestroy(&st);
    return it.val;
}

double CalcParser(const char *s)
{
    CalcStack in, post;
    double r;
    in = strtoin((unsigned char *)s);
    post = intopost(&in);
    r = calpost(&post);
    stackdestroy(&in);
    stackdestroy(&post);
    return r;
}

double FormulationCalcParser(const char *s)
{
    CalcStack in, post;
    double r;
    pCalDspBuf = malloc(0x400);
    pCalBufTmp = malloc(0x400);
    SciConverSort((char *)s, pCalBufTmp);
    in = strtoin((unsigned char *)s);
    post = intopost(&in);
    r = calpost(&post);
    stackdestroy(&in);
    stackdestroy(&post);
    free(pCalDspBuf);
    free(pCalBufTmp);
    return r;
}
