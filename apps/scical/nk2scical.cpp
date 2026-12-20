/*
 * NK2Scical -- the scientific-calculator page of SciCal (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class (vendor ctor 0x19da4, createAllPushButton
 * 0x41858, the mode functions 0x41564 .. 0x2daf8, the popup menus 0x18c7c / 0x19858, the
 * picture setters 0x37f40 / 0x2e608 / 0x241d8 / 0x1abb4). Button texts, geometry and the
 * four picture tables are the vendor values.
 *
 * Qt 2 -> Qt 6: QPopupMenu -> QMenu (checkable actions with the vendor item ids; the
 * vendor's popup()+exec() pair is one exec() at the same position); QMultiLineEdit word
 * wrap at the widget width, anywhere -> QPlainTextEdit WidgetWidth + WrapAnywhere (the
 * 1024-character / 35-per-line limits have no Qt 6 counterpart; the display buffer itself is
 * 1024 bytes); QFont requests go through Noah::deviceFont.
 */
#include "nk2scical.h"

#include "calcstretch.h"

#include "noahfonts.h"
#include "noahstyle.h"
#include "qpeapplication.h"
#include "scical_c.h"

#include <QAction>
#include <QMenu>
#include <QPixmap>
#include <QPoint>
#include <QSizePolicy>

#include "scical_pictures.inc"

// Menu item texts (vendor GBK).
static const char kMenuBin[] = "二 进 制";          // 二 进 制
static const char kMenuOct[] = "八 进 制";          // 八 进 制
static const char kMenuDec[] = "十 进 制";          // 十 进 制
static const char kMenuHex[] = "十六进制";      // 十六进制
static const char kMenuDeg[] = "角度";                  // 角度
static const char kMenuRad[] = "弧度";                  // 弧度
static const char kMenuGrad[] = "梯度";                 // 梯度

static QPixmap sciPic(const char *name)
{
    return QPixmap(QPEApplication::qpeDir() + QStringLiteral("/pics/np1000/calc/scicalpic/")
                   + QLatin1String(name));
}

NK2Scical::NK2Scical(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar)
    : NMQWidget(parent, f, hasTaskBar)
{
    if (name)
        setObjectName(QString::fromLatin1(name));
    setBackgroundPixmap(sciPic("SCICAL_DECBACKGROUND_PIC.png"));
    connect(this, &NK2Scical::singalCreatePushButton, this, &NK2Scical::createAllPushButton);
    emit singalCreatePushButton();
}

NK2Scical::~NK2Scical()
{
    delete stretch_;
    // Vendor dtor (0x18b14..): frees the display and temporary buffers that
    // scical_wm_create_without_clrMr allocates on each create.
    wm_delete_process();
}

static QLabel *modeLabel(const char *text, int y, const char *pic, QWidget *parent)
{
    QLabel *l = new QLabel(QString::fromLatin1(text), parent);
    l->setGeometry(4, y, 30, 13);
    l->setPixmap(sciPic(pic));
    l->setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    l->setAutoFillBackground(true);     // Qt 2 labels erase to the palette background
    return l;
}

