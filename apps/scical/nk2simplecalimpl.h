/*
 * NK2SimpleCalImpl -- the calculator logic of the simple-calculator page (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class. Vendor layout (offsets of the original):
 *   +0x144 .. +0x514  QButtonGroup grp1..grp5 (by value)
 *   +0x608  double dMem     (memory register, M+ / M- / MC / MR)
 *   +0x610  double dAcc     (left operand of the pending operation)
 *   +0x618  double dOpd     (second operand; written by the sign key)
 *   +0x620  int    iCalState (0 entering, 1 operator pressed, 2 result shown)
 *   +0x624  int    iErrState (error code from CalcGetLastError, or -8 / -3 by the checks)
 *   +0x628  int    iDigitFlagState (1 after a digit, 4 after '=')
 *   +0x62c  int    iMp3Stop  (1 when a stop of the sound is requested)
 *   +0x630  int    iMp3Ok    (return value of InitMp3; 1 enables the sound file playback)
 *   +0x634  int    iOperation (pending operator; Operation value)
 *   +0x638  bool   bNeedClear (set by '='; cleared by the next key)
 * The signal simplecalInit() is connected to the slot simplecalImplInit() in the ctor.
 */
#ifndef SCICAL_NK2_SIMPLE_CAL_IMPL_H
#define SCICAL_NK2_SIMPLE_CAL_IMPL_H

#include "nk2simplecal.h"

#include <QButtonGroup>
#include <QString>

class QKeyEvent;

class NK2SimpleCalImpl : public NK2SimpleCal
{
    Q_OBJECT
public:
    enum Operation {
        OpInput = 0,        // plain input value (also 23)
        OpPlus = 19,
        OpMinus = 20,
        OpMultiply = 21,
        OpDivide = 22,
        OpInput23 = 23
    };

    NK2SimpleCalImpl(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar);
    ~NK2SimpleCalImpl() override;

public slots:
    void dealDigitBtnGrp(int);
    void dealmemoryBtnGrp(int);
    void dealCommandBtnGrp(int);
    void dealStdBtnGrp(int);
    void dealFuncBtnGrp(int);
    void saveCalcSpeakerSet();
    void setSoundEnable();
    void calcStopMp3();
    void simplecalImplInit();

signals:
    void simplecalInit();

public:
    void keyPressEvent(QKeyEvent *) override;
    void initCalcParam();
    void labelOprDisplay(QString);
    int getCalcGetLastError(double);
    double execCalcTwice(Operation);
    void processACKeyOperate();
    void callKuPlayMp3File(QString);
    void playSound(int);
    void playSoundOneByOne(int);
    void playResultSound();
    double simpleCalGetInputValue();
    double execCalcEqu(Operation);
    double execCalc(Operation);
    void initializeValue();
    void displayErrorMessage();
    double processMinusSubProgram();
    void simplecaDigitDelKeyProcess(int);
    void loadCalcSpeakerSet();
    void processACKey();
    void checkMemoryDisplay();

protected:
    QButtonGroup grp1;      // digits 0-9 and '.'
    QButtonGroup grp2;      // M+ M- MC MR
    QButtonGroup grp3;      // DEL AC CE
    QButtonGroup grp4;      // + - x / =
    QButtonGroup grp5;      // +/- % sqrt 1/x
    double dMem = 0.0;
    double dAcc = 0.0;
    double dOpd = 0.0;
    int iCalState = 0;
    int iErrState = 0;
    int iDigitFlagState = 0;
    int iMp3Stop = 0;
    int iMp3Ok = 0;
    int iOperation = 0;
    bool bNeedClear = false;
};

#endif
