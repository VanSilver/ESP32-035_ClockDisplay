#include "clock_ui.h"
#include <math.h>

ClockUI clockUI;

// Color palette definitions (RGB565)
#define COLOR_BLACK           0x0000
#define COLOR_WHITE           0xFFFF
#define COLOR_DARK_GREY       0x2124
#define COLOR_LIGHT_GREY      0xDEFB
#define COLOR_SLATE_GREY      0x63B2
#define COLOR_AMBER           0xFCE0
#define COLOR_ORANGE          0xFD00
#define COLOR_RED             0xD924
#define COLOR_GREEN           0x262B
#define COLOR_CYAN            0x07FF
#define COLOR_BLUE            0x257F
#define COLOR_PINK            0xF814
#define COLOR_YELLOW          0xFFE0

// #01 Minimalist Bold
#define COLOR_MINIMAL_BG      0x0841  // #050505
#define COLOR_MINIMAL_TIME_H  0xFFFF  // White
#define COLOR_MINIMAL_TIME_M  0x9535  // #94A3B8 Slate
#define COLOR_MINIMAL_SEC_BAR 0xFCE0  // #F59E0B Amber

// #02 Flip Clock Retro
#define COLOR_FLIP_DESK_BG    0x10A2  // #141416
#define COLOR_FLIP_CARD_BG    0x2125  // #26272B
#define COLOR_FLIP_DIGIT      0xF79E  // #F3F1EC Ivory
#define COLOR_FLIP_AMPM       0xFD00  // #F97316 Orange
#define COLOR_FLIP_CREASE     0x0841  // Crease shadow line
#define COLOR_FLIP_HINGE      0x4A69  // Metal hinge clip

// #03 Cyberpunk Neon HUD
#define COLOR_CYBER_BG        0x0063  // #060B19
#define COLOR_CYBER_CYAN      0x07FF  // #00F5D4
#define COLOR_CYBER_PINK      0xF814  // #FF2A85
#define COLOR_CYBER_YELLOW    0xFFE0  // #FCEE0A

// #04 Pomodoro Focus
#define COLOR_POMO_BG         0x10C5  // #111827
#define COLOR_POMO_CARD       0x1947  // #1F2937
#define COLOR_POMO_RED        0xF204  // #EF4444
#define COLOR_POMO_GREEN      0x15A6  // #10B981

// #05 Weather & Desk Station
#define COLOR_WEATHER_BG      0x08A5  // #0F172A
#define COLOR_WEATHER_CARD    0x1947  // #1E293B
#define COLOR_WEATHER_AMBER   0xFDE0  // #FBBF24
#define COLOR_WEATHER_SKY     0x3DF9  // #38BDF8

// #06 Braun Classic
#define COLOR_BRAUN_BG        0xE71C  // #E5E7EB
#define COLOR_BRAUN_DIAL      0xFFFF  // #F9FAFB
#define COLOR_BRAUN_HAND      0x10A2  // #111827
#define COLOR_BRAUN_YELLOW    0xFCE0  // #F59E0B

// #07 Nixie Tube
#define COLOR_NIXIE_BG        0x0840  // #0D0705
#define COLOR_NIXIE_TUBE      0x1881  // #1C110B
#define COLOR_NIXIE_GLOW      0xFD80  // #FF7B00
#define COLOR_NIXIE_MESH      0x38A0  // Dark wire mesh

// #08 Terminal Hacker
#define COLOR_TERM_BG         0x0040  // #020604
#define COLOR_TERM_GREEN      0x262B  // #22C55E
#define COLOR_TERM_BRIGHT     0x4EEB  // #4ADE80
#define COLOR_TERM_DIM        0x12A5  // #14532D

// #09 Swiss Railway
#define COLOR_SWISS_BG        0xFFFF  // White
#define COLOR_SWISS_MARKER    0x08C5  // #0F172A
#define COLOR_SWISS_RED       0xD924  // #DC2626
#define COLOR_SWISS_CARD      0x08C5  // #0F172A

// #10 Retro Gaming 8-Bit
#define COLOR_8BIT_SKY        0x18D3  // #1E1B4B
#define COLOR_8BIT_GRASS      0x1529  // #16A34A
#define COLOR_8BIT_COIN       0xFDE0  // #FACC15
#define COLOR_8BIT_HP         0xF204  // #F43F5E

// #11 Pastel Lo-Fi
#define COLOR_PASTEL_BG       0xFF3E  // #FDF8F5 Warm Cream
#define COLOR_PASTEL_CARD     0xFFFF  // Pure White
#define COLOR_PASTEL_PINK     0xFDE8  // #FBCFE8
#define COLOR_PASTEL_MINT     0xDF7B  // #DCFCE7
#define COLOR_PASTEL_CHARCOAL 0x39E9  // #3F3D56

// #12 Binary BCD
#define COLOR_BCD_BG          0x0882  // #090D16
#define COLOR_BCD_ON          0x3DF9  // #38BDF8
#define COLOR_BCD_OFF         0x1947  // #1E293B

// #13 Aviation HUD
#define COLOR_AVI_BG          0x10A3  // #11161D
#define COLOR_AVI_SKY         0x0439  // #0284C7
#define COLOR_AVI_GROUND      0x9201  // #92400E
#define COLOR_AVI_ORANGE      0xFD47  // #FB923C

// #14 LED 7-Segment Digital Clock
#define COLOR_LED7_BEZEL      0x0841  // Dark acrylic border (#0A0C10)
#define COLOR_LED7_BG         0x0000  // Pitch black display glass
#define COLOR_LED7_ON         0xF800  // Bright Glowing Red LED (#FF0000)
#define COLOR_LED7_OFF        0x2000  // Faint unlit segment silhouette (#300000)
#define COLOR_LED7_ACCENT     0xFA08  // Warm Red LED text (#FF4500)
#define COLOR_LED7_DIM        0x6000  // Dim red secondary text (#700000)

// #15 Calendar Split
#define COLOR_CAL_BG          0x10A3  // #12131A
#define COLOR_CAL_CARD        0x18E5  // #1C1E29
#define COLOR_CAL_TODAY       0x633E  // #6366F1
#define COLOR_CAL_TASK        0x2146  // #252836

// #16 Sun & Moon Arc
#define COLOR_SUN_BG_TOP      0x0863  // #090D1F
#define COLOR_SUN_BG_BOT      0x1947  // #1E293B
#define COLOR_SUN_GOLD        0xFCE0  // #F59E0B
#define COLOR_SUN_MOON        0x847F  // #818CF8

