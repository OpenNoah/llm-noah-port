/*
 * libscical.so: the pure C-level SciCal logic (no Qt): number conversion for the bases, the
 * display buffer, the parser state, the key translation tables, the token classifier, the
 * operator and button handlers (FormulaButton, CalButton, CalEqual, CalDOpr, CalSOpr).
 *
 * Reconstructed from the vendor disassembly (mipsel-linux-objdump); the jump-table targets are
 * decoded from the binary. This file is plain C so that the logic can be built and tested for
 * MIPS without the Qt stack (see the test notes). RE: marked where the reconstruction is
 * approximate.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "scical_c.h"

/* ---- data (vendor .data/.bss; the formula table is the vendor's token table) ---- */
#include "scical_formula.inc"

struct CalOpCur sCalOp[5];          /* operator stack: 5 x 16 bytes (RE: depth) */
struct CalOpCur sCalCurOp;
char *tempBuffer;
char *pCalHelpData;

/* ---- number formatting for the bases 2, 8 and 16 (vendor CalcDouble2Str2/8/16) ----
 * Each step: x = integer part of x (modf in place); digit = (int)fmod(x, base); x *= 1/base.
 * The loop stops when x < 1.0 (also for NaN, which so gives "0"). 15 or more digits, or a
 * 32nd digit, is an error (CalcErr = -3, empty output). (int) truncates (the vendor sets
 * round-toward-zero around cvt.w.d, as gcc does for a C cast.) */
void CalcDouble2Str2(double x, char *out)
{
    char buf[40];       /* vendor frame: 33..40 bytes (Str8/16 use 32) */
    int n = 0;
    int i, k;
    double v = x;

    x = fabs(x);
    while (x >= 1.0) {
        modf(x, &x);
        buf[n] = (int)fmod(x, 2.0) + '0';
        x = x * 0.5;
        if (++n >= 32)
            break;
    }
    if (n >= 15) {
        _CalcErr = -3;
        out[0] = 0;
        return;
    }
    if (n == 0) {
        out[0] = '0';
        out[1] = 0;
        return;
    }
    k = 0;
    if (v < 0.0)
        out[k++] = '-';
    for (i = n - 1; i >= 0; i--)
        out[k++] = buf[i];
    out[k] = 0;
}

void CalcDouble2Str8(double x, char *out)
{
    char buf[32];
    int n = 0;
    int i, k;
    double v = x;

    x = fabs(x);
    while (x >= 1.0) {
        modf(x, &x);
        buf[n] = (int)fmod(x, 8.0) + '0';
        x = x * 0.125;
        if (++n >= 32)
            break;
    }
    if (n >= 15) {
        _CalcErr = -3;
        out[0] = 0;
        return;
    }
    if (n == 0) {
        out[0] = '0';
        out[1] = 0;
        return;
    }
    k = 0;
    if (v < 0.0)
        out[k++] = '-';
    for (i = n - 1; i >= 0; i--)
        out[k++] = buf[i];
    out[k] = 0;
}

void CalcDouble2Str16(double x, char *out)
{
    char buf[32];
    int n = 0;
    int i, k;
    double v = x;
    double r;

    x = fabs(x);
    while (x >= 1.0) {
        modf(x, &x);
        r = fmod(x, 16.0);
        if (r < 10.0)
            buf[n] = (int)r + '0';
        else
            buf[n] = (int)r + '7';        /* 'A'..'F' */
        x = x * 0.0625;
        if (++n >= 32)
            break;
    }
    if (n >= 15) {
        _CalcErr = -3;
        out[0] = 0;
        return;
    }
    if (n == 0) {
        out[0] = '0';
        out[1] = 0;
        return;
    }
    k = 0;
    if (v < 0.0)
        out[k++] = '-';
    for (i = n - 1; i >= 0; i--)
        out[k++] = buf[i];
    out[k] = 0;
}

/* ---- number parsing for the bases 2, 8 and 16 (vendor CalcStr2Double2/8/16) ----
 * An optional leading '-' gives sign -1.0; the digits accumulate as v = v*base + d. A bad
 * digit sets CalcErr = 0xf9 and returns 0.0.
 */
/* Each base is written out separately in the vendor (no shared helper): an
 * unsigned short index, unsigned bytes, and the first bad digit sets
 * CalcErr = 0xf9 (-7) and returns 0.0 at once. */
double CalcStr2Double2(char *str)
{
    unsigned char *s = (unsigned char *)str;
    double v = 0.0;
    double sign;
    unsigned short i;
    unsigned int d;

    if (s[0] == 0x2d) {
        sign = -1.0;
        i = 1;
    } else {
        sign = 1.0;
        i = 0;
    }
    for (; i < strlen(str); i++) {
        d = s[i] - 0x30;
        if (d < 2) {
            v = v * 2.0 + (int)d;
        } else {
            _CalcErr = -7;
            return 0.0;
        }
    }
    return v * sign;
}

double CalcStr2Double8(char *str)
{
    unsigned char *s = (unsigned char *)str;
    double v = 0.0;
    double sign;
    unsigned short i;
    unsigned int d;

    if (s[0] == 0x2d) {
        sign = -1.0;
        i = 1;
    } else {
        sign = 1.0;
        i = 0;
    }
    for (; i < strlen(str); i++) {
        d = s[i] - 0x30;
        if (d < 8) {
            v = v * 8.0 + (int)d;
        } else {
            _CalcErr = -7;
            return 0.0;
        }
    }
    return v * sign;
}

