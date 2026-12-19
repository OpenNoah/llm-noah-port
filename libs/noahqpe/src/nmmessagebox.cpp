#include "nmmessagebox.h"

#include <QCloseEvent>
#include <QFontMetrics>
#include <QKeyEvent>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>

// The Qt 2.3 message box icons (qmessagebox.cpp of Qt 2.3, GPL), as shown on the device.
static const char *const information_xpm[] = {
    "32 32 5 1",
    ". c None",
    "c c #000000",
    "* c #999999",
    "a c #ffffff",
    "b c #0000ff",
    "...........********.............",
    "........***aaaaaaaa***..........",
    "......**aaaaaaaaaaaaaa**........",
    ".....*aaaaaaaaaaaaaaaaaa*.......",
    "....*aaaaaaaabbbbaaaaaaaac......",
    "...*aaaaaaaabbbbbbaaaaaaaac.....",
    "..*aaaaaaaaabbbbbbaaaaaaaaac....",
    ".*aaaaaaaaaaabbbbaaaaaaaaaaac...",
    ".*aaaaaaaaaaaaaaaaaaaaaaaaaac*..",
    "*aaaaaaaaaaaaaaaaaaaaaaaaaaaac*.",
    "*aaaaaaaaaabbbbbbbaaaaaaaaaaac*.",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    ".*aaaaaaaaaaabbbbbaaaaaaaaaac***",
    ".*aaaaaaaaaaabbbbbaaaaaaaaaac***",
    "..*aaaaaaaaaabbbbbaaaaaaaaac***.",
    "...caaaaaaabbbbbbbbbaaaaaac****.",
    "....caaaaaaaaaaaaaaaaaaaac****..",
    ".....caaaaaaaaaaaaaaaaaac****...",
    "......ccaaaaaaaaaaaaaacc****....",
    ".......*cccaaaaaaaaccc*****.....",
    "........***cccaaaac*******......",
    "..........****caaac*****........",
    ".............*caaac**...........",
    "...............caac**...........",
    "................cac**...........",
    ".................cc**...........",
    "..................***...........",
    "...................**..........." };

static const char *const warning_xpm[] = {
    "32 32 4 1",
    ". c None",
    "a c #ffff00",
    "* c #000000",
    "b c #999999",
    ".............***................",
    "............*aaa*...............",
    "...........*aaaaa*b.............",
    "...........*aaaaa*bb............",
    "..........*aaaaaaa*bb...........",
    "..........*aaaaaaa*bb...........",
    ".........*aaaaaaaaa*bb..........",
    ".........*aaaaaaaaa*bb..........",
    "........*aaaaaaaaaaa*bb.........",
    "........*aaaa***aaaa*bb.........",
    ".......*aaaa*****aaaa*bb........",
    ".......*aaaa*****aaaa*bb........",
    "......*aaaaa*****aaaaa*bb.......",
    "......*aaaaa*****aaaaa*bb.......",
    ".....*aaaaaa*****aaaaaa*bb......",
    ".....*aaaaaa*****aaaaaa*bb......",
    "....*aaaaaaaa***aaaaaaaa*bb.....",
    "....*aaaaaaaa***aaaaaaaa*bb.....",
    "...*aaaaaaaaa***aaaaaaaaa*bb....",
    "...*aaaaaaaaaa*aaaaaaaaaa*bb....",
    "..*aaaaaaaaaaa*aaaaaaaaaaa*bb...",
    "..*aaaaaaaaaaaaaaaaaaaaaaa*bb...",
    ".*aaaaaaaaaaaa**aaaaaaaaaaa*bb..",
    ".*aaaaaaaaaaa****aaaaaaaaaa*bb..",
    "*aaaaaaaaaaaa****aaaaaaaaaaa*bb.",
    "*aaaaaaaaaaaaa**aaaaaaaaaaaa*bb.",
    "*aaaaaaaaaaaaaaaaaaaaaaaaaaa*bbb",
    "*aaaaaaaaaaaaaaaaaaaaaaaaaaa*bbb",
    ".*aaaaaaaaaaaaaaaaaaaaaaaaa*bbbb",
    "..*************************bbbbb",
    "....bbbbbbbbbbbbbbbbbbbbbbbbbbb.",
    ".....bbbbbbbbbbbbbbbbbbbbbbbbb.." };

