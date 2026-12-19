/*
 * NMFileRename -- the "Rename" dialog (rmanager): one line edit, OK button, caption
 * "Rename", prompt "Input:" painted at (18,26). Base NMQDialog.
 *
 * Qt 6 port of the reverse-engineered class; the background is
 * pics/np1000/systemsettings/rename_bg.png.
 */
#ifndef RMANAGER_NMFILERENAME_H
#define RMANAGER_NMFILERENAME_H

#include "nmqdialog.h"

class QLineEdit;
class QPushButton;

class NMFileRename : public NMQDialog
{
    Q_OBJECT

public:
    explicit NMFileRename(QWidget *parent = nullptr);
    ~NMFileRename() override;

    void setText(const QString &text);
    void selectAll();
    QString text() const;

signals:
    void lostFocus();

protected:
    void closeEvent(QCloseEvent *) override;
    void paintEvent(QPaintEvent *) override;

private:
    QLineEdit *m_pLineEdit = nullptr;
    QPushButton *m_pOkButton = nullptr;
};

#endif // RMANAGER_NMFILERENAME_H