double CalcStr2Double16(char *str)
{
    unsigned char *s = (unsigned char *)str;
    double v = 0.0;
    double sign;
    unsigned short i;
    unsigned char c;
    unsigned int d;

    if (s[0] == 0x2d) {
        sign = -1.0;
        i = 1;
    } else {
        sign = 1.0;
        i = 0;
    }
    for (; i < strlen(str); i++) {
        c = s[i];
        if (c >= 0x30 && c <= 0x39)
            d = c - 0x30;
        else if (c >= 0x41 && c <= 0x46)
            d = c - 0x37;
        else {
            _CalcErr = -7;
            return 0.0;
        }
        v = v * 16.0 + (int)d;
    }
    return v * sign;
}

/* ---- display buffer (vendor InitDspBuf) ----
 * Clears the 1024-byte display buffer, then (when there is no pending error) formats x by
 * the number base iCalSort: 1 decimal, 0 hex, 2 octal, 3 binary.
 */
void InitDspBuf(double x)
{
    memset(pCalDspBuf, 0, 0x400);
    if ((signed char)_CalcErr >= 0) {
        switch (iCalSort) {
        case 1:  CalcDouble2Str(x, pCalDspBuf); break;
        case 0:  CalcDouble2Str16(x, pCalDspBuf); break;
        case 2:  CalcDouble2Str8(x, pCalDspBuf); break;
        case 3:  CalcDouble2Str2(x, pCalDspBuf); break;
        default: break;
        }
    }
}

/* Parses the display buffer back to a value by the number base (vendor GetInput). */
double GetInput(void)
{
    switch (iCalSort) {
    case 1:  return CalcStr2Double(pCalDspBuf);
    case 0:  return CalcStr2Double16(pCalDspBuf);
    case 2:  return CalcStr2Double8(pCalDspBuf);
    case 3:  return CalcStr2Double2(pCalDspBuf);
    default: return 0.0;
    }
}

/* ---- parser state ---- */

/* Operator and current-operator blocks are defined in scical_keys.cpp (the vendor storage:
 * sCalOp 0x50 bytes, sCalCurOp 16 bytes; layout RE, from CalParamInit). */

/* Resets the parser state (vendor CalParamInit). sCalCurOp starts at {-1.0, -1, -1} (the
 * vendor copies the rodata pair -1.0 as two words). */
void CalParamInit(void)
{
    _CalcErr = 0;
    iCalCurKey = -1;
    memset(sCalOp, 0, sizeof(sCalOp));   /* 0x50 bytes */
    sCalCurOp.val = -1.0;
    iCalState = 1;
    iCalOpIndex = -1;
    sCalCurOp.tagA = -1;
    iCalType = 0;
    iCalInv = -1;
    sCalCurOp.tagB = -1;
    iCalHyp = -1;
    iShift = -1;
    IsResult = 0;
    InitDspBuf(0.0);
}

/* Parser input init: type 1, state 3, clears the display buffer (vendor FormulaInit). */
void FormulaInit(void)
{
    iCalState = 3;
    iCalType = 1;
    _CalcErr = 0;
    iCalCurKey = -1;
    iCalInv = -1;
    iCalHyp = -1;
    iShift = -1;
    memset(pCalDspBuf, 0, 0x400);
    iCalOpIndex = 0;
}


/* ---- the key translation (vendor CalKeyTransC, CalKeyTransS) ----
 * Both are switch statements in the vendor (jump tables at rodata 0x59dcc/0x59ee4 and
 * 0x59bd0); the cases below are generated from the tables, in the vendor's block order.
 * 0x10 toggles the shift state and returns 0x35. With the shift on, the shift switch is
 * tried first (it holds a subset of the normal keys with the same results, so shift only
 * clears iShift); its default falls through to the normal switch. Some digits give -1
 * when iCalSort == 3. */
int CalKeyTransC(int key)
{
    if (key == 0x10) {
        if (iShift == -1)
            iShift = 1;
        else
            iShift = -1;
        return 0x35;
    }
    if (iShift > 0) {
        iShift = -1;
        switch (key) {
        case 0x20: return 56;
        case 0x28: return 64;
        case 0x27: return 63;
        case 0x26: return 62;
        case 0x25: return 61;
        case 'd': return 20;
        case 'c': return 19;
        case 'e': return 21;
        case 0x24: return 60;
        case 0x23: return 59;
        case 0x22: return 58;
        case 0x21: return 57;
        }
    }
    switch (key) {
    case 0x20: return 56;
    case 0x28: return 64;
    case 0x27: return 63;
    case 0x26: return 62;
    case 0x25: return 61;
    case 'd': return 20;
    case 'c': return 19;
    case 'e': return 21;
    case 0x24: return 60;
    case 0x23: return 59;
    case 0x22: return 58;
    case 0x21: return 57;
    case '3':
        if (iCalSort == 3)
            return -1;
        return 3;
    case '4':
        if (iCalSort == 3)
            return -1;
        return 4;
    case '5':
        if (iCalSort == 3)
            return -1;
        return 5;
    case '6':
        if (iCalSort == 3)
            return -1;
        return 6;
    case '1': return 1;
    case '2':
        if (iCalSort == 3)
            return -1;
        return 2;
    case '0': return 0;
    case 'x': return 40;
    case 'y': return 41;
    case 'z': return 42;
    case 0xae: return 10;
    case 'h': return 24;
    case 'i': return 25;
    case 'j': return 26;
    case 'k': return 27;
    case 'l': return 28;
    case 'm': return 29;
    case 'n': return 30;
    case 'o': return 31;
    case 'p': return 32;
    case 'q': return 33;
    case 'r': return 34;
    case 's': return 35;
    case 't': return 36;
    case 'u': return 37;
    case 'v': return 38;
    case 'w': return 39;
    case '7':
        if (iCalSort == 3)
            return -1;
        return 7;
    case '8': return 8;
    case '9': return 9;
    case 'A': return 11;
    case 'B': return 12;
    case 'C': return 13;
    case 'D': return 14;
    case 'E': return 15;
    case 'F': return 16;
    case 'G': return 43;
    case 'H': return 44;
    case 'I': return 45;
    case 'J': return 46;
    case 'K': return 47;
    case 'L': return 48;
    case 'M': return 49;
    case 'N': return 50;
    case 'O': return 51;
    case 'Q': return 54;
    case 'R': return 55;
    case 'S': return 65;
    case 'T': return 66;
    case 'U': return 67;
    case 'V': return 68;
    case 'W': return 69;
    case 'X': return 70;
    case 'Y': return 71;
    case 'P': case 'Z': return 52;
    case 'a': return 17;
    case 'b': return 18;
    case 'f': return 22;
    case 'g': return 23;
    }
    return -1;
}

