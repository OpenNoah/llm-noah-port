/* NK2SearchFileDialog — skeleton bodies (round 8h). The vendor map
 * (C1 @0x450170 1548 B / start @0x44f96c 504 / run @0x44f6bc 688 /
 * getShortPathInfo @0x44e368 1988 / stop @0x44db90 132 / timerEvent
 * @0x44dd30 192 / D1 @0x451078 1432 / D0 @0x451dbc 244) is in the
 * header; the bodies land with the class round. */

#include "nk2searchfiledialog.h"
#include <qtimer.h>       /* QTimer::singleShot — showEvent (round 8aq) */
#include <qapplication.h> /* QApplication::processEvents — updateInfo */
#include <qlabel.h>       /* QLabel — the +168/+172 labels (round 8at) */
#include <qlayout.h>      /* QVBoxLayout — the +176 layout holder (8at) */
#include <qevent.h>       /* QShowEvent/QCloseEvent/QKeyEvent/QTimerEvent */
#include <stdio.h>        /* puts — the vendor debug print in stop() */
#include <stdlib.h>       /* system — searchDir's shell-out (round 8as) */
#include <qvaluelist.h>   /* QValueList<QString> — the +188 dir queue */

/* The vendor's file-scope statics for this unit (2026-12-18), built by
 * its .ctors initialiser (0x450d28): the nk2public picture directory and the
 * dialog geometry. QRect(x, y, w, h): the stored corners are
 * (57,67)-(261,145). */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QRect   s_nk2Rect( 57, 67, 205, 79 );

#include <qdir.h>         /* QDir — searchDir's absPath leg (round 8as) */
#include <qregexp.h>      /* QRegExp — searchDir's newline strip */
#include <qtextcodec.h>   /* QTextCodec — the GBK/locale decode legs */
#include <qpalette.h>     /* QPalette — initUI's white-Foreground (8at) */
#include <qpainter.h>     /* QPixmap/QRect — initUI's bg pixmap + geometry */
#include <qpe/qpeapplication.h> /* QPEApplication::setInputMethodHint (8at) */

extern QPixmap nk2LoadPixmap(const QString&); /* the vendor image loader */

NK2SearchFileDialog::NK2SearchFileDialog(QWidget* parent, const char* name)
    : QDialog(parent, name, TRUE, 0x10), m_shown184("")
{
    /* vendor C1 @0x450170 (1548 B). Ghidra + objdump (2026-12-18):
     * m_info180 default, m_shown184 = "" (@0x450210), the m_list188
     * default ctor (two new(12)) then Qt's inline clear() on the fresh
     * list (@0x450250..0x450314 — the vendor wrote it out), m_ext192
     * default; the three zero stores; initUI(). */
    m_list188.clear();
    m_timer196 = 0;
    m_timer200 = 0;
    m_state204 = 0;
    initUI();
}

void NK2SearchFileDialog::initUI()
{
    /* vendor @0x44ddf0 (1400 B) — round 8at FULLY DECODED. The
     * dialog UI build:
     *   1. the palette: QPalette pal = palette() (the copy-ctor
     *      @0x44de1c) + pal.setColor(Foreground, Qt::white)
     *      (@0x44de40 — the [0x644f10] probe = &Qt::white, libqte
     *      .data 0x5262e8; role 0 = Foreground — the white text on
     *      the dark popup bg) + setPalette(pal) (vtable[22]
     *      @0x44de58);
     *   2. setCaption(tr("Search")) (vtable[30] @0x44de98 — the tr()
     *      = QApplication::translate("NK2SearchFileDialog", ...));
     *   3. setGeometry(QRect) (vtable[50] @0x44def8 — the vendor's
     *      file-static QRect @0x647a74, corners (57,67)-(261,145) =
     *      QRect(57, 67, 205, 79), set by the unit's .ctors initialiser
     *      0x450d28; corrected 2026-12-18 — we passed the corners as
     *      width/height);
     *   4. setBackgroundPixmap(nk2LoadPixmap("bg_popup_large"))
     *      (vtable[21] @0x44df8c — the pixmap @0x5cb784);
     *   5. the label +168 = QLabel(tr("搜索..."), this, 0) (the
     *      new(228) @0x44dfb8); setBackgroundOrigin(ParentOrigin=1)
     *      + setBackgroundPixmap(same pixmap) + setFixedWidth(185);
     *   6. the label +172 = QLabel(this, 0) (the new(228) @0x44e088;
     *      NO text); the same bg-origin/pixmap/fixedWidth(185);
     *   7. the layout +176 = QVBoxLayout(this, 10, 8) (the new(88)
     *      @0x44e114) + addWidget(+168) + addWidget(+172);
     *   8. QPEApplication::setInputMethodHint(this, AlwaysOff=1)
     *      (@0x44e18c — the search dialog is display-only).
     * The vendor's vtable[21/22/30/50] calls are the direct C++
     * methods here (the same virtual dispatch). */
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, Qt::white);
    setPalette(pal);
    setCaption(tr("Search"));
    setGeometry(s_nk2Rect);   /* 205x79; ours was 261x145 until 2026-12-18 */
    QPixmap bg = nk2LoadPixmap(QString("bg_popup_large"));
    setBackgroundPixmap(bg);
    m_label168 = new QLabel(tr("\xcb\xd1\xcb\xf7..."), this, 0);  /* GBK "搜索..." */
    m_label168->setBackgroundOrigin(QWidget::ParentOrigin);
    m_label168->setBackgroundPixmap(bg);
    m_label168->setFixedWidth(185);
    m_label172 = new QLabel(this, 0);
    m_label172->setBackgroundOrigin(QWidget::ParentOrigin);
    m_label172->setBackgroundPixmap(bg);
    m_label172->setFixedWidth(185);
    m_layout176 = new QVBoxLayout(this, 10, 8);
    m_layout176->addWidget(m_label168);
    m_layout176->addWidget(m_label172);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
}