// Creates the mode labels, the display and the 44 keys, then the decimal picture set.
void NK2Scical::createAllPushButton()
{
    iMode = 0;

    lblDec = modeLabel("dec", 1, "pic_scical_decicon.png", this);
    lblDeg = modeLabel("deg", 15, "pic_scical_degicon.png", this);
    lbl2nd = modeLabel("2nd", 29, "pic_scical_2ndicon.png", this);
    lbl2nd->hide();   // vendor 0x41fbc: the 2nd indicator starts hidden
    lblHyp = modeLabel("hyp", 43, "pic_scical_hypicon.png", this);
    lblHyp->hide();
    lblMem = modeLabel("mem", 57, "pic_scical_memicon.png", this);
    lblMem->hide();

    // Display: multi-line edit, read-only, word wrap (vendor values).
    display = new NK2MultiLineEdit(this, nullptr);
    display->setGeometry(42, 4, 268, 62);
    display->setFocus();
    display->setFrameShape(QFrame::NoFrame);
    display->setLineWrapMode(QPlainTextEdit::WidgetWidth);
    display->setWordWrapMode(QTextOption::WrapAnywhere);
    display->setFont(Noah::deviceFont(QStringLiteral("Helvetica"), 18, 75, false));
    display->document()->setModified(false);
    display->setReadOnly(true);

    // The 44 keys, in member order: label, x, y, w, h.
    struct Key {
        const char *label;
        bool tr;
        int x, y, w, h;
    };
    static const Key keys[44] = {
        { "N!", false, 20, 74, 30, 23 },  { "MR", false, 20, 102, 30, 23 },
        { "MC", false, 20, 130, 30, 23 }, { "M-", false, 20, 158, 30, 23 },
        { "M+", false, 20, 186, 30, 23 }, { "rnd", false, 54, 74, 30, 23 },
        { "10^x", false, 54, 102, 30, 23 }, { "e^x", false, 54, 130, 30, 23 },
        { "x^y", false, 54, 158, 30, 23 }, { "x^2", false, 54, 186, 30, 23 },
        { "2nd", false, 86, 74, 30, 23 }, { "log", false, 86, 102, 30, 23 },
        { "ln", false, 86, 130, 30, 23 },
        { "√", true, 86, 158, 30, 23 },       // vendor tr("\xa1\xcc"): square root
        { "2√", true, 86, 186, 30, 23 },      // vendor tr("2\xa1\xcc")
        { "EE", false, 118, 74, 30, 23 }, { "Hyp", false, 118, 102, 30, 23 },
        { "sin", false, 118, 130, 30, 23 }, { "cos", false, 118, 158, 30, 23 },
        { "tan", false, 118, 186, 30, 23 }, { "pi", false, 149, 74, 30, 23 },
        { "7", false, 149, 102, 30, 23 }, { "4", false, 149, 130, 30, 23 },
        { "1", false, 149, 158, 30, 23 }, { "0", false, 149, 186, 30, 23 },
        { "(", false, 181, 74, 30, 23 }, { "8", false, 181, 102, 30, 23 },
        { "5", false, 181, 130, 30, 23 }, { "2", false, 181, 158, 30, 23 },
        { ".", false, 181, 186, 30, 23 }, { ")", false, 213, 74, 30, 23 },
        { "9", false, 213, 102, 30, 23 }, { "6", false, 213, 130, 30, 23 },
        { "3", false, 213, 158, 30, 23 }, { "+/-", false, 213, 186, 30, 23 },
        { "+", false, 246, 74, 30, 23 }, { "-", false, 246, 102, 30, 23 },
        { "*", false, 246, 130, 30, 23 }, { "/", false, 246, 158, 30, 23 },
        { "%", false, 246, 186, 30, 23 }, { "<-", false, 278, 74, 30, 23 },
        { "AC", false, 278, 102, 30, 23 }, { "CE", false, 278, 130, 30, 23 },
        { "=", false, 278, 158, 30, 51 },
    };
    for (int i = 0; i < 44; ++i) {
        const Key &k = keys[i];
        btn[i] = new NMTagButton(k.tr ? tr(k.label) : QString::fromLatin1(k.label), this, nullptr);
        btn[i]->setGeometry(k.x, k.y, k.w, k.h);
    }

    setDecButtonPicDisplay();
    scical_wm_create_init();
    iCalTm = 0;
    scical_set_TrigMode();
}

// Enable/disable groups (vendor button sets, by member index).
void NK2Scical::hexOctEnableBtn()
{
    btn[26]->setEnabled(true);  // 8
    btn[31]->setEnabled(true);  // 9
    btn[19]->setEnabled(true);  // tan / A
    btn[18]->setEnabled(true);  // cos / B
    btn[17]->setEnabled(true);  // sin / C
    btn[16]->setEnabled(true);  // Hyp / D
    btn[15]->setEnabled(true);  // EE / E
    btn[20]->setEnabled(true);  // pi / F
}

