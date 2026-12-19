/*
 * NK2SimpleCalImpl -- the calculator logic of the simple-calculator page (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class (vendor ctor 0x51f20, keyPressEvent 0x55a18,
 * dealStdBtnGrp 0x5516c, dealFuncBtnGrp 0x52ff8, ...). The state machine, the key ->
 * action mapping and the sound sequencing are the vendor's. Qt 2 -> Qt 6 and host changes:
 *  - QButtonGroup::insert -> addButton with the insertion index as id, clicked(int) ->
 *    idClicked(int).
 *  - The sound files are read from Noah::dataDir() + "/calc/" (the vendor's
 *    $OPIEDIR/data/calc/, data being a link to /mnt/Data on the device); the speaker
 *    setting file /Settings/calcSpeakerBin.conf is Noah::settingsDir()/calcSpeakerBin.conf
 *    (same 4-byte binary int).
 *  - simplecaDigitDelKeyProcess sends a stack QKeyEvent (the vendor's heap event leaks).
 *  - playResultSound walks the display text's Latin-1 bytes instead of strcpy-ing them into
 *    a 25-byte stack buffer (the display holds at most 20 characters).
 *  - The vendor debug output (std::cout / printf) goes to the scical.debug category.
 *  - The GBK message texts are written in UTF-8.
 */
#include "nk2simplecalimpl.h"

#include <QLineEdit>

#include "madplayer.h"
#include "noahpaths.h"
#include "scical_debug.h"
#include "sciparser.h"

#include <QApplication>
#include <QByteArray>
#include <QFile>
#include <QFileInfo>
#include <QKeyEvent>
#include <QLabel>

#include <cstdio>

// Sound file names by key index (the vendor builds this table as a local array in each of
// playSound and playSoundOneByOne).
#define SOUND_FILES { \
    "cal_zero.mp3", "cal_one.mp3", "cal_two.mp3", "cal_three.mp3", "cal_four.mp3", \
    "cal_five.mp3", "cal_six.mp3", "cal_seven.mp3", "cal_eight.mp3", "cal_nine.mp3", \
    "cal_point.mp3", "cal_Mp.mp3", "cal_Mm.mp3", "cal_MC.mp3", "cal_MR.mp3", \
    "cal_delete.mp3", "cal_cleanzero.mp3", "cal_clean.mp3", "cal_add.mp3", "cal_sub.mp3", \
    "cal_mul.mp3", "cal_div.mp3", "cal_equ.mp3", "cal_minus.mp3", "cal_percent.mp3", \
    "cal_sqrt.mp3", "cal_invx.mp3", "cal_x_10_d.mp3", "cal_cifang.mp3" }

// Error messages by -iErrState (vendor GBK texts). Index 0 is the normal state.
static const char *const kErrorMessages[11] = {
    /*  0 */ "正常",                                         // 正常
    /*  1 */ "函数功能未实现",           // 函数功能未实现
    /*  2 */ "除数不能为0",                       // 除数不能为0
    /*  3 */ "计算值范围溢出",           // 计算值范围溢出
    /*  4 */ "字符表达式符号错误", // 字符表达式符号错误
    /*  5 */ "字符表达式符号错误",
    /*  6 */ "字符表达式符号错误",
    /*  7 */ "字符表达式符号错误",
    /*  8 */ "输入参数错误",                 // 输入参数错误
    /*  9 */ "不能为负错误(开方)",   // 不能为负错误(开方)
    /* 10 */ "公式语法错误",                 // 公式语法错误
};

// Vendor bounds of getCalcGetLastError: x >= 1e14-0.5 or x <= -(1e14-0.5) is an overflow.
static const double kCalcPos = 99999999999999.5;
static const double kCalcNeg = -99999999999999.5;

static QString speakerConfPath()
{
    return Noah::settingsDir() + QStringLiteral("/calcSpeakerBin.conf");
}

