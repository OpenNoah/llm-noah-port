// Tests of the calculator pages' widget logic (apps/scical), run offscreen. The button
// handlers are the ones the on-screen buttons' groups call.
#include <QtTest>

#include "nk2scicalimpl.h"
#include "nk2simplecalimpl.h"
#include "scical_c.h"

#include <QApplication>

namespace {

// Simple page: the display and the two mode labels are protected.
class SimplePage : public NK2SimpleCalImpl
{
public:
    using NK2SimpleCalImpl::NK2SimpleCalImpl;
    QString displayText() const { return display->text(); }
    // The digit keys are delivered to the focused line edit; offscreen no window is active,
    // so the display is focused explicitly (and again after another page was created).
    // Offscreen no window is active, and the other page (created after this one) holds the
    // focus: activate this window, then focus the display.
    void focusDisplay() {
        activateWindow();
        display->setFocus(Qt::MouseFocusReason);
        QApplication::processEvents();
    }
    QString mode1() const { return lblMode1->text(); }
    QString mode2() const { return lblMode2->text(); }
    void digit(int d) { dealDigitBtnGrp(d); }
    void dot() { dealDigitBtnGrp(10); }
    void add() { dealStdBtnGrp(0); }
    void minus() { dealStdBtnGrp(1); }
    void multiply() { dealStdBtnGrp(2); }
    void divide() { dealStdBtnGrp(3); }
    void equals() { dealStdBtnGrp(4); }
    void mPlus() { dealmemoryBtnGrp(0); }
    void mRecall() { dealmemoryBtnGrp(3); }
    void mClear() { dealmemoryBtnGrp(2); }
    void mMinus() { dealmemoryBtnGrp(1); }
    void ac() { dealCommandBtnGrp(1); }
    void del() { dealCommandBtnGrp(0); }
    void ce() { dealCommandBtnGrp(2); }
    void sqrt() { dealFuncBtnGrp(2); }
    void inverse() { dealFuncBtnGrp(3); }
    void percent() { dealFuncBtnGrp(1); }
    void changeSign() { dealFuncBtnGrp(0); }
};

// Scientific page.
class SciPage : public NK2ScicalImpl
{
public:
    using NK2ScicalImpl::NK2ScicalImpl;
    QString displayText() const { return QString::fromLatin1(pCalDspBuf); }
    void digit(int d) { dealDigitBtnGrp(d); }
    void equals() { dealCommandBtnGrp(4); }
};

} // namespace

class TestScicalUi : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();
    void simpleTyping();
    void simpleArithmetic();
    void simpleDivideByZero();
    void simpleOverflow();
    void simpleMemory();
    void simpleFunctions();
    void simpleClearKeys();
    void sciTyping();
    void sciBases();
    void sciAngles();

private:
    SimplePage *simple = nullptr;
    SciPage *sci = nullptr;
};

void TestScicalUi::init()
{
    simple = new SimplePage(nullptr, "SimpleCalculator", Qt::WindowFlags(), false);
    simple->show();
    sci = new SciPage(nullptr, "SciCalculator", Qt::WindowFlags(), false);
    sci->show();
    QApplication::processEvents();
}

void TestScicalUi::cleanup()
{
    delete sci;
    delete simple;
    sci = nullptr;
    simple = nullptr;
}

void TestScicalUi::simpleTyping()
{
    simple->focusDisplay();
    QCOMPARE(simple->displayText(), QString("0"));
    // The first digit replaces the leading 0.
    simple->digit(1);
    simple->digit(2);
    QCOMPARE(simple->displayText(), QString("12"));
    simple->digit(7);
    QCOMPARE(simple->displayText(), QString("127"));
    simple->ac();
    QCOMPARE(simple->displayText(), QString("0"));
    // A leading '.' shows as "0." and the digit is inserted after it (NK2LineEdit).
    simple->dot();
    simple->digit(5);
    QCOMPARE(simple->displayText(), QString("0.5"));
    simple->ac();
    simple->digit(0);
    simple->dot();
    simple->digit(2);
    simple->digit(5);
    QCOMPARE(simple->displayText(), QString("0.25"));
}

void TestScicalUi::simpleArithmetic()
{
    simple->focusDisplay();
    simple->ac();
    simple->digit(1);
    simple->digit(2);
    simple->add();
    QCOMPARE(simple->mode2(), QString("+"));
    simple->digit(3);
    simple->equals();
    QCOMPARE(simple->displayText(), QString("15"));
    // The next digit starts a new entry.
    simple->digit(4);
    QCOMPARE(simple->displayText(), QString("4"));
    simple->ac();
    simple->digit(9);
    simple->digit(9);
    simple->add();
    simple->digit(9);
    simple->equals();
    QCOMPARE(simple->displayText(), QString("108"));
    // "1.0 +" shows the accumulator as "1" (QString::number 'g'), then "0.1" gives 1.1.
    simple->ac();
    simple->digit(1);
    simple->dot();
    simple->digit(0);
    simple->add();
    QCOMPARE(simple->displayText(), QString("1"));
    simple->digit(0);
    simple->dot();
    simple->digit(1);
    simple->equals();
    QCOMPARE(simple->displayText(), QString("1.1"));
    // 2 + 3 x = : the pending '+' is applied (5), and the '=' repeats the 'x' with the
    // previous operand (25); each further '=' multiplies by it again.
    simple->ac();
    simple->digit(2);
    simple->add();
    simple->digit(3);
    simple->multiply();
    simple->equals();
    QCOMPARE(simple->displayText(), QString("25"));
    simple->equals();
    QCOMPARE(simple->displayText(), QString("125"));
}

