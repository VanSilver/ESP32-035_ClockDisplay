// =============================================================================
// themes_b.cpp  —  Redesigned renderers for Themes #09, #10, #11
// Author: designer-b (swarm worker)
//
// Based on reference design
// 'Template_display_clock/esp32-35_CYD_Desk_Clock_UI.png' Screen target: 480 x
// 320 landscape on ST7796 TFT_eSPI.
//
// Themes implemented:
// 1. Theme 09: Matrix Digital   -> ClockUI::renderTerminalHacker(bool force)
// 2. Theme 10: Weather Focus    -> ClockUI::renderPixel8Bit(bool force)
// 3. Theme 11: Vintage Nixie    -> ClockUI::renderPastelLofi(bool force)
//                               -> ClockUI::renderNixieTube(bool force)
//                               (dedicated)
//
// All times are strictly 24-hour format (00:00 to 23:59).
// All color definitions use unique prefixes to prevent collision with
// clock_ui.cpp.
// =============================================================================

#include "clock_ui.h"
#include "nixie_digits.h"
#include <math.h>

// =============================================================================
// Color Palettes (RGB565)
// =============================================================================

// ── Theme 09: Matrix Digital ─────────────────────────────────────────────────
#define COLOR_MAT_BG 0x0000        // Pitch black (#000000)
#define COLOR_MAT_NEON 0x07E0      // Bright neon matrix green (#00FF00)
#define COLOR_MAT_GLOW 0x37E6      // Soft neon phosphor green (#33FF66)
#define COLOR_MAT_CORE 0xA7F4      // Intense white-green core (#A0FFA0)
#define COLOR_MAT_DIM 0x0182       // Faint unlit matrix block (#003008)
#define COLOR_MAT_RAIN_HEAD 0xE7FD // White-green leading glyph (#E0FFE0)
#define COLOR_MAT_RAIN_BRT 0x2FE7  // Bright green rain glyph (#22FF44)
#define COLOR_MAT_RAIN_MID 0x14C3  // Medium green rain glyph (#18A030)
#define COLOR_MAT_RAIN_DIM 0x0980  // Dark green rain glyph (#004010)
#define COLOR_MAT_STATUS 0x25C5    // Matrix status text (#20C040)
#define COLOR_MAT_BORDER 0x0A61    // Subtle cyber border (#084C10)

// ── Theme 10: Weather Focus ──────────────────────────────────────────────────
#define COLOR_WF_BG 0x0000          // Deep pitch black (#000000)
#define COLOR_WF_SUN_CORE 0xFFE0    // Sun hot center (#FFE840)
#define COLOR_WF_SUN_BODY 0xFDE0    // Sun golden amber (#FFB800)
#define COLOR_WF_SUN_RAY 0xFD20     // Sun rays orange (#FFA500)
#define COLOR_WF_CLOUD_BACK 0xCE7F  // Back cloud light ice blue/white (#DCEBFA)
#define COLOR_WF_CLOUD_FRONT 0x8E3F // Front cloud soft sky blue (#89C4F4)
#define COLOR_WF_CLOUD_SHADE 0x64DE // Front cloud base shadow (#68A8E8)
#define COLOR_WF_CLOUD_HI 0xB5BF    // Front cloud highlight (#A8D8FA)
#define COLOR_WF_DROP 0x5D7F        // Glossy rain drop blue (#5CA9E6)
#define COLOR_WF_DROP_SPEC 0xFFFF   // Rain drop specular white (#FFFFFF)
#define COLOR_WF_TIME 0xFFFF        // Clean crisp white time (#FFFFFF)
#define COLOR_WF_COLON 0xFFFF       // Blinking colon white
#define COLOR_WF_HEADER 0xFFFF      // "Lich" white
#define COLOR_WF_CARET 0xCE79       // Light grey caret arrows (#C8D0DC)
#define COLOR_WF_LINE 0x2965        // Subtle horizontal rule line (#2B3340)
#define COLOR_WF_CAL_DAY 0xDEFB     // Calendar regular day (#E2E8F0)
#define COLOR_WF_CAL_TODAY 0x05BF   // Today highlight badge cyan/blue (#00B4D8)
#define COLOR_WF_CAL_DIM 0x4A69     // Inactive muted text (#4E5D6C)
#define COLOR_WF_TEMP 0xFFFF        // Large temperature white
#define COLOR_WF_WEATHER_TXT 0xCE79 // Condition text slate grey (#CBD5E1)

