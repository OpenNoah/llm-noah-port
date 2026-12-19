/*
 * The NP1501 window-decoration identifiers used by the applications' title-bar code
 * (qpe/windowdecorationinterface.h and QWSButton of the vendor Qt/Embedded).
 */
#ifndef NOAH_WINDOWDECORATIONINTERFACE_H
#define NOAH_WINDOWDECORATIONINTERFACE_H

class WindowDecorationInterface
{
public:
    // Vendor order: ExtraA..ExtraO are 4..18 (the custom title-bar buttons, ExtraA rightmost).
    enum Button { OK, Close, Help, Minimize, ExtraA, ExtraB, ExtraC, ExtraD, ExtraE, ExtraF,
                  ExtraG, ExtraH, ExtraI, ExtraJ, ExtraK, ExtraL, ExtraM, ExtraN, ExtraO, Maximize };
};

class QWSButton
{
public:
    enum State { MouseOver = 0x01, Clicked = 0x02, On = 0x04 };
};

#endif
