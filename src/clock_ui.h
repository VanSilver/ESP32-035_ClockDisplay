#ifndef CLOCK_UI_H
#define CLOCK_UI_H

#include <Arduino.h>
#include <TFT_eSPI.h>
#include "gif_player.h"

// Backlight and LDR pin configuration for ESP32-3248S035
#define TFT_BL_PIN       27
#define LDR_SENSOR_PIN   34
#define PWM_LEDC_CHANNEL 0
#define PWM_FREQUENCY    5000
#define PWM_RESOLUTION   8

#ifndef CLOCK_THEME_DEFINED
#define CLOCK_THEME_DEFINED
// Theme enumeration (16 exact templates from template.html + GIF Wallpaper = 17 themes)
enum ClockTheme {
    THEME_MINIMAL_BOLD      = 0,   // #01 Minimalist Bold
    THEME_FLIP_RETRO        = 1,   // #02 Flip Clock Retro
    THEME_CYBER_HUD         = 2,   // #03 Cyberpunk Neon HUD
    THEME_POMODORO          = 3,   // #04 Pomodoro Focus Timer
    THEME_WEATHER_STATION   = 4,   // #05 Weather & Desk Station
    THEME_BRAUN_CLASSIC     = 5,   // #06 Braun / Dieter Rams Classic
    THEME_NIXIE_TUBE        = 6,   // #07 Nixie Tube Warm Glow
    THEME_TERMINAL_HACKER   = 7,   // #08 Matrix / Terminal Hacker
    THEME_SWISS_RAILWAY     = 8,   // #09 Swiss Railway Mondaine
    THEME_PIXEL_8BIT        = 9,   // #10 Retro Gaming 8-Bit
    THEME_PASTEL_LOFI       = 10,  // #11 Pastel Aesthetic / Lo-Fi
    THEME_BINARY_BCD        = 11,  // #12 Split Binary & Digital
    THEME_AVIATION_HUD      = 12,  // #13 Aviation Cockpit / Altimeter
    THEME_LED_7SEGMENT      = 13,  // #14 LED 7-Segment Digital Clock
    THEME_CALENDAR_SPLIT    = 14,  // #15 Calendar & Schedule Split
    THEME_SUN_MOON_ARC      = 15,  // #16 Sun & Moon Day Progress
    THEME_GIF_WALLPAPER     = 16,  // #17 Animated GIF Wallpaper
    THEME_COUNT             = 17,

    // Backward-compatibility aliases
    THEME_SMARTHOME_IOT     = THEME_LED_7SEGMENT,
    THEME_MODERN_DIGITAL    = THEME_MINIMAL_BOLD,
    THEME_RETRO_FLIP        = THEME_FLIP_RETRO,
    THEME_CYBERPUNK         = THEME_CYBER_HUD,
    THEME_CYBERPUNK_HUD     = THEME_CYBER_HUD,
    THEME_ANALOG            = THEME_BRAUN_CLASSIC,
    THEME_ANALOG_CLOCK      = THEME_BRAUN_CLASSIC,
    THEME_GIF_PLAYER        = THEME_GIF_WALLPAPER,
    THEME_PAPER_LIGHT       = THEME_BRAUN_CLASSIC,
    THEME_BENTO_NORDIC      = THEME_WEATHER_STATION,
    THEME_SWISS_MINIMAL     = THEME_SWISS_RAILWAY
};
#endif

// Weather codes based on WMO standards
enum WeatherConditionCode {
    WEATHER_CLEAR        = 0,
    WEATHER_MAINLY_CLEAR = 1,
    WEATHER_PARTLY_CLOUD = 2,
    WEATHER_OVERCAST     = 3,
    WEATHER_FOG          = 45,
    WEATHER_DRIZZLE      = 51,
    WEATHER_RAIN         = 61,
    WEATHER_HEAVY_RAIN   = 65,
    WEATHER_SNOW         = 71,
    WEATHER_THUNDERSTORM = 95
};

// State structures
struct ClockDateTime {
    int hours;
    int minutes;
    int seconds;
    int day;
    int month;
    int year;
    int dayOfWeek; // 0 = Sun, 1 = Mon, ..., 6 = Sat
};

struct ClockWeather {
    float tempC;
    int humidity;
    int weatherCode;
    char cityName[32];
    char conditionText[32];
    bool valid;
};

struct ClockNetwork {
    bool wifiConnected;
    bool apMode;
    int rssi;
    char ipStr[24];
};

struct FlipAnimState {
    int oldVal;
    int newVal;
    bool animating;
    unsigned long startMillis;
    uint16_t duration; // ms
};

class ClockUI {
public:
    ClockUI();
    ~ClockUI();

    // Initialize display and UI engine
    void begin(TFT_eSPI* tft);

    // Data update methods
    void setTime(int hours, int minutes, int seconds, int day, int month, int year, int dayOfWeek);
    void setWeather(float tempC, int humidity, int weatherCode, const char* cityName, const char* conditionText);
    void setNetwork(bool wifiConnected, const char* ipStr, int rssi, bool apMode);
    void setSystemStats(uint32_t freeHeapKB, float cpuTempC);

    // Theme control
    void setTheme(ClockTheme theme);
    ClockTheme getTheme() const { return _currentTheme; }
    void nextTheme();
    const char* getThemeName(ClockTheme theme) const;

