#include "mytoolbar.h"
#include "nk2skinbutton.h"

#include <QChildEvent>

MyToolBar::MyToolBar(QWidget *parent) : QWidget(parent) {}
MyToolBar::~MyToolBar() = default;

bool MyToolBar::event(QEvent *e)
{
    if (e->type() == QEvent::ChildAdded || e->type() == QEvent::ChildRemoved) {
        auto *ce = static_cast<QChildEvent *>(e);
        if (auto *b = qobject_cast<NK2SkinButton *>(ce->child())) {
            if (e->type() == QEvent::ChildAdded)
                emit widgetChildInserted(b);
            else
                emit widgetChildRemoved(b);
        }
    }
    return QWidget::event(e);
}

NK2SkinButton *MyToolBar::childButton(int no)
{
    if (no < 0)
        return nullptr;
    int count = 0;
    for (QObject *o : children()) {
        auto *b = qobject_cast<NK2SkinButton *>(o);
        if (b && !b->isForceHidden()) {
            if (count == no)
                return b;
            count++;
        }
    }
    return nullptr;
}

int MyToolBar::buttonChildNum()
{
    int count = 0;
    for (QObject *o : children()) {
        auto *b = qobject_cast<NK2SkinButton *>(o);
        if (b && !b->isForceHidden())
            count++;
    }
    return count;
}

const int SYSTEM_BUTTON_WIDTH = 32;
const int SYSTEM_BUTTON_HEIGHT = 19;
const int USER_BUTTON_WIDTH = 20;
const int USER_BUTTON_HEIGHT = 20;
const int MENU_BUTTON_WIDTH = 33;
const int MENU_BUTTON_HEIGHT = 20;
const int TITLE_BUTTON_SPACE = 1;
const int YI_FONT_HEIGHT = 15;
const int YI_FONT_WIDTH = 21;
