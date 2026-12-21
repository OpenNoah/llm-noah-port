/*
 * vle_dialogs -- development tool: shows each attribute dialog of the lab on empty object
 * data and writes a PNG of it (a crash check and a picture to compare with the device's).
 * Usage: vle_dialogs outdir
 */
#include "qpeapplication.h"
#include "dialogs_pending.h"
#include <QDir>
#include <QTimer>
#include <QDialog>
#include <memory>
#include <cstdio>

template <class D>
static void shot(const QString &dir, const char *name, D *d)
{
    d->show();
    QApplication::processEvents();
    QApplication::processEvents();
    d->grab().save(dir + QLatin1Char('/') + QLatin1String(name) + QStringLiteral(".png"));
    fprintf(stderr, "ok %s\n", name);
    delete d;
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", qgetenv("QT_QPA_PLATFORM").isEmpty() ? "offscreen" : qgetenv("QT_QPA_PLATFORM"));
    QPEApplication app(argc, argv, QPEApplication::GuiClient);
    // A message box that a dialog opens on empty data is dismissed.
    QTimer closer;
    QObject::connect(&closer, &QTimer::timeout, [] {
        if (auto *d = qobject_cast<QDialog *>(QApplication::activeModalWidget()))
            d->accept();
    });
    closer.start(50);
    const QString dir = argc > 1 ? QString::fromLocal8Bit(argv[1]) : QStringLiteral("/tmp/vle_dialogs");
    QDir().mkpath(dir);
    const char *dz[] = { "dianzu_putong", "dianzu_huadong", "dianzu_si", "dianzu_xiang" };
    for (int i = 0; i < 4; i++) shot(dir, dz[i], new vleDianZu((DIANZU_TYPE)i));
    for (int i = 0; i < 6; i++) shot(dir, qPrintable(QStringLiteral("cell%1").arg(i)), new vleCellSet((CELLTYPE)i));
    for (int i = 0; i < 3; i++) shot(dir, qPrintable(QStringLiteral("out%1").arg(i)), new vleOutWin((OUT_TYPE)i));
    for (int i = 0; i < 7; i++) shot(dir, qPrintable(QStringLiteral("yibiao%1").arg(i)), new vleYiBiao((YIBIAO_TYPE)i));
    for (int i = 0; i < 7; i++) shot(dir, qPrintable(QStringLiteral("yibiaopan%1").arg(i)), new vleYiBiaoPan((YIBIAO_TYPE)i));
    shot(dir, "bulbchoice", new vleBulbChoice);
    shot(dir, "baoxiansi", new vleBaoXianSi);
    shot(dir, "jidianqi", new vleJiDianQi);
    shot(dir, "xianquancitie", new vleXianQuanCiTie);
    shot(dir, "qiegecilixian", new vleQieGeCiLiXian);
    shot(dir, "fadianji_ac", new vleFaDianJi(JIAOLIU_FADIANJI));
    shot(dir, "fadianji_dc", new vleFaDianJi(ZHILIU_FADIANJI));
    shot(dir, "heihezi", new vleHeiHeZi);
    shot(dir, "inputpassword", new vleInputPassword);
    shot(dir, "noteedit", new vleNoteEdit);
    return 0;
}
