#include "nk2dialog.h"
#include "nk2skinbutton.h"

#include <QApplication>
#include <QBoxLayout>
#include <QFontMetrics>
#include <QKeyEvent>
#include <QTimer>

NK2Dialog::NK2Dialog(QWidget *parent, const char *name, unsigned flags, bool modal)
    : NMQDialog(parent, modal), m_flags(flags)
{
    if (name)
        setObjectName(QString::fromLatin1(name));
    // WType_Desktop (8) in the flags is the vendor's WStyle_ContextHelp: the "?" button
    setContextHelp(flags & 8);

    QFont f = font();
    qt2SetPointSize(f, 12);
    setFont(f);
    client()->setFont(f);   // the client area has its own font (the widgets in it do not see the dialog's)

    m_customBar = new MyToolBar(nullptr);   // never shown: only the buttons' owner
    m_customBar->hide();
    connect(m_customBar, &MyToolBar::widgetChildInserted, this, &NK2Dialog::titleBarChildInserted);
    connect(m_customBar, &MyToolBar::widgetChildRemoved, this, &NK2Dialog::titleBarChildRemoved);
    connect(qApp, &QCoreApplication::aboutToQuit, this, [this] { close(); });
    QTimer::singleShot(50, this, &NK2Dialog::repaintTitleBar);
}

NK2Dialog::~NK2Dialog()
{
    delete m_customBar;
    m_customBar = nullptr;
}

void NK2Dialog::setCaption(const QString &c)
{
    m_caption = c;
    resetCaption();
}

// The caption is cut (with "...") until it fits: 22 pixels are reserved per title button
// (the custom ones and two more).
void NK2Dialog::resetCaption()
{
    QFont f = font();
    qt2SetPointSize(f, 16);
    QFontMetrics fm(f);
    QString s = m_caption;
    int budget = width() - (GetCustomButtons() + 2) * 22;
    int len = s.length();
    while (budget < fm.horizontalAdvance(s) && len > 0) {
        len--;
        s = m_caption.left(len) + QStringLiteral("...");
    }
    setWindowTitle(s);
}

void NK2Dialog::repaintTitleBar()
{
    SetCustomButtons(m_customBar->buttonChildNum());
    UpdateTitleBar();
}

void NK2Dialog::titleBarChildInserted(QWidget *w)
{
    if (auto *b = qobject_cast<NK2SkinButton *>(w)) {
        b->setCaptionButton(true);
        connect(b, &NK2SkinButton::repaintTitleBar, this, &NK2Dialog::repaintTitleBar);
    }
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

void NK2Dialog::titleBarChildRemoved(QWidget *w)
{
    if (auto *b = qobject_cast<NK2SkinButton *>(w))
        disconnect(b, &NK2SkinButton::repaintTitleBar, this, &NK2Dialog::repaintTitleBar);
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

// The decoration numbers the custom buttons from the right: ExtraA is the last button.
int NK2Dialog::buttonNo(WindowDecorationInterface::Button b) const
{
    int n = int(b) - 4;
    if (unsigned(n) < 16) {
        if (n < m_btnBase)
            return m_btnBase - n - 1;
        return m_btnBase + GetCustomButtons() - n - 1;
    }
    return 0;
}

QImage NK2Dialog::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    if (unsigned(int(b) - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    QImage img;
    if (NK2SkinButton *btn = m_customBar->childButton(buttonNo(b))) {
        NK2SkinButton::E_STATE which = !btn->isEnabled() ? NK2SkinButton::ES_State2
                                       : ((state ^ 3) == 0 ? NK2SkinButton::ES_State1 : NK2SkinButton::ES_State0);
        img = btn->pixmap(which)->toImage().convertToFormat(QImage::Format_ARGB32);
    }
    return img;
}

void NK2Dialog::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (unsigned(int(b) - 4) >= 16) {
        NMTitleButtonsInterface::ButtonClicked(b);
        return;
    }
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn && btn->isEnabled())
        btn->click(QPoint(0, -1));
}

int NK2Dialog::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (GetCustomButtons() > 0 && unsigned(int(b) - 4) < 16) {
        if (NK2SkinButton *btn = m_customBar->childButton(buttonNo(b)))
            return btn->pixmap(NK2SkinButton::ES_State0)->width();
    }
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int NK2Dialog::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
}

QString NK2Dialog::GetButtonTip(WindowDecorationInterface::Button b)
{
    if (unsigned(int(b) - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonTip(b);
    if (NK2SkinButton *btn = m_customBar->childButton(buttonNo(b)))
        return btn->text();
    return QString();
}

void NK2Dialog::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Escape || e->key() == Qt::Key_Back) {   // 4096, 4100
        close();
        if (m_flags & 0x40)
            qApp->quit();
    }
    QDialog::keyPressEvent(e);
}

void NK2Dialog::resizeEvent(QResizeEvent *e)
{
    resetCaption();
    NMQDialog::resizeEvent(e);
}

int NK2Dialog::exec(bool maximized)
{
    if (maximized)
        showQpeMaximized();
    return QDialog::exec();
}

void NK2Dialog::showEvent(QShowEvent *e)
{
    if (!m_fontApplied) {
        m_fontApplied = true;
        applyFontToChildren();
    }
    NMQDialog::showEvent(e);
}

void NK2Dialog::applyFontToChildren()
{
    const QFont f = font();
    const QList<QWidget *> kids = findChildren<QWidget *>();
    for (QWidget *w : kids)
        if (w->font() != f)
            w->setFont(f);
}

// Qt 2 setCentralWidget: the widget fills the dialog's client area.
void NK2Dialog::setCentralWidget(QWidget *w)
{
    if (!w)
        return;
    w->setParent(client());
    auto *lay = new QHBoxLayout(client());
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(w);
}