NK2SimpleCalImpl::NK2SimpleCalImpl(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar)
    : NK2SimpleCal(parent, name, f, hasTaskBar)
{
    // Vendor: the five button groups are constructed by value, then the signal is wired.
    connect(this, &NK2SimpleCalImpl::simplecalInit, this, &NK2SimpleCalImpl::simplecalImplInit);
    emit simplecalInit();
}

NK2SimpleCalImpl::~NK2SimpleCalImpl()
{
    // Vendor dtor (0x51d40): stop the sound and release the decoder.
    calcStopMp3();
    DestroyMp3();
}

void NK2SimpleCalImpl::setSoundEnable()
{
}

void NK2SimpleCalImpl::initCalcParam()
{
    iCalState = 2;
    bNeedClear = false;
    dAcc = 0.0;
    dOpd = 0.0;
    iErrState = 0;
    iOperation = 0;
    iDigitFlagState = 0;
    display->setCursorPosition(0);
}

void NK2SimpleCalImpl::labelOprDisplay(QString s)
{
    lblMode2->setText(s);
}

void NK2SimpleCalImpl::calcStopMp3()
{
    iMp3Stop = 1;
    if (!IsMp3OnIdle())
        StopMp3();
}

// Vendor: the result of CalcGetLastError, or -3 (overflow) when x is outside the range.
int NK2SimpleCalImpl::getCalcGetLastError(double x)
{
    int r = CalcGetLastError();
    if (x >= kCalcPos || x <= kCalcNeg)
        r = -3;
    return r;
}

// Two-operand form: dAcc op dOpd (the repeated '='); 0 and 23 give dOpd.
double NK2SimpleCalImpl::execCalcTwice(Operation op)
{
    double r = 0.0;
    switch (op) {
    case OpInput:
    case OpInput23:
        r = dOpd;
        break;
    case OpPlus:
        r = CalcPlus(dAcc, dOpd);
        iErrState = getCalcGetLastError(r);
        break;
    case OpMinus:
        r = CalcMinus(dAcc, dOpd);
        iErrState = getCalcGetLastError(r);
        break;
    case OpMultiply:
        r = CalcMultiply(dAcc, dOpd);
        iErrState = getCalcGetLastError(r);
        break;
    case OpDivide:
        r = CalcDivide(dAcc, dOpd);
        iErrState = getCalcGetLastError(r);
        break;
    default:
        break;
    }
    if (r == 0.0)     // -0.0 becomes +0.0 (vendor)
        r = 0.0;
    return r;
}

void NK2SimpleCalImpl::processACKeyOperate()
{
    initCalcParam();
    display->setText(QStringLiteral("0"));
    labelOprDisplay(QString());
    dMem = 0.0;
    lblMode1->setText(QString());
}

// Speaker-on playback of one sound.
void NK2SimpleCalImpl::callKuPlayMp3File(QString path)
{
    if (!IsMp3OnIdle())
        StopMp3();
    if (iMp3Ok != 1)
        return;
    const QByteArray file = QFile::encodeName(path);
    int size = int(QFileInfo(path).size());
    PlayMp3File(file.constData(), 0, size, 0);
    qApp->processEvents();
}

void NK2SimpleCalImpl::playSound(int idx)
{
    QString base = Noah::dataDir() + QStringLiteral("/calc/");
    const char *files[29] = SOUND_FILES;
    if (iSpeakerOn == 1 && idx >= 0) {
        QString full = base + QString::fromLatin1(files[idx]);
        iMp3Stop = 0;
        callKuPlayMp3File(full);
        for (;;) {
            if (IsMp3OnIdle() != 0) {
                if (idx != 22)           // cal_equ: the stop flag is not set after it
                    iMp3Stop = 1;
                break;
            }
            if (iMp3Stop == 1) {
                calcStopMp3();
                break;
            }
        }
    }
}

