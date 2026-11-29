// =============================================================================
// themes_a.cpp  —  Redesigned renderers for Themes #02, #06, #08
// Author: designer-a (swarm worker)
// Based on reference image: 'Template_display_clock/esp32-35_CYD_Desk_Clock_UI.png'
//
// Target Display: 480x320 landscape ST7796 TFT on ESP32-3248S035
//
// Themes implemented:
// 1. Theme 02 (Classic Flip)      -> ClockUI::renderFlipRetro(bool force)
// 2. Theme 06 (Minimalist Modern)  -> ClockUI::renderBraunClassic(bool force)
// 3. Theme 08 (Anime/Manga Analog) -> ClockUI::renderSwissRailway(bool force)
// =============================================================================

#include "clock_ui.h"
#include "anime_theme_data.h"
#include <math.h>

// =============================================================================
// COLOR PALETTES (RGB565)
// =============================================================================

// --- Theme 02: Classic Flip ---
#define COLOR_FLIP_BG          0x0841  // Very dark charcoal desk (#0E0E10)
#define COLOR_FLIP_CARD        0x2125  // Flip card face (#232328)
#define COLOR_FLIP_BORDER      0x3186  // Subtle card border (#33353B)
#define COLOR_FLIP_DIGIT_WHITE 0xFFFF  // Pure high-contrast white
#define COLOR_FLIP_SPLIT       0x0000  // Center split groove
#define COLOR_FLIP_CLIP        0x4A69  // Metal hinge clip (#4A4E57)
#define COLOR_FLIP_SUBTEXT     0xDEFB  // Crisp light grey/white for date/temp (#E2E8F0)

// --- Theme 06: Minimalist Modern ---
#define COLOR_MODERN_BG        0x0000  // Pure jet black (#000000)
#define COLOR_MODERN_DIGIT     0xFFFF  // Pure white (#FFFFFF)
#define COLOR_MODERN_COLON     0xFFFF  // Pure white colon
#define COLOR_MODERN_TEMP      0xFFFF  // Pure white temperature
#define COLOR_MODERN_MOON      0xCE79  // Light silver/grey moon dot (#C4C4C4)

// --- Theme 08: Anime / Manga Analog ---
#define COLOR_ANIME_CREAM      0xFEF7  // Warm cream canvas (#FEFAF0 / #FEDDBB)
#define COLOR_ANIME_HAND_DARK  0xB2A7  // Warm terracotta / brown hand (#B85B3F)
#define COLOR_ANIME_SEC_RED    0xDE06  // Bright coral / red second needle (#E04030)
#define COLOR_ANIME_TEXT       0xB2A7  // Soft terracotta info text (#B85B3F)

// =============================================================================
// CLASSIC RETRO WEATHER ICONS (Weather Icons by Erik Flowers)
// =============================================================================
#include "classic_weather_icons.h"

// =============================================================================
// HELPER: Theme 02 Bold Flip Card Digit Renderer
// Renders large high-contrast sans-serif numerals (136px height) for flip cards
// =============================================================================
// =============================================================================
// HELPER: Authentic 3D Split-Flap Renderer for Theme 02 (Classic Flip)
// =============================================================================

