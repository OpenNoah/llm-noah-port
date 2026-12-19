/*
 * NK2ScicalImpl -- the key logic of the scientific-calculator page (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class (vendor object size 0x878, base NK2Scical).
 * Seven key groups (QButtonGroup grp0..grp6); each key sends a key code from a per-group
 * table to scical_key_process_program, then the display is refreshed from pCalDspBuf.
 * iKeyCode is the last key code sent; pErrBox is the error dialog, closed by a 3 s timer.
 * Signals: scicalInit() (emitted by the ctor, connected to scicalImplInit()).
 */
#ifndef SCICAL_NK2_SCICAL_IMPL_H
#define SCICAL_NK2_SCICAL_IMPL_H

#include "nk2scical.h"

#include <QButtonGroup>
#include <QList>
#include <QString>

class NMMessageBox;

class NK2ScicalImpl : public NK2Scical
{
    Q_OBJECT
public:
    NK2ScicalImpl(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar);

public slots:
    void scicalImplInit();
    void dealDigitBtnGrp(int);
    void dealmemoryBtnGrp(int);
    void dealCommandBtnGrp(int);
    void dealStdBtnGrp(int);
    void dealOneFuncBtnGrp(int);
    void dealTwoFuncBtnGrp(int);
    void dealConvBtnGrp(int);
    void scical_display_pCalDspBuf();
    void calculator_equ_process_program();

signals:
    void scicalInit();

protected:
    void timerEvent(QTimerEvent *) override;
    void keyPressEvent(QKeyEvent *) override;

public:
    double execOptCalc();   // vendor: returns 0.0
    void processACKey();
    void callScical_key_process_program(int);
    void displayErrorMessage();
    void deleteOperation();
    int cntBufpCalDspBufLength(char *);
    bool checkpCalDspBufHasDecimal(char *);
    bool checkpCalDspBufHasLastDigit(char *);

private:
    void display_m_pLineedit();
    void popErrorInformation();
    void killTimers();

protected:
    QButtonGroup grp0;          // digits 0..9
    QButtonGroup grp1;          // MR MC M- M+
    QButtonGroup grp2;          // 2nd <- AC CE =
    QButtonGroup grp3;          // + - * / ( . )
    QButtonGroup grp4;          // N! rnd 10^x e^x x^2 log ln sqrt +/- %
    QButtonGroup grp5;          // x^y, the y-th root
    QButtonGroup grp6;          // tan cos sin Hyp EE pi (A..F in hex)
    int iKeyCode = -1;
    NMMessageBox *pErrBox = nullptr;
    QList<int> timers_;         // Qt 2 killTimers() kills all of the object's timers
};

#endif