ClockUI::ClockUI()
    : _tft(nullptr)
    , _sprTime(nullptr)
    , _sprWeather(nullptr)
    , _sprStatus(nullptr)
    , _sprSeconds(nullptr)
    , _currentTheme(THEME_MINIMAL_BOLD)
    , _freeHeapKB(218)
    , _cpuTempC(38.5f)
    , _pomoRunning(false)
    , _pomoTotalSec(25 * 60)
    , _pomoRemainingSec(25 * 60)
    , _pomoMode(0) // 0: 25m Focus, 1: 5m Break
    , _pomoCompleted(4)
    , _lastPomoTickMillis(0)
    , _autoBrightnessEnabled(true)
    , _manualBrightness(255)
    , _currentBrightness(255)
    , _rawLdr(1000)
    , _filteredLdr(1000.0f)
    , _lastLdrCheckMillis(0)
    , _animationsEnabled(true)
    , _colonVisible(true)
    , _lastCursorVis(false)
    , _lastRenderedIotMask(0xFF)
    , _lastOrbX(240)
    , _lastOrbY(180)
    , _lastCyberStatUpdate(0)
    , _lastSecMillis(0)
    , _lastAnimMillis(0)
    , _lastFastTickMillis(0)
    , _animFrame(0)
    , _lastRenderedSecond(-1)
    , _lastRenderedMinute(-1)
    , _lastRenderedHour(-1)
    , _activeGifPath("/sample.gif")
{
    // Initialize IoT states (0: Lamp, 1: Fan, 2: AC, 3: Speaker)
    _iotStates[0] = true;
    _iotStates[1] = true;
    _iotStates[2] = false;
    _iotStates[3] = true;

    // Initialize flip animation states
    _flipHour = { -1, -1, false, 0, 260 };
    _flipMin  = { -1, -1, false, 0, 260 };
    _flipSec  = { -1, -1, false, 0, 180 };

    // Default initial time
    _dt.hours = 22;
    _dt.minutes = 24;
    _dt.seconds = 0;
    _dt.day = 28;
    _dt.month = 11;
    _dt.year = 2026;
    _dt.dayOfWeek = 6; // Saturday

    // Default weather
    _weather.tempC = 28.0f;
    _weather.humidity = 65;
    _weather.weatherCode = 1; // Mainly Clear
    snprintf(_weather.cityName, sizeof(_weather.cityName), "TP. Ho Chi Minh");
    snprintf(_weather.conditionText, sizeof(_weather.conditionText), "Nang nhe, it may");
    _weather.valid = true;

    // Default network
    _net.wifiConnected = false;
    _net.apMode = true;
    _net.rssi = -42;
    snprintf(_net.ipStr, sizeof(_net.ipStr), "192.168.4.1");
}

ClockUI::~ClockUI() {
    if (_sprTime) { _sprTime->deleteSprite(); delete _sprTime; }
    if (_sprWeather) { _sprWeather->deleteSprite(); delete _sprWeather; }
    if (_sprStatus) { _sprStatus->deleteSprite(); delete _sprStatus; }
    if (_sprSeconds) { _sprSeconds->deleteSprite(); delete _sprSeconds; }
}

void ClockUI::begin(TFT_eSPI* tft) {
    _tft = tft;

    // Initialize Backlight PWM via LEDC
    ledcSetup(PWM_LEDC_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);
    ledcAttachPin(TFT_BL_PIN, PWM_LEDC_CHANNEL);
    setBacklightPwm(_currentBrightness);

    // Initialize LDR sensor pin
    pinMode(LDR_SENSOR_PIN, INPUT);

    // Initialize sprites
    initSprites();

    // Initialize GIF playback engine with TFT display
    gifPlayer.begin(_tft);

    // Clear display and render initial frame
    forceFullRedraw();
}

void ClockUI::initSprites() {
    if (!_tft) return;

    // Dedicated component sprites to prevent full-frame buffer malloc failure
    // Time sprite: 280 x 96 (16-bit RGB565) = ~53.7 KB
    if (!_sprTime) {
        _sprTime = new TFT_eSprite(_tft);
        _sprTime->setColorDepth(16);
        _sprTime->createSprite(280, 96);
    }

    // Weather sprite: 165 x 90 (16-bit) = ~29.7 KB
    if (!_sprWeather) {
        _sprWeather = new TFT_eSprite(_tft);
        _sprWeather->setColorDepth(16);
        _sprWeather->createSprite(165, 90);
    }

    // Status sprite: 480 x 26 (16-bit) = ~24.9 KB
    if (!_sprStatus) {
        _sprStatus = new TFT_eSprite(_tft);
        _sprStatus->setColorDepth(16);
        _sprStatus->createSprite(480, 26);
    }

    // Seconds sprite: 60 x 72 (16-bit) = ~8.6 KB
    if (!_sprSeconds) {
        _sprSeconds = new TFT_eSprite(_tft);
        _sprSeconds->setColorDepth(16);
        _sprSeconds->createSprite(60, 72);
    }
}

void ClockUI::setBacklightPwm(uint8_t duty) {
    _currentBrightness = duty;
    ledcWrite(PWM_LEDC_CHANNEL, duty);
}

void ClockUI::setAutoBrightness(bool enabled) {
    _autoBrightnessEnabled = enabled;
    if (!enabled) {
        setBacklightPwm(_manualBrightness);
    }
}

void ClockUI::setManualBrightness(uint8_t brightness) {
    _manualBrightness = brightness;
    if (!_autoBrightnessEnabled) {
        setBacklightPwm(brightness);
    }
}

uint8_t ClockUI::getLdrPercent() const {
    int pct = map((int)_filteredLdr, 350, 3600, 100, 10);
    if (pct < 5) pct = 5;
    if (pct > 100) pct = 100;
    return (uint8_t)pct;
}

void ClockUI::updateAutoBrightness() {
    _rawLdr = analogRead(LDR_SENSOR_PIN);
    // Exponential Moving Average filter
    _filteredLdr = (_filteredLdr * 0.85f) + (_rawLdr * 0.15f);

    if (_autoBrightnessEnabled) {
        // Boosted brightness curve (1.5x brighter):
        // Bright room (low ADC ~200..600) -> Duty 240..255 (maximum vibrant backlight)
        // Dark room (high ADC ~3000..4095) -> Duty stays >= 145 (raised floor from 90, 1.5x brighter in darkness)
        int baseDuty = map((int)_filteredLdr, 350, 3600, 255, 145);
        int targetDuty = (int)(baseDuty * 1.5f);
        if (targetDuty < 145) targetDuty = 145;
        if (targetDuty > 255) targetDuty = 255;

        // Smooth step to prevent visible flickering
        int diff = targetDuty - (int)_currentBrightness;
        if (abs(diff) > 1) {
            setBacklightPwm((uint8_t)(_currentBrightness + (diff > 0 ? 2 : -2)));
        }
    }

    // Periodic brightness debug logging every 5 seconds for hardware verification
    static unsigned long lastLog = 0;
    if (millis() - lastLog >= 5000) {
        lastLog = millis();
        Serial.printf("[Brightness] rawLDR=%d, filtered=%.1f, duty=%d (Auto=%s)\n",
                      _rawLdr, _filteredLdr, _currentBrightness, _autoBrightnessEnabled ? "ON" : "OFF");
    }
}

void ClockUI::setTime(int hours, int minutes, int seconds, int day, int month, int year, int dayOfWeek) {
    _dt.hours = hours;
    _dt.minutes = minutes;
    _dt.seconds = seconds;
    _dt.day = day;
    _dt.month = month;
    _dt.year = year;
    _dt.dayOfWeek = dayOfWeek;
}

void ClockUI::setWeather(float tempC, int humidity, int weatherCode, const char* cityName, const char* conditionText) {
    _weather.tempC = tempC;
    _weather.humidity = humidity;
    _weather.weatherCode = weatherCode;
    if (cityName) {
        strncpy(_weather.cityName, cityName, sizeof(_weather.cityName) - 1);
        _weather.cityName[sizeof(_weather.cityName) - 1] = '\0';
    }
    if (conditionText) {
        strncpy(_weather.conditionText, conditionText, sizeof(_weather.conditionText) - 1);
        _weather.conditionText[sizeof(_weather.conditionText) - 1] = '\0';
    }
    _weather.valid = true;
}