NK2SearchFileDialog::~NK2SearchFileDialog()
{
    /* vendor D1 @0x451078 (1432 B) — round 8at: the vptrs reset to
     * the base (_ZTV19NK2SearchFileDialog+8 / +432 secondary — the
     * MI pattern, automatic here); then the vendor EXPLICITLY
     * deletes the two labels (+168 @0x4510ac, +172 @0x4510e4 — the
     * virtual dtor via vtable[1]) and the layout (+176 @0x451114),
     * nulling each after; then m_ext192 (+192 @0x451144) and the
     * QValueList (+188 @0x45118c — the inlined ~QValueList node
     * walk) and the QString members destroy; then the QDialogD2
     * base (@0x4515xx). The QString/QValueList members are automatic
     * in C++; the three pointer fields are deleted explicitly here
     * (reproduced — the vendor deletes them BEFORE the base dtor,
     * proven safe against the same libqte this links). The dtor-
     * artifact family: the vendor binary carries TWO
     * ~NK2SearchFileDialog functions (@0x451078 1432 B + @0x45077c
     * 1452 B) + TWO non-virtual thunks (@0x451bb0/@0x451bd4, 36 B)
     * + the C1 secondary-vptr-store (+432 @0x4501e8) — but QDialog
     * is single-inheritance (`: public QWidget`, qdialog.h:52) and
     * C1 sets only ONE vptr, so these are vendor-build artifacts;
     * my compiler generates the standard D0/D1 trio (documented not
     * reproduced). */
    /* vendor: the null store sits inside the non-null test */
    if (m_label168) {
        delete m_label168;
        m_label168 = 0;
    }
    if (m_label172) {
        delete m_label172;
        m_label172 = 0;
    }
    if (m_layout176) {
        delete m_layout176;
        m_layout176 = 0;
    }
}

void NK2SearchFileDialog::start(const QStringList& paths, const QString& ext)
{
    /* vendor @0x44f96c (504 B) — round 8ar: the QValueList<QString>
     * copy-assign to +188 (the ref++/old-release churn
     * @0x44f9a0-0x44fad4 — the delay-slot store @0x44faf0 = the
     * [paths] priv pointer → [this+188]); the QString::operator=
     * ext → +192 (@0x44fad8-0x44faec); then startTimer(60) → +196
     * (@0x44faf4-0x44fb08 — the li a1,60 delay slot) and
     * startTimer(100) → +200 (@0x44fb0c-0x44fb20 — the li a1,100).
     * The state is NOT set here — run() sets it (the singleShot
     * chain: showEvent → 10 ms → run). */
    m_list188 = paths;
    m_ext192 = ext;
    m_timer196 = startTimer(60);
    m_timer200 = startTimer(100);
}