void NK2SimpleCalImpl::playSoundOneByOne(int idx)
{
    // Vendor 0x54ad8: no early iMp3Stop check; with iMp3Stop == 1 at entry the do-while
    // still plays once when the player is idle, and otherwise falls out to calcStopMp3().
    QString base = Noah::dataDir() + QStringLiteral("/calc/");
    const char *files[29] = SOUND_FILES;
    if (iSpeakerOn == 1 && idx >= 0) {
        QString full = base + QString::fromLatin1(files[idx]);
        do {
            if (IsMp3OnIdle() != 0) {
                callKuPlayMp3File(full);
                return;
            }
        } while (iMp3Stop != 1);
        calcStopMp3();
    }
}

// Speaks the displayed result: each character maps to a sound (digits and '.', '-', 'X', 'e').
void NK2SimpleCalImpl::playResultSound()
{
    if (iMp3Stop == 1) {
        calcStopMp3();
        return;
    }
    const QByteArray buf = display->text().toLatin1();
    const char chars[15] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', '-', 'X', 'e', 'E' };
    int hasE = 0;
    for (const char *p = buf.constData(); *p != '\0'; p++) {
        for (int k = 0; k < 15; k++) {
            if (chars[k] == *p) {
                int snd = -1;
                if (k < 11)
                    snd = k;
                else if (k == 11)
                    snd = 23;
                else if (k == 12)
                    snd = 18;
                if (k == 13 || k == 14) {
                    hasE = 1;
                    snd = 27;
                }
                if (snd != -1 && iMp3Stop != 1)
                    playSoundOneByOne(snd);
                break;
            }
        }
    }
    if (hasE == 1)
        playSoundOneByOne(28);
    do {
        if (IsMp3OnIdle() != 0) {
            iMp3Stop = 1;
            return;
        }
    } while (iMp3Stop != 1);
    calcStopMp3();
}

// The display text as a number; an unparsable text gives 0 and sets the error -8.
double NK2SimpleCalImpl::simpleCalGetInputValue()
{
    QString s = display->text();
    bool ok = false;
    double v = s.toDouble(&ok);
    if (!ok) {
        v = 0.0;
        iErrState = -8;
    }
    return v;
}

double NK2SimpleCalImpl::execCalcEqu(Operation op)
{
    switch (op) {
    case OpInput:
        return simpleCalGetInputValue();
    default:
        return 0.0;
    }
}

// One-operand form: dAcc op input (ops 19..22); 0 and 23 give the input; others 0.
double NK2SimpleCalImpl::execCalc(Operation op)
{
    double r = 0.0;
    switch (op) {
    case OpInput:
    case OpInput23:
        r = simpleCalGetInputValue();
        break;
    case OpPlus: {
        double in = simpleCalGetInputValue();
        r = CalcPlus(dAcc, in);
        iErrState = getCalcGetLastError(r);
        break;
    }
    case OpMinus: {
        double in = simpleCalGetInputValue();
        r = CalcMinus(dAcc, in);
        iErrState = getCalcGetLastError(r);
        break;
    }
    case OpMultiply: {
        double in = simpleCalGetInputValue();
        r = CalcMultiply(dAcc, in);
        iErrState = getCalcGetLastError(r);
        break;
    }
    case OpDivide: {
        double in = simpleCalGetInputValue();
        r = CalcDivide(dAcc, in);
        iErrState = getCalcGetLastError(r);
        break;
    }
    default:
        break;
    }
    if (r == 0.0)     // -0.0 becomes +0.0 (vendor)
        r = 0.0;
    return r;
}

void NK2SimpleCalImpl::initializeValue()
{
    dMem = 0.0;
    initCalcParam();
    display->setText(QStringLiteral("0"));
}

void NK2SimpleCalImpl::displayErrorMessage()
{
    // Vendor: no range check (every error value set here is -1..-10); the port checks.
    int idx = -iErrState;
    if (idx < 0 || idx > 10)
        idx = 0;
    display->setText(tr(kErrorMessages[idx]));
    initCalcParam();
}

