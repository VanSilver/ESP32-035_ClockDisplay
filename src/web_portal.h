#pragma once

#include <Arduino.h>
#include <WebServer.h>
#include <FS.h>
#include <LittleFS.h>
#include <Preferences.h>
using fs::File;
#include <WiFi.h>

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
    THEME_SMARTHOME_IOT     = 13,  // #14 Smart Home / IoT Dashboard
    THEME_CALENDAR_SPLIT    = 14,  // #15 Calendar & Schedule Split
    THEME_SUN_MOON_ARC      = 15,  // #16 Sun & Moon Day Progress
    THEME_GIF_WALLPAPER     = 16,  // #17 GIF Animated Wallpaper
    THEME_COUNT             = 17,

    // Backward compatibility aliases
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

// Pomodoro timer state
struct PomodoroState {
    bool running;
    int remainingSeconds; // default 25 * 60 = 1500
    int mode;             // 0: Focus 25m, 1: Short break 5m, 2: Long break 15m
    int completedCount;
};

// Smart Home IoT 4-device state
struct IoTDeviceState {
    bool state[4];        // 0: Lamp, 1: Fan, 2: AC, 3: Speaker
    char name[4][24];
};

// Global application configuration structure
struct AppConfig {
    // Wi-Fi
    char wifi_ssid[64];
    char wifi_pass[64];
    bool wifi_configured;

    // Display & Themes
    int  theme;             // ClockTheme enum
    bool anim_enabled;      // animations toggle (colons, pulsing rings, flip effects)
    int  brightness;        // manual brightness (10 - 255)
    bool auto_brightness;   // true: use LDR on GPIO 34

    // Time & NTP
    char ntp_server[64];    // e.g. "pool.ntp.org"
    int  timezone_hours;    // e.g. +7 (default Vietnam / Indochina Time)
    int  timezone_minutes;  // e.g. 0
    
    // Location & Weather
    bool  auto_location;    // true: auto-detect via IP API
    char  city[64];         // e.g. "Ho Chi Minh City"
    char  country[64];      // e.g. "Vietnam"
    float latitude;         // e.g. 10.8231
    float longitude;        // e.g. 106.6297

    // GIF Manager
    char active_gif[64];    // file path in LittleFS e.g. "/gifs/cat.gif"
};

class WebPortal {
public:
    WebPortal();

    // Start WebServer on port 80 and ensure LittleFS / Preferences are ready
    void begin(uint16_t port = 80);

    // Call regularly in loop()
    void handleClient();

    // Configuration storage (NVS via Preferences)
    void loadConfig();
    void saveConfig();
    void resetConfigToDefaults();

    AppConfig& getConfig() { return config; }
    const AppConfig& getConfig() const { return config; }

    // External status update helpers so web UI reflects real-time device stats
    void setWeatherInfo(float temp, int humidity, const char* condition);
    void setCurrentTimeStr(const char* timeStr);

    // Pomodoro & IoT state access
    PomodoroState& getPomodoroState() { return pomoState; }
    const PomodoroState& getPomodoroState() const { return pomoState; }
    void setPomodoroState(bool running, int remaining, int mode, int completed);

    IoTDeviceState& getIoTState() { return iotState; }
    const IoTDeviceState& getIoTState() const { return iotState; }
    void setIoTDevice(int deviceId, bool state);

    // Callbacks
    typedef void (*ConfigChangeCallback)(const AppConfig& newConfig);
    void onConfigChanged(ConfigChangeCallback cb) { configCallback = cb; }

    typedef void (*PomodoroActionCallback)(const char* action, int val);
    void onPomodoroAction(PomodoroActionCallback cb) { pomoCallback = cb; }

    typedef void (*IoTChangeCallback)(int deviceId, bool state);
    void onIoTChange(IoTChangeCallback cb) { iotCallback = cb; }

    WebServer& getServer() { return server; }

private:
    WebServer server;
    Preferences prefs;
    AppConfig config;
    ConfigChangeCallback configCallback;
    PomodoroActionCallback pomoCallback;
    IoTChangeCallback iotCallback;
    File uploadFile;
    bool uploadSuccess = false;
    String uploadErrorMsg = "";

    // Interactive states
    PomodoroState pomoState;
    IoTDeviceState iotState;

    // Runtime telemetry for web status
    float currentTemp = 0.0f;
    int currentHumidity = 0;
    char currentCondition[32] = "N/A";
    char currentTimeStr[32] = "--:--:--";

    void setupRoutes();
    void handleRoot();
    void handleGetConfig();
    void handleSaveConfig();
    void handleGetStatus();
    void handleWifiScan();
    void handleListGifs();
    void handleSelectGif();
    void handleDeleteGif();
    void handleFileUpload();
    void handleServeGif();
    void handleReboot();
    void handleNotFound();

    // Pomodoro & IoT API handlers
    void handleGetPomo();
    void handlePostPomo();
    void handleGetIoT();
    void handlePostIoT();

    // Helper functions
    void notifyConfigChanged();
    void ensureGifDirectory();
};

extern WebPortal webPortal;
