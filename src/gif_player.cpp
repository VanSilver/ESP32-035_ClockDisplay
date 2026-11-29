#include "gif_player.h"

GifPlayer gifPlayer;

TFT_eSPI* GifPlayer::_tft = nullptr;
File GifPlayer::_fileHandle;
int GifPlayer::_vpX = 0;
int GifPlayer::_vpY = 0;
int GifPlayer::_vpW = 480;
int GifPlayer::_vpH = 320;
uint16_t GifPlayer::_lineBuffer[480];

GifPlayer::GifPlayer()
    : _isLoaded(false)
    , _isPlaying(false)
    , _loop(true)
    , _nextFrameMillis(0)
    , _frameDelay(0)
{
}

GifPlayer::~GifPlayer() {
    close();
}

bool GifPlayer::begin(TFT_eSPI* tft) {
    _tft = tft;
    _gif.begin(LITTLE_ENDIAN_PIXELS);
    // Ensure LittleFS is mounted
    LittleFS.begin(true);
    return true;
}

void GifPlayer::setViewport(int x, int y, int w, int h) {
    _vpX = x;
    _vpY = y;
    _vpW = w;
    _vpH = h;
}

void GifPlayer::resetViewport() {
    _vpX = 0;
    _vpY = 0;
    _vpW = 480;
    _vpH = 320;
}

void* GifPlayer::GIFOpenFile(const char *fname, int32_t *pSize) {
    String path = fname;
    if (!path.startsWith("/")) {
        path = "/" + path;
    }

    if (!LittleFS.exists(path)) {
        // Try fallback to /gifs/ directory
        if (!path.startsWith("/gifs/")) {
            String subPath = "/gifs" + path;
            if (LittleFS.exists(subPath)) {
                path = subPath;
            }
        }
    }

    if (!LittleFS.exists(path)) {
        Serial.printf("[GIF] File not found: %s\n", path.c_str());
        return nullptr;
    }

    _fileHandle = LittleFS.open(path, "r");
    if (!_fileHandle) {
        Serial.printf("[GIF] Failed to open: %s\n", path.c_str());
        return nullptr;
    }

    *pSize = _fileHandle.size();
    return &_fileHandle;
}

void GifPlayer::GIFCloseFile(void *pHandle) {
    File* f = static_cast<File*>(pHandle);
    if (f && *f) {
        f->close();
    }
}

int32_t GifPlayer::GIFReadFile(GIFFILE *pFile, uint8_t *pBuf, int32_t iLen) {
    int32_t iBytesRead = iLen;
    File* f = static_cast<File*>(pFile->fHandle);
    if (!f || !*f) return 0;

    if ((pFile->iSize - pFile->iPos) < iLen) {
        iBytesRead = pFile->iSize - pFile->iPos;
    }
    if (iBytesRead <= 0) return 0;

    iBytesRead = (int32_t)f->read(pBuf, iBytesRead);
    pFile->iPos = (int32_t)f->position();
    return iBytesRead;
}

int32_t GifPlayer::GIFSeekFile(GIFFILE *pFile, int32_t iPosition) {
    File* f = static_cast<File*>(pFile->fHandle);
    if (!f || !*f) return -1;
    if (iPosition < 0) iPosition = 0;
    else if (iPosition >= pFile->iSize) iPosition = pFile->iSize - 1;
    f->seek(iPosition);
    pFile->iPos = (int32_t)f->position();
    return pFile->iPos;
}

void GifPlayer::GIFDraw(GIFDRAW *pDraw) {
    if (!_tft) return;

    int y = pDraw->iY + pDraw->y;
    int x = pDraw->iX;
    int width = pDraw->iWidth;

    // Apply viewport offset
    x += _vpX;
    y += _vpY;

    // Check bounds
    if (y < _vpY || y >= (_vpY + _vpH) || y >= 320) return;
    if (x >= 480) return;

    if (x + width > 480) {
        width = 480 - x;
    }
    if (width <= 0) return;

    uint8_t *s = pDraw->pPixels;
    uint16_t *usPalette = pDraw->pPalette;

    if (pDraw->ucDisposalMethod == 2) {
        for (int i = 0; i < width; i++) {
            if (s[i] == pDraw->ucTransparent) {
                s[i] = pDraw->ucBackground;
            }
        }
        pDraw->ucHasTransparency = 0;
    }

    if (pDraw->ucHasTransparency) {
        uint8_t ucTransparent = pDraw->ucTransparent;
        for (int i = 0; i < width; i++) {
            if (s[i] != ucTransparent) {
                _tft->drawPixel(x + i, y, usPalette[s[i]]);
            }
        }
    } else {
        for (int i = 0; i < width; i++) {
            _lineBuffer[i] = usPalette[s[i]];
        }
        bool prev = _tft->getSwapBytes();
        _tft->setSwapBytes(true);
        _tft->pushImage(x, y, width, 1, _lineBuffer);
        _tft->setSwapBytes(prev);
    }
}