// ── Theme 11: Vintage Nixie ──────────────────────────────────────────────────
#define COLOR_NX_BG 0x1081        // Dark vintage vignette background (#140E0A)
#define COLOR_NX_SHELF_TOP 0x4A44 // Warm wooden shelf top face (#4E3624)
#define COLOR_NX_SHELF_FRONT 0x2942 // Dark mahogany shelf front (#2D1C12)
#define COLOR_NX_SHELF_EDGE 0x6A84  // Copper/amber edge highlight (#6E4A28)
#define COLOR_NX_SHELF_GLOW                                                    \
  0x51A0 // Warm orange glow reflection on wood (#552400)
#define COLOR_NX_BASE_COLLAR 0x3183 // Dark metal tube base collar (#34302C)
#define COLOR_NX_BASE_HI 0x7BCF     // Metallic specular highlight (#7C7874)
#define COLOR_NX_BASE_SHADOW 0x10A2 // Shadow under base (#121010)
#define COLOR_NX_GLASS_BG 0x1881    // Glass tube interior dark amber (#1A120A)
#define COLOR_NX_GLASS_WALL 0x39E4  // Outer glass tube contour (#3E2A1C)
#define COLOR_NX_GLASS_SPEC 0x6331  // Glass reflection streak (#645548)
#define COLOR_NX_GLASS_HI 0xBDD7    // Bright specular glint (#C0B8B0)
#define COLOR_NX_MESH 0x28C1        // Wire mesh grid / unlit wires (#2A180C)
#define COLOR_NX_FIL_OFF 0x3901     // Ghost unlit cathode filaments (#3C1E0A)
#define COLOR_NX_GLOW_OUTER 0xB280  // Wide diffuse warm amber glow (#B05000)
#define COLOR_NX_GLOW_MID 0xFD00    // Intense fiery golden-amber glow (#FFA000)
#define COLOR_NX_GLOW_HOT 0xFF20    // Brilliant warm golden yellow (#FFD000)
#define COLOR_NX_CORE 0xFFEE        // Electric incandescent yellow-white wire core (#FFFFDC)

// =============================================================================
// Helper Functions for Matrix & Nixie Typography
// =============================================================================

// ── Matrix 4x7 Dot-Matrix Block Digit Data ───────────────────────────────────
// 4 columns, 7 rows. Bit 3 is col 0 (left), Bit 0 is col 3 (right).
static const uint8_t MATRIX_FONT_4X7[10][7] = {
    {0b0110, 0b1001, 0b1001, 0b1001, 0b1001, 0b1001, 0b0110}, // 0
    {0b0100, 0b1100, 0b0100, 0b0100, 0b0100, 0b0100, 0b1110}, // 1
    {0b0110, 0b1001, 0b0001, 0b0010, 0b0100, 0b1000, 0b1111}, // 2
    {0b1110, 0b0001, 0b0001, 0b0110, 0b0001, 0b0001, 0b1110}, // 3
    {0b1001, 0b1001, 0b1001, 0b1111, 0b0001, 0b0001, 0b0001}, // 4
    {0b1111, 0b1000, 0b1110, 0b0001, 0b0001, 0b1001, 0b0110}, // 5
    {0b0110, 0b1000, 0b1110, 0b1001, 0b1001, 0b1001, 0b0110}, // 6
    {0b1111, 0b0001, 0b0010, 0b0100, 0b0100, 0b0100, 0b0100}, // 7
    {0b0110, 0b1001, 0b1001, 0b0110, 0b1001, 0b1001, 0b0110}, // 8
    {0b0110, 0b1001, 0b1001, 0b0111, 0b0001, 0b0001, 0b0110}  // 9
};