// The sign key: negates the display value; the display gets the number with a trailing
// '.' kept when the text ended with '.'. Returns the negated value (vendor).
double NK2SimpleCalImpl::processMinusSubProgram()
{
    QString text = display->text();
    int endsDot = 0;
    if (text.length() > 1 && text.at(text.length() - 1) == QLatin1Char('.'))
        endsDot = 1;
    double v = CalcNeg(simpleCalGetInputValue());
    iErrState = getCalcGetLastError(v);
    text = QString::number(v, 'g', 14);
    if (endsDot == 1)
        text = text + QStringLiteral(".");
    display->setText(text);
    return v;
}

// Function keys: 0 sign (+/-), 1 percent, 2 square root, 3 reciprocal (1/x). The results
// of 1..3 become the operand (dOpd) and set the result state 2.
void NK2SimpleCalImpl::dealFuncBtnGrp(int id)
{
    if (iErrState < 0)
        return;

    double r;
    switch (id) {
    case 0:
        qCDebug(lcScical) << "iCalState = " << iCalState << " mDigitFlagState = " << iDigitFlagState;
        if (iCalState == 1 && iDigitFlagState == 0) {
            display->setText(QString::number(0.0, 'g', 14));
            dOpd = 0.0;
        } else if (iCalState == 1 && iDigitFlagState == 4) {
            processMinusSubProgram();
            iCalState = 0;
            iDigitFlagState = 0;
            iOperation = 0;
            labelOprDisplay(QString());
        } else {
            dOpd = processMinusSubProgram();
        }
        break;
    case 1:
        r = CalcDivide(simpleCalGetInputValue(), 100.0);
        iErrState = getCalcGetLastError(r);
        display->setText(QString::number(r, 'g', 14));
        iCalState = 2;
        if (bNeedClear) {
            iOperation = 0;
            bNeedClear = false;
        }
        dOpd = r;
        break;
    case 2:
        r = CalcSqrt(simpleCalGetInputValue());
        iErrState = getCalcGetLastError(r);
        qCDebug(lcScical, "----------iErrState=%d---------", iErrState);
        display->setText(QString::number(r, 'g', 14));
        iCalState = 2;
        if (bNeedClear) {
            iOperation = 0;
            bNeedClear = false;
        }
        dOpd = r;
        break;
    case 3:
        r = CalcDivide(1.0, simpleCalGetInputValue());
        iErrState = getCalcGetLastError(r);
        display->setText(QString::number(r, 'g', 14));
        iCalState = 2;
        if (bNeedClear) {
            iOperation = 0;
            bNeedClear = false;
        }
        dOpd = r;
        break;
    }

    if (iErrState < 0) {
        qCDebug(lcScical, "----------iErrState=%d---------", iErrState);
        displayErrorMessage();
    }
    playSound(id + 23);
}

// Digit and '.' key handler: sends the matching key event to the focused QLineEdit. Ids
// follow the button insertion order in simplecalImplInit (0..9 digits, 10 '.', 11 DEL from
// dealCommandBtnGrp).
void NK2SimpleCalImpl::simplecaDigitDelKeyProcess(int param)
{
    const int keys[13] = { Qt::Key_0, Qt::Key_1, Qt::Key_2, Qt::Key_3, Qt::Key_4, Qt::Key_5,
                           Qt::Key_6, Qt::Key_7, Qt::Key_8, Qt::Key_9, Qt::Key_Period,
                           Qt::Key_Backspace, Qt::Key_Delete };
    const char *const texts[13] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", ".", "del", "del" };
    QWidget *w = QApplication::focusWidget();
    // Qt 2: w->inherits("QLineEdit") (the display is the vendor's NK2LineEdit, a QLineEdit).
    if (w == nullptr || !qobject_cast<QLineEdit *>(w))
        return;
    QWidget *focus = QApplication::focusWidget();
    if (focus == nullptr)
        return;
    // Vendor: clamped to 13, one past its tables (every caller passes 0..11).
    if (param > 12)
        param = 12;
    mouseInputFlag = 1;
    QKeyEvent ev(QEvent::KeyPress, keys[param], Qt::NoModifier, QString::fromLatin1(texts[param]),
                 false, 1);
    QApplication::sendEvent(focus, &ev);
}