void NK2SearchFileDialog::run()
{
    /* vendor @0x44f6bc (688 B) — round 8ar: state(+204) = 1
     * (RUNNING @0x44f700); the count read ONCE ([list+8] @0x44f704
     * — the QValueListPrivate numNodes); per element: searchDir
     * (&list[i]) — the DIRECT call @0x44f860 (the a1 = node+8 = the
     * QString element); the list access carries the vendor's
     * QValueList detach (the ref>=2 churn @0x44f724-0x44f824) and
     * the assert: qWarning("ASSERT: \"i <= nodes\" in
     * /home/1500/source/np1500_sdk/qt-2.3.10/include/qvaluelist.h
     * (284)") @0x44f8cc-0x44f8ec — THE VENDOR BUILD PATH LEAKS
     * (np1500_sdk!) — the assert WARNS and CONTINUES (b 0x44f83c).
     * After each element: if state == 3 (stop() fired during the
     * search) → break (0x44f88c); loop end OR break → state = 2
     * (DONE @0x44f894). The 100-ms timer then sees state 2 →
     * killTimers + accept. */
    m_state204 = 1;
    int count = m_list188.count();
    for (int i = 0; i < count; i++) {
        searchDir(m_list188[i]);
        if (m_state204 == 3)
            break;
    }
    m_state204 = 2;
}

/* GBK literals (vendor .rodata): 本地磁盘: @0x5ccdf4, 存储卡: @0x5cce00
 * — the getShortPathInfo friendly-name prefixes (round 8as). */
#define GBK_LOCAL_DISK "\xb1\xbe\xb5\xd8\xb4\xc5\xc5\xcc:"
#define GBK_STORAGE_CARD "\xb4\xe6\xb4\xa2\xbf\xa8:"

QString NK2SearchFileDialog::getShortPathInfo(const QString& path)
{
    /* vendor @0x44e368 (1988 B) — round 8as FULLY DECODED. The
     * friendly-name converter:
     *   1. s = path (the copy-ctor @0x44e398 — the sret slot IS the
     *      return object; the libqte copy-ctor writes other.d to
     *      *a0 and returns the NEW REFCOUNT in v0, libqte 0x13d8ac —
     *      the `move s3,a0` delay-slot @0x44e39c keeps the SLOT, not
     *      v0);
     *   2. startsWith("/mnt/UsrDisk") @0x44e3c0 → replace(0, 12,
     *      GBK-decoded 本地磁盘:) @0x44e460 (the 12 = the prefix
     *      length; the friendly string = codecForName("GBK")->
     *      toUnicode(bytes) @0x44e424-0x44e454);
     *   3. else startsWith("/mnt/mmc") @0x44e51c → replace(0, 8,
     *      GBK-decoded 存储卡:) @0x44e5bc;
     *   4. the length check @0x44e4c0 reads QStringData.len ([d+12],
     *      qstring.h:337 — ref@0/unicode@4/ascii@8/len@12): len < 21
     *      → return s as-is; else return left(10) + "..." + right(10)
     *      (the left @0x44e5f8, the fromLatin1("...",-1) @0x44e634,
     *      the += @0x44e650, the right @0x44e6ac, the second +=
     *      @0x44e6e4, the final operator= into the slot @0x44e6fc).
     *      NOTE the vendor quirk: the "short" form is 23 chars —
     *      LONGER than the 21+ it replaces (reproduced literally). */
    QString s = path;
    if (s.startsWith(QString("/mnt/UsrDisk")))
        s.replace(0, 12, QTextCodec::codecForName("GBK")->toUnicode(GBK_LOCAL_DISK));
    else if (s.startsWith(QString("/mnt/mmc")))
        s.replace(0, 8, QTextCodec::codecForName("GBK")->toUnicode(GBK_STORAGE_CARD));
    if (s.length() > 20)
        s = s.left(10) + "..." + s.right(10);
    return s;
}

