// Tests of the vendor calculator logic (apps/scical/core, the reverse-engineered
// libscical.so). The key codes are the ones the calculator pages send.
#include <QtTest>

#include "scical_c.h"

namespace {

enum Key {
    Digit0 = 48,
    Dot = 72,
    Plus = 73,
    Equal = 74,
    Ac = 76,
    Ce = 83,
    Left = 174,
    Sqrt = 103,
    Pow = 104,          // x^y
    Second = 90,
    Factorial = 108,
    Exp10x = 98,
    Square = 105,
    Percent = 85,
    MinusKey = 112,     // '-' key of the page
    Divide = 114,
    Multiply = 117,
    Minus = 120,
    Open = 81,
    Close = 82,
    Pi = 97,           // the "pi" key (labelled "n" in hex mode)
    Tan = 101,
    Log = 107,
    Neg = 71,
};

// Types a fresh calculator (AC, degree mode) and returns the display and error code.
QString type(const std::initializer_list<int> &keys, char *err)
{
    scical_wm_create_init();
    iCalTm = 0;
    scical_set_TrigMode();
    scical_key_process_program(Ac);
    for (int k : keys)
        scical_key_process_program(k);
    *err = _CalcErr;
    return QString::fromLatin1(pCalDspBuf);
}

// Types keys, then selects the number base the way the page's base menu does.
QString typeBase(const std::initializer_list<int> &keys, int sort)
{
    scical_wm_create_init();
    iCalTm = 0;
    scical_set_TrigMode();
    scical_key_process_program(Ac);
    for (int k : keys)
        scical_key_process_program(k);
    scical_WM_NOTIFY_PARM_ID_MENU_NUM(sort);
    return QString::fromLatin1(pCalDspBuf);
}

} // namespace

class TestScicalCore : public QObject
{
    Q_OBJECT

private slots:
    void precedenceAndParentheses();
    void division();
    void errors();
    void decimal();
    void editing();
    void functions();
    void bases();
    void memory();
    void conversions();
};

void TestScicalCore::precedenceAndParentheses()
{
    char e;
    QCOMPARE(type({Digit0 + 1, Plus, Digit0 + 2, Multiply, Digit0 + 3, Equal}, &e), QString("7"));
    QCOMPARE(e, char(0));
    QCOMPARE(type({Digit0 + 1, Plus, Digit0 + 2, Multiply, Digit0 + 3, Minus, Digit0 + 4, Equal}, &e),
             QString("3"));
    QCOMPARE(type({Digit0 + 2, Plus, Digit0 + 3, Multiply, Open, Digit0 + 4, Minus, Digit0 + 1,
                    Close, Equal},
                  &e),
             QString("11"));
    // After a number the '(' token is dropped (vendor): the bracket only opens after an
    // operator or a function token.
    QCOMPARE(type({Digit0 + 1, Plus, Open, Open, Digit0 + 2, Close, Close, Multiply, Digit0 + 3, Equal}, &e),
             QString("7"));
}

void TestScicalCore::division()
{
    char e;
    QCOMPARE(type({Digit0 + 7, Divide, Digit0 + 2, Equal}, &e), QString("3.5"));
    QCOMPARE(type({Digit0 + 9, Divide, Digit0 + 2, Equal}, &e), QString("4.5"));
    QCOMPARE(type({Digit0 + 2, Divide, Digit0 + 4, Equal}, &e), QString("0.5"));
    QCOMPARE(type({Digit0 + 5, Divide, Digit0 + 3, Equal}, &e), QString("1.6666666666667"));
}

void TestScicalCore::errors()
{
    char e;
    // Division by zero: empty display, error -3.
    QCOMPARE(type({Digit0 + 1, Divide, Digit0 + 0, Equal}, &e), QString());
    QCOMPARE(e, char(-3));
    // '(' is dropped after a number, so "1x(3" stays unbalanced; '=' reports the syntax
    // error and leaves the formula on the display (the page then clears it).
    QCOMPARE(type({Digit0 + 1, Multiply, Open, Digit0 + 3, Equal}, &e), QString("1x(3"));
    QCOMPARE(e, char(-10));
    // A stray ')' .
    type({Digit0 + 5, Close, Equal}, &e);
    QCOMPARE(e, char(-10));
}

