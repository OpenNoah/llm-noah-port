#include "vlemainwindow.h"
#include "vlecanvasview.h"
#include "vletoolbox.h"
#include "vlstorage.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"
#include "dialogs_pending.h"
#include "nmfilebrowser.h"
#include "vlecurvewnd.h"
#include "vlecurvesetup.h"
#include "vlevarbcurve.h"

#include <QCloseEvent>
#include <QColorDialog>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QKeyEvent>
#include <QTimer>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

extern QString VLE_DEFAULT_DIR;      /* vlfree.cpp */
extern QString FILE_EXTENDED_NAME;   /* vlfree.cpp (".vle") */
extern QString VLE_TEMP_DIR;         /* vlfree.cpp */
extern int draw_direct;              /* vlecanvasview.cpp */
extern const char *VL_ERROR_MSG[17]; /* vlstorage.cpp */
QPixmap vleLoadPixmap(const QString &name);
void createDefautDir();
void addRecentItemToList(QString, QString, QString);

static int s_titleSpace = 320 - SYSTEM_BUTTON_WIDTH * 2 - TITLE_BUTTON_SPACE * 9
                        - MENU_BUTTON_WIDTH * 3 - USER_BUTTON_WIDTH * 5;          /* 0x647f18 */
static QPoint s_menuPos[4] = {                                                     /* 0x647f1c */
    QPoint(0, 26), QPoint(30, 26), QPoint(64, 26), QPoint(98, 26)
};

/* .data.rel.ro 0x63C5CC / 0x63C5F0: the title buttons' icons and tips. */
static const char* const s_btnIcons[9] = {
    "menu_file", "menu_edit", "menu_chengxu", "", "direct", "lead", "blqx", "turn", "del"
};
static const char* const s_btnTips[9] = {
    "", "", "", "",
    "\xca\xd4\xd1\xe9\xd6\xb8\xb5\xbc",   /* 试验指导 */
    "\xb5\xbc\xcf\xdf",                   /* 导线 */
    "\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf",   /* 变量曲线 */
    "\xb7\xad\xd7\xaa",                   /* 翻转 */
    "\xc9\xbe\xb3\xfd"                    /* 删除 */
};

const char* VLEMainWindow::MENU_TEXTS[3][7] = {
    { "\xd0\xc2\xbd\xa8",                                   /* 新建 */
      "\xb4\xf2\xbf\xaa",                                   /* 打开 */
      "\xb1\xa3\xb4\xe6",                                   /* 保存 */
      "" },
    { "\xcf\xd4\xca\xbe\xb5\xe7\xc1\xf7\xb7\xbd\xcf\xf2",   /* 显示电流方向 */
      "\xca\xb5\xce\xef\xcd\xbc/\xb5\xe7\xd1\xa7\xb7\xfb\xba\xc5", /* 实物图/电学符号 */
      "\xc6\xf7\xbc\xfe\xcf\xe4",                           /* 器件箱 */
      "\xd0\xde\xb8\xb4",                                   /* 修复 */
      "\xca\xf4\xd0\xd4",                                   /* 属性 */
      "\xc9\xe8\xd6\xc3\xb5\xd7\xc9\xab",                   /* 设置底色 */
      "" },
    { "\xb1\xe4\xc1\xbf\xb1\xe0\xbc\xad\xc6\xf7",           /* 变量编辑器 */
      "\xb3\xcc\xd0\xf2\xb1\xe0\xbc\xad\xc6\xf7",           /* 程序编辑器 */
      "" }
};

/* The canvas emits adjustObject(key) when the selection changes:
 * 翻转 (m_btn[7]) is enabled only for the kinds that can be turned,
 * and 删除 (m_btn[8]) whenever something is selected. */

void VLEMainWindow::procAdjustObject(int key)
{
    if (key == 0) {
        m_btn[7]->setEnabled(false);
        m_btn[8]->setEnabled(false);
        UpdateTitleBar();
        return;
    }
    switch (key) {
    case 1: case 2: case 6: case 7: case 8: case 13: case 14:
    case 21: case 22: case 23: case 24: case 25:
    case 61: case 62: case 82: case 83:
        m_btn[7]->setEnabled(true);
        break;
    default:
        m_btn[7]->setEnabled(false);
        break;
    }
    m_btn[8]->setEnabled(true);
    UpdateTitleBar();
}

void VLEMainWindow::procPartsBox()
{
    if (m_toolBox->isHidden())
        m_toolBox->show();
    else
        m_toolBox->hide();
}

int VLEMainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return TITLE_BUTTON_SPACE;
}

void VLEMainWindow::run() { m_canvas->run(); }
void VLEMainWindow::stop() { m_canvas->stop(); }