static void drawFlipCardHalfSegments(TFT_eSPI* tft, int x, int y, char ch, int dW, int dH, int dT, int midY, bool doTop, bool doBot, int hScale = 100, uint16_t color = COLOR_FLIP_DIGIT_WHITE) {
    if (!tft || ch < '0' || ch > '9') return;
    static const uint8_t segs[10] = {
        0b00111111, // 0: A B C D E F
        0b00000110, // 1: B C
        0b01011011, // 2: A B G E D
        0b01001111, // 3: A B G C D
        0b01100110, // 4: F G B C
        0b01101101, // 5: A F G C D
        0b01111101, // 6: A F E D C G
        0b00000111, // 7: A B C
        0b01111111, // 8: All
        0b01101111  // 9: A B C D F G
    };
    uint8_t m = segs[ch - '0'];
    int r = dT / 2;
    int halfH = dH / 2;
    int botBarY = y + dH - dT;
    int rightX = x + dW - dT;

    if (ch == '1') {
        if (doTop) {
            int segH = (hScale == 100) ? (halfH - 2) : max(2, (halfH - 2) * hScale / 100);
            int topY = (hScale == 100) ? (y + 2) : (midY - segH);
            tft->fillRoundRect(rightX, topY, dT, segH, r, color);
            if (hScale == 100) {
                tft->fillTriangle(rightX, topY + 2, rightX - dT + 2, topY + 12, rightX, topY + 16, color);
            } else if (segH > 16) {
                tft->fillTriangle(rightX, topY + 2, rightX - dT + 2, topY + (12 * hScale / 100), rightX, topY + (16 * hScale / 100), color);
            }
        }
        if (doBot) {
            int segH = (hScale == 100) ? (halfH - 2) : max(2, (halfH - 2) * hScale / 100);
            int curY = midY;
            tft->fillRoundRect(rightX, curY, dT, segH, r, color);
        }
        return;
    }

    if (doTop) {
        if (hScale == 100) {
            if (m & 0x01) tft->fillRoundRect(x + 2, y, dW - 4, dT, r, color);
            if (m & 0x02) tft->fillRoundRect(rightX, y + 2, dT, halfH - 2, r, color);
            if (m & 0x20) tft->fillRoundRect(x, y + 2, dT, halfH - 2, r, color);
            if (m & 0x40) tft->fillRoundRect(x + 2, midY - dT / 2, dW - 4, dT / 2, 1, color);
        } else {
            int flapH = halfH * hScale / 100;
            int flapTopY = midY - flapH;
            int scaledT = max(1, dT * hScale / 100);
            if (m & 0x01) tft->fillRoundRect(x + 2, flapTopY, dW - 4, scaledT, 1, color);
            if (m & 0x02) tft->fillRoundRect(rightX, flapTopY + 1, dT, max(1, flapH - 2), 1, color);
            if (m & 0x20) tft->fillRoundRect(x, flapTopY + 1, dT, max(1, flapH - 2), 1, color);
            if (m & 0x40) tft->fillRoundRect(x + 2, midY - max(1, (dT / 2) * hScale / 100), dW - 4, max(1, (dT / 2) * hScale / 100), 1, color);
        }
    }

    if (doBot) {
        if (hScale == 100) {
            if (m & 0x40) tft->fillRoundRect(x + 2, midY, dW - 4, dT / 2, 1, color);
            if (m & 0x04) tft->fillRoundRect(rightX, midY, dT, halfH - 2, r, color);
            if (m & 0x10) tft->fillRoundRect(x, midY, dT, halfH - 2, r, color);
            if (m & 0x08) tft->fillRoundRect(x + 2, botBarY, dW - 4, dT, r, color);
        } else {
            int flapH = halfH * hScale / 100;
            int scaledT = max(1, dT * hScale / 100);
            if (m & 0x40) tft->fillRoundRect(x + 2, midY, dW - 4, max(1, (dT / 2) * hScale / 100), 1, color);
            if (m & 0x04) tft->fillRoundRect(rightX, midY + 1, dT, max(1, flapH - 2), 1, color);
            if (m & 0x10) tft->fillRoundRect(x, midY + 1, dT, max(1, flapH - 2), 1, color);
            if (m & 0x08) tft->fillRoundRect(x + 2, midY + flapH - scaledT, dW - 4, scaledT, 1, color);
        }
    }
}

