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

class NMFileBrowser : public NMQDialog
{
    Q_OBJECT

public:
    explicit NMFileBrowser(QWidget *parent = nullptr);
    ~NMFileBrowser() override;

    QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const override;
    void ButtonClicked(WindowDecorationInterface::Button) override;
    QString GetButtonTip(WindowDecorationInterface::Button) override;
    int GetButtonIntervalWidth(WindowDecorationInterface::Button) override;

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
};

#endif // RMANAGER_NMFILEBROWSER_H
