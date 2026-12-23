#ifndef VLMAINWND_H
#define VLMAINWND_H

/* VLMainWnd — the 电学实验室 (Electricity Lab, VLE) suite main window.
 * Decoded from the vendor bin/VLE in round 3b (2026-12-16); analysis in
 * np1501/notes/16-vle.md §12. Chain: VLMainWnd : NK2Dialog : NMQDialog :
 * QDialog + NMTitleButtonsInterface.
 *
 * Members (vendor offsets): +248 QListView* (the recent-files view —
 * loadRecent's opening vtable[139] call = a QListView clear-family
 * virtual), +252 VLPkgBrowser* (lazy, in procOpenAllClick; virtual-
 * deleted in dtor + procOpenAllClick), +256 QString (the package path).
 *
 * Ctor2 (0x4c9d1c): (const char* path, QWidget* parent, const char*
 * name) — the mangled S1_ = PKc (the vendor's gcc substitutes the
 * first param; an earlier reading as QWidget* was wrong — notes §12h).
 * path arrives GBK-encoded (codecForName("GBK")->toUnicode → +256).
 *
 * Recent items are [caption, pkg, labfile]. loadRecent removes items
 * whose file is missing from the recent list (notes 16 §95). */

#include "nk2dialog.h"
#include "vldeps.h"
#include "nk2skinlabel.h"   /* round 8eP — the m_btn[3] toolbar labels */

#include <qstring.h>

class QListView;
class QListViewItem;
class VLPkgBrowser;   /* full class in vlpkgbrowser.h (round 8a) */

class VLMainWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLMainWnd(const char *path, QWidget *parent, const char *name);
    VLMainWnd(QWidget *parent = 0, const char *name = 0);
    ~VLMainWnd();

    void initUI();
    void loadRecent();

protected:
    virtual void closeEvent(QCloseEvent *);

private slots:  /* the vendor's shared meta-string table @0x5d3cdc lists
                   exactly these five as VLMainWnd's slots (moc order
                   and access 0 = private, 2026-12-18) */
    void procOpenAllClick();
    void procNewClick();
    void procFlashHelpClick();
    void procRecentClicked(QListViewItem *);
    void procDirectLoadFile();

private:
    NK2SkinLabel *m_btn[3];        /* +236/+240/+244 — the three toolbar
                                    * buttons (createnew/openall/flashhelp),
                                    * stored in the initUI loop @0x4c92b0 */
    QListView     *m_recentView;   /* +248 */
    VLPkgBrowser  *m_pkgBrowser;   /* +252 — zeroed by initUI @0x4c8f70
                                    * (the ctors do NOT) */
    QString        m_path;         /* +256 */
};

#endif /* VLMAINWND_H */