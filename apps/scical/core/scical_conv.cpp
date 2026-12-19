/*
 * libscical.so: the C-level window and entry points that need C++ linkage (the vendor names
 * are mangled) or the iostream debug output. The pure logic is in scical_calc.c.
 */
#include "scical_c.h"

#include <string.h>
#include <iostream>

using std::cout;
using std::endl;

/* Trig mode: 1 -> 1, 0 -> 0, 2 -> 2, anything else -> 0 (vendor scical_set_TrigMode). */
extern "C" void scical_set_TrigMode(void)
{
    if (iCalTm == 1)
        CalcSetTrigMode(1);
    else if (iCalTm == 0)
        CalcSetTrigMode(0);
    else if (iCalTm == 2)
        CalcSetTrigMode(2);
    else
        CalcSetTrigMode(0);
}

/* A file-static byte the vendor clears on every create and never reads anywhere in the
 * library (vendor 0xa1be1 in .bss): a dead store, reproduced as found. */
static char sWmCreateByte;

/* Creates the display and temporary buffers and the calculator defaults (vendor
 * scical_wm_create_without_clrMr). */
void scical_wm_create_without_clrMr(void)
{
    sWmCreateByte = 0;
    pCalDspBuf = (char *)malloc(0x400);
    pCalBufTmp = (char *)malloc(0x400);
    CalcSetTrigMode(1);
    CalcSetDispMode(0);
    CalcSetSignif(0);
    CalcSetSep(1);
    fCalMNum = 0.0;
    iCalSort = 1;
    iCalMState = 0;
    iCalTm = 0;
    FormulaInit();
    FormulaInit();
}

extern "C" void scical_wm_create(void)
{
    fCalMNum = 0.0;
    scical_wm_create_without_clrMr();
}

extern "C" void scical_wm_create_init(void)
{
    iCalSort = 1;
    fCalMNum = 0.0;
    scical_wm_create_without_clrMr();
}

/* Key-up: clears the current key (vendor scical_wm_keyup). */
void scical_wm_keyup(void)
{
    iCalCurKey = -1;
}

/* The menu-number notification: 0x46 is a formula key; then the number base is set and the
 * display is redrawn from the result when there is no error (vendor
 * scical_WM_NOTIFY_PARM_ID_MENU_NUM). */
extern "C" void scical_WM_NOTIFY_PARM_ID_MENU_NUM(int sort)
{
    FormulaButton(0x46);
    char err = _CalcErr;
    iCalSort = sort;
    if (err == 0)
        InitDspBuf(iResult);
}

/* Frees the display and temporary buffers (vendor wm_delete_process). */
extern "C" void wm_delete_process(void)
{
    free(pCalDspBuf);
    free(pCalBufTmp);
}

/* Entry points with no body in the vendor library (kept for the exports). */
void scical_icon_display(void)
{
}

void wm_terminate_process(void)
{
}

void help_key_process(void)
{
}

void vk_escape_process(void)
{
}

void CalTry9588(void)
{
}

/* Compares the third argument with "try" and prints the result (vendor ns_CalcSearch).
 * Returns 0 for "try", 1 otherwise. Debug output kept from the vendor. */
int ns_CalcSearch(char *a, char *b, char *c, char *d)
{
    (void)a; (void)b; (void)d;
    if (strcmp(c, "try") == 0) {
        cout << "try ok!" << endl;
        return 0;
    }
    cout << "display ok!" << endl;
    return 1;
}
