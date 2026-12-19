/*
 * Tests for the rmanager port: the file operations (Rm helpers) and NMFileView's
 * navigation, sorting, refresh and clipboard. $HOME points at a temporary directory, so
 * nothing outside it is touched.
 */
#include "nmfileitem.h"
#include "nmfileview.h"
#include "rmcommon.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

namespace {

void writeFile(const QString &path, int size)
{
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write(QByteArray(size, 'x'));
}

QStringList names(const NMFileView &v)
{
    QStringList l;
    for (int i = 0; i < v.count(); ++i)
        l << v.item(i)->text();
    return l;
}

int rowOf(const NMFileView &v, const QString &name)
{
    for (int i = 0; i < v.count(); ++i)
        if (v.item(i)->text() == name)
            return i;
    return -1;
}

} // namespace

class TestRmanager : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void helpers_fileType();
    void helpers_copyMoveRemove();
    void helpers_refuseDotEntries();
    void helpers_moveSameFile();

    void view_storageRoot();
    void view_listing();
    void view_navigationStaysUnderHome();
    void view_sortBySize();
    void view_refreshOnChange();
    void view_deleteDirectory();
    void view_deleteNeverRemovesParent();
    void view_copySameDirPrefix();
    void view_cutIntoSubdir();
    void view_pasteReenabledAfterRoot();
    void view_launchWithoutAssociation();
    void item_renameReplaceAndSameName();

private:
    QTemporaryDir *m_home = nullptr;
    QString home() const { return QDir(m_home->path()).canonicalPath(); }
};

void TestRmanager::init()
{
    m_home = new QTemporaryDir;
    QVERIFY(m_home->isValid());
    qputenv("HOME", m_home->path().toLocal8Bit());
    qputenv("USERPROFILE", m_home->path().toLocal8Bit());
    QDir(m_home->path()).mkpath(QStringLiteral("alpha/inner"));
    QDir(m_home->path()).mkpath(QStringLiteral("beta"));
    writeFile(m_home->path() + QStringLiteral("/alpha/inner/deep.txt"), 10);
    writeFile(m_home->path() + QStringLiteral("/small.txt"), 5);
    writeFile(m_home->path() + QStringLiteral("/big.txt"), 5000);
    writeFile(m_home->path() + QStringLiteral("/mid.txt"), 300);
}

void TestRmanager::cleanup()
{
    delete m_home;
    m_home = nullptr;
}

void TestRmanager::helpers_fileType()
{
    QCOMPARE(Rm::fileType(QStringLiteral("a.b.MP3")), QStringLiteral("MP3"));
    QCOMPARE(Rm::fileType(QStringLiteral("noext")), QStringLiteral("noext"));
}

void TestRmanager::helpers_copyMoveRemove()
{
    const QString h = home();
    QVERIFY(Rm::copyPath(h + "/alpha", h + "/beta/alpha"));
    QVERIFY(QFile::exists(h + "/beta/alpha/inner/deep.txt"));
    QVERIFY(QFile::exists(h + "/alpha/inner/deep.txt"));
    // Not into itself.
    QVERIFY(!Rm::copyPath(h + "/alpha", h + "/alpha/inner/again"));

    QVERIFY(Rm::movePath(h + "/small.txt", h + "/beta/small.txt"));
    QVERIFY(!QFile::exists(h + "/small.txt"));
    QVERIFY(QFile::exists(h + "/beta/small.txt"));
    // -f: replaces an existing file.
    QVERIFY(Rm::movePath(h + "/big.txt", h + "/mid.txt"));
    QCOMPARE(QFileInfo(h + "/mid.txt").size(), 5000);

    QVERIFY(Rm::removePath(h + "/beta"));
    QVERIFY(!QFileInfo::exists(h + "/beta"));
}

