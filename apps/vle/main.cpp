/*
 * VLE -- the NP1501 electricity lab (电学实验室), Qt 6 port.
 *
 * The vendor main checks a licence (a system call that does not exist) before it starts;
 * the port skips that. The vendor then opens the welcome window (the recent experiments, new,
 * open an example, the learning guide), whose courseware part needs loop-mounted package images
 * (.dtb); the port has no courseware yet and starts in the editor: a new experiment, or the
 * experiment named on the command line.
 */
#include "vlemainwindow.h"
#include "noahpaths.h"
#include "qpeapplication.h"

#include <QIcon>
#include <QString>
#include <QTranslator>
#include <QLocale>

void createDefautDir();

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv, QPEApplication::GuiClient);
    QCoreApplication::setApplicationName(QStringLiteral("VLE"));
    QGuiApplication::setApplicationDisplayName(QString::fromUtf8("电学实验室"));
    QGuiApplication::setWindowIcon(QIcon(Noah::picPath(QStringLiteral("static/desktop/virtuallab_1.png"))));

    // The strings of the shared file browser (rmanager.qm) and of libnmui.
    QTranslator translators[2];
    {
        const QString i18n = Noah::qpeDir() + QStringLiteral("/i18n/");
        QString loc = QLocale().name();
        const int dot = loc.lastIndexOf(QLatin1Char('.'));
        if (dot >= 0)
            loc = loc.left(dot);
        const char *names[2] = { "rmanager.qm", "libnmui.qm" };
        for (int i = 0; i < 2; i++)
            if (translators[i].load(QString::fromLatin1(names[i]), i18n + loc + QStringLiteral("/")))
                QCoreApplication::installTranslator(&translators[i]);
    }

    createDefautDir();
    QString path;
    if (argc > 1)
        path = QString::fromLocal8Bit(argv[1]);
    VLEMainWindow window(path);
    // OApplicationFactory: the main widget is shown as the device shows a maximized window.
    app.showMainWidget(&window);
    return app.exec();
}
