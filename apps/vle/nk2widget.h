#ifndef NK2WIDGET_H
#define NK2WIDGET_H

/* NK2Widget — the NK2 framework's QWidget-based window base (suite-wide:
 * statically linked into the virtuallab binaries). Decoded from the vendor
 * bin/VLE in round 8eF (2026-12-17); full analysis in np1501/notes/16-vle.md
 * §38dp. The QWidget-based twin of NK2Dialog (nk2dialog.h): the SAME titlebar
 * machinery (initUI/resetCaption/repaintTitleBar/buttonNo/GetButton-x/
 * ButtonClicked/titleBarChild-x/setCaption — byte-size-identical vendor
 * copies)
 * PLUS the dialog protocol (done/accept/reject) re-implemented on a widget
 * base — NMQWidget (libqpe: QWidget + NMTitleButtonsInterface) has no QDialog.
 *
 * Chain: NK2Widget : NMQWidget (opie-vendor/library) : QWidget +
 * NMTitleButtonsInterface (secondary base @+156 in this build — the vendor's
 * Thn156 thunks; NK2Dialog's sat @+168).
 *
 * Vendor object map (round 8eF decode): +200 m_flags, +204 m_btnBase,
 * +208 m_customBar, +212 m_centralLayout, +216 m_inLoop (bit0), +220 m_caption,
 * +224 m_execResult. Our layout follows declaration order (offsets not
 * load-bearing — nk2dialog.h precedent).
 *
 * Vendor vtable (_ZTV9NK2Widget @0x63e460, 524 B = 131 entries):
 *   [0..109]   primary: 2 header + 108 virtuals = the 100 QWidget-chain
 *              slots + done(100)/accept(101)/reject(102) + FIVE REDUNDANT
 *              primary slots duplicating the interface overrides
 *              (GetButtonImage/GetButtonIntervalWidth/GetButtonTip/
 *              GetButtonWidth/ButtonClicked @103-107) — the same build
 *              artefact NK2Dialog's vtable has (nk2dialog.h: the app-side
 *              header exposed the interface virtuals differently than
 *              libqpe's). A standard conforming build emits 504 B (126
 *              entries: no redundant primary slots); dispatch is identical,
 *              the extra vendor slots are inert.
 *   [110..120] QPaintDevice secondary (offset-to-top -36 baked @0x63e618).
 *   [121..130] NMTitleButtonsInterface secondary (offset-to-top -156 baked
 *              @0x63e644; ~D1/~D0 thunks + GetButtonImageSrc (libqpe import)
 *              + the five overrides as Thn156 thunks).
 * vptr convention verified from the ctor: [this+0] = vtable+8, [this+36] =
 * QPD-secvt+8, [this+156] = iface-secvt+8 (the +36 solve, §38dl).
 *
 * VENDOR VTABLE ENCODING (round 8eF correction — supersedes the earlier
 * "zero vtable slots" reading): the vendor's vtables are COMPLETE. Local
 * (statically linked) implementations are baked as raw addresses with NO
 * relocation (D0/D1, metaObject, className, initMetaObject, setCaption,
 * hide, keyPressEvent, resizeEvent, closeEvent, done, accept, reject, the
 * GetButton* overrides, the thunks...); imports (libqte/libqpe: event,
 * eventFilter, setName, the QWidget setters, NMQWidget::event,
 * GetButtonImageSrc...) carry R_MIPS_REL32 relocations and are ZERO in the
 * file — the vendor's loader fills them at load time (the §9c mechanism).
 * The truly-zero §9c artifacts are the GOT DATA slots the code references
 * (below), not the vtables.
 *
 * Base calls (corrected 2026-12-19): hide()/closeEvent()/keyPressEvent()/
 *    resizeEvent() chain to QWidget::hide/closeEvent/keyPressEvent/
 *    resizeEvent through global .got entries ([0x646230]/[0x646AD8]/
 *    [0x646FC0]/[0x64530C]); these are zero in the file because the
 *    loader fills them. qApp is the .got entry [0x645710], and done()'s
 *    [[0x645F60]] is QApplication::main_widget (qApp->mainWidget()), now
 *    reproduced. Our calls bind to the same targets (exact).
 *    [AUDIT 2026-12-18 — SUPERSEDED: these are NOT dead slots. Every .got
 *    entry at index >= DT_MIPS_LOCAL_GOTNO (101) is a GLOBAL entry for
 *    dynsym[13 + idx - 101], bound by ld.so at load time with no
 *    relocation; a 0 file value just means "UND, no lazy stub". Resolved:
 *    [0x646230]=QWidget::hide, [0x646AD8]=QWidget::closeEvent,
 *    [0x646FC0]=QWidget::keyPressEvent, [0x64530C]=QWidget::resizeEvent
 *    (the bases called here — equivalent); [0x645F60] =
 *    QApplication::main_widget → done()'s quit check is now REPRODUCED;
 *    the "[0x645720] qApp" reading is a transcription slip — the
 *    vendor's qApp slot is [0x645710] ([0x645720] = QFileInfo::exists).
 *    See np1501/audit/README.md (2026-12-18 VLE audit).]
 *  - done(): hide() via vtable[40] (virtual), m_execResult = r, then
 *    `if (wFlags & WDestructiveClose) delete this` — the vendor's vtable[1]
 *    tail-call = D0 (the deleting dtor; our build's D0 = 416 B, same shape).
 *    m_execResult is written but never read in-class (NK2Widget has no
 *    exec() — NK2Dialog's exec machinery is absent here).
 *  - GetButtonIntervalWidth: the vendor HARDCODES `return 2` (8 B: jr ra;
 *    li v0,2) — the same value libqpe's base returns (verified: libqpe.so
 *    @0x13e25c = li v0,2; jr ra). We delegate (behaviourally identical).
 *  - GetButtonImage (500 B vs NK2Dialog's 436): the vendor adds a validity
 *    guard the Dialog version lacks — the vendor's NK2SkinButton::pixmap()
 *    returns QPixmap*, and the assignment happens only when
 *    pm && pm->data && pm->data->width ([[pm+12]+4]; the vendor calls
 *    pixmap() TWICE — once for the check, once for the assign). Approximated
 *    with a single by-value fetch + isNull()/width() guard.
 *  - The vendor's connect strings carry a digit prefix ("2aboutToQuit()",
 *    "1close()", "2widgetChildInserted(QWidget *)", ...). CORRECTED
 *    2026-12-18: the digit is Qt's SIGNAL()/SLOT() member-type code
 *    (qobjectdefs.h), which QObject::connect requires and strips. It is not
 *    an artefact. The plain names used before made every such connect fail
 *    (qobject.cpp:1517 check_signal_macro). The sources now use
 *    SIGNAL()/SLOT() with the vendor's exact spelling.
 *  - The vendor's NK2Widget::className()/staticMetaObject reference the
 *    string 'NK2TabBar' (0x5D3524) instead of 'NK2Widget' — a vendor
 *    string-table offset bug (NK2TabBar's moc data is adjacent in the packed
 *    blob; the metaobject's slot strings + superclass 'NMQWidget' are
 *    correct). Our build emits 'NK2Widget' (standard moc). No observable
 *    effect (className() on NK2Widget instances is unused in the app).
 *  - The vendor's moc slot table lists SIX slots in order: repaintTitleBar,
 *    done(int), accept(), reject(), titleBarChildInserted, titleBarChild
 *    Removed — done/accept/reject are declared as slots here (NK2Dialog
 *    inherits them from QDialog's moc). Declared accordingly below.
 *  - m_inLoop (m_state bit0) is NOT initialised by the vendor ctor (initUI clears it in
 *    the uninitialised member — kept verbatim, nk2dialog.h precedent).
 *  - Four vendor methods are UNSYMBOLIZED (no dynsym entry — the vendor's
 *    linker dropped them; referenced only from the .pdr loader descriptors):
 *    setCentralWidget @0x455640 (248 B — lazy QHBoxLayout, same as
 *    NK2Dialog's), the customBar() getter @0x4554d0 (8 B), a flag setter
 *    @0x4554ac (36 B: m_flags |= 0x40 — the quit-on-Esc bit keyPressEvent
 *    checks) and a setChildNo wrapper @0x4558e0 (28 B:
 *    m_customBar->setChildNo(...)). We implement setCentralWidget +
 *    customBar() (the NK2Dialog API surface); the flag setter + the
 *    setChildNo wrapper are dead (no callers) and skipped — documented here.
 *  - NK2Window (_ZTV9NK2Window @0x63ce20, same 131-entry shape) is a SIBLING
 *    class (its own done/accept/reject/hide/... copies + taskbarIsVisible),
 *    NEVER INSTANTIATED in the vendor binary (no ctor symbol; its vtable's
 *    GOT slot 0x647340 has no .text reader) — separate round. */