// Draw a single 4x7 block digit with neon phosphor glow (clean pitch black background, no ghost blocks)
static void drawMatrixBlockDigit(TFT_eSPI *tft, int startX, int startY,
                                 int digit) {
  if (!tft || digit < 0 || digit > 9)
    return;
  const int bw = 16;
  const int bh = 16;
  const int gap = 3;
  const int dw = 4 * bw + 3 * gap; // 73px
  const int dh = 7 * bh + 6 * gap; // 130px

  // Clean digit bounding box with pitch black
  tft->fillRect(startX, startY, dw, dh, COLOR_MAT_BG);

  for (int r = 0; r < 7; r++) {
    uint8_t rowBits = MATRIX_FONT_4X7[digit][r];
    int by = startY + r * (bh + gap);
    for (int c = 0; c < 4; c++) {
      if (rowBits & (1 << (3 - c))) {
        int bx = startX + c * (bw + gap);
        // Outer bright neon phosphor border
        tft->fillRoundRect(bx, by, bw, bh, 3, COLOR_MAT_NEON);
        // Inner intense white-green core
        tft->fillRoundRect(bx + 2, by + 2, bw - 4, bh - 4, 2, COLOR_MAT_CORE);
      }
    }
  }
}

// ── High FPS Matrix Digital Rain Engine ──────────────────────────────────────
struct MatrixStream {
  int16_t headRow;      // Current head row
  int8_t  length;       // Trail length (7 to 15)
  uint8_t speed;        // Speed divisor: 1 (fast: every frame), 2 (medium)
  uint8_t stepCount;    // Frame counter
};

static const int NUM_RAIN_COLS = 32;
static const int COL_W = 15;
static const int ROW_H = 13;
static const int NUM_ROWS = 24;

static MatrixStream s_rainStreams[NUM_RAIN_COLS];
static bool s_rainInitialized = false;
static unsigned long s_lastRainFrame = 0;
static bool s_lastColonState = false;

static const char MATRIX_GLYPHS[] = "0123456789ABCDEFZXKMR#$%>*+:-=";
static const int NUM_GLYPHS = sizeof(MATRIX_GLYPHS) - 1;

// ── Multi-Layer Nixie Glowing Wire Helper
// ───────────────────────────────────── Digit rendering is handled by
// high-fidelity pre-rendered filament assets in "nixie_digits.h"
// (drawNixieFilamentDigit).