int CalKeyTransS(int key)
{
    switch (key) {
    case '0': return 0;
    case '1': return 1;
    case '2': return 2;
    case '3': return 3;
    case '4': return 4;
    case '5': return 5;
    case '6': return 6;
    case '7': return 7;
    case '8': return 8;
    case '9': return 9;
    case 'C': return 28;
    case 'B': case 'b': return 32;
    case 'c': return 29;
    case 'I': case 'i': return 37;
    case 'J': case 'j': return 31;
    case 'K': case 'k': return 30;
    case 'L': case 'l': return 48;
    case 'M': case 'm': return 43;
    case 'N': case 'n': return 65;
    case 'O': case 'o': return 34;
    case 'P': case 'p': return 46;
    case 'R': case 'r': return 67;
    case 'T': case 't': return 44;
    case 'U': case 'u': return 40;
    case 'V': case 'v': return 33;
    case 'Y': case 'y': return 45;
    case 'Z': case 'z': return 23;
    case 0xae: return 10;
    }
    return -1;
}

/* ---- the last token of the display (vendor LastType) ----
 * Returns the token code of the text at the end of pCalDspBuf: the longest token (6, 5,
 * 4, 3, 2 characters, then one) that the text ends with; -1 when there is none. Written
 * out test by test as the vendor (gcc folds the 1-byte memcmp calls into byte compares).
 * The 2-character entries 1 and 2 are GBK "\xa1\xcc" (square root) and "\xa6\xd0" (pi). */
