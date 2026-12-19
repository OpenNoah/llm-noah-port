/*
 * libmadplayer compatibility API on Qt Multimedia (see madplayer.h).
 */
#include "madplayer.h"

#include <QByteArray>
#include <QCoreApplication>
#include <QEventLoop>
#include <QThread>
#include <cstdio>

#ifdef NOAH_HAVE_MULTIMEDIA
#include <QAudioOutput>
#include <QBuffer>
#include <QFile>
#include <QMediaPlayer>
#include <QUrl>

namespace {

class Mp3Player : public QObject
{
public:
    Mp3Player()
    {
        player.setAudioOutput(&output);
        QObject::connect(&player, &QMediaPlayer::mediaStatusChanged, this,
                         [this](QMediaPlayer::MediaStatus s) {
                             if (s == QMediaPlayer::EndOfMedia || s == QMediaPlayer::InvalidMedia)
                                 finish();
                         });
        QObject::connect(&player, &QMediaPlayer::playbackStateChanged, this,
                         [this](QMediaPlayer::PlaybackState s) {
                             if (s == QMediaPlayer::StoppedState && !paused)
                                 finish();
                         });
        QObject::connect(&player, &QMediaPlayer::errorOccurred, this,
                         [this](QMediaPlayer::Error, const QString &) { finish(); });
    }

    bool start(const char *path, unsigned int startByte, unsigned int length, unsigned char key)
    {
        QFile f(QString::fromLocal8Bit(path));
        if (startByte == 0 && key == 0 && (length == 0 || length >= (unsigned int)f.size())) {
            if (!f.exists())
                return false;
            player.setSourceDevice(nullptr);
            player.setSource(QUrl::fromLocalFile(f.fileName()));
        } else {
            if (!f.open(QIODevice::ReadOnly) || !f.seek(startByte))
                return false;
            data = f.read(length);
            if (key != 0)
                for (char &c : data)
                    c = char(uchar(c) ^ key);
            buffer.close();
            buffer.setData(data);
            buffer.open(QIODevice::ReadOnly);
            player.setSourceDevice(&buffer, QUrl(QStringLiteral("noah.mp3")));
        }
        playing = true;
        paused = false;
        player.play();
        return true;
    }

    void stop()
    {
        paused = false;
        player.stop();
        finish();
    }

    void pause(bool p)
    {
        paused = p;
        if (p)
            player.pause();
        else
            player.play();
    }

    void finish() { playing = false; }

    QMediaPlayer player;
    QAudioOutput output;
    QBuffer buffer;
    QByteArray data;
    bool playing = false;
    bool paused = false;
};

Mp3Player *g_player = nullptr;

// Let QMediaPlayer deliver its state changes (queued to the GUI thread) without running
// user input, so the vendor's polling loops progress but the UI stays blocked as on the device.
void pumpPlayerEvents()
{
    if (QCoreApplication::instance()) {
        QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
        QThread::msleep(1);
    }
}

} // namespace

extern "C" int InitMp3(void)
{
    if (g_player)
        return 0;
    if (!QCoreApplication::instance())
        return 0;
    g_player = new Mp3Player;
    return 1;
}

extern "C" int DestroyMp3(void)
{
    delete g_player;
    g_player = nullptr;
    return 1;
}

extern "C" int StopMp3(void)
{
    if (!g_player || !g_player->playing)
        return 0;
    g_player->stop();
    return 1;
}

extern "C" int PauseMp3Play(void)
{
    if (!g_player || !g_player->playing)
        return 0;
    g_player->pause(true);
    return 1;
}

extern "C" int ContinueMp3Play(void)
{
    if (!g_player || !g_player->playing)
        return 0;
    g_player->pause(false);
    return 1;
}

extern "C" int IsMp3OnIdle(void)
{
    if (!g_player)
        return 1;
    if (g_player->playing)
        pumpPlayerEvents();
    return g_player->playing ? 0 : 1;
}

extern "C" int PlayMp3File(char const *path, unsigned int start, unsigned int length, unsigned char key)
{
    if (!g_player || g_player->playing) {
        std::puts("=========playing error in PlayMp3File()========");
        return 1;
    }
    if (!g_player->start(path, start, length, key))
        return 1;
    return 0;
}

extern "C" int playmp3(char const *path)
{
    return PlayMp3File(path, 0, 0, 0);
}

#else // !NOAH_HAVE_MULTIMEDIA: silent stub

extern "C" int InitMp3(void) { return 0; }
extern "C" int DestroyMp3(void) { return 1; }
extern "C" int StopMp3(void) { return 0; }
extern "C" int PauseMp3Play(void) { return 0; }
extern "C" int ContinueMp3Play(void) { return 0; }
extern "C" int IsMp3OnIdle(void) { return 1; }
extern "C" int PlayMp3File(char const *, unsigned int, unsigned int, unsigned char) { return 1; }
extern "C" int playmp3(char const *) { return 1; }

#endif
