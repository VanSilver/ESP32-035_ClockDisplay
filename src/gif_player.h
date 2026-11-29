#ifndef GIF_PLAYER_H
#define GIF_PLAYER_H

#include <Arduino.h>
#include <FS.h>
#include <LittleFS.h>
using fs::File;
#include <TFT_eSPI.h>
#include <AnimatedGIF.h>
#include <vector>

class GifPlayer {
public:
    GifPlayer();
    ~GifPlayer();

    // Initialization with TFT display pointer
    bool begin(TFT_eSPI* tft);

    // Playback control
    bool openFile(const char* filename);
    void close();
    void play();
    void pause();
    void stop();
    bool isPlaying() const { return _isPlaying; }
    bool isLoaded() const { return _isLoaded; }

    // Loop settings
    void setLoop(bool loop) { _loop = loop; }
    bool isLoop() const { return _loop; }

    // Viewport positioning (default full screen 0, 0, 480, 320)
    void setViewport(int x, int y, int w, int h);
    void resetViewport();

    // Update tick: non-blocking, call regularly in loop()
    // Returns true if a frame was rendered during this tick
    bool update();

    // Scan LittleFS for .gif files and return list
    std::vector<String> scanGifFiles(const char* dirPath = "/");

    // Current active file name
    const char* getCurrentFileName() const { return _currentFile.c_str(); }

    // Static callbacks required by AnimatedGIF library
    static void* GIFOpenFile(const char *fname, int32_t *pSize);
    static void  GIFCloseFile(void *pHandle);
    static int32_t GIFReadFile(GIFFILE *pFile, uint8_t *pBuf, int32_t iLen);
    static int32_t GIFSeekFile(GIFFILE *pFile, int32_t iPosition);
    static void  GIFDraw(GIFDRAW *pDraw);

private:
    static TFT_eSPI* _tft;
    static File _fileHandle;
    static int _vpX, _vpY, _vpW, _vpH;
    static uint16_t _lineBuffer[480];

    AnimatedGIF _gif;
    String _currentFile;
    bool _isLoaded;
    bool _isPlaying;
    bool _loop;
    unsigned long _nextFrameMillis;
    int _frameDelay;
};

extern GifPlayer gifPlayer;

#endif // GIF_PLAYER_H
