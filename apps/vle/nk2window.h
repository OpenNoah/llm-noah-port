#ifndef NK2WINDOW_H
#define NK2WINDOW_H

/* NK2Window — the NK2 framework's OTHER QWidget-based window base (suite-
 * wide). Decoded from the vendor bin/VLE in round 8eG (2026-12-17); full
 * analysis in np1501/notes/16-vle.md §38dq. NK2Window is NK2Widget's SIBLING
 * (nk2widget.h): both derive from NMQWidget (libqpe: QWidget +
 * NMTitleButtonsInterface @+156), and NK2Window's method set is NK2Widget's
 * BYTE-SIZE-IDENTICAL copy (done/accept/reject/hide/closeEvent/keyPressEvent/
 * resizeEvent/setCaption/resetCaption/repaintTitleBar/buttonNo/GetButton-x/
 * ButtonClicked/titleBarChild-x/initUI — all the same sizes) PLUS one extra
 * method: taskbarIsVisible(). NK2Window is the QDialog-protocol twin that
 * NK2Dialog has; NK2Widget is the QWidget-protocol twin.
 *
 * **NK2Window IS NEVER INSTANTIATED in the vendor binary** (round 8eG
 * finding): it has NO ctor symbol (the implicit inline ctor is emitted only
 * at use sites — there are none) and its vtable's GOT slot 0x647340 (baked
 * 0x63ce20) has NO .text reader (the only file refs are the dynsym entry +
 * the slot itself). The vtable/methods exist because the key function (the
 * virtual dtor) forces emission. → To match the vendor's symbol surface, the
 * ctor is declared INLINE here (mirroring NK2Widget's signature, documenting
 * the intended interface) so NO out-of-line ctor symbol is emitted; the dtor
 * is out-of-line (the vendor emits D0 @0x4385a0 416 B + D1 @0x438740 396 B).
 *
 * Vendor object map: IDENTICAL to NK2Widget's (+200 m_flags, +204 m_btnBase,
 * +208 m_customBar, +212 m_centralLayout, +216 m_inLoop (bit0), +220 m_caption,
 * +224 m_execResult) — verified: taskbarIsVisible reads +200, setCaption
 * writes +220, done reads/writes +224/+60.
 *
 * Vendor vtable (_ZTV9NK2Window @0x63ce20, 524 B = 131 entries): the SAME
 * shape as NK2Widget's (nk2widget.h has the full layout + the vtable-encoding
 * explanation — locals baked raw, imports R_MIPS_REL32 loader-filled):
 * primary [0..109] (100 QWidget-chain + done(100)/accept(101)/reject(102) +
 * five redundant interface-duplicate slots [105-109]) + QPD secondary
 * [110..120] (offset -36 baked) + interface secondary [121..130] (offset
 * -156 baked). NK2Window's OWN done/accept/reject/GetButton-x/thunks are
 * baked at [102-109]/[112-113]/[123-130] (its own copies, not NK2Widget's).
 *
 * The same §9c "zero-slot" calls (AUDIT 2026-12-18: loader-bound imports,
 * not artifacts — see nk2widget.h; done()'s quit check now reproduced),
 * the digit-prefixed connect strings, the
 * WDestructiveClose→delete-this done(), the `return 2`
 * GetButtonIntervalWidth and the GetButtonImage validity guard as NK2Widget
 * (nk2widget.h) — all reproduced-as-intent + documented there. The vendor's
 * moc slot table lists the SAME six slots as NK2Widget's (repaintTitleBar,
 * done(int), accept(), reject(), titleBarChildInserted, titleBarChildRemoved;
 * staticMetaObject @0x5ae248, 692 B — the same size).
 *
 * Documented deviation: the vendor's NK2Window has D0+D1 (+thunks) but NO
 * separate D2 symbol (NK2Widget has D0/D1/D2) — a linker/emission detail;
 * our build emits what gcc 4.12 emits (skeleton-only extras acceptable). */

#include "nmqwidget.h"
#include "mytoolbar.h"

class NK2SkinButton;
class QBoxLayout;

class NK2Window : public NMQWidget
{
    Q_OBJECT
public:
    /* INLINE (never instantiated in the vendor → no out-of-line ctor symbol;
     * mirrors NK2Widget's signature to document the intended interface). */
    NK2Window(QWidget *parent = 0, const char *name = 0,
              uint flags = 0, uint f = 0)
        : NMQWidget(parent, name, f, !(flags & 1))
    {
        m_flags = flags;         /* +200 */
        m_centralLayout = 0;     /* +212 */
        initUI();
    }

    ~NK2Window();                /* vendor D0 @0x4385a0 / D1 @0x438740 */

    bool taskbarIsVisible();     /* vendor @0x437730 (20 B): !(m_flags & 1) —
                                    NK2Widget LACKS this; NK2Dialog has it */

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
    /* NMTitleButtonsInterface overrides (NK2Widget's set, byte-identical
     * vendor bodies). */
    /* Declaration order = the vendor's primary-vtable order (+408..+436:
     * done, accept, reject from the slots block above, then Image,
     * IntervalWidth, Tip, Width, Clicked; fixed 2026-12-18). */
    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual int     GetButtonWidth(WindowDecorationInterface::Button);
    virtual void    ButtonClicked(WindowDecorationInterface::Button);

    virtual void setCaption(const QString &);
    virtual void hide();

    void initUI();
    void resetCaption();
    void setCentralWidget(QWidget *);   /* vendor: unsymbolized (NK2Widget's
                                           @0x455640 is the same shape) */
    MyToolBar *customBar() const;       /* vendor: unsymbolized */
    int  buttonNo(WindowDecorationInterface::Button) const;


protected:
    virtual void keyPressEvent(QKeyEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);

    uint        m_flags;          /* +200 */
    int         m_btnBase;        /* +204 */
    MyToolBar  *m_customBar;      /* +208 */
    QBoxLayout *m_centralLayout;  /* +212 */
    uint        m_inLoop : 1;     /* +216 bit0: a bitfield in the vendor. An int
                                     member lets GCC move the m_state store
                                     across the qApp load in hide/closeEvent;
                                     the vendor's does not (2026-12-20) */
    QString     m_caption;        /* +220 */
    int         m_execResult;     /* +224 */
};

#endif /* NK2WINDOW_H */