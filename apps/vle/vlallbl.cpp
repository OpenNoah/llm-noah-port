/*
 * vlallbl.cpp — VLE's program variables (allbl) and programs (allcx).
 * See vlallbl.h. Verification: fdiff against the vendor binary only.
 */
#include "vlallbl.h"
#include <qobject.h>

allbl myallbl;
allcx myallcx;

/* @0x5893A0 (48 B): one program, every line count 0; program 0's
 * second int = 3 */
void allcx::clearmyallcx()
{
    num = 1;
    for (int i = 0; i < 110; i++)
        c[i].n = 0;
    c[0].i4 = 3;
}

/* @0x5893D0 (248 B): remove program i by shifting the rest down */
void allcx::deletecx(int i)
{
    for (int j = i; j < num - 1; j++)
        c[j] = c[j + 1];
    num--;
}

/* @0x5894C8 (396 B): remove variable i (-1 = none) by shifting the
 * whole table down; the count drops even when i >= 9999 */
void allbl::deletebl(int i)
{
    if (i != -1) {
        for (int j = i; j < 9999; j++)
            b[j] = b[j + 1];
        num--;
    }
}

/* @0x589654 (208 B): the index of the variable called name; an empty
 * name before it ends the search */
int allbl::nametoindex(const QString& name)
{
    for (int i = 0; i < num; i++) {
        if (b[i].name == "")
            return -1;
        if (b[i].name == name)
            return i;
    }
    return -1;
}

/* @0x589724 (620 B): reset all 10000 variables, then define variable 0
 * = "t", the time variable */
void allbl::clear()
{
    for (int i = 0; i < 10000; i++) {
        b[i].name = "";
        b[i].value = "0";
        b[i].s64 = "0";
        b[i].text = "";
        b[i].i16 = 0;
        b[i].i20 = 0;
        b[i].i24 = 0;
        b[i].i28 = 0;
        b[i].i32 = 0;
        b[i].i36 = 0;
        b[i].s40 = "";
        b[i].s44 = "";
        b[i].s48 = "";
    }
    b[0].name = "t";
    b[0].text = QObject::tr("\xca\xb1\xbc\xe4\xb1\xe4\xc1\xbf");  /* GBK "时间变量" */
    num = 1;
}

/* @0x589990 (D2) / @0x58B3CC (D1), 1812 B: clear() (which leaves
 * variable 0 defined), then the members' destructors */
allbl::~allbl()
{
    clear();
}

/* @0x58A0A4 (C1) / @0x58AA38 (C2), 2452 B */
allbl::allbl()
{
    num = 0;
}