#include "nmqwidget.h"
#include "mytoolbar.h"

class NK2SkinButton;
class QBoxLayout;

class NK2Widget : public NMQWidget
{
    Q_OBJECT
public:
    NK2Widget(QWidget *parent = 0, const char *name = 0,
              unsigned long flags = 0, uint f = 0);
        /* vendor @0x45690c (340 B — C2 only): the param-3 type =
         * **unsigned long** (the mangling `_ZN9NK2WidgetC2EP7QWidget
         * PKcmj` — `m` = ulong, `j` = uint — round 8eR fix: the 8eF
         * `uint flags` mangled `...PKcjj` — a mismatch vs the vendor's
         * `...PKcmj`; the o32 ABI identical (both 4-byte args) — the
         * body's truncation (m_flags = flags) + !(flags & 1) unchanged) */
    ~NK2Widget();

public slots:                  /* the vendor's six, in moc order */
    void repaintTitleBar();

protected slots:               /* vendor moc access 1 */
    virtual void done(int);
    virtual void accept();
    virtual void reject();

private slots:                 /* vendor moc access 0 */
    void titleBarChildInserted(QWidget *);
    void titleBarChildRemoved(QWidget *);

public:
    /* NMTitleButtonsInterface overrides (NK2Dialog's set, byte-identical
     * vendor bodies except GetButtonImage/GetButtonIntervalWidth — see the
     * header notes). */
    /* Declaration order = the vendor's primary-vtable order (+408..+436:
     * done, accept, reject from the slots block above, then Image,
     * IntervalWidth, Tip, Width, Clicked; fixed 2026-12-18). */
    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual int     GetButtonWidth(WindowDecorationInterface::Button);
    virtual void    ButtonClicked(WindowDecorationInterface::Button);