static void renderFlipCard(TFT_eSPI* tft, int cardX, int cardY, int cardW, int cardH,
                           const char* oldDigits, const char* newDigits, float progress,
                           int dW, int dH, int dT, int gap) {
    if (!tft) return;
    int midY = cardY + (cardH / 2);
    int totalW = 2 * dW + gap;
    int d1X = cardX + (cardW - totalW) / 2;
    int d2X = d1X + dW + gap;
    int dY = cardY + (cardH - dH) / 2;

    int o1_old = (oldDigits[0] == '1' && oldDigits[1] != '1') ? 4 : (oldDigits[0] != '1' && oldDigits[1] == '1' ? -4 : 0);
    int o2_old = (oldDigits[1] == '1' && oldDigits[0] != '1') ? -4 : (oldDigits[1] != '1' && oldDigits[0] == '1' ? 4 : 0);
    int o1_new = (newDigits[0] == '1' && newDigits[1] != '1') ? 4 : (newDigits[0] != '1' && newDigits[1] == '1' ? -4 : 0);
    int o2_new = (newDigits[1] == '1' && newDigits[0] != '1') ? -4 : (newDigits[1] != '1' && newDigits[0] == '1' ? 4 : 0);

    int clipW = (cardW < 100) ? 4 : 5;
    int clipH = (cardW < 100) ? 8 : 10;
    int clipR = 2;

    // Static display (progress == 1.0f)
    if (progress >= 1.0f) {
        tft->fillRoundRect(cardX, cardY, cardW, cardH, 12, COLOR_FLIP_CARD);
        tft->drawRoundRect(cardX, cardY, cardW, cardH, 12, COLOR_FLIP_BORDER);

        drawFlipCardHalfSegments(tft, d1X + o1_new, dY, newDigits[0], dW, dH, dT, midY, true, true);
        drawFlipCardHalfSegments(tft, d2X + o2_new, dY, newDigits[1], dW, dH, dT, midY, true, true);

        // Crease and hinge clips
        tft->fillRect(cardX + 2, midY - 1, cardW - 4, 3, COLOR_FLIP_SPLIT);
        tft->fillRoundRect(cardX, midY - (clipH / 2), clipW, clipH, clipR, COLOR_FLIP_CLIP);
        tft->fillRoundRect(cardX + cardW - clipW, midY - (clipH / 2), clipW, clipH, clipR, COLOR_FLIP_CLIP);
        return;
    }

    // 3D Split-Flap Animation
    if (progress < 0.5f) {
        // Phase 1: Upper flap folds down towards middle
        float k = cosf(progress * 3.14159f);
        int flapH = max(2, (int)((cardH / 2 - 2) * k));
        int flapScale = (int)(k * 100);

        // 1. Full card face
        tft->fillRoundRect(cardX, cardY, cardW, cardH, 12, COLOR_FLIP_CARD);

        // 2. Static upper half background (revealing NEW upper digit)
        drawFlipCardHalfSegments(tft, d1X + o1_new, dY, newDigits[0], dW, dH, dT, midY, true, false);
        drawFlipCardHalfSegments(tft, d2X + o2_new, dY, newDigits[1], dW, dH, dT, midY, true, false);

        // 3. Static lower half background (showing OLD lower digit)
        drawFlipCardHalfSegments(tft, d1X + o1_old, dY, oldDigits[0], dW, dH, dT, midY, false, true);
        drawFlipCardHalfSegments(tft, d2X + o2_old, dY, oldDigits[1], dW, dH, dT, midY, false, true);

        // 4. Falling flap (folding down from midY - flapH to midY)
        tft->fillRect(cardX + 2, midY - flapH, cardW - 4, flapH, 0x18C3);
        tft->drawRect(cardX + 2, midY - flapH, cardW - 4, flapH, COLOR_FLIP_BORDER);
        if (flapH > 8) {
            drawFlipCardHalfSegments(tft, d1X + o1_old, dY, oldDigits[0], dW, dH, dT, midY, true, false, flapScale, 0xCE79);
            drawFlipCardHalfSegments(tft, d2X + o2_old, dY, oldDigits[1], dW, dH, dT, midY, true, false, flapScale, 0xCE79);
        }
    } else {
        // Phase 2: Lower flap unfolds downward from middle
        float k = sinf((progress - 0.5f) * 3.14159f);
        int flapH = max(2, (int)((cardH / 2 - 2) * k));
        int flapScale = (int)(k * 100);

        // 1. Full card face
        tft->fillRoundRect(cardX, cardY, cardW, cardH, 12, COLOR_FLIP_CARD);

        // 2. Static upper half (NEW upper digit)
        drawFlipCardHalfSegments(tft, d1X + o1_new, dY, newDigits[0], dW, dH, dT, midY, true, false);
        drawFlipCardHalfSegments(tft, d2X + o2_new, dY, newDigits[1], dW, dH, dT, midY, true, false);

        // 3. Static lower half background (OLD lower digit behind flap)
        drawFlipCardHalfSegments(tft, d1X + o1_old, dY, oldDigits[0], dW, dH, dT, midY, false, true);
        drawFlipCardHalfSegments(tft, d2X + o2_old, dY, oldDigits[1], dW, dH, dT, midY, false, true);

        // 4. Unfolding flap (falling open from midY to midY + flapH)
        tft->fillRect(cardX + 2, midY, cardW - 4, flapH, COLOR_FLIP_CARD);
        tft->drawRect(cardX + 2, midY, cardW - 4, flapH, COLOR_FLIP_BORDER);
        if (flapH > 8) {
            drawFlipCardHalfSegments(tft, d1X + o1_new, dY, newDigits[0], dW, dH, dT, midY, false, true, flapScale, COLOR_FLIP_DIGIT_WHITE);
            drawFlipCardHalfSegments(tft, d2X + o2_new, dY, newDigits[1], dW, dH, dT, midY, false, true, flapScale, COLOR_FLIP_DIGIT_WHITE);
        }
    }

    // Outer card border, crease and hinge clips
    tft->drawRoundRect(cardX, cardY, cardW, cardH, 12, COLOR_FLIP_BORDER);
    tft->fillRect(cardX + 2, midY - 1, cardW - 4, 3, COLOR_FLIP_SPLIT);
    tft->fillRoundRect(cardX, midY - (clipH / 2), clipW, clipH, clipR, COLOR_FLIP_CLIP);
    tft->fillRoundRect(cardX + cardW - clipW, midY - (clipH / 2), clipW, clipH, clipR, COLOR_FLIP_CLIP);
}

// =============================================================================
// HELPER: Compact Split-Flap Typography String Renderer (Theme 02)
// Matches the bold geometric split-flap font of the hours & minutes cards
// Supports: '0'-'9', 'C', 'N', 'T', '/', ',', '.', '-', '+', '°', ' '
// =============================================================================
static int getFlipCharWidth(char ch, int dW, int dT) {
    if (ch == ' ') return 6;
    if (ch == ',') return 4;
    if (ch == '.') return dT;
    if (ch == '/') return 7;
    if ((uint8_t)ch == 0xB0 || ch == '\'') return 6; // degree symbol
    if (ch == '-') return dW - 2;
    if (ch == '1') return (dW - dT + 2); // 8px for dW=13, dT=3
    if (ch == 'N') return dW + 1;        // 14px for dW=13
    return dW;                           // 13px
}

static int measureFlipString(const char* str, int dW = 13, int dT = 3, int gap = 3) {
    if (!str) return 0;
    int totalW = 0;
    while (*str) {
        if ((uint8_t)*str == 0xC2 && (uint8_t)*(str + 1) == 0xB0) {
            totalW += getFlipCharWidth((char)0xB0, dW, dT) + gap;
            str += 2;
            continue;
        }
        totalW += getFlipCharWidth(*str, dW, dT) + gap;
        str++;
    }
    return (totalW > gap) ? (totalW - gap) : totalW;
}