// Clear / delete keys: id 0 DEL, 1 AC, 2 CE.
void NK2SimpleCalImpl::dealCommandBtnGrp(int id)
{
    calcStopMp3();
    qCDebug(lcScical, "----NK2ScicalImpl::dealCommandBtnGrp(int =%d )-----", id);
    if (iErrState < 0)
        return;

    switch (id) {
    case 1:
        bNeedClear = false;
        processACKeyOperate();
        break;
    case 2:
        bNeedClear = false;
        iErrState = 0;
        if (iCalState == 0) {
            if (iOperation == 0)
                iCalState = 2;
            else
                iCalState = 1;
        } else {
            initCalcParam();
            labelOprDisplay(QString());
        }
        display->setText(QStringLiteral("0"));
        break;
    case 0:
        if (iCalState == 0)       // DEL edits the input only while it is being typed
            simplecaDigitDelKeyProcess(11);
        break;
    }

    if (iErrState < 0)
        displayErrorMessage();
    playSound(id + 15);
}

// Digit keys 0..9 and '.' (id 0..10).
void NK2SimpleCalImpl::dealDigitBtnGrp(int id)
{
    calcStopMp3();
    bNeedClear = false;
    if (iCalState == 1 && iDigitFlagState == 4) {
        iCalState = 0;
        iDigitFlagState = 0;
        iOperation = 0;
        labelOprDisplay(QString());
        // Vendor 0x53ec0: the reset clears the display to "".
        display->setText(QString());
    }
    // Vendor 0x53ca4..0x53f74: after an operator (iCalState != 0) the display is normalised
    // to "0" when it holds anything else, so the first digit replaces the display.
    QString cur = display->text();
    if (iCalState != 0) {
        if (QLatin1String("0") != display->text()) {
            cur = QStringLiteral("0");
            display->setText(cur);
        }
        iCalState = 0;
    }
    simplecaDigitDelKeyProcess(id);
    if (iErrState < 0)
        displayErrorMessage();
    iDigitFlagState = 1;
    playSound(id);
}

// Memory keys: 0 M+, 1 M-, 2 MC, 3 MR. With an error only MR works; M+/M- do nothing
// unless iErrState is 0.
void NK2SimpleCalImpl::dealmemoryBtnGrp(int id)
{
    calcStopMp3();
    qCDebug(lcScical, "----NK2ScicalImpl::dealmemoryBtnGrp(int =%d )-----", id);
    if (iErrState < 0 && id != 3)
        return;

    switch (id) {
    case 0:
        if (iErrState == 0) {
            double in = simpleCalGetInputValue();
            dMem = CalcPlus(dMem, in);
            checkMemoryDisplay();
            iCalState = 2;
        }
        break;
    case 1:
        if (iErrState == 0) {
            double in = simpleCalGetInputValue();
            dMem = CalcMinus(dMem, in);
            checkMemoryDisplay();
            iCalState = 2;
        }
        break;
    case 2:
        dMem = 0.0;
        checkMemoryDisplay();
        iCalState = 2;
        break;
    case 3:
        display->setText(QString::number(dMem, 'g', 14));
        if (iCalState != 0)
            iCalState = 0;
        if (bNeedClear)
            iOperation = 0;
        iDigitFlagState = 1;
        break;
    }

    if (iErrState < 0)
        displayErrorMessage();
    playSound(id + 11);
}

// Memory label: "M" when the memory is not zero.
void NK2SimpleCalImpl::checkMemoryDisplay()
{
    if (dMem == 0.0)
        lblMode1->setText(QString());
    else
        lblMode1->setText(QStringLiteral("M"));
}

