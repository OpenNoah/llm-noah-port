/*
 * NMSearchResult -- the search-result window (rmanager): an NMQDialog with title-bar
 * buttons (delete, cut, copy, rename), a result list (NMResultView) and a centred status
 * tip. The window's objectName is "SearchResult" (the vendor's help lookup).
 */
#ifndef RMANAGER_NMSEARCHRESULT_H
#define RMANAGER_NMSEARCHRESULT_H

#include "nmqdialog.h"
#include "nmtreattype.h"

class NMResultView;
class QLabel;

class NMSearchResult : public NMQDialog
{
    Q_OBJECT

public:
    explicit NMSearchResult(QWidget *parent = nullptr);
    ~NMSearchResult() override;

    void insertItem(const QString &path);
    void selectedFirstItem();
    void clear();

    QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const override;
    void ButtonClicked(WindowDecorationInterface::Button) override;

public slots:
    void showTip(const QString &tip);
    void hideTip();

signals:
    void lostFocus();
    void clickDirItem(const QString &path);
    void fileChanged(E_TreatType type, const QString &path);

protected:
    void resizeEvent(QResizeEvent *) override;
    void closeEvent(QCloseEvent *) override;

private slots:
    void procDirItem(const QString &dir);
    void updateStateLabel();

private:
    QWidget *m_pZone = nullptr;
    QLabel *m_pTitle = nullptr;
    void layoutClient();
    NMResultView *m_pView = nullptr;
    QLabel *m_pTip = nullptr;
    bool m_cut = false;
    bool m_copy = false;
    bool m_rename = false;
    bool m_delete = false;
};

#endif // RMANAGER_NMSEARCHRESULT_H
