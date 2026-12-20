/*
 * NMResultView -- the list of search results (rmanager). Base Noah::Qt2ListView (the
 * vendor's QListView).
 *
 * Qt 6 port of the reverse-engineered class: the rows of NMSearchResult. A click on a
 * directory (or the second click on an item) emits clickDirItem; a file launches through
 * the association table. Cut/copy emit fileChanged with the first selected item; delete
 * removes the selected item.
 */
#ifndef RMANAGER_NMRESULTVIEW_H
#define RMANAGER_NMRESULTVIEW_H

#include "nmtreattype.h"

#include "qt2listview.h"

class NMResultItem;

class NMResultView : public Noah::Qt2ListView
{
    Q_OBJECT

public:
    explicit NMResultView(QWidget *parent = nullptr);
    // Adds an item at its place in the sort order (Qt 2 QListView sorting).
    void insertSorted(NMResultItem *item);
    void sortByColumn(int column);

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
    void keyReleaseEvent(QKeyEvent *) override;
    bool m_returnPressed = false;   // a Return/Enter press came to this list
    void listResizeEvent(QResizeEvent *) override;

private:
    QListWidgetItem *m_lastClicked = nullptr;
    int m_sortColumn = 0;
    bool m_sortAscending = true;
};

#endif // RMANAGER_NMRESULTVIEW_H