int LastType(void)
{
    unsigned char *s = pCalDspBuf;
    int n = strlen(s);
    int i;
    if (n >= 6) {
        i = n - 6;
        if (memcmp(s + i, "acosh(", 6) == 0)
            return 0x3d;
        if (memcmp(s + i, "asinh(", 6) == 0)
            return 0x3a;
        if (memcmp(s + i, "atanh(", 6) == 0)
            return 0x40;
        if (memcmp(s + i, "round(", 6) == 0)
            return 0x47;
    }
    if (n >= 5) {
        i = n - 5;
        if (memcmp(s + i, "acos(", 5) == 0)
            return 0x3c;
        if (memcmp(s + i, "asin(", 5) == 0)
            return 0x39;
        if (memcmp(s + i, "atan(", 5) == 0)
            return 0x3f;
        if (memcmp(s + i, "cosh(", 5) == 0)
            return 0x3b;
        if (memcmp(s + i, "sinh(", 5) == 0)
            return 0x38;
        if (memcmp(s + i, "tanh(", 5) == 0)
            return 0x3e;
        if (memcmp(s + i, "sqrt(", 5) == 0)
            return 0x17;
    }
    if (n >= 4) {
        i = n - 4;
        if (memcmp(s + i, "exp(", 4) == 0)
            return 0x12;
        if (memcmp(s + i, "inv(", 4) == 0)
            return 0x1d;
        if (memcmp(s + i, "log(", 4) == 0)
            return 0x1b;
        if (memcmp(s + i, "sin(", 4) == 0)
            return 0x13;
        if (memcmp(s + i, "cos(", 4) == 0)
            return 0x14;
        if (memcmp(s + i, "tan(", 4) == 0)
            return 0x15;
        if (memcmp(s + i, "int(", 4) == 0)
            return 0x2f;
        if (memcmp(s + i, "deg(", 4) == 0)
            return 0x45;
        if (memcmp(s + i, "10^(", 4) == 0)
            return 0x42;
    }
    if (n >= 3) {
        i = n - 3;
        if (memcmp(s + i, "ln(", 3) == 0)
            return 0x1a;
        if (memcmp(s + i, "mod", 3) == 0)
            return 0x23;
        if (memcmp(s + i, "xor", 3) == 0)
            return 0x27;
        if (memcmp(s + i, "and", 3) == 0)
            return 0x24;
        if (memcmp(s + i, "lsh", 3) == 0)
            return 0x29;
        if (memcmp(s + i, "not", 3) == 0)
            return 0x2a;
    }
    if (n >= 2) {
        i = n - 2;
        if (memcmp(s + i, "\xa1\xcc", 2) == 0)
            return 0x16;
        if (memcmp(s + i, "\xa6\xd0", 2) == 0)
            return 0x11;
        if (memcmp(s + i, "or", 2) == 0)
            return 0x26;
        if (memcmp(s + i, "^(", 2) == 0)
            return 0x16;
        if (memcmp(s + i, "^2", 2) == 0)
            return 0x19;
    }
    if (n >= 1) {
        i = n - 1;
        if (memcmp(s + i, "(", 1) == 0)
            return 0x36;
        if (memcmp(s + i, ")", 1) == 0)
            return 0x37;
        if (memcmp(s + i, "0", 1) == 0)
            return 0x00;
        if (memcmp(s + i, "1", 1) == 0)
            return 0x01;
        if (memcmp(s + i, "2", 1) == 0)
            return 0x02;
        if (memcmp(s + i, "3", 1) == 0)
            return 0x03;
        if (memcmp(s + i, "4", 1) == 0)
            return 0x04;
        if (memcmp(s + i, "5", 1) == 0)
            return 0x05;
        if (memcmp(s + i, "6", 1) == 0)
            return 0x06;
        if (memcmp(s + i, "7", 1) == 0)
            return 0x07;
        if (memcmp(s + i, "8", 1) == 0)
            return 0x08;
        if (memcmp(s + i, "9", 1) == 0)
            return 0x09;
        if (memcmp(s + i, "%", 1) == 0)
            return 0x43;
        if (memcmp(s + i, "*", 1) == 0)
            return 0x25;
        if (memcmp(s + i, "x", 1) == 0)
            return 0x25;
        if (memcmp(s + i, "+", 1) == 0)
            return 0x2d;
        if (memcmp(s + i, "/", 1) == 0)
            return 0x22;
        if (memcmp(s + i, "!", 1) == 0)
            return 0x1c;
        if (memcmp(s + i, ".", 1) == 0)
            return 0x2c;
        if (memcmp(s + i, "A", 1) == 0)
            return 0x0b;
        if (memcmp(s + i, "B", 1) == 0)
            return 0x0c;
        if (memcmp(s + i, "C", 1) == 0)
            return 0x0d;
        if (memcmp(s + i, "D", 1) == 0)
            return 0x0e;
        if (memcmp(s + i, "E", 1) == 0)
            return 0x0f;
        if (memcmp(s + i, "F", 1) == 0)
            return 0x10;
        if (memcmp(s + i, "e", 1) == 0)
            return 0x44;
        if (memcmp(s + i, "-", 1) == 0) {
            /* binary minus after a number, ')' or '!'; unary otherwise */
            int c;
            if (n == 1)
                return 0x2b;
            c = s[i - 1];
            if ((c >= '0' && c <= '9') || c == ')' || c == '!')
                return 0x28;
            return 0x2b;
        }
    }
    return -1;
}

/* ---- formula helpers used by FormulaButton (defined with it, below) ---- */

/* ---- operators (CalEqual and CalDOpr; each has the same switch on the operator) ----
 *   0x16 CalcExp1Y   0x18 CalcExpY   0x22 CalcDivide   0x23 CalcMod   0x24 AND (int)
 *   0x25 CalcMultiply  0x26 OR (int)  0x27 XOR (int)  0x28 CalcMinus  0x29 LSH (int)
 *   0x2d CalcPlus; the other codes leave the operand unchanged.
 * The integer operators are plain (int) casts (cvt.w.d under round-toward-zero); out of
 * range gives whatever the FPU/kernel emulation gives, as on the vendor.
 */
/* ---- CalEqual: the '=' key (vendor CalEqual) ----
 * In the state 1 (a result is shown) the operand is moved to the stack bottom, or the
 * remembered operand is restored for a repeated '='. Otherwise the current operand is
 * pushed and the display is read. Then the stack is reduced while the top priority is not
 * lower than the current one (0 for '=': all of it). The operator switch (vendor jump table
 * at rodata 0x5a23c) is written out in CalEqual and CalDOpr alike; the integer operators
 * truncate with a plain (int) cast (vendor cvt.w.d), the shift count is not masked in C
 * (sllv uses the low 5 bits). */
