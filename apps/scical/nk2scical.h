/*
 * NK2Scical -- the scientific-calculator page of SciCal (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class. An NMQWidget subclass. Vendor layout:
 *   +0xc8 .. +0x174  NMTagButton* btn[44] (scientific keys, table order)
 *   +0x178 int  iMode           (0 decimal, 1 hex, 2 binary, 3 octal)
 *   +0x180 NK2MultiLineEdit* display
 *   +0x184 QLabel* lblDec (base icon), +0x188 lblDeg (angle icon), +0x18c lbl2nd,
 *   +0x190 lblHyp (hidden at start), +0x194 lblMem (hidden at start)
 *   +0x198 int  iJinziItemNo    (checked item of the number-base menu)
 *   +0x19c int  iDegreeItemNo   (checked item of the angle menu)
 */
#ifndef SCICAL_NK2_SCICAL_H
#define SCICAL_NK2_SCICAL_H

#include "nk2multilineedit.h"
#include "nmqwidget.h"
#include "nmtagbutton.h"

#include <QLabel>
#include <QString>

class CalcStretch;

class NK2Scical : public NMQWidget
{
    Q_OBJECT
public:
    NK2Scical(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar);
    ~NK2Scical() override;

public slots:
    void createAllPushButton();
    void jinzhiPopupMenu();
    void anglePopupMenu();
    void binaryScical();
    void octavoScical();
    void decimalScical();
    void hexScical();
    void degreeScical();
    void radianScical();
    void gradScical();
    void setMenuJinziItemChecked(int);
    void setMenuJiaoDuItemChecked(int);

signals:
    void CalToSimpleCalSignal();
    void ScicalImpl_scical_display_pCalDspBuf();
    void singalCreatePushButton();

public:
    void hexOctEnableBtn();
    void octBinEnableBtn();
    void hexOctDisableBtn();
    void octBinDisableBtn();
    void decHexEnableBtn();
    void decHexDisableBtn();
    void displayJinziIcon();
    void displayDegreeIcon();
    void setjinzhiPopMenuItemno();
    void setDegreePopMenuItemno();
    void setDecButtonPicDisplay();
    void setHexButtonPicDisplay();
    void setOctButtonPicDisplay();
    void setBinButtonPicDisplay();

protected:
    // A larger window on a desktop (CalcStretch: the display widens, the keypad is centred).
    void resizeEvent(QResizeEvent *) override;
    CalcStretch *stretch_ = nullptr;
    NMTagButton *btn[44];
    int iMode = 0;
    NK2MultiLineEdit *display = nullptr;
    QLabel *lblDec = nullptr;
    QLabel *lblDeg = nullptr;
    QLabel *lbl2nd = nullptr;
    QLabel *lblHyp = nullptr;
    QLabel *lblMem = nullptr;
    int iJinziItemNo = 0;
    int iDegreeItemNo = 0;

private:
    void setButtonPics(const char *const pics[44][2]);
};

#endif
