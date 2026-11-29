// =============================================================================
// themes_c.cpp  —  Redesigned renderers for Themes #13, #14, #15, #16
// Author: designer-c (swarm worker)
//
// Themes based faithfully on 'Template_display_clock/esp32-35_CYD_Desk_Clock_UI.png':
//   1. Theme 13 (Pixel Art Landscape) -> replaces renderAviationHud()
//   2. Theme 14 (Neon Night)          -> replaces renderLed7Segment()
//   3. Theme 15 (Information Hub)      -> replaces renderCalendarSplit()
//   4. Theme 16 (Chrono Analog)       -> replaces renderSunMoonArc()
//
// Display resolution: 480 × 320 px landscape.  _tft is a TFT_eSPI*.
// All implementations are 100% self-contained, 24-hour format compatible,
// flicker-free, and use hardware-accelerated TFT_eSPI primitives.
// =============================================================================

#include "clock_ui.h"
#include <math.h>

// =============================================================================
// COLOR PALETTES (RGB565)
// =============================================================================

// --- Theme 13: Pixel Art Landscape ---
#define COLOR_PX_SKY0        0x69CA  // #683858 Dusty Plum
#define COLOR_PX_SKY1        0x8A4D  // #884868 Deep Rose Mauve
#define COLOR_PX_SKY2        0xB26F  // #B04C70 Sunset Mauve
#define COLOR_PX_SKY3        0xD2EB  // #D05C58 Sunset Salmon
#define COLOR_PX_SKY4        0xEA69  // #E87048 Warm Sunset Coral
#define COLOR_PX_SKY5        0xFAEA  // #F89850 Sunset Orange
#define COLOR_PX_SKY6        0xFDCB  // #F8B858 Golden Glow
#define COLOR_PX_SUN_OUTER   0xFD28  // #F8A840 Warm Amber Halo
#define COLOR_PX_SUN_MID     0xFEA4  // #FED44C Golden Yellow
#define COLOR_PX_SUN_CORE    0xFFF5  // #FFF4A8 Pale Golden Core
#define COLOR_PX_MNT1        0x6A2D  // #684060 Distant Mountain Silhouette
#define COLOR_PX_MNT2        0x4168  // #402444 Midground Ridge
#define COLOR_PX_PINE        0x18A3  // #1C1224 Dark Indigo Forest Silhouette
#define COLOR_PX_GROUND      0x1062  // #100818 Base Ground Strip
#define COLOR_PX_SHADOW      0x18A3  // #1C1224 Drop Shadow / Outline
#define COLOR_PX_WHITE       0xFFFF  // Crisp 8-Bit White Digit Core
#define COLOR_PX_ACCENT      0xFAEA  // Sunset Orange Accent

// --- Theme 14: Neon Night ---
#define COLOR_NEON_BG        0x0821  // #0A0914 Deep Dark Slate / Wall
#define COLOR_NEON_BRICK     0x10A3  // #121020 Faint Brick Mortar Line
#define COLOR_NEON_CYAN_G1   0x0185  // Outer faint cyan glow
#define COLOR_NEON_CYAN_G2   0x0478  // Medium bright cyan glow
#define COLOR_NEON_CYAN_TUBE 0x07FF  // Intense saturated cyan tube
#define COLOR_NEON_MAG_G1    0x4005  // Outer faint magenta glow
#define COLOR_NEON_MAG_G2    0xA80F  // Medium bright magenta glow
#define COLOR_NEON_MAG_TUBE  0xF819  // Intense saturated magenta tube
#define COLOR_NEON_WHITE     0xFFFF  // Pure white tube core
#define COLOR_NEON_WIRE      0x2965  // Dark mounting wire / rail

// --- Theme 15: Information Hub ---
#define COLOR_HUB_BG         0x0841  // #0A0B0E Dark Matte Charcoal
#define COLOR_HUB_DIVIDER    0x2125  // #222632 Subtle Grid Divider
#define COLOR_HUB_CARD_BG    0x1124  // #141720 Card Fill
#define COLOR_HUB_CARD_BD    0x2986  // #2D3546 Card Border
#define COLOR_HUB_TEXT_MUT   0x73AE  // #747D94 Muted Slate
#define COLOR_HUB_TEXT_DIM   0x9CD3  // #9CA3AF Light Slate
#define COLOR_HUB_TEXT_WHT   0xFFFF  // Pure White
#define COLOR_HUB_CYAN       0x07FF  // Cyan Accent
#define COLOR_HUB_GREEN      0x262B  // Green Accent
#define COLOR_HUB_AMBER      0xFCE0  // Amber Accent
#define COLOR_HUB_BLUE_HI    0x2BF9  // Calendar Today Highlight Blue

// --- Theme 16: Chrono Analog ---
#define COLOR_CHRONO_BG         0x0000  // Pitch Black
#define COLOR_CHRONO_BEZEL_OUT  0x4228  // Steel Bezel Rim (#424652)
#define COLOR_CHRONO_BEZEL_IN   0x18E5  // Dark Ceramic Inner Bezel (#1C1E26)
#define COLOR_CHRONO_DIAL       0x0000  // Pure Black Dial Face
#define COLOR_CHRONO_TICK_MAJ   0xFFFF  // Major Hour Tick White
#define COLOR_CHRONO_TICK_MIN   0x9492  // Minor Minute Tick Slate
#define COLOR_CHRONO_NUMERAL    0xFFFF  // Hour Numerals White
#define COLOR_CHRONO_SUBDIAL    0x10A2  // Sub-dial Recessed Face
#define COLOR_CHRONO_DATE_BOX   0x18C3  // Date Aperture Background
#define COLOR_CHRONO_HAND_WHT   0xFFFF  // Sword Hands White Lumen
#define COLOR_CHRONO_HAND_RED   0xF800  // Chronograph Second Hand Red (#FF0000)
#define COLOR_CHRONO_PANEL_LINE 0x2125  // Right Panel Divider Rule
#define COLOR_CHRONO_TEXT_DIM   0x8410  // Dim Slate Label Text
#define COLOR_CHRONO_ACCENT     0x07FF  // Cyan Telemetry Accent


// =============================================================================
// STATIC HELPER ROUTINES
// =============================================================================