// The 4th button (index 3, no picture) is the spacer that pushes the other five to the right.
int VLEMainWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraF)
        return s_titleSpace;
    return NK2Dialog::GetButtonWidth(b);
}

void VLEMainWindow::procProgramEditor()
{
    if (VLEProgramWnd::edit(0, this) == 1) {
        m_canvas->m_bgFlag = 1;
        m_canvas->redraw();
    }
}

void VLEMainWindow::procVariableEditor()
{
    if (VLEVariantWnd::show(this))
        m_canvas->m_bgFlag = 1;
}

void VLEMainWindow::procRepair() { m_canvas->repairObject(); }
void VLEMainWindow::procPictureOrSymbol() { m_canvas->changePictureOrSymbol(); }
void VLEMainWindow::procObjectAttribute() { m_canvas->procObjectAttribute(); }

void VLEMainWindow::procCurrentDirection()
{
    if (draw_direct == 0) {
        draw_direct = 1;
        m_menu[1]->setItemChecked(0, true);
    } else {
        draw_direct = 0;
        m_menu[1]->setItemChecked(0, false);
    }
    m_canvas->redraw();
}

void VLEMainWindow::procToolBoxShowOrHide()
{
    if (m_menu[1])
        m_menu[1]->setItemChecked(2, !m_toolBox->isHidden());
}

// 设置底色: the vendor's own colour dialog is not ported yet; the host dialog stands in.
void VLEMainWindow::procBackgroundColor()
{
    QColor c = QColorDialog::getColor(m_canvas->backgroundColor(), this);
    if (c.isValid())
        m_canvas->setBackgroundColor(c);
}

void VLEMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Escape || e->key() == Qt::Key_Return)
        close();
    else
        NK2Dialog::keyPressEvent(e);
}

VLEMainWindow *g_pMainWindow = nullptr;

VLEMainWindow::~VLEMainWindow()
{
    if (g_pMainWindow == this)
        g_pMainWindow = nullptr;
    for (int i = 0; i < 3; i++) {
        delete m_menu[i];
        m_menu[i] = nullptr;
    }
    delete m_toolBox;
    m_toolBox = nullptr;
    delete m_canvas;
    m_canvas = nullptr;
}

// Opens the curve window, or refuses while it is visible and recording.
void VLEMainWindow::procVarbCurve()
{
    if (!m_curveWnd || !m_curveWnd->isVisible() || !m_curveWnd->m_recording) {
        VLECurveSetup dlg(this);
        if (dlg.exec() == QDialog::Accepted) {
            if (!m_curveWnd) {
                m_curveWnd = new VLECurveWnd(client());
                m_curveWnd->setGeometry(160, 0, 160, 120);
                connect(m_canvas, SIGNAL(stepRepaint()), m_curveWnd->m_curve, SLOT(updateWindow()));
            } else {
                m_curveWnd->m_curve->loadSetting();
                m_curveWnd->m_curve->updateWindow();
            }
            m_curveWnd->show();
        }
    } else {
        // 请先停止记录变量曲线
        NK2MessageBox::message(QString(), GB("\xc7\xeb\xcf\xc8\xcd\xa3\xd6\xb9\xbc\xc7\xc2\xbc\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf"), QString(), this);
    }
}

void VLEMainWindow::initTitleWidgets()
{
    m_menu[0] = m_menu[1] = m_menu[2] = nullptr;
    for (int i = 0; i < 9; i++) {
        QString normal = QString::fromLatin1(s_btnIcons[i]);
        QString clicked = normal, gray = normal;
        if (!normal.isEmpty()) {
            clicked += QStringLiteral("_clk");
            gray += QStringLiteral("_gry");
        }
        m_btn[i] = new NK2SkinButton(customBar(), vleLoadPixmap(normal), vleLoadPixmap(clicked),
                                     vleLoadPixmap(gray), GB(s_btnTips[i]));
        connect(m_btn[i], &QPushButton::clicked, this, &VLEMainWindow::procTitleButtonClicked);
    }
    m_btn[4]->setEnabled(false);
}

void VLEMainWindow::initUI()
{
    draw_direct = 0;
    QFont f(font());
    qt2SetPointSize(f, 12);
    setFont(f);
    initTitleWidgets();
    setClientSize(320, 214);

    m_canvas = new VLECanvasView(client());
    m_toolBox = new VLEToolBox(client());
    m_canvas->move(0, 0);
    connect(m_canvas, SIGNAL(adjustObject(int)), this, SLOT(procAdjustObject(int)));
    procAdjustObject(0);
    m_toolBox->move(0, 0);
    connect(m_toolBox, SIGNAL(showOrHide()), this, SLOT(procToolBoxShowOrHide()));
    connect(m_toolBox, SIGNAL(setKey(E_CREATE_KEY)), m_canvas, SLOT(setKey(E_CREATE_KEY)));
    m_toolBox->raise();
}

