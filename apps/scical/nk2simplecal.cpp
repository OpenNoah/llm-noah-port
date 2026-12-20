/*
 * NK2SimpleCal -- the simple-calculator page of SciCal (libscical.so).
 *
 * Qt 6 port of the reverse-engineered class (vendor ctor 0x49460 / 0x49f00,
 * createAllPushButton 0x4a9a0, speakerBtnProcess 0x49200). Geometry, fonts, colours and
 * picture names are the vendor values. Qt 2 -> Qt 6: QFont requests go through
 * Noah::deviceFont (the device's font matching), setBackgroundPixmap is NMQWidget's,
 * setEdited -> setModified, the palette Foreground role -> WindowText.
 */
#include "nk2simplecal.h"

#include "calcstretch.h"

#include "noahfonts.h"
#include "qpeapplication.h"

#include <QColor>
#include <QPalette>
#include <QPixmap>

static QPixmap simplePic(const char *name)
{
    return QPixmap(QPEApplication::qpeDir() + QStringLiteral("/pics/np1000/calc/simplecalpic/")
                   + QLatin1String(name));
}

NK2SimpleCal::NK2SimpleCal(QWidget *parent, const char *name, Qt::WindowFlags f, bool hasTaskBar)
    : NMQWidget(parent, f, hasTaskBar)
{
    if (name)
        setObjectName(QString::fromLatin1(name));

    // Background picture (qpeDir + path, as the vendor).
    setBackgroundPixmap(simplePic("pic_simple.png"));

    // Display line edit.
    display = new NK2LineEdit(QString(), this, nullptr);
    display->setMaxLength(20);
    display->setInputMethodEnable(false);
    display->setGeometry(37, 8, 262, 48);
    display->setAlignment(Qt::AlignCenter);
    display->setFrame(false);
    display->setReadOnly(false);
    display->setFont(Noah::deviceFont(QStringLiteral("Helvetica"), 32, 75, false));
    display->setModified(true);
    display->setText(QStringLiteral("0"));
    display->setFocus();
    display->setAlignment(Qt::AlignRight);

    // Mode label 1 ("M").
    lblMode1 = new QLabel(tr("M"), this);
    lblMode1->setFont(Noah::deviceFont(QStringLiteral("Helvetica"), 16, 75, false));
    lblMode1->setAlignment(Qt::AlignCenter);
    QPalette pal1(lblMode1->palette());
    pal1.setColor(QPalette::WindowText, QColor(0x31, 0x57, 0xbf));
    lblMode1->setPalette(pal1);
    lblMode1->setAutoFillBackground(true);   // Qt 2 labels erase to the palette background
    lblMode1->setText(QString());
    lblMode1->setGeometry(21, 8, 16, 24);

    // Mode label 2 (the pending operator).
    lblMode2 = new QLabel(tr(" "), this);
    lblMode2->setFont(Noah::deviceFont(QStringLiteral("Helvetica"), 16, 75, false));
    lblMode2->setAlignment(Qt::AlignCenter);
    QPalette pal2(lblMode2->palette());
    pal2.setColor(QPalette::WindowText, QColor(0x31, 0x57, 0xbf));
    lblMode2->setPalette(pal2);
    lblMode2->setAutoFillBackground(true);   // Qt 2 labels erase to the palette background
    lblMode2->setText(QString());
    lblMode2->setGeometry(21, 32, 16, 24);

    connect(this, &NK2SimpleCal::singalCreatePushButton, this, &NK2SimpleCal::createAllPushButton);
    emit singalCreatePushButton();
}

NK2SimpleCal::~NK2SimpleCal()
{
    delete stretch_;
}