void NK2Scical::octBinEnableBtn()
{
    btn[28]->setEnabled(true);  // 2
    btn[33]->setEnabled(true);  // 3
    btn[22]->setEnabled(true);  // 4
    btn[27]->setEnabled(true);  // 5
    btn[32]->setEnabled(true);  // 6
    btn[21]->setEnabled(true);  // 7
}

void NK2Scical::hexOctDisableBtn()
{
    btn[26]->setDisabled(true);
    btn[31]->setDisabled(true);
    btn[19]->setDisabled(true);
    btn[18]->setDisabled(true);
    btn[17]->setDisabled(true);
    btn[16]->setDisabled(true);
    btn[15]->setDisabled(true);
    btn[20]->setDisabled(true);
}

void NK2Scical::octBinDisableBtn()
{
    btn[28]->setDisabled(true);
    btn[33]->setDisabled(true);
    btn[22]->setDisabled(true);
    btn[27]->setDisabled(true);
    btn[32]->setDisabled(true);
    btn[21]->setDisabled(true);
}

// Hex letters (A..F) and the decimal function names share the same six keys.
void NK2Scical::decHexEnableBtn()
{
    btn[6]->setEnabled(true);   // 10^x
    btn[7]->setEnabled(true);   // e^x
    btn[29]->setEnabled(true);  // .
    btn[10]->setEnabled(true);  // 2nd
    btn[15]->setText(QStringLiteral("EE"));
    btn[16]->setText(QStringLiteral("Hyp"));
    btn[17]->setText(QStringLiteral("sin"));
    btn[18]->setText(QStringLiteral("cos"));
    btn[19]->setText(QStringLiteral("tan"));
    btn[20]->setText(QStringLiteral("n"));
}

void NK2Scical::decHexDisableBtn()
{
    btn[6]->setDisabled(true);
    btn[7]->setDisabled(true);
    btn[29]->setDisabled(true);
    btn[10]->setDisabled(true);
    btn[15]->setText(QStringLiteral("E"));
    btn[16]->setText(QStringLiteral("D"));
    btn[17]->setText(QStringLiteral("C"));
    btn[18]->setText(QStringLiteral("B"));
    btn[19]->setText(QStringLiteral("A"));
    btn[20]->setText(QStringLiteral("F"));
}

