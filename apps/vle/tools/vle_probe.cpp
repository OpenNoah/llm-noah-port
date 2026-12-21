/*
 * vle_probe -- development tool: opens a VLE experiment (.vle) on the canvas, runs the
 * solver once and writes the canvas to a PNG. Usage: vle_probe file.vle out.png
 */
#include "qpeapplication.h"
#include "vlecanvasview.h"
#include "vlstorage.h"
#include <QEventLoop>
#include <QTimer>
#include <QFile>
#include <QDir>
#include <cstdio>

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", qgetenv("QT_QPA_PLATFORM").isEmpty() ? "offscreen" : qgetenv("QT_QPA_PLATFORM"));
    QPEApplication app(argc, argv, QPEApplication::GuiClient);
    if (argc < 3) { fprintf(stderr, "usage: vle_probe file.vle out.png [closed.vle]\n"); return 2; }
    QDir().mkpath("/tmp/vle");
    VLECanvasView canvas;
    {   // initUI loads the component pictures from a single-shot timer
        QEventLoop loop;
        QTimer::singleShot(600, &loop, &QEventLoop::quit);
        loop.exec();
    }
    VLStorage st;
    int r = st.open(argv[1]);
    if (r) { fprintf(stderr, "open: %d\n", r); return 1; }
    r = st.outputData("/tmp/vle/probe_tmp.bin");
    if (r) { fprintf(stderr, "outputData: %d\n", r); return 1; }
    bool res = st.outputRes("/tmp/vle/probe_res.bin") == 0;
    canvas.openFromFile(QString("/tmp/vle/probe_tmp.bin"), res ? "/tmp/vle/probe_res.bin" : nullptr);
    {   extern int fact_two_obj[]; extern int dianxian[];
        int n = 0; for (int i = 0; i < 200; i++) if (fact_two_obj[i * 78 + 2]) n++;
        int w = 0; for (int i = 0; i < 500; i++) if (dianxian[i * 212 + 205]) w++;
        fprintf(stderr, "objects %d wires %d\n", n, w); }
    if (argc > 3) {   // close every switch, save as argv[3] (the same experiment in the vendor)
        extern int fact_ddszkg[1300]; extern int fact_two_obj[];
        int n = 0;
        for (int i = 0; i < 200; i++)
            if (fact_two_obj[i * 78 + 2] && fact_two_obj[i * 78 + 1] == 7) { fact_two_obj[i * 78 + 4] = 0; n++; }
        for (int i = 0; i < 50; i++)
            if (fact_ddszkg[i * 26 + 3]) { fact_ddszkg[i * 26 + 5] = 1; n++; }
        fprintf(stderr, "closed %d switches\n", n);
        canvas.saveToFile(QString("/tmp/vle/probe_tmp2.bin"), "/tmp/vle/probe_res2.bin");
        VLStorage out;
        out.m_version = 2;
        out.setDataURL("/tmp/vle/probe_tmp2.bin");
        out.setResURL("/tmp/vle/probe_res2.bin");
        fprintf(stderr, "save %d\n", out.save(argv[3]));
    }
    canvas.doing();
    canvas.show();
    app.processEvents();
    canvas.grab().save(argv[2]);
    return 0;
}
