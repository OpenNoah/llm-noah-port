/*
 * NK2Calculator -- the SciCal main window (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class: an NMQMainWindow whose central widget is the
 * scientific page (NK2ScicalImpl) or the simple page (NK2SimpleCalImpl), with the custom
 * title-bar buttons: simple page -- ExtraA "科学" (to the scientific page), ExtraB the
 * speaker; scientific page -- ExtraA "角度" (angle menu), ExtraB "进制" (number-base menu),
 * ExtraC "简单" (to the simple page).
 */
#ifndef SCICAL_NK2_CALCULATOR_H
#define SCICAL_NK2_CALCULATOR_H

#include "nk2scicalimpl.h"
#include "nk2simplecalimpl.h"
#include "nmqmainwindow.h"

class QShortcut;

class NK2Calculator : public NMQMainWindow
{
    Q_OBJECT
public:
    NK2Calculator(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar);
    ~NK2Calculator() override;

public slots:
    void NK2CalculatorToSimpleCal();
    void NK2CalculatorToSciCal();
    void pressQuitWindow();
    void deleteAP();

protected:
    void keyPressEvent(QKeyEvent *) override;
    void paintEvent(QPaintEvent *) override;
    void closeEvent(QCloseEvent *) override;

public:
    QImage GetButtonImage(WindowDecorationInterface::Button, int) const override;
    void ButtonClicked(WindowDecorationInterface::Button) override;
    int GetButtonWidth(WindowDecorationInterface::Button) override;
    int GetButtonIntervalWidth(WindowDecorationInterface::Button) override;

protected:
    void hideTaskBarProgram();

private:
    void setPage(QWidget *page);

    NK2ScicalImpl *pSciPage = nullptr;        // +0xcc
    NK2SimpleCalImpl *pSimplePage = nullptr;  // +0xd0
    QShortcut *pAccel = nullptr;              // +0xd4 (the Escape accelerator)
    bool bSciMode = false;                    // +0xd8
    bool bSciCreated = false;                 // +0xd9
};

#endif
