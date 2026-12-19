#include "nmhelpbrowser.h"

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
        hb.setFixedSize(w->size());
        hb.move(w->pos());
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