VLEMainWindow::VLEMainWindow(const QString &path, QWidget *parent)
    : NK2Dialog(parent, "VLEMainWindow", 9, true)
{
    g_pMainWindow = this;
    initUI();
    if (!path.isEmpty()) {
        m_path = path;
        QTimer::singleShot(100, this, SLOT(openFromFile()));
    }
}

VLEMainWindow::VLEMainWindow(QWidget *parent)
    : NK2Dialog(parent, "VLEMainWindow", 9, true)
{
    g_pMainWindow = this;
    initUI();
}

// 保存实验: the device's save dialog (NMFileBrowser in save mode); it remembers its folder.
// Vendor quirk kept: the overwrite question is asked here only when ".vle" has to be added.
int VLEMainWindow::procSave()
{
    static QString lastDir;
    m_canvas->stop();
    createDefautDir();
    QString name;
    {
        NMFileBrowser dlg(this, NMFileBrowser::Save);
        dlg.setClientSize(320, 214);
        dlg.moveTo(0, 0);
        dlg.changeCaption(GB("\xb1\xa3\xb4\xe6\xca\xb5\xd1\xe9"));   // 保存实验
        dlg.setDir(lastDir.isEmpty() ? VLE_DEFAULT_DIR : lastDir);
        dlg.setNameFilter(QStringLiteral("*") + FILE_EXTENDED_NAME);
        if (dlg.exec() != QDialog::Accepted) {
            m_canvas->run();
            return false;
        }
        name = dlg.GetSaveFileName();
        lastDir = QFileInfo(name).absolutePath();
    }
    if (name.right(4) != FILE_EXTENDED_NAME && QFile::exists(name + FILE_EXTENDED_NAME)) {
        // 文件已存在，是否要替换现有文件? 是 / 否
        if (NK2MessageBox::information(this, QString(),
                GB("\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xd2\xaa\xcc\xe6\xbb\xbb\xcf\xd6\xd3\xd0\xce\xc4\xbc\xfe?"),
                GB("\xca\xc7"), GB("\xb7\xf1"), QString(), 0, -1) != 0) {
            m_canvas->run();
            return false;
        }
    }
    if (name.right(4) != FILE_EXTENDED_NAME)
        name += FILE_EXTENDED_NAME;

    const QString tmp = VLE_TEMP_DIR + QStringLiteral("tmpfile.bin");
    const QString res = VLE_TEMP_DIR + QStringLiteral("resfile.bin");
    QDir().mkpath(VLE_TEMP_DIR);
    m_canvas->saveToFile(tmp, res.toLocal8Bit().constData());
    VLStorage st;
    st.m_version = 2;   // the only version openFromFile accepts
    int r = st.setDataURL(tmp.toLocal8Bit().constData());
    if (r != 0) {
        NK2MessageBox::message(QString(), GB(VL_ERROR_MSG[r]), QString(), this);
        m_canvas->run();
        return false;
    }
    st.setResURL(res.toLocal8Bit().constData());
    r = st.save(name.toLocal8Bit().constData());
    if (r != 0)
        NK2MessageBox::message(QString(), GB(VL_ERROR_MSG[r]), QString(), this);
    else
        addRecentItemToList(name, QString(), QString());
    QFile::remove(tmp);
    QFile::remove(res);
    m_canvas->m_bgFlag = 0;
    m_canvas->run();
    return r == 0;
}

// 您是否保存当前的实验? 是 / 否 / 取消
bool VLEMainWindow::saveCurrentFile()
{
    bool ok = true;
    if (m_canvas->m_bgFlag != 0) {
        m_canvas->stop();
        int r = NK2MessageBox::information(this, QString(),
                GB("\xc4\xfa\xca\xc7\xb7\xf1\xb1\xa3\xb4\xe6\xb5\xb1\xc7\xb0\xb5\xc4\xca\xb5\xd1\xe9?"),
                GB("\xca\xc7"), GB("\xb7\xf1"), GB("\xc8\xa1\xcf\xfb"), 0, -1);
        if (r == 0)
            ok = procSave() != 0;
        else
            ok = unsigned(r) < 2;
        m_canvas->run();
    }
    return ok;
}

void VLEMainWindow::closeEvent(QCloseEvent *e)
{
    if (saveCurrentFile()) {
        m_canvas->stop();
        NK2Dialog::closeEvent(e);
    } else {
        e->ignore();
    }
}

// The instructions of an experiment live in a .xml next to the .vle (courseware: not ported).
bool VLEMainWindow::hasInstructor()
{
    if (m_path.isEmpty())
        return false;
    return QFileInfo(m_path.left(m_path.length() - 3) + QStringLiteral("xml")).exists();
}