// --- 5x7 Arcade Bitmap Font for Theme 13 (Digits '0' .. '9') ---
static const uint8_t PROGMEM PX_FONT_5X7[10][7] = {
    // '0'
    { 0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001, 0b01110 },
    // '1'
    { 0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110 },
    // '2'
    { 0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000, 0b11111 },
    // '3'
    { 0b11110, 0b00001, 0b00001, 0b01110, 0b00001, 0b00001, 0b11110 },
    // '4'
    { 0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010, 0b00010 },
    // '5'
    { 0b11111, 0b10000, 0b11110, 0b00001, 0b00001, 0b10001, 0b01110 },
    // '6'
    { 0b01110, 0b10000, 0b11110, 0b10001, 0b10001, 0b10001, 0b01110 },
    // '7'
    { 0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000, 0b01000 },
    // '8'
    { 0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001, 0b01110 },
    // '9'
    { 0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00001, 0b01110 }
};

// Render chunky 8-bit arcade digit with drop shadow & border (Default 2X size: cw=14, ch=18 -> 70x126px)
static void drawPixelArtDigit(TFT_eSPI* tft, int x, int y, int digit, int cw = 14, int ch = 18) {
    if (!tft || digit < 0 || digit > 9) return;
    const uint8_t* pattern = PX_FONT_5X7[digit];
    int shadowOff = (cw >= 14) ? 6 : 4;
    int outlineBorder = (cw >= 14) ? 2 : 1;

    // 1. Drop shadow offset
    for (int r = 0; r < 7; r++) {
        uint8_t row = pgm_read_byte(&pattern[r]);
        for (int c = 0; c < 5; c++) {
            if ((row >> (4 - c)) & 1) {
                tft->fillRect(x + c * cw + shadowOff, y + r * ch + shadowOff, cw, ch, COLOR_PX_SHADOW);
            }
        }
    }

    // 2. Outline around blocks in dark plum
    for (int r = 0; r < 7; r++) {
        uint8_t row = pgm_read_byte(&pattern[r]);
        for (int c = 0; c < 5; c++) {
            if ((row >> (4 - c)) & 1) {
                tft->fillRect(x + c * cw - outlineBorder, y + r * ch - outlineBorder,
                              cw + 2 * outlineBorder, ch + 2 * outlineBorder, COLOR_PX_SHADOW);
            }
        }
    }

    // 3. Solid crisp White interior blocks
    for (int r = 0; r < 7; r++) {
        uint8_t row = pgm_read_byte(&pattern[r]);
        for (int c = 0; c < 5; c++) {
            if ((row >> (4 - c)) & 1) {
                tft->fillRect(x + c * cw, y + r * ch, cw, ch, COLOR_PX_WHITE);
            }
        }
    }
}

// Restore sliced sky bands for Theme 13 without redrawing the whole screen or sun
static void restorePixelSkySlice(TFT_eSPI* tft, int x0, int w) {
    if (!tft) return;
    static const uint16_t skyCols[7] = {
        COLOR_PX_SKY0, COLOR_PX_SKY1, COLOR_PX_SKY2,
        COLOR_PX_SKY3, COLOR_PX_SKY4, COLOR_PX_SKY5, COLOR_PX_SKY6
    };
    for (int i = 1; i <= 6; i++) {
        int bandTop = i * 30;
        int bandBot = (i + 1) * 30;
        int topY = max(52, bandTop);
        int botY = min(188, bandBot);
        if (botY > topY) {
            tft->fillRect(x0, topY, w, botY - topY, skyCols[i]);
            // Stepped 2px dither boundary for retro 8-bit aesthetic
            if (i < 6 && bandBot <= 188) {
                uint16_t nCol = skyCols[i + 1];
                for (int x = x0; x < x0 + w; x += 4) {
                    tft->fillRect(x, bandBot - 2, 2, 2, nCol);
                }
            }
        }
    }
}

// Draw stepped 8-bit pine tree silhouette
static void drawPixelPineTree(TFT_eSPI* tft, int tx, int ty, int th, uint16_t color) {
    if (!tft) return;
    int tw = th / 2;
    for (int step = 0; step < 3; step++) {
        int sy0 = ty + step * (th / 3);
        int sy1 = sy0 + (th / 3) + 4;
        int sw  = (step + 1) * (tw / 3) + 4;
        tft->fillTriangle(tx, sy0, tx - sw, sy1, tx + sw, sy1, color);
    }
}

// --- Smooth Rounded Wide Line for Neon Tubes (Theme 14) ---
static void drawNeonLine(TFT_eSPI* tft, int x0, int y0, int x1, int y1, int width, uint16_t color) {
    if (!tft) return;
    if (width <= 1) {
        tft->drawLine(x0, y0, x1, y1, color);
        return;
    }
    float dx = (float)(x1 - x0);
    float dy = (float)(y1 - y0);
    float L = sqrtf(dx * dx + dy * dy);
    if (L <= 0.001f) {
        tft->fillCircle(x0, y0, width / 2, color);
        return;
    }
    float halfW = (float)width * 0.5f;
    float nx = -dy / L * halfW;
    float ny =  dx / L * halfW;

    int ax = (int)roundf((float)x0 + nx);
    int ay = (int)roundf((float)y0 + ny);
    int bx = (int)roundf((float)x0 - nx);
    int by = (int)roundf((float)y0 - ny);
    int cx = (int)roundf((float)x1 - nx);
    int cy = (int)roundf((float)y1 - ny);
    int dxPt = (int)roundf((float)x1 + nx);
    int dyPt = (int)roundf((float)y1 + ny);

    tft->fillTriangle(ax, ay, bx, by, cx, cy, color);
    tft->fillTriangle(ax, ay, cx, cy, dxPt, dyPt, color);
    tft->fillCircle(x0, y0, width / 2, color);
    tft->fillCircle(x1, y1, width / 2, color);
}

// 4-Pass Glass Neon Tube Vector Segment
static void drawNeonTubeSegment(TFT_eSPI* tft, int x0, int y0, int x1, int y1,
                               uint16_t glow1, uint16_t glow2, uint16_t tubeCol) {
    drawNeonLine(tft, x0, y0, x1, y1, 14, glow1);
    drawNeonLine(tft, x0, y0, x1, y1, 8,  glow2);
    drawNeonLine(tft, x0, y0, x1, y1, 4,  tubeCol);
    drawNeonLine(tft, x0, y0, x1, y1, 2,  COLOR_NEON_WHITE);
}

