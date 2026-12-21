/* Include after every other header: the vendor's tr("...") strings are GBK byte strings, which
 * the port decodes with GB() instead of a translation file. */
#ifndef VLE_VLTR_H
#define VLE_VLTR_H
#include "qt2compat.h"
#ifdef tr
#undef tr
#endif
#define tr(s) GB(s)
#endif