void NK2SearchFileDialog::searchDir(const QString& dir)
{
    /* vendor @0x44eb2c (2960 B) — round 8as FULLY DECODED. The
     * per-directory search body:
     *   1. QDir d(dir, null, 16, 7) @0x44eb68 — the sortSpec 16 =
     *      Name|IgnoreCase (QDir::Name = 0x00, IgnoreCase = 0x10,
     *      qdir.h:74-83) and the filterSpec 7 = All (qdir.h:59) —
     *      BOTH are the ctor defaults, passed explicitly by the
     *      vendor (behaviourally identical to QDir d(dir));
     *      absPath() @0x44eb98;
     *   2. getShortPathInfo(abs) → m_info180 (@0x44ebb8-0x44ebdc —
     *      the display copy);
     *   3. cmd = 'find %1 -name "*%1" -print > /tmp/sslfile.lst'
     *      @0x5cce08 .arg(dir, 0) @0x44eca8 .arg(m_ext192, 0)
     *      @0x44ecc8 (the two %1 — the QString::arg(QString,int)
     *      stub @0x6476f8);
     *   4. the vendor's DOUBLE GBK conversion: codecForName("GBK")->
     *      fromUnicode(cmd) → printf("cmd: %s\n", ba.data())
     *      @0x44ed64-0x44edac (the debug print; the QByteArray/QCString
     *      data() = [array_data+4], qgarray.h:51-55), THEN a SECOND
     *      fromUnicode → system(bytes) @0x44edd4-0x44ee18 — the
     *      shell-out (reproduced literally: two conversions);
     *   5. QFile f("/tmp/sslfile.lst") @0x5cce44 @0x44ee40; if
     *      (f.exists()) f.open(IO_ReadOnly) @0x44f004 (the mode 1 =
     *      IO_ReadOnly, qiodevice.h:61). The vendor's exists-gate
     *      carries an EH refcount save/restore dance @0x44eec8-
     *      0x44ef44 (the .gcc_except_table) — behaviourally just the
     *      if; the file-absent path's stray makeSharedNull() call
     *      @0x44efe8 is a no-op quirk (NOT reproduced);
     *   6. the read loop @0x44f124: atEnd() OR state(+204)==3 (stop()
     *      fired) OR readLine == -1 → exit; else strip the newline
     *      (QRegExp("\n") @0x44f1bc — caseSensitive=TRUE/wildcard=
     *      FALSE are the defaults), latin1()-round-trip the bytes
     *      through codecForLocale()->toUnicode (the readLine
     *      latin1-decode → GBK re-decode, @0x44f1f0-0x44f218),
     *      getShortPathInfo(line) → m_info180, emit
     *      oneFileHaveFound(line) @0x44f0f4 (the signal body
     *      @0x5b0584 → VLPkgBrowser::addOnePackage), processEvents()
     *      @0x44f114;
     *   7. exit: f.close() @0x44f288; the cmd/QDir/QFile temporaries
     *      destroy (RAII here). */
    QDir d(dir, QString(), 16, 7);
    m_info180 = getShortPathInfo(d.absPath());
    QString cmd = QString("find %1 -name \"*%1\" -print > /tmp/sslfile.lst")
                      .arg(dir, 0).arg(m_ext192, 0);
    printf("cmd: %s\n", QTextCodec::codecForName("GBK")->fromUnicode(cmd).data());
    system(QTextCodec::codecForName("GBK")->fromUnicode(cmd).data());
    QFile f(QString("/tmp/sslfile.lst"));
    QString line;
    if (f.exists()) {
        f.open(IO_ReadOnly);
        while (!f.atEnd() && m_state204 != 3 && f.readLine(line, 1024) != -1) {
            line = QTextCodec::codecForLocale()->toUnicode(
                       line.replace(QRegExp(QString("\n"), TRUE, FALSE),
                                    QString()).toLatin1().constData());
            m_info180 = getShortPathInfo(line);
            emit oneFileHaveFound(line);
            qApp->processEvents();
        }
        f.close();
    }
}

/* ------------------------------------------------------------------ */
/* Round 8aq — the small-method batch (the field decode: +172 the
 * info QLabel, +176 the layout holder, +180/+184 the QString pair,
 * +196/+200 the timer ids, +204 the state — initUI @0x44ddf0 builds
 * the label: the new(228) QLabel @0x44e0a8, setAlignment vslot 21,
 * setFixedWidth(185) @0x44e108, the new(88) QVBoxLayout(this,10,8)
 * @0x44e130 → +176). Round 8as landed searchDir/getShortPathInfo
 * (above). PENDING: initUI/C1/the dtors. */

void NK2SearchFileDialog::showEvent(QShowEvent* e)
{
    /* vendor @0x44db10 (100 B): QTimer::singleShot(10, this,
     * SLOT(run())) @0x44db30-0x44db4c — the search kicks off 10 ms
     * after the show ('1run()' @0x5ccdb0 — the meta-object resolves
     * it; run() is a slot); then the TAIL QWidget::showEvent via
     * [0x645db8] (probe: 0x2ba5cef8 = QWidget::showEvent). */
    QTimer::singleShot(10, this, SLOT(run()));
    QWidget::showEvent(e);
}

