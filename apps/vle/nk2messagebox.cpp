#include "nk2messagebox.h"
#include "nmmessagebox.h"

int NK2MessageBox::s_iCloseTime = 0;

static int show(QWidget *parent, const QString &caption, const QString &text, bool warn, bool question)
{
    NMMessageBox box(caption, text, warn ? NMMessageBox::Warning : NMMessageBox::Information,
                     NMMessageBox::Ok | NMMessageBox::Default, question ? (NMMessageBox::Cancel | NMMessageBox::Escape) : 0, 0,
                     parent, true);
    return box.exec();
}

int NK2MessageBox::warning(QWidget *parent, const QString &caption, const QString &text, const QString &, const QString &, const QString &, int, int)
{
    return show(parent, caption, text, true, false);
}

int NK2MessageBox::information(QWidget *parent, const QString &caption, const QString &text, const QString &, const QString &, const QString &, int, int)
{
    return show(parent, caption, text, false, false);
}

int NK2MessageBox::query(const QString &caption, const QString &text, const QString &, const QString &, QWidget *parent, const char *)
{
    return show(parent, caption, text, false, true) == 0 ? 1 : 0;
}

bool NK2MessageBox::message(const QString &caption, const QString &text, const QString &, QWidget *parent, const char *)
{
    show(parent, caption, text, false, false);
    return true;
}
