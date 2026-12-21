#include "vletoolbox.h"

#include <QMouseEvent>
#include <QPainter>
#include <string.h>

QPixmap vleLoadPixmap(const QString &name);

static QRect s_titleRect(0, 0, 12, 16);                                            /* 0x6483e4 */
static QRect s_btnRect[9] = {                                                      /* 0x6483f4 */
    QRect(10, 1, 18, 15),
    QRect(0, 19, 28, 23),
    QRect(0, 43, 28, 23),
    QRect(0, 67, 28, 23),
    QRect(0, 91, 28, 23),
    QRect(0, 115, 28, 23),
    QRect(0, 139, 28, 23),
    QRect(0, 163, 28, 23),
    QRect(0, 187, 28, 23)
};

const E_CREATE_KEY VLEToolBox::OBJECT_CREATE_VALUES[8][9] = {
    { E_KEY_21, E_KEY_23, E_KEY_22, E_KEY_24, E_KEY_25, E_KEY_2 },
    { E_KEY_1, E_KEY_12, E_KEY_13, E_KEY_14 },
    { E_KEY_51, E_KEY_41, E_KEY_52, E_KEY_55, E_KEY_5, E_KEY_4, E_KEY_53, E_KEY_54 },
    { E_KEY_7, E_KEY_71 },
    { E_KEY_6, E_KEY_61, E_KEY_62 },
    { E_KEY_91, E_KEY_92, E_KEY_94, E_KEY_95, E_KEY_93 },
    { E_KEY_8, E_KEY_82, E_KEY_81, E_KEY_83, E_KEY_84, E_KEY_85 },
    { E_KEY_1000, E_KEY_2000, (E_CREATE_KEY)-1 }
};

/* each menu's width (the RE source read { 106, 106, 106, 106, 82, 140, 106, 106 } at rodata 0x5D2354; the device draws these) */
static const int s_popWidths[8] = { 106, 106, 106, 118, 82, 106, 106, 82 };   /* measured against the device */

const char* VLEToolBox::POP_MENU_TEXTS[8][9] = {
    { "\xb8\xc9\xb5\xe7\xb3\xd8",                 /* 干电池 */
      "\xb8\xc9\xb5\xe7\xb3\xd8\xd7\xe9",         /* 干电池组 */
      "\xd0\xee\xb5\xe7\xb3\xd8",                 /* 蓄电池 */
      "\xd0\xee\xb5\xe7\xb3\xd8\xd7\xe9",         /* 蓄电池组 */
      "9V\xb5\xe7\xb3\xd8",                       /* 9V电池 */
      "\xce\xde\xcf\xde\xb5\xe7\xd4\xb4",         /* 无限电源 */
      "" },
    { "\xc6\xd5\xcd\xa8\xb5\xe7\xd7\xe8",         /* 普通电阻 */
      "\xbb\xac\xb6\xaf\xb1\xe4\xd7\xe8\xc6\xf7", /* 滑动变阻器 */
      "\xb5\xe7\xd7\xe8\xcb\xbf",                 /* 电阻丝 */
      "\xb1\xe4\xd7\xe8\xcf\xe4",                 /* 变阻箱 */
      "" },
    { "\xc6\xd5\xcd\xa8\xb0\xb2\xc5\xe0\xb1\xed", /* 普通安培表 */
      "\xc6\xd5\xcd\xa8\xb7\xfc\xcc\xd8\xb1\xed", /* 普通伏特表 */
      "\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6", /* 灵敏电流计 */
      "\xce\xa2\xb0\xb2\xb1\xed",                 /* 微安表 */
      "\xca\xfd\xd7\xd6\xb0\xb2\xc5\xe0\xb1\xed", /* 数字安培表 */
      "\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed", /* 数字伏特表 */
      "\xca\xfd\xd7\xd6\xc5\xb7\xc4\xb7\xb1\xed", /* 数字欧姆表 */
      "\xcd\xf2\xd3\xc3\xb1\xed",                 /* 万用表 */
      "" },
    { "\xb5\xa5\xb5\xb6\xb5\xa5\xd6\xc0\xbf\xaa\xb9\xd8", /* 单刀单掷开关 */
      "\xb5\xa5\xb5\xb6\xcb\xab\xd6\xc0\xbf\xaa\xb9\xd8", /* 单刀双掷开关 */
      "" },
    { "\xb5\xc6\xc5\xdd",                         /* 灯泡 */
      "\xd0\xc5\xba\xc5\xb5\xc6",                 /* 信号灯 */
      "\xb5\xe7\xc1\xe5",                         /* 电铃 */
      "" },
    { "\xcf\xdf\xc8\xa6\xd3\xeb\xb4\xc5\xcc\xfa", /* 线圈与磁铁 */
      "\xc7\xd0\xb8\xee\xb4\xc5\xc1\xa6\xcf\xdf", /* 切割磁力线 */
      "\xd6\xb1\xc1\xf7\xb5\xe7\xb6\xaf\xbb\xfa", /* 直流电动机 */
      "\xd6\xb1\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa", /* 直流发电机 */
      "\xbd\xbb\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa", /* 交流发电机 */
      "" },
    { "\xb1\xa3\xcf\xd5\xcb\xbf",                 /* 保险丝 */
      "\xb6\xfe\xbc\xab\xb9\xdc",                 /* 二极管 */
      "\xb5\xe7\xb4\xc5\xbc\xcc\xb5\xe7\xc6\xf7", /* 电磁继电器 */
      "\xd2\xfd\xb3\xf6\xb5\xbc\xcf\xdf",         /* 引出导线 */
      "\xcb\xae\xce\xbb\xbc\xc6",                 /* 水位计 */
      "\xce\xc2\xb6\xc8\xbc\xc6",                 /* 温度计 */
      "" },
    { "\xd7\xa2\xca\xcd",                         /* 注释 */
      "\xba\xda\xba\xd0\xd7\xd3",                 /* 黑盒子 */
      "\xb5\xbc\xcf\xdf",                         /* 导线 */
      "" }
};