// =============================================================================
// 1. THEME 09: MATRIX DIGITAL
// Slot: ClockUI::renderTerminalHacker(bool force)
// Visual: Pitch black background, full-screen vertical green matrix rain at 30 FPS,
//         bright neon matrix green 4x7 block digital clock '10:45' in center.
//         Only time is displayed (no extra stats or borders). 24-hour format.
// =============================================================================
void ClockUI::renderTerminalHacker(bool force) {
  bool secChanged  = (_dt.seconds != _lastRenderedSecond);
  bool minChanged  = (_dt.minutes != _lastRenderedMinute);
  bool hourChanged = (_dt.hours   != _lastRenderedHour);

  const int DIGIT_Y = 95;
  const int X_H1 = 56;
  const int X_H2 = 143;
  const int X_COLON = 232;
  const int X_M1 = 264;
  const int X_M2 = 351;
  const int bw = 16, bh = 16, gap = 3;

  if (force || !s_rainInitialized) {
    _tft->fillScreen(COLOR_MAT_BG);
    for (int c = 0; c < NUM_RAIN_COLS; c++) {
      s_rainStreams[c].headRow   = -((c * 3 + 5) % 18);
      s_rainStreams[c].length    = 7 + ((c * 7) % 8);
      s_rainStreams[c].speed     = (c % 3 == 0) ? 1 : 2;
      s_rainStreams[c].stepCount = 0;
    }
    s_rainInitialized = true;
    _lastRenderedMinute = -1;
    _lastRenderedHour   = -1;
    _lastRenderedSecond = -1;
    s_lastColonState    = !_colonVisible;
  }

  // ── High FPS Matrix Digital Rain (Target: 25 FPS = 40ms) ────────────────
  unsigned long now = millis();
  if (force || (now - s_lastRainFrame >= 40)) {
    s_lastRainFrame = now;
    _tft->setTextFont(1);

    for (int c = 0; c < NUM_RAIN_COLS; c++) {
      MatrixStream &st = s_rainStreams[c];
      st.stepCount++;
      if (st.stepCount < st.speed && !force) continue;
      st.stepCount = 0;

      int oldHead = st.headRow;
      st.headRow++;
      int newHead = st.headRow;
      int len = st.length;
      int cx = c * COL_W + 4;

      // 1. Draw new leading head glyph (Bright White)
      if (newHead >= 0 && newHead < NUM_ROWS) {
        int cy = newHead * ROW_H + 2;
        if (!(cx >= 50 && cx <= 430 && cy >= 88 && cy <= 228)) {
          char g = MATRIX_GLYPHS[random(NUM_GLYPHS)];
          _tft->setTextColor(0xFFFF, COLOR_MAT_BG);
          _tft->drawChar(g, cx, cy, 1);
        }
      }

      // 2. Previous head glyph becomes bright neon green
      if (oldHead >= 0 && oldHead < NUM_ROWS) {
        int cy = oldHead * ROW_H + 2;
        if (!(cx >= 50 && cx <= 430 && cy >= 88 && cy <= 228)) {
          char g = MATRIX_GLYPHS[random(NUM_GLYPHS)];
          _tft->setTextColor(COLOR_MAT_RAIN_BRT, COLOR_MAT_BG);
          _tft->drawChar(g, cx, cy, 1);
        }
      }

      // 3. Fading character behind (at newHead - 3)
      int midR = newHead - 3;
      if (midR >= 0 && midR < NUM_ROWS) {
        int cy = midR * ROW_H + 2;
        if (!(cx >= 50 && cx <= 430 && cy >= 88 && cy <= 228)) {
          char g = MATRIX_GLYPHS[random(NUM_GLYPHS)];
          _tft->setTextColor(COLOR_MAT_RAIN_MID, COLOR_MAT_BG);
          _tft->drawChar(g, cx, cy, 1);
        }
      }

      // 4. Erase tail character (Restore to black)
      int tailR = newHead - len;
      if (tailR >= 0 && tailR < NUM_ROWS) {
        int cy = tailR * ROW_H + 2;
        if (!(cx >= 50 && cx <= 430 && cy >= 88 && cy <= 228)) {
          _tft->fillRect(cx, cy, 8, ROW_H, COLOR_MAT_BG);
        }
      }

      // 5. Stream completely fell through bottom -> recycle stream
      if (newHead - len >= NUM_ROWS) {
        st.headRow   = -random(2, 10);
        st.length    = random(7, 15);
        st.speed     = random(1, 3);
        st.stepCount = 0;
      }
    }

    // Occasional trail mutation (1 random column mutates 1 glyph)
    int mc = random(NUM_RAIN_COLS);
    int mr = s_rainStreams[mc].headRow - random(1, s_rainStreams[mc].length);
    if (mr >= 0 && mr < NUM_ROWS) {
      int mcx = mc * COL_W + 4;
      int mcy = mr * ROW_H + 2;
      if (!(mcx >= 50 && mcx <= 430 && mcy >= 88 && mcy <= 228)) {
        char g = MATRIX_GLYPHS[random(NUM_GLYPHS)];
        _tft->setTextColor(COLOR_MAT_RAIN_MID, COLOR_MAT_BG);
        _tft->drawChar(g, mcx, mcy, 1);
      }
    }
  }

  // ── Center Neon Matrix 4x7 Block Digits (Hours & Minutes) ──────────────────
  if (force || hourChanged) {
    int h1 = _dt.hours / 10;
    int h2 = _dt.hours % 10;
    drawMatrixBlockDigit(_tft, X_H1, DIGIT_Y, h1);
    drawMatrixBlockDigit(_tft, X_H2, DIGIT_Y, h2);
  }

  if (force || minChanged) {
    int m1 = _dt.minutes / 10;
    int m2 = _dt.minutes % 10;
    drawMatrixBlockDigit(_tft, X_M1, DIGIT_Y, m1);
    drawMatrixBlockDigit(_tft, X_M2, DIGIT_Y, m2);
  }

  // Blinking Colon (Blinks every 500ms, clean black when off)
  if (force || (_colonVisible != s_lastColonState)) {
    s_lastColonState = _colonVisible;
    int dot1Y = DIGIT_Y + 1 * (bh + gap);
    int dot2Y = DIGIT_Y + 4 * (bh + gap);

    if (_colonVisible) {
      _tft->fillRoundRect(X_COLON, dot1Y, bw, bh, 3, COLOR_MAT_NEON);
      _tft->fillRoundRect(X_COLON + 2, dot1Y + 2, bw - 4, bh - 4, 2, COLOR_MAT_CORE);
      _tft->fillRoundRect(X_COLON, dot2Y, bw, bh, 3, COLOR_MAT_NEON);
      _tft->fillRoundRect(X_COLON + 2, dot2Y + 2, bw - 4, bh - 4, 2, COLOR_MAT_CORE);
    } else {
      _tft->fillRect(X_COLON, dot1Y, bw, bh, COLOR_MAT_BG);
      _tft->fillRect(X_COLON, dot2Y, bw, bh, COLOR_MAT_BG);
    }
  }

  _lastRenderedSecond = _dt.seconds;
  _lastRenderedMinute = _dt.minutes;
  _lastRenderedHour   = _dt.hours;
}