bool GifPlayer::openFile(const char* filename) {
    close();

    _currentFile = filename ? filename : "";
    if (_currentFile.length() > 0 && !_currentFile.startsWith("/")) {
        _currentFile = "/" + _currentFile;
    }

    if (!LittleFS.begin(true)) {
        Serial.println("[GIF] LittleFS mount failed in openFile");
        return false;
    }

    // Auto-resolve: if not found in root, check in /gifs/
    if (_currentFile.length() > 0 && !LittleFS.exists(_currentFile)) {
        if (!_currentFile.startsWith("/gifs/")) {
            String alt = "/gifs" + _currentFile;
            if (LittleFS.exists(alt)) {
                _currentFile = alt;
            }
        }
    }

    if (_currentFile.length() == 0 || !LittleFS.exists(_currentFile)) {
        // Fallback: scan for any .gif file in /gifs/ or /
        std::vector<String> list = scanGifFiles("/gifs");
        if (list.empty()) list = scanGifFiles("/");
        if (!list.empty()) {
            _currentFile = list[0];
            Serial.printf("[GIF] Auto-selected found GIF: %s\n", _currentFile.c_str());
        } else {
            Serial.printf("[GIF] No GIF files found in LittleFS\n");
            _isLoaded = false;
            return false;
        }
    }

    int res = _gif.open(_currentFile.c_str(), GIFOpenFile, GIFCloseFile, GIFReadFile, GIFSeekFile, GIFDraw);
    if (res != 1) {
        Serial.printf("[GIF] AnimatedGIF open failed with error: %d\n", _gif.getLastError());
        _isLoaded = false;
        return false;
    }

    int gifW = _gif.getCanvasWidth();
    int gifH = _gif.getCanvasHeight();
    Serial.printf("[GIF] Loaded %s (%dx%d)\n", _currentFile.c_str(), gifW, gifH);

    // Auto-center on 480x320 screen
    if (gifW > 0 && gifH > 0) {
        _vpX = (480 > gifW) ? (480 - gifW) / 2 : 0;
        _vpY = (320 > gifH) ? (320 - gifH) / 2 : 0;
        _vpW = gifW;
        _vpH = gifH;
    }

    _isLoaded = true;
    _isPlaying = true;
    _nextFrameMillis = millis();
    return true;
}

void GifPlayer::close() {
    if (_isLoaded) {
        _gif.close();
        _isLoaded = false;
    }
    _isPlaying = false;
}

void GifPlayer::play() {
    if (_isLoaded) {
        _isPlaying = true;
    }
}

void GifPlayer::pause() {
    _isPlaying = false;
}

void GifPlayer::stop() {
    _isPlaying = false;
    if (_isLoaded) {
        _gif.reset();
    }
}

bool GifPlayer::update() {
    if (!_isLoaded || !_isPlaying) return false;

    if (millis() < _nextFrameMillis) return false;

    int delayMs = 0;
    // Use non-blocking (bSync = false) so loop() and web server remain fast
    int res = _gif.playFrame(false, &delayMs);

    if (res == 1) {
        // Frame rendered successfully, more frames exist
        if (delayMs <= 0) delayMs = 50; // fallback to 20fps
        _nextFrameMillis = millis() + delayMs;
        return true;
    } else if (res == 0) {
        // Last frame played
        if (delayMs <= 0) delayMs = 50;
        if (_loop) {
            _gif.reset();
            _nextFrameMillis = millis() + delayMs;
            return true;
        } else {
            _isPlaying = false;
            return false;
        }
    } else {
        // Error or EOF
        int err = _gif.getLastError();
        if ((err == GIF_EARLY_EOF || err == GIF_EMPTY_FRAME) && _loop) {
            _gif.reset();
            _nextFrameMillis = millis() + 50;
            return false;
        }
        Serial.printf("[GIF] Playback error: %d\n", err);
        _isPlaying = false;
        return false;
    }
}

std::vector<String> GifPlayer::scanGifFiles(const char* dirPath) {
    std::vector<String> gifList;
    File root = LittleFS.open(dirPath);
    if (!root || !root.isDirectory()) {
        if (strcmp(dirPath, "/") != 0) {
            root = LittleFS.open("/");
        }
        if (!root || !root.isDirectory()) {
            return gifList;
        }
    }

    File file = root.openNextFile();
    while (file) {
        if (!file.isDirectory()) {
            String name = file.name();
            if (name.endsWith(".gif") || name.endsWith(".GIF")) {
                String fullPath = name;
                if (!fullPath.startsWith("/")) {
                    String d = dirPath;
                    if (!d.endsWith("/")) d += "/";
                    fullPath = d + name;
                } else if (strcmp(dirPath, "/") != 0 && !fullPath.startsWith(dirPath)) {
                    String d = dirPath;
                    if (d.endsWith("/")) d = d.substring(0, d.length() - 1);
                    fullPath = d + fullPath;
                }
                fullPath.replace("//", "/");
                gifList.push_back(fullPath);
            }
        }
        file = root.openNextFile();
    }
    return gifList;
}