VLEToolBox::VLEToolBox(QWidget *parent) : QWidget(parent)
{
    setFocusPolicy(Qt::NoFocus);
    setFixedSize(29, 209);
    QFont f(font());
    qt2SetPointSize(f, 12);
    setFont(f);
    for (int i = 0; i < 8; i++)
        m_menu[i] = nullptr;
    m_pix = vleLoadPixmap(QStringLiteral("toolbox"));
    m_pixClk = vleLoadPixmap(QStringLiteral("toolbox_clk"));
    setAttribute(Qt::WA_OpaquePaintEvent);
}

VLEToolBox::~VLEToolBox()
{
    for (int i = 0; i < 8; i++) {
        delete m_menu[i];
        m_menu[i] = nullptr;
    }
}

void VLEToolBox::hideEvent(QHideEvent *e)
{
    QWidget::hideEvent(e);
    emit showOrHide();
}

void VLEToolBox::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    emit showOrHide();
}

// The strip is the "toolbox" picture; the button being pressed is redrawn from the pressed
// picture (state 1), the others stay as they are.
void VLEToolBox::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    p.drawPixmap(0, 0, m_pix);
    if (m_state != 0 && m_state != 3) {
        const QPixmap *src = &m_pixClk;
        if (m_state != 1) {
            m_state = 0;
            src = &m_pix;
        }
        p.drawPixmap(m_rect.x(), m_rect.y(), *src, m_rect.x(), m_rect.y(), m_rect.width(), m_rect.height());
    }
    Q_UNUSED(e)
}

void VLEToolBox::mouseMoveEvent(QMouseEvent *e)
{
    if (m_state == 3)
        move(x() + e->position().toPoint().x() - m_press.x(), e->position().toPoint().y() + y() - m_press.y());
}

int VLEToolBox::procPopButtonClicked(long i)
{
    if (unsigned(i) >= 8)
        return 0;
    if (!m_menu[i]) {
        m_menu[i] = new QPopupMenu(parentWidget());
        m_menu[i]->setFont(font());
        m_menu[i]->setFixedWidth(s_popWidths[i]);
        long j = 0;
        for (const char **t = POP_MENU_TEXTS[i]; strcmp(*t, "") != 0; t++, j++) {
            QPixmap pix = vleLoadPixmap(QStringLiteral("popup_%1_%2").arg(i + 1).arg(j + 1));
            m_menu[i]->insertItem(QIcon(pix), GB(*t), int(j));
        }
    }
    // the vendor passes screen coordinates: the screen origin is the window's top-left
    // (the title bar), the window's coordinates are the parent's, plus nothing
    QPoint pt(s_btnRect[i + 1].right() + 2 + x(), s_btnRect[i + 1].bottom() + y());
    int w = m_menu[i]->sizeHint().width();
    int r;
    if (unsigned(pt.x() + w) <= 320) {
        r = m_menu[i]->exec(window()->mapToGlobal(pt), 0);
    } else {
        pt.setX(pt.x() - width() - w);
        r = m_menu[i]->exec(window()->mapToGlobal(pt), 0);
    }
    if (r >= 0) {
        emit setKey(OBJECT_CREATE_VALUES[i][r]);
        return 1;
    }
    return 0;
}

void VLEToolBox::procButtonClicked(int i)
{
    if (i == 0) {
        hide();
        return;
    }
    procPopButtonClicked(i - 1);
    m_state = 2;
    update(m_rect);
}

void VLEToolBox::mouseReleaseEvent(QMouseEvent *)
{
    if (m_state == 3) {
        m_state = 0;
        if (y() < 0)
            move(x(), 0);
    } else if (m_state == 1) {
        m_state = 2;
        if (m_index < 1) {
            update(m_rect);
            procButtonClicked(m_index);
        }
    }
}

void VLEToolBox::mousePressEvent(QMouseEvent *e)
{
    const QPoint p = e->position().toPoint();
    if (s_titleRect.contains(p)) {
        m_state = 3;
        m_press = p;
        return;
    }
    for (int i = 0; i < 9; i++) {
        if (s_btnRect[i].contains(p)) {
            m_rect = s_btnRect[i];
            m_state = 1;
            m_index = i;
            update(m_rect);
            if (m_index == 0)
                return;
            procButtonClicked(m_index);
            return;
        }
    }
}
