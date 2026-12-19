/*
 * NMDirectoryCreate -- the "New folder" dialog (rmanager): one line edit, OK button,
 * caption "NewFolder", background pics/np1000/systemsettings/create_bg.png. Base NMQDialog.
 */
#ifndef RMANAGER_NMDIRECTORYCREATE_H
#define RMANAGER_NMDIRECTORYCREATE_H

#include "nmqdialog.h"

class QLineEdit;
class QPushButton;

class NMDirectoryCreate : public NMQDialog
{
    Q_OBJECT

public:
    explicit NMDirectoryCreate(QWidget *parent = nullptr);
    ~NMDirectoryCreate() override;

    void setText(const QString &text);
    void setCurrentDir(const QString &dir) { m_currentDir = dir; }
    QString text() const;

public slots:
    void procOK();

signals:
    void lostFocus();

protected:
    void closeEvent(QCloseEvent *) override;
    void paintEvent(QPaintEvent *) override;

private:
    QLineEdit *m_pLineEdit = nullptr;
    QPushButton *m_pOkButton = nullptr;
    QString m_currentDir;
};

#endif // RMANAGER_NMDIRECTORYCREATE_H
