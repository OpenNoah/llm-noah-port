/*
 * NMTagButton -- two-state picture button of the NP1501 applications (vendor libscical).
 *
 * Port of the reverse-engineered class: a QPushButton that only draws pictures. The tag is
 * 0 (normal) or 1 (pressed, set by the left mouse button press, cleared on release); the
 * normal picture is drawn at (0,0), the clicked picture (or the normal one when there is
 * no clicked picture) at (1,1). The button text is kept but never drawn, and the button
 * takes no focus.
 */
#ifndef NOAH_NMTAGBUTTON_H
#define NOAH_NMTAGBUTTON_H

#include <QIcon>
#include <QPixmap>
#include <QPushButton>
#include <QString>

class NMTagButton : public QPushButton
{
    Q_OBJECT
public:
    NMTagButton(const QIcon &icon, const QPixmap &pixmap, const QPixmap &clkPixmap,
                const QString &text, QWidget *parent, const char *name = nullptr);
    NMTagButton(const QIcon &icon, const QString &text, QWidget *parent, const char *name = nullptr);
    NMTagButton(const QString &text, QWidget *parent, const char *name = nullptr);
    explicit NMTagButton(QWidget *parent, const char *name = nullptr);
    ~NMTagButton() override;

    int getTag() const;
    void setTag(int);
    void setPixmapData(const QPixmap &);
    void setPixmapPath(const QString &);
    void setClkPixmapData(const QPixmap &);
    void setClkPixmapPath(const QString &);

protected:
    void drawButtonPixmap(QPainter &p);
    void mousePressEvent(QMouseEvent *) override;
    void mouseReleaseEvent(QMouseEvent *) override;
    void paintEvent(QPaintEvent *) override;

private:
    void init(const char *name);

    int tag = 0;
    QPixmap pixmap;
    QPixmap clkPixmap;
};

#endif