// =============================================================================
// 2. THEME 10: WEATHER FOCUS
// Slot: ClockUI::renderPixel8Bit(bool force)
// Visual: Large colorful weather graphic on the left (Sun + Cloud + Raindrops),
//         right side displays clean white digital time '10:42' and a clean mini
//         monthly calendar grid below with today's date highlighted.
// =============================================================================
void ClockUI::renderPixel8Bit(bool force) {
  bool secChanged = (_dt.seconds != _lastRenderedSecond);
  bool minChanged = (_dt.minutes != _lastRenderedMinute);
  bool hourChanged = (_dt.hours != _lastRenderedHour);

  // ── Static Background & Weather Graphic ──────────────────────────────────
  if (force) {
    _tft->fillScreen(COLOR_WF_BG);

    // 1. The Golden Sun with Radiating Rays (cx = 105, cy = 95)
    const int sunX = 105;
    const int sunY = 95;
    const int sunR = 36;

    // Radiating capsule rays (angles from 110 deg to 320 deg around upper left)
    static const float rayAngles[] = {110, 140, 170, 200, 230, 260, 290, 320};
    for (int i = 0; i < 8; i++) {
      float rad = rayAngles[i] * 0.0174532925f;
      int x1 = sunX + (int)(cos(rad) * 44);
      int y1 = sunY + (int)(sin(rad) * 44);
      int x2 = sunX + (int)(cos(rad) * 60);
      int y2 = sunY + (int)(sin(rad) * 60);
      // Draw thick rounded ray capsule
      _tft->drawLine(x1, y1, x2, y2, COLOR_WF_SUN_RAY);
      _tft->drawLine(x1 + 1, y1, x2 + 1, y2, COLOR_WF_SUN_RAY);
      _tft->drawLine(x1 - 1, y1, x2 - 1, y2, COLOR_WF_SUN_RAY);
      _tft->drawLine(x1, y1 + 1, x2, y2 + 1, COLOR_WF_SUN_RAY);
      _tft->fillCircle(x2, y2, 3, COLOR_WF_SUN_RAY);
    }

    // Sun disc body and bright inner core
    _tft->fillCircle(sunX, sunY, sunR, COLOR_WF_SUN_BODY);
    _tft->fillCircle(sunX - 8, sunY - 8, 22, COLOR_WF_SUN_CORE);

    // 2. The Layered Clouds
    // Back cloud (light ice-blue / white, upper right)
    _tft->fillCircle(164, 98, 22, COLOR_WF_CLOUD_BACK);
    _tft->fillCircle(188, 108, 18, COLOR_WF_CLOUD_BACK);
    _tft->fillRoundRect(146, 104, 52, 22, 11, COLOR_WF_CLOUD_BACK);

    // Front cloud (soft sky-blue, main foreground body)
    _tft->fillCircle(78, 140, 24, COLOR_WF_CLOUD_FRONT);
    _tft->fillCircle(112, 118, 32, COLOR_WF_CLOUD_FRONT);
    _tft->fillCircle(154, 128, 28, COLOR_WF_CLOUD_FRONT);
    _tft->fillCircle(186, 142, 20, COLOR_WF_CLOUD_FRONT);
    _tft->fillRoundRect(64, 134, 134, 34, 16, COLOR_WF_CLOUD_FRONT);

    // Soft cloud base shade and top highlight
    _tft->fillRoundRect(66, 150, 130, 16, 8, COLOR_WF_CLOUD_SHADE);
    _tft->fillCircle(112, 115, 24, COLOR_WF_CLOUD_HI);

    // 3. Three Glossy Raindrops
    const int dropX[3] = {95, 128, 162};
    const int dropY[3] = {186, 202, 186};
    for (int i = 0; i < 3; i++) {
      int dx = dropX[i];
      int dy = dropY[i];
      _tft->fillTriangle(dx, dy, dx - 5, dy + 10, dx + 5, dy + 10,
                         COLOR_WF_DROP);
      _tft->fillCircle(dx, dy + 10, 5, COLOR_WF_DROP);
      _tft->drawPixel(dx - 1, dy + 9, COLOR_WF_DROP_SPEC);
    }

    // 4. Calendar Header & Divider Rule (Right Side)
    _tft->fillTriangle(284, 102, 284, 110, 278, 106, COLOR_WF_CARET);
    _tft->setTextColor(COLOR_WF_HEADER, COLOR_WF_BG);
    _tft->setTextFont(2);
    _tft->drawCentreString("Lich", 360, 98, 2);
    _tft->fillTriangle(436, 102, 436, 110, 442, 106, COLOR_WF_CARET);
    _tft->drawFastHLine(260, 122, 200, COLOR_WF_LINE);
  }

  // ── Weather Information (Left Side Bottom) ───────────────────────────────
  if (force || minChanged) {
    // Temperature (Large, e.g. "28°C")
    _tft->fillRect(32, 234, 190, 78, COLOR_WF_BG);
    char tBuf[16];
    snprintf(tBuf, sizeof(tBuf), "%.0f C", _weather.tempC);
    _tft->setTextColor(COLOR_WF_TEMP, COLOR_WF_BG);
    _tft->setTextFont(6);
    _tft->drawString(tBuf, 44, 236);
    // Degree symbol circle
    int degX = 44 + _tft->textWidth(tBuf) - 18;
    _tft->drawCircle(degX, 242, 3, COLOR_WF_TEMP);

    // Condition Text & City / Humidity
    _tft->setTextColor(COLOR_WF_WEATHER_TXT, COLOR_WF_BG);
    _tft->setTextFont(2);
    const char *cond =
        _weather.conditionText[0] ? _weather.conditionText : "Mua rao";
    _tft->drawString(cond, 44, 278);

    char subBuf[48];
    const char *city = _weather.cityName[0] ? _weather.cityName : "Ha Noi";
    snprintf(subBuf, sizeof(subBuf), "%s  |  Do am: %d%%", city,
             _weather.humidity);
    _tft->setTextColor(COLOR_WF_CAL_DIM, COLOR_WF_BG);
    _tft->drawString(subBuf, 44, 298);
  }

  // ── Clean Digital Time '10:42' (Right Side Top) ──────────────────────────
  if (force || minChanged || secChanged) {
    // Clear time rectangle
    _tft->fillRect(256, 18, 210, 68, COLOR_WF_BG);

    char hStr[6], mStr[6];
    snprintf(hStr, sizeof(hStr), "%02d", _dt.hours);
    snprintf(mStr, sizeof(mStr), "%02d", _dt.minutes);

    _tft->setTextColor(COLOR_WF_TIME, COLOR_WF_BG);
    _tft->setTextFont(7);

    // Right-centered alignment for time
    _tft->drawString(hStr, 276, 24, 7);
    if (_colonVisible) {
      _tft->drawString(":", 348, 24, 7);
    }
    _tft->drawString(mStr, 376, 24, 7);
  }

  // ── Monthly Calendar Grid (Right Side Bottom) ────────────────────────────
  if (force || minChanged) {
    // Days in month calculation (accounting for leap year)
    int year = _dt.year;
    bool isLeap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
    static const int daysPerMonth[] = {0,  31, 28, 31, 30, 31, 30,
                                       31, 31, 30, 31, 30, 31};
    int totalDays =
        (_dt.month == 2 && isLeap)
            ? 29
            : daysPerMonth[(_dt.month >= 1 && _dt.month <= 12) ? _dt.month : 1];

    // First day of month day-of-week (0 = Sunday, 1 = Monday, ..., 6 =
    // Saturday)
    int firstDow = (_dt.dayOfWeek - (_dt.day - 1) % 7 + 7) % 7;

    // Clear calendar area
    _tft->fillRect(256, 130, 210, 165, COLOR_WF_BG);
    _tft->setTextFont(2);

    // Render days grid
    for (int d = 1; d <= totalDays; d++) {
      int slot = firstDow + (d - 1);
      int col = slot % 7;
      int row = slot / 7;
      int cellX = 264 + col * 28 + 14;
      int cellY = 132 + row * 26;

      if (d == _dt.day) {
        // Today's highlight pill
        _tft->fillRoundRect(cellX - 12, cellY - 1, 24, 20, 5,
                            COLOR_WF_CAL_TODAY);
        _tft->setTextColor(COLOR_WF_TIME, COLOR_WF_CAL_TODAY);
      } else {
        _tft->setTextColor(COLOR_WF_CAL_DAY, COLOR_WF_BG);
      }

      char dBuf[4];
      snprintf(dBuf, sizeof(dBuf), "%d", d);
      _tft->drawCentreString(dBuf, cellX, cellY + 1, 2);
    }
  }

  // Update state tracking
  _lastRenderedSecond = _dt.seconds;
  _lastRenderedMinute = _dt.minutes;
  _lastRenderedHour = _dt.hours;
}

