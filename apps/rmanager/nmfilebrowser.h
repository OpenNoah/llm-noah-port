/*
 * NMFileBrowser -- the file manager window (rmanager): the title-bar buttons (search,
 * delete, paste, cut, copy, rename, new folder), a path line (NMShiftLabel) with the type
 * icon, the file view (NMFileView) and a centred tip. Base NMQDialog.
 *
 * Qt 6 port of the reverse-engineered class. The window is the application's main window
 * (320x240); closing it quits.
 */
#ifndef RMANAGER_NMFILEBROWSER_H
#define RMANAGER_NMFILEBROWSER_H

#include "nmqdialog.h"
#include "nmtreattype.h"

#include <QLabel>
#include <QTimer>

class NMFileView;
class NMShiftLabel;
class NMFileItem;
class QPushButton;
class QLineEdit;

class NMFileBrowser : public NMQDialog
{
    Q_OBJECT

public:
    explicit NMFileBrowser(QWidget *parent = nullptr);
    // The open dialog (the vendor's modal NMFileBrowser): the same list with a delete and a
    // rename title button and OK / Cancel below; other apps pick a file with it.
    NMFileBrowser(QWidget *parent, bool openDialog);
    // The save dialog (the vendor's NMSaveFileDialog): the same list under a file name line
    // and a Save button; GetSaveFileName() is the chosen path.
    enum SaveMode { Save };
    NMFileBrowser(QWidget *parent, SaveMode);
    void setFileName(const QString &name);
    QString GetSaveFileName() const;
    ~NMFileBrowser() override;

    QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const override;
    void ButtonClicked(WindowDecorationInterface::Button) override;
    QString GetButtonTip(WindowDecorationInterface::Button) override;
    int GetButtonIntervalWidth(WindowDecorationInterface::Button) override;

    // Open-dialog API.
    void setMultiSelection(bool enable);
    void setNameFilter(const QString &nameFilter);
    void setDir(const QString &dir);
    void setNeedConfirm(bool need) { m_needConfirm = need; }
    void changeCaption(const QString &caption) { setWindowTitle(caption); }
    NMFileItem *selectedItem() const;
    QString selectedPath() const;
    void accept() override;

public slots:
    void showTip(const QString &tip);
    void hideTip();

signals:
    void lostFocus();

protected:
    void resizeEvent(QResizeEvent *) override;
    void closeEvent(QCloseEvent *) override;
    bool eventFilter(QObject *, QEvent *) override;

private slots:
    void updateDirMenu();
    void updateStateLabel(bool selected);
    void movingPath();

private:
    QWidget *m_pZone = nullptr;
    void layoutClient();
    void updatePathScroll();
    void init(const QString &dir);

    NMFileView *fileView = nullptr;
    NMShiftLabel *m_pPathShift = nullptr;
    QLabel *m_pIcon = nullptr;
    QLabel *m_pTip = nullptr;
    QTimer *m_timer = nullptr;
    QString m_fileToCopy;
    bool m_dialog = false;
    bool m_save = false;
    QLineEdit *m_nameEdit = nullptr;
    bool m_needConfirm = true;
    bool m_multi = false;
    QPushButton *m_ok = nullptr;
    QPushButton *m_cancel = nullptr;
};

#endif // RMANAGER_NMFILEBROWSER_H
