#ifndef NK2TABBAR_H
#define NK2TABBAR_H

/* NK2TabBar + NK2TabItem — the vendor's lab tab-bar widget classes
 * (VLInstructor's +304 member; initTabBar appends the rubric names).
 * The vendor compiles the full classes into VLE. Round 8k: the map
 * below; round 8aj: the small-method cluster + the NK2TabItem core.
 *
 *   NK2TabBar — base QWidget (verified via the C1's first call:
 *   the [0x644FB8] stub = _ZN7QWidgetC2EPS_PKcj). The vendor fields
 *   (all after the QWidget base): +156 the QMap<long,NK2TabItem*>
 *   (the operator[] stub _ZN4QMapIlP10NK2TabItemEixERKl), +168 the
 *   rightKeyPress gate int (semantics pending the reNew/C1 round),
 *   +192 the carousel edge int (left: -- when cur == edge; right: ++
 *   on the special path), +208 the insert counter (= count()), +240
 *   the current item. The vtable _ZTV9NK2TabBar @0x63eb70 (452 B —
 *   the size quirk documented not reproduced).
 *
 *   C1(bool, bool, QWidget*, char const*) @0x459020 (2384 B): the
 *       QWidget(parent, name, 0) base + the full tab-bar UI build
 *       (initUI @0x458a34, 1516 B) — PENDING.
 *   appendItem(QString&) @0x45c1b0 (672 B) — round 8aj IMPLEMENTED
 *       (the int-arg artifact documented in the .cpp).
 *   insertItem(NK2TabItem*) @0x4589dc (88 B) — round 8aj.
 *   setCurrentItem(int) @0x4588fc (196 B) — round 8aj (the tail =
 *       the selected(int) signal via [0x645e20]).
 *   count() @0x4588b8 (12 B) — `lw v0,208(a0)` = the counter.
 *   reNew() @0x45b3ac (2656 B) — PENDING [skeleton].
 *   keyPressEvent @0x4588c4 (28 B) / focusInEvent @0x4588e0 (28 B) —
 *       PURE QWidget base tails (runtime-probed: [0x646fc0] =
 *       QWidget::keyPressEvent, [0x646c3c] = QWidget::focusInEvent).
 *   leftbtnClicked @0x45c194 (28 B) — tail leftKeyPress ([0x644f04]
 *       = 0x45c020 direct). rightbtnClicked @0x45c004 (28 B) — tail
 *       rightKeyPress ([0x645b34] = 0x45be68; the old "setOpen
 *       artifact" was an off-by-8 slot address).
 *   leftKeyPress @0x45c020 (372 B) / rightKeyPress @0x45be68
 *       (412 B) — round 8aj IMPLEMENTED (the carousel logic).
 *   selectionChanged(int) @0x4589c0 (28 B) — tail setCurrentItem.
 *   D1 @0x45a2c0 (1460 B) / D0 @0x45a874 (1436 B) — PENDING.
 *
 *   NK2TabItem — the item class (QWidget + the 48-B priv):
 *   C1(QString const&, int, QString const&, QString const&, QWidget*,
 *   char const*, unsigned) @0x45e64c (296 B) — round 8aj. init_param
 *   @0x45e2cc (400 B), setPixmap @0x45e100 (460 B), setPixmapData
 *   @0x45dff4 (112 B), setActive @0x45dfd4 (32 B), mousePress
 *   @0x45dfb0, mouseRelease @0x45df40 — round 8aj. clicked(int)
 *   @0x5b2ea4 (36 B) = the SIGNAL (activate_signal "clicked(int)"
 *   @0x5d35c0). D1 @0x45e8e4 (376 B) — PENDING.
 *   NK2TabButton — the third class (drawButton @0x45d180, C1
 *   @0x45d27c, D1 @0x45ddb8) — its own round. */

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qmap.h>
#include <qpoint.h>
#include <qscrollview.h>
#include <qbutton.h>

