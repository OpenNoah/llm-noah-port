/*
 * rmanager -- the NP1501 resource manager (file manager), Qt 6 port.
 *
 * The vendor executable is the Opie OPIE_EXPORT_APP expansion for
 * OApplicationFactory<NMFileBrowser>: QPEApplication, the factory's createMainWindow()
 * builds NMFileBrowser(0, 0, 0, 0) and shows it. The port does the same with QPEApplication
 * and NMFileBrowser on the stack (320x240).
 *
 * The translator is loaded like SciCal's: $QPEDIR/i18n/<locale>/rmanager.qm (the firmware
 * ships zh_CN and en); with a zh_CN locale the strings come out in Chinese.
 */
#include "nmfilebrowser.h"
#include "noahpaths.h"
#include "qpeapplication.h"

#include <QFile>
#include <QIcon>
#include <QLocale>
#include <QTranslator>

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv, QPEApplication::GuiClient);
    QCoreApplication::setApplicationName(QStringLiteral("rmanager"));
    QGuiApplication::setApplicationDisplayName(QString::fromUtf8("\xe8\xb5\x84\xe6\xba\x90\xe7\xae\xa1\xe7\x90\x86"));   // 资源管理
    QGuiApplication::setWindowIcon(QIcon(Noah::picPath(QStringLiteral("static/desktop/explorer_1.png"))));

    QTranslator translator;
    bool loaded = false;
    {
        const QString i18nDir = Noah::qpeDir() + QStringLiteral("/i18n/");
        QString loc = QLocale().name();   // LANG etc., also on Windows (Noah::applyLocale)
        QString path = i18nDir + loc + QStringLiteral("/");
        QString name = QStringLiteral("rmanager_") + loc + QStringLiteral(".qm");
        if (!QFile::exists(path + name)) {
            name = QStringLiteral("rmanager.qm");
            loaded = translator.load(name, path);
            if (!loaded) {
                // Fall back to the language part (zh_CN.UTF-8 -> zh_CN).
                const int dot = loc.lastIndexOf(QLatin1Char('.'));
                if (dot >= 0)
                    loaded = translator.load(name, i18nDir + loc.left(dot) + QStringLiteral("/"));
            }
        } else {
            loaded = translator.load(name, path);
        }
    }
    if (loaded)
        QCoreApplication::installTranslator(&translator);

    NMFileBrowser browser;
    // OApplicationFactory (the vendor main): QPEApplication::showMainWidget.
    app.showMainWidget(&browser);
    return app.exec();
}
