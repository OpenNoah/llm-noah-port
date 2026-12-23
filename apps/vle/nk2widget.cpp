/* NK2Widget — round 8eF reconstruction. Decoded from the vendor bin/VLE
 * (addresses below are vendor .text VAs; gp = 0x64c6e0; the vendor's
 * imported calls go through the indexed-stub resolver — see notes §11 and
 * the vtable-encoding correction in nk2widget.h).
 *
 * The QWidget-based twin of NK2Dialog: the titlebar machinery is NK2Dialog's
 * (byte-size-identical vendor copies — the bodies below mirror
 * nk2dialog.cpp with NK2Widget's members), PLUS the dialog protocol
 * (done/accept/reject) re-implemented on the widget base.
 *
 * Member offsets observed in the vendor object: +200 flags, +204 btnBase,
 * +208 customBar, +212 centralLayout, +216 state, +220 caption, +224
 * execResult.
 *
 * The vendor's keyPressEvent checks e->key() against 4096/4100 — the same
 * NP1000/QWS hardware-key mapping as NK2Dialog. Reproduced numerically. */

#include "nk2widget.h"
#include "nk2skinbutton.h"
#include "mytoolbar.h"

#include <qapplication.h>
#include <qlayout.h>
#include <qfontmetrics.h>
#include <qevent.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>   /* QTLWExtra::qwsManager */

#include <string.h>   /* strcmp */

/* ------------------------------------------------------------------ */
/* construction / destruction */
/* ------------------------------------------------------------------ */

NK2Widget::NK2Widget(QWidget *parent, const char *name,
                     unsigned long flags, uint f)
    /* vendor @0x45690c: NMQWidget(parent, name, f, !(flags & 1)) — the
     * ctor's uint param bit0 inverts into the interface's hasTaskBar (the
     * 4th param f goes to NMQWidget's WFlags). */
    : NMQWidget(parent, name, f, (flags ^ 1) & 1),
      m_flags(flags),            /* +200 */
      m_centralLayout(0)         /* +212 */
{
    /* m_caption (+220): the vendor copies the lazily shared-null QString
     * (via zero slot [0x6467D4] — §9c; NK2Dialog's code used the RESOLVED
     * slot) — QString's default ctor yields the same shared-null state. */
    /* m_inLoop (+216 bit0): NOT initialised by the vendor ctor — initUI clears
     * bit0 of the uninitialised member (kept verbatim there). */
    initUI();                    /* vendor @0x456074 via direct addr 0x456074 */
}

NK2Widget::~NK2Widget()
{
    /* vendor D0/D1/D2 @0x456300/0x4564a0/0x45662c (416/396/396 B — our
     * build's D0 = 416 B, same shape): virtual-delete the toolbar + layout
     * (vtable slot 1 = the deleting dtor), release m_caption (inlined Qt2
     * shared-null release — automatic via the QString member), then the
     * NMQWidget base dtor. */
    if (m_customBar) {
        delete m_customBar;
        m_customBar = 0;
    }
    if (m_centralLayout) {
        delete m_centralLayout;
        m_centralLayout = 0;
    }
}

/* ------------------------------------------------------------------ */
/* initUI @0x456074 (652 B) */
/* ------------------------------------------------------------------ */

