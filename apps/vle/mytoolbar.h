/*
 * MyToolBar -- the hidden container of a dialog's title-bar buttons (NK2SkinButton
 * children, in creation order). The dialog's window decoration reads them from here.
 */
#ifndef MYTOOLBAR_H
#define MYTOOLBAR_H

#include "qt2compat.h"

class NK2SkinButton;

class MyToolBar : public QWidget
{
    Q_OBJECT
public:
    explicit MyToolBar(QWidget *parent = nullptr);
    ~MyToolBar() override;

    // The visible (not hide()-den) buttons in creation order.
    NK2SkinButton *childButton(int no);
    int buttonChildNum();
    void setCanAddCustom(int) {}

signals:
    void widgetChildInserted(QWidget *);
    void widgetChildRemoved(QWidget *);

protected:
    bool event(QEvent *) override;
};

extern const int SYSTEM_BUTTON_WIDTH;    /* 32 */
extern const int SYSTEM_BUTTON_HEIGHT;   /* 19 */
extern const int USER_BUTTON_WIDTH;      /* 20 */
extern const int USER_BUTTON_HEIGHT;     /* 20 */
extern const int MENU_BUTTON_WIDTH;      /* 33 */
extern const int MENU_BUTTON_HEIGHT;     /* 20 */
extern const int TITLE_BUTTON_SPACE;     /* 1 */
extern const int YI_FONT_HEIGHT;         /* 15 */
extern const int YI_FONT_WIDTH;          /* 21 */

#endif