// Creates the 27 buttons (ctor args and geometry as the vendor), then sets the normal
// pictures, then the clicked pictures. Creation order 2, 3, 0, 1, 4..26.
void NK2SimpleCal::createAllPushButton()
{
    struct Key {
        int index;
        int x, y, w, h;
        const char *pic;
        const char *clk;
    };
    static const Key keys[27] = {
        { 2, 21, 80, 30, 23, "pic_sim_mc.png", "pic_sim_mcs.png" },
        { 3, 21, 110, 30, 23, "pic_sim_mr.png", "pic_sim_mrs.png" },
        { 0, 21, 140, 30, 23, "pic_sim_madd.png", "pic_sim_madds.png" },
        { 1, 21, 170, 30, 23, "pic_sim_msub.png", "pic_sim_msubs.png" },
        { 4, 69, 80, 30, 23, "pic_sim_7.png", "pic_sim_7s.png" },
        { 5, 69, 110, 30, 23, "pic_sim_4.png", "pic_sim_4s.png" },
        { 6, 69, 140, 30, 23, "pic_sim_1.png", "pic_sim_1s.png" },
        { 7, 69, 170, 30, 23, "pic_sim_0.png", "pic_sim_0s.png" },
        { 8, 105, 80, 30, 23, "pic_sim_8.png", "pic_sim_8s.png" },
        { 9, 105, 110, 30, 23, "pic_sim_5.png", "pic_sim_5s.png" },
        { 10, 105, 140, 30, 23, "pic_sim_2.png", "pic_sim_2s.png" },
        { 11, 105, 170, 30, 23, "pic_sim_point.png", "pic_sim_points.png" },
        { 12, 141, 80, 30, 23, "pic_sim_9.png", "pic_sim_9s.png" },
        { 13, 141, 110, 30, 23, "pic_sim_6.png", "pic_sim_6s.png" },
        { 14, 141, 140, 30, 23, "pic_sim_3.png", "pic_sim_3s.png" },
        { 15, 141, 170, 30, 23, "pic_sim_minus.png", "pic_sim_minuss.png" },
        { 16, 178, 80, 30, 23, "pic_sim_add.png", "pic_sim_adds.png" },
        { 17, 178, 110, 30, 23, "pic_sim_sub.png", "pic_sim_subs.png" },
        { 18, 178, 140, 30, 23, "pic_sim_mul.png", "pic_sim_muls.png" },
        { 19, 178, 170, 30, 23, "pic_sim_div.png", "pic_sim_divs.png" },
        { 20, 227, 80, 30, 23, "pic_sim_ce.png", "pic_sim_ces.png" },
        { 21, 227, 110, 30, 23, "pic_sim_percent.png", "pic_sim_percents.png" },
        { 22, 227, 140, 30, 23, "pic_sim_sqr.png", "pic_sim_sqrs.png" },
        { 23, 227, 170, 30, 23, "pic_sim_inv.png", "pic_sim_invs.png" },
        { 24, 263, 80, 30, 23, "pic_sim_del.png", "pic_sim_dels.png" },
        { 25, 263, 110, 30, 23, "pic_sim_ac.png", "pic_sim_acs.png" },
        { 26, 263, 140, 30, 51, "pic_sim_equ.png", "pic_sim_equs.png" },
    };
    for (const Key &k : keys) {
        if (k.index == 2)
            btn[k.index] = new NMTagButton(this, nullptr);
        else if (k.index == 22)
            btn[k.index] = new NMTagButton(tr(""), this, nullptr);   // vendor: tr("") text
        else
            btn[k.index] = new NMTagButton(QString(), this, nullptr);
        btn[k.index]->setGeometry(k.x, k.y, k.w, k.h);
    }
    for (const Key &k : keys)
        btn[k.index]->setPixmapData(simplePic(k.pic));
    for (const Key &k : keys)
        btn[k.index]->setClkPixmapData(simplePic(k.clk));
}

// Toggles the speaker flag and signals the new state.
void NK2SimpleCal::speakerBtnProcess()
{
    if (iSpeakerOn != 0)
        iSpeakerOn = 0;
    else
        iSpeakerOn = 1;
    emit calcSpeakerChange(iSpeakerOn);
}

void NK2SimpleCal::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!display)
        return;
    // The simple picture: the panel to row 57, the keypad band from 58 (no frame; the
    // last row is plain).
    if (!stretch_)
        stretch_ = new CalcStretch(this, display, { 58, 213, 214, 160, 3, 316 });
    stretch_->apply();
}