// Operators and '=': 0 +, 1 -, 2 x, 3 /, 4 =.
void NK2SimpleCalImpl::dealStdBtnGrp(int id)
{
    calcStopMp3();
    bNeedClear = false;
    if (iErrState < 0)
        return;

    // Vendor: a jump-table switch with each operator case written out.
    switch (id) {
    case 0:
        if (iCalState == 0)
            dAcc = execCalc(Operation(iOperation));
        else if (iCalState == 1)
            ;
        else if (iCalState == 2)
            dAcc = execCalc(Operation(iOperation));
        iOperation = 19;
        iCalState = 1;
        display->setText(QString::number(dAcc, 'g', 14));
        iDigitFlagState = 0;
        labelOprDisplay(QStringLiteral("+"));
        break;
    case 1:
        if (iCalState == 0)
            dAcc = execCalc(Operation(iOperation));
        else if (iCalState == 1)
            ;
        else if (iCalState == 2)
            dAcc = execCalc(Operation(iOperation));
        iOperation = 20;
        iCalState = 1;
        display->setText(QString::number(dAcc, 'g', 14));
        iDigitFlagState = 0;
        labelOprDisplay(QStringLiteral("-"));
        break;
    case 2:
        if (iCalState == 0)
            dAcc = execCalc(Operation(iOperation));
        else if (iCalState == 1)
            ;
        else if (iCalState == 2)
            dAcc = execCalc(Operation(iOperation));
        iOperation = 21;
        iCalState = 1;
        display->setText(QString::number(dAcc, 'g', 14));
        iDigitFlagState = 0;
        labelOprDisplay(QStringLiteral("x"));
        break;
    case 3:
        if (iCalState == 0)
            dAcc = execCalc(Operation(iOperation));
        else if (iCalState == 1)
            ;
        else if (iCalState == 2)
            dAcc = execCalc(Operation(iOperation));
        iOperation = 22;
        iCalState = 1;
        display->setText(QString::number(dAcc, 'g', 14));
        iDigitFlagState = 0;
        labelOprDisplay(QStringLiteral("/"));
        break;
    case 4: {
        // '=': the input becomes dOpd unless state 1 has digits pending; the pending
        // operation is then applied: 0/2 execCalc, 1 execCalcTwice (the repeated '=').
        double r;
        if (!(iCalState == 1 && iDigitFlagState != 0))
            dOpd = simpleCalGetInputValue();
        if (iCalState == 0) {
            r = execCalc(Operation(iOperation));
            dAcc = r;
            display->setText(QString::number(r, 'g', 14));
        } else if (iCalState == 1) {
            r = execCalcTwice(Operation(iOperation));
            dAcc = r;
            display->setText(QString::number(r, 'g', 14));
        } else if (iCalState == 2) {
            r = execCalc(Operation(iOperation));
            dAcc = r;
            display->setText(QString::number(r, 'g', 14));
        }
        bNeedClear = true;
        iCalState = 1;
        iDigitFlagState = 4;
        break;
    }
    }

    if (iErrState < 0)
        displayErrorMessage();
    calcStopMp3();
    iMp3Stop = 0;
    playSound(id + 18);
    if (id == 4)
        playResultSound();
    iMp3Stop = 1;
}

// Speaker setting file (4-byte int), created when missing.
void NK2SimpleCalImpl::saveCalcSpeakerSet()
{
    const QByteArray path = QFile::encodeName(speakerConfPath());
    if (!QFile::exists(speakerConfPath())) {
        FILE *t = std::fopen(path.constData(), "ab");
        if (t)
            std::fclose(t);
    }
    FILE *fp = std::fopen(path.constData(), "r+b");
    if (fp) {
        std::fseek(fp, 0, SEEK_SET);
        std::fwrite(&iSpeakerOn, 4, 1, fp);
        std::fclose(fp);
    }
}

void NK2SimpleCalImpl::loadCalcSpeakerSet()
{
    const QByteArray path = QFile::encodeName(speakerConfPath());
    if (QFile::exists(speakerConfPath())) {
        FILE *fp = std::fopen(path.constData(), "rb");
        if (fp) {
            std::fseek(fp, 0, SEEK_SET);
            if (std::fread(&iSpeakerOn, 4, 1, fp) != 1) {
                // (vendor: fread result unchecked; an empty file keeps the old value)
            }
            std::fclose(fp);
        } else {
            iSpeakerOn = 1;
        }
    } else {
        iSpeakerOn = 1;
        saveCalcSpeakerSet();
    }
}