void TestScicalCore::decimal()
{
    char e;
    // 0.1 + 0.2 formats as the vendor's CalcDouble2Str.
    QCOMPARE(type({Digit0 + 0, Dot, Digit0 + 1, Plus, Digit0 + 0, Dot, Digit0 + 2, Equal}, &e),
             QString("0.3"));
    QCOMPARE(type({Digit0 + 0, Dot, Digit0 + 5, Multiply, Digit0 + 4, Equal}, &e), QString("2"));
    // The point cannot be typed twice.
    QCOMPARE(type({Digit0 + 1, Dot, Digit0 + Dot, Digit0 + 5, Equal}, &e), QString("1.5"));
}

void TestScicalCore::editing()
{
    char e;
    // AC clears.
    QCOMPARE(type({Digit0 + 1, Digit0 + 2, Ac, Digit0 + 5}, &e), QString("5"));
    // CE clears the entry, the pending operator stays.
    // CE empties the display but keeps the formula, so the entry replaces it: 1+2 CE 3 = 3.
    QCOMPARE(type({Digit0 + 1, Plus, Digit0 + 2, Ce, Digit0 + 3, Equal}, &e), QString("3"));
    // Backspace drops the last character; an empty formula shows 0.
    QCOMPARE(type({Digit0 + 1, Digit0 + 0, Digit0 + 0, Left, Left, Left}, &e), QString());
    QCOMPARE(type({Digit0 + 1, Digit0 + 0, Digit0 + 0, Left, Left, Left, Digit0 + 0}, &e), QString("0"));
    QCOMPARE(type({Digit0 + 1, Digit0 + 0, Left, Left}, &e), QString());
    // A lone value, then '=' again.
    QCOMPARE(type({Digit0 + 5, Plus, Digit0 + 3, Equal, Equal}, &e), QString("8"));
    QCOMPARE(type({Digit0 + 9, Equal, Equal}, &e), QString("9"));
    // Unary minus at the start of the formula.
    QCOMPARE(type({Neg, Digit0 + 5, Plus, Digit0 + 8, Equal}, &e), QString("3"));
}

void TestScicalCore::functions()
{
    char e;
    QCOMPARE(type({Digit0 + 5, Factorial, Equal}, &e), QString("120"));
    QCOMPARE(type({Digit0 + 5, Factorial, Multiply, Digit0 + 2, Equal}, &e), QString("240"));
    // % divides by 100.
    QCOMPARE(type({Digit0 + 1, Digit0 + 0, Digit0 + 0, Percent, Equal}, &e), QString("1"));
    QCOMPARE(type({Digit0 + 7, Percent, Digit0 + 3, Equal}, &e), QString("0.07"));
    // sqrt(9) * 2 (the '(' after a function token is dropped by the vendor as well).
    QCOMPARE(type({Sqrt, Digit0 + 9, Close, Multiply, Digit0 + 2, Equal}, &e), QString("6"));
    // The y-th root key leaves a token the parser cannot evaluate: '=' reports the syntax
    // error and keeps the formula.
    QCOMPARE(type({Digit0 + 1, Plus, Digit0 + 2, 102, Digit0 + 56, Close, Equal}, &e),
             QStringLiteral("1+2\u00a1\u00cc"));
    QCOMPARE(e, char(-10));
    // x^y needs both arguments and a closing bracket.
    QCOMPARE(type({Digit0 + 2, Pow, Digit0 + 1, Digit0 + 0, Close, Equal}, &e), QString("1024"));
    // 2nd x^y is the y-th root key (its token the parser does not accept).
    QCOMPARE(type({Digit0 + 2, Second, Pow, Digit0 + 2, Digit0 + 0, Equal}, &e), QString("2^(20"));
    // x^2.
    QCOMPARE(type({Digit0 + 5, Square, Equal}, &e), QString("25"));
    // 10^x and e^x send key codes the core does not map (the device's 10^x and e^x keys
    // do nothing there); only log, ln and sqrt are mapped function keys.
    QCOMPARE(type({Digit0 + 2, Exp10x, Digit0 + 1, Equal}, &e), QString("21"));
    QCOMPARE(type({Digit0 + 2, 89, Digit0 + 1, Equal}, &e), QString("21"));
    QCOMPARE(type({Second, Log, Digit0 + 1, Digit0 + 0, Digit0 + 0, Close, Equal}, &e), QString("2"));
    QCOMPARE(type({Log, Digit0 + 1, Digit0 + 0, Digit0 + 0, Close, Equal}, &e), QString("2"));   // ln(100) = log(100) / ln(10)
    // After '=' a digit is appended to the result, an operator continues the formula.
    QCOMPARE(type({Digit0 + 9, Equal, Digit0 + 7}, &e), QString("97"));
    QCOMPARE(type({Digit0 + 9, Equal, Plus, Digit0 + 7, Equal}, &e), QString("16"));
}