void CalEqual()                 /* old-style: CalButton calls CalEqual(0) (vendor a0 = 0) */
{
    if (iCalOpIndex < 0)
        return;
    if (iCalState == 1) {
        if (iCalOpIndex != 0) {
            sCalCurOp.val = sCalOp[0].val;
        } else if (sCalCurOp.tagA != 0x2e) {
            sCalOp[0].val = sCalCurOp.val;
            sCalOp[0].tagA = sCalCurOp.tagA;
            sCalOp[0].tagB = sCalCurOp.tagB;
        } else {
            /* repeated '=': the last right operand comes back */
            double t = sCalCurOp.val;
            sCalCurOp.val = fCalEquOpd;
            sCalOp[0].val = t;
        }
        sCalCurOp.tagA = 0x2e;
        sCalCurOp.tagB = 0;
        iCalOpIndex = 0;
    } else {
        sCalOp[iCalOpIndex].val = sCalCurOp.val;
        sCalOp[iCalOpIndex].tagA = sCalCurOp.tagA;
        sCalOp[iCalOpIndex].tagB = sCalCurOp.tagB;
        sCalCurOp.val = GetInput();
        sCalCurOp.tagA = 0x2e;
        sCalCurOp.tagB = 0;
    }
    while (iCalOpIndex >= 0 && sCalCurOp.tagB <= sCalOp[iCalOpIndex].tagB) {
        if (iCalOpIndex == 0)
            fCalEquOpd = sCalCurOp.val;
        switch (sCalOp[iCalOpIndex].tagA) {
        case 0x16:
            sCalCurOp.val = CalcExp1Y(sCalOp[iCalOpIndex].val, sCalCurOp.val);
            break;
        case 0x18:
            sCalCurOp.val = CalcExpY(sCalOp[iCalOpIndex].val, sCalCurOp.val);
            break;
        case 0x22:
            sCalCurOp.val = CalcDivide(sCalOp[iCalOpIndex].val, sCalCurOp.val);
            break;
        case 0x23:
            sCalCurOp.val = CalcMod(sCalOp[iCalOpIndex].val, sCalCurOp.val);
            break;
        case 0x24:
            sCalCurOp.val = (double)((int)sCalOp[iCalOpIndex].val & (int)sCalCurOp.val);
            break;
        case 0x25:
            sCalCurOp.val = CalcMultiply(sCalOp[iCalOpIndex].val, sCalCurOp.val);
            break;
        case 0x26:
            sCalCurOp.val = (double)((int)sCalOp[iCalOpIndex].val | (int)sCalCurOp.val);
            break;
        case 0x27:
            sCalCurOp.val = (double)((int)sCalOp[iCalOpIndex].val ^ (int)sCalCurOp.val);
            break;
        case 0x28:
            sCalCurOp.val = CalcMinus(sCalOp[iCalOpIndex].val, sCalCurOp.val);
            break;
        case 0x29:
            sCalCurOp.val = (double)((int)sCalOp[iCalOpIndex].val << (int)sCalCurOp.val);
            break;
        case 0x2d:
            sCalCurOp.val = CalcPlus(sCalOp[iCalOpIndex].val, sCalCurOp.val);
            break;
        }
        iCalOpIndex--;
    }
    InitDspBuf(sCalCurOp.val);
    iCalState = 1;
    IsResult = 1;
    iCalOpIndex = 0;
}

/* ---- CalDOpr: a binary operator key (vendor CalDOpr; prio, op) ----
 * The first operator stores the display value; in the state 1 only the pending operator
 * changes. If the new priority is not above the stack top's, the stack is reduced while the
 * top priority is not lower (the same operator switch as CalEqual) and the value shown. */
void CalDOpr(int prio, int op)
{
    IsResult = 0;
    if (iCalOpIndex < 0) {
        sCalCurOp.val = GetInput();
        sCalCurOp.tagA = op;
        sCalCurOp.tagB = prio;
        iCalState = 1;
        iCalOpIndex = 0;
        return;
    }
    if (iCalState == 1) {
        sCalCurOp.tagA = op;
        sCalCurOp.tagB = prio;
        if (iCalOpIndex == 0)
            return;
        iCalOpIndex--;
    } else {
        sCalOp[iCalOpIndex].val = sCalCurOp.val;
        sCalOp[iCalOpIndex].tagA = sCalCurOp.tagA;
        sCalOp[iCalOpIndex].tagB = sCalCurOp.tagB;
        sCalCurOp.val = GetInput();
        sCalCurOp.tagA = op;
        sCalCurOp.tagB = prio;
    }
    if (sCalCurOp.tagB <= sCalOp[iCalOpIndex].tagB) {
        while (iCalOpIndex >= 0 && sCalCurOp.tagB <= sCalOp[iCalOpIndex].tagB) {
            switch (sCalOp[iCalOpIndex].tagA) {
            case 0x16:
                sCalCurOp.val = CalcExp1Y(sCalOp[iCalOpIndex].val, sCalCurOp.val);
                break;
            case 0x18:
                sCalCurOp.val = CalcExpY(sCalOp[iCalOpIndex].val, sCalCurOp.val);
                break;
            case 0x22:
                sCalCurOp.val = CalcDivide(sCalOp[iCalOpIndex].val, sCalCurOp.val);
                break;
            case 0x23:
                sCalCurOp.val = CalcMod(sCalOp[iCalOpIndex].val, sCalCurOp.val);
                break;
            case 0x24:
                sCalCurOp.val = (double)((int)sCalOp[iCalOpIndex].val & (int)sCalCurOp.val);
                break;
            case 0x25:
                sCalCurOp.val = CalcMultiply(sCalOp[iCalOpIndex].val, sCalCurOp.val);
                break;
            case 0x26:
                sCalCurOp.val = (double)((int)sCalOp[iCalOpIndex].val | (int)sCalCurOp.val);
                break;
            case 0x27:
                sCalCurOp.val = (double)((int)sCalOp[iCalOpIndex].val ^ (int)sCalCurOp.val);
                break;
            case 0x28:
                sCalCurOp.val = CalcMinus(sCalOp[iCalOpIndex].val, sCalCurOp.val);
                break;
            case 0x29:
                sCalCurOp.val = (double)((int)sCalOp[iCalOpIndex].val << (int)sCalCurOp.val);
                break;
            case 0x2d:
                sCalCurOp.val = CalcPlus(sCalOp[iCalOpIndex].val, sCalCurOp.val);
                break;
            }
            iCalOpIndex--;
        }
        InitDspBuf(sCalCurOp.val);
    }
    iCalOpIndex++;
    iCalState = 1;
}