void ClockUI::setNetwork(bool wifiConnected, const char* ipStr, int rssi, bool apMode) {
    _net.wifiConnected = wifiConnected;
    _net.apMode = apMode;
    _net.rssi = rssi;
    if (ipStr) {
        strncpy(_net.ipStr, ipStr, sizeof(_net.ipStr) - 1);
        _net.ipStr[sizeof(_net.ipStr) - 1] = '\0';
    }
}

void ClockUI::setSystemStats(uint32_t freeHeapKB, float cpuTempC) {
    _freeHeapKB = freeHeapKB;
    _cpuTempC = cpuTempC;
}

void ClockUI::setTheme(ClockTheme theme) {
    if (theme >= THEME_COUNT) return;
    if (_currentTheme != theme) {
        if (_currentTheme == THEME_GIF_WALLPAPER) {
            gifPlayer.stop();
        }

        _currentTheme = theme;
        forceFullRedraw();

        if (_currentTheme == THEME_GIF_WALLPAPER) {
            gifPlayer.openFile(_activeGifPath.c_str());
            gifPlayer.play();
        }
    }
}

void ClockUI::nextTheme() {
    int next = ((int)_currentTheme + 1) % THEME_COUNT;
    setTheme((ClockTheme)next);
}

const char* ClockUI::getThemeName(ClockTheme theme) const {
    switch (theme) {
        case THEME_MINIMAL_BOLD:    return "Minimalist Bold (#01)";
        case THEME_FLIP_RETRO:      return "Flip Clock Retro (#02)";
        case THEME_CYBER_HUD:       return "Cyberpunk Neon HUD (#03)";
        case THEME_POMODORO:        return "Pomodoro Focus Timer (#04)";
        case THEME_WEATHER_STATION: return "Weather & Desk Station (#05)";
        case THEME_BRAUN_CLASSIC:   return "Braun / Dieter Rams (#06)";
        case THEME_NIXIE_TUBE:      return "Nixie Tube Warm Glow (#07)";
        case THEME_TERMINAL_HACKER: return "Matrix / Terminal Hacker (#08)";
        case THEME_SWISS_RAILWAY:   return "Swiss Railway Mondaine (#09)";
        case THEME_PIXEL_8BIT:      return "Retro Gaming 8-Bit (#10)";
        case THEME_PASTEL_LOFI:     return "Pastel Aesthetic / Lo-Fi (#11)";
        case THEME_BINARY_BCD:      return "Split Binary & Digital (#12)";
        case THEME_AVIATION_HUD:    return "Aviation Cockpit HUD (#13)";
        case THEME_LED_7SEGMENT:    return "LED 7-Doan (#14)";
        case THEME_CALENDAR_SPLIT:  return "Calendar & Schedule Split (#15)";
        case THEME_SUN_MOON_ARC:    return "Sun & Moon Day Progress (#16)";
        case THEME_GIF_WALLPAPER:   return "Animated GIF Wallpaper (#17)";
        default:                    return "Unknown Theme";
    }
}

// Pomodoro Controls
void ClockUI::togglePomodoro() {
    _pomoRunning = !_pomoRunning;
    _lastPomoTickMillis = millis();
}

void ClockUI::resetPomodoro() {
    _pomoRunning = false;
    _pomoRemainingSec = (_pomoMode == 0) ? (25 * 60) : (5 * 60);
    _pomoTotalSec = _pomoRemainingSec;
}

void ClockUI::togglePomoMode() {
    _pomoMode = (_pomoMode == 0) ? 1 : 0;
    _pomoRunning = false;
    _pomoRemainingSec = (_pomoMode == 0) ? (25 * 60) : (5 * 60);
    _pomoTotalSec = _pomoRemainingSec;
}

void ClockUI::setPomodoroActive(bool run) {
    _pomoRunning = run;
    _lastPomoTickMillis = millis();
}

void ClockUI::setPomodoroState(bool running, int remaining, int mode, int completed) {
    _pomoRunning = running;
    _pomoRemainingSec = remaining;
    _pomoMode = mode;
    _pomoTotalSec = (mode == 0) ? (25 * 60) : (5 * 60);
    _pomoCompleted = completed;
}

// Smart Home IoT Controls
void ClockUI::toggleIoTDevice(int idx) {
    if (idx >= 0 && idx < 4) {
        _iotStates[idx] = !_iotStates[idx];
    }
}

void ClockUI::setIoTDevice(int idx, bool state) {
    if (idx >= 0 && idx < 4) {
        _iotStates[idx] = state;
    }
}

bool ClockUI::getIoTDeviceState(int idx) const {
    if (idx >= 0 && idx < 4) return _iotStates[idx];
    return false;
}

bool ClockUI::setGifWallpaper(const char* gifPath) {
    if (!gifPath || strlen(gifPath) == 0) return false;
    _activeGifPath = String(gifPath);
    if (_currentTheme == THEME_GIF_WALLPAPER) {
        gifPlayer.stop();
        bool ok = gifPlayer.openFile(_activeGifPath.c_str());
        if (ok) {
            gifPlayer.play();
        }
        return ok;
    }
    return true;
}

void ClockUI::forceFullRedraw() {
    _lastRenderedSecond = -1;
    _lastRenderedMinute = -1;
    _lastRenderedHour   = -1;
    _lastRenderedIotMask = 0xFF;
    _lastCyberStatUpdate = 0;

    if (!_tft) return;

    // Reset flip animation states
    _flipHour = { -1, -1, false, 0, 260 };
    _flipMin  = { -1, -1, false, 0, 260 };
    _flipSec  = { -1, -1, false, 0, 180 };

    switch (_currentTheme) {
        case THEME_MINIMAL_BOLD:    renderMinimalBold(true); break;
        case THEME_FLIP_RETRO:      renderFlipRetro(true); break;
        case THEME_CYBER_HUD:       renderCyberHud(true); break;
        case THEME_POMODORO:        renderPomodoro(true); break;
        case THEME_WEATHER_STATION: renderWeatherStation(true); break;
        case THEME_BRAUN_CLASSIC:   renderBraunClassic(true); break;
        case THEME_NIXIE_TUBE:      renderNixieTube(true); break;
        case THEME_TERMINAL_HACKER: renderTerminalHacker(true); break;
        case THEME_SWISS_RAILWAY:   renderSwissRailway(true); break;
        case THEME_PIXEL_8BIT:      renderPixel8Bit(true); break;
        case THEME_PASTEL_LOFI:     renderPastelLofi(true); break;
        case THEME_BINARY_BCD:      renderBinaryBcd(true); break;
        case THEME_AVIATION_HUD:    renderAviationHud(true); break;
        case THEME_LED_7SEGMENT:    renderLed7Segment(true); break;
        case THEME_CALENDAR_SPLIT:  renderCalendarSplit(true); break;
        case THEME_SUN_MOON_ARC:    renderSunMoonArc(true); break;
        case THEME_GIF_WALLPAPER:   renderGifWallpaper(true); break;
        default:                    renderMinimalBold(true); break;
    }
}