void TestScicalCore::bases()
{
    // The page's base menu re-displays the formula's value in the new base (the vendor's
    // scical_WM_NOTIFY_PARM_ID_MENU_NUM).
    QCOMPARE(typeBase({Digit0 + 1, Digit0 + 5}, 0), QString("F"));       // hex
    QCOMPARE(typeBase({Digit0 + 1, Digit0 + 5}, 2), QString("17"));      // octal
    QCOMPARE(typeBase({Digit0 + 1, Digit0 + 5}, 3), QString("1111"));    // binary
    QCOMPARE(typeBase({Digit0 + 1, Digit0 + 5, Digit0 + 0}, 0), QString("96"));
    QCOMPARE(typeBase({Digit0 + 1, Digit0 + 5, Digit0 + 0}, 3), QString("10010110"));
    // Entry in hex (A..F through the conversion keys) and switching back to decimal.
    scical_wm_create_init();
    iCalTm = 0;
    iCalSort = 1;
    scical_set_TrigMode();
    scical_key_process_program(Ac);
    scical_WM_NOTIFY_PARM_ID_MENU_NUM(0);
    scical_key_process_program('F');
    scical_key_process_program('F');
    QCOMPARE(QString::fromLatin1(pCalDspBuf), QString("FF"));
    scical_WM_NOTIFY_PARM_ID_MENU_NUM(1);
    // The base menu evaluates the formula and shows the value in the new base.
    QCOMPARE(QString::fromLatin1(pCalDspBuf), QString("255"));
    scical_key_process_program(Plus);
    scical_key_process_program(Digit0 + 1);
    scical_key_process_program(Equal);
    QCOMPARE(QString::fromLatin1(pCalDspBuf), QString("256"));
    char e;
    // The EE key is inert in the core.
    QCOMPARE(type({Digit0 + 3, 101, Digit0 + 2, Equal}, &e), QString("32"));
    // Binary rejects 2..9.
    scical_wm_create_init();
    scical_key_process_program(Ac);
    scical_WM_NOTIFY_PARM_ID_MENU_NUM(3);
    scical_key_process_program(Digit0 + 7);
    QCOMPARE(QString::fromLatin1(pCalDspBuf), QString("0"));
}

void TestScicalCore::memory()
{
    // The scientific page's memory keys send 0x1e..0x22, which the vendor's key
    // translation does not map in formula mode: they do nothing on the NP1501.
    scical_wm_create_init();
    iCalTm = 0;
    scical_set_TrigMode();
    scical_key_process_program(Ac);
    scical_key_process_program(Digit0 + 5);
    scical_key_process_program(Digit0 + 5);
    QCOMPARE(CalKeyTransC(0x21), 57);    // M+ -> the "x^y" token
    scical_key_process_program(0x21);
    QCOMPARE(fCalMNum, 0.0);
    scical_key_process_program(0x1f);    // MR -> not mapped
    scical_key_process_program(0x20);    // M- -> not mapped
    scical_key_process_program(0x1e);    // MC -> not mapped
    QCOMPARE(QString::fromLatin1(pCalDspBuf), QString("55"));
    QCOMPARE(fCalMNum, 0.0);
}

void TestScicalCore::conversions()
{
    char buf[64];
    scical_wm_create_init();
    CalcDouble2Str16(2031, buf);
    QCOMPARE(QString::fromLatin1(buf), QString("7EF"));
    CalcDouble2Str8(2031, buf);
    QCOMPARE(QString::fromLatin1(buf), QString("3757"));
    CalcDouble2Str2(7, buf);
    QCOMPARE(QString::fromLatin1(buf), QString("111"));
    QCOMPARE(CalcStr2Double16((char *)"7EF"), 2031.0);
    QCOMPARE(CalcStr2Double8((char *)"3757"), 2031.0);
    QCOMPARE(CalcStr2Double2((char *)"111"), 7.0);
}

QTEST_MAIN(TestScicalCore)
#include "tst_scical_core.moc"
