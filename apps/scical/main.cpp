/*
 * SciCal -- the NP1501 scientific calculator (menu entry "科学计算", Exec=SciCal), Qt 6 port.
 *
 * The vendor executable is a shim that prints a banner and calls ScicalProgram() in
 * libscical.so; both are here. ScicalProgram follows the reverse-engineered vendor function:
 * QPEApplication, the translator (libcalc_<locale>.qm under $OPIEDIR/i18n/<locale>/, the
 * codeset dropped when that file is missing), and the main window NK2Calculator
 * "mainWindow", 320x240, on the stack. The GBK default codec has no Qt 6 counterpart: the
 * port's strings are UTF-8 and the calculator buffer is decoded with Noah::fromGbk.
 */
#include "nk2calculator.h"
#include "noahpaths.h"
#include "qpeapplication.h"

#include <QGuiApplication>
#include <QScreen>
#include <QFile>
#include <QIcon>
#include <QLocale>
#include <QTranslator>

#include <iostream>

QString g_CJGS_Opie_Path;   // vendor global: the OPIEDIR path

int ScicalProgram(int argc, char **argv)
{
    QPEApplication app(argc, argv, QPEApplication::GuiClient);
    QCoreApplication::setApplicationName(QStringLiteral("SciCal"));
    QGuiApplication::setApplicationDisplayName(QString::fromUtf8("科学计算"));
    QGuiApplication::setWindowIcon(QIcon(Noah::picPath(QStringLiteral("static/desktop/calculator_1.png"))));
    g_CJGS_Opie_Path = Noah::qpeDir();

    QTranslator translator;
    bool loaded = false;
    {
        const QString i18nDir = g_CJGS_Opie_Path + QStringLiteral("/i18n/");
        QString loc = QLocale().name();   // LANG etc., also on Windows (Noah::applyLocale)
        QString strPathSep = i18nDir + loc + QStringLiteral("/");
        QString strName = QStringLiteral("libcalc_") + loc + QStringLiteral(".qm");
        bool found = QFile::exists(strPathSep + strName);
        if (!found) {
            int dot = loc.lastIndexOf(QLatin1Char('.'));
            if (dot >= 0) {
                loc = loc.left(dot);
                strPathSep = i18nDir + loc + QStringLiteral("/");
                strName = QStringLiteral("libcalc_") + loc + QStringLiteral(".qm");
                found = true;
            }
        }
        if (found)
            loaded = translator.load(strName, strPathSep);
    }
    if (loaded)
        QCoreApplication::installTranslator(&translator);

    // Vendor: a stack object, fixed 320x240, shown maximised (here: shown at that size; on a
    // desktop the window can be made larger: the display widens, see CalcStretch).
    NK2Calculator w(nullptr, "mainWindow", {}, false);
    w.setMinimumSize(320, 240);
    w.resize(320, 240);
    const QScreen *screen = QGuiApplication::primaryScreen();
    if (screen && screen->geometry().width() > 350)
        w.setResizable(true);
    else
        w.setFixedSize(320, 240);
    w.show();
    app.setMainWidget(&w);
    return app.exec();
}

int main(int argc, char **argv)
{
    std::cout << "success!!" << std::endl;   // vendor banner
    return ScicalProgram(argc, argv);
}
