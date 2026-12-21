/*
 * vlfile.cpp -- VLE's framework globals (file names, the recent-experiments list).
 *
 * The vendor file also holds the courseware mount layer: loop devices, umount and "rm -rf"
 * run through system() from the static initialisers. The port has no courseware packages
 * (the .dtb images, the .nwf Flash help), so none of that is carried over; only the names
 * and the recent list remain.
 */
#include "qt2compat.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include "noahpaths.h"

#define GBK_CAPTION     "\xb5\xe7\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2"
#define GBK_FLASHHELP   "\xb5\xe7\xd1\xa7\xb0\xef\xd6\xfa.nwf"

QString gs_Recent = "recent.cfg"; /* 0x647e10 */
QString PACK_CONFIG_NAME = "package.cfg"; /* 0x647e14 */
QString PACK_CONTENT_NAME = "content.xml"; /* 0x647e18 */
QString PACK_CONFIG_INFO_NAME = "info.xml"; /* 0x647e1c */
QString PACK_CONFIG_TAG_NAME = "config.xml"; /* 0x647e20 */
QString PACK_ICON_NAME = "icon.png"; /* 0x647e24 */
QString gs_Caption = GB(GBK_CAPTION);
QString gs_PackageFlag = "dx"; /* 0x647e2c */
QString gs_ModuleFlag = "wl"; /* 0x647e30 */
QString gs_PackageExt = ".dtb"; /* 0x647e34 */
QString gs_isonode = "/mnt/vleiso/"; /* 0x647e38 (unused: no courseware mounts) */
QString gs_flashHelp = GB(GBK_FLASHHELP);

static QStringList s_recentList;

extern QString CONFIG_PATH;    /* vlfree.cpp */

void readDataFromFile(const QString& path, QStringList& list);
void saveDataToFile(const QString& path, QStringList& list);

QStringList* getRecentList()
{
    return &s_recentList;
}

void readRecentFromFile()
{
    s_recentList.clear();
    readDataFromFile(CONFIG_PATH + gs_Recent, s_recentList);
}

void saveRecentToFile()
{
    saveDataToFile(CONFIG_PATH + gs_Recent, s_recentList);
}

/* The vendor shows the Flash help (.nwf) in the NE player; the port has no player. */
void execNEPlayer(const char*)
{
}

void addRecentItemToList(QString p1, QString p2, QString p3)
{
    QStringList& list = s_recentList;   /* direct (same TU) */

    int itemCount = list.count() / 3;
    for (int i = 0; i < itemCount; i++) {
        if (list[i * 3] == p3 &&
            list[i * 3 + 1] == p2 &&
            list[i * 3 + 2] == p1) {
            /* duplicate found: remove the old item node-by-node (each
             * removal shifts the list, so at(i*3) hits the next field);
             * the append below then moves it to the end (MRU). */
            for (int j = 0; j < 3; j++)
                list.removeAt(i * 3);
            break;
        }
    }

    list.append(p3);
    list.append(p2);
    list.append(p1);

    while (list.count() >= 16)        /* cap: 15 nodes = 5 items */
        list.removeFirst();
}
