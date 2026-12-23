/* NK2SearchFileDialog — dependency class (round 8h; searchDir/
 * getShortPathInfo landed round 8as).
 *
 * The vendor compiles a FULL class into VLE (Q_OBJECT — metaObj
 * @0x7653d0, vtable @0x63da98 (468 B), tr @0x5b0820, initMetaObject
 * @0x5b087c, className, metaObject). sizeof = 208 — toProcSearchPkg's
 * new(208) @0x4ce514. Vendor method map:
 *
 *   C1(QWidget*, char const*) @0x450170 (1548 B): QDialog(parent,
 *       name, TRUE, 0x10) via the [0x644EC0] stub
 *       (_ZN7QDialogC2EP7QWidgetPKcbj — a3 = 1 modal, [sp+16] = 16
 *       WFlags) + the field init + initUI(). Round 8at IMPLEMENTED.
 *   initUI @0x44ddf0 (1400 B) — the label/layout build. Round 8at
 *       IMPLEMENTED.
 *   start(QStringList const&, QString const&) @0x44f96c (504 B):
 *       kicks off the search — toProcSearchPkg passes the path list
 *       {"/mnt/mmc", "/mnt/UsrDisk"} + gs_PackageExt (".dtb").
 *       Round 8ar IMPLEMENTED.
 *   run() @0x44f6bc (688 B) — the search loop. Round 8ar IMPLEMENTED.
 *   searchDir(QString const&) @0x44eb2c (2960 B) — the per-dir
 *       find/system + /tmp/sslfile.lst read loop. Round 8as IMPLEMENTED.
 *   getShortPathInfo(QString const&) -> QString @0x44e368 (1988 B) —
 *       the friendly-name converter. Round 8as IMPLEMENTED.
 *   stop() @0x44db90 (132 B). Round 8aq IMPLEMENTED.
 *   timerEvent(QTimerEvent*) @0x44dd30 (192 B) — protected.
 *       Round 8aq IMPLEMENTED.
 *   oneFileHaveFound(QString const&) @0x5b0584 (36 B) — the SIGNAL
 *       body (meta-emit); toProcSearchPkg connects it to
 *       VLPkgBrowser::addOnePackage — every found ".dtb" file becomes
 *       a package (the search-mode populate path).
 *   Dtor artifacts: TWO ~NK2SearchFileDialog functions (@0x451078
 *       1432 B + @0x45077c 1452 B) + TWO non-virtual thunks
 *       (@0x451bb0/@0x451bd4, 36 B) + the C1 secondary-vptr-store
 *       (+432 @0x4501e8) — but QDialog is single-inheritance
 *       (qdialog.h:52) and C1 sets only ONE vptr, so these are
 *       vendor-build artifacts (the conforming single inheritance
 *       here, documented not reproduced). Round 8at IMPLEMENTED.
 *       NOTE: @0x451dbc is NK2SpinBox::~NK2SpinBox, NOT this class.
 */

#ifndef NK2SEARCHFILEDIALOG_H
#define NK2SEARCHFILEDIALOG_H

#include <qdialog.h>
#include <qstringlist.h>
#include <qvaluelist.h>   /* QValueList — the +188 dir queue
                           * (QStringList : public QValueList<QString>,
                           * qstringlist.h:51. QValueList::operator[]
                           * DETACHes — qvaluelist.h:383 — the
                           * vendor's per-iteration churn; the
                           * 'i <= nodes' assert @qvaluelist.h:284) */

class NK2SearchFileDialog : public QDialog
{
    Q_OBJECT
public:
    NK2SearchFileDialog(QWidget* parent, const char* name = 0);
        /* vendor @0x450170 — QDialog base verified; UI build pending */
    ~NK2SearchFileDialog();
        /* vendor D1 @0x451078 (1432 B) / D0 @0x451dbc (244 B) — pending */

