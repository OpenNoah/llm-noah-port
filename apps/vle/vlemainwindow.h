/*
 * VLEMainWindow -- the electricity lab's editor window: the canvas filling the client area,
 * the parts box over it, and the menus and tool buttons in the title bar (three menus,
 * 试验指导, 导线, 变量曲线, 翻转, 删除).
 */
#ifndef VLEMAINWINDOW_H
#define VLEMAINWINDOW_H

#include "nk2dialog.h"

class NK2SkinButton;
class QPopupMenu;
class VLEToolBox;
class VLECanvasView;

class VLECurveWnd;
class VLEMainWindow : public NK2Dialog
{
    Q_OBJECT
public:
    // path: an experiment (.vle) to open; the vendor takes it from the command line as GBK
    VLEMainWindow(const QString &path, QWidget *parent = nullptr);
    explicit VLEMainWindow(QWidget *parent = nullptr);
    ~VLEMainWindow() override;

    int GetButtonIntervalWidth(WindowDecorationInterface::Button) override;
    int GetButtonWidth(WindowDecorationInterface::Button) override;

    static const char *MENU_TEXTS[3][7];

    VLECanvasView *canvas() const { return m_canvas; }

public slots:
    void procToolBoxShowOrHide();
    void procAdjustObject(int);
    void procBackgroundColor();
    void stop();
    void run();

private slots:
    void procTitleButtonClicked();
    void openFromFile();

protected:
    void keyPressEvent(QKeyEvent *) override;
    void closeEvent(QCloseEvent *) override;

private:
    void initUI();
    void initTitleWidgets();
    void procPartsBox();
    void procProgramEditor();
    void procVariableEditor();
    void procRepair();
    void procPictureOrSymbol();
    void procObjectAttribute();
    void procCurrentDirection();
    void procVarbCurve();
    int procSave();
    bool saveCurrentFile();
    bool hasInstructor();
    void procInstructor();
    void procOpen();
    void procNew();

    NK2SkinButton *m_btn[9];
    QPopupMenu *m_menu[3];
    VLEToolBox *m_toolBox;
    VLECanvasView *m_canvas;
    VLECurveWnd *m_curveWnd = nullptr;
    QString m_path;
};

extern VLEMainWindow *g_pMainWindow;   /* the editor window (the curve window stops and resumes the run) */

#endif
