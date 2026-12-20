#include "qt2lineedit.h"

#include <QEvent>
#include <QFontMetrics>
#include <QLineEdit>
#include <QObject>
#include <QStyle>
#include <QStyleOptionFrame>

namespace Noah {

namespace {

void update(QLineEdit *edit)
{
    // The area Qt 6 lays the text out in, without text margins: the contents rectangle.
    QStyleOptionFrame opt;
    opt.initFrom(edit);
    opt.lineWidth = edit->hasFrame() ? edit->style()->pixelMetric(QStyle::PM_DefaultFrameWidth, &opt, edit) : 0;
    const QRect r = edit->style()->subElementRect(QStyle::SE_LineEditContents, &opt, edit);
    const QFontMetrics fm(edit->font());
    const int fh = fm.height();
    // Qt 2: the baseline in the area inside the frame (= the contents rectangle).
    const int qt2Baseline = r.y() + (r.height() + fh) / 2 - (fm.descent() - 1) - 1;
    int top = 0;
    for (int t = -fh; t <= fh; ++t) {
        if (r.y() + t + (r.height() - t - fh + 1) / 2 + fm.ascent() == qt2Baseline) {
            top = t;
            break;
        }
    }
    const QMargins m(0, top, -2, 0);
    if (edit->textMargins() != m)
        edit->setTextMargins(m);
}

class Filter : public QObject
{
public:
    using QObject::QObject;

protected:
    bool eventFilter(QObject *o, QEvent *e) override
    {
        if (e->type() == QEvent::Resize || e->type() == QEvent::FontChange
            || e->type() == QEvent::StyleChange)
            update(static_cast<QLineEdit *>(o));
        return false;
    }
};

} // namespace

void setQt2TextPlacement(QLineEdit *edit)
{
    edit->installEventFilter(new Filter(edit));
    update(edit);
}

} // namespace Noah