void NK2Widget::initUI()
{
    m_execResult = 0;                                /* +224 — vendor: the
                                                        hoisted `sw zero,224`
                                                        delay slot at the top */

    /* wFlags shaping (vendor manipulates widget_flags@+60 raw; the bit
     * tests are WType_Popup/WType_Desktop exactly): */
    if (m_flags & WType_Popup)                    /* bit 2 */
        setWFlags(WStyle_Minimize);               /* 512, via vtable slot 94 */
    else
        clearWFlags(WStyle_Minimize);                    /* &= ~512 (li -513) */
    if (m_flags & WType_Desktop)                  /* bit 3 */
        setWFlags(WStyle_ContextHelp);            /* 16384 */
    else
        clearWFlags(WStyle_ContextHelp);                  /* &= ~16384 (li -16385) */

    m_inLoop = 0;                                 /* +216: vendor clears bit0 (li -2 = ~1; was misread as ~2, 2026-12-18)
                                                     of the (uninitialised)
                                                     member — kept verbatim
                                                     (NK2Dialog does this in
                                                     its ctor instead) */

    /* qApp: the vendor loads it through .got [0x645710] (-28624(gp) at
     * @0x4560dc), as NK2Dialog does. ([0x645720], cited here before,
     * is QFileInfo::exists; 2026-12-19.) */
    m_btnBase = 0;                                /* +204 — stored in the
                                                     connect's delay slot */

    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));

    QFont f = font();                             /* vendor: raw +104 copy */
    f.setPointSize(12);
    setFont(f);                                   /* vtable slot 23 */

    m_customBar = new MyToolBar(0, 0);            /* +208; vendor new(164) */
    m_customBar->hide();                          /* vendor: MyToolBar vtable
                                                     slot 40 (= hide) */
    connect(m_customBar, SIGNAL(widgetChildInserted(QWidget *)),
            this, SLOT(titleBarChildInserted(QWidget *)));
    connect(m_customBar, SIGNAL(widgetChildRemoved(QWidget *)),
            this, SLOT(titleBarChildRemoved(QWidget *)));
    m_customBar->setCanAddCustom(0);
    QTimer::singleShot(50, this, SLOT(repaintTitleBar()));
}

/* ------------------------------------------------------------------ */
/* caption machinery (NK2Dialog's bodies — byte-size-identical vendor
 * copies). The vendor's connect strings carry a digit prefix
 * ("2widgetChildInserted..." etc.): that is Qt's SIGNAL()/SLOT() member
 * code, NOT a string-table artefact. The old plain names made every
 * connect/disconnect/singleShot here fail at run time (fixed 2026-12-18). */
/* ------------------------------------------------------------------ */

void NK2Widget::setCaption(const QString &c)
{
    /* vendor @0x457228 (72 B): m_caption = c (+220); tail resetCaption().
     * NOTE: no base-call — QWidget::setCaption is NOT invoked here. */
    m_caption = c;
    resetCaption();
}

void NK2Widget::resetCaption()
{
    /* vendor @0x456a60 (1392 B — NK2Dialog's 1392): elide the caption to
     * the width budget with "..." until it fits. Budget = width() -
     * 22*customButtons - 44. */
    QFont f = font();
    f.setPointSize(16);
    QFontMetrics fm(f);
    QString s = m_caption;
    int budget = width() - (GetCustomButtons() + 2) * 22;   /* 22 px per title button */
    int len = s.length();                 /* vendor: QStringData::len @+12 */
    while (budget < fm.width(s, -1) && len > 0) {
        len--;
        s = m_caption.left(len) + "...";
    }
    /* vendor: tail call through the .got entry for QWidget::setCaption
     * (exact; 2026-12-19). */
    QWidget::setCaption(s);
}

void NK2Widget::repaintTitleBar()
{
    /* vendor @0x455e48 (360 B): posts a paint event for the 24-px strip
     * above the client area, (0,-24)..(width-1,-1), not erased, to the
     * window's QWS decoration manager (QTLWExtra::qwsManager, topData()
     * +40). Ours posted an empty rect (bottom -26), erased, to this
     * (2026-12-19). */
    SetCustomButtons(m_customBar->buttonChildNum());
    QWSManager* mgr = topData()->qwsManager;
    QPaintEvent* ev = new QPaintEvent(QRect(0, -24, width(), 24), FALSE);
    QApplication::postEvent(mgr, ev);
}

/* ------------------------------------------------------------------ */
/* titlebar child tracking (connect targets — the vendor's moc slots) */
/* ------------------------------------------------------------------ */

void NK2Widget::titleBarChildInserted(QWidget *w)
{
    /* vendor @0x45711c (268 B — NK2Dialog's 268) */
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0) {
        ((NK2SkinButton *)w)->setCaptionButton(true);
        connect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    }
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

void NK2Widget::titleBarChildRemoved(QWidget *w)
{
    /* vendor @0x457024 (248 B — NK2Dialog's 248) */
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0)
        disconnect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

/* ------------------------------------------------------------------ */
/* WindowDecorationInterface button plumbing (NK2Dialog's bodies) */
/* ------------------------------------------------------------------ */

