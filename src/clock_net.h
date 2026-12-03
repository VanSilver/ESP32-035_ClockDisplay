#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <time.h>
#include <esp_sntp.h>
#include <ArduinoJson.h>
#include <ESPmDNS.h>
#include <DNSServer.h>

// Wi-Fi operational states
enum WifiState {
    WIFI_STATE_DISCONNECTED = 0,
    WIFI_STATE_CONNECTING   = 1,
    WIFI_STATE_CONNECTED    = 2,
    WIFI_STATE_AP_MODE      = 3
};

// Geolocation Information
struct GeoLocation {
    char city[64];
    char country[64];
    char countryCode[8];
    char timezone[32];
    float latitude;
    float longitude;
    int gmtOffsetSeconds;    // e.g. 25200 for GMT+7
    bool valid;
};

// Weather Information
struct WeatherData {
    float temp;              // Current temperature in °C
    int humidity;            // Relative humidity %
    int weatherCode;         // WMO code (0 = Clear, 1-3 = Clouds, etc.)
    bool isDay;              // true = Day, false = Night
    char conditionText[32];  // e.g. "Clear Sky", "Rain", "Partly Cloudy"
    char iconKey[24];        // e.g. "sun", "moon", "cloud", "rain", "storm"
    unsigned long lastFetchTime; // millis() of last successful fetch
    bool valid;
};

// Formatted Time Information
struct ClockTime {
    int year;                // e.g. 2026
    int month;               // 1 - 12
    int day;                 // 1 - 31
    int dayOfWeek;           // 0 = Sun, 1 = Mon, ..., 6 = Sat
    int hour;                // 0 - 23
    int minute;              // 0 - 59
    int second;              // 0 - 59
    char timeStr[16];        // "14:25:08"
    char dateStr[32];        // "Sat, 28 Nov 2026"
    char dateShortStr[16];   // "28/11/2026"
    char dayName[8];         // "Sat"
    char monthName[8];       // "Nov"
    bool ntpSynced;
};

// Network Configuration Structure
struct ClockNetConfig {
    char wifiSSID[64];
    char wifiPassword[64];
    char apSSID[32];             // Default "ESP32-Clock-AP"
    char apPassword[32];         // Default "" (open) or "12345678"
    char hostname[32];           // Default "display-clock" (mDNS: display-clock.local)
    char ntpServer1[64];         // Default "pool.ntp.org"
    char ntpServer2[64];         // Default "time.google.com"
    int gmtOffsetSeconds;        // Default 25200 (GMT+7)
    int daylightOffsetSeconds;   // Default 0
    bool autoLocation;           // Default true
    float manualLat;             // Default 21.0285 (Hanoi)
    float manualLon;             // Default 105.8542
    char manualCity[64];         // Default "Hanoi"
    char manualCountry[64];      // Default "Vietnam"
    uint32_t weatherIntervalMs;  // Default 15 * 60 * 1000 (15 minutes)
};

class ClockNet {
public:
    ClockNet();

    // Initialize with default or provided configuration
    void begin(const ClockNetConfig* config = nullptr);

    // Call regularly in loop() for auto-reconnect, NTP checking, and weather fetching
    void loop();

    // Wi-Fi Management
    bool connectWiFi(const char* ssid, const char* password, uint32_t timeoutMs = 15000);
    void disconnectWiFi();
    void startAPMode(const char* apSSID = nullptr, const char* apPassword = nullptr);
    bool isConnected() const;
    WifiState getWifiState() const;
    String getIPAddress() const;
    String getSSID() const;
    int8_t getRSSI() const;
    void setHostname(const char* hostname);
    const char* getHostname() const;

    // Time & NTP Services
    bool syncNTP(uint32_t timeoutMs = 5000);
    bool isNtpSynced() const;
    ClockTime getTime(bool blinkColon = false) const;
    void setTimezoneOffset(int offsetSeconds);
    void setTimezone(int hours, int minutes = 0);
    void setNtpServers(const char* server1, const char* server2 = nullptr);

    // Geolocation Services
    bool updateGeoLocation();
    GeoLocation getGeoLocation() const;
    void setManualCoordinates(float lat, float lon, const char* city = nullptr, const char* country = nullptr);
    void setAutoLocation(bool enable);

    // Weather Services
    bool updateWeather();
    WeatherData getWeather() const;
    void setWeatherUpdateInterval(uint32_t intervalMs);
    bool isWeatherFetching() const;

    // Asynchronous background task helpers
    void applyFetchedWeather(float temp, int humidity, int code, bool isDay);
    void applyFetchedGeo(const char* city, const char* country, const char* countryCode, const char* tz, float lat, float lon, int offset);

    // Configuration
    ClockNetConfig& getConfig();
    void setConfig(const ClockNetConfig& cfg);

    // Helpers
    static const char* getWeatherConditionDescription(int wmoCode);
    static const char* getWeatherIconKey(int wmoCode, bool isDay);

private:
    ClockNetConfig config;
    WifiState wifiState;
    GeoLocation geoLocation;
    WeatherData weatherData;

    unsigned long lastWifiAttempt;
    int wifiRetryCount;
    unsigned long lastNtpSyncCheck;
    unsigned long lastWeatherFetch;
    bool ntpSynchronized;
    bool initialGeoFetched;
    volatile bool weatherTaskRunning;
    bool mdnsStarted;
    bool dnsServerStarted;
    DNSServer dnsServer;

    void handleWifiReconnect();
    void startMDNS();
    void stopMDNS();
    void startCaptiveDNS();
    void stopCaptiveDNS();
    void applyTimeConfig();
    bool fetchIpApiGeo();
    bool fetchOpenMeteoWeather(float lat, float lon);
};

extern ClockNet clockNet;
