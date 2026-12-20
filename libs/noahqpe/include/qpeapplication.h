/*
 * QPEApplication for the Qt6 ports: the subset of the Qtopia/Opie class that the NP1501
 * applications use, on top of QApplication.
 *
 * The constructor first reads the noah.env settings files and applies the locale
 * variables (noahenv.h), then sets up what the device's qpe environment provides: the device fonts
 * (Noah::defaultFont), the widget theme (Noah::applyTheme), and an optional integer scale
 * of the 320x240 user interface for desktop screens (--scale N or $NOAH_SCALE; it sets
 * QT_SCALE_FACTOR before Qt starts).
 */
#ifndef NOAH_QPEAPPLICATION_H
#define NOAH_QPEAPPLICATION_H

#include <QApplication>
#include <QString>

class QPEApplication : public QApplication
{
    Q_OBJECT
public:
    enum Type { GuiClient, GuiServer, Tty };
    enum InputMethodHint { Normal, AlwaysOff, AlwaysOn };

    QPEApplication(int &argc, char **argv, Type type = GuiClient);
    ~QPEApplication() override;

    // The QtPalmtop directory with a trailing '/', as Opie's qpeDir().
    static QString qpeDir();
    // Input-method hints have no host equivalent (no on-screen keyboard); kept for the API.
    static void setInputMethodHint(QWidget *, InputMethodHint);
    static InputMethodHint inputMethodHint(QWidget *);

    // Qt 2 API: the main widget is shown by the caller; quitting on its close is Qt's default.
    void setMainWidget(QWidget *w) { mainWidget_ = w; }
    // Opie's showMainWidget (show_mx): on a screen at most 350 pixels wide (the device; Opie
    // keeps no window positions there) the widget is shown maximized unless nomaximize;
    // on a larger (desktop) screen it is shown as a window.
    void showMainWidget(QWidget *w, bool nomaximize = false);
    QWidget *mainWidget() const { return mainWidget_; }

private:
    QWidget *mainWidget_ = nullptr;
};

// Opie's Global: only the input-method calls are used by the ports (no-ops on the host).
class Global
{
public:
    static void hideInputMethod() {}
    static void showInputMethod() {}
};

#endif
