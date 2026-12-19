/*
 * NMMessageBox -- the Qt 2 QMessageBox as it looks on the NP1501.
 *
 * Same API subset and button codes as Qt 2.3 QMessageBox (Ok = 1 ... Ignore = 7, Default
 * and Escape flags; exec() returns the code of the clicked button), the Qt 2 icons, and the
 * Qt/Embedded geometry of QMessageBox::adjustSize()/resizeEvent(): border = button height/3,
 * buttons at least 45 pixels wide, icon at (border, border), the label beside it (top-left
 * aligned, word wrap), the buttons centred at the bottom. The box is an NMQDialog (device
 * title bar with the caption and the Close button).
 */
#ifndef NOAH_NMMESSAGEBOX_H
#define NOAH_NMMESSAGEBOX_H

#include "nmqdialog.h"

class QLabel;
class QPushButton;

class NMMessageBox : public NMQDialog
{
    Q_OBJECT
public:
    enum Icon { NoIcon = 0, Information = 1, Warning = 2, Critical = 3 };
    enum { Ok = 1, Cancel = 2, Yes = 3, No = 4, Abort = 5, Retry = 6, Ignore = 7,
           ButtonMask = 0x07, Default = 0x100, Escape = 0x200, FlagMask = 0x300 };

    NMMessageBox(QWidget *parent = nullptr);
    NMMessageBox(const QString &caption, const QString &text, Icon icon, int button0, int button1,
                 int button2, QWidget *parent = nullptr, bool modal = true);
    ~NMMessageBox() override;

    void setText(const QString &text);
    QString text() const;
    void setIcon(Icon icon);
    void setButtonText(int button, const QString &text);
    QString buttonText(int button) const;
    void setCaption(const QString &c) { setWindowTitle(c); }

    // Lays the box out as Qt/Embedded's QMessageBox::adjustSize() / resizeEvent().
    void adjustSize();

    static int information(QWidget *parent, const QString &caption, const QString &text,
                           int button0 = Ok, int button1 = 0, int button2 = 0);
    static int warning(QWidget *parent, const QString &caption, const QString &text,
                       int button0 = Ok, int button1 = 0, int button2 = 0);
    static int critical(QWidget *parent, const QString &caption, const QString &text,
                        int button0 = Ok, int button1 = 0, int button2 = 0);

    static QPixmap standardIcon(Icon icon);

protected:
    void showEvent(QShowEvent *) override;
    void keyPressEvent(QKeyEvent *) override;
    void closeEvent(QCloseEvent *) override;

private:
    void init(int button0, int button1, int button2);
    void buttonClicked(int index);
    int indexOf(int button) const;

    QLabel *iconLabel_;
    QLabel *label_;
    QPushButton *pb_[3] = {};
    int codes_[3] = {};
    int numButtons_ = 0;
    int defButton_ = -1;
    int escButton_ = -1;
    bool laidOut_ = false;
};

#endif
