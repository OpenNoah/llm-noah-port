/*
 * GBK text: the NP1501 applications keep their Chinese strings and calculator buffers in
 * GBK (the device's default codec). fromGbk() decodes such bytes with Qt's GBK converter
 * when available (ICU builds); otherwise ASCII is kept and the few GBK symbols used by the
 * calculators are mapped.
 */
#ifndef NOAH_GBK_H
#define NOAH_GBK_H

#include <QByteArray>
#include <QString>

namespace Noah {

QString fromGbk(const char *s, int len = -1);
QByteArray toGbk(const QString &s);

} // namespace Noah

#endif
