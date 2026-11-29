#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <LittleFS.h>
#include "clock_ui.h"
#include "clock_net.h"
#include "web_portal.h"

#define PIN_BOOT_BUTTON 0

TFT_eSPI tft = TFT_eSPI();

// Touch calibration parameters for ST7796 480x320 Landscape (Rotation 1)
static void setupTouchCalibration(int rotation) {
    uint16_t calData[5];
    switch (rotation) {
        case 1:
            calData[0] = 272;
            calData[1] = 3607;
            calData[2] = 248;
            calData[3] = 3552;
            calData[4] = 3;
            break;
        default:
            calData[0] = 272;
            calData[1] = 3607;
            calData[2] = 248;
            calData[3] = 3552;
            calData[4] = 3;
            break;
    }
    tft.setTouch(calData);
}

// Synchronize changes made from the Web Portal to Clock UI and Network Core
static void onConfigChanged(const AppConfig& cfg) {
    Serial.printf("[MAIN] Configuration updated from Web Portal! Theme=%d, AutoBL=%d, Brightness=%d\n",
                  cfg.theme, cfg.auto_brightness, cfg.brightness);

    // Apply UI theme & settings
    clockUI.setTheme((ClockTheme)cfg.theme);
    clockUI.setAnimationsEnabled(cfg.anim_enabled);
    clockUI.setAutoBrightness(cfg.auto_brightness);
    if (!cfg.auto_brightness) {
        clockUI.setManualBrightness((uint8_t)cfg.brightness);
    }
    if (cfg.active_gif[0] != '\0') {
        clockUI.setGifWallpaper(cfg.active_gif);
    }

    // Apply Network & Timezone settings
    clockNet.setTimezone(cfg.timezone_hours, cfg.timezone_minutes);
    clockNet.setNtpServers(cfg.ntp_server);
    clockNet.setAutoLocation(cfg.auto_location);
    if (!cfg.auto_location) {
        clockNet.setManualCoordinates(cfg.latitude, cfg.longitude, cfg.city, cfg.country);
    }

    // Reconnect Wi-Fi if credentials updated
    if (cfg.wifi_configured && cfg.wifi_ssid[0] != '\0') {
        if (clockNet.getSSID() != cfg.wifi_ssid || !clockNet.isConnected()) {
            Serial.printf("[MAIN] Applying new Wi-Fi credentials: %s\n", cfg.wifi_ssid);
            clockNet.connectWiFi(cfg.wifi_ssid, cfg.wifi_pass);
        }
    }
}

// Handle Pomodoro actions triggered from Web UI
static void onPomodoroAction(const char* action, int val) {
    Serial.printf("[MAIN] Pomodoro action from web: %s, val=%d\n", action, val);
    if (strcmp(action, "start") == 0) {
        clockUI.setPomodoroActive(true);
    } else if (strcmp(action, "pause") == 0) {
        clockUI.setPomodoroActive(false);
    } else if (strcmp(action, "toggle") == 0) {
        clockUI.togglePomodoro();
    } else if (strcmp(action, "reset") == 0) {
        clockUI.resetPomodoro();
    } else if (strcmp(action, "mode") == 0) {
        clockUI.togglePomoMode();
    }
    webPortal.setPomodoroState(clockUI.isPomodoroRunning(), clockUI.getPomodoroRemaining(),
                               clockUI.getPomodoroMode(), clockUI.getPomodoroCompleted());
}

// Handle IoT device changes triggered from Web UI
static void onIoTChange(int deviceId, bool state) {
    Serial.printf("[MAIN] IoT change from web: device=%d, state=%d\n", deviceId, state);
    clockUI.setIoTDevice(deviceId, state);
}

