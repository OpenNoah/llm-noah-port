/*
 * Tests for the VLE port: every attribute dialog builds, shows and has its device size, and the
 * resistor dialog writes the edited name and value back to the object record.
 */
#include "dialogs_pending.h"
#include "nk2dialog.h"
#include "vllineedit.h"
#include "vlcanvasdata.h"

#include "nmfilebrowser.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QLineEdit>
#include <QPushButton>
#include <QTimer>
#include <QtTest>

extern int just_obj_no;

class TstVle : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase()
    {
        // a message box a dialog opens on empty data is dismissed
        auto *t = new QTimer(this);
        connect(t, &QTimer::timeout, [] {
            if (auto *d = qobject_cast<QDialog *>(QApplication::activeModalWidget()))
                if (!qobject_cast<NK2Dialog *>(d) && !qobject_cast<NMFileBrowser *>(d))
                d->accept();
        });
        t->start(30);
    }

    void dialogsBuild()
    {
        QList<QDialog *> all;
        for (int i = 0; i < 4; i++) all << new vleDianZu((DIANZU_TYPE)i);
        for (int i = 0; i < 6; i++) all << new vleCellSet((CELLTYPE)i);
        for (int i = 0; i < 3; i++) all << new vleOutWin((OUT_TYPE)i);
        for (int i = 0; i < 7; i++) all << new vleYiBiao((YIBIAO_TYPE)i) << new vleYiBiaoPan((YIBIAO_TYPE)i);
        all << new vleBulbChoice << new vleBaoXianSi << new vleJiDianQi << new vleXianQuanCiTie
            << new vleQieGeCiLiXian << new vleFaDianJi(JIAOLIU_FADIANJI) << new vleFaDianJi(ZHILIU_FADIANJI)
            << new vleHeiHeZi << new vleInputPassword << new vleNoteEdit;
        for (QDialog *d : all) {
            d->show();
            QApplication::processEvents();
            QVERIFY2(d->isVisible(), d->metaObject()->className());
            QVERIFY2(d->width() > 100 && d->height() > 50, d->metaObject()->className());
        }
        qDeleteAll(all);
    }

    void resistorWritesBack()
    {
        just_obj_no = 0;
        vleDianZu d(DZ_PUTONG);
        d.show();
        QApplication::processEvents();
        const QList<QLineEdit *> edits = d.findChildren<QLineEdit *>();
        QVERIFY(edits.size() >= 2);
        // the first is the name, then the value
        edits[0]->setText(QStringLiteral("R9"));
        VLLineEdit *value = d.findChild<VLLineEdit *>();
        QVERIFY(value);
        value->setText(QStringLiteral("47"));
        const QList<QPushButton *> buttons = d.findChildren<QPushButton *>();
        QPushButton *ok = nullptr;
        for (QPushButton *b : buttons)
            if (b->text() == QString::fromUtf8("确定"))
                ok = b;
        QVERIFY(ok);
        ok->click();
        QCOMPARE(FOBJ(0).name.get(), QStringLiteral("R9"));
        QCOMPARE(FOBJ(0).d232, 47.0);
    }

    // The save and open dialogs (the shared file browser in dialog mode).
    void fileDialogs()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QFile f(dir.path() + QStringLiteral("/a.vle"));
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.close();
        {
            NMFileBrowser save(nullptr, NMFileBrowser::Save);
            save.setDir(dir.path());
            save.setNameFilter(QStringLiteral("*.vle"));
            save.show();
            QApplication::processEvents();
            save.setFileName(QStringLiteral("new"));
            QTimer::singleShot(0, &save, &QDialog::accept);   // (accept() is the Save button)
            QCOMPARE(save.exec(), int(QDialog::Accepted));
            QCOMPARE(save.GetSaveFileName(), QDir(dir.path()).canonicalPath() + QStringLiteral("/new"));
        }
        {
            NMFileBrowser open(nullptr, true);
            open.setDir(dir.path());
            open.setNameFilter(QStringLiteral("*.vle"));
            open.show();
            QApplication::processEvents();
            QVERIFY(!open.selectedItem());
            QTimer::singleShot(0, &open, &QDialog::reject);
            QCOMPARE(open.exec(), int(QDialog::Rejected));
        }
    }
};

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    TstVle t;
    return QTest::qExec(&t, argc, argv);
}

#include "tst_vle.moc"