/* ---- NK2TabButton — the tab-strip arrow button (QButton-derived) ---- */

class NK2TabButton : public QButton
{
public:
    NK2TabButton(const QString& normal, const QString& clickedName,
                 const QString& gray, QWidget* parent = 0,
                 const char* name = 0);
        /* vendor @0x45d27c (1116 B) — round 8al IMPLEMENTED */
    ~NK2TabButton();
        /* vendor D1 @0x45dbfc (408 B) — PENDING [skeleton stub] */

    void drawButton(QPainter*);
        /* vendor @0x45d180 (252 B) — round 8al IMPLEMENTED: the
         * three-state render (gray when disabled — unconditional;
         * clicked when isDown; normal otherwise; the bits-null
         * fallback to QButton::drawButton) */

private:
    QImage  m_imgNormal;   /* +172 — nk2LoadPixmap(normal) when the
                            * name is not a genuine null */
    QImage  m_imgClicked;  /* +176 — nk2LoadPixmap(clickedName) when
                            * not null */
    QImage  m_imgGray;     /* +180 — nk2LoadPixmap(gray) ALWAYS */
    QString m_str184;      /* +184 — the null QString (the shared_null
                            * ref++ @0x45d33c-0x45d360) — consumer
                            * pending (drawButton round?) */
};
    /* No Q_OBJECT in the vendor (no NK2TabButton::staticMetaObject —
     * the QButton meta-object serves; the clicked() signal is QButton's
     * — initUI's connects target it). The vendor's second vtable at
     * +36 = _ZTV12NK2TabButton+464 @0x45d2ec — the MI quirk (the
     * NK2TabBar/NK2TabItem family), not reproduced. */

/* ---- NK2TabItem ---- */

struct NK2TabItemPriv
{
    /* the vendor new(48) @0x45e2fc, stored at NK2TabItem+156
     * (0x45e37c). The vendor's QPixmap stride is 16 (the second
     * default-ctor at +16, 0x45e334); ours conforms. */
    QPixmap   pxClicked;  /* +0  — setPixmap: nk2LoadPixmap(clickedName)
                           *       ('nk2tabitem_clk'); setPixmapData's
                           *       FIRST pixmap arg goes to +16, the
                           *       second to +0 (0x45e014-0x45e040) */
    QPixmap   pxNormal;   /* +16 — setPixmap: nk2LoadPixmap(base)
                           *       ('nk2tabitem') */
    QWidget*  parent;     /* +32 — the init_param parent arg (0x45e374) */
    bool      active;     /* +36 — setActive (0x45dff0) */
    bool      pressed;    /* +37 — mousePress = 1 (0x45dfd0),
                           *       mouseRelease clears (0x45df8c) */
    QString   text;       /* +40 — the init_param text (the shared_null
                           *       init 0x45e350-0x45e380 then the
                           *       operator= 0x45e390) */
    int       id;         /* +44 — the init_param id (0x45e3a0) — the
                           *       ONLY consumer = the clicked(int)
                           *       emit (0x45df78) */
};

class NK2TabItem : public QWidget
{
    Q_OBJECT
public:
    NK2TabItem(const QString& text, int id, const QString& base,
               const QString& clickedName, QWidget* parent = 0,
               const char* name = 0, unsigned flags = 0);
        /* vendor @0x45e64c (296 B) — round 8aj: QWidget(parent, name,
         * flags); init_param(text, id, parent); setPixmap(base,
         * clickedName); setFixedWidth(63) @0x45e6f8; setFixedHeight(25)
         * @0x45e710. The vendor also stores a SECOND vtable pointer at
         * +36 = _ZTV10NK2TabItem+416 (0x45e6b0-0x45e6bc) — the MI-style
         * secondary-vtable quirk (the NK2MessageBox family); not
         * reproduced — conforming single inheritance. */
    ~NK2TabItem();
        /* vendor @0x45e8e4 (376 B) — PENDING [skeleton stub] */