    // Pomodoro Timer Controls (#04)
    void togglePomodoro();
    void resetPomodoro();
    void togglePomoMode();
    void setPomodoroActive(bool run);
    void setPomodoroState(bool running, int remaining, int mode, int completed);
    bool isPomodoroRunning() const { return _pomoRunning; }
    int  getPomodoroRemaining() const { return _pomoRemainingSec; }
    int  getPomodoroMode() const { return _pomoMode; }
    int  getPomodoroCompleted() const { return _pomoCompleted; }

    // Smart Home IoT Controls (#14)
    void toggleIoTDevice(int idx);
    void setIoTDevice(int idx, bool state);
    bool getIoTDeviceState(int idx) const;

    // Brightness & LDR Auto-control
    void setAutoBrightness(bool enabled);
    bool isAutoBrightness() const { return _autoBrightnessEnabled; }
    void setManualBrightness(uint8_t brightness);
    uint8_t getBrightness() const { return _currentBrightness; }
    uint16_t getLdrRaw() const { return _rawLdr; }
    uint8_t getLdrPercent() const;

    // Animation toggle
    void setAnimationsEnabled(bool enabled) { _animationsEnabled = enabled; }
    bool areAnimationsEnabled() const { return _animationsEnabled; }

    // Periodic tick: call in Arduino loop()
    void tick();

    // Force full redraw (e.g. after theme change or wake up)
    void forceFullRedraw();

    // Load active GIF wallpaper
    bool setGifWallpaper(const char* gifPath);

private:
    TFT_eSPI* _tft;

    // Sprites for flicker-free double buffering
    TFT_eSprite* _sprTime;
    TFT_eSprite* _sprWeather;
    TFT_eSprite* _sprStatus;
    TFT_eSprite* _sprSeconds;

    // Flip animation states for hours, minutes, and seconds
    FlipAnimState _flipHour;
    FlipAnimState _flipMin;
    FlipAnimState _flipSec;

    // State
    ClockTheme _currentTheme;
    ClockDateTime _dt;
    ClockWeather _weather;
    ClockNetwork _net;

    // System Telemetry
    uint32_t _freeHeapKB;
    float _cpuTempC;

    // Pomodoro (#04) state
    bool _pomoRunning;
    int _pomoTotalSec;
    int _pomoRemainingSec;
    int _pomoMode; // 0: Focus 25m, 1: Break 5m
    int _pomoCompleted;
    unsigned long _lastPomoTickMillis;

    // Smart Home IoT (#14) state
    bool _iotStates[4]; // 0: Lamp, 1: Fan, 2: AC, 3: Speaker

    // Hardware control
    bool _autoBrightnessEnabled;
    uint8_t _manualBrightness;
    uint8_t _currentBrightness;
    uint16_t _rawLdr;
    float _filteredLdr;
    unsigned long _lastLdrCheckMillis;

    // Animation & timing
    bool _animationsEnabled;
    bool _colonVisible;
    bool _lastCursorVis;
    uint8_t _lastRenderedIotMask;
    int _lastOrbX, _lastOrbY;
    unsigned long _lastCyberStatUpdate;
    unsigned long _lastSecMillis;
    unsigned long _lastAnimMillis;
    unsigned long _lastFastTickMillis;
    uint8_t _animFrame;
    int _lastRenderedSecond;
    int _lastRenderedMinute;
    int _lastRenderedHour;

    // GIF playback support
    String _activeGifPath;

    // Helper routines
    void initSprites();
    void updateAutoBrightness();
    void setBacklightPwm(uint8_t duty);

    // Theme renderers (16 templates + GIF wallpaper)
    void renderMinimalBold(bool force);      // #01
    void renderFlipRetro(bool force);        // #02
    void renderPaperFlipCard(int screenX, int screenY, int w, int h, 
                            const char* oldText, const char* newText, float progress, int fontNum);
    void renderCyberHud(bool force);         // #03
    void renderPomodoro(bool force);         // #04
    void renderWeatherStation(bool force);   // #05
    void renderBraunClassic(bool force);     // #06
    void renderNixieTube(bool force);        // #07
    void renderTerminalHacker(bool force);   // #08
    void renderSwissRailway(bool force);     // #09
    void renderPixel8Bit(bool force);        // #10
    void renderPastelLofi(bool force);       // #11
    void renderBinaryBcd(bool force);        // #12
    void renderAviationHud(bool force);      // #13
    void renderLed7Segment(bool force);      // #14
    void renderSmarthomeIot(bool force) { renderLed7Segment(force); } // Alias
    void renderCalendarSplit(bool force);    // #15
    void renderSunMoonArc(bool force);       // #16
    void renderGifWallpaper(bool force);     // #17

    // 7-Segment LED Helper
    void draw7SegmentDigit(int x, int y, int w, int h, int t, int digit, uint16_t onColor, uint16_t offColor);

    // Weather icon drawing
    void drawWeatherIcon(TFT_eSPI* target, int x, int y, int code, uint8_t animStep, uint16_t bgClearColor = 0x10C5);

    // Vector Digit & Typography Helpers
    void drawChunkyDigit(TFT_eSPI* target, int x, int y, char digit, int w, int h, int thick, uint16_t color);
    void drawChunkyTime(TFT_eSPI* target, int x, int y, int hours, int minutes, int digitW, int digitH, int thick, 
                        uint16_t color, uint16_t colonColor, bool colonVis, uint16_t dimColonColor = 0);

    // Geometry helpers for analog clock & HUD
    void drawHand(int centerX, int centerY, float angleDeg, int length, int width, uint16_t color);
    void drawAnalogTickMarks(int centerX, int centerY, int radius, uint16_t hourCol, uint16_t minCol);
};

extern ClockUI clockUI;

#endif // CLOCK_UI_H