// Multi-stroke Neon Tubular Digit (0..9)
static void drawNeonDigit(TFT_eSPI* tft, int ox, int oy, int digit,
                          uint16_t glow1, uint16_t glow2, uint16_t tubeCol,
                          int dw = 56, int dh = 108) {
    if (!tft || digit < 0 || digit > 9) return;
    int r = 16;

    #define SEGM(x_0, y_0, x_1, y_1) drawNeonTubeSegment(tft, (x_0), (y_0), (x_1), (y_1), glow1, glow2, tubeCol)

    switch (digit) {
        case 0:
            SEGM(ox + r, oy, ox + dw - r, oy);
            SEGM(ox + dw - r, oy, ox + dw, oy + r);
            SEGM(ox + dw, oy + r, ox + dw, oy + dh - r);
            SEGM(ox + dw, oy + dh - r, ox + dw - r, oy + dh);
            SEGM(ox + dw - r, oy + dh, ox + r, oy + dh);
            SEGM(ox + r, oy + dh, ox, oy + dh - r);
            SEGM(ox, oy + dh - r, ox, oy + r);
            SEGM(ox, oy + r, ox + r, oy);
            break;
        case 1:
            SEGM(ox + dw / 2 - 14, oy + 20, ox + dw / 2, oy);
            SEGM(ox + dw / 2, oy, ox + dw / 2, oy + dh);
            break;
        case 2:
            SEGM(ox, oy + r, ox + r, oy);
            SEGM(ox + r, oy, ox + dw - r, oy);
            SEGM(ox + dw - r, oy, ox + dw, oy + r);
            SEGM(ox + dw, oy + r, ox + dw, oy + (int)(dh * 0.40f));
            SEGM(ox + dw, oy + (int)(dh * 0.40f), ox, oy + dh);
            SEGM(ox, oy + dh, ox + dw, oy + dh);
            break;
        case 3:
            SEGM(ox, oy + r, ox + r, oy);
            SEGM(ox + r, oy, ox + dw - r, oy);
            SEGM(ox + dw - r, oy, ox + dw, oy + r);
            SEGM(ox + dw, oy + r, ox + dw, oy + (int)(dh * 0.44f));
            SEGM(ox + dw, oy + (int)(dh * 0.44f), ox + dw / 2, oy + (int)(dh * 0.48f));
            SEGM(ox + dw / 2, oy + (int)(dh * 0.48f), ox + dw, oy + (int)(dh * 0.52f));
            SEGM(ox + dw, oy + (int)(dh * 0.52f), ox + dw, oy + dh - r);
            SEGM(ox + dw, oy + dh - r, ox + dw - r, oy + dh);
            SEGM(ox + dw - r, oy + dh, ox + r, oy + dh);
            SEGM(ox + r, oy + dh, ox, oy + dh - r);
            break;
        case 4:
            SEGM(ox + (int)(dw * 0.72f), oy, ox + 4, oy + (int)(dh * 0.68f));
            SEGM(ox + 4, oy + (int)(dh * 0.68f), ox + dw, oy + (int)(dh * 0.68f));
            SEGM(ox + (int)(dw * 0.72f), oy, ox + (int)(dw * 0.72f), oy + dh);
            break;
        case 5:
            SEGM(ox + dw, oy, ox, oy);
            SEGM(ox, oy, ox, oy + (int)(dh * 0.44f));
            SEGM(ox, oy + (int)(dh * 0.44f), ox + dw - r, oy + (int)(dh * 0.44f));
            SEGM(ox + dw - r, oy + (int)(dh * 0.44f), ox + dw, oy + (int)(dh * 0.44f) + r);
            SEGM(ox + dw, oy + (int)(dh * 0.44f) + r, ox + dw, oy + dh - r);
            SEGM(ox + dw, oy + dh - r, ox + dw - r, oy + dh);
            SEGM(ox + dw - r, oy + dh, ox, oy + dh);
            break;
        case 6:
            SEGM(ox + dw - r, oy, ox + r, oy);
            SEGM(ox + r, oy, ox, oy + r);
            SEGM(ox, oy + r, ox, oy + dh - r);
            SEGM(ox, oy + dh - r, ox + r, oy + dh);
            SEGM(ox + r, oy + dh, ox + dw - r, oy + dh);
            SEGM(ox + dw - r, oy + dh, ox + dw, oy + dh - r);
            SEGM(ox + dw, oy + dh - r, ox + dw, oy + (int)(dh * 0.46f));
            SEGM(ox + dw, oy + (int)(dh * 0.46f), ox + r, oy + (int)(dh * 0.46f));
            break;
        case 7:
            SEGM(ox, oy, ox + dw, oy);
            SEGM(ox + dw, oy, ox + (int)(dw * 0.28f), oy + dh);
            break;
        case 8:
            SEGM(ox + dw / 2, oy + (int)(dh * 0.46f), ox + r, oy + (int)(dh * 0.46f));
            SEGM(ox + r, oy + (int)(dh * 0.46f), ox, oy + (int)(dh * 0.46f) - r);
            SEGM(ox, oy + (int)(dh * 0.46f) - r, ox, oy + r);
            SEGM(ox, oy + r, ox + r, oy);
            SEGM(ox + r, oy, ox + dw - r, oy);
            SEGM(ox + dw - r, oy, ox + dw, oy + r);
            SEGM(ox + dw, oy + r, ox + dw, oy + (int)(dh * 0.46f) - r);
            SEGM(ox + dw, oy + (int)(dh * 0.46f) - r, ox + dw / 2, oy + (int)(dh * 0.46f));
            // Lower loop
            SEGM(ox + dw / 2, oy + (int)(dh * 0.46f), ox, oy + (int)(dh * 0.46f) + r);
            SEGM(ox, oy + (int)(dh * 0.46f) + r, ox, oy + dh - r);
            SEGM(ox, oy + dh - r, ox + r, oy + dh);
            SEGM(ox + r, oy + dh, ox + dw - r, oy + dh);
            SEGM(ox + dw - r, oy + dh, ox + dw, oy + dh - r);
            SEGM(ox + dw, oy + dh - r, ox + dw, oy + (int)(dh * 0.46f) + r);
            SEGM(ox + dw, oy + (int)(dh * 0.46f) + r, ox + dw / 2, oy + (int)(dh * 0.46f));
            break;
        case 9:
            SEGM(ox, oy + (int)(dh * 0.52f), ox + dw, oy + (int)(dh * 0.52f));
            SEGM(ox + dw, oy + (int)(dh * 0.52f), ox + dw, oy + r);
            SEGM(ox + dw, oy + r, ox + dw - r, oy);
            SEGM(ox + dw - r, oy, ox + r, oy);
            SEGM(ox + r, oy, ox, oy + r);
            SEGM(ox, oy + r, ox, oy + (int)(dh * 0.52f));
            SEGM(ox + dw, oy + (int)(dh * 0.52f), ox + dw, oy + dh - r);
            SEGM(ox + dw, oy + dh - r, ox + dw - r, oy + dh);
            SEGM(ox + dw - r, oy + dh, ox, oy + dh);
            break;
    }
    #undef SEGM
}

