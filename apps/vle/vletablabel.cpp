/* vleTabLabel and changeBlName. Reconstructed from the vendor VLE (TU
 * 0x46BBA0..0x46CAC0); see vletablabel.h and np1501 notes 16 §57.
 * Checked against the disassembly only. */

#include "vletablabel.h"
#include "vlallbl.h"       /* myallbl */
#include <stdlib.h>        /* getenv */

/* The TU's static initialiser 0x46C7CC: the nk2public picture
 * directory at 0x647B30, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void vleTabLabel::mouseReleaseEvent(QMouseEvent*)
{
    emit labelPlace(m_id);
}

vleTabLabel::~vleTabLabel()
{
}

vleTabLabel::vleTabLabel(int w, int h, int id, QWidget* parent, char* name)
    : QLabel(parent)
{
    setFixedSize(w, h);
    m_id = id;
}

void changeBlName(QString oldName, QString newName)
{
    for (int i = 0; i < myallbl.num; i++) {
        if (myallbl.b[i].s40.left(oldName.length() + 1) == oldName + " ")
            myallbl.b[i].s40.replace(0, oldName.length(), newName);
        if (myallbl.b[i].name.left(oldName.length() + 1) == oldName + ".")
            myallbl.b[i].name.replace(0, oldName.length(), newName);
        if (myallbl.b[i].text.left(oldName.length() + 1) == oldName + " ")
            myallbl.b[i].text.replace(0, oldName.length(), newName);
    }
}

