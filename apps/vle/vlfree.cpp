/*
 * vlfree.cpp -- VLE's path globals and start-up helpers.
 *
 * The device keeps experiments under /mnt/UsrDisk/学习/理化实验室/电学实验室/ and pictures
 * under /mnt/UsrDisk/娱乐/电子相册/; the port maps UsrDisk to the home directory
 * (as rmanager does) and keeps the lab's settings with the other applications'.
 */
#include "qt2compat.h"
#include <QDir>
#include <QPixmap>
#include "noahpaths.h"

static QString homeSub(const QString &rel)
{
    return QDir::homePath() + QLatin1Char('/') + rel;
}

QString CONFIG_PATH = Noah::settingsDir() + "/VLE/";                  /* 0x648490 */
QString CONFIG_NAME = "vledata.conf";                                 /* 0x648494 */
QString PICS_PATH = Noah::qpeDir() + "/pics/np1000/VLE/";             /* 0x648498 */
QString DATA_PATH = Noah::dataDir() + "/vle/";                        /* 0x64849c */
QString VLE_DEFAULT_DIR = homeSub(QString::fromUtf8("学习/理化实验室/电学实验室/")); /* 0x6484a0 */
QString VLE_TEMP_DIR = QDir::tempPath() + "/vle/";                    /* 0x6484a4 */
QString FILE_EXTENDED_NAME = ".vle";                                  /* 0x6484a8 */
QString VLE_PICTURE_DIR = homeSub(QString::fromUtf8("娱乐/电子相册/")); /* 0x6484ac */

void createDefautDir()
{
    QDir().mkpath(VLE_DEFAULT_DIR);
    QDir().mkpath(VLE_TEMP_DIR);
    QDir().mkpath(CONFIG_PATH);
}

// The lab's pictures: a name is a file path, else PICS_PATH/<name>.png (the vendor's
// vleLoadPixmap).
// The NK2 framework pictures (pics/np1000/nk2pub), loaded by name.
QPixmap nk2LoadPixmap(const QString &name)
{
    return QPixmap(PICS_PATH + QStringLiteral("../nk2pub/") + name + QStringLiteral(".png"));
}

QPixmap vleLoadPixmap(const QString &name)
{
    QPixmap pm(name);
    if (pm.isNull())
        pm.load(PICS_PATH + name + QStringLiteral(".png"));
    return pm;
}