// Number-base modes. iMode: 0 decimal, 1 hex, 2 binary, 3 octal.
void NK2Scical::decimalScical()
{
    if (iMode == 3) {
        hexOctEnableBtn();
        decHexEnableBtn();
    } else if (iMode == 1) {
        decHexEnableBtn();
    } else if (iMode == 0) {
    } else if (iMode == 2) {
        octBinEnableBtn();
        hexOctEnableBtn();
        decHexEnableBtn();
    }
    iMode = 0;
    lblDec->setPixmap(sciPic("pic_scical_decicon.png"));
    lblDec->show();
    lblDeg->show();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM(1);
    setDecButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

void NK2Scical::hexScical()
{
    if (iMode == 3) {
        hexOctEnableBtn();
    } else if (iMode == 1) {
    } else if (iMode == 0) {
        decHexDisableBtn();
    } else if (iMode == 2) {
        octBinEnableBtn();
        hexOctEnableBtn();
    }
    iMode = 1;
    lblDec->setPixmap(sciPic("pic_scical_hexicon.png"));
    scical_key_process_program(0x58);
    lblDec->show();
    lblDeg->hide();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM(0);
    setHexButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

void NK2Scical::binaryScical()
{
    if (iMode == 3) {
        octBinDisableBtn();
    } else if (iMode == 1) {
        hexOctDisableBtn();
        octBinDisableBtn();
    } else if (iMode == 0) {
        decHexDisableBtn();
        hexOctDisableBtn();
        octBinDisableBtn();
    }
    iMode = 2;
    lblDec->setPixmap(sciPic("pic_scical_binicon.png"));
    lblDec->show();
    lblDeg->hide();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM(3);
    setBinButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

void NK2Scical::octavoScical()
{
    if (iMode == 3) {
    } else if (iMode == 1) {
        hexOctDisableBtn();
    } else if (iMode == 0) {
        decHexDisableBtn();
        hexOctDisableBtn();
    } else if (iMode == 2) {
        octBinEnableBtn();
    }
    iMode = 3;
    lblDec->setPixmap(sciPic("pic_scical_octicon.png"));
    lblDec->show();
    lblDeg->hide();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM(2);
    setOctButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

// Angle modes: the trig mode iCalTm (0 degree, 1 radian, 2 gradian) and its icon.
void NK2Scical::degreeScical()
{
    iCalTm = 0;
    lblDeg->setPixmap(sciPic("pic_scical_degicon.png"));
    scical_set_TrigMode();
}

void NK2Scical::radianScical()
{
    iCalTm = 1;
    lblDeg->setPixmap(sciPic("pic_scical_radicon.png"));
    scical_set_TrigMode();
}

void NK2Scical::gradScical()
{
    iCalTm = 2;
    lblDeg->setPixmap(sciPic("pic_scical_gradicon.png"));
    scical_set_TrigMode();
}

// Icon of the trig mode in the angle label (0 degree, 1 radian, 2 gradian, 3 hidden).
void NK2Scical::displayDegreeIcon()
{
    if (iCalTm == 1) {
        lblDeg->setPixmap(sciPic("pic_scical_radicon.png"));
        lblDeg->show();
    } else if (iCalTm == 0) {
        lblDeg->setPixmap(sciPic("pic_scical_degicon.png"));
        lblDeg->show();
    } else if (iCalTm == 2) {
        lblDeg->setPixmap(sciPic("pic_scical_gradicon.png"));
        lblDeg->show();
    } else if (iCalTm == 3) {
        lblDeg->hide();
    }
}

// Menu item of the number base for the sort iCalSort (vendor mapping).
void NK2Scical::setjinzhiPopMenuItemno()
{
    switch (iCalSort) {
    case 1: iJinziItemNo = 2; break;
    case 0: iJinziItemNo = 3; break;
    case 2: iJinziItemNo = 1; break;
    case 3: iJinziItemNo = 0; break;
    default: break;
    }
}

// Menu item of the angle for the trig mode iCalTm (3 maps to 0, as the vendor).
void NK2Scical::setDegreePopMenuItemno()
{
    if (iCalTm == 1)
        iDegreeItemNo = 1;
    else if (iCalTm == 0)
        iDegreeItemNo = 0;
    else if (iCalTm == 2)
        iDegreeItemNo = 2;
    else if (iCalTm == 3)
        iDegreeItemNo = 0;
}

// Number-base icon in the mode label (0 hex, 1 decimal, 2 octal, 3 binary by iCalSort).
void NK2Scical::displayJinziIcon()
{
    switch (iCalSort) {
    case 0:
        lblDec->setPixmap(sciPic("pic_scical_hexicon.png"));
        iJinziItemNo = 3;
        setDegreePopMenuItemno();
        break;
    case 1:
        lblDec->setPixmap(sciPic("pic_scical_decicon.png"));
        iJinziItemNo = 2;
        setDegreePopMenuItemno();
        break;
    case 2:
        lblDec->setPixmap(sciPic("pic_scical_octicon.png"));
        iJinziItemNo = 1;
        setDegreePopMenuItemno();
        break;
    case 3:
        lblDec->setPixmap(sciPic("pic_scical_binicon.png"));
        iJinziItemNo = 0;
        setDegreePopMenuItemno();
        break;
    default:
        break;
    }
}

// A popup menu item that calls a slot of this page and reports its vendor id.
static QAction *addMenuItem(QMenu *menu, const QString &text, int id, NK2Scical *page,
                            void (NK2Scical::*slot)(), void (NK2Scical::*checked)(int))
{
    QAction *a = menu->addAction(text);
    a->setCheckable(true);
    a->setData(id);
    QObject::connect(a, &QAction::triggered, page, [page, slot, checked, id] {
        (page->*checked)(id);       // QPopupMenu::activated(int)
        (page->*slot)();            // the item's receiver slot
    });
    return a;
}

// Number-base menu: four modes, the current one checked; the selection sets iJinziItemNo.
void NK2Scical::jinzhiPopupMenu()
{
    QMenu *menu = new QMenu(this);
    setjinzhiPopMenuItemno();
    QAction *items[4];
    items[0] = addMenuItem(menu, tr(kMenuBin), 0, this, &NK2Scical::binaryScical, &NK2Scical::setMenuJinziItemChecked);
    items[1] = addMenuItem(menu, tr(kMenuOct), 1, this, &NK2Scical::octavoScical, &NK2Scical::setMenuJinziItemChecked);
    items[2] = addMenuItem(menu, tr(kMenuDec), 2, this, &NK2Scical::decimalScical, &NK2Scical::setMenuJinziItemChecked);
    items[3] = addMenuItem(menu, tr(kMenuHex), 3, this, &NK2Scical::hexScical, &NK2Scical::setMenuJinziItemChecked);
    if (iJinziItemNo >= 0 && iJinziItemNo < 4) {
        items[iJinziItemNo]->setChecked(true);
        // (vendor setActiveItem: undone by QPopupMenu::popup, which clears the active item)
    }
    // (Under the title-bar button, which moves right in a wider window on a desktop.)
    QPoint p(200 + (stretch_ ? stretch_->extraWidth() : 0), 0);
    Noah::execPopupMenu(menu, mapToGlobal(p));
    delete menu;
}

// Angle menu: degree, radian, gradian; the current one checked.
void NK2Scical::anglePopupMenu()
{
    setDegreePopMenuItemno();
    // Vendor 0x197ec: the angle menu exists only in decimal mode.
    if (iMode != 0)
        return;
    QMenu *menu = new QMenu(this);
    QAction *items[3];
    items[0] = addMenuItem(menu, tr(kMenuDeg), 0, this, &NK2Scical::degreeScical, &NK2Scical::setMenuJiaoDuItemChecked);
    items[1] = addMenuItem(menu, tr(kMenuRad), 1, this, &NK2Scical::radianScical, &NK2Scical::setMenuJiaoDuItemChecked);
    items[2] = addMenuItem(menu, tr(kMenuGrad), 2, this, &NK2Scical::gradScical, &NK2Scical::setMenuJiaoDuItemChecked);
    if (iDegreeItemNo >= 0 && iDegreeItemNo < 3) {
        items[iDegreeItemNo]->setChecked(true);
        // (vendor setActiveItem: undone by QPopupMenu::popup, which clears the active item)
    }
    QPoint p(257 + (stretch_ ? stretch_->extraWidth() : 0), 0);   // vendor: x 257 (the number-base menu: 200)
    Noah::execPopupMenu(menu, mapToGlobal(p));
    delete menu;
}

void NK2Scical::setMenuJinziItemChecked(int item)
{
    iJinziItemNo = item;
}

void NK2Scical::setMenuJiaoDuItemChecked(int item)
{
    iDegreeItemNo = item;
}

// Picture sets of the four modes (vendor order: 44 normal pictures, 44 update() calls,
// 44 clicked pictures).
void NK2Scical::setButtonPics(const char *const pics[44][2])
{
    for (int i = 0; i < 44; ++i)
        btn[i]->setPixmapData(sciPic(pics[i][0]));
    for (int i = 0; i < 44; ++i)
        btn[i]->update();
    for (int i = 0; i < 44; ++i)
        btn[i]->setClkPixmapData(sciPic(pics[i][1]));
}

void NK2Scical::setDecButtonPicDisplay()
{
    setButtonPics(kPicsDec);
}

void NK2Scical::setHexButtonPicDisplay()
{
    setButtonPics(kPicsHex);
}

void NK2Scical::setOctButtonPicDisplay()
{
    setButtonPics(kPicsOct);
}

void NK2Scical::setBinButtonPicDisplay()
{
    setButtonPics(kPicsBin);
}

void NK2Scical::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!display)
        return;
    // The scientific picture: the panel to row 68, the keypad band from 69 inside a frame
    // (its two bottom rows 212-213); row 70 is plain.
    if (!stretch_)
        stretch_ = new CalcStretch(this, display, { 69, 70, 212, 160, 3, 316 });
    stretch_->apply();
}
