/* NK2Window — round 8eG reconstruction. Decoded from the vendor bin/VLE
 * (addresses below are vendor .text VAs; gp = 0x64c6e0; the vendor's
 * imported calls go through the indexed-stub resolver — see notes §11 and
 * nk2widget.h's vtable-encoding explanation).
 *
 * NK2Window is NK2Widget's SIBLING (nk2widget.cpp): its method bodies are
 * NK2Widget's byte-for-byte (the same sizes, the same §9c zero-slot cast,
 * the same quirks) with NK2Window's own vendor addresses + one extra method
 * (taskbarIsVisible). The ctor is INLINE in the header (NK2Window is never
 * instantiated in the vendor → no out-of-line ctor symbol — nk2window.h).
 *
 * Member offsets observed in the vendor object: IDENTICAL to NK2Widget's
 * (+200 flags, +204 btnBase, +208 customBar, +212 centralLayout, +216
 * state, +220 caption, +224 execResult). */

#include "nk2window.h"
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
/* destruction (the ctor is inline in the header — nk2window.h) */
/* ------------------------------------------------------------------ */

NK2Window::~NK2Window()
{
    /* vendor D0 @0x4385a0 (416 B) / D1 @0x438740 (396 B) — NK2Widget's dtor
     * shape: virtual-delete the toolbar + layout (vtable slot 1 = the
     * deleting dtor), release m_caption (automatic via the QString member),
     * then the NMQWidget base dtor. */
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
/* initUI @0x438314 (652 B — NK2Widget's 652) */
/* ------------------------------------------------------------------ */

void NK2Window::initUI()
{
    m_execResult = 0;                                /* +224 */

    /* wFlags shaping (widget_flags@+60 raw; WType_Popup=0x4 /
     * WType_Desktop=0x8 exactly): */
    if (m_flags & WType_Popup)                    /* bit 2 */
        setWFlags(WStyle_Minimize);               /* 512, via vtable slot 94 */
    else
        clearWFlags(WStyle_Minimize);                    /* &= ~512 (li -513) */
    if (m_flags & WType_Desktop)                  /* bit 3 */
        setWFlags(WStyle_ContextHelp);            /* 16384 */
    else
        clearWFlags(WStyle_ContextHelp);                  /* &= ~16384 (li -16385) */

    m_inLoop = 0;                                /* +216 */

    /* qApp — the vendor's slot is ZERO (§9c; nk2widget.h): */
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
/* caption machinery (NK2Widget's bodies — byte-size-identical vendor
 * copies). The digit-prefixed connect strings are Qt's SIGNAL()/SLOT()
 * member codes, not an artefact; the old plain names made these connects
 * fail at run time (fixed 2026-12-18). */
/* ------------------------------------------------------------------ */

void NK2Window::setCaption(const QString &c)
{
    /* vendor @0x4394d0 (72 B): m_caption = c (+220); tail resetCaption(). */
    m_caption = c;
    resetCaption();
}

void NK2Window::resetCaption()
{
    /* vendor @0x438d08 (1392 B — NK2Widget's 1392): elide the caption to
     * the width budget with "..." until it fits. */
    QFont f = font();
    f.setPointSize(16);
    QFontMetrics fm(f);
    QString s = m_caption;
    int budget = width() - (GetCustomButtons() + 2) * 22;   /* 22 px per title button */
    int len = s.length();
    while (budget < fm.width(s, -1) && len > 0) {
        len--;
        s = m_caption.left(len) + "...";
    }
    /* vendor: tail call through the .got entry for QWidget::setCaption
     * (exact; 2026-12-19). */
    QWidget::setCaption(s);
}

void NK2Window::repaintTitleBar()
{
    /* vendor @0x4380e8 (360 B): posts a paint event for the 24-px strip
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

void NK2Window::titleBarChildInserted(QWidget *w)
{
    /* vendor @0x4393c4 (268 B — NK2Widget's 268) */
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0) {
        ((NK2SkinButton *)w)->setCaptionButton(true);
        connect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    }
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

void NK2Window::titleBarChildRemoved(QWidget *w)
{
    /* vendor @0x4392cc (248 B — NK2Widget's 248) */
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0)
        disconnect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

/* ------------------------------------------------------------------ */
/* WindowDecorationInterface button plumbing (NK2Widget's bodies) */
/* ------------------------------------------------------------------ */

int NK2Window::buttonNo(WindowDecorationInterface::Button b) const
{
    /* vendor @0x437ba0 (152 B, const — NK2Widget's 152) */
    int n = b - 4;          /* kept in a register (vendor s1) */
    if ((unsigned)n < 16) {
        if (n < m_btnBase)
            return m_btnBase - n - 1;
        return m_btnBase + GetCustomButtons() - n - 1;
    }
    return 0;
}

QImage NK2Window::GetButtonImage(WindowDecorationInterface::Button b,
                                 int state) const
{
    /* vendor @0x437e48 (500 B — NK2Widget's 500): the validity-guarded
     * version (nk2widget.cpp's GetButtonImage comment). */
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

void NK2Window::ButtonClicked(WindowDecorationInterface::Button b)
{
    /* vendor @0x438250 (196 B — NK2Widget's 196) */
    if ((unsigned)(b - 4) >= 16) {
        NMTitleButtonsInterface::ButtonClicked(b);   /* tail call laid out first */
        return;
    }
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn && !btn->testWState(WState_Disabled))
        btn->click(QPoint(0, -1));
}

int NK2Window::GetButtonWidth(WindowDecorationInterface::Button b)
{
    /* vendor @0x437d28 (288 B — NK2Widget's 288) */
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

int NK2Window::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    /* vendor @0x437744 (8 B): HARDCODED `return 2` (= libqpe's base value —
     * nk2widget.cpp's comment). Delegation is behaviourally identical. */
    (void)b;
    return 2;   /* the vendor returns 2 directly (8 B; the base also
                   returns 2), 2026-12-18 */
}

QString NK2Window::GetButtonTip(WindowDecorationInterface::Button b)
{
    /* vendor @0x437c38 (240 B — NK2Widget's 240, sret QString) */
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

void NK2Window::done(int r)
{
    /* vendor @0x437828 (184 B — NK2Widget's 184): hide() via vtable[40]
     * (VIRTUAL), m_execResult = r (+224), the quit condition
     * `if (qApp->mainWidget() == this) qApp->quit()` ([0x645F60] =
     * QApplication::main_widget, loader-bound — AUDIT 2026-12-18; was
     * omitted as a "§9c zero slot"), then `if (wFlags &
     * WDestructiveClose) delete this` (vtable[1] = D0, the deleting dtor). */
    hide();
    m_execResult = r;
    if (qApp->mainWidget() == this)
        qApp->quit();
    if (getWFlags() & WDestructiveClose)
        delete this;
}

void NK2Window::accept()
{
    /* vendor @0x43777c (24 B): tail-call vtable[100] = done(1). */
    done(1);
}

void NK2Window::reject()
{
    /* vendor @0x437794 (24 B): tail-call vtable[100] = done(0). */
    done(0);
}

/* ------------------------------------------------------------------ */
/* events */
/* ------------------------------------------------------------------ */

void NK2Window::keyPressEvent(QKeyEvent *e)
{
    /* vendor @0x437a9c (228 B — NK2Widget's 228): the 4096/4100 key checks,
     * close(false) via vtable[51], qApp->quit() if m_flags bit6, then the
     * zero-slot base chain (§9c). */
    if (!e)
        return;
    if (e->key() == 4096 || e->key() == 4100) {
        close(false);
        if (m_flags & 0x40)
            qApp->quit();
    }
    NMQWidget::keyPressEvent(e);
}

void NK2Window::resizeEvent(QResizeEvent *e)
{
    /* vendor @0x439278 (84 B — NK2Widget's 84): resetCaption(); then the
     * zero-slot base chain (§9c). */
    resetCaption();
    NMQWidget::resizeEvent(e);
}

void NK2Window::closeEvent(QCloseEvent *e)
{
    /* vendor @0x4379d8 (196 B — NK2Widget's 196): qDebug FIRST ("NK2Window::
     * closeEvent(QCloseEvent *ev)" @0x5CB330 — the vendor's quirk), then the
     * zero-slot base chain, then the disconnect mirror, then the state/
     * exit_loop (m_state &= ~1 only inside the bit0 branch). */
    qDebug("NK2Window::closeEvent(QCloseEvent *ev)");
    NMQWidget::closeEvent(e);
    disconnect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
}

void NK2Window::hide()
{
    /* vendor @0x4377ac (124 B — NK2Widget's 124): the zero-slot base chain
     * + the state/exit_loop (the &= ~2 only inside the bit0 branch). */
    NMQWidget::hide();
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
}

/* ------------------------------------------------------------------ */
/* misc */
/* ------------------------------------------------------------------ */

bool NK2Window::taskbarIsVisible()
{
    /* vendor @0x437730 (20 B): return !(m_flags & 1) — NK2Widget LACKS this
     * method; NK2Dialog has the identical one (@0x439e50). */
    return (m_flags & 1) == 0;
}

void NK2Window::setCentralWidget(QWidget *w)
{
    /* vendor: UNSYMBOLIZED @0x4378e0 (248 B — NK2Widget's unsymbolized
     * @0x455640 is the same shape): lazy QHBoxLayout(this, 0, -1, 0) into
     * +212, then addWidget(w, 0, 0). */
    if (!w)
        return;
    if (!m_centralLayout)
        m_centralLayout = new QHBoxLayout(this, 0, -1, 0);
    m_centralLayout->addWidget(w, 0, 0);
}

MyToolBar *NK2Window::customBar() const
{
    /* vendor: UNSYMBOLIZED (8 B — NK2Widget's @0x4554d0 is the same shape):
     * return [+208]. */
    return m_customBar;
}

/* The vendor's remaining unsymbolized methods are dead (no callers) and
 * skipped, as in NK2Widget: the quit-on-Esc flag setter (`m_flags |= 0x40`)
 * and the setChildNo wrapper (m_customBar->setChildNo(...)). */

