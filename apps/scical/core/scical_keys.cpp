/*
 * libscical.so: scical_key_process_program (C++ linkage in the vendor library).
 *
 * Carried over unchanged from the reverse-engineered libscical (scical_keys.cpp). The Qt
 * entry point ScicalProgram that shared that file is in ../main.cpp (Qt6 port).
 */
#include "scical_c.h"

/* ---- scical_key_process_program (vendor, C++ linkage): one key of the scientific page ----
 * In the formula type (iCalType == 1) the key is translated and sent to FormulaButton (a
 * failed CalErr = -10 ends the key). Then the keys 0x1e, 0x20 and 0x21 also go to the button
 * path, through FormulaButton(0x2e) and CalButton. */
void scical_key_process_program(int key)
{
    int k = (int)(short)key;
    if (iCalType == 1) {
        short t = CalKeyTransC(k);
        k = (int)t;
        if ((signed char)_CalcErr < 0) {
            FormulaInit();
        } else {
            FormulaButton(k);
            if (_CalcErr == (char)-10) {
                iCalCurKey = -1;
                return;
            }
        }
    }
    unsigned int x = (unsigned int)(k - 0x20) & 0xffff;
    if ((signed char)_CalcErr < 0 || (x > 1 && k != 0x1e))
        return;
    FormulaButton(0x2e);
    short t2 = CalKeyTransC(key);
    if (_CalcErr != (char)-10) {
        CalButton((int)t2);
        return;
    }
    iCalCurKey = -1;
}