void ClockUI::tick() {
    unsigned long now = millis();

    // 1. LDR Auto Brightness Update (~every 300ms)
    if (now - _lastLdrCheckMillis >= 300) {
        _lastLdrCheckMillis = now;
        updateAutoBrightness();
    }

    // 2. Pomodoro countdown tick (every 1000ms)
    if (_pomoRunning && (now - _lastPomoTickMillis >= 1000)) {
        _lastPomoTickMillis = now;
        if (_pomoRemainingSec > 0) {
            _pomoRemainingSec--;
        } else {
            // Session completed!
            _pomoRunning = false;
            if (_pomoMode == 0) {
                _pomoCompleted = (_pomoCompleted + 1) % 7;
                _pomoMode = 1; // switch to break
                _pomoRemainingSec = 5 * 60;
            } else {
                _pomoMode = 0; // switch to focus
                _pomoRemainingSec = 25 * 60;
            }
            _pomoTotalSec = _pomoRemainingSec;
        }
    }

    // 3. Blinking colon toggle & animation frame tick (every 500ms)
    if (now - _lastAnimMillis >= 500) {
        _lastAnimMillis = now;
        _colonVisible = !_colonVisible;
        _animFrame++;
    }

    // 4. Dispatch active theme renderer
    switch (_currentTheme) {
        case THEME_MINIMAL_BOLD:    renderMinimalBold(false); break;
        case THEME_FLIP_RETRO:      renderFlipRetro(false); break;
        case THEME_CYBER_HUD:       renderCyberHud(false); break;
        case THEME_POMODORO:        renderPomodoro(false); break;
        case THEME_WEATHER_STATION: renderWeatherStation(false); break;
        case THEME_BRAUN_CLASSIC:   renderBraunClassic(false); break;
        case THEME_NIXIE_TUBE:      renderNixieTube(false); break;
        case THEME_TERMINAL_HACKER: renderTerminalHacker(false); break;
        case THEME_SWISS_RAILWAY:   renderSwissRailway(false); break;
        case THEME_PIXEL_8BIT:      renderPixel8Bit(false); break;
        case THEME_PASTEL_LOFI:     renderPastelLofi(false); break;
        case THEME_BINARY_BCD:      renderBinaryBcd(false); break;
        case THEME_AVIATION_HUD:    renderAviationHud(false); break;
        case THEME_LED_7SEGMENT:    renderLed7Segment(false); break;
        case THEME_CALENDAR_SPLIT:  renderCalendarSplit(false); break;
        case THEME_SUN_MOON_ARC:    renderSunMoonArc(false); break;
        case THEME_GIF_WALLPAPER:   renderGifWallpaper(false); break;
        default:                    renderMinimalBold(false); break;
    }
}

// ============================================================================
// CHUNKY VECTOR DIGIT RENDERER
// ============================================================================
void ClockUI::drawChunkyDigit(TFT_eSPI* target, int x, int y, char digit, int w, int h, int thick, uint16_t color) {
    if (!target) return;
    int r = thick / 2;
    int midY = y + (h / 2) - (thick / 2);
    int botY = y + h - thick;
    int rightX = x + w - thick;
    int halfH = h / 2;

    static const uint8_t segs[10] = {
        0b00111111, // 0: A, B, C, D, E, F
        0b00000110, // 1: B, C
        0b01011011, // 2: A, B, G, E, D
        0b01001111, // 3: A, B, G, C, D
        0b01100110, // 4: F, G, B, C
        0b01101101, // 5: A, F, G, C, D
        0b01111101, // 6: A, F, E, D, C, G
        0b00000111, // 7: A, B, C
        0b01111111, // 8: All
        0b01101111  // 9: A, B, C, D, F, G
    };

    if (digit < '0' || digit > '9') return;
    uint8_t mask = segs[digit - '0'];

    // Seg A (top horizontal)
    if (mask & 0x01) target->fillRoundRect(x + 2, y, w - 4, thick, r, color);
    // Seg B (top-right vertical)
    if (mask & 0x02) target->fillRoundRect(rightX, y + 2, thick, halfH - 2, r, color);
    // Seg C (bottom-right vertical)
    if (mask & 0x04) target->fillRoundRect(rightX, midY + 2, thick, halfH - 2, r, color);
    // Seg D (bottom horizontal)
    if (mask & 0x08) target->fillRoundRect(x + 2, botY, w - 4, thick, r, color);
    // Seg E (bottom-left vertical)
    if (mask & 0x10) target->fillRoundRect(x, midY + 2, thick, halfH - 2, r, color);
    // Seg F (top-left vertical)
    if (mask & 0x20) target->fillRoundRect(x, y + 2, thick, halfH - 2, r, color);
    // Seg G (middle horizontal)
    if (mask & 0x40) target->fillRoundRect(x + 2, midY, w - 4, thick, r, color);
}

void ClockUI::drawChunkyTime(TFT_eSPI* target, int x, int y, int hours, int minutes, int digitW, int digitH, int thick,
                            uint16_t color, uint16_t colonColor, bool colonVis, uint16_t dimColonColor) {
    if (!target) return;
    char buf[6];
    snprintf(buf, sizeof(buf), "%02d%02d", hours, minutes);

    int curX = x;
    // Hour digit 1
    drawChunkyDigit(target, curX, y, buf[0], digitW, digitH, thick, color);
    curX += digitW + (digitW / 4);
    // Hour digit 2
    drawChunkyDigit(target, curX, y, buf[1], digitW, digitH, thick, color);
    curX += digitW + (digitW / 3);

    // Blinking Colon
    int colonR = thick / 2 + 1;
    int colonX = curX + (digitW / 6);
    uint16_t cCol = colonVis ? colonColor : dimColonColor;
    if (cCol != 0) {
        target->fillCircle(colonX, y + (digitH * 0.33f), colonR, cCol);
        target->fillCircle(colonX, y + (digitH * 0.67f), colonR, cCol);
    }
    curX += (digitW * 2) / 3;

    // Minute digit 1
    drawChunkyDigit(target, curX, y, buf[2], digitW, digitH, thick, color);
    curX += digitW + (digitW / 4);
    // Minute digit 2
    drawChunkyDigit(target, curX, y, buf[3], digitW, digitH, thick, color);
}

// ============================================================================
// GEOMETRY & ANALOG TICK HELPERS
// ============================================================================
void ClockUI::drawHand(int centerX, int centerY, float angleDeg, int length, int width, uint16_t color) {
    float rad = (angleDeg - 90.0f) * 0.0174532925f;
    int endX = centerX + (int)(cos(rad) * length);
    int endY = centerY + (int)(sin(rad) * length);

    if (width <= 1) {
        _tft->drawLine(centerX, centerY, endX, endY, color);
    } else {
        float normal = rad + 1.5707963268f;
        int halfW = width / 2;
        int dx = (int)(cos(normal) * halfW);
        int dy = (int)(sin(normal) * halfW);
        _tft->fillTriangle(centerX - dx, centerY - dy, centerX + dx, centerY + dy, endX, endY, color);
    }
}

void ClockUI::drawAnalogTickMarks(int centerX, int centerY, int radius, uint16_t hourCol, uint16_t minCol) {
    for (int i = 0; i < 60; i++) {
        float angle = i * 6.0f * 0.0174532925f;
        bool isHour = (i % 5 == 0);
        int tickLen = isHour ? 12 : 6;
        int r1 = radius - tickLen;
        int r2 = radius;

        int x1 = centerX + (int)(sin(angle) * r1);
        int y1 = centerY - (int)(cos(angle) * r1);
        int x2 = centerX + (int)(sin(angle) * r2);
        int y2 = centerY - (int)(cos(angle) * r2);

        uint16_t col = isHour ? hourCol : minCol;
        _tft->drawLine(x1, y1, x2, y2, col);
        if (isHour) {
            _tft->drawLine(x1 + 1, y1, x2 + 1, y2, col);
        }
    }
}

