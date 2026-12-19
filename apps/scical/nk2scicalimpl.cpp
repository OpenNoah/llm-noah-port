/*
 * NK2ScicalImpl -- the key logic of the scientific-calculator page (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class (vendor ctor 0x55280, scicalImplInit 0x54ce0,
 * the key handlers 0x54600 .. 0x56954, the error dialog 0x455f4). Qt 2 -> Qt 6:
 *  - QButtonGroup::insert -> addButton(button, insertion index), clicked(int) -> idClicked.
 *  - The error dialog QMessageBox is NMMessageBox (the device look). The vendor creates it
 *    without a parent (centred on the 320x240 screen); the port parents it to the page so
 *    that it is centred over the calculator window.
 *  - timerEvent: the vendor synchronously sends a heap QCloseEvent to the dialog (leaked);
 *    the port sends a stack event. killTimers() (all timers of the object) is kept by
 *    remembering the timer ids.
 *  - The display text is pCalDspBuf decoded from GBK (the device's local codec).
 *  - The vendor debug printf lines go to the scical.debug category.
 */
#include "nk2scicalimpl.h"

#include "nmmessagebox.h"
#include "noahgbk.h"
#include "scical_c.h"
#include "scical_debug.h"

#include <QApplication>
#include <QCloseEvent>
#include <QKeyEvent>
#include <QTimerEvent>

#include <cstring>

// Error texts (vendor GBK).
static const char kErrGeneric[] = "  错   误 ！   ";          // "  错   误 ！   "
static const char kErrNotImpl[] = "函 数 未 实 现";     // 函 数 未 实 现
static const char kErrDivZero[] = "除数不能为0";         // 除数不能为0
static const char kErrOverflow[] = "计算值范围溢出"; // 计算值范围溢出
static const char kErrSymbol[] = "字符表达式符号错误";   // 字符表达式符号错误
static const char kErrExponent[] = "字符表达式指数错误"; // 字符表达式指数错误
static const char kErrChar[] = "字符表达式字符错误";     // 字符表达式字符错误
static const char kErrSyntax[] = "语 法 错 误 !";            // 语 法 错 误 !
static const char kTitleHint[] = "提示";                              // 提示
static const char kTitleErr[] = "错  误 ！";                      // 错  误 ！
static const char kBtnOk[] = "确定";                                  // 确定

NK2ScicalImpl::NK2ScicalImpl(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar)
    : NK2Scical(parent, name, f, hasTaskBar)
{
    connect(this, &NK2ScicalImpl::scicalInit, this, &NK2ScicalImpl::scicalImplInit);
    emit scicalInit();
    iKeyCode = -1;
    pErrBox = nullptr;
}

// Wires the key groups to their handlers (vendor order: group, then the connects).
void NK2ScicalImpl::scicalImplInit()
{
    auto fill = [this](QButtonGroup &g, std::initializer_list<int> members) {
        int id = 0;
        for (int m : members)
            g.addButton(btn[m], id++);
    };

    // Digits 0..9 (ids in insertion order).
    fill(grp0, { 24, 23, 28, 33, 22, 27, 32, 21, 26, 31 });
    connect(&grp0, &QButtonGroup::idClicked, this, &NK2ScicalImpl::dealDigitBtnGrp);

    // Memory keys: MR, MC, M-, M+.
    fill(grp1, { 1, 2, 3, 4 });
    connect(&grp1, &QButtonGroup::idClicked, this, &NK2ScicalImpl::dealmemoryBtnGrp);

    // Command keys: 2nd, <-, AC, CE, =.
    fill(grp2, { 10, 40, 41, 42, 43 });
    connect(&grp2, &QButtonGroup::idClicked, this, &NK2ScicalImpl::dealCommandBtnGrp);

    // Operators and brackets: + - * / ( . ).
    fill(grp3, { 35, 36, 37, 38, 25, 29, 30 });
    connect(&grp3, &QButtonGroup::idClicked, this, &NK2ScicalImpl::dealStdBtnGrp);

    // Function keys (one argument): N! rnd 10^x e^x x^2 log ln sqrt +/- %.
    fill(grp4, { 0, 5, 6, 7, 9, 11, 12, 14, 34, 39 });
    connect(&grp4, &QButtonGroup::idClicked, this, &NK2ScicalImpl::dealOneFuncBtnGrp);

    // Two-operand functions: x^y and the root.
    fill(grp5, { 8, 13 });
    connect(&grp5, &QButtonGroup::idClicked, this, &NK2ScicalImpl::dealTwoFuncBtnGrp);

    // Conversion keys: tan cos sin Hyp EE pi.
    fill(grp6, { 19, 18, 17, 16, 15, 20 });
    connect(&grp6, &QButtonGroup::idClicked, this, &NK2ScicalImpl::dealConvBtnGrp);

    connect(this, &NK2Scical::ScicalImpl_scical_display_pCalDspBuf, this,
            &NK2ScicalImpl::scical_display_pCalDspBuf);
    connect(display, &NK2MultiLineEdit::calculator_equ_process_signal, this,
            &NK2ScicalImpl::calculator_equ_process_program);
}