void TestRmanager::helpers_refuseDotEntries()
{
    const QString h = home();
    QVERIFY(!Rm::removePath(h + "/alpha/inner/.."));
    QVERIFY(!Rm::removePath(h + "/alpha/."));
    QVERIFY(!Rm::removePath(QString()));
    QVERIFY(QFile::exists(h + "/alpha/inner/deep.txt"));
    QVERIFY(!Rm::movePath(h + "/alpha/..", h + "/beta/x"));
    QVERIFY(!Rm::copyPath(h + "/alpha/..", h + "/beta/x"));
}

void TestRmanager::helpers_moveSameFile()
{
    // "Replacing" a file with itself must not remove it.
    const QString h = home();
    QVERIFY(Rm::movePath(h + "/mid.txt", h + "/mid.txt"));
    QVERIFY(QFile::exists(h + "/mid.txt"));
}

void TestRmanager::view_storageRoot()
{
    NMFileView v(NMFileView::storageRoot());
    QVERIFY(v.atStorageRoot());
    QCOMPARE(v.count(), 1);
    QCOMPARE(v.columnCount(), 3);
    auto *disk = static_cast<NMFileItem *>(v.item(0));
    QVERIFY(disk->isDisk());
    QVERIFY(!v.enNewFolder());
    QVERIFY(!v.enPaste());
    QVERIFY(!v.enDelete());
    QVERIFY(v.enSearch());
}

void TestRmanager::view_listing()
{
    NMFileView v(home());
    QVERIFY(!v.atStorageRoot());
    QCOMPARE(v.cd(), home());
    QCOMPARE(v.columnCount(), 2);
    // ".." first, then the directories, then the files (by name).
    QCOMPARE(names(v), (QStringList{ "..", "alpha", "beta", "big.txt", "mid.txt", "small.txt" }));
    QVERIFY(v.enNewFolder());
}

void TestRmanager::view_navigationStaysUnderHome()
{
    NMFileView v(home() + QStringLiteral("/alpha/inner"));
    QCOMPARE(v.cd(), home() + QStringLiteral("/alpha/inner"));
    v.parentDir();
    QCOMPARE(v.cd(), home() + QStringLiteral("/alpha"));
    v.parentDir();
    QCOMPARE(v.cd(), home());
    v.parentDir();   // above $HOME: the storage root
    QVERIFY(v.atStorageRoot());
    v.parentDir();   // nothing above the root
    QVERIFY(v.atStorageRoot());
    v.generateDir(QStringLiteral("/"));
    QVERIFY(v.atStorageRoot());
    // A directory outside $HOME shows $HOME.
    QTemporaryDir other;
    v.generateDir(other.path());
    QCOMPARE(v.cd(), home());
    // A missing directory changes nothing.
    v.generateDir(home() + QStringLiteral("/alpha"));
    v.generateDir(home() + QStringLiteral("/nope"));
    QCOMPARE(v.cd(), home() + QStringLiteral("/alpha"));
}

void TestRmanager::view_sortBySize()
{
    NMFileView v(home());
    v.sortByColumn(1);
    QCOMPARE(names(v).mid(3), (QStringList{ "small.txt", "mid.txt", "big.txt" }));
    v.sortByColumn(1);   // reversed; ".." and the directories stay first
    QCOMPARE(names(v).first(), QStringLiteral(".."));
    QCOMPARE(names(v).mid(3), (QStringList{ "big.txt", "mid.txt", "small.txt" }));
}

void TestRmanager::view_refreshOnChange()
{
    NMFileView v(home());
    const int n = v.count();
    writeFile(home() + QStringLiteral("/new.txt"), 1);
    QTRY_COMPARE(v.count(), n + 1);
    QVERIFY(rowOf(v, QStringLiteral("new.txt")) >= 0);
}

void TestRmanager::view_deleteDirectory()
{
    NMFileView v(home());
    v.clearSelection();
    v.item(rowOf(v, QStringLiteral("alpha")))->setSelected(true);
    v.del();
    QVERIFY(!QFileInfo::exists(home() + QStringLiteral("/alpha")));
    QTRY_COMPARE(rowOf(v, QStringLiteral("alpha")), -1);
}