void VLEMainWindow::procInstructor()
{
    qWarning("VLE: the experiment instructions are not ported yet");
}

void VLEMainWindow::openFromFile()
{
    QApplication::processEvents();
    QDir().mkpath(VLE_TEMP_DIR);
    VLStorage st;
    int r = st.open(m_path.toLocal8Bit().constData());
    if (r != 0) {
        NK2MessageBox::message(QString(), GB(VL_ERROR_MSG[r]), QString(), this);
    } else if (st.m_version != 2) {
        NK2MessageBox::message(QString(), GB("\xce\xc4\xbc\xfe\xb8\xf1\xca\xbd\xb2\xbb\xd5\xfd\xc8\xb7"), QString(), this);   // 文件格式不正确
    } else {
        const QByteArray tmp = (VLE_TEMP_DIR + QStringLiteral("tmpfile.bin")).toLocal8Bit();
        const QByteArray res = (VLE_TEMP_DIR + QStringLiteral("resfile.bin")).toLocal8Bit();
        r = st.outputData(tmp.constData());
        if (r != 0) {
            NK2MessageBox::message(QString(), GB(VL_ERROR_MSG[r]), QString(), this);
        } else {
            r = st.outputRes(res.constData());
            m_canvas->openFromFile(QString::fromLocal8Bit(tmp), r != 0 ? nullptr : res.constData());
            QFile::remove(QString::fromLocal8Bit(tmp));
            QFile::remove(QString::fromLocal8Bit(res));
            m_btn[4]->setEnabled(hasInstructor());
            m_toolBox->hide();
        }
    }
}

void VLEMainWindow::procOpen()
{
    m_canvas->stop();
    if (saveCurrentFile()) {
        createDefautDir();
        // 打开实验: the device's file browser (the port's NMFileBrowser in open mode)
        NMFileBrowser fb(this, true);
        fb.setClientSize(320, 214);
        fb.moveTo(0, 0);
        fb.setMultiSelection(false);
        fb.changeCaption(GB("\xb4\xf2\xbf\xaa\xca\xb5\xd1\xe9"));
        fb.setDir(VLE_DEFAULT_DIR);
        fb.setNameFilter(QStringLiteral("*") + FILE_EXTENDED_NAME);
        if (fb.exec() == QDialog::Accepted) {
            const QString path = fb.selectedPath();
            m_path = path;
            openFromFile();
            addRecentItemToList(path, QString(), QString());
            m_btn[4]->setEnabled(false);
        }
    }
    m_canvas->run();
}

void VLEMainWindow::procNew()
{
    if (saveCurrentFile()) {
        m_canvas->newProject();
        m_path.clear();
        m_btn[4]->setEnabled(hasInstructor());
        m_toolBox->show();
    }
}

void VLEMainWindow::procTitleButtonClicked()
{
    int i;
    for (i = 0; i < 9; i++)
        if (sender() == m_btn[i])
            break;
    if (i < 3) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(this);
            m_menu[i]->setFont(font());
            for (int j = 0; strcmp(MENU_TEXTS[i][j], "") != 0; j++) {
                if (i == 1 && j == 2) {
                    m_menu[1]->insertItem(GB(MENU_TEXTS[i][j]), 2);
                    m_menu[1]->setItemChecked(2, !m_toolBox->isHidden());
                } else if (i == 1 && j == 0) {
                    m_menu[1]->insertItem(GB(MENU_TEXTS[i][j]), 0);
                    m_menu[1]->setItemChecked(0, false);
                } else {
                    QPixmap pix = vleLoadPixmap(QStringLiteral("menu_%1_%2").arg(i + 1).arg(j + 1));
                    m_menu[i]->insertItem(QIcon(pix), GB(MENU_TEXTS[i][j]), j);
                }
            }
        }
        const int id = m_menu[i]->exec(mapToGlobal(s_menuPos[i]), 0);
        if (id < 0)
            return;
        m_canvas->stop();
        switch (id + i * 100) {
        case 0:   procNew(); break;
        case 1:   procOpen(); break;
        case 2:   procSave(); break;
        case 100: procCurrentDirection(); break;
        case 101: procPictureOrSymbol(); break;
        case 102: procPartsBox(); break;
        case 103: procRepair(); break;
        case 104: procObjectAttribute(); break;
        case 105: procBackgroundColor(); break;
        case 200: procVariableEditor(); break;
        case 201: procProgramEditor(); break;
        }
        m_canvas->run();
    } else {
        m_canvas->stop();
        switch (i) {
        case 4: procInstructor(); break;
        case 5: m_canvas->setKey((E_CREATE_KEY)-1); break;
        case 6: procVarbCurve(); break;
        case 7: m_canvas->turnObject(); break;
        case 8: m_canvas->deleteObject(); break;
        }
        m_canvas->run();
    }
}