void NK2ScicalImpl::killTimers()
{
    for (int id : std::as_const(timers_))
        killTimer(id);
    timers_.clear();
}

// Vendor: the timer (started by the error dialog) synchronously sends a close event to the
// dialog.
void NK2ScicalImpl::timerEvent(QTimerEvent *)
{
    if (pErrBox == nullptr)
        return;
    killTimers();
    QCloseEvent ev;
    QApplication::sendEvent(pErrBox, &ev);
}

// Enter/Return runs the '=' command.
void NK2ScicalImpl::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Enter)
        dealCommandBtnGrp(4);
}

double NK2ScicalImpl::execOptCalc()
{
    return 0.0;
}

void NK2ScicalImpl::processACKey()
{
    display->setFocus();
    dealCommandBtnGrp(2);
}

void NK2ScicalImpl::callScical_key_process_program(int key)
{
    scical_key_process_program(key);
}

void NK2ScicalImpl::calculator_equ_process_program()
{
    dealCommandBtnGrp(4);
}

void NK2ScicalImpl::displayErrorMessage()
{
    popErrorInformation();
}

void NK2ScicalImpl::deleteOperation()
{
    iKeyCode = 0xae;
    callScical_key_process_program(0xae);
    scical_display_pCalDspBuf();
}

void NK2ScicalImpl::scical_display_pCalDspBuf()
{
    if (_CalcErr < 0) {
        displayErrorMessage();
        return;
    }
    display_m_pLineedit();
    if (fCalMNum == 0.0)
        lblMem->hide();
    else
        lblMem->show();

    if (iCalInv == 1)
        lbl2nd->show();
    else
        lbl2nd->hide();
    displayJinziIcon();
    if (iCalHyp == 1)
        lblHyp->show();
    else
        lblHyp->hide();
    displayDegreeIcon();
}

int NK2ScicalImpl::cntBufpCalDspBufLength(char *s)
{
    int n = 0;
    while (*s != 0) {
        s++;
        n++;
    }
    return n;
}

// True when the buffer has a decimal point among the trailing digits.
bool NK2ScicalImpl::checkpCalDspBufHasDecimal(char *s)
{
    int n = cntBufpCalDspBufLength(s);
    const char *p = s + n;
    do {
        p--;
        n--;
        if (*p == '.')
            return true;
    } while (*p >= '0' && *p <= '9' && n > 0);
    return false;
}

// True when the last character is a digit or a decimal point.
bool NK2ScicalImpl::checkpCalDspBufHasLastDigit(char *s)
{
    int n = cntBufpCalDspBufLength(s);
    // Vendor: reads s[-1] for an empty buffer; the port treats that as "no digit".
    if (n == 0)
        return false;
    char c = s[n - 1];
    return c == '.' || (c >= '0' && c <= '9');
}

void NK2ScicalImpl::display_m_pLineedit()
{
    display->setText(Noah::fromGbk(pCalDspBuf));
}

// The error dialog: the message from the error code (the vendor jump table), a timer that
// closes the dialog after 3 s, then the dialog is run and deleted.
void NK2ScicalImpl::popErrorInformation()
{
    QString msg;
    switch (_CalcErr) {
    case -2:  msg = tr(kErrDivZero); break;
    case -3:  msg = tr(kErrOverflow); break;
    case -10: msg = tr(kErrSyntax); break;
    case -1:  msg = tr(kErrNotImpl); break;
    case -4:  msg = tr(kErrSymbol); break;
    case -5:  msg = tr(kErrSymbol); break;
    case -6:  msg = tr(kErrExponent); break;
    case -7:  msg = tr(kErrChar); break;
    default:  msg = tr(kErrGeneric); break;
    }

    pErrBox = new NMMessageBox(tr(kTitleHint), tr(kTitleErr), NMMessageBox::Information, 3, 0, 0,
                               this, true);
    pErrBox->setButtonText(3, tr(kBtnOk));
    pErrBox->setCaption(tr(kTitleHint));
    pErrBox->setText(msg);
    timers_.append(startTimer(3000));
    pErrBox->exec();
    if (pErrBox) {
        delete pErrBox;
        pErrBox = nullptr;
    }

    if (_CalcErr == -10) {
        _CalcErr = 0;
        return;
    }
    dealCommandBtnGrp(3);
}

// Command keys: 0 2nd, 1 <-, 2 AC, 3 CE, 4 '='. The key is taken from the table.
void NK2ScicalImpl::dealCommandBtnGrp(int id)
{
    qCDebug(lcScical, "----NK2ScicalImpl::dealCommandBtnGrp(int =%d )-----", id);
    const int keys[5] = { 90, 174, 76, 83, 74 };
    iKeyCode = keys[id];
    callScical_key_process_program(iKeyCode);
    scical_display_pCalDspBuf();
}