void ClockUI::drawWeatherIcon(TFT_eSPI* target, int x, int y, int code, uint8_t animStep, uint16_t bgClearColor) {
    if (!target) return;
    int bob = (animStep % 2 == 0) ? 0 : 1;

    switch (code) {
        case WEATHER_CLEAR:
        case WEATHER_MAINLY_CLEAR:
            // Sun with pulsing rays
            target->fillCircle(x, y + bob, 14, 0xFDE0); // Amber
            target->fillCircle(x, y + bob, 11, 0xFFE0); // Bright Yellow
            for (int a = 0; a < 8; a++) {
                float rad = (a * 45 + (animStep * 5)) * 0.0174532925f;
                int x1 = x + (int)(cos(rad) * 17);
                int y1 = y + bob + (int)(sin(rad) * 17);
                int x2 = x + (int)(cos(rad) * 22);
                int y2 = y + bob + (int)(sin(rad) * 22);
                target->drawLine(x1, y1, x2, y2, 0xFDE0);
            }
            break;

        case WEATHER_PARTLY_CLOUD:
            // Sun behind cloud
            target->fillCircle(x + 10, y - 6 + bob, 10, 0xFDE0);
            target->fillCircle(x - 8, y + 4 + bob, 10, 0xC618);
            target->fillCircle(x + 6, y + 2 + bob, 12, 0xDEFB);
            target->fillRoundRect(x - 12, y + 6 + bob, 28, 12, 5, 0xDEFB);
            break;

        case WEATHER_RAIN:
        case WEATHER_HEAVY_RAIN:
            // Rain Cloud
            target->fillCircle(x - 8, y + bob, 9, 0x7BEF);
            target->fillCircle(x + 6, y - 2 + bob, 12, 0x94B2);
            target->fillRoundRect(x - 12, y + 4 + bob, 28, 11, 5, 0x94B2);
            // Rain drops
            for (int r = 0; r < 3; r++) {
                int dropX = x - 6 + (r * 7);
                int dropY = y + 18 + ((animStep + r) % 3) * 2;
                target->drawLine(dropX, dropY, dropX - 2, dropY + 5, 0x3DF9);
            }
            break;

        default:
            // Overcast cloud
            target->fillCircle(x - 8, y + bob, 10, 0x94B2);
            target->fillCircle(x + 6, y - 2 + bob, 13, 0xBDD7);
            target->fillRoundRect(x - 12, y + 4 + bob, 28, 12, 5, 0xBDD7);
            break;
    }
}

