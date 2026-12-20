#include "qt2lineedit.h"

#include <QEvent>
#include <QFontMetrics>
#include <QLineEdit>
#include <QObject>
#include <QPaintEvent>
#include <QPainter>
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
    edit->setProperty("noahQt2Baseline", qt2Baseline);
}

// Qt 2 filled the selection over fm.height() + 2 rows (from baseline - ascent - 1); Qt 6
// over fm.height(). The rows above and below, for unscrolled text.
void paintSelectionRows(QLineEdit *edit)
{
    if (!edit->hasSelectedText())
        return;
    const QFontMetrics fm(edit->font());
    const QString text = edit->displayText();
    QStyleOptionFrame opt;
    opt.initFrom(edit);
    opt.lineWidth = edit->hasFrame() ? edit->style()->pixelMetric(QStyle::PM_DefaultFrameWidth, &opt, edit) : 0;
    const QRect r = edit->style()->subElementRect(QStyle::SE_LineEditContents, &opt, edit)
                        .marginsRemoved(edit->textMargins());
    const int hMargin = 2;   // QLineEditPrivate::horizontalMargin
    if (fm.horizontalAdvance(text) > r.width() - 2 * hMargin || !(edit->alignment() & Qt::AlignLeft))
        return;
    const int x0 = r.x() + hMargin + fm.horizontalAdvance(text.left(edit->selectionStart()));
    const int w = fm.horizontalAdvance(text.mid(edit->selectionStart(), edit->selectedText().size()));
    const int baseline = edit->property("noahQt2Baseline").toInt();
    const int top = baseline - fm.ascent() - 1;
    QPainter p(edit);
    p.setClipRect(r);
    const QColor c = edit->palette().color(QPalette::Highlight);
    p.fillRect(x0, top, w, 1, c);
    p.fillRect(x0, top + fm.height() + 1, w, 1, c);
}

// Calls the line edit's own paint handler (protected) from the filter.
class PaintAccess : public QLineEdit
{
public:
    using QLineEdit::paintEvent;
};

class Filter : public QObject
{
public:
    using QObject::QObject;

protected:
    bool eventFilter(QObject *o, QEvent *e) override
    {
        auto *edit = static_cast<QLineEdit *>(o);
        if (e->type() == QEvent::Resize || e->type() == QEvent::FontChange
            || e->type() == QEvent::StyleChange)
            update(edit);
        if (e->type() == QEvent::Paint) {
            static_cast<PaintAccess *>(edit)->paintEvent(static_cast<QPaintEvent *>(e));
            paintSelectionRows(edit);
            return true;
        }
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