    void setActive(bool);
        /* vendor @0x45dfd4 (32 B): priv->active = b; tail
         * QWidget::update() */
    void setPixmapData(const QPixmap& p1, const QPixmap& p2);
        /* vendor @0x45dff4 (112 B): pxClicked = p2; pxNormal = p1;
         * update() */
    void setPixmap(const QString& base, const QString& clickedName);
        /* vendor @0x45e100 (460 B): pxNormal = nk2LoadPixmap(base);
         * pxClicked = nk2LoadPixmap(clickedName); update() */

    void init_param(const QString& text, int id, QWidget* parent);
        /* vendor @0x45e2cc (400 B) — GLOBAL in the vendor symtab */

signals:
    void clicked(int);
        /* vendor @0x5b2ea4 (36 B): QObject::activate_signal(this,
         * "clicked(int)" @0x5d35c0, id) — the moc-generated signal.
         * mouseReleaseEvent emits it with priv->id (0x45df78). */

protected:
    void paintEvent(QPaintEvent*);
        /* vendor @0x45ea5c (708 B) — round 8eR (§38eb) IMPLEMENTED:
         * QPainter p; p.begin((QPaintDevice*)(this+36)) (the implicit
         * conversion ✓) → drawPixmap(0, 0, m_priv->active ? pxClicked
         * : pxNormal) — the guard = lbu[priv+36] = **active** (NOT
         * pressed — pressed is @+37!) — the `li v0,-1` @0x45eac4 rides
         * the beqz's DELAY SLOT → BOTH paths get the full-size args
         * (0,0,-1,-1 = the drawPixmap defaults ✓); then QFont("noah",
         * 12, 50, italic=FALSE via the [sp+16] stack arg) + setFont →
         * drawText(0, 0, crect w, h, 36 = AlignCenter, text@priv+40,
         * -1, 0, 0) → end(). (The inlined QString dtor's shared-null
         * check reads the loader-filled QString::shared_null import.)
         * The vtable 452 B = the
         * vendor's (already — the slot existed with the base impl). */
    void mousePressEvent(QMouseEvent*);
        /* vendor @0x45dfb0: priv->pressed = true; tail
         * QWidget::mousePressEvent (probe: [0x647574] = the base) */
    void mouseReleaseEvent(QMouseEvent*);
        /* vendor @0x45df40: if pressed → clicked(priv->id) +
         * pressed = false; then the base tail
         * QWidget::mouseReleaseEvent ([0x64651c]; the old
         * "setFocusProxy artifact" was an off-by-8 slot address) */

private:
    NK2TabItemPriv* m_priv;   /* the vendor +156 */
};

/* ---- NK2TabBar ---- */

class NK2TabBar : public QWidget
{
    Q_OBJECT
public:
    NK2TabBar(bool, bool, QWidget* parent = 0, const char* name = 0);
        /* vendor @0x459020 (2384 B), identical: the QWidget(parent,
         * name, WResizeNoErase) base, the field stores, an explicit
         * m_map.clear() (inline, 0x459190..0x4593a4), initUI, the
         * point math, the reparents and the QScrollView("scroll")
         * build. The +36 vtable store is the QPaintDevice base of
         * QWidget. */
    ~NK2TabBar();
        /* vendor D1 @0x45a2c0 / D0 @0x45a874, identical */