int NK2Widget::buttonNo(WindowDecorationInterface::Button b) const
{
    /* vendor @0x455900 (152 B, const — NK2Dialog's 152): maps the Button
     * enum to a child index; out-of-range → 0. GetCustomButtons rides the
     * interface sub-object (this+156). */
    int n = b - 4;          /* kept in a register (vendor s1) */
    if ((unsigned)n < 16) {
        if (n < m_btnBase)
            return m_btnBase - n - 1;
        return m_btnBase + GetCustomButtons() - n - 1;
    }
    return 0;
}

QImage NK2Widget::GetButtonImage(WindowDecorationInterface::Button b,
                                 int state) const
{
    /* vendor @0x455ba8 (500 B — NK2Dialog's 436): the Dialog version PLUS a
     * validity guard. The vendor's NK2SkinButton::pixmap() returns QPixmap*;
     * the assignment happens only when pm && pm->data && pm->data->width
     * ([[pm+12]+4]) — and the vendor calls pixmap() TWICE (once for the
     * check, once for the assign); reproduced since 2026-12-18 ([pm+12]/[data+4] = the
     * vendor-patched QPixmap::isNull()). */
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonImage(b, state);   /* base call laid out first */
    QImage img;          /* constructed before the lookup */
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn) {
        NK2SkinButton::E_STATE which =
            btn->testWState(WState_Disabled)
                ? NK2SkinButton::ES_State2
                : ((state ^ 3) == 0 ? NK2SkinButton::ES_State1
                                    : NK2SkinButton::ES_State0);
        QPixmap* pm = btn->pixmap(which);
        if (pm && !pm->isNull())                /* vendor: pixmap() twice */
            img = *btn->pixmap(which);
    }
    img.setAlphaBuffer(true);
    return img;
}

void NK2Widget::ButtonClicked(WindowDecorationInterface::Button b)
{
    /* vendor @0x455fb0 (196 B — NK2Dialog's 196): in-range buttons
     * synthesise a click on the skin button — unless it is disabled. */
    if ((unsigned)(b - 4) >= 16) {
        NMTitleButtonsInterface::ButtonClicked(b);   /* tail call laid out first */
        return;
    }
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn && !btn->testWState(WState_Disabled))
        btn->click(QPoint(0, -1));
}

int NK2Widget::GetButtonWidth(WindowDecorationInterface::Button b)
{
    /* vendor @0x455a88 (288 B — NK2Dialog's 288): custom path only when
     * customButtons > 0 and the button is in range and the skin button +
     * its normal pixmap exist (the vendor reads the width as
     * [[pm+12]+4] — approximated as QPixmap::width()). Otherwise delegate. */
    if (GetCustomButtons() > 0 && (unsigned)(b - 4) < 16) {
        NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
        if (btn) {
            QPixmap* pm = btn->pixmap(NK2SkinButton::ES_State0);
            if (pm)
                return pm->width();   /* no isNull() test: a null pixmap gives 0 */
        }
    }
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int NK2Widget::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    /* vendor @0x4554a4 (8 B): HARDCODED `return 2` (jr ra; li v0,2) — the
     * same value libqpe's base returns (libqpe.so @0x13e25c: li v0,2;
     * jr ra). NK2Dialog's version delegates instead. Delegation is
     * behaviourally identical here. */
    (void)b;
    return 2;   /* the vendor returns 2 directly (8 B; the base also
                   returns 2), 2026-12-18 */
}

QString NK2Widget::GetButtonTip(WindowDecorationInterface::Button b)
{
    /* vendor @0x455998 (240 B — NK2Dialog's 240, sret QString). In-range:
     * the skin button's text; null skin button → QString(). */
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonTip(b);   /* base call laid out first */
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn)
        return btn->text();
    return QString();
}

/* ------------------------------------------------------------------ */
/* the dialog protocol, re-implemented on the widget base */
/* ------------------------------------------------------------------ */

