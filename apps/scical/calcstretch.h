/*
 * CalcStretch -- a calculator page in a window larger than the device's (a desktop).
 *
 * Not in the vendor application (the device window is 320x240). The display widens with
 * the window; the keypad keeps its device size, centred across and right below the
 * display. The background picture (the device's 320x214 client area: the display panel
 * on top, the keypad band below) is composed for the size: the panel band widens by
 * repeating a column inside the display box; the keypad band gets plain-background
 * columns on both sides of the keys and plain-background rows below them (inserted at
 * padInsertAt, above any frame lines at the bottom of the picture).
 */
#ifndef SCICAL_CALCSTRETCH_H
#define SCICAL_CALCSTRETCH_H

#include <QHash>
#include <QPixmap>
#include <QPointer>
#include <QRect>

class NMQWidget;
class QWidget;

class CalcStretch
{
public:
    struct Bands {
        int bandTop;        // first row of the keypad band
        int padRow;         // a plain row of the keypad band, repeated below the keys
        int padInsertAt;    // where the repeated rows go
        int panelColumn;    // a column inside the display box, repeated across
        int bandLeftColumn; // plain columns of the keypad band left and right of the keys
        int bandRightColumn;
    };

    CalcStretch(NMQWidget *page, QWidget *display, const Bands &bands);

    // Lays the page out for its current size (call from its resizeEvent).
    void apply();
    // The width beyond the device's (title-bar positions move right by as much).
    int extraWidth() const;

private:
    QPixmap compose(int w, int h) const;

    NMQWidget *page_;
    QPointer<QWidget> display_;
    Bands b_;
    QPixmap base_;                       // the device picture
    QHash<QWidget *, QRect> geometry_;   // the children's device geometry
};

#endif
