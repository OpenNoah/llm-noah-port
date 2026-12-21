/*
 * NK2SkinButton -- VLE's picture button: three pictures (normal, pressed, disabled) and a
 * caption. As a "caption button" (a child of the dialog's MyToolBar) it is only a model for
 * a title-bar button: the window decoration draws its picture and calls click() for it.
 */
#ifndef NK2SKINBUTTON_H
#define NK2SKINBUTTON_H

#include "qt2compat.h"
#include <QPushButton>

class NK2SkinButton : public QPushButton
{
    Q_OBJECT
public:
    NK2SkinButton(QWidget *parent, const QPixmap &pm0, const QPixmap &pm1, const QPixmap &pm2,
                  const QString &caption, bool fixedSize = false, const char *name = nullptr);

    enum E_STATE { ES_State0 = 0, ES_State1 = 1, ES_State2 = 2, ES_State3 = 3 };

    void setCaptionButton(bool b) { m_captionButton = b; }
    bool isCaptionButton() const { return m_captionButton; }
    void setMargin(int m) { m_margin = m; }
    void setText(const QString &s) { m_caption = s; update(); }
    QString text() const { return m_caption; }
    // A title-bar button's click: its "clicked" signal, whatever the button's state shows.
    void click(QPoint = QPoint());
    void hide();
    void show();
    // Qt 2 hide() state: true after hide(), false after show() (a never shown child counts as shown)
    bool isForceHidden() const { return m_forceHidden; }
    QPixmap *pixmap(E_STATE state) const;
    QPixmap *pixmap() const;

signals:
    void repaintTitleBar();

protected:
    void paintEvent(QPaintEvent *) override;
    void changeEvent(QEvent *) override;

private:
    QPixmap m_pmNormal, m_pmPressed, m_pmState2;
    QString m_caption;
    bool m_fixedSize;
    bool m_captionButton = false;
    bool m_forceHidden = false;
    int m_margin = 2;
};

#endif