static int drawFlipChar(TFT_eSPI* tft, int curX, int y, char ch, int dW, int dH, int dT, int r, uint16_t color) {
    if (!tft) return 0;
    int midY = y + (dH / 2);
    int halfH = dH / 2;
    int botY = y + dH - dT;
    int rx = curX + dW - dT;

    if (ch == ' ') {
        return 6;
    }
    if (ch == ',') {
        tft->fillRect(curX, y + dH - 5, 3, 3, color);
        tft->fillTriangle(curX, y + dH - 3, curX + 2, y + dH - 3, curX, y + dH, color);
        return 4;
    }
    if (ch == '.') {
        tft->fillRect(curX, botY, dT, dT, color);
        return dT;
    }
    if (ch == '-') {
        tft->fillRoundRect(curX, midY - dT / 2, dW - 2, dT, r, color);
        return dW - 2;
    }
    if (ch == '+') {
        tft->fillRoundRect(curX, midY - dT / 2, dW, dT, r, color);
        tft->fillRoundRect(curX + (dW - dT) / 2, y + 2, dT, dH - 4, r, color);
        return dW;
    }
    if (ch == '/') {
        int w = 7;
        for (int row = 0; row < dH; row++) {
            int cx = curX + (dH - 1 - row) * (w - 2) / (dH - 1);
            tft->drawFastHLine(cx, y + row, 2, color);
        }
        return w;
    }
    if ((uint8_t)ch == 0xB0 || ch == '\'') { // Degree symbol
        int w = 6;
        tft->drawCircle(curX + 2, y + 2, 2, color);
        return w;
    }
    if (ch == '1') {
        int w = 8;
        int px = curX + 4;
        tft->fillRoundRect(px, y, dT, dH, r, color);
        tft->fillTriangle(px, y + 1, curX, y + 5, px, y + 6, color);
        return w;
    }
    if (ch == 'T') {
        tft->fillRoundRect(curX, y, dW, dT, r, color);
        int cx = curX + (dW - dT) / 2;
        tft->fillRoundRect(cx, y + dT, dT, dH - dT, r, color);
        return dW;
    }
    if (ch == 'N') {
        int w = dW + 1;
        tft->fillRoundRect(curX, y, dT, dH, r, color);
        tft->fillRoundRect(curX + w - dT, y, dT, dH, r, color);
        for (int row = 0; row < dH; row++) {
            int cx = curX + (row * (w - dT) / dH);
            tft->drawFastHLine(cx, y + row, 2, color);
        }
        return w;
    }

    // Digits '0'-'9' and 'C'
    static const uint8_t segs[11] = {
        0b00111111, // '0'
        0b00000110, // '1'
        0b01011011, // '2'
        0b01001111, // '3'
        0b01100110, // '4'
        0b01101101, // '5'
        0b01111101, // '6'
        0b00000111, // '7'
        0b01111111, // '8'
        0b01101111, // '9'
        0b00111001  // 'C'
    };
    uint8_t m = 0;
    if (ch >= '0' && ch <= '9') {
        m = segs[ch - '0'];
    } else if (ch == 'C') {
        m = segs[10];
    } else {
        // Fallback for unexpected characters
        tft->drawChar(ch, curX, y + 3, 2);
        return dW;
    }

    if (m & 0x01) tft->fillRoundRect(curX, y, dW, dT, r, color);
    if (m & 0x02) tft->fillRoundRect(rx, y, dT, halfH + 1, r, color);
    if (m & 0x20) tft->fillRoundRect(curX, y, dT, halfH + 1, r, color);
    if (m & 0x40) tft->fillRoundRect(curX, midY - dT / 2, dW, dT, r, color);
    if (m & 0x04) tft->fillRoundRect(rx, midY, dT, halfH + 1, r, color);
    if (m & 0x10) tft->fillRoundRect(curX, midY, dT, halfH + 1, r, color);
    if (m & 0x08) tft->fillRoundRect(curX, botY, dW, dT, r, color);
    return dW;
}

static void drawFlipString(TFT_eSPI* tft, int startX, int y, const char* str, uint16_t color, bool center = false) {
    if (!tft || !str) return;
    const int dW = 13, dH = 22, dT = 3, r = 1, gap = 3;
    if (center) {
        int totalW = measureFlipString(str, dW, dT, gap);
        startX -= (totalW / 2);
    }
    int curX = startX;
    while (*str) {
        if ((uint8_t)*str == 0xC2 && (uint8_t)*(str + 1) == 0xB0) {
            int w = drawFlipChar(tft, curX, y, (char)0xB0, dW, dH, dT, r, color);
            curX += w + gap;
            str += 2;
            continue;
        }
        int w = drawFlipChar(tft, curX, y, *str, dW, dH, dT, r, color);
        curX += w + gap;
        str++;
    }
}