static const char *const critical_xpm[] = {
    "32 32 4 1",
    ". c None",
    "a c #999999",
    "* c #ff0000",
    "b c #ffffff",
    "...........********.............",
    ".........************...........",
    ".......****************.........",
    "......******************........",
    ".....********************a......",
    "....**********************a.....",
    "...************************a....",
    "..*******b**********b*******a...",
    "..******bbb********bbb******a...",
    ".******bbbbb******bbbbb******a..",
    ".*******bbbbb****bbbbb*******a..",
    "*********bbbbb**bbbbb*********a.",
    "**********bbbbbbbbbb**********a.",
    "***********bbbbbbbb***********aa",
    "************bbbbbb************aa",
    "************bbbbbb************aa",
    "***********bbbbbbbb***********aa",
    "**********bbbbbbbbbb**********aa",
    "*********bbbbb**bbbbb*********aa",
    ".*******bbbbb****bbbbb*******aa.",
    ".******bbbbb******bbbbb******aa.",
    "..******bbb********bbb******aaa.",
    "..*******b**********b*******aa..",
    "...************************aaa..",
    "....**********************aaa...",
    "....a********************aaa....",
    ".....a******************aaa.....",
    "......a****************aaa......",
    ".......aa************aaaa.......",
    ".........aa********aaaaa........",
    "...........aaaaaaaaaaa..........",
    ".............aaaaaaa............" };

QPixmap NMMessageBox::standardIcon(Icon icon)
{
    switch (icon) {
    case Information: return QPixmap(information_xpm);
    case Warning: return QPixmap(warning_xpm);
    case Critical: return QPixmap(critical_xpm);
    default: return QPixmap();
    }
}

static QString defaultButtonText(int code)
{
    switch (code & NMMessageBox::ButtonMask) {
    case NMMessageBox::Ok: return NMMessageBox::tr("OK");
    case NMMessageBox::Cancel: return NMMessageBox::tr("Cancel");
    case NMMessageBox::Yes: return NMMessageBox::tr("&Yes");
    case NMMessageBox::No: return NMMessageBox::tr("&No");
    case NMMessageBox::Abort: return NMMessageBox::tr("&Abort");
    case NMMessageBox::Retry: return NMMessageBox::tr("&Retry");
    case NMMessageBox::Ignore: return NMMessageBox::tr("&Ignore");
    }
    return QString();
}

NMMessageBox::NMMessageBox(QWidget *parent)
    : NMQDialog(parent, true)
{
    init(Ok, 0, 0);
}

NMMessageBox::NMMessageBox(const QString &caption, const QString &text, Icon icon, int button0,
                           int button1, int button2, QWidget *parent, bool modal)
    : NMQDialog(parent, modal)
{
    init(button0, button1, button2);
    setWindowTitle(caption);
    setText(text);
    setIcon(icon);
}

NMMessageBox::~NMMessageBox() = default;

void NMMessageBox::init(int button0, int button1, int button2)
{
    iconLabel_ = new QLabel(client());
    label_ = new QLabel(client());
    label_->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    label_->setWordWrap(true);
    const int b[3] = { button0, button1, button2 };
    for (int i = 0; i < 3; ++i) {
        if ((b[i] & ButtonMask) == 0)
            break;
        codes_[i] = b[i] & ButtonMask;
        if (b[i] & Default)
            defButton_ = i;
        if (b[i] & Escape)
            escButton_ = i;
        pb_[i] = new QPushButton(defaultButtonText(b[i]), client());
        pb_[i]->setFocusPolicy(Qt::NoFocus);
        connect(pb_[i], &QPushButton::clicked, this, [this, i] { buttonClicked(i); });
        ++numButtons_;
    }
    if (defButton_ < 0 && numButtons_ > 0)
        defButton_ = 0;
    if (escButton_ < 0 && numButtons_ == 1)
        escButton_ = 0;
}

int NMMessageBox::indexOf(int button) const
{
    for (int i = 0; i < numButtons_; ++i)
        if (codes_[i] == (button & ButtonMask))
            return i;
    return -1;
}

void NMMessageBox::setText(const QString &text)
{
    label_->setText(text);
    laidOut_ = false;
}

QString NMMessageBox::text() const
{
    return label_->text();
}

void NMMessageBox::setIcon(Icon icon)
{
    iconLabel_->setPixmap(standardIcon(icon));
    laidOut_ = false;
}

