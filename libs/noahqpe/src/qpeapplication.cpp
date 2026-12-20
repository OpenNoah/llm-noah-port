#include "qpeapplication.h"

#include "noahenv.h"
#include "noahfonts.h"
#include "noahpaths.h"
#include "noahtheme.h"
#include "nmqdialog.h"

#include <QByteArray>
#include <QGuiApplication>
#include <QScreen>
#include <cstdlib>
#include <cstring>

// Runs before QApplication is constructed: the noah.env files (noahenv.h), then
// --scale N / $NOAH_SCALE become QT_SCALE_FACTOR.
static QStringList envFiles;

static int &preInit(int &argc, char **argv)
{
    envFiles = Noah::loadEnvFiles(argc > 0 ? argv[0] : nullptr);
    QByteArray scale = qgetenv("NOAH_SCALE");
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--scale") == 0 && i + 1 < argc) {
            scale = argv[i + 1];
            for (int j = i; j + 2 <= argc; ++j)
                argv[j] = argv[j + 2];
            argc -= 2;
            break;
        }
    }
    if (!scale.isEmpty() && qEnvironmentVariableIsEmpty("QT_SCALE_FACTOR"))
        qputenv("QT_SCALE_FACTOR", scale);
#ifdef Q_OS_WIN
    // The device's fonts are bitmap-only OpenType files; only the FreeType font engine can
    // load them (the default DirectWrite engine silently rejects them and the host fonts
    // are used).
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM", "windows:fontengine=freetype");
#endif
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::Round);
    return argc;
}

QPEApplication::QPEApplication(int &argc, char **argv, Type)
    : QApplication(preInit(argc, argv), argv)
{
    if (!envFiles.isEmpty())
        qInfo("noahqpe: settings from %s", qPrintable(envFiles.join(QStringLiteral(", "))));
    Noah::applyLocale();
    Noah::applyTheme(this);
    // After the theme: QApplication::setStyle refills the per-class fonts from the platform
    // theme (menus, message boxes, ...); setFont without a class name clears them, so every
    // widget uses the application font, as on Qt/Embedded 2.
    setFont(Noah::defaultFont());
}

QPEApplication::~QPEApplication() = default;

QString QPEApplication::qpeDir()
{
    return Noah::qpeDir() + QLatin1Char('/');
}

void QPEApplication::setInputMethodHint(QWidget *, InputMethodHint)
{
}

QPEApplication::InputMethodHint QPEApplication::inputMethodHint(QWidget *)
{
    return Normal;
}

void QPEApplication::showMainWidget(QWidget *w, bool nomaximize)
{
    mainWidget_ = w;
    const QScreen *screen = QGuiApplication::primaryScreen();
    if (nomaximize || !screen || screen->geometry().width() > 350) {
        w->show();
        return;
    }
    if (auto *dialog = qobject_cast<NMQDialog *>(w))
        dialog->showQpeMaximized();
    else
        w->showMaximized();
}
