/*
 * NMResultView -- the list of search results (rmanager). Base QListWidget.
 *
 * Qt 6 port of the reverse-engineered class: the rows of NMSearchResult. A click on a
 * directory (or the second click on an item) emits clickDirItem; a file launches through
 * the association table. Cut/copy emit fileChanged with the first selected item; delete
 * removes the selected item.
 */
#ifndef RMANAGER_NMRESULTVIEW_H
#define RMANAGER_NMRESULTVIEW_H

#include "nmtreattype.h"

#include <QListWidget>

class NMResultItem;

class NMResultView : public QListWidget
{
    Q_OBJECT

public:
    explicit NMResultView(QWidget *parent = nullptr);

public slots:
    void copy();
    void del();
    void cut();

protected slots:
    void itemClicked(QListWidgetItem *item);
    void itemDoubleClicked(QListWidgetItem *item);

signals:
    void clickDirItem(const QString &path);
    void endDeleting();
    void fileChanged(E_TreatType type, const QString &path);

protected:
    void keyPressEvent(QKeyEvent *) override;
    void showEvent(QShowEvent *) override;

private:
    int launchFile(const QString &path);
    QListWidgetItem *m_lastClicked = nullptr;
};

#endif // RMANAGER_NMRESULTVIEW_H