void NK2SearchFileDialog::closeEvent(QCloseEvent* e)
{
    /* vendor @0x44db74 (28 B): the PURE tail QDialog::closeEvent via
     * [0x647794] (probe: 0x2b9ad9f0 = QDialog::closeEvent). */
    QDialog::closeEvent(e);
}

void NK2SearchFileDialog::stop()
{
    /* vendor @0x44db90 (132 B): puts("void NK2SearchFileDialog::
     * stop(void)") @0x44dbb0-0x44dbc0 (the string @0x5ccdb8 — the
     * VENDOR DEBUG PRINT, quirk, literal); the state machine:
     * state(+204) == 1 → state = 3 (0x44dbe4-0x44dbe8) and return;
     * state == 3 (the != 1 fall-through) → return; state == 0 or 2
     * → the TAIL vtable[102] = QDialog::reject (0x44dbfc-0x44dc10 —
     * the QDialog slots: 100=done, 101=accept, 102=reject). */
    puts("void NK2SearchFileDialog::stop(void)");
    if (m_state204 == 0 || m_state204 == 2)
        reject();
    else if (m_state204 == 1)
        m_state204 = 3;
}

void NK2SearchFileDialog::keyPressEvent(QKeyEvent* e)
{
    /* vendor @0x44dc14 (72 B): if (!e) return (the guard @0x44dc20 —
     * defensive, documented); the key field ([e+16] ushort @0x44dc2c);
     * key == 4096 = Key_Escape → the TAIL stop() (the direct
     * [gp-27528] symbol @0x44dc28); else the TAIL QDialog::
     * keyPressEvent (the stub @0x44dc34). */
    if (!e)
        return;
    if (e->key() == Qt::Key_Escape)
        stop();
    else
        QDialog::keyPressEvent(e);
}

void NK2SearchFileDialog::updateInfo()
{
    /* vendor @0x44dc5c (212 B): if ([+180] == [+184]) return (the
     * operator!= @0x44dc80 + the bnez @0x44dca8 — the equal path is
     * the plain epilogue, NO processEvents); [+184] = [+180] (the
     * operator= @0x44dcc8); the label@+172: vtable[113](label,
     * [+180]) — QLabel's vtable (524 B — slot 113 WITHIN range) —
     * **slot 113 = QLabel::setText** (libqte .rel.dyn: _ZTV6QLabel+8+
     * 452 → R_MIPS_REL32 QLabel::setText); then label->update()
     * @0x44dcf4-0x44dd00; then the TAIL QApplication::processEvents
     * @0x44dd10-0x44dd28 (the a0 = [saveRecentToFile-code-bytes] load
     * @0x44dd18 = a harmless artifact — processEvents takes no args;
     * the [0x645700] slot = saveRecentToFile's address). */
    if (!(m_info180 != m_shown184))   /* the vendor calls operator!= */
        return;
    m_shown184 = m_info180;
    m_label172->setText(m_info180);
    m_label172->update();
    qApp->processEvents();   /* the vendor tails the MEMBER
                              * processEvents with a junk this (the
                              * a0 = saveRecentToFile-code-bytes load
                              * @0x44dd18 — harmless: the member never
                              * derefs this) — qApp->processEvents()
                              * is the clean equivalent */
}

void NK2SearchFileDialog::timerEvent(QTimerEvent* e)
{
    /* vendor @0x44dd30 (192 B): if (!e) return (the guard @0x44dd4c);
     * the timerId ([e+12] @0x44dd54); timerId == [+196] → the TAIL
     * updateInfo (the direct symbol @0x44dd5c, 0x44ddd0); timerId ==
     * [+200] → 0x44dd94: if (state == 2) { killTimers() (the stub
     * @0x44dd9c — a0 = this rides harmlessly); the TAIL vtable[101]
     * = QDialog::accept (0x44ddb0-0x44ddc8) } else the TAIL
     * QObject::timerEvent; any other id → the TAIL QObject::timerEvent
     * via [0x6455f8] (probe: 0x2ba09a3c = QObject::timerEvent). */
    if (!e)
        return;
    if (e->timerId() == m_timer196) {
        updateInfo();
    } else if (e->timerId() == m_timer200 && m_state204 == 2) {
        killTimers();
        accept();
    } else {
        QObject::timerEvent(e);
    }
}