void setup() {
    Serial.begin(115200);
    delay(200);
    Serial.println("\n=======================================================");
    Serial.println("  ESP32-3248S035 SMART DESK CLOCK & GIF PLAYER");
    Serial.println("  16 TEMPLATES (template.html) + GIF WALLPAPER (17 THEMES)");
    Serial.println("  Firmware Build: " __DATE__ " " __TIME__);
    Serial.println("=======================================================");

    // Physical BOOT button (GPIO 0)
    pinMode(PIN_BOOT_BUTTON, INPUT_PULLUP);

    // 1. Initialize LittleFS
    Serial.print("[FS] Mounting LittleFS... ");
    if (!LittleFS.begin(true)) {
        Serial.println("FAILED! Partition may need formatting.");
    } else {
        Serial.printf("OK! Total: %u KB, Used: %u KB\n",
                      (unsigned int)(LittleFS.totalBytes() / 1024),
                      (unsigned int)(LittleFS.usedBytes() / 1024));
    }

    // 2. Load Configuration from NVS Preferences
    webPortal.loadConfig();
    const AppConfig& cfg = webPortal.getConfig();

    // 3. Initialize Display
    Serial.println("[TFT] Initializing ST7796 Display (480x320 landscape)...");
    tft.init();
    tft.setRotation(1); // Landscape

    // 4. Initialize UI Engine
    clockUI.begin(&tft);
    clockUI.setTheme((ClockTheme)cfg.theme);
    clockUI.setAnimationsEnabled(cfg.anim_enabled);
    clockUI.setAutoBrightness(cfg.auto_brightness);
    if (!cfg.auto_brightness) {
        clockUI.setManualBrightness((uint8_t)cfg.brightness);
    }
    if (cfg.active_gif[0] != '\0') {
        clockUI.setGifWallpaper(cfg.active_gif);
    }

    // Initialize System stats
    clockUI.setSystemStats((uint32_t)(ESP.getFreeHeap() / 1024), temperatureRead());

    // 5. Initialize Network Services
    ClockNetConfig netCfg;
    memset(&netCfg, 0, sizeof(netCfg));
    strlcpy(netCfg.wifiSSID, cfg.wifi_ssid, sizeof(netCfg.wifiSSID));
    strlcpy(netCfg.wifiPassword, cfg.wifi_pass, sizeof(netCfg.wifiPassword));
    strlcpy(netCfg.apSSID, "ESP32-Clock-AP", sizeof(netCfg.apSSID));
    netCfg.apPassword[0] = '\0'; // Open AP
    strlcpy(netCfg.ntpServer1, cfg.ntp_server, sizeof(netCfg.ntpServer1));
    strlcpy(netCfg.ntpServer2, "time.google.com", sizeof(netCfg.ntpServer2));
    netCfg.gmtOffsetSeconds = (cfg.timezone_hours * 3600) + (cfg.timezone_minutes * 60);
    netCfg.daylightOffsetSeconds = 0;
    netCfg.autoLocation = cfg.auto_location;
    netCfg.manualLat = cfg.latitude;
    netCfg.manualLon = cfg.longitude;
    strlcpy(netCfg.manualCity, cfg.city, sizeof(netCfg.manualCity));
    strlcpy(netCfg.manualCountry, cfg.country, sizeof(netCfg.manualCountry));

    clockNet.begin(&netCfg);

    // If Wi-Fi is configured, attempt connection; otherwise start AP mode immediately
    if (cfg.wifi_configured && cfg.wifi_ssid[0] != '\0') {
        Serial.printf("[NET] Connecting to configured Wi-Fi: %s\n", cfg.wifi_ssid);
        clockNet.connectWiFi(cfg.wifi_ssid, cfg.wifi_pass, 8000);
    } else {
        Serial.println("[NET] Wi-Fi not configured yet, falling back to SoftAP mode...");
        clockNet.startAPMode();
    }

    // 6. Initialize Web Portal & Observer Callbacks
    webPortal.onConfigChanged(onConfigChanged);
    webPortal.onPomodoroAction(onPomodoroAction);
    webPortal.onIoTChange(onIoTChange);
    webPortal.begin(80);

    Serial.println("[MAIN] System initialization completed successfully!");
}