void TestRmanager::view_deleteNeverRemovesParent()
{
    // ".." selected together with a file: the file goes, the parent stays. The failed
    // ".." removal ends the loop with a warning box; close it from a timer.
    NMFileView v(home() + QStringLiteral("/alpha/inner"));
    v.clearSelection();
    v.item(rowOf(v, QStringLiteral("deep.txt")))->setSelected(true);
    v.item(rowOf(v, QStringLiteral("..")))->setSelected(true);
    QTimer::singleShot(200, [] {
        if (QWidget *w = QApplication::activeModalWidget())
            w->close();
    });
    v.del();
    QVERIFY(QFileInfo::exists(home() + QStringLiteral("/alpha/inner")));
    QVERIFY(QFileInfo::exists(home() + QStringLiteral("/alpha")));
}

void TestRmanager::view_copySameDirPrefix()
{
    NMFileView v(home());
    v.clearSelection();
    v.setCurrentRow(rowOf(v, QStringLiteral("mid.txt")));
    v.item(rowOf(v, QStringLiteral("mid.txt")))->setSelected(true);
    v.copy();
    QVERIFY(v.enPaste());
    v.paste();
    QVERIFY(QFile::exists(home() + QString::fromUtf8("/\xe5\xa4\x8d\xe4\xbb\xb6_mid.txt")));
    QVERIFY(QFile::exists(home() + QStringLiteral("/mid.txt")));
    QVERIFY(!v.enPaste());
}

void TestRmanager::view_cutIntoSubdir()
{
    NMFileView v(home());
    v.clearSelection();
    v.item(rowOf(v, QStringLiteral("alpha")))->setSelected(true);
    v.cut();
    v.setDir(home() + QStringLiteral("/beta"));
    QVERIFY(v.enPaste());
    v.paste();
    QVERIFY(QFile::exists(home() + QStringLiteral("/beta/alpha/inner/deep.txt")));
    QVERIFY(!QFileInfo::exists(home() + QStringLiteral("/alpha")));
}

void TestRmanager::view_pasteReenabledAfterRoot()
{
    NMFileView v(home());
    v.clearSelection();
    v.item(rowOf(v, QStringLiteral("mid.txt")))->setSelected(true);
    v.copy();
    v.setDir(NMFileView::storageRoot());
    QVERIFY(!v.enPaste());   // off at the root
    v.setDir(home() + QStringLiteral("/beta"));
    QVERIFY(v.enPaste());    // the clipboard is still there
}

void TestRmanager::view_launchWithoutAssociation()
{
    QCOMPARE(Rm::launchFile(home() + QStringLiteral("/mid.zzz-no-such-type")), -1);
}

void TestRmanager::item_renameReplaceAndSameName()
{
    NMFileItem same(nullptr, QFileInfo(home() + QStringLiteral("/mid.txt")));
    // The same name: the "replace?" prompt appears; answer 是 from a timer.
    QTimer::singleShot(200, [] {
        if (QWidget *w = QApplication::activeModalWidget())
            QMetaObject::invokeMethod(w, "done", Q_ARG(int, 3));   // NMMessageBox::Yes
    });
    QVERIFY(same.rename(QStringLiteral("mid.txt")));
    QVERIFY(QFile::exists(home() + QStringLiteral("/mid.txt")));

    NMFileItem plain(nullptr, QFileInfo(home() + QStringLiteral("/small.txt")));
    QVERIFY(plain.rename(QStringLiteral("tiny.txt")));
    QVERIFY(QFile::exists(home() + QStringLiteral("/tiny.txt")));
    QVERIFY(!plain.rename(QStringLiteral("bad/name")));
    QVERIFY(!plain.rename(QStringLiteral(".hidden")));
}

QTEST_MAIN(TestRmanager)
#include "tst_rmanager.moc"