/* ---- CalSOpr: the single-operand keys (vendor CalSOpr(p, key)) ----
 * x starts as (double)p but is overwritten by GetInput() (the display value) before use,
 * so p is dead (vendor 0x16924/0x1693c). The result replaces x, the display shows it and
 * the state is 2. The trig keys use iCalInv (-1 plain, +1 inverse) and iCalHyp (-1 plain,
 * +1 hyperbolic); 0 in either does nothing; both flags are reset to -1 afterwards.
 * 0x2a: bitwise not of (int)x; 0x2f: integer part; 0x43: percent (x / 100). */
void CalSOpr(int p, int key)
{
    double x = p;

    IsResult = 0;
    x = GetInput();
    switch (key) {
    case 0x11:
        x = 3.141592653589793;
        break;
    case 0x12:
        x = CalcExp(x);
        break;
    case 0x13:
        if (iCalInv < 0) {
            if (iCalHyp < 0)
                x = CalcSin(x);
            else if (iCalHyp > 0)
                x = CalcSinh(x);
        } else if (iCalInv > 0) {
            if (iCalHyp > 0)
                x = CalcAsinh(x);
            else if (iCalHyp < 0)
                x = CalcAsin(x);
        }
        iCalInv = -1;
        iCalHyp = -1;
        break;
    case 0x14:
        if (iCalInv < 0) {
            if (iCalHyp < 0)
                x = CalcCos(x);
            else if (iCalHyp > 0)
                x = CalcCosh(x);
        } else if (iCalInv > 0) {
            if (iCalHyp > 0)
                x = CalcAcosh(x);
            else if (iCalHyp < 0)
                x = CalcAcos(x);
        }
        iCalInv = -1;
        iCalHyp = -1;
        break;
    case 0x15:
        if (iCalInv < 0) {
            if (iCalHyp < 0)
                x = CalcTan(x);
            else if (iCalHyp > 0)
                x = CalcTanh(x);
        } else if (iCalInv > 0) {
            if (iCalHyp > 0)
                x = CalcAtanh(x);
            else if (iCalHyp < 0)
                x = CalcAtan(x);
        }
        iCalInv = -1;
        iCalHyp = -1;
        break;
    case 0x17:
        x = CalcSqrt(x);
        break;
    case 0x19:
        x = CalcSquare(x);
        break;
    case 0x1a:
        x = CalcLog(x);
        break;
    case 0x1b:
        x = CalcLog10(x);
        break;
    case 0x1c:
        x = CalcFact(x);
        break;
    case 0x1d:
        x = CalcInverse(x);
        break;
    case 0x2a:
        x = ~(int)x;
        break;
    case 0x2f:
        modf(x, &x);
        break;
    case 0x43:
        x = CalcDivide(x, 100.0);
        break;
    }
    iCalState = 2;
    InitDspBuf(x);
}

/* ---- CalButton: the digit entry by number base, then the other keys ----
 * The base is iCalSort: 1 decimal (digits and the point 0x2c), 0 hex (digits and 0x0b..0x10
 * as A..F), 2 octal, 3 binary. The display is edited in place (at most 13 characters
 * before the new one; a lone '0' is replaced). The vendor has the digit entry written out
 * once per base. The other keys (10..67) are a switch; iCalCurKey is set to the key. */