    void appendItem(QString& text);
        /* vendor @0x45c1b0 (672 B) — round 8aj */
    void insertItem(NK2TabItem* item);
        /* vendor @0x4589dc (88 B) — round 8aj: m_map[count++] = item */
    void setCurrentItem(int item);
        /* vendor @0x4588fc (196 B) — round 8aj */
    int  count();
        /* vendor @0x4588b8 (12 B): `lw v0,208(a0)` — the counter —
         * **NON-const** (the mangling `_ZN9NK2TabBar5countEv` — no K —
         * round 8eR fix: the 8k `const` made ours `_ZNK...` — a
         * mangling mismatch, vendor-only) */

public slots:
    void reNew();
        /* vendor @0x45b3ac (2656 B) — round 8an IMPLEMENTED: the
         * edge setEnabled pair + the full disconnect walk + the
         * edge192-window reconnect/addChild(item, x*64, 0) walk +
         * the right-button reparent(m_pt232) + update tail */
    void leftbtnClicked();
        /* vendor @0x45c194 — tail leftKeyPress */
    void rightbtnClicked();
        /* vendor @0x45c004 — tail rightKeyPress */
    void initUI();
        /* vendor @0x458a34 (1516 B) — round 8ak IMPLEMENTED: the two
         * NK2TabButton arrows + the clicked()→left/rightbtnClicked
         * connects */
    void selectionChanged(int);
        /* vendor @0x4589c0 (28 B) — tail setCurrentItem */

signals:
    void isSelected(NK2TabItem*);   /* vendor signal (moc table; no emitter in VLE) */
    void selected(int);
        /* vendor @0x5b2774 (36 B) — initUI connects it to
         * VLInstructor::procSelectTab(int) ("2selected(int)"
         * @0x5cfddc → "1procSelectTab(int)" @0x5cfdec) */

public:
    void leftKeyPress();
        /* vendor @0x45c020 (372 B) — round 8aj */
    void rightKeyPress();
        /* vendor @0x45be68 (412 B) — round 8aj */

protected:
    void keyPressEvent(QKeyEvent*);
        /* vendor @0x4588c4 — the pure QWidget base tail (probe) */
    void focusInEvent(QFocusEvent*);
        /* vendor @0x4588e0 — the pure QWidget base tail (probe) */

private:
    QMap<long, NK2TabItem*> m_map;   /* the vendor +156 */
    bool m_b160;      /* +160 = 1 (C1 init) */
    bool m_b161;      /* +161 = 1 (C1 init) */
    bool m_b162;      /* +162 = C1 arg 2 — the left-button reparent
                       * guard (0x4593e4) */
    bool m_b163;      /* +163 = C1 arg 3: true = horizontal scroll
                       * view (259 x 29), false = vertical (65 x 259) */
    int  m_x164;      /* +164 = 1 — the width-math factor */
    int  m_gate168;   /* +168 = 4 — the rightKeyPress gate + the
                       * width-math multiplier (semantics pending the
                       * reNew round) */
    QString m_x172;   /* +172 — the null QString (the shared_null
                       * ref++ @0x459110-0x459174) — consumer pending */
    int  m_x176;      /* +176 = 0: +224.x = m_x176 + 30 + m_x164 */
    int  m_x180;      /* +180 = 0: +224.y */
    int  m_btnW184;   /* +184 = 63 — the tab/button width */
    int  m_btnH188;   /* +188 = 25 — the tab/button height */
    int  m_edge192;   /* +192 = 0 — the carousel edge */
    NK2TabButton* m_right196;  /* +196 — initUI */
    NK2TabButton* m_left200;   /* +200 — initUI */
    QScrollView*  m_scroll204; /* +204 — the "scroll" container (C1) */
    int  m_count208;  /* +208 — the insert counter (= count()) */
    NK2TabItem* m_x212;
        /* +212 = 0 — the reNew save slot: the LAST processed item
         * (Phase 1: the pre-disconnect store @0x45b73c; Phase 4: the
         * post-connect store @0x45bb30 — addChild reads it back
         * @0x45bb4c). Consumer pending. */
    QPoint m_pt216;   /* +216 = (-1, 0) — the left-button position */
    QPoint m_pt224;   /* +224 = (31, 0) — the scroll-view position */
    QPoint m_pt232;   /* +232 = (291, 0) on both ctor paths: where
                       * reNew puts the right button */
    int  m_cur240;    /* +240 = 0 — the current item */
};

#endif /* NK2TABBAR_H */