void loop() {
    static unsigned long lastFastSync = 0;
    static unsigned long lastSlowSync = 0;
    static unsigned long lastButtonCheck = 0;
    static unsigned long lastTouchCheck = 0;
    static unsigned long buttonPressStart = 0;
    static bool buttonWasDown = false;
    static bool webConfigTriggered = false;
    unsigned long now = millis();

    // 1. Process Web Server requests
    webPortal.handleClient();

    // 2. Process Network & Weather state machine
    clockNet.loop();

    // 3. Fast Time & Telemetry Update (every 100ms)
    if (now - lastFastSync >= 100) {
        lastFastSync = now;

        // Fetch current clock time (with blinking colon sync)
        ClockTime ct = clockNet.getTime(clockUI.areAnimationsEnabled());
        clockUI.setTime(ct.hour, ct.minute, ct.second, ct.day, ct.month, ct.year, ct.dayOfWeek);

        // Feed formatted time string to Web Portal status (solid HH:MM:SS)
        ClockTime ctSolid = clockNet.getTime(false);
        webPortal.setCurrentTimeStr(ctSolid.timeStr);

        // Network telemetry to UI
        bool isAp = (clockNet.getWifiState() == WIFI_STATE_AP_MODE);
        clockUI.setNetwork(clockNet.isConnected(), clockNet.getIPAddress().c_str(), clockNet.getRSSI(), isAp);

        // Real-time hardware stats (Free heap & CPU temperature)
        clockUI.setSystemStats((uint32_t)(ESP.getFreeHeap() / 1024), temperatureRead());
    }

    // 4. Slow Weather, Location & Web State Sync (every 1000ms)
    if (now - lastSlowSync >= 1000) {
        lastSlowSync = now;

        WeatherData wd = clockNet.getWeather();
        GeoLocation gl = clockNet.getGeoLocation();

        const char* cityName = gl.valid ? gl.city : webPortal.getConfig().city;
        clockUI.setWeather(wd.temp, wd.humidity, wd.weatherCode, cityName, wd.conditionText);
        webPortal.setWeatherInfo(wd.temp, wd.humidity, wd.conditionText);

        // Keep Pomodoro & IoT states synchronized between UI and Web Portal
        webPortal.setPomodoroState(clockUI.isPomodoroRunning(), clockUI.getPomodoroRemaining(),
                                   clockUI.getPomodoroMode(), clockUI.getPomodoroCompleted());
        for (int i = 0; i < 4; i++) {
            webPortal.setIoTDevice(i, clockUI.getIoTDeviceState(i));
        }
    }

    // 5. Physical BOOT button handling (GPIO 0)
    // Short press (< 800ms) -> cycle next theme (0..16)
    // Long press (>= 800ms) on Pomodoro theme -> toggle Start/Pause
    if (now - lastButtonCheck >= 25) {
        lastButtonCheck = now;
        bool isDown = (digitalRead(PIN_BOOT_BUTTON) == LOW);
        if (isDown && !buttonWasDown) {
            buttonPressStart = now;
            webConfigTriggered = false;
        } else if (isDown && !webConfigTriggered && (now - buttonPressStart >= 5000)) {
            // Hold BOOT for 5 s -> open Web Config (SoftAP stays alongside Wi-Fi STA)
            webConfigTriggered = true;
            Serial.println("[BUTTON] BOOT held 5s! Opening Web Config (AP: ESP32-Clock-AP, http://192.168.4.1)");
            clockNet.startAPMode();
        } else if (!isDown && buttonWasDown) {
            unsigned long duration = now - buttonPressStart;
            if (webConfigTriggered) {
                // Long press already consumed by Web Config; ignore release
            } else if (clockUI.getTheme() == THEME_POMODORO && duration >= 800) {
                Serial.println("[BUTTON] BOOT long-press! Toggling Pomodoro...");
                clockUI.togglePomodoro();
                webPortal.setPomodoroState(clockUI.isPomodoroRunning(), clockUI.getPomodoroRemaining(),
                                           clockUI.getPomodoroMode(), clockUI.getPomodoroCompleted());
            } else {
                Serial.println("[BUTTON] BOOT pressed! Switching theme...");
                clockUI.nextTheme();
                AppConfig& cfg = webPortal.getConfig();
                cfg.theme = (int)clockUI.getTheme();
                webPortal.saveConfig();
            }
        }
        buttonWasDown = isDown;
    }

    // 6. Touch Screen disabled (broken resistive hardware on ESP32-035; physical BOOT button & Web Portal control only)
    (void)lastTouchCheck;

    // 7. Render UI Engine frame
    clockUI.tick();
}
