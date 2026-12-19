/*
 * libmadplayer compatibility API (NP1501 vendor libmadplayer.so) on top of Qt Multimedia.
 *
 * The vendor library runs madplay on a worker thread and is driven by polling from the
 * GUI thread (IsMp3OnIdle() in a busy loop). The port keeps the same C API and the same
 * return values; playback goes through QMediaPlayer. Because QMediaPlayer reports its state
 * through the GUI thread's event loop, IsMp3OnIdle() and StopMp3() process pending
 * non-input events, so the vendor callers' busy-wait loops still terminate. User input is
 * not processed inside those calls: like on the device, the caller blocks while a sound
 * that it waits for is playing.
 *
 * When Qt Multimedia is not available, the library is built as a silent stub:
 * InitMp3() returns 0 and the player is always idle.
 */
#ifndef NOAH_MADPLAYER_H
#define NOAH_MADPLAYER_H

#ifdef __cplusplus
extern "C" {
#endif

/* 1 when the player was set up by this call, 0 when it already was or on failure. */
int InitMp3(void);
/* Releases the player; always 1. */
int DestroyMp3(void);
/* Stops a running playback and waits until it has ended; 1 when something was playing. */
int StopMp3(void);
int PauseMp3Play(void);
int ContinueMp3Play(void);
/* Non-zero when no playback is active. */
int IsMp3OnIdle(void);
/* Plays [start, start+length) of the file, every byte XOR-ed with key (start 0 with the
 * file size and key 0 plays the plain file). 0 when started, 1 when not initialised or
 * already playing (vendor return values). */
int PlayMp3File(char const *path, unsigned int start, unsigned int length, unsigned char key);
/* Plain file playback (vendor playmp3()). */
int playmp3(char const *path);

#ifdef __cplusplus
}
#endif

#endif