void CalButton(int key)
{
    int len, i;

    iCalCurKey = -1;
    if (iCalSort == 1) {
        if ((unsigned int)key < 10 || key == 0x2c) {
            iCalCurKey = key;
            if (iCalState != 0) {
                memset(pCalDspBuf, 0, 0x400);
                iCalState = 0;
            }
            for (len = 0; len < 32; len++)
                if (pCalDspBuf[len] == 0)
                    break;
            if (len > 13)
                return;
            if (key == 0x2c) {
                if (len < 1) {
                    if (len == 0) {
                        pCalDspBuf[0] = '0';
                        len = 1;
                    }
                } else {
                    for (i = 0; i < len; i++)
                        if (pCalDspBuf[i] == '.')
                            return;
                }
                pCalDspBuf[len] = '.';
                return;
            }
            if (len == 1)
                len = pCalDspBuf[0] != '0';
            pCalDspBuf[len] = key + '0';
            return;
        }
    } else if (iCalSort == 0) {
        if ((unsigned int)key < 10 || (unsigned int)(key - 11) < 6) {
            iCalCurKey = key;
            if (iCalState != 0) {
                memset(pCalDspBuf, 0, 0x400);
                iCalState = 0;
            }
            for (len = 0; len < 32; len++)
                if (pCalDspBuf[len] == 0)
                    break;
            if (len > 13)
                return;
            if (len == 1)
                len = pCalDspBuf[0] != '0';    /* a lone '0' is replaced */
            if (key < 10)
                pCalDspBuf[len] = key + '0';
            else
                pCalDspBuf[len] = key + '6';  /* 'A'..'F' */
            return;
        }
    } else if (iCalSort == 2) {
        if (key < 8) {
            if (key >= 0) {
                iCalCurKey = key;
                if (iCalState != 0) {
                    memset(pCalDspBuf, 0, 0x400);
                    iCalState = 0;
                }
                for (len = 0; len < 32; len++)
                    if (pCalDspBuf[len] == 0)
                        break;
                if (len > 13)
                    return;
                if (len == 1)
                    len = pCalDspBuf[0] != '0';
                pCalDspBuf[len] = key + '0';
                return;
            }
        }
    } else if (iCalSort == 3) {
        if (key < 2) {
            if (key >= 0) {
                iCalCurKey = key;
                if (iCalState != 0) {
                    memset(pCalDspBuf, 0, 0x400);
                    iCalState = 0;
                }
                for (len = 0; len < 32; len++)
                    if (pCalDspBuf[len] == 0)
                        break;
                if (len > 13)
                    return;
                if (len == 1)
                    len = pCalDspBuf[0] != '0';
                pCalDspBuf[len] = key + '0';
                return;
            }
        }
    }

    switch (key) {
    case 10:                                            /* backspace */
        iCalCurKey = 10;
        if (iCalState == 0) {
            for (len = 0; len < 32; len++)
                if (pCalDspBuf[len] == 0)
                    break;
            if (len > 0)
                len--;
            pCalDspBuf[len] = 0;
            if (len == 0)
                pCalDspBuf[0] = '0';
        }
        break;
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x17:
        if (iCalSort == 1) {                            /* decimal only */
            iCalCurKey = key;
            CalSOpr(5, key);
        }
        break;
    case 0x16:                                          /* exp(1) */
        iCalCurKey = 0x16;
        CalDOpr(4, 0x16);
        break;
    case 0x18:                                          /* x^y, decimal only */
        if (iCalSort == 1) {
            iCalCurKey = 0x18;
            CalDOpr(4, 0x18);
        }
        break;
    case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d:
    case 0x2a: case 0x2f: case 0x43:
        iCalCurKey = key;
        CalSOpr(5, key);
        break;
    case 0x1e:                                          /* MC */
        iCalCurKey = 0x1e;
        fCalMNum = 0.0;
        iCalMState = 0;
        break;
    case 0x1f:                                          /* MR */
        iCalCurKey = 0x1f;
        InitDspBuf(fCalMNum);
        break;
    case 0x20: {                                        /* M- */
        double m = fCalMNum;
        iCalCurKey = 0x20;
        fCalMNum = CalcMinus(m, GetInput());
        iCalMState = 1;
        break;
    }
    case 0x21: {                                        /* M+ */
        double m = fCalMNum;
        iCalCurKey = 0x21;
        fCalMNum = CalcPlus(m, GetInput());
        iCalMState = 1;
        break;
    }
    case 0x22: case 0x23: case 0x25: case 0x29:         /* * / mod lsh */
        iCalCurKey = key;
        CalDOpr(3, key);
        break;
    case 0x24: case 0x26: case 0x27:                    /* and or xor */
        iCalCurKey = key;
        CalDOpr(1, key);
        break;
    case 0x28: case 0x2d:                               /* - + */
        iCalCurKey = key;
        CalDOpr(2, key);
        break;
    case 0x2b:                                          /* sign */
        iCalCurKey = 0x2b;
        if (iCalState != 1 || IsResult == 1) {
            InitDspBuf(CalcNeg(GetInput()));
            if (IsResult == 1)
                sCalCurOp.val = GetInput();
        } else {
            IsResult = 0;
            iCalState = 0;
            InitDspBuf(0.0);
        }
        break;
    case 0x2e:                                          /* = (the vendor passes a 0) */
        iCalCurKey = 0x2e;
        CalEqual(0);
        break;
    case 0x30:                                          /* AC */
        CalParamInit();
        iCalCurKey = 0x30;
        break;
    case 0x41:
        CalParamInit();
        iCalCurKey = 0x41;
        break;
    }
}


/* ---- FormulaButton (vendor FormulaButton): one key in the formula mode ----
 * formula[] holds 72 records of 20 bytes: the token type, then the token text. A key whose
 * type is <= 0 is a control key (switch on the key); the others edit the formula, accepted
 * by the type of the last token (iCalOpIndex, switch below). A function key (type 4) picks
 * the inverse/hyperbolic variant by iCalInv/iCalHyp (sin 19 -> 56 sinh, 57 asin, 58 asinh;
 * cos 20 -> 59..61; tan 21 -> 62..64) and resets both flags. A number token replaces a lone
 * or trailing '0'. ')' (0x2e) and '=' (0x46) check the last token and the brackets, then
 * convert the numbers of the current base to decimal, expand pi and e, and evaluate.
 * Note: iCalCurKey = param is stored before the length check (vendor delay slot). */
#define FB_TYPE(r)  (formula[(r) * 5])
#define FB_TEXT(r)  ((char *)&formula[(r) * 5 + 1])