// The key-release path of the simple calculator: focus the display, clear the pending
// key state and restore the speaker setting.
void NK2SimpleCalImpl::processACKey()
{
    display->setFocus();
    processACKeyOperate();
    loadCalcSpeakerSet();
    mouseInputFlag = 0;
}

void NK2SimpleCalImpl::simplecalImplInit()
{
    initializeValue();

    // Digit keys (ids in insertion order: 0..9, then '.').
    const int digits[11] = { 7, 6, 10, 14, 5, 9, 13, 4, 8, 12, 11 };
    for (int i = 0; i < 11; ++i)
        grp1.addButton(btn[digits[i]], i);
    connect(&grp1, &QButtonGroup::idClicked, this, &NK2SimpleCalImpl::dealDigitBtnGrp);

    // Memory keys: M+ M- MC MR.
    const int memory[4] = { 0, 1, 2, 3 };
    for (int i = 0; i < 4; ++i)
        grp2.addButton(btn[memory[i]], i);
    connect(&grp2, &QButtonGroup::idClicked, this, &NK2SimpleCalImpl::dealmemoryBtnGrp);

    // DEL AC CE.
    const int command[3] = { 24, 25, 20 };
    for (int i = 0; i < 3; ++i)
        grp3.addButton(btn[command[i]], i);
    connect(&grp3, &QButtonGroup::idClicked, this, &NK2SimpleCalImpl::dealCommandBtnGrp);

    // + - x / =.
    const int stdKeys[5] = { 16, 17, 18, 19, 26 };
    for (int i = 0; i < 5; ++i)
        grp4.addButton(btn[stdKeys[i]], i);
    connect(&grp4, &QButtonGroup::idClicked, this, &NK2SimpleCalImpl::dealStdBtnGrp);

    // +/- % sqrt 1/x.
    const int func[4] = { 15, 21, 22, 23 };
    for (int i = 0; i < 4; ++i)
        grp5.addButton(btn[func[i]], i);
    connect(&grp5, &QButtonGroup::idClicked, this, &NK2SimpleCalImpl::dealFuncBtnGrp);

    connect(this, &NK2SimpleCal::calcSpeakerChange, this, &NK2SimpleCalImpl::saveCalcSpeakerSet);
    loadCalcSpeakerSet();

    mouseInputFlag = 0;
    iMp3Ok = InitMp3();
}

// Keys: Enter/Return '=', digits and '.', Backspace/Delete DEL (vendor: an if-chain).
void NK2SimpleCalImpl::keyPressEvent(QKeyEvent *e)
{
    calcStopMp3();
    int key = e->key();
    if (key == Qt::Key_Return)
        dealStdBtnGrp(4);
    else if (key == Qt::Key_Enter)
        dealStdBtnGrp(4);
    else if (key == '0')
        dealDigitBtnGrp(0);
    else if (key == '1')
        dealDigitBtnGrp(1);
    else if (key == '2')
        dealDigitBtnGrp(2);
    else if (key == '3')
        dealDigitBtnGrp(3);
    else if (key == '4')
        dealDigitBtnGrp(4);
    else if (key == '5')
        dealDigitBtnGrp(5);
    else if (key == '6')
        dealDigitBtnGrp(6);
    else if (key == '7')
        dealDigitBtnGrp(7);
    else if (key == '8')
        dealDigitBtnGrp(8);
    else if (key == '9')
        dealDigitBtnGrp(9);
    else if (key == '.')
        dealDigitBtnGrp(10);
    else if (key == Qt::Key_Backspace)
        dealCommandBtnGrp(0);
    else if (key == Qt::Key_Delete)
        dealCommandBtnGrp(0);
}