void NMMessageBox::setButtonText(int button, const QString &text)
{
    int i = indexOf(button);
    if (i >= 0)
        pb_[i]->setText(text);
    laidOut_ = false;
}

QString NMMessageBox::buttonText(int button) const
{
    int i = indexOf(button);
    return i >= 0 ? pb_[i]->text() : QString();
}

void NMMessageBox::adjustSize()
{
    // QMessageBox::resizeButtons (Qt/Embedded): the largest button size hint, at least 45
    // wide; every button gets that size.
    int bw = 0, bh = 0;
    for (int i = 0; i < numButtons_; ++i) {
        const QSize s = pb_[i]->sizeHint();
        bw = qMax(bw, s.width());
        bh = qMax(bh, s.height());
    }
    bw = qMax(bw, 45);
    int border = bh / 3;            // Qt/Embedded: bh/3 - buttonDefaultIndicatorWidth (0)
    if (border <= 0)
        border = 6;
    const int btnSpacing = 7;
    const int buttons = numButtons_ * bw + (numButtons_ - 1) * btnSpacing;

    int lmargin = 0;
    const QPixmap icon = iconLabel_->pixmap();
    if (!icon.isNull()) {
        iconLabel_->resize(icon.size());
        lmargin = icon.width() + border;
    } else {
        iconLabel_->resize(0, 0);
    }
    // The label as Qt 2 QLabel::adjustSize: its text size, wrapped to the screen width.
    const int maxLabelW = 320 - 4 - 2 * border - lmargin;
    const QFontMetrics fm(label_->font());
    QSize labelSize = fm.boundingRect(QRect(0, 0, maxLabelW, 10000),
                                      Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap,
                                      label_->text()).size();
    if (label_->text().isEmpty())
        labelSize = QSize(0, 0);

    int h = bh;
    if (labelSize.height())
        h += labelSize.height() + 3 * border;
    else
        h += 2 * border;
    if (!icon.isNull() && h < icon.height() + 3 * border + bh)
        h = icon.height() + 3 * border + bh;
    int w = qMax(buttons, labelSize.width() + lmargin) + 2 * border;
    w = qMin(w, 320 - 4);
    h = qMin(h, 240 - NMQDialog::BorderTop - 26 - NMQDialog::BorderBottom);
    setClientSize(w, h);

    // QMessageBox::resizeEvent (non-Motif styles).
    iconLabel_->move(border, border);
    label_->setGeometry(lmargin + border, border, w - lmargin - 2 * border, h - 3 * border - bh);
    const int extra = w - bw * numButtons_ - 2 * border - (numButtons_ - 1) * btnSpacing;
    for (int i = 0; i < numButtons_; ++i)
        pb_[i]->setGeometry(border + i * bw + extra / 2 + i * btnSpacing, h - border - bh, bw, bh);
    laidOut_ = true;
}

void NMMessageBox::showEvent(QShowEvent *e)
{
    if (!laidOut_)
        adjustSize();
    NMQDialog::showEvent(e);
}

void NMMessageBox::buttonClicked(int index)
{
    done(codes_[index]);
}

void NMMessageBox::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Escape) {
        if (escButton_ >= 0)
            done(codes_[escButton_]);
        else
            reject();
        return;
    }
    if ((e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) && defButton_ >= 0) {
        done(codes_[defButton_]);
        return;
    }
    NMQDialog::keyPressEvent(e);
}

// Qt 2: a close gives the Escape button's code (0 when there is none).
void NMMessageBox::closeEvent(QCloseEvent *e)
{
    e->accept();
    done(escButton_ >= 0 ? codes_[escButton_] : 0);
}

static int showBox(NMMessageBox::Icon icon, QWidget *parent, const QString &caption,
                   const QString &text, int b0, int b1, int b2)
{
    NMMessageBox mb(caption, text, icon, b0, b1, b2, parent, true);
    return mb.exec();
}

int NMMessageBox::information(QWidget *parent, const QString &caption, const QString &text, int b0, int b1, int b2)
{
    return showBox(Information, parent, caption, text, b0, b1, b2);
}

int NMMessageBox::warning(QWidget *parent, const QString &caption, const QString &text, int b0, int b1, int b2)
{
    return showBox(Warning, parent, caption, text, b0, b1, b2);
}

int NMMessageBox::critical(QWidget *parent, const QString &caption, const QString &text, int b0, int b1, int b2)
{
    return showBox(Critical, parent, caption, text, b0, b1, b2);
}