    /* the dialog protocol, re-implemented on the widget base (the vendor's
     * moc lists them as slots — declared so below) */

    virtual void setCaption(const QString &);
    virtual void hide();

    void initUI();
    void resetCaption();
    void setCentralWidget(QWidget *);   /* vendor: unsymbolized @0x455640 */
    MyToolBar *customBar() const;       /* vendor: unsymbolized @0x4554d0 */
    int  buttonNo(WindowDecorationInterface::Button) const;


protected:
    virtual void keyPressEvent(QKeyEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);

    uint        m_flags;          /* vendor +200: bit2 = WType_Popup-ish,
                                     bit3 = WType_Desktop-ish,
                                     bit6 (0x40) = quit-app on Esc-close */
    int         m_btnBase;        /* vendor +204: 0 in initUI; buttonNo base */
    MyToolBar  *m_customBar;      /* vendor +208 */
    QBoxLayout *m_centralLayout;  /* vendor +212: lazy QHBoxLayout */
    uint        m_inLoop : 1;     /* vendor +216 bit0 = inside the (absent)
                                     exec loop; a bitfield (see nk2window.h) */
    QString     m_caption;        /* vendor +220 */
    int         m_execResult;     /* vendor +224: done()'s result — written,
                                     never read in-class (no exec()) */
};

#endif /* NK2WIDGET_H */