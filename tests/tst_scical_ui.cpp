// Tests of the calculator pages' widget logic (apps/scical), run offscreen. The button
// handlers are the ones the on-screen buttons' groups call.
#include <QtTest>

#include "nk2scicalimpl.h"
#include "nk2simplecalimpl.h"
#include "scical_c.h"

namespace {

// Simple page: the display and the two mode labels are protected.
class SimplePage : public NK2SimpleCalImpl
{
public:
    using NK2SimpleCalImpl::NK2SimpleCalImpl;
    QString displayText() const { return display->text(); }
    QString mode1() const { return lblMode1->text(); }
    QString mode2() const { return lblMode2->text(); }
    void digit(int d) { dealDigitBtnGrp(d); }
    void dot() { dealDigitBtnGrp(10); }
    void add() { dealStdBtnGrp(0); }
    void equals() { dealStdBtnGrp(4); }
    void mPlus() { dealmemoryBtnGrp(0); }
    void mRecall() { dealmemoryBtnGrp(3); }
    void mClear() { dealmemoryBtnGrp(2); }
    void ac() { dealCommandBtnGrp(1); }
    void sqrt() { dealFuncBtnGrp(2); }
};

// Scientific page.
class SciPage : public NK2ScicalImpl
{
public:
    using NK2ScicalImpl::NK2ScicalImpl;
    QString displayText() const { return QString::fromLatin1(pCalDspBuf); }
    void digit(int d) { dealDigitBtnGrp(d); }
    int keyCode() const { return iKeyCode; }
    void equals() { dealCommandBtnGrp(4); }
    void second() { dealCommandBtnGrp(0); }
    void log() { dealOneFuncBtnGrp(5); }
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
    void dumpKeys();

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
    QCOMPARE(simple->displayText(), QString("0"));
    // The first digit replaces the leading 0.
    simple->digit(1);
    simple->digit(2);
    QCOMPARE(simple->displayText(), QString("12"));
    simple->digit(7);
    QCOMPARE(simple->displayText(), QString("127"));
    simple->ac();
    QCOMPARE(simple->displayText(), QString("0"));
    simple->dot();
    simple->digit(5);
    QCOMPARE(simple->displayText(), QString(".5"));
    simple->ac();
    simple->digit(0);
    simple->dot();
    simple->digit(2);
    simple->digit(5);
    QCOMPARE(simple->displayText(), QString("0.25"));
    // More digits than fit are dropped (NK2LineEdit's maximum length).
    simple->ac();
    for (int i = 0; i < 25; ++i)
        simple->digit(1);
    QCOMPARE(simple->displayText().length(), 20);
}

void TestScicalUi::simpleArithmetic()
{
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
    simple->ac();
    simple->digit(1);
    simple->digit(0);
    simple->dot();
    simple->digit(5);
    simple->add();
    simple->digit(0);
    simple->dot();
    simple->digit(5);
    simple->equals();
    QCOMPARE(simple->displayText(), QString("11"));
    simple->ac();
    simple->digit(1);
    simple->dot();
    simple->digit(0);
    simple->add();
    simple->digit(0);
    simple->digit(1);
    simple->equals();
    QCOMPARE(simple->displayText(), QString("1.01"));
}

void TestScicalUi::simpleDivideByZero()
{
    simple->ac();
    simple->digit(5);
    simple->dealStdBtnGrp(3);       // '/'
    simple->digit(0);
    simple->equals();
    // The vendor's message for a zero divisor ("除数不能为0").
    QVERIFY(simple->displayText() != QString("0"));
    QVERIFY(!simple->displayText().endsWith(QLatin1Char('0')));
    // Any key after the message starts again from 0.
    simple->ac();
    QCOMPARE(simple->displayText(), QString("0"));
}

void TestScicalUi::simpleOverflow()
{
    simple->ac();
    simple->digit(9);
    for (int i = 0; i < 13; ++i)
        simple->digit(9);
    simple->equals();
    // The vendor's overflow message ("计算值范围溢出"), as in the device screenshot.
    const QString msg = QString::fromUtf8("\xe8\xae\xa1\xe7\xae\x97\xe5\x80\xbc\xe8\x8c\x83\xe5\x9b\xb4"
                                          "\xe6\xba\xa2\xe5\x87\xba");   // 计算值范围溢出
    QCOMPARE(simple->displayText(), msg);
    simple->ac();
    QCOMPARE(simple->displayText(), QString("0"));
}

void TestScicalUi::simpleMemory()
{
    simple->ac();
    simple->digit(2);
    simple->digit(5);
    simple->mPlus();
    QCOMPARE(simple->mode1(), QString("M"));
    simple->ac();
    simple->mRecall();
    QCOMPARE(simple->displayText(), QString("25"));
    simple->digit(1);
    simple->digit(0);
    simple->mPlus();
    simple->ac();
    simple->mRecall();
    QCOMPARE(simple->displayText(), QString("35"));
    simple->mClear();
    QCOMPARE(simple->mode1(), QString());
    simple->ac();
    simple->mRecall();
    QCOMPARE(simple->displayText(), QString("0"));
}

void TestScicalUi::simpleFunctions()
{
    simple->ac();
    simple->digit(9);
    simple->sqrt();
    QCOMPARE(simple->displayText(), QString("3"));
    simple->ac();
    simple->digit(4);
    simple->dealFuncBtnGrp(3);      // 1/x
    QCOMPARE(simple->displayText(), QString("0.25"));
    simple->ac();
    simple->digit(5);
    simple->dealFuncBtnGrp(1);      // %
    QCOMPARE(simple->displayText(), QString("0.05"));
    simple->ac();
    simple->digit(7);
    simple->dealFuncBtnGrp(0);      // +/-
    QCOMPARE(simple->displayText(), QString("-7"));
    simple->dealFuncBtnGrp(0);
    QCOMPARE(simple->displayText(), QString("7"));
}

void TestScicalUi::simpleClearKeys()
{
    simple->ac();
    simple->digit(1);
    simple->digit(2);
    simple->digit(3);
    simple->dealCommandBtnGrp(0);   // DEL
    QCOMPARE(simple->displayText(), QString("12"));
    simple->dealCommandBtnGrp(2);   // CE
    QCOMPARE(simple->displayText(), QString("0"));
    simple->digit(8);
    simple->ac();
    QCOMPARE(simple->displayText(), QString("0"));
    QCOMPARE(simple->mode1(), QString());
}

void TestScicalUi::sciTyping()
{
    QCOMPARE(sci->displayText(), QString("0"));
    sci->digit(1);
    sci->digit(2);
    sci->digit(3);
    QCOMPARE(sci->displayText(), QString("123"));
    sci->equals();
    QCOMPARE(sci->displayText(), QString("123"));
    sci->second();
    sci->log();                     // 10^(
    sci->digit(2);
    sci->equals();
    QCOMPARE(sci->displayText(), QString("100"));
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

void TestScicalUi::dumpKeys()
{
    for (int g = 3; g <= 6; ++g)
        for (int id = 0; id < 8; ++id) {
            const char *m = g == 3 ? "dealStdBtnGrp" : g == 4 ? "dealOneFuncBtnGrp"
                                                              : g == 5 ? "dealTwoFuncBtnGrp" : "dealConvBtnGrp";
            QMetaObject::invokeMethod(sci, m, id);
            qInfo() << "g" << g << "id" << id << "->" << sci->keyCode();
        }
    for (int g = 2; g <= 5; ++g)
        for (int id = 0; id < 8; ++id) {
            const char *m = g == 2 ? "dealmemoryBtnGrp" : g == 3 ? "dealCommandBtnGrp"
                                                                : g == 4 ? "dealStdBtnGrp" : "dealFuncBtnGrp";
            QMetaObject::invokeMethod(simple, m, id);
            qInfo() << "simple g" << g << "id" << id;
        }
}

QTEST_MAIN(TestScicalUi)
#include "tst_scical_ui.moc"