// ============================================================================
// 1. THEME_MINIMAL_BOLD (#01)
// ============================================================================
void ClockUI::renderMinimalBold(bool force) {
    bool secChanged = (_dt.seconds != _lastRenderedSecond);
    bool minChanged = (_dt.minutes != _lastRenderedMinute);
    bool hourChanged = (_dt.hours != _lastRenderedHour);

    if (force) {
        _tft->fillScreen(COLOR_MINIMAL_BG);

        // Header: CYD-035 (yellow dot)
        _tft->fillCircle(24, 22, 4, COLOR_MINIMAL_SEC_BAR);
    }

    // Header Date
    if (force || minChanged) {
        // 0 = Sunday (CN), 1 = Mon (T2), ..., 6 = Sat (T7)
        static const char* const dayNames[] = {"CN", "T2", "T3", "T4", "T5", "T6", "T7"};
        char dateBuf[48];
        snprintf(dateBuf, sizeof(dateBuf), "%s, %02d.%02d.%04d",
                 dayNames[_dt.dayOfWeek % 7], _dt.day, _dt.month, _dt.year);
        _tft->setTextColor(COLOR_MINIMAL_TIME_M, COLOR_MINIMAL_BG);
        _tft->drawRightString(dateBuf, 456, 15, 2);
    }

    // Big 1.5x Chunky Time display (Direct to screen: no 280px sprite clipping!)
    // Digit size: width 74, height 130, stroke 18 (1.5x of previous 52x86x13)
    // Total width spans X: 37..442 (comfortably inside 480 screen, no digit lost)
    const int tX = 37;
    const int tY = 82;
    const int dW = 74;
    const int dH = 130;
    const int dT = 18;

    if (force || minChanged || hourChanged) {
        // Clear time region
        _tft->fillRect(20, tY - 4, 440, dH + 8, COLOR_MINIMAL_BG);
        drawChunkyTime(_tft, tX, tY, _dt.hours, _dt.minutes, dW, dH, dT,
                       COLOR_MINIMAL_TIME_H, COLOR_MINIMAL_SEC_BAR, _colonVisible, 0x2104);
    } else if (secChanged) {
        // Blinking Colon update only (instantaneous, 100% flicker-free)
        int colonR = dT / 2 + 1;
        int colonX = 239;
        int colonY1 = tY + (int)(dH * 0.33f);
        int colonY2 = tY + (int)(dH * 0.67f);
        uint16_t cCol = _colonVisible ? COLOR_MINIMAL_SEC_BAR : 0x2104;
        _tft->fillCircle(colonX, colonY1, colonR, cCol);
        _tft->fillCircle(colonX, colonY2, colonR, cCol);
    }

    // Seconds indicator & Progress Bar
    if (force || secChanged) {
        char sBuf[8];
        snprintf(sBuf, sizeof(sBuf), "%02ds", _dt.seconds);
        _tft->setTextColor(COLOR_MINIMAL_TIME_H, COLOR_MINIMAL_BG);
        _tft->setTextFont(2);
        _tft->drawRightString(sBuf, 456, 248, 2);

        // Second progress bar at bottom
        int barW = map(_dt.seconds, 0, 59, 4, 432);
        _tft->fillRoundRect(24, 282, 432, 8, 4, 0x10A2);
        _tft->fillRoundRect(24, 282, barW, 8, 4, COLOR_MINIMAL_SEC_BAR);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}

// ============================================================================
// 2. THEME_FLIP_RETRO (#02)
// ============================================================================

// Themes #02, #06, #08 are implemented in themes_a.cpp
// Themes #07, #09, #10, #11 are implemented in themes_b.cpp
// Themes #13, #14, #15, #16 are implemented in themes_c.cpp

void ClockUI::renderCyberHud(bool force) {
    bool secChanged = (_dt.seconds != _lastRenderedSecond);
    bool minChanged = (_dt.minutes != _lastRenderedMinute);

    if (force) {
        _tft->fillScreen(COLOR_CYBER_BG);

        // Cyberpunk Corner Brackets
        _tft->drawFastHLine(14, 14, 24, COLOR_CYBER_CYAN);
        _tft->drawFastVLine(14, 14, 24, COLOR_CYBER_CYAN);
        _tft->drawFastHLine(442, 14, 24, COLOR_CYBER_PINK);
        _tft->drawFastVLine(466, 14, 24, COLOR_CYBER_PINK);
        _tft->drawFastHLine(14, 306, 24, COLOR_CYBER_PINK);
        _tft->drawFastVLine(14, 282, 24, COLOR_CYBER_PINK);
        _tft->drawFastHLine(442, 306, 24, COLOR_CYBER_CYAN);
        _tft->drawFastVLine(466, 282, 24, COLOR_CYBER_CYAN);

        // Top Telemetry Header
        _tft->setTextColor(COLOR_CYBER_PINK, COLOR_CYBER_BG);
        _tft->setTextFont(2);
        ; // (label removed)

        _tft->setTextColor(COLOR_CYBER_CYAN, COLOR_CYBER_BG);
        ; // (label removed)

        // Static frames for bottom stats
        _tft->drawRoundRect(24, 248, 136, 44, 4, 0x0351);
        _tft->drawRoundRect(172, 248, 136, 44, 4, 0x48A8);
        _tft->drawRoundRect(320, 248, 136, 44, 4, 0x4220);

        _tft->setTextColor(COLOR_SLATE_GREY, COLOR_CYBER_BG);
        _tft->setTextFont(1);
        ; // (label removed)
        ; // (label removed)
        ; // (label removed)
    }

    // Dynamic Hardware Telemetry (Update every 2 seconds or on force)
    if (force || (millis() - _lastCyberStatUpdate >= 2000)) {
        _lastCyberStatUpdate = millis();

        _tft->fillRect(32, 268, 120, 20, COLOR_CYBER_BG);
        _tft->fillRect(180, 268, 120, 20, COLOR_CYBER_BG);
        _tft->fillRect(328, 268, 120, 20, COLOR_CYBER_BG);

        char hStr[32], wStr[32], cStr[32];
        snprintf(cStr, sizeof(cStr), "24%% - %.1fC", _cpuTempC);
        snprintf(hStr, sizeof(hStr), "%u KB", _freeHeapKB);
        snprintf(wStr, sizeof(wStr), "%d dBm", _net.rssi);

        _tft->setTextColor(COLOR_CYBER_CYAN, COLOR_CYBER_BG);
        _tft->setTextFont(2);
        _tft->drawString(cStr, 32, 268);

        _tft->setTextColor(COLOR_CYBER_PINK, COLOR_CYBER_BG);
        _tft->drawString(hStr, 180, 268);

        _tft->setTextColor(COLOR_CYBER_YELLOW, COLOR_CYBER_BG);
        _tft->drawString(wStr, 328, 268);
    }

    // Main HUD box (24, 48, 432, 140)
    if (force || minChanged || secChanged) {
        if (_sprTime && _sprTime->getPointer()) {
            _sprTime->fillSprite(0x0104);
            _sprTime->drawRoundRect(0, 0, 280, 96, 8, 0x0351);

            drawChunkyTime(_sprTime, 12, 10, _dt.hours, _dt.minutes, 44, 76, 10,
                           COLOR_WHITE, COLOR_CYBER_PINK, _colonVisible, 0x2004);
            _sprTime->pushSprite(28, 56);
        }

        // SEC_SYNC Box on the right
        _tft->fillRoundRect(324, 56, 128, 96, 8, 0x0104);
        _tft->drawRoundRect(324, 56, 128, 96, 8, 0x48A8);
        _tft->setTextColor(COLOR_CYBER_PINK, 0x0104);
        _tft->setTextFont(2);
        ; // (label removed)

        char sStr[6];
        snprintf(sStr, sizeof(sStr), "%02d", _dt.seconds);
        _tft->setTextColor(COLOR_CYBER_YELLOW, 0x0104);
        _tft->setTextFont(6);
        _tft->drawCentreString(sStr, 388, 90, 6);

        // CHRONO_SCAN_BAR progress
        _tft->setTextColor(COLOR_CYBER_CYAN, COLOR_CYBER_BG);
        _tft->setTextFont(1);
        ; // (label removed)

        char dStr[24];
        snprintf(dStr, sizeof(dStr), "%02d/%02d/%04d", _dt.day, _dt.month, _dt.year);
        _tft->drawRightString(dStr, 448, 168, 1);

        int scanW = map(_dt.seconds, 0, 59, 4, 424);
        _tft->fillRect(28, 180, 424, 8, 0x0104);
        _tft->fillRect(28, 180, scanW, 8, COLOR_CYBER_CYAN);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}

// ============================================================================
// 4. THEME_POMODORO (#04)
// ============================================================================
void ClockUI::renderPomodoro(bool force) {
    bool secChanged = (_dt.seconds != _lastRenderedSecond);
    bool minChanged = (_dt.minutes != _lastRenderedMinute);

    if (force) {
        _tft->fillScreen(COLOR_POMO_BG);

        // Left Panel (16, 16, 180, 288)
        _tft->fillRoundRect(16, 16, 180, 288, 14, COLOR_POMO_CARD);
        _tft->drawRoundRect(16, 16, 180, 288, 14, 0x3186);

        // Pomodoro Desk Badge
        _tft->fillRoundRect(28, 26, 96, 18, 4, 0x4880);
        _tft->setTextColor(COLOR_POMO_RED, 0x4880);
        _tft->setTextFont(2);
        ; // (label removed)

        _tft->setTextColor(COLOR_SLATE_GREY, COLOR_POMO_CARD);
        ; // (label removed)

        // 0 = Sunday (CN), ..., 6 = Saturday (T7)
        static const char* const dayNames[] = {"CN", "T2", "T3", "T4", "T5", "T6", "T7"};
        char dStr[32];
        snprintf(dStr, sizeof(dStr), "%s, %02d/%02d", dayNames[_dt.dayOfWeek % 7], _dt.day, _dt.month);
        _tft->drawString(dStr, 28, 136);

        // Divider
        _tft->drawFastHLine(24, 180, 164, 0x3186);

        _tft->setTextColor(COLOR_SLATE_GREY, COLOR_POMO_CARD);
        ; // (label removed)

        char sessStr[16];
        snprintf(sessStr, sizeof(sessStr), "%d / 6 phien", _pomoCompleted);
        _tft->setTextColor(COLOR_AMBER, COLOR_POMO_CARD);
        _tft->drawString(sessStr, 28, 212);

        // 6 indicator bars
        for (int i = 0; i < 6; i++) {
            uint16_t bCol = (i < _pomoCompleted) ? COLOR_POMO_RED : 0x3186;
            _tft->fillRoundRect(28 + (i * 24), 242, 18, 8, 3, bCol);
        }

        // Right Panel (208, 16, 256, 288)
        _tft->fillRoundRect(208, 16, 256, 288, 14, COLOR_POMO_CARD);
        _tft->drawRoundRect(208, 16, 256, 288, 14, 0x3186);
    }

    // Left Clock Digits
    if (force || minChanged) {
        char tBuf[8];
        snprintf(tBuf, sizeof(tBuf), "%02d:%02d", _dt.hours, _dt.minutes);
        _tft->setTextColor(COLOR_WHITE, COLOR_POMO_CARD);
        _tft->setTextFont(6);
        _tft->drawString(tBuf, 28, 84);
    }

    // Right Column: Countdown Ring + Time
    if (force || secChanged) {
        // Mode Header
        _tft->setTextColor((_pomoMode == 0) ? COLOR_POMO_RED : COLOR_POMO_GREEN, COLOR_POMO_CARD);
        _tft->setTextFont(2);
        _tft->drawString((_pomoMode == 0) ? "TAP TRUNG (25P)" : "NGHI NGOI (5P)", 222, 26);

        // Mode switch pill button
        _tft->fillRoundRect(374, 24, 78, 20, 4, 0x2124);
        _tft->setTextColor(COLOR_LIGHT_GREY, 0x2124);
        _tft->setTextFont(1);
        ; // (label removed)

        // Circular Ring (center at x=336, y=125, r=52)
        int cx = 336, cy = 125, r = 52;
        _tft->drawCircle(cx, cy, r, 0x3186);
        _tft->drawCircle(cx, cy, r - 1, 0x3186);

        float progress = (float)(_pomoTotalSec - _pomoRemainingSec) / (float)_pomoTotalSec;
        int angleEnd = (int)(progress * 360.0f);
        uint16_t ringCol = (_pomoMode == 0) ? COLOR_POMO_RED : COLOR_POMO_GREEN;

        for (int a = 0; a < angleEnd; a += 4) {
            float rad = (a - 90) * 0.0174532925f;
            int px = cx + (int)(cos(rad) * r);
            int py = cy + (int)(sin(rad) * r);
            _tft->fillCircle(px, py, 3, ringCol);
        }

        // Countdown Time Text
        int pMin = _pomoRemainingSec / 60;
        int pSec = _pomoRemainingSec % 60;
        char pStr[12];
        snprintf(pStr, sizeof(pStr), "%02d:%02d", pMin, pSec);
        _tft->setTextColor(COLOR_WHITE, COLOR_POMO_CARD);
        _tft->setTextFont(4);
        _tft->drawCentreString(pStr, cx, cy - 14, 4);

        // Status Subtext
        _tft->fillRect(cx - 50, cy + 10, 100, 14, COLOR_POMO_CARD);
        const char* stSub = _pomoRunning ? "DANG CHAY" : "TAM DUNG";
        _tft->setTextColor(COLOR_SLATE_GREY, COLOR_POMO_CARD);
        _tft->setTextFont(1);
        _tft->drawCentreString(stSub, cx, cy + 12, 1);

        // Two Touch Buttons: [ Start/Pause ] & [ Reset ]
        uint16_t btnToggleCol = _pomoRunning ? 0x9800 : COLOR_POMO_RED;
        _tft->fillRoundRect(222, 230, 108, 38, 8, btnToggleCol);
        _tft->setTextColor(COLOR_WHITE, btnToggleCol);
        _tft->setTextFont(2);
        _tft->drawCentreString(_pomoRunning ? "|| Tam dung" : "> Bat dau", 276, 240, 2);

        _tft->fillRoundRect(342, 230, 108, 38, 8, 0x2124);
        _tft->setTextColor(COLOR_LIGHT_GREY, 0x2124);
        ; // (label removed)
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}

// ============================================================================
// 5. THEME_WEATHER_STATION (#05)
// ============================================================================
void ClockUI::renderWeatherStation(bool force) {
    bool secChanged = (_dt.seconds != _lastRenderedSecond);
    bool minChanged = (_dt.minutes != _lastRenderedMinute);

    if (force) {
        _tft->fillScreen(COLOR_WEATHER_BG);

        // Left: Location Pill (w=175 to avoid clipping long city names)
        _tft->fillRoundRect(20, 20, 175, 24, 12, 0x1188);
        _tft->drawRoundRect(20, 20, 175, 24, 12, 0x2A93);
        _tft->setTextColor(COLOR_WEATHER_SKY, 0x1188);
        _tft->setTextFont(2);
        _tft->drawCentreString(_weather.cityName, 107, 23, 2);

        // Right Glassmorphic Weather Card (240, 18, 224, 284)
        _tft->fillRoundRect(240, 18, 224, 284, 16, COLOR_WEATHER_CARD);
        _tft->drawRoundRect(240, 18, 224, 284, 16, 0x3186);

        // Weather Details Sub-box
        _tft->fillRoundRect(254, 116, 196, 110, 10, 0x10A3);
        _tft->drawRoundRect(254, 116, 196, 110, 10, 0x2146);

        _tft->setTextColor(COLOR_SLATE_GREY, 0x10A3);
        _tft->setTextFont(2);
        _tft->drawString("Do am", 266, 126);
        _tft->drawString("Chat luong KK", 266, 154);
        _tft->drawString("Cam giac nhu", 266, 184);

        char humStr[16], feelStr[16];
        snprintf(humStr, sizeof(humStr), "%d%%", _weather.humidity);
        snprintf(feelStr, sizeof(feelStr), "%.0f C", _weather.tempC + 2.0f);

        _tft->setTextColor(COLOR_WEATHER_SKY, 0x10A3);
        _tft->drawRightString(humStr, 436, 126, 2);

        _tft->fillRoundRect(374, 152, 64, 18, 4, 0x1404);
        _tft->setTextColor(COLOR_GREEN, 0x1404);
        _tft->setTextFont(1);
        ; // (label removed)

        _tft->setTextColor(COLOR_WHITE, 0x10A3);
        _tft->setTextFont(2);
        _tft->drawRightString(feelStr, 436, 184, 2);

        // Footer Forecast
        _tft->drawFastHLine(254, 246, 196, 0x3186);
        _tft->setTextColor(COLOR_SLATE_GREY, COLOR_WEATHER_CARD);
        _tft->setTextFont(1);
        ; // (label removed)
        ; // (label removed)
    }

    // Left Stacked Time: HH / MM
    if (force || minChanged) {
        char hStr[8], mStr[8];
        snprintf(hStr, sizeof(hStr), "%02d", _dt.hours);
        snprintf(mStr, sizeof(mStr), "%02d", _dt.minutes);

        _tft->setTextColor(COLOR_WHITE, COLOR_WEATHER_BG);
        _tft->setTextFont(7);
        _tft->drawString(hStr, 24, 60);

        _tft->setTextColor(COLOR_WEATHER_SKY, COLOR_WEATHER_BG);
        _tft->drawString(mStr, 24, 145);

        // 0 = Chu Nhat (Sunday), 1 = Thu Hai, ..., 6 = Thu Bay (Saturday)
        static const char* const dayNames[] = {"Chu Nhat", "Thu Hai", "Thu Ba", "Thu Tu", "Thu Nam", "Thu Sau", "Thu Bay"};
        char dStr[32];
        snprintf(dStr, sizeof(dStr), "%s, %02d/%02d", dayNames[_dt.dayOfWeek % 7], _dt.day, _dt.month);
        _tft->setTextColor(COLOR_LIGHT_GREY, COLOR_WEATHER_BG);
        _tft->setTextFont(2);
        _tft->drawString(dStr, 24, 275);
    }

    // Seconds on left
    if (force || secChanged) {
        char sStr[16];
        snprintf(sStr, sizeof(sStr), "GIAY: %02d", _dt.seconds);
        _tft->setTextColor(COLOR_WEATHER_AMBER, COLOR_WEATHER_BG);
        _tft->setTextFont(2);
        _tft->drawString(sStr, 24, 245);
    }

    // Right Weather Temperature & Condition
    if (force || minChanged || (_animFrame % 6 == 0)) {
        _tft->fillRect(256, 30, 130, 48, COLOR_WEATHER_CARD);
        _tft->fillRect(256, 80, 160, 22, COLOR_WEATHER_CARD);

        char tStr[16];
        snprintf(tStr, sizeof(tStr), "%.0f C", _weather.tempC);
        _tft->setTextColor(COLOR_WHITE, COLOR_WEATHER_CARD);
        _tft->setTextFont(6);
        _tft->drawString(tStr, 256, 32);

        _tft->setTextColor(COLOR_WEATHER_AMBER, COLOR_WEATHER_CARD);
        _tft->setTextFont(2);
        _tft->drawString(_weather.conditionText, 256, 80);

        // Animated Weather Icon
        drawWeatherIcon(_tft, 420, 60, _weather.weatherCode, _animFrame, COLOR_WEATHER_CARD);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}

// ============================================================================
// 6. THEME_BRAUN_CLASSIC (#06)
// ============================================================================

// Themes #06, #07, #08, #09, #10, #11 implemented in themes_a.cpp and themes_b.cpp

void ClockUI::renderBinaryBcd(bool force) {
    bool secChanged = (_dt.seconds != _lastRenderedSecond);
    bool minChanged = (_dt.minutes != _lastRenderedMinute);

    if (force) {
        _tft->fillScreen(COLOR_BCD_BG);

        // Left BCD Matrix Panel (16, 16, 268, 288)
        _tft->fillRoundRect(16, 16, 268, 288, 14, 0x1124);
        _tft->drawRoundRect(16, 16, 268, 288, 14, 0x21E7);

        _tft->setTextColor(COLOR_BCD_ON, 0x1124);
        _tft->setTextFont(2);
        ; // (label removed)
        _tft->setTextColor(COLOR_SLATE_GREY, 0x1124);
        ; // (label removed)

        // Column Labels H H M M S S
        static const char* const colLabels[] = {"H", "H", "M", "M", "S", "S"};
        for (int c = 0; c < 6; c++) {
            _tft->setTextColor(COLOR_SLATE_GREY, 0x1124);
            _tft->setTextFont(2);
            _tft->drawCentreString(colLabels[c], 38 + (c * 42), 266, 2);
        }

        // Right Decimal Card (300, 16, 164, 150)
        _tft->fillRoundRect(300, 16, 164, 150, 14, 0x1124);
        _tft->drawRoundRect(300, 16, 164, 150, 14, 0x21E7);
        _tft->setTextColor(COLOR_SLATE_GREY, 0x1124);
        _tft->setTextFont(1);
        ; // (label removed)

        // Right Seconds & Date Card (300, 180, 164, 124)
        _tft->fillRoundRect(300, 180, 164, 124, 14, 0x1124);
        _tft->drawRoundRect(300, 180, 164, 124, 14, 0x21E7);
        _tft->setTextColor(COLOR_SLATE_GREY, 0x1124);
        _tft->setTextFont(1);
        ; // (label removed)
        ; // (label removed)
    }

    // Render BCD Matrix (6 columns x 4 rows)
    int vals[6] = {
        _dt.hours / 10, _dt.hours % 10,
        _dt.minutes / 10, _dt.minutes % 10,
        _dt.seconds / 10, _dt.seconds % 10
    };

    for (int col = 0; col < 6; col++) {
        bool updateCol = force;
        if (col < 2 && minChanged) updateCol = true;
        if (col >= 2 && col < 4 && minChanged) updateCol = true;
        if (col >= 4 && secChanged) updateCol = true;

        if (updateCol) {
            int cx = 38 + (col * 42);
            int digit = vals[col];
            for (int bit = 0; bit < 4; bit++) {
                int cy = 236 - (bit * 48); // bit 0 bottom, bit 3 top
                bool isOn = (digit >> bit) & 1;
                uint16_t bCol = isOn ? COLOR_BCD_ON : COLOR_BCD_OFF;
                _tft->fillCircle(cx, cy, 13, bCol);
                if (isOn) {
                    _tft->fillCircle(cx, cy, 6, COLOR_WHITE);
                }
            }
        }
    }

    // Right Decimal Numbers
    if (force || minChanged) {
        char hStr[8], mStr[8];
        snprintf(hStr, sizeof(hStr), "%02d", _dt.hours);
        snprintf(mStr, sizeof(mStr), "%02d", _dt.minutes);

        _tft->setTextColor(COLOR_WHITE, 0x1124);
        _tft->setTextFont(6);
        _tft->drawString(hStr, 314, 46);

        _tft->setTextColor(COLOR_BCD_ON, 0x1124);
        _tft->drawString(mStr, 314, 98);

        char dStr[16];
        snprintf(dStr, sizeof(dStr), "%02d/%02d", _dt.day, _dt.month);
        _tft->setTextColor(COLOR_WHITE, 0x1124);
        _tft->setTextFont(4);
        _tft->drawRightString(dStr, 448, 214, 4);
    }

    if (force || secChanged) {
        char sStr[8];
        snprintf(sStr, sizeof(sStr), "%02d", _dt.seconds);
        _tft->setTextColor(COLOR_GREEN, 0x1124);
        _tft->setTextFont(6);
        _tft->drawString(sStr, 314, 214);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}

// ============================================================================
// 13. THEME_AVIATION_HUD (#13)
// ============================================================================

// Themes #13, #14, #15, #16 implemented in themes_c.cpp

void ClockUI::renderGifWallpaper(bool force) {
    if (force) {
        _tft->fillScreen(COLOR_BLACK);
        gifPlayer.stop();
        if (_activeGifPath.length() > 0) {
            gifPlayer.openFile(_activeGifPath.c_str());
        } else {
            gifPlayer.openFile(nullptr);
        }
        gifPlayer.play();
    }

    if (gifPlayer.isLoaded()) {
        gifPlayer.update();
    } else {
        // Fallback: draw upload hint pill & procedural aurora stars
        if (force) {
            _tft->fillRoundRect(100, 110, 280, 70, 16, 0x1124);
            _tft->drawRoundRect(100, 110, 280, 70, 16, 0x3186);

            _tft->setTextColor(COLOR_AMBER, 0x1124);
            _tft->setTextFont(2);
            _tft->drawCentreString("CHUA CO FILE .GIF", 240, 122, 2);

            char pStr[48];
            snprintf(pStr, sizeof(pStr), "Upload tai: http://%s", _net.ipStr);
            _tft->setTextColor(COLOR_CYAN, 0x1124);
            _tft->setTextFont(2);
            _tft->drawCentreString(pStr, 240, 146, 2);
        }

        // Fading starfield animation
        if (_animFrame % 4 == 0) {
            static int oldStars[8][2];
            for (int i = 0; i < 8; i++) {
                _tft->drawPixel(oldStars[i][0], oldStars[i][1], COLOR_BLACK);
                int sx = rand() % 480;
                int sy = rand() % 240;
                if (!(sx >= 95 && sx <= 385 && sy >= 105 && sy <= 185)) {
                    _tft->drawPixel(sx, sy, 0x94B2);
                    oldStars[i][0] = sx;
                    oldStars[i][1] = sy;
                }
            }
        }
    }

    // Minimal floating HUD at bottom
    if (force || (_dt.seconds != _lastRenderedSecond)) {
        char tBuf[32];
        snprintf(tBuf, sizeof(tBuf), "%02d:%02d:%02d", _dt.hours, _dt.minutes, _dt.seconds);
        _tft->fillRoundRect(160, 268, 160, 36, 18, 0x10C3);
        _tft->drawRoundRect(160, 268, 160, 36, 18, 0x4228);
        _tft->setTextColor(COLOR_WHITE, 0x10C3);
        _tft->setTextFont(4);
        _tft->drawCentreString(tBuf, 240, 274, 4);
    }

    _lastRenderedSecond = _dt.seconds;
    _lastRenderedMinute = _dt.minutes;
    _lastRenderedHour   = _dt.hours;
}
