/*
 * NMShiftLabel -- a one-line label whose text scrolls horizontally when it is wider than
 * the widget (rmanager; used for the path line of the file manager).
 *
 * Qt 6 port of the reverse-engineered class: the text is drawn at (offset, textHeight) and
 * moveText() wraps it around (the vendor's offset starts at 0 and the text scrolls left by
 * the step given by the window's timer).
 */
#ifndef RMANAGER_NMSHIFTLABEL_H
#define RMANAGER_NMSHIFTLABEL_H

#include <QString>
#include <QWidget>

class NMShiftLabel : public QWidget
{
    Q_OBJECT

public:
    explicit NMShiftLabel(QWidget *parent = nullptr);
    ~NMShiftLabel() override;

    void setText(const QString &text);
    QString text() const { return m_text; }
    void moveText(int dx);

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;

private:
    QString m_text;
    int m_offset = 0;
    int m_textWidth = 0;
    int m_textHeight = 0;
};

#endif // RMANAGER_NMSHIFTLABEL_H
