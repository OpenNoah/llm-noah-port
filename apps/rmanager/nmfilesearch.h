/*
 * NMFileSearch -- the "Search" dialog (rmanager): one line edit, OK button, caption
 * "Search", background pics/np1000/systemsettings/search_bg.png, prompt "Input:" at
 * (18,26). Base NMQDialog.
 *
 * Qt 6 port of the reverse-engineered class: the search itself is a QDirIterator over the
 * search directory (the vendor ran "find" and decoded its GBK output); the results open in
 * NMSearchResult. The root entries (the storage roots) are not results.
 */
#ifndef RMANAGER_NMFILESEARCH_H
#define RMANAGER_NMFILESEARCH_H

#include "nmqdialog.h"
#include "nmtreattype.h"

class QLineEdit;
class QPushButton;
class NMSearchResult;

class NMFileSearch : public NMQDialog
{
    Q_OBJECT

public:
    explicit NMFileSearch(QWidget *parent = nullptr);
    ~NMFileSearch() override;

    void setText(const QString &text);
    void setSearchDir(const QString &dir) { m_searchDir = dir; }
    QString searchDir() const { return m_searchDir; }

public slots:
    void showResult();

signals:
    void lostFocus();
    void entryDir(const QString &dir);
    void fileChanged(E_TreatType type, const QString &path);

protected:
    void closeEvent(QCloseEvent *) override;
    void paintEvent(QPaintEvent *) override;

private:
    void search(const QString &keyword);

    NMSearchResult *m_pResult = nullptr;
    QLineEdit *m_pLineEdit = nullptr;
    QPushButton *m_pOkButton = nullptr;
    QString m_searchDir = QStringLiteral(".");
    bool m_found = false;
};

#endif // RMANAGER_NMFILESEARCH_H