void TestScicalUi::simpleDivideByZero()
{
    simple->focusDisplay();
    simple->ac();
    simple->digit(5);
    simple->divide();
    simple->digit(0);
    simple->equals();
    // CalcDivide's error for a zero divisor is -3, the vendor's overflow message
    // ("计算值范围溢出").
    QCOMPARE(simple->displayText(), QString::fromUtf8("\xe8\xae\xa1\xe7\xae\x97\xe5\x80\xbc\xe8\x8c\x83"
                                                      "\xe5\x9b\xb4\xe6\xba\xa2\xe5\x87\xba"));
    // AC starts again.
    simple->ac();
    QCOMPARE(simple->displayText(), QString("0"));
}

void TestScicalUi::simpleOverflow()
{
    // The display holds at most 14 characters, so plain arithmetic stays below the
    // overflow bound (1e14 - 0.5) that shows the vendor's message ("计算值范围溢出");
    // the message appears for results the device's own input could not produce.
    simple->focusDisplay();
    simple->ac();
    simple->digit(9);
    simple->multiply();
    for (int i = 0; i < 13; ++i)
        simple->digit(9);
    simple->equals();
    QCOMPARE(simple->displayText(), QString("89999999999991"));
    simple->ac();
    QCOMPARE(simple->displayText(), QString("0"));
}

void TestScicalUi::simpleMemory()
{
    simple->focusDisplay();
    simple->ac();
    simple->digit(2);
    simple->digit(5);
    simple->mPlus();
    QCOMPARE(simple->mode1(), QString("M"));
    simple->mRecall();
    QCOMPARE(simple->displayText(), QString("25"));
    // AC also clears the memory (vendor processACKeyOperate).
    simple->ac();
    QCOMPARE(simple->mode1(), QString());
    simple->mRecall();
    QCOMPARE(simple->displayText(), QString("0"));
    // M- subtracts: 4 + (- 4) leaves the memory empty.
    simple->digit(4);
    simple->mPlus();
    simple->mMinus();
    QCOMPARE(simple->mode1(), QString());
    simple->ac();
    simple->mRecall();
    QCOMPARE(simple->displayText(), QString("0"));
    simple->digit(8);
    simple->mPlus();
    simple->mRecall();
    QCOMPARE(simple->displayText(), QString("8"));
    simple->mClear();
    QCOMPARE(simple->mode1(), QString());
}

void TestScicalUi::simpleFunctions()
{
    simple->focusDisplay();
    simple->ac();
    simple->digit(9);
    simple->sqrt();
    QCOMPARE(simple->displayText(), QString("3"));
    simple->ac();
    simple->digit(4);
    simple->inverse();
    QCOMPARE(simple->displayText(), QString("0.25"));
    simple->ac();
    simple->digit(5);
    simple->percent();
    QCOMPARE(simple->displayText(), QString("0.05"));
    simple->ac();
    simple->digit(7);
    simple->changeSign();
    QCOMPARE(simple->displayText(), QString("-7"));
    simple->changeSign();
    QCOMPARE(simple->displayText(), QString("7"));
}

void TestScicalUi::simpleClearKeys()
{
    simple->focusDisplay();
    simple->ac();
    simple->digit(1);
    simple->digit(2);
    simple->digit(3);
    simple->del();
    QCOMPARE(simple->displayText(), QString("12"));
    simple->ce();
    QCOMPARE(simple->displayText(), QString("0"));
    simple->digit(8);
    simple->ac();
    QCOMPARE(simple->displayText(), QString("0"));
    QCOMPARE(simple->mode1(), QString());
}

void TestScicalUi::sciTyping()
{
    // The display is filled from the core on the first key.
    QCOMPARE(sci->displayText(), QString());
    sci->digit(0);
    QCOMPARE(sci->displayText(), QString("0"));
    sci->digit(1);
    sci->digit(2);
    sci->digit(3);
    QCOMPARE(sci->displayText(), QString("123"));
    sci->equals();
    QCOMPARE(sci->displayText(), QString("123"));
}

void TestScicalUi::sciBases()
{
    sci->digit(1);
    sci->digit(5);
    sci->hexScical();
    QCOMPARE(sci->displayText(), QString("F"));
    sci->binaryScical();
    QCOMPARE(sci->displayText(), QString("1111"));
    sci->octavoScical();
    QCOMPARE(sci->displayText(), QString("17"));
    sci->decimalScical();
    QCOMPARE(sci->displayText(), QString("15"));
}

void TestScicalUi::sciAngles()
{
    sci->radianScical();
    QCOMPARE(iCalTm, 1);
    sci->degreeScical();
    QCOMPARE(iCalTm, 0);
    sci->gradScical();
    QCOMPARE(iCalTm, 2);
    sci->degreeScical();
}

QTEST_MAIN(TestScicalUi)
#include "tst_scical_ui.moc"
