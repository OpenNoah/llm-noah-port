/*
 * NK2SimpleCal -- the simple-calculator page of SciCal (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class. An NMQWidget subclass: the background
 * picture, the display (NK2LineEdit), two mode labels ("M" for the memory, the pending
 * operator) and the 27 NMTagButton keys in the vendor table order.
 * Signals: singalCreatePushButton(), calcSpeakerChange(int), CalToScicalSignal(),
 * signalLineEditkeyPressEvent(QKeyEvent*). Slots: speakerBtnProcess(), createAllPushButton().
 */
#ifndef SCICAL_NK2_SIMPLE_CAL_H
#define SCICAL_NK2_SIMPLE_CAL_H

#include "nk2lineedit.h"
#include "nmqwidget.h"
#include "nmtagbutton.h"

#include <QLabel>

class NK2Calculator;

class CalcStretch;

class NK2SimpleCal : public NMQWidget
{
    Q_OBJECT
    friend class NK2Calculator;   // reads the speaker flag (the vendor reads +0xc8 directly)
public:
    NK2SimpleCal(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar);
    ~NK2SimpleCal() override;

public slots:
    void speakerBtnProcess();
    void createAllPushButton();

signals:
    void CalToScicalSignal();
    void calcSpeakerChange(int);
    void signalLineEditkeyPressEvent(QKeyEvent *);
    void singalCreatePushButton();

protected:
    // A larger window on a desktop (CalcStretch: the display widens, the keypad is centred).
    void resizeEvent(QResizeEvent *) override;
    CalcStretch *stretch_ = nullptr;
    int iSpeakerOn = 0;         // +0xc8 (set by loadCalcSpeakerSet before the page is shown)
    QLabel *lblMode1;           // +0xcc, memory indicator "M"
    QLabel *lblMode2;           // +0xd0, pending operator
    NK2LineEdit *display;       // +0xd4
    NMTagButton *btn[27];       // +0xd8 .. +0x140, table order (see nk2simplecal.cpp)
};

#endif
