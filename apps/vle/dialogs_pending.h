/*
 * Placeholders for the dialogs that are not ported yet. Each has the constructor and
 * result calls the canvas uses; exec() only logs. Replaced by the real classes (the
 * vle*.h headers) as each dialog is ported.
 */
#ifndef VLE_DIALOGS_PENDING_H
#define VLE_DIALOGS_PENDING_H
#include "qt2compat.h"
#include <QDialog>
#include "vledianzu.h"
#include "vlecellset.h"
#include "vleoutwin.h"
#include "vleyibiao.h"
#include "vleyibiaopan.h"
#include "vlebulbchoice.h"
#include "vlebaoxiansi.h"
#include "vlejidianqi.h"
#include "vlexianquancitie.h"
#include "vleqiegecilixian.h"
#include "vlefadianji.h"
#include "vleheihezi.h"
#include "vleinputpassword.h"


#define VLE_PENDING_DIALOG(NAME) \
    class NAME : public QDialog { public: \
        NAME(QWidget *parent = nullptr) : QDialog(parent) {} \
        int exec() override { qWarning("VLE: " #NAME " is not ported yet"); return QDialog::Rejected; } \
        int getType() { return 0; } \
        void createData() {} void saveData() {} };
class vleNoteEdit : public QDialog { public: vleNoteEdit(QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } void createData() {} void saveData() {} };
class VLEProgramWnd { public: static int error(int, int, QWidget *) { return 0; } static int edit(int, QWidget *) { return 0; } };
#endif