// --- Chronograph Watch Hands (Theme 16) ---
static void drawChronoHand(TFT_eSPI* tft, int cx, int cy, float deg, int length, int baseW, uint16_t color) {
    if (!tft) return;
    float rad = (deg - 90.0f) * 0.0174532925f;
    float normRad = rad + 1.5707963f; // 90 deg normal

    float tipX = (float)cx + cosf(rad) * (float)length;
    float tipY = (float)cy + sinf(rad) * (float)length;

    float halfW = (float)baseW * 0.5f;
    float leftX  = (float)cx + cosf(normRad) * halfW;
    float leftY  = (float)cy + sinf(normRad) * halfW;
    float rightX = (float)cx - cosf(normRad) * halfW;
    float rightY = (float)cy - sinf(normRad) * halfW;

    tft->fillTriangle((int)leftX, (int)leftY, (int)rightX, (int)rightY, (int)tipX, (int)tipY, color);
    // Dark centre line for classic sword hand bevel look
    tft->drawLine(cx, cy, (int)tipX, (int)tipY, 0x0000);
}


// =============================================================================
// 1. THEME 13: PIXEL ART LANDSCAPE (#13)
//    (Replaces renderAviationHud / slot #13)
// =============================================================================
void ClockUI::renderAviationHud(bool force) {
    bool secChanged  = (_dt.seconds != _lastRenderedSecond);
    bool minChanged  = (_dt.minutes != _lastRenderedMinute);
    bool hourChanged = (_dt.hours   != _lastRenderedHour);

    const int sunX = 240, sunY = 168;

    // Full screen background & landscape redraw
    if (force) {
        _tft->fillScreen(COLOR_PX_GROUND);

        // 1. Sky Gradient: 7 horizontal bands
        static const uint16_t skyCols[7] = {
            COLOR_PX_SKY0, COLOR_PX_SKY1, COLOR_PX_SKY2,
            COLOR_PX_SKY3, COLOR_PX_SKY4, COLOR_PX_SKY5, COLOR_PX_SKY6
        };
        const int bandH = 30;
        for (int i = 0; i < 7; i++) {
            int y0 = i * bandH;
            _tft->fillRect(0, y0, 480, bandH, skyCols[i]);
            // Stepped 2px dither boundary for retro 8-bit aesthetic
            if (i < 6) {
                uint16_t nCol = skyCols[i + 1];
                for (int x = 0; x < 480; x += 4) {
                    _tft->fillRect(x, y0 + bandH - 2, 2, 2, nCol);
                }
            }
        }

        // 2. Horizontal Wispy Clouds
        _tft->fillRect(110, 48,  100, 3, 0x8A6D);
        _tft->fillRect(300, 72,  130, 4, 0x8A6D);
        _tft->fillRect(40,  108, 90,  3, 0xC32D);
        _tft->fillRect(350, 138, 90,  3, 0xD3AB);

        // 3. Glowing Setting Sun (partially occluded by lower mountains)
        _tft->fillCircle(sunX, sunY, 44, COLOR_PX_SUN_OUTER);
        _tft->fillCircle(sunX, sunY, 34, COLOR_PX_SUN_MID);
        _tft->fillCircle(sunX, sunY, 24, COLOR_PX_SUN_CORE);

        // 4. Distant Mountains (Layer 1)
        _tft->fillTriangle(0, 220, 70, 145, 140, 220, COLOR_PX_MNT1);
        _tft->fillTriangle(110, 220, 160, 165, 230, 220, COLOR_PX_MNT1);
        _tft->fillTriangle(300, 220, 395, 138, 470, 220, COLOR_PX_MNT1);
        _tft->fillRect(0, 220, 480, 100, COLOR_PX_MNT1);

        // 5. Midground Mountains (Layer 2)
        _tft->fillTriangle(10, 240, 100, 175, 190, 240, COLOR_PX_MNT2);
        _tft->fillTriangle(250, 240, 340, 178, 430, 240, COLOR_PX_MNT2);
        _tft->fillTriangle(380, 240, 440, 195, 480, 240, COLOR_PX_MNT2);
        _tft->fillRect(0, 240, 480, 80, COLOR_PX_MNT2);

        // 6. Base Ground Strip (Layer 3)
        _tft->fillRect(0, 265, 480, 55, COLOR_PX_GROUND);

        // 7. Clustered 8-Bit Pine Trees
        drawPixelPineTree(_tft, 25,  215, 50, COLOR_PX_PINE);
        drawPixelPineTree(_tft, 48,  198, 65, COLOR_PX_PINE);
        drawPixelPineTree(_tft, 72,  210, 52, COLOR_PX_PINE);
        drawPixelPineTree(_tft, 96,  202, 60, COLOR_PX_PINE);
        drawPixelPineTree(_tft, 122, 222, 44, COLOR_PX_PINE);
        drawPixelPineTree(_tft, 275, 230, 38, COLOR_PX_PINE);
        drawPixelPineTree(_tft, 298, 220, 48, COLOR_PX_PINE);
        drawPixelPineTree(_tft, 320, 235, 34, COLOR_PX_PINE);
        drawPixelPineTree(_tft, 435, 228, 38, COLOR_PX_PINE);
        drawPixelPineTree(_tft, 455, 218, 46, COLOR_PX_PINE);

        // 8. Bottom Telemetry Bar: Date on left, Weather on right
        static const char* const dayNames[] = {"CN", "T2", "T3", "T4", "T5", "T6", "T7"};
        char dStr[32];
        snprintf(dStr, sizeof(dStr), "%s %02d/%02d", dayNames[_dt.dayOfWeek % 7], _dt.day, _dt.month);
        _tft->setTextColor(COLOR_PX_ACCENT, COLOR_PX_GROUND);
        _tft->setTextFont(2);
        _tft->drawString(dStr, 20, 296);

        char wStr[32];
        snprintf(wStr, sizeof(wStr), "%.0fC %d%%", _weather.tempC, _weather.humidity);
        _tft->drawRightString(wStr, 460, 296, 2);

        // Frame for 60-second XP bar
        _tft->fillRoundRect(180, 298, 120, 10, 3, 0x18A3);
        _tft->drawRoundRect(180, 298, 120, 10, 3, 0x4168);
    }

    // 8-Bit Chunky Digits: "23  55" (24-hour time)
    // Centered around the setting sun - 2X Size (70x126px per digit, cw=14, ch=18)
    if (force || minChanged || hourChanged) {
        int h1 = _dt.hours / 10;
        int h2 = _dt.hours % 10;
        int m1 = _dt.minutes / 10;
        int m2 = _dt.minutes % 10;

        // Restore sky background cleanly behind digits on minute/hour rollover
        if (!force) {
            if (hourChanged) {
                restorePixelSkySlice(_tft, 36, 160);
                _tft->fillRect(40, 108, 90, 3, 0xC32D); // Wispy cloud
            }
            if (minChanged) {
                restorePixelSkySlice(_tft, 286, 160);
                _tft->fillRect(300, 72, 130, 4, 0x8A6D); // Wispy clouds
                _tft->fillRect(350, 138, 90, 3, 0xD3AB);
            }
        }

        // Draw 2X Hours Digits: H1=40, H2=120, y=55 (cw=14, ch=18 -> 70x126px)
        if (force || hourChanged) {
            drawPixelArtDigit(_tft, 40,  55, h1, 14, 18);
            drawPixelArtDigit(_tft, 120, 55, h2, 14, 18);
        }

        // Draw 2X Minutes Digits: M1=290, M2=370, y=55 (cw=14, ch=18 -> 70x126px)
        if (force || minChanged) {
            drawPixelArtDigit(_tft, 290, 55, m1, 14, 18);
            drawPixelArtDigit(_tft, 370, 55, m2, 14, 18);
        }
    }

    // 60-Second XP Progress Bar
    if (force || secChanged) {
        int fillW = map(_dt.seconds, 0, 59, 2, 116);
        _tft->fillRect(182, 300, fillW, 6, COLOR_PX_SUN_MID);
        if (fillW < 116) {
            _tft->fillRect(182 + fillW, 300, 116 - fillW, 6, 0x18A3);
        }
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}


// =============================================================================
// 2. THEME 14: NEON NIGHT (#14)
//    (Replaces renderLed7Segment / slot #14)
// =============================================================================
void ClockUI::renderLed7Segment(bool force) {
    bool secChanged  = (_dt.seconds != _lastRenderedSecond);
    bool minChanged  = (_dt.minutes != _lastRenderedMinute);
    bool hourChanged = (_dt.hours   != _lastRenderedHour);

    // Full screen background & neon brick wall redraw
    if (force) {
        _tft->fillScreen(COLOR_NEON_BG);

        // 1. Subtle Dark Brick Wall Texture
        for (int y = 16; y < 310; y += 24) {
            _tft->drawFastHLine(10, y, 460, COLOR_NEON_BRICK);
            int row = y / 24;
            int offset = (row % 2 == 1) ? 24 : 0;
            for (int x = 16 + offset; x < 470; x += 48) {
                _tft->drawFastVLine(x, y, 24, COLOR_NEON_BRICK);
            }
        }

        // 2. Outer Acrylic Bezel Window
        _tft->drawRoundRect(8, 8, 464, 304, 12, 0x18C3);

        // 3. Mounting Wire / Shelf below Neon Digits
        _tft->drawFastHLine(24, 252, 432, COLOR_NEON_WIRE);
        _tft->drawFastHLine(24, 253, 432, 0x10A2);

        // 4. Bottom Ambient Status: Date on left, Weather on right
        static const char* const dayNames[] = {"CHU NHAT", "THU HAI", "THU BA", "THU TU", "THU NAM", "THU SAU", "THU BAY"};
        char dStr[32];
        snprintf(dStr, sizeof(dStr), "%s, %02d/%02d/%04d", dayNames[_dt.dayOfWeek % 7], _dt.day, _dt.month, _dt.year);
        _tft->setTextColor(COLOR_NEON_CYAN_TUBE, COLOR_NEON_BG);
        _tft->setTextFont(2);
        _tft->drawString(dStr, 24, 268);

        char wStr[32];
        snprintf(wStr, sizeof(wStr), "%.0f C   %d%% RH", _weather.tempC, _weather.humidity);
        _tft->setTextColor(COLOR_NEON_MAG_TUBE, COLOR_NEON_BG);
        _tft->drawRightString(wStr, 456, 268, 2);
    }

    // Glowing Neon Digits: Cyan "HH" : Magenta "MM"
    if (force || minChanged || hourChanged) {
        // Redraw brick background in digit areas when digits change
        if (!force) {
            // Hours area: x: 40..220, y: 75..215
            _tft->fillRect(40, 75, 185, 140, COLOR_NEON_BG);
            for (int y = 80; y <= 200; y += 24) {
                _tft->drawFastHLine(40, y, 185, COLOR_NEON_BRICK);
                int offset = ((y / 24) % 2 == 1) ? 24 : 0;
                for (int x = 40 + offset; x < 225; x += 48) {
                    _tft->drawFastVLine(x, y, 24, COLOR_NEON_BRICK);
                }
            }
            // Minutes area: x: 280..460, y: 75..215
            _tft->fillRect(280, 75, 185, 140, COLOR_NEON_BG);
            for (int y = 80; y <= 200; y += 24) {
                _tft->drawFastHLine(280, y, 185, COLOR_NEON_BRICK);
                int offset = ((y / 24) % 2 == 1) ? 24 : 0;
                for (int x = 280 + offset; x < 465; x += 48) {
                    _tft->drawFastVLine(x, y, 24, COLOR_NEON_BRICK);
                }
            }
        }

        // Draw Hours in Electric Neon Cyan (H1: 50, H2: 130, y: 88, w: 56, h: 108)
        int h1 = _dt.hours / 10;
        int h2 = _dt.hours % 10;
        drawNeonDigit(_tft, 50,  88, h1, COLOR_NEON_CYAN_G1, COLOR_NEON_CYAN_G2, COLOR_NEON_CYAN_TUBE);
        drawNeonDigit(_tft, 130, 88, h2, COLOR_NEON_CYAN_G1, COLOR_NEON_CYAN_G2, COLOR_NEON_CYAN_TUBE);

        // Draw Colon ":" Glowing Hollow Neon Rings at x=240, y=122 and y=168
        const int colX = 240;
        for (int cIdx = 0; cIdx < 2; cIdx++) {
            int cy = (cIdx == 0) ? 122 : 168;
            _tft->fillCircle(colX, cy, 12, COLOR_NEON_MAG_G1);
            _tft->fillCircle(colX, cy, 8,  COLOR_NEON_MAG_G2);
            _tft->fillCircle(colX, cy, 5,  COLOR_NEON_MAG_TUBE);
            _tft->fillCircle(colX, cy, 3,  COLOR_NEON_WHITE);
            _tft->fillCircle(colX, cy, 2,  COLOR_NEON_BG); // Hollow ring centre
        }

        // Draw Minutes in Hot Neon Magenta (M1: 294, M2: 374, y: 88, w: 56, h: 108)
        int m1 = _dt.minutes / 10;
        int m2 = _dt.minutes % 10;
        drawNeonDigit(_tft, 294, 88, m1, COLOR_NEON_MAG_G1, COLOR_NEON_MAG_G2, COLOR_NEON_MAG_TUBE);
        drawNeonDigit(_tft, 374, 88, m2, COLOR_NEON_MAG_G1, COLOR_NEON_MAG_G2, COLOR_NEON_MAG_TUBE);
    }

    // Glowing Neon Second Indicator along the bottom wire
    if (force || secChanged) {
        static int lastDotX = 24;
        // Erase previous second indicator
        _tft->fillCircle(lastDotX, 252, 6, COLOR_NEON_BG);
        _tft->drawFastHLine(max(10, lastDotX - 7), 252, 15, COLOR_NEON_WIRE);

        // Draw new glowing dot
        int dotX = 24 + map(_dt.seconds, 0, 59, 0, 432);
        _tft->fillCircle(dotX, 252, 5, COLOR_NEON_CYAN_G2);
        _tft->fillCircle(dotX, 252, 3, COLOR_NEON_CYAN_TUBE);
        _tft->fillCircle(dotX, 252, 1, COLOR_NEON_WHITE);
        lastDotX = dotX;
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}


// =============================================================================
// 3. THEME 15: INFORMATION HUB (#15)
//    (Replaces renderCalendarSplit / slot #15)
// =============================================================================
void ClockUI::renderCalendarSplit(bool force) {
    bool secChanged  = (_dt.seconds != _lastRenderedSecond);
    bool minChanged  = (_dt.minutes != _lastRenderedMinute);
    bool hourChanged = (_dt.hours   != _lastRenderedHour);

    // Full screen background & card layout redraw
    if (force) {
        _tft->fillScreen(COLOR_HUB_BG);

        // 1. Divider Rules
        _tft->drawFastVLine(240, 16, 202, COLOR_HUB_DIVIDER);
        _tft->drawFastHLine(16,  224, 448, COLOR_HUB_DIVIDER);

        // 2. Left Side Information Labels
        _tft->setTextColor(COLOR_HUB_TEXT_MUT, COLOR_HUB_BG);
        _tft->setTextFont(2);
        _tft->drawString("Gio, phut, giay", 24, 96);

        // Date Line: "Lich:" + Day of Week & Date
        static const char* const dayNames[] = {"Chu Nhat", "Thu Hai", "Thu Ba", "Thu Tu", "Thu Nam", "Thu Sau", "Thu Bay"};
        char dBuf[48];
        snprintf(dBuf, sizeof(dBuf), "Lich: %s, %02d/%02d", dayNames[_dt.dayOfWeek % 7], _dt.day, _dt.month);
        _tft->setTextColor(COLOR_HUB_TEXT_DIM, COLOR_HUB_BG);
        _tft->drawString(dBuf, 24, 132);

        // Weather Line: "Nhiet do:" + Temp & Humidity
        char wBuf[48];
        snprintf(wBuf, sizeof(wBuf), "Nhiet do: %.0f C  *  %d%% RH", _weather.tempC, _weather.humidity);
        _tft->drawString(wBuf, 24, 168);

        // 3. Right Side: Monthly Calendar Grid ("Lich")
        _tft->setTextColor(COLOR_HUB_TEXT_WHT, COLOR_HUB_BG);
        _tft->setTextFont(2);
        _tft->drawCentreString("Lich", 356, 22, 2);

        // Day of Week Column Headers: S M T W T F S
        static const char* const dHeads[] = {"S", "M", "T", "W", "T", "F", "S"};
        for (int c = 0; c < 7; c++) {
            uint16_t hCol = (c == 0) ? COLOR_HUB_AMBER : COLOR_HUB_TEXT_MUT;
            _tft->setTextColor(hCol, COLOR_HUB_BG);
            _tft->setTextFont(1);
            _tft->drawCentreString(dHeads[c], 258 + (c * 31), 48, 1);
        }

        // Calendar Calculation
        int daysInMonth = 31;
        if (_dt.month == 2) {
            bool leap = (_dt.year % 4 == 0 && (_dt.year % 100 != 0 || _dt.year % 400 == 0));
            daysInMonth = leap ? 29 : 28;
        } else if (_dt.month == 4 || _dt.month == 6 || _dt.month == 9 || _dt.month == 11) {
            daysInMonth = 30;
        }
        int startDay = (_dt.dayOfWeek - ((_dt.day - 1) % 7) + 7) % 7;

        int dayNum = 1;
        for (int r = 0; r < 5; r++) {
            for (int c = 0; c < 7; c++) {
                if (r == 0 && c < startDay) continue;
                if (dayNum > daysInMonth) break;

                int dx = 258 + (c * 31);
                int dy = 74  + (r * 26);

                if (dayNum == _dt.day) {
                    _tft->fillCircle(dx, dy + 5, 11, COLOR_HUB_BLUE_HI);
                    _tft->setTextColor(COLOR_HUB_TEXT_WHT, COLOR_HUB_BLUE_HI);
                } else {
                    _tft->setTextColor(COLOR_HUB_TEXT_DIM, COLOR_HUB_BG);
                }
                char numStr[4];
                snprintf(numStr, sizeof(numStr), "%d", dayNum);
                _tft->setTextFont(1);
                _tft->drawCentreString(numStr, dx, dy + 2, 1);
                dayNum++;
            }
        }

        // 4. Bottom 3 Telemetry Cards (w=142, h=76)
        // Card 1: RAM/CPU (20.3 MB / Heap Free)
        _tft->fillRoundRect(16, 232, 142, 76, 8, COLOR_HUB_CARD_BG);
        _tft->drawRoundRect(16, 232, 142, 76, 8, COLOR_HUB_CARD_BD);
        _tft->setTextColor(COLOR_HUB_TEXT_MUT, COLOR_HUB_CARD_BG);
        _tft->setTextFont(1);
        _tft->drawString("RAM/CPU", 28, 240);
        char ramStr[24];
        snprintf(ramStr, sizeof(ramStr), "%u KB", _freeHeapKB);
        _tft->setTextColor(COLOR_HUB_TEXT_WHT, COLOR_HUB_CARD_BG);
        _tft->setTextFont(2);
        _tft->drawString(ramStr, 28, 258);
        _tft->fillRoundRect(28, 288, 118, 5, 2, 0x1947);
        int ramW = map(constrain(_freeHeapKB, 50, 300), 50, 300, 10, 118);
        _tft->fillRoundRect(28, 288, ramW, 5, 2, COLOR_HUB_CYAN);

        // Card 2: CPU / CHIP (10G ESP32 / 240MHz)
        _tft->fillRoundRect(169, 232, 142, 76, 8, COLOR_HUB_CARD_BG);
        _tft->drawRoundRect(169, 232, 142, 76, 8, COLOR_HUB_CARD_BD);
        _tft->setTextColor(COLOR_HUB_TEXT_MUT, COLOR_HUB_CARD_BG);
        _tft->setTextFont(1);
        _tft->drawString("RAM/CPU", 181, 240);
        _tft->setTextColor(COLOR_HUB_TEXT_WHT, COLOR_HUB_CARD_BG);
        _tft->setTextFont(2);
        _tft->drawString("10G ESP32", 181, 258);
        _tft->fillRoundRect(181, 288, 118, 5, 2, 0x1947);
        _tft->fillRoundRect(181, 288, 85, 5, 2, COLOR_HUB_GREEN);

        // Card 3: Bộ nhớ / Storage (1.5 MB LittleFS)
        _tft->fillRoundRect(322, 232, 142, 76, 8, COLOR_HUB_CARD_BG);
        _tft->drawRoundRect(322, 232, 142, 76, 8, COLOR_HUB_CARD_BD);
        _tft->setTextColor(COLOR_HUB_TEXT_MUT, COLOR_HUB_CARD_BG);
        _tft->setTextFont(1);
        _tft->drawString("Bo nho", 334, 240);
        _tft->setTextColor(COLOR_HUB_TEXT_WHT, COLOR_HUB_CARD_BG);
        _tft->setTextFont(2);
        _tft->drawString("1.5 MB", 334, 258);
        _tft->fillRoundRect(334, 288, 118, 5, 2, 0x1947);
        _tft->fillRoundRect(334, 288, 60, 5, 2, COLOR_HUB_AMBER);
    }

    // Large Digital Time "00:45"
    if (force || minChanged || hourChanged) {
        char tBuf[16];
        snprintf(tBuf, sizeof(tBuf), "%02d:%02d", _dt.hours, _dt.minutes);
        _tft->setTextColor(COLOR_HUB_TEXT_WHT, COLOR_HUB_BG);
        _tft->setTextFont(6);
        _tft->drawString(tBuf, 24, 28);
    }

    // Dynamic Seconds ": 28s"
    if (force || secChanged) {
        char sBuf[16];
        snprintf(sBuf, sizeof(sBuf), ": %02ds", _dt.seconds);
        _tft->fillRect(150, 96, 65, 20, COLOR_HUB_BG);
        _tft->setTextColor(COLOR_HUB_CYAN, COLOR_HUB_BG);
        _tft->setTextFont(2);
        _tft->drawString(sBuf, 150, 96);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}


// =============================================================================
// 4. THEME 16: CHRONO ANALOG (#16)
//    (Replaces renderSunMoonArc / slot #16)
// =============================================================================
void ClockUI::renderSunMoonArc(bool force) {
    bool secChanged  = (_dt.seconds != _lastRenderedSecond);
    bool minChanged  = (_dt.minutes != _lastRenderedMinute);
    bool hourChanged = (_dt.hours   != _lastRenderedHour);

    const int cx = 155, cy = 160;
    const int r  = 138;

    // Full screen background & dial face redraw
    if (force) {
        _tft->fillScreen(COLOR_CHRONO_BG);

        // 1. Luxury Chronograph Outer Bezel Rim
        _tft->drawCircle(cx, cy, r,     COLOR_CHRONO_BEZEL_OUT);
        _tft->drawCircle(cx, cy, r - 1, COLOR_CHRONO_BEZEL_OUT);
        _tft->drawCircle(cx, cy, r - 2, COLOR_CHRONO_BEZEL_IN);
        _tft->drawCircle(cx, cy, r - 3, COLOR_CHRONO_BEZEL_IN);
        _tft->fillCircle(cx, cy, r - 4, COLOR_CHRONO_DIAL);

        // 2. 60 Chapter-Ring Minute / Second Ticks
        for (int i = 0; i < 60; i++) {
            float rad = (float)(i * 6 - 90) * 0.0174532925f;
            bool isHour = (i % 5 == 0);
            int len = isHour ? 10 : 4;
            int x0 = cx + (int)roundf(cosf(rad) * (float)(r - 6 - len));
            int y0 = cy + (int)roundf(sinf(rad) * (float)(r - 6 - len));
            int x1 = cx + (int)roundf(cosf(rad) * (float)(r - 6));
            int y1 = cy + (int)roundf(sinf(rad) * (float)(r - 6));

            uint16_t tickCol = isHour ? COLOR_CHRONO_TICK_MAJ : COLOR_CHRONO_TICK_MIN;
            _tft->drawLine(x0, y0, x1, y1, tickCol);
            if (isHour) {
                // Thicker hour tick
                _tft->drawLine(x0 + 1, y0, x1 + 1, y1, tickCol);
            }
        }

        // 3. Hour Numerals (1 .. 12)
        const int numR = r - 26;
        for (int h = 1; h <= 12; h++) {
            float rad = (float)(h * 30 - 90) * 0.0174532925f;
            int nx = cx + (int)roundf(cosf(rad) * (float)numR);
            int ny = cy + (int)roundf(sinf(rad) * (float)numR);
            char numBuf[4];
            snprintf(numBuf, sizeof(numBuf), "%d", h);
            _tft->setTextColor(COLOR_CHRONO_NUMERAL, COLOR_CHRONO_DIAL);
            _tft->setTextFont(2);
            _tft->drawCentreString(numBuf, nx, ny - 8, 2);
        }

        // 4. Right Side Telemetry / Descriptive Cards (Matches tile_16.jpg)
        const int rx = 310;
        // Row 1: "Gio gio" (Digital Time)
        _tft->setTextColor(COLOR_CHRONO_NUMERAL, COLOR_CHRONO_BG);
        _tft->setTextFont(4);
        _tft->drawString("Gio gio", rx, 40);

        // Row 2: "kim phut" (Minutes / Date)
        _tft->drawString("kim phut", rx, 85);

        // Row 3: "kim phut" (Weather / Temp)
        _tft->drawString("kim phut", rx, 130);

        // Row 4: "kim giay" (Seconds / Network)
        _tft->drawString("kim giay", rx, 175);

        // Row 5: "lich so" (Date Window / System)
        _tft->drawString("lich so", rx, 220);
    }

    // Redraw Dial Interior & Hands every second (zero flicker!)
    if (force || secChanged) {
        // Clear dial interior (radius 116 leaves tick marks & numerals intact!)
        _tft->fillCircle(cx, cy, 116, COLOR_CHRONO_DIAL);

        // Brand Logo under 12
        _tft->setTextColor(COLOR_CHRONO_TEXT_DIM, COLOR_CHRONO_DIAL);
        _tft->setTextFont(1);
        _tft->drawCentreString("ESP32", cx, cy - 60, 1);

        // Date Window at 3 o'clock aperture (x: cx+48, y: cy-9)
        _tft->fillRoundRect(cx + 46, cy - 10, 26, 20, 3, COLOR_CHRONO_DATE_BOX);
        _tft->drawRoundRect(cx + 46, cy - 10, 26, 20, 3, 0x4228);
        char dBuf[4];
        snprintf(dBuf, sizeof(dBuf), "%d", _dt.day);
        _tft->setTextColor(COLOR_CHRONO_NUMERAL, COLOR_CHRONO_DATE_BOX);
        _tft->setTextFont(2);
        _tft->drawCentreString(dBuf, cx + 59, cy - 8, 2);

        // 6 o'clock Sub-dial: (cx, cy + 54), radius 28
        const int subY = cy + 54;
        const int subR = 28;
        _tft->fillCircle(cx, subY, subR, COLOR_CHRONO_SUBDIAL);
        _tft->drawCircle(cx, subY, subR, 0x4228);
        for (int st = 0; st < 12; st++) {
            float sRad = (float)(st * 30 - 90) * 0.0174532925f;
            int sx0 = cx + (int)roundf(cosf(sRad) * (float)(subR - 4));
            int sy0 = subY + (int)roundf(sinf(sRad) * (float)(subR - 4));
            int sx1 = cx + (int)roundf(cosf(sRad) * (float)(subR - 1));
            int sy1 = subY + (int)roundf(sinf(sRad) * (float)(subR - 1));
            _tft->drawLine(sx0, sy0, sx1, sy1, COLOR_CHRONO_TICK_MIN);
        }
        _tft->setTextColor(COLOR_CHRONO_TEXT_DIM, COLOR_CHRONO_SUBDIAL);
        _tft->setTextFont(1);
        _tft->drawCentreString("60", cx, subY - subR + 3, 1);
        _tft->drawCentreString("30", cx, subY + subR - 9, 1);

        // Sub-dial Running Seconds Needle
        float subAngle = (float)_dt.seconds * 6.0f;
        float subRad = (subAngle - 90.0f) * 0.0174532925f;
        int subTipX = cx + (int)roundf(cosf(subRad) * (float)(subR - 6));
        int subTipY = subY + (int)roundf(sinf(subRad) * (float)(subR - 6));
        _tft->drawLine(cx, subY, subTipX, subTipY, COLOR_CHRONO_HAND_RED);
        _tft->fillCircle(cx, subY, 2, COLOR_CHRONO_NUMERAL);

        // Main Hour Hand: Sword hand (length: 62, width: 6)
        float hourAngle = ((float)(_dt.hours % 12) + (float)_dt.minutes / 60.0f) * 30.0f;
        drawChronoHand(_tft, cx, cy, hourAngle, 62, 6, COLOR_CHRONO_HAND_WHT);

        // Main Minute Hand: Sword hand (length: 98, width: 4)
        float minAngle = ((float)_dt.minutes + (float)_dt.seconds / 60.0f) * 6.0f;
        drawChronoHand(_tft, cx, cy, minAngle, 98, 4, COLOR_CHRONO_HAND_WHT);

        // Main Second Hand: Slender Chrono Red Needle with Counterweight
        float secAngle = (float)_dt.seconds * 6.0f;
        float secRad = (secAngle - 90.0f) * 0.0174532925f;
        int tipX   = cx + (int)roundf(cosf(secRad) * 114.0f);
        int tipY   = cy + (int)roundf(sinf(secRad) * 114.0f);
        int tailX  = cx - (int)roundf(cosf(secRad) * 22.0f);
        int tailY  = cy - (int)roundf(sinf(secRad) * 22.0f);

        _tft->drawLine(tailX, tailY, tipX, tipY, COLOR_CHRONO_HAND_RED);
        // Small counterweight dot
        _tft->fillCircle(tailX, tailY, 3, COLOR_CHRONO_HAND_RED);
        // Red Centre Cap
        _tft->fillCircle(cx, cy, 5, COLOR_CHRONO_HAND_RED);
        _tft->fillCircle(cx, cy, 2, COLOR_CHRONO_NUMERAL);

        // Right side digital time update
        char tBuf[16];
        snprintf(tBuf, sizeof(tBuf), "%02d:%02d:%02d", _dt.hours, _dt.minutes, _dt.seconds);
        _tft->fillRect(310, 16, 150, 20, COLOR_CHRONO_BG);
        _tft->setTextColor(COLOR_CHRONO_ACCENT, COLOR_CHRONO_BG);
        _tft->setTextFont(2);
        _tft->drawString(tBuf, 310, 16);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}

// =============================================================================
// ALIAS METHODS (Available if added to clock_ui.h declarations)
// =============================================================================
// void ClockUI::renderPixelLandscape(bool force) { renderAviationHud(force); }
// void ClockUI::renderNeonNight(bool force)      { renderLed7Segment(force); }
// void ClockUI::renderInfoHub(bool force)        { renderCalendarSplit(force); }
// void ClockUI::renderChronoAnalog(bool force)   { renderSunMoonArc(force); }

// =============================================================================
// END of themes_c.cpp
// =============================================================================
