/*
 * The vendor libscical prints debug lines (printf / std::cout) from the key handlers; the
 * port sends them to this logging category (off by default; enable with
 * QT_LOGGING_RULES="scical.debug=true").
 */
#ifndef SCICAL_DEBUG_H
#define SCICAL_DEBUG_H

#include <QLoggingCategory>

Q_DECLARE_LOGGING_CATEGORY(lcScical)

#endif