// =============================================================================
// 3. THEME 11: VINTAGE NIXIE
// Slots: ClockUI::renderPastelLofi(bool force)  (slot #11)
//        ClockUI::renderNixieTube(bool force)   (slot #07)
// Visual: Hyper-realistic glowing orange Nixie tubes '1 2 3 6' on dark wooden/
//         metal shelf with glass reflections and wire mesh glow.
//         24-hour format: 4 tubes display [H1] [H2] : [M1] [M2].
// =============================================================================
void ClockUI::renderPastelLofi(bool force) {
  bool secChanged = (_dt.seconds != _lastRenderedSecond);
  bool minChanged = (_dt.minutes != _lastRenderedMinute);
  bool hourChanged = (_dt.hours != _lastRenderedHour);

  // ── Static Background & Wooden Shelf Redraw ──────────────────────────────
  if (force) {
    _tft->fillScreen(COLOR_NX_BG);

    // Wooden shelf base at the bottom (y = 252 to 320)
    _tft->fillRect(0, 252, 480, 68, COLOR_NX_SHELF_FRONT);
    _tft->fillRect(0, 252, 480, 10, COLOR_NX_SHELF_TOP);
    _tft->drawFastHLine(0, 252, 480, COLOR_NX_SHELF_EDGE);
    _tft->drawFastHLine(0, 262, 480, 0x18A1);

    // Ambient vintage room lighting Vignette at top
    _tft->drawFastHLine(0, 0, 480, 0x0840);
    _tft->drawFastHLine(0, 1, 480, 0x0840);
  }

  // ── Nixie Tube Coordinates ───────────────────────────────────────────────
  // 4 tubes of width 84px across 480px landscape display:
  // Tube 0 (H1): x = 24
  // Tube 1 (H2): x = 130
  // Neon colon dots at center x = 240
  // Tube 2 (M1): x = 266
  // Tube 3 (M2): x = 372
  static const int TUBE_X[4] = {24, 130, 266, 372};
  const int TUBE_W = 84;
  const int TUBE_H = 202;
  const int TUBE_Y = 48;

  int digits[4] = {_dt.hours / 10, _dt.hours % 10, _dt.minutes / 10,
                   _dt.minutes % 10};

  for (int t = 0; t < 4; t++) {
    bool tubeNeedsRedraw = force;
    if (t < 2 && hourChanged)
      tubeNeedsRedraw = true;
    if (t >= 2 && minChanged)
      tubeNeedsRedraw = true;

    if (tubeNeedsRedraw) {
      int tx = TUBE_X[t];

      // 1. Shelf Glow Reflection Under This Tube
      _tft->fillRoundRect(tx + 8, 252, TUBE_W - 16, 9, 4, COLOR_NX_SHELF_GLOW);

      // 2. Antique Gunmetal Base Collar (y = 236 to 251)
      _tft->fillRoundRect(tx, 236, TUBE_W, 16, 4, COLOR_NX_BASE_COLLAR);
      _tft->drawFastHLine(tx + 4, 237, TUBE_W - 8, COLOR_NX_BASE_HI);
      _tft->drawFastHLine(tx + 2, 250, TUBE_W - 4, COLOR_NX_BASE_SHADOW);

      // 3. Glass Tube Chamber Envelope (y = 48 to 238)
      _tft->fillRoundRect(tx + 4, 52, TUBE_W - 8, 184, 24, COLOR_NX_GLASS_BG);
      _tft->drawRoundRect(tx + 4, 52, TUBE_W - 8, 184, 24, COLOR_NX_GLASS_WALL);

      // Top conical glass exhaust tip / pip
      _tft->fillTriangle(tx + 42, 42, tx + 37, 52, tx + 47, 52,
                         COLOR_NX_GLASS_WALL);
      _tft->drawPixel(tx + 42, 42, COLOR_NX_GLASS_HI);

      // 4. Wire Mesh Anode Cage & Unlit Ghost Wires
      const int meshX = tx + 14;
      const int meshY = 66;
      const int meshW = 56;
      const int meshH = 156;

      // Anode grid lines
      for (int gx = meshX + 4; gx < meshX + meshW; gx += 7) {
        _tft->drawFastVLine(gx, meshY + 6, meshH - 12, COLOR_NX_MESH);
      }
      for (int gy = meshY + 6; gy < meshY + meshH; gy += 10) {
        _tft->drawFastHLine(meshX + 4, gy, meshW - 8, COLOR_NX_MESH);
      }

      _tft->drawCircle(tx + 42, 220, 5, 0x4223); // ceramic insulator pip

      // 5. Specular Glass Highlights (Left & Right tube curves)
      _tft->drawLine(tx + 8, 72, tx + 8, 220, COLOR_NX_GLASS_SPEC);
      _tft->drawLine(tx + TUBE_W - 9, 78, tx + TUBE_W - 9, 215, COLOR_NX_MESH);
      _tft->drawPixel(tx + 12, 60, COLOR_NX_GLASS_HI);

      // 6. Active Glowing Filament Cathode Digit (52x124 pre-rendered asset)
      drawNixieFilamentDigit(_tft, tx + 16, 74, digits[t]);
    }
  }

  // ── Center Neon Indicator Colon Dots ─────────────────────────────────────
  if (force || secChanged) {
    const int dotX = 240;
    const int dot1Y = 126;
    const int dot2Y = 176;

    if (_colonVisible) {
      // Upper dot
      _tft->fillCircle(dotX, dot1Y, 6, COLOR_NX_GLOW_OUTER);
      _tft->fillCircle(dotX, dot1Y, 4, COLOR_NX_GLOW_MID);
      _tft->fillCircle(dotX, dot1Y, 2, COLOR_NX_CORE);
      // Lower dot
      _tft->fillCircle(dotX, dot2Y, 6, COLOR_NX_GLOW_OUTER);
      _tft->fillCircle(dotX, dot2Y, 4, COLOR_NX_GLOW_MID);
      _tft->fillCircle(dotX, dot2Y, 2, COLOR_NX_CORE);
    } else {
      _tft->fillCircle(dotX, dot1Y, 6, COLOR_NX_BG);
      _tft->fillCircle(dotX, dot1Y, 3, COLOR_NX_MESH);
      _tft->fillCircle(dotX, dot2Y, 6, COLOR_NX_BG);
      _tft->fillCircle(dotX, dot2Y, 3, COLOR_NX_MESH);
    }
  }

  // Update state tracking
  _lastRenderedSecond = _dt.seconds;
  _lastRenderedMinute = _dt.minutes;
  _lastRenderedHour = _dt.hours;
}

// ── Dedicated implementation for THEME_NIXIE_TUBE (#07) ─────────────────────
void ClockUI::renderNixieTube(bool force) {
  // Shares the hyper-realistic Vintage Nixie renderer
  renderPastelLofi(force);
}
