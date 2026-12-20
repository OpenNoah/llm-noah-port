#include "nmhelpbrowser.h"

#include "nmqdialog.h"
#include "nmtitlebar.h"
#include "noahfonts.h"

#include <QEvent>
#include <QFile>
#include <QTextBlockFormat>
#include <QTextBrowser>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextFrame>
#include <QVBoxLayout>

namespace {

// Qt 2's rich text breaks lines after a space or after a character in the Asian rows
// (U+1100-U+11FF, U+2E00-U+FAFF; qrichtext.cpp isBreakable), and nowhere else; Qt 6 follows
// the Unicode line breaking rules (no break before closing punctuation such as "；", but
// breaks before ideographs). The text gets a zero-width space where Qt 2 could break and a
// word joiner between the other characters, so that Qt 6 breaks where Qt 2 did.
bool qt2Breakable(QChar c)
{
    if (c == QLatin1Char(' ') || c == QLatin1Char('\n'))
        return true;
    const int row = c.row();
    return row == 0x11 || (row > 0x2d && row < 0xfb);
}

QString qt2LineBreaks(const QString &line)
{
    static const QChar zwsp(0x200b), wj(0x2060);
    QString out;
    out.reserve(line.size() * 2);
    for (int i = 0; i < line.size(); ++i) {
        const QChar c = line.at(i);
        out += c;
        if (i + 1 >= line.size() || c == QLatin1Char(' ') || line.at(i + 1) == QLatin1Char(' '))
            continue;
        if (c.isHighSurrogate())
            continue;
        out += qt2Breakable(c) ? zwsp : wj;
    }
    return out;
}

} // namespace

NMHelpBrowser::NMHelpBrowser(QWidget *parent)
    : QDialog(parent, Qt::Dialog | Qt::FramelessWindowHint)
{
    bar_ = new NMTitleBar(this, this);
    bar_->setHelpVisible(false);
    setWindowTitle(tr("帮助"));     // 帮助
    view_ = new QTextBrowser(this);
    view_->setFrameShape(QFrame::NoFrame);
    view_->setFont(Noah::defaultFont());
    view_->setOpenLinks(true);
    // Qt 2 QTextView: the rich text root margin is 4 when the view is narrower than 240 at
    // layout time (the vendor helpbrowser lays the page out before its first resize).
    view_->document()->setDocumentMargin(4);
    auto *lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);
    lay->addWidget(bar_);
    lay->addWidget(view_);
    connect(bar_, &NMTitleBar::closeClicked, this, &QDialog::accept);
}

NMHelpBrowser::~NMHelpBrowser() = default;

bool NMHelpBrowser::setFile(const QString &file)
{
    QFile f(file);
    if (file.isEmpty() || !f.open(QIODevice::ReadOnly)) {
        view_->setPlainText(QString());
        return false;
    }
    QString text = QString::fromUtf8(f.readAll());
    text.remove(QLatin1Char('\r'));
    if (Qt::mightBeRichText(text)) {
        view_->setSearchPaths({ file.left(file.lastIndexOf(QLatin1Char('/'))) });
        view_->setHtml(text);
    } else {
        QStringList lines = text.split(QLatin1Char('\n'));
        while (!lines.isEmpty() && lines.last().trimmed().isEmpty())
            lines.removeLast();
        for (QString &l : lines)
            l = qt2LineBreaks(l);
        view_->setPlainText(lines.join(QLatin1Char('\n')));
        // Qt 2 QStyleSheet::convertFromPlainText makes one <p> (top/bottom margin 4) with a
        // <br> per line; QRichTextFormatter advances height + 1 per line.
        QTextCursor c(view_->document());
        c.select(QTextCursor::Document);
        QTextBlockFormat bf;
        bf.setLineHeight(1, QTextBlockFormat::LineDistanceHeight);
        c.mergeBlockFormat(bf);
        // The paragraph margins, on the root frame (Qt 6 collapses block margins into the
        // document margin).
        QTextFrameFormat ff = view_->document()->rootFrame()->frameFormat();
        ff.setTopMargin(4 + 4);
        ff.setBottomMargin(4 + 4);
        view_->document()->rootFrame()->setFrameFormat(ff);
    }
    return true;
}

void NMHelpBrowser::showHelp(const QString &file, QWidget *parent)
{
    NMHelpBrowser hb(parent);
    hb.setFile(file);
    if (parent) {
        QWidget *w = parent->window();
        if (auto *d = qobject_cast<NMQDialog *>(w)) {
            // Over the dialog's title bar and client area (its decoration borders are not
            // part of the help window, which has none).
            const QPoint tl = d->client()->mapToGlobal(QPoint(0, -NMTitleBar::TitleHeight));
            hb.setFixedSize(d->client()->width(), d->client()->height() + NMTitleBar::TitleHeight);
            hb.move(tl);
        } else {
            hb.setFixedSize(w->size());
            hb.move(w->pos());
        }
    } else {
        hb.setFixedSize(320, 240);
    }
    hb.exec();
}

bool NMHelpBrowser::event(QEvent *e)
{
    if (e->type() == QEvent::WindowTitleChange && bar_)
        bar_->update();
    return QDialog::event(e);
}
