/*
 * NK2MessageBox -- VLE's message box (the static family the canvas and the main window use).
 *
 * The vendor class is a QDialog subclass drawn by VLE itself; on the port it is the shared
 * NMMessageBox, the same dialog the other applications show. Only the static calls the
 * application makes are provided.
 */
#ifndef NK2MESSAGEBOX_H
#define NK2MESSAGEBOX_H

#include "qt2compat.h"

class QWidget;

class NK2MessageBox
{
public:
    static int warning(QWidget *parent, const QString &caption, const QString &text,
                       const QString &button, const QString &detail1, const QString &detail2,
                       int sel1 = 0, int sel2 = -1);
    static int information(QWidget *parent, const QString &caption, const QString &text,
                           const QString &button, const QString &detail1, const QString &detail2,
                           int sel1 = 0, int sel2 = -1);
    // OK / Cancel question: 1 for the first button (the vendor query())
    static int query(const QString &caption, const QString &text, const QString &button,
                     const QString &detail, QWidget *parent = nullptr, const char *name = nullptr);
    static bool message(const QString &caption, const QString &text, const QString &button,
                        QWidget *parent = nullptr, const char *name = nullptr);
    static void setCloseTime(int ms) { s_iCloseTime = ms; }
    static int s_iCloseTime;
};

#endif
