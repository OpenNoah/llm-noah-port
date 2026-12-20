/*
 * NK2Calculator -- the SciCal main window (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class (vendor ctor 0x1062c, page switches 0x1ff28 /
 * 0x200f8 / 0x100f8, ButtonClicked 0x102ac, GetButtonImage 0x10730). Qt 2 / QWS -> Qt 6:
 *  - The title bar is NMTitleBar (NMQMainWindow); the vendor's QPaintEvent for the title
 *    strip, posted to topData()->qwsManager after button 5, is UpdateTitleBar().
 *  - WStyle_ContextHelp (the Help button) is setContextHelp(true).
 *  - The Escape QAccel is a QShortcut.
 *  - QMainWindow::setCentralWidget deletes the previous central widget in Qt 6; the page
 *    switches take it out first so that the pages keep the vendor lifetimes (the simple page
 *    is deleted 10 ms after the switch by deleteAP, the scientific page at once).
 *  - Size: the vendor fixes the window widget at 320x240 and shows it maximised; on the
 *    320x240 screen the decoration takes the top 26 lines, so 320x214 of it is visible.
 *    The port fixes the whole window (title bar + client) at 320x240, which gives the same
 *    visible client area.
 *  - closeEvent: the vendor calls pSimplePage->calcStopMp3() without a NULL check, which
 *    crashes when the window is closed on the scientific page; the port checks.
 */
#include "nk2calculator.h"

#include "qpeapplication.h"
#include "sciparser.h"

#include <QCloseEvent>
#include <QImage>
#include <QKeyEvent>
#include <QShortcut>
#include <QTimer>

// Path of the title-bar button pictures (vendor string, prefixed with qpeDir()).
static const char kBtnDir[] = "/pics/np1000/calc/btl_button/";

NK2Calculator::NK2Calculator(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar)
    : NMQMainWindow(parent, f, hasTaskBar)
{
    if (name)
        setObjectName(QString::fromLatin1(name));
    setContextHelp(true);       // vendor: f | WType_TopLevel | WStyle_ContextHelp
    pSciPage = nullptr;
    pSimplePage = nullptr;
    bSciMode = false;
    bSciCreated = false;
    NK2CalculatorToSimpleCal();

    pAccel = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    connect(pAccel, &QShortcut::activated, this, &NK2Calculator::pressQuitWindow);
}

NK2Calculator::~NK2Calculator()
{
    takeCentralWidget();
    if (pSciPage) {
        delete pSciPage;
        pSciPage = nullptr;
    }
    if (pSimplePage) {
        delete pSimplePage;
        pSimplePage = nullptr;
    }
    delete pAccel;
}

void NK2Calculator::pressQuitWindow()
{
    close();
}

// Drops the simple page.
void NK2Calculator::deleteAP()
{
    if (pSimplePage && centralWidget() == pSimplePage)
        takeCentralWidget();
    delete pSimplePage;
    pSimplePage = nullptr;
}

void NK2Calculator::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Escape)
        close();
}

void NK2Calculator::paintEvent(QPaintEvent *e)
{
    // The vendor set the fixed size 320x240 here; the port keeps it as the minimum (on a
    // desktop the window can be made larger, see main()).
    QMainWindow::paintEvent(e);
}

void NK2Calculator::closeEvent(QCloseEvent *e)
{
    if (pSimplePage)
        pSimplePage->calcStopMp3();
    QMainWindow::closeEvent(e);
}

// Title-bar buttons: 5 speaker (simple page) or number-base menu (scientific page);
// 6 switch to the simple page; 4 switch to the scientific page or the angle menu.
void NK2Calculator::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (int(b)) {
    case 5:
        if (!bSciMode) {
            pSimplePage->speakerBtnProcess();
            UpdateTitleBar();
        } else {
            pSciPage->jinzhiPopupMenu();
            UpdateTitleBar();
        }
        break;
    case 6:
        if (bSciMode)
            NK2CalculatorToSimpleCal();
        break;
    case 4:
        if (!bSciMode)
            NK2CalculatorToSciCal();
        else if (bSciCreated)
            pSciPage->anglePopupMenu();
        break;
    }
}

// Button width: 39 except button 5 in the simple mode (the base width).
int NK2Calculator::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (int(b) == 5 && !bSciMode)
        return NMTitleButtonsInterface::GetButtonWidth(b);
    return 0x27;
}

int NK2Calculator::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

void NK2Calculator::hideTaskBarProgram()
{
}

// Title-bar icon for the button and the state (bit 0 mouse over, bit 1 clicked: the
// alternate picture while pressed).
QImage NK2Calculator::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    auto pic = [](const char *name) {
        return QImage(QPEApplication::qpeDir() + QLatin1String(kBtnDir) + QLatin1String(name));
    };
    QImage img;
    bool alt = false;
    if (state & 1)
        alt = ((uint)state >> 1) & 1;

    switch (int(button)) {
    case 4:
        if (!bSciMode) {
            img = alt ? pic("pic_to_scical_btn2.png") : pic("pic_to_scical_btn.png");
        } else if (iCalSort != 1) {
            // Vendor: the same (greyed) picture for both states.
            img = pic("pic_degree_btn_.png");
        } else {
            img = alt ? pic("pic_degree_btn2.png") : pic("pic_degree_btn.png");
        }
        break;
    case 5:
        if (!bSciMode) {
            if (pSimplePage && pSimplePage->iSpeakerOn == 1)
                img = alt ? pic("pic_speakeron2.png") : pic("pic_speakeron.png");
            else
                img = alt ? pic("pic_speakeroff2.png") : pic("pic_speakeroff.png");
        } else {
            img = alt ? pic("pic_jinzhi_btn2.png") : pic("pic_jinzhi_btn.png");
        }
        break;
    case 6:
        if (bSciMode)
            img = alt ? pic("pic_to_simplecal_btn2.png") : pic("pic_to_simplecal_btn.png");
        break;
    default:
        break;
    }
    return img;
}

void NK2Calculator::setPage(QWidget *page)
{
    QWidget *old = centralWidget();
    if (old == page)
        return;
    if (old) {
        takeCentralWidget();
        old->setParent(this);   // keep it owned until the vendor deletes it
        old->hide();
    }
    setCentralWidget(page);
    page->show();
}

// Switches to the scientific page (creating it on the first use).
void NK2Calculator::NK2CalculatorToSciCal()
{
    bSciMode = true;
    SetCustomButtons(3);
    iCalSort = 1;
    if (pSciPage == nullptr) {
        pSciPage = new NK2ScicalImpl(this, nullptr, {}, false);
        bSciCreated = true;
    }
    setObjectName(QStringLiteral("SciCalWindow"));
    setPage(pSciPage);
    setWindowTitle(tr("科学计算器"));     // 科学计算器
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    Global::hideInputMethod();
    if (pSimplePage != nullptr) {
        pSimplePage->calcStopMp3();
        QTimer::singleShot(10, this, &NK2Calculator::deleteAP);
    }
}

// Switches to the simple page (creating it on the first use).
void NK2Calculator::NK2CalculatorToSimpleCal()
{
    bSciMode = false;
    if (pSimplePage == nullptr)
        pSimplePage = new NK2SimpleCalImpl(this, nullptr, {}, false);
    setObjectName(QStringLiteral("SimpleWindow"));
    setWindowTitle(tr("简单计算器"));     // 简单计算器
    setPage(pSimplePage);
    SetCustomButtons(2);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    Global::hideInputMethod();
    if (pSciPage != nullptr) {
        delete pSciPage;
        pSciPage = nullptr;
    }
}