void NK2Widget::done(int r)
{
    /* vendor @0x455588 (184 B): hide() via vtable[40] (VIRTUAL — reaches
     * this class's hide override), m_execResult = r (+224), then the
     * quit condition `if ([[0x645F60]] == this) qApp->quit()` — AUDIT
     * 2026-12-18: 0x645F60 is a loader-bound global .got entry →
     * dynsym = QApplication::main_widget (UND OBJECT), i.e. the inline
     * qApp->mainWidget(); §9c's "zero slot, dead — OMITTED" was wrong
     * and the condition is now REPRODUCED — then
     * `if (wFlags & WDestructiveClose) delete this` — the vendor's
     * vtable[1] tail-call = D0, the deleting dtor. */
    hide();
    m_execResult = r;
    if (qApp->mainWidget() == this)
        qApp->quit();
    if (getWFlags() & WDestructiveClose)
        delete this;
}

void NK2Widget::accept()
{
    /* vendor @0x4554dc (24 B): tail-call vtable[100] = done(1). */
    done(1);
}

void NK2Widget::reject()
{
    /* vendor @0x4554f4 (24 B): tail-call vtable[100] = done(0). */
    done(0);
}

/* ------------------------------------------------------------------ */
/* events */
/* ------------------------------------------------------------------ */

void NK2Widget::keyPressEvent(QKeyEvent *e)
{
    /* vendor @0x4557fc (228 B): the 4096/4100 key checks (NP1000/QWS
     * hardware codes — same as NK2Dialog), close(false) via vtable[51]
     * (= QWidget::close(bool)), qApp->quit() if m_flags bit6 (0x40 =
     * quit-on-Esc; qApp through .got), then the base chain through .got
     * [0x646FC0] = QWidget::keyPressEvent (exact; such entries are zero
     * in the file because the loader fills them; 2026-12-19). */
    if (!e)
        return;
    if (e->key() == 4096 || e->key() == 4100) {
        close(false);
        if (m_flags & 0x40)
            qApp->quit();
    }
    NMQWidget::keyPressEvent(e);
}

void NK2Widget::resizeEvent(QResizeEvent *e)
{
    /* vendor @0x456fd0 (84 B): resetCaption(); then the base chain
     * through .got [0x64530C] = QWidget::resizeEvent (exact; 2026-12-19). */
    resetCaption();
    NMQWidget::resizeEvent(e);
}

void NK2Widget::closeEvent(QCloseEvent *e)
{
    /* vendor @0x455738 (196 B): qDebug FIRST (the vendor's quirk —
     * NK2Dialog's closeEvent has no log), then the base chain via zero
     * slot [0x646AD8] (§9c), then the disconnect (mirror of initUI's
     * connect; qApp via zero slot), then the state/exit_loop (qApp via
     * zero slot). NOTE: m_state &= ~1 executes only inside the bit0
     * branch (vendor quirk — same structure as hide()). */
    qDebug("NK2Widget::closeEvent(QCloseEvent *ev)");
    NMQWidget::closeEvent(e);
    disconnect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
}

void NK2Widget::hide()
{
    /* vendor @0x45550c (124 B): base chain through .got [0x646230] =
     * QWidget::hide (exact),
     * then the state-bit maintenance + exit_loop (qApp via zero slot).
     * m_state &= ~1 only inside the bit0 branch (vendor quirk). */
    NMQWidget::hide();
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
}

/* ------------------------------------------------------------------ */
/* misc */
/* ------------------------------------------------------------------ */

void NK2Widget::setCentralWidget(QWidget *w)
{
    /* vendor: UNSYMBOLIZED @0x455640 (248 B — NK2Window's unsymbolized
     * copy @0x4378e0 is the same size): lazy QHBoxLayout(this, 0, -1, 0)
     * into +212, then addWidget(w, 0, 0). Same as NK2Dialog's. */
    if (!w)
        return;
    if (!m_centralLayout)
        m_centralLayout = new QHBoxLayout(this, 0, -1, 0);
    m_centralLayout->addWidget(w, 0, 0);
}

MyToolBar *NK2Widget::customBar() const
{
    /* vendor: UNSYMBOLIZED @0x4554d0 (8 B): return [+208]. */
    return m_customBar;
}

/* The vendor's two remaining unsymbolized methods are dead (no callers —
 * referenced only from the .pdr loader descriptors) and skipped:
 *  - @0x4554ac (36 B): `if (!(m_flags & 0x40)) m_flags |= 0x40;` — the
 *    quit-on-Esc setter (the bit keyPressEvent checks).
 *  - @0x4558e0 (28 B): `m_customBar->setChildNo(o, no)` wrapper. */