void FormulaButton(int param)
{
    unsigned char *disp, *p, *q, *out, *tmp;
    unsigned char c, c2;
    int len, n, t, i, depth;

    iCalCurKey = -1;
    disp = pCalDspBuf;
    len = strlen(disp);
    p = disp;
    t = FB_TYPE(param);
    if (t <= 0) {
        switch (param) {
        case 10:                                        /* backspace: drop the last token */
            iCalCurKey = 10;
            t = LastType();
            if (t < 0) {
                iCalOpIndex = 0;
                return;
            }
            disp[len - strlen(FB_TEXT(t))] = 0;
            t = LastType();
            if (t < 0) {
                iCalOpIndex = 0;
                return;
            }
            iCalOpIndex = FB_TYPE(t);
            return;
        case 0x2e:
        case 0x46:
            iCalCurKey = param;
            n = strlen(disp);
            t = LastType();
            if (t >= 0) {
                int ty = FB_TYPE(t);
                if (ty == 1 || ty == 4 || ty == 7 || ty == 8)
                    goto error;
                if (ty == 5 && t != 25)
                    goto error;
                depth = 0;
                for (i = 0; i < n; i++) {
                    if (disp[i] == '(')
                        depth++;
                    else if (disp[i] == ')')
                        depth--;
                }
                if (depth != 0)
                    goto error;
            }
            out = tmp = pCalBufTmp;
            while ((c = *p) != 0) {
                if ((c >= 'A' && c <= 'F') || (c >= '0' && c <= '9')) {
                    q = p + 1;
                    for (;;) {
                        c2 = *q;
                        if (!((c2 >= 'A' && c2 <= 'F') || (c2 >= '0' && c2 <= '9')))
                            break;
                        q++;
                    }
                    *q = 0;
                    if (iCalSort == 0)
                        CalcDouble2Str(CalcStr2Double16(p), out);
                    else if (iCalSort == 2)
                        CalcDouble2Str(CalcStr2Double8(p), out);
                    else if (iCalSort == 3)
                        CalcDouble2Str(CalcStr2Double2(p), out);
                    else
                        strcpy(out, p);
                    out += strlen(out);
                    p = q;
                    *q = c2;
                } else if (memcmp(p, "\xa6\xd0", 2) == 0) {        /* pi */
                    p += 2;
                    strcpy(out, "3.14159265358979323846");
                    out += 22;
                } else if (c == 'e') {
                    p++;
                    if (*p == 'x' || *p == 'g') {               /* exp(, deg( */
                        *out++ = c;
                    } else {
                        strcpy(out, "2.71828182845904523535");
                        out += 22;
                    }
                } else {
                    p++;
                    *out++ = c;
                }
            }
            *out = 0;
            strcpy(disp, tmp);
            iResult = CalcParser(pCalDspBuf);
            InitDspBuf(iResult);
            iCalOpIndex = 3;
            return;
        error:
            _CalcErr = -10;
            return;
        case 0x30:                                      /* clear all */
            iCalMState = 0;
            fCalMNum = 0.0;
            FormulaInit();
            iCalCurKey = 0x30;
            return;
        case 0x33:                                      /* hyp */
            iCalCurKey = 0x33;
            iCalHyp = -iCalHyp;
            return;
        case 0x34:                                      /* inv */
            iCalInv = -iCalInv;
            return;
        case 0x35:
            iCalCurKey = 0x35;
            return;
        case 0x41:
            FormulaInit();
            iCalCurKey = 0x41;
            return;
        }
        return;
    }

    iCalCurKey = param;
    if (len >= 1015)
        return;
    switch (iCalOpIndex) {
    case 0: case 1: case 4:
        if (t == 1 || t == 3 || t == 4 || t == 7 || t == 8 || t == 9) {
            if (iCalOpIndex == 0)
                memset(disp, 0, 1024);
            iCalOpIndex = FB_TYPE(param);
            break;
        }
        return;
    case 3: case 9:
        if (t == 2 || t == 3 || t == 5 || t == 6) {
            iCalOpIndex = t;
            break;
        }
        if (t == 8) {                                   /* the point: one per number */
            for (i = len - 1; i >= 0 && disp[i] >= '0' && disp[i] <= '9'; i--)
                ;
            if (len > 0 && i == -1)
                i = 0;
            if (i < 0)
                return;
            if (disp[i] == '.')
                return;
            iCalOpIndex = 8;
            break;
        }
        return;
    case 8:
        if (t == 3) {
            iCalOpIndex = 3;
            break;
        }
        return;
    case 7:
        if (t == 3 || t == 8 || t == 9) {
            iCalOpIndex = t;
            break;
        }
        if (t == 7) {
            disp[len - 1] = 0;
            if (len == 1) {
                iCalOpIndex = 0;
                return;
            }
            iCalOpIndex = FB_TYPE(LastType());
        }
        return;
    case 2: case 6:
        if (t == 2 || t == 5 || t == 6) {
            iCalOpIndex = t;
            break;
        }
        return;
    case 5:
        if (t == 1 || t == 3 || t == 4 || t == 7 || t == 8 || t == 9) {
            iCalOpIndex = t;
            break;
        }
        return;
    default:
        return;
    }

    if (FB_TYPE(param) == 4) {
        iCalOpIndex = 1;
        if (0) {
        } else if (param == 19) {
            if (iCalInv < 0) {
                if (iCalHyp > 0)
                    param = 56;
            } else if (iCalInv > 0) {
                if (iCalHyp > 0)
                    param = 58;
                else if (iCalHyp < 0)
                    param = 57;
            }
            iCalInv = -1;
            iCalHyp = -1;
        } else if (param == 20) {
            if (iCalInv < 0) {
                if (iCalHyp > 0)
                    param = 59;
            } else if (iCalInv > 0) {
                if (iCalHyp > 0)
                    param = 61;
                else if (iCalHyp < 0)
                    param = 60;
            }
            iCalInv = -1;
            iCalHyp = -1;
        } else if (param == 21) {
            if (iCalInv < 0) {
                if (iCalHyp > 0)
                    param = 62;
            } else if (iCalInv > 0) {
                if (iCalHyp > 0)
                    param = 64;
                else if (iCalHyp < 0)
                    param = 63;
            }
            iCalInv = -1;
            iCalHyp = -1;
        }
    }
    if (iCalSort != 3 && len > 0 && FB_TYPE(param) == 3) {
        if (pCalDspBuf[len - 1] == '0') {
            if (len == 1) {
                pCalDspBuf[0] = 0;
            } else {
                c = pCalDspBuf[len - 2];
                if (!(c >= '0' && c <= '9') && c != '.')
                    pCalDspBuf[len - 1] = 0;
            }
        }
    }
    if (param == 25)
        iCalOpIndex = 3;
    strcat(pCalDspBuf, FB_TEXT(param));
}