// One-operand function keys (ids 0..9).
void NK2ScicalImpl::dealOneFuncBtnGrp(int id)
{
    qCDebug(lcScical, "----NK2ScicalImpl::dealOneFuncBtnGrp(int =%d )-----", id);
    const int keys[10] = { 108, 89, 84, 98, 105, 107, 106, 103, 71, 85 };
    iKeyCode = keys[id];
    callScical_key_process_program(iKeyCode);
    scical_display_pCalDspBuf();
}

// Two-operand function keys (ids 0..1).
void NK2ScicalImpl::dealTwoFuncBtnGrp(int id)
{
    qCDebug(lcScical, "----NK2ScicalImpl::dealTwoFuncBtnGrp(int =%d )-----", id);
    const int keys[2] = { 104, 102 };
    iKeyCode = keys[id];
    callScical_key_process_program(iKeyCode);
    scical_display_pCalDspBuf();
}

// Operators and brackets (ids 0..6); id 5 ('.') on an empty display first sends '0'.
void NK2ScicalImpl::dealStdBtnGrp(int id)
{
    qCDebug(lcScical, "----NK2ScicalImpl::dealStdBtnGrp(int =%d )-----", id);
    const int keys[7] = { 73, 120, 117, 114, 81, 72, 82 };
    if (id == 5 && std::strcmp(pCalDspBuf, "") == 0) {
        iKeyCode = 0x30;
        callScical_key_process_program(0x30);
    }
    iKeyCode = keys[id];
    callScical_key_process_program(iKeyCode);
    scical_display_pCalDspBuf();
}

// Digit keys 0..9.
void NK2ScicalImpl::dealDigitBtnGrp(int id)
{
    qCDebug(lcScical, "----NK2ScicalImpl::dealDigitBtnGrp(int =%d )-----", id);
    const int keys[10] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57 };
    iKeyCode = keys[id];
    callScical_key_process_program(iKeyCode);
    scical_display_pCalDspBuf();
}

// Memory keys: id 0 MR (recalls the memory value as text), 1 MC, 2 M-, 3 M+.
// Vendor quirks reproduced (0x46670): MR's digit loop runs len+1 times and so also sends
// the NUL's key, -1 (ignored outside formula mode); the display is refreshed on every path.
void NK2ScicalImpl::dealmemoryBtnGrp(int id)
{
    qCDebug(lcScical, "----NK2ScicalImpl::dealmemoryBtnGrp(int =%d )-----", id);
    const int keys[4] = { 111, 110, 112, 113 };
    iKeyCode = keys[id];
    if (id == 0) {
        const int chars[13] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 72, 71, -1 };
        QString s = QString::number(fCalMNum, 'g', 14);
        if (!checkpCalDspBufHasLastDigit(pCalDspBuf)) {
            const QByteArray bytes = s.toLatin1();
            int len = bytes.length();
            const char *p = bytes.constData();
            for (const char *q = p; q <= p + len; q++) {
                int c = *q;
                int idx;
                if (c >= '0' && c <= '9')
                    idx = c - '0';
                else if (c == '.')
                    idx = 10;
                else if (c == '-')
                    idx = 11;
                else
                    idx = 12;
                iKeyCode = chars[idx];
                callScical_key_process_program(iKeyCode);
            }
        }
    } else {
        callScical_key_process_program(iKeyCode);
    }
    scical_display_pCalDspBuf();
}

// Scientific conversion keys: the key table depends on iCalSort, iCalInv and iCalHyp; after
// the key the 2nd/hyp flags are reset for the first three keys (the trig functions).
void NK2ScicalImpl::dealConvBtnGrp(int id)
{
    qCDebug(lcScical, "----NK2ScicalImpl::dealConvBtnGrp(int =%d )-----", id);
    const int invM[6]  = { 'e', 'd', 'c', 'O', 'V', 'a' };        // inv -1, hyp -1
    const int invPN[6] = { '\'', '$', '!', 'O', 'V', 'a' };       // inv 1, hyp -1
    const int invMP[6] = { '&', '#', ' ', 'O', 'V', 'a' };        // inv -1, hyp 1
    const int invPP[6] = { '(', '%', '"', 'O', 'V', 'a' };        // inv 1, hyp 1
    const int hex[6]   = { 'A', 'B', 'C', 'D', 'E', 'F' };
    if (iCalSort == 1) {
        if (iCalInv == -1 && iCalHyp == -1)
            iKeyCode = invM[id];
        if (iCalInv == 1 && iCalHyp == -1)
            iKeyCode = invPN[id];
        if (iCalInv == -1 && iCalHyp == 1)
            iKeyCode = invMP[id];
        if (iCalInv == 1 && iCalHyp == 1)
            iKeyCode = invPP[id];
    } else {
        iKeyCode = hex[id];
    }
    callScical_key_process_program(iKeyCode);   // an unmatched state keeps the last key
    if (id < 3) {
        iCalInv = -1;
        iCalHyp = -1;
    }
    scical_display_pCalDspBuf();
}