    void start(const QStringList& paths, const QString& ext);
        /* vendor @0x44f96c (504 B) — round 8ar IMPLEMENTED */

public slots:
    void updateInfo();
        /* vendor @0x44dc5c (212 B) — round 8aq IMPLEMENTED */
    void stop();
        /* vendor @0x44db90 (132 B) — round 8aq IMPLEMENTED */
    void run();
        /* vendor @0x44f6bc (688 B) — round 8ar IMPLEMENTED — A SLOT:
         * the showEvent's singleShot(10, this, SLOT(run())) resolves
         * it through the meta-object ('1run()' @0x5ccdb0) */

signals:
    void oneFileHaveFound(const QString&);
        /* vendor signal @0x5b0584 — the found-file emitter */

protected:
    void timerEvent(QTimerEvent*);
        /* vendor @0x44dd30 (192 B) — round 8aq IMPLEMENTED */
    void showEvent(QShowEvent*);
        /* vendor @0x44db10 (100 B) — round 8aq IMPLEMENTED */
    void closeEvent(QCloseEvent*);
        /* vendor @0x44db74 (28 B) — the pure QDialog::closeEvent
         * tail (probe: [0x647794] = QDialog::closeEvent) */
    void keyPressEvent(QKeyEvent*);
        /* vendor @0x44dc14 (72 B) — round 8aq IMPLEMENTED */

private:
    void searchDir(const QString& dir);
        /* vendor @0x44eb2c (2960 B) — round 8as IMPLEMENTED — the
         * per-directory search body (run()'s direct-call target
         * @0x44f860): QDir churn → find/system shell-out → the
         * /tmp/sslfile.lst read loop → oneFileHaveFound emits */
    QString getShortPathInfo(const QString& path);
        /* vendor @0x44e368 (1988 B) — round 8as IMPLEMENTED — the
         * friendly-name converter (存储卡:/本地磁盘: + the
         * left(10)+"..."+right(10) truncation). NOTE the vendor
         * returns QString (the sret slot in a0, v0 = the slot) —
         * the skeleton's void was wrong. */
    void initUI();
        /* vendor @0x44ddf0 (1400 B) — round 8at IMPLEMENTED — the
         * dialog UI build (white-Foreground palette, "Search"
         * caption, the geometry global, the bg_popup_large pixmap,
         * the two labels + the QVBoxLayout, setInputMethodHint).
         * Called by C1 @0x450324. */

    /* the vendor fields (round 8aq/8ar decode; the +168 label leg
     * found in round 8at — initUI stores THREE pointers: +168/+172
     * the two QLabels + +176 the QVBoxLayout; the 8aq header had
     * only +172/+176, shifting every later field by 4 — FIXED here,
     * sizeof 208 = the vendor's new(208) again): */
    class QLabel*   m_label168;   /* +168 — the text QLabel (initUI's
                                   * new(228) @0x44dfb8 = the
                                   * tr("搜索...") label; setBackground
                                   * Origin(ParentOrigin) + the
                                   * bg_popup_large pixmap (vtable[21]
                                   * = setBackgroundPixmap, NOT
                                   * setAlignment — the 8aq guess was
                                   * wrong) + setFixedWidth(185)) */
    class QLabel*   m_label172;   /* +172 — the second QLabel (initUI's
                                   * new(228) @0x44e0a8; NO text; the
                                   * same bg-origin/pixmap/fixedWidth) */
    class QVBoxLayout* m_layout176; /* +176 — the QVBoxLayout(this,10,8)
                                   * holder (new(88) @0x44e114) */
    QString         m_info180;    /* +180 — the info text (updateInfo's
                                   * source; searchDir's getShortPathInfo
                                   * target; C1 aliases it to
                                   * QString() @0x4501fc) */
    QString         m_shown184;   /* +184 — the last-shown text (the
                                   * sync target; C1 = "" @0x450210) */
    QValueList<QString> m_list188; /* +188 — the dir queue (start()
                                   * copy-assigns the paths — the
                                   * ref-shared QValueListPrivate;
                                   * run() iterates via the DETACHING
                                   * operator[]; the node = {next@0,
                                   * prev@4, QString data@8} — 12 B;
                                   * C1 builds the empty list @0x450220) */
    QString         m_ext192;     /* +192 — the extension (".dtb" —
                                   * start()'s operator= @0x44fad8;
                                   * C1 aliases it to the shared_null
                                   * cell @0x4502a4 — a vendor quirk) */
    int             m_timer196;   /* +196 — timer id #1 (60 ms —
                                   * start()'s startTimer(60) @0x44fb08
                                   * → updateInfo) */
    int             m_timer200;   /* +200 — timer id #2 (100 ms —
                                   * start()'s startTimer(100) @0x44fb20
                                   * → the state/killTimers/accept path) */
    int             m_state204;   /* +204 — the search state (0/1/2/3 —
                                   * the stop()/timerEvent machine) */
};

#endif /* NK2SEARCHFILEDIALOG_H */