void ClockUI::renderFlipRetro(bool force) {
    bool secChanged  = (_dt.seconds != _lastRenderedSecond);
    bool minChanged  = (_dt.minutes != _lastRenderedMinute);
    bool hourChanged = (_dt.hours   != _lastRenderedHour);

    const int cardW = 156, cardH = 208, cardY = 32;
    const int card1X = 30;   // Hours Card
    const int card2X = 196;  // Minutes Card
    const int colRX  = 362;  // Right column X
    const int colRW  = 84;   // Right column Width
    const int subH   = 98;   // Right sub-cards Height
    const int secBoxY = cardY + subH + 12;

    if (force) {
        _tft->fillScreen(COLOR_FLIP_BG);

        // Static Right Weather Sub-Card
        _tft->fillRoundRect(colRX, cardY, colRW, subH, 12, COLOR_FLIP_CARD);
        _tft->drawRoundRect(colRX, cardY, colRW, subH, 12, COLOR_FLIP_BORDER);
        bool isDay = (_dt.hours >= 6 && _dt.hours < 18);
        drawClassicFlipWeatherIcon(_tft, colRX + (colRW / 2), cardY + (subH / 2), _weather.weatherCode, isDay);

        _flipHour.animating = false;
        _flipMin.animating  = false;
        _flipSec.animating  = false;
    }

    // Trigger Seconds Flip Animation (every second!)
    if (secChanged && !force && _lastRenderedSecond >= 0) {
        _flipSec.animating   = true;
        _flipSec.startMillis = millis();
        _flipSec.duration    = 220; // 220ms snappy flip
        _flipSec.oldVal      = _lastRenderedSecond;
        _flipSec.newVal      = _dt.seconds;
    }

    // Trigger Minutes Flip Animation
    if (minChanged && !force && _lastRenderedMinute >= 0) {
        _flipMin.animating   = true;
        _flipMin.startMillis = millis();
        _flipMin.duration    = 350; // 350ms flip
        _flipMin.oldVal      = _lastRenderedMinute;
        _flipMin.newVal      = _dt.minutes;
    }

    // Trigger Hours Flip Animation
    if (hourChanged && !force && _lastRenderedHour >= 0) {
        _flipHour.animating   = true;
        _flipHour.startMillis = millis();
        _flipHour.duration    = 400; // 400ms flip
        _flipHour.oldVal      = _lastRenderedHour;
        _flipHour.newVal      = _dt.hours;
    }

    // Progress calculations & final settling frame guarantees
    bool sNeedsRender = force || secChanged;
    float sProgress = 1.0f;
    if (_flipSec.animating) {
        sNeedsRender = true;
        unsigned long elapsed = millis() - _flipSec.startMillis;
        if (elapsed >= _flipSec.duration) {
            _flipSec.animating = false;
            sProgress = 1.0f;
        } else {
            sProgress = (float)elapsed / (float)_flipSec.duration;
        }
    }

    bool mNeedsRender = force || minChanged;
    float mProgress = 1.0f;
    if (_flipMin.animating) {
        mNeedsRender = true;
        unsigned long elapsed = millis() - _flipMin.startMillis;
        if (elapsed >= _flipMin.duration) {
            _flipMin.animating = false;
            mProgress = 1.0f;
        } else {
            mProgress = (float)elapsed / (float)_flipMin.duration;
        }
    }

    bool hNeedsRender = force || hourChanged;
    float hProgress = 1.0f;
    if (_flipHour.animating) {
        hNeedsRender = true;
        unsigned long elapsed = millis() - _flipHour.startMillis;
        if (elapsed >= _flipHour.duration) {
            _flipHour.animating = false;
            hProgress = 1.0f;
        } else {
            hProgress = (float)elapsed / (float)_flipHour.duration;
        }
    }

    // Render Hours Card
    if (hNeedsRender) {
        char oldH[4], newH[4];
        snprintf(oldH, sizeof(oldH), "%02d", (_flipHour.oldVal >= 0) ? _flipHour.oldVal : _dt.hours);
        snprintf(newH, sizeof(newH), "%02d", _dt.hours);
        renderFlipCard(_tft, card1X, cardY, cardW, cardH, oldH, newH, hProgress, 48, 136, 16, 14);
    }

    // Render Minutes Card
    if (mNeedsRender) {
        char oldM[4], newM[4];
        snprintf(oldM, sizeof(oldM), "%02d", (_flipMin.oldVal >= 0) ? _flipMin.oldVal : _dt.minutes);
        snprintf(newM, sizeof(newM), "%02d", _dt.minutes);
        renderFlipCard(_tft, card2X, cardY, cardW, cardH, oldM, newM, mProgress, 48, 136, 16, 14);
    }

    // Render Seconds Card
    if (sNeedsRender) {
        char oldS[4], newS[4];
        snprintf(oldS, sizeof(oldS), "%02d", (_flipSec.oldVal >= 0) ? _flipSec.oldVal : _dt.seconds);
        snprintf(newS, sizeof(newS), "%02d", _dt.seconds);
        renderFlipCard(_tft, colRX, secBoxY, colRW, subH, oldS, newS, sProgress, 24, 64, 8, 8);
    }

    // Weather Sub-Card & Bottom Date and Temperature
    if (force || minChanged) {
        _tft->fillRoundRect(colRX, cardY, colRW, subH, 12, COLOR_FLIP_CARD);
        _tft->drawRoundRect(colRX, cardY, colRW, subH, 12, COLOR_FLIP_BORDER);
        bool isDay = (_dt.hours >= 6 && _dt.hours < 18);
        drawClassicFlipWeatherIcon(_tft, colRX + (colRW / 2), cardY + (subH / 2), _weather.weatherCode, isDay);

        static const char* const dowShortVi[] = {
            "CN", "T2", "T3", "T4", "T5", "T6", "T7"
        };
        char dateBuf[32];
        snprintf(dateBuf, sizeof(dateBuf), "%s, %02d/%02d/%04d",
                 dowShortVi[_dt.dayOfWeek % 7], _dt.day, _dt.month, _dt.year);

        _tft->fillRect(20, 260, 340, 36, COLOR_FLIP_BG);
        drawFlipString(_tft, 191, 267, dateBuf, COLOR_FLIP_SUBTEXT, true);

        _tft->fillRect(colRX - 6, 260, colRW + 12, 36, COLOR_FLIP_BG);
        char tempBuf[16];
        snprintf(tempBuf, sizeof(tempBuf), "%.0f°C", _weather.tempC);
        int tCenterX = colRX + (colRW / 2);
        drawFlipString(_tft, tCenterX, 267, tempBuf, COLOR_FLIP_SUBTEXT, true);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}


// =============================================================================
// HELPER: Theme 06 Modern Thin Vector Digit Renderer
// =============================================================================
static void drawModernThickLine(TFT_eSPI* tft, int x0, int y0, int x1, int y1, int thick, uint16_t color) {
    if (!tft) return;
    int half = thick / 2;
    if (abs(y1 - y0) >= abs(x1 - x0)) {
        for (int i = -half; i <= half; i++) {
            tft->drawLine(x0 + i, y0, x1 + i, y1, color);
        }
    } else {
        for (int i = -half; i <= half; i++) {
            tft->drawLine(x0, y0 + i, x1, y1 + i, color);
        }
    }
}

static void drawModernThinDigit(TFT_eSPI* tft, int x, int y, char digit,
                                int w, int h, int thick, uint16_t color, uint16_t bg) {
    if (!tft) return;
    int r = thick / 2;
    int r_box = 18;
    int midY = y + (h / 2) - (thick / 2);
    int botY = y + h - thick;
    int rightX = x + w - thick;
    int halfH = h / 2;

    switch (digit) {
        case '0':
            tft->fillRoundRect(x, y, w, h, r_box, color);
            tft->fillRoundRect(x + thick, y + thick, w - 2 * thick, h - 2 * thick, r_box - r, bg);
            break;

        case '1': {
            int flagW = 22;
            tft->fillRoundRect(rightX, y, thick, h, r, color);
            tft->fillRoundRect(rightX - flagW, y, flagW + thick, thick, r, color);
            break;
        }

        case '2': {
            tft->fillRoundRect(x, y, w, halfH, r_box, color);
            tft->fillRoundRect(x + thick, y + thick, w - 2 * thick, halfH, r_box - r, bg);
            tft->fillRect(x, y + halfH - thick, thick, thick + 2, bg);
            drawModernThickLine(tft, rightX, y + halfH - 8, x + r, botY + r, thick, color);
            tft->fillRoundRect(x, botY, w, thick, r, color);
            break;
        }

        case '3':
            tft->fillRoundRect(x, y, w, thick, r, color);
            tft->fillRoundRect(rightX, y, thick, h, r, color);
            tft->fillRoundRect(x + 16, midY, w - 16, thick, r, color);
            tft->fillRoundRect(x, botY, w, thick, r, color);
            break;

        case '4': {
            int stemX = x + (w * 68) / 100;
            drawModernThickLine(tft, stemX + r, y + r, x + r, midY + r, thick, color);
            tft->fillRoundRect(x, midY, w, thick, r, color);
            tft->fillRoundRect(stemX, y, thick, h, r, color);
            break;
        }

        case '5':
            tft->fillRoundRect(x, y, w, thick, r, color);
            tft->fillRoundRect(x, y, thick, halfH + 2, r, color);
            tft->fillRoundRect(x, midY, w, thick, r, color);
            tft->fillRoundRect(rightX, midY, thick, halfH + 4, r, color);
            tft->fillRoundRect(x, botY, w, thick, r, color);
            break;

        case '6': {
            int loopH = h - (midY - y);
            tft->fillRoundRect(x, midY, w, loopH, r_box, color);
            tft->fillRoundRect(x + thick, midY + thick, w - 2 * thick, loopH - 2 * thick, r_box - r, bg);
            tft->fillRoundRect(x, y, thick, halfH + 2, r, color);
            tft->fillRoundRect(x, y, w - 14, thick, r, color);
            break;
        }

        case '7':
            tft->fillRoundRect(x, y, w, thick, r, color);
            drawModernThickLine(tft, rightX + r, y + r, x + (w * 35) / 100, botY + r, thick, color);
            break;

        case '8': {
            int loop1H = halfH + 3;
            tft->fillRoundRect(x, y, w, loop1H, r_box, color);
            tft->fillRoundRect(x + thick, y + thick, w - 2 * thick, loop1H - 2 * thick, r_box - r, bg);
            int loop2H = h - (midY - y);
            tft->fillRoundRect(x, midY, w, loop2H, r_box, color);
            tft->fillRoundRect(x + thick, midY + thick, w - 2 * thick, loop2H - 2 * thick, r_box - r, bg);
            break;
        }

        case '9': {
            int loop1H = halfH + 4;
            tft->fillRoundRect(x, y, w, loop1H, r_box, color);
            tft->fillRoundRect(x + thick, y + thick, w - 2 * thick, loop1H - 2 * thick, r_box - r, bg);
            tft->fillRoundRect(rightX, midY, thick, halfH + 4, r, color);
            tft->fillRoundRect(x + 14, botY, w - 14, thick, r, color);
            break;
        }

        default:
            break;
    }
}

// =============================================================================
// 2. THEME 06: Minimalist Modern (#06)
// Faithful recreation of CYD Desk Clock mockup #06:
// - Pure pitch black background
// - Large crisp digital time '10:42' in 24-hour format centered horizontally
// - Beneath time: '28°C' centered
// - Bottom-right: sleek light silver/grey moon/weather dot
// =============================================================================
void ClockUI::renderBraunClassic(bool force) {
    bool secChanged  = (_dt.seconds != _lastRenderedSecond);
    bool minChanged  = (_dt.minutes != _lastRenderedMinute);
    bool hourChanged = (_dt.hours   != _lastRenderedHour);

    const int timeY = 46;
    const int digitW = 63, digitH = 146, thick = 9, gap = 20;
    const int colonW = 36;

    // Total width: 4 digits + 2 intra-gaps + colon = 63*4 + 20*2 + 36 = 328 px
    // Centered start X on 480px width screen: (480 - 328) / 2 = 76 px
    const int startX = 76;

    if (force) {
        _tft->fillScreen(COLOR_MODERN_BG);

        // Sleek light silver/grey weather/moon dot at bottom right matching mockup #06
        _tft->fillCircle(415, 270, 9, COLOR_MODERN_MOON);
    }

    // ── Big Digital Time (HH:MM) ─────────────────────────────────────────────
    if (force || minChanged || hourChanged) {
        char hBuf[4], mBuf[4];
        snprintf(hBuf, sizeof(hBuf), "%02d", _dt.hours);
        snprintf(mBuf, sizeof(mBuf), "%02d", _dt.minutes);

        // Clear time area
        _tft->fillRect(startX - 6, timeY - 4, 340, digitH + 8, COLOR_MODERN_BG);

        // Hour digit 1
        drawModernThinDigit(_tft, startX, timeY, hBuf[0], digitW, digitH, thick, COLOR_MODERN_DIGIT, COLOR_MODERN_BG);
        // Hour digit 2
        drawModernThinDigit(_tft, startX + digitW + gap, timeY, hBuf[1], digitW, digitH, thick, COLOR_MODERN_DIGIT, COLOR_MODERN_BG);

        // Minute digit 1
        int min1X = startX + (digitW * 2) + gap + colonW;
        drawModernThinDigit(_tft, min1X, timeY, mBuf[0], digitW, digitH, thick, COLOR_MODERN_DIGIT, COLOR_MODERN_BG);
        // Minute digit 2
        drawModernThinDigit(_tft, min1X + digitW + gap, timeY, mBuf[1], digitW, digitH, thick, COLOR_MODERN_DIGIT, COLOR_MODERN_BG);
    }

    // ── Blinking Colon Dots ──────────────────────────────────────────────────
    if (force || secChanged) {
        int colonX = startX + (digitW * 2) + gap + (colonW / 2); // 76 + 126 + 20 + 18 = 240
        uint16_t cColor = _colonVisible ? COLOR_MODERN_COLON : COLOR_MODERN_BG;
        _tft->fillCircle(colonX, timeY + 46, 5, cColor);
        _tft->fillCircle(colonX, timeY + 100, 5, cColor);
    }

    // ── Temperature (28°C) Centered Directly Under Time ──────────────────────
    if (force || minChanged) {
        _tft->fillRect(140, 204, 200, 36, COLOR_MODERN_BG);

        char tempBuf[12];
        snprintf(tempBuf, sizeof(tempBuf), "%.0f", _weather.tempC);

        int tW = _tft->textWidth(tempBuf, 4);
        int totalW = tW + 30;
        int numStartX = 240 - (totalW / 2);

        _tft->setTextColor(COLOR_MODERN_TEMP, COLOR_MODERN_BG);
        _tft->drawString(tempBuf, numStartX, 210, 4);

        int degX = numStartX + tW + 5;
        _tft->drawCircle(degX, 214, 3, COLOR_MODERN_TEMP);
        _tft->drawString("C", degX + 7, 210, 4);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}

// =============================================================================
// 3. THEME 08: Anime / Manga Analog (#08)
// Faithful recreation of CYD Desk Clock mockup #08:
// - Warm cream background (#FEFAF0 / 0xFEF7)
// - Open analog clock face on left-center with playful puffy manga numerals 1..12
// - Cute chibi anime girl illustration with toast at bottom-left
// - Cute chibi anime boy illustration in framed photo at top-right
// - Smooth 60 FPS flicker-free analog hands (hour, minute, red second needle)
// - Auxiliary date & weather temperature in bottom-right corner
// =============================================================================
void ClockUI::renderSwissRailway(bool force) {
    bool secChanged  = (_dt.seconds != _lastRenderedSecond);
    bool minChanged  = (_dt.minutes != _lastRenderedMinute);

    // Exact clock center matching reference mockup #08
    const int cx = 244;
    const int cy = 152;
    const int sweepRadius = 78;

    // ── Full Screen Setup on Force: Unpack 16-color High-Res Background ──────
    if (force) {
        // Draw the authentic 480x320 anime background (cream, girl, boy, 12 manga numbers)
        uint16_t scanline[480];
        for (int y = 0; y < 320; y++) {
            int rowOffset = y * 240;
            for (int x = 0; x < 480; x += 2) {
                uint8_t byteVal = pgm_read_byte(&anime_bg_data[rowOffset + (x >> 1)]);
                scanline[x]     = pgm_read_word(&anime_palette[(byteVal >> 4) & 0x0F]);
                scanline[x + 1] = pgm_read_word(&anime_palette[byteVal & 0x0F]);
            }
            _tft->pushImage(0, y, 480, 1, scanline);
        }

        // Header indicator
        _tft->setTextColor(0xBD73, COLOR_ANIME_CREAM);
        _tft->setTextFont(1);
        ;
    }

    // ── Analog Hands Rendering (60 FPS smooth & flicker-free) ────────────────
    if (force || secChanged) {
        // Clear only the hand-swept area in center (numbers and chibi art are outside sweepRadius)
        _tft->fillCircle(cx, cy, sweepRadius, COLOR_ANIME_CREAM);

        // 1. Hour Hand (Warm Terracotta, tapered, rounded tip, length=46, width=8)
        float hourAngle = (_dt.hours % 12 + _dt.minutes / 60.0f) * 30.0f;
        drawHand(cx, cy, hourAngle, 46, 8, COLOR_ANIME_HAND_DARK);

        // 2. Minute Hand (Warm Terracotta, tapered, rounded tip, length=72, width=6)
        float minAngle = (_dt.minutes + _dt.seconds / 60.0f) * 6.0f;
        drawHand(cx, cy, minAngle, 72, 6, COLOR_ANIME_HAND_DARK);

        // 3. Second Hand (Slender Coral/Red needle with 14px tail and ring hub)
        float secAngle = _dt.seconds * 6.0f;
        float secRad = (secAngle - 90.0f) * 0.0174532925f;

        int tailX = cx - (int)(cos(secRad) * 14);
        int tailY = cy - (int)(sin(secRad) * 14);
        int tipX  = cx + (int)(cos(secRad) * 76);
        int tipY  = cy + (int)(sin(secRad) * 76);

        _tft->drawLine(tailX, tailY, tipX, tipY, COLOR_ANIME_SEC_RED);
        _tft->drawLine(tailX + 1, tailY, tipX + 1, tipY, COLOR_ANIME_SEC_RED);

        // Central hub ring
        _tft->fillCircle(cx, cy, 6, COLOR_ANIME_SEC_RED);
        _tft->fillCircle(cx, cy, 2, COLOR_ANIME_CREAM);
    }

    // ── Bottom-Right Corner: Date & Weather Temperature ──────────────────────
    if (force || minChanged) {
        _tft->fillRect(360, 260, 115, 52, COLOR_ANIME_CREAM);

        // Date (e.g. 'T2, 29/11')
        static const char* const dayShort[] = {"CN", "T2", "T3", "T4", "T5", "T6", "T7"};
        char dateBuf[20];
        snprintf(dateBuf, sizeof(dateBuf), "%s, %02d/%02d",
                 dayShort[_dt.dayOfWeek % 7], _dt.day, _dt.month);

        _tft->setTextColor(COLOR_ANIME_TEXT, COLOR_ANIME_CREAM);
        _tft->setTextFont(2);
        _tft->drawRightString(dateBuf, 465, 266, 2);

        // Temperature (e.g. '28°C')
        char tempBuf[12];
        snprintf(tempBuf, sizeof(tempBuf), "%.0f", _weather.tempC);
        _tft->setTextFont(2);
        _tft->drawRightString(tempBuf, 448, 288, 2);

        _tft->drawCircle(453, 290, 2, COLOR_ANIME_TEXT);
        _tft->drawString("C", 458, 288, 2);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}

// =============================================================================
// END of themes_a.cpp
// =============================================================================
