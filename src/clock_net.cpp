#include "clock_net.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

// Singleton instance
ClockNet clockNet;

static const char* DAY_NAMES_SHORT[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
static const char* MONTH_NAMES_SHORT[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

static TaskHandle_t s_weatherTaskHandle = nullptr;
static SemaphoreHandle_t s_weatherMutex = nullptr;
static volatile bool s_weatherTaskRunning = false;

struct WeatherTaskParams {
    ClockNet* instance;
    float lat;
    float lon;
    bool needGeo;
};

static void weatherTaskFunc(void* parameter) {
    WeatherTaskParams* p = (WeatherTaskParams*)parameter;
    if (!p || !p->instance) {
        s_weatherTaskRunning = false;
        vTaskDelete(NULL);
        return;
    }

    ClockNet* net = p->instance;
    float lat = p->lat;
    float lon = p->lon;
    bool needGeo = p->needGeo;
    delete p;

    // 1. If Geolocation is needed, fetch it first in the background
    if (needGeo) {
        HTTPClient httpGeo;
        WiFiClient clientGeo;
        const char* geoUrl = "http://ip-api.com/json/?fields=status,message,country,countryCode,city,lat,lon,timezone,offset";
        Serial.printf("[ClockNet][Async] Requesting Geolocation from: %s\n", geoUrl);
        httpGeo.begin(clientGeo, geoUrl);
        httpGeo.setTimeout(5000);
        int geoCode = httpGeo.GET();
        if (geoCode == HTTP_CODE_OK) {
            String payload = httpGeo.getString();
            httpGeo.end();

#if ARDUINOJSON_VERSION_MAJOR >= 7
            JsonDocument doc;
#else
            DynamicJsonDocument doc(1024);
#endif
            DeserializationError err = deserializeJson(doc, payload);
            if (!err && doc["status"] == "success") {
                const char* city = doc["city"] | "Hanoi";
                const char* country = doc["country"] | "Vietnam";
                const char* countryCode = doc["countryCode"] | "VN";
                const char* tz = doc["timezone"] | "Asia/Bangkok";
                lat = doc["lat"] | lat;
                lon = doc["lon"] | lon;
                int offset = doc["offset"] | 25200;

                net->applyFetchedGeo(city, country, countryCode, tz, lat, lon, offset);
                Serial.printf("[ClockNet][Async] GeoLocation updated: %s, %s (%.4f, %.4f)\n", city, country, lat, lon);
            }
        } else {
            httpGeo.end();
            Serial.printf("[ClockNet][Async] Geolocation HTTP failed, code: %d\n", geoCode);
        }
    }

    // 2. Fetch Open-Meteo Weather
    bool weatherSuccess = false;
    HTTPClient http;
    WiFiClient client;
    char url[256];
    snprintf(url, sizeof(url),
             "http://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f&current=temperature_2m,relative_humidity_2m,weather_code,is_day&current_weather=true",
             lat, lon);

    Serial.printf("[ClockNet][Async] Fetching Weather from: %s\n", url);
    http.begin(client, url);
    http.setUserAgent("ESP32SmartClock/1.0");
    http.setTimeout(7000);

    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        http.end();

#if ARDUINOJSON_VERSION_MAJOR >= 7
        JsonDocument doc;
#else
        DynamicJsonDocument doc(2048);
#endif
        DeserializationError err = deserializeJson(doc, payload);
        if (!err) {
            float temp = 0.0f;
            int humidity = 0;
            int code = 0;
            bool isDay = true;

            if (!doc["current"].isNull()) {
                JsonObject cur = doc["current"];
                temp = cur["temperature_2m"] | 0.0f;
                humidity = cur["relative_humidity_2m"] | 0;
                code = cur["weather_code"] | 0;
                isDay = (cur["is_day"] | 1) == 1;
            } else if (!doc["current_weather"].isNull()) {
                JsonObject cur = doc["current_weather"];
                temp = cur["temperature"] | 0.0f;
                humidity = 50;
                code = cur["weathercode"] | 0;
                isDay = (cur["is_day"] | 1) == 1;
            }

            net->applyFetchedWeather(temp, humidity, code, isDay);
            weatherSuccess = true;
            Serial.printf("[ClockNet][Async] Weather updated: %.1fC, %d%%, WMO %d (%s)\n",
                          temp, humidity, code, isDay ? "Day" : "Night");
        } else {
            Serial.printf("[ClockNet][Async] JSON parse error: %s\n", err.c_str());
        }
    } else {
        http.end();
        Serial.printf("[ClockNet][Async] Open-Meteo HTTP failed (code %d). Trying wttr.in backup...\n", httpCode);
    }

    // 3. Fallback to wttr.in if Open-Meteo returned 429 (Daily rate limit) or failed
    if (!weatherSuccess) {
        HTTPClient httpBackup;
        WiFiClient clientBackup;
        char backupUrl[128];
        snprintf(backupUrl, sizeof(backupUrl), "http://wttr.in/%.4f,%.4f?format=%%t+%%h+%%C", lat, lon);
        Serial.printf("[ClockNet][Async] Fetching fallback weather from: %s\n", backupUrl);
        httpBackup.begin(clientBackup, backupUrl);
        httpBackup.setUserAgent("curl/7.68.0");
        httpBackup.setTimeout(6000);
        int backupCode = httpBackup.GET();
        if (backupCode == HTTP_CODE_OK) {
            String payload = httpBackup.getString();
            httpBackup.end();
            payload.trim();
            Serial.printf("[ClockNet][Async] wttr.in response: %s\n", payload.c_str());

            float temp = 0;
            int humidity = 50;
            char* p = (char*)payload.c_str();
            temp = (float)strtod(p, &p);

            char* pct = strchr(p, '%');
            if (pct) {
                char* hStart = pct - 1;
                while (hStart > p && isdigit(*(hStart - 1))) hStart--;
                humidity = atoi(hStart);
                p = pct + 1;
                while (*p == ' ') p++;
            }

            String condStr = p;
            condStr.trim();
            String condLower = condStr;
            condLower.toLowerCase();

            int code = 1;
            if (condLower.indexOf("thunder") >= 0) code = 95;
            else if (condLower.indexOf("snow") >= 0 || condLower.indexOf("blizzard") >= 0) code = 71;
            else if (condLower.indexOf("drizzle") >= 0) code = 51;
            else if (condLower.indexOf("heavy rain") >= 0 || condLower.indexOf("torrential") >= 0) code = 65;
            else if (condLower.indexOf("rain") >= 0 || condLower.indexOf("shower") >= 0) code = 61;
            else if (condLower.indexOf("fog") >= 0 || condLower.indexOf("mist") >= 0 || condLower.indexOf("haze") >= 0) code = 45;
            else if (condLower.indexOf("overcast") >= 0) code = 3;
            else if (condLower.indexOf("cloud") >= 0) code = 2;
            else if (condLower.indexOf("clear") >= 0 || condLower.indexOf("sunny") >= 0) code = 0;

            time_t nowTime = time(nullptr);
            struct tm ti;
            localtime_r(&nowTime, &ti);
            bool isDay = (ti.tm_hour >= 6 && ti.tm_hour < 18);

            net->applyFetchedWeather(temp, humidity, code, isDay);
            weatherSuccess = true;
            Serial.printf("[ClockNet][Async] Fallback weather updated: %.1fC, %d%%, WMO %d (%s)\n",
                          temp, humidity, code, isDay ? "Day" : "Night");
        } else {
            httpBackup.end();
            Serial.printf("[ClockNet][Async] wttr.in backup failed, code: %d\n", backupCode);
        }
    }

    s_weatherTaskRunning = false;
    s_weatherTaskHandle = nullptr;
    vTaskDelete(NULL);
}

ClockNet::ClockNet()
    : wifiState(WIFI_STATE_DISCONNECTED)
    , lastWifiAttempt(0)
    , wifiRetryCount(0)
    , lastNtpSyncCheck(0)
    , lastWeatherFetch(0)
    , ntpSynchronized(false)
    , initialGeoFetched(false)
    , weatherTaskRunning(false)
    , mdnsStarted(false)
    , dnsServerStarted(false)
{
    if (!s_weatherMutex) {
        s_weatherMutex = xSemaphoreCreateMutex();
    }
    // Defaults: GMT+7 (Vietnam / Indochina time, 25200 seconds)
    memset(&config, 0, sizeof(config));
    strlcpy(config.apSSID, "ESP32-Clock-AP", sizeof(config.apSSID));
    config.apPassword[0] = '\0'; // Open by default or protected if configured
    strlcpy(config.hostname, "display-clock", sizeof(config.hostname));
    strlcpy(config.ntpServer1, "pool.ntp.org", sizeof(config.ntpServer1));
    strlcpy(config.ntpServer2, "time.google.com", sizeof(config.ntpServer2));
    config.gmtOffsetSeconds = 7 * 3600; // GMT+7 = 25200s
    config.daylightOffsetSeconds = 0;
    config.autoLocation = true;
    config.manualLat = 21.0285f;    // Hanoi default
    config.manualLon = 105.8542f;
    strlcpy(config.manualCity, "Hanoi", sizeof(config.manualCity));
    strlcpy(config.manualCountry, "Vietnam", sizeof(config.manualCountry));
    config.weatherIntervalMs = 15 * 60 * 1000; // 15 minutes

    // Initialize GeoLocation
    memset(&geoLocation, 0, sizeof(geoLocation));
    strlcpy(geoLocation.city, config.manualCity, sizeof(geoLocation.city));
    strlcpy(geoLocation.country, config.manualCountry, sizeof(geoLocation.country));
    strlcpy(geoLocation.countryCode, "VN", sizeof(geoLocation.countryCode));
    strlcpy(geoLocation.timezone, "Asia/Bangkok", sizeof(geoLocation.timezone));
    geoLocation.latitude = config.manualLat;
    geoLocation.longitude = config.manualLon;
    geoLocation.gmtOffsetSeconds = config.gmtOffsetSeconds;
    geoLocation.valid = false;

    // Initialize WeatherData
    memset(&weatherData, 0, sizeof(weatherData));
    weatherData.temp = 25.0f;
    weatherData.humidity = 65;
    weatherData.weatherCode = 0;
    weatherData.isDay = true;
    strlcpy(weatherData.conditionText, "Clear Sky", sizeof(weatherData.conditionText));
    strlcpy(weatherData.iconKey, "sun", sizeof(weatherData.iconKey));
    weatherData.lastFetchTime = 0;
    weatherData.valid = false;
}

void ClockNet::begin(const ClockNetConfig* userConfig) {
    if (userConfig != nullptr) {
        config = *userConfig;
    }
    if (config.hostname[0] == '\0') {
        strlcpy(config.hostname, "display-clock", sizeof(config.hostname));
    }
    if (config.apSSID[0] == '\0') {
        strlcpy(config.apSSID, "ESP32-Clock-AP", sizeof(config.apSSID));
    }

    Serial.println("[ClockNet] Initializing Network & Time Subsystem...");

    // Apply Timezone / NTP configuration
    applyTimeConfig();

    // Check if Wi-Fi credentials are provided
    if (config.wifiSSID[0] != '\0') {
        Serial.printf("[ClockNet] Starting Wi-Fi connection to SSID: %s\n", config.wifiSSID);
        connectWiFi(config.wifiSSID, config.wifiPassword, 10000);
    } else {
        Serial.println("[ClockNet] No Wi-Fi SSID configured. Starting fallback AP mode...");
        startAPMode();
    }
}

void ClockNet::loop() {
    // 0. Process Captive Portal DNS requests when SoftAP DNS is active
    if (dnsServerStarted) {
        dnsServer.processNextRequest();
    }

    // 1. Wi-Fi Reconnection & AP fallback management
    handleWifiReconnect();

    // 2. Periodic NTP Check (strictly once every 60 seconds / 1 minute)
    if (isConnected()) {
        unsigned long now = millis();
        if (ntpSynchronized) {
            // Synced: query NTP once per minute (internal RTC counts in between).
            if (now - lastNtpSyncCheck >= 60000UL) {
                lastNtpSyncCheck = now;
                sntp_set_sync_status(SNTP_SYNC_STATUS_RESET);
                sntp_restart();   // servers/timezone already configured: just re-query
                syncNTP(0);       // Non-blocking check without delay!
            }
        } else {
            // Not synced yet: configure ONCE, then just wait for the reply (do not restart SNTP
            // every few seconds - that cancels the pending request). Re-configure after 20 s.
            static unsigned long ntpStarted = 0;
            if (ntpStarted == 0 || now - ntpStarted >= 20000UL) {
                ntpStarted = now;
                sntp_set_sync_status(SNTP_SYNC_STATUS_RESET);
                applyTimeConfig();
            }
            time_t t = time(nullptr);
            struct tm tmv;
            localtime_r(&t, &tmv);
            if (tmv.tm_year > 120) {
                ntpSynchronized = true;
                lastNtpSyncCheck = now;
                ntpStarted = 0;
                sntp_stop();
                Serial.printf("[ClockNet] NTP synced: %02d:%02d:%02d\n", tmv.tm_hour, tmv.tm_min, tmv.tm_sec);
            }
        }

        // 3 & 4. Periodic Weather & Geolocation Fetch (Asynchronous background task on Core 0)
        if (!s_weatherTaskRunning && (now - lastWeatherFetch >= config.weatherIntervalMs || lastWeatherFetch == 0 || (config.autoLocation && !initialGeoFetched))) {
            updateWeather();
        }
    }
}

void ClockNet::handleWifiReconnect() {
    if (wifiState == WIFI_STATE_CONNECTING) {
        if (WiFi.status() == WL_CONNECTED) {
            wifiState = WIFI_STATE_CONNECTED;
            wifiRetryCount = 0;
            Serial.printf("[ClockNet] Wi-Fi Connected! IP: %s, RSSI: %d dBm\n", 
                          WiFi.localIP().toString().c_str(), WiFi.RSSI());
            stopCaptiveDNS();
            startMDNS();
            applyTimeConfig();
            syncNTP(3000);
            lastNtpSyncCheck = millis();
            return;
        }

        if (millis() - lastWifiAttempt > 15000) {
            Serial.println("[ClockNet] Wi-Fi connection attempt timed out.");
            wifiRetryCount++;
            if (wifiRetryCount >= 3) {
                Serial.println("[ClockNet] Max connection retries exceeded. Falling back to AP mode.");
                startAPMode();
            } else {
                wifiState = WIFI_STATE_DISCONNECTED;
                lastWifiAttempt = millis();
            }
        }
        return;
    }

    if (wifiState == WIFI_STATE_CONNECTED) {
        if (WiFi.status() != WL_CONNECTED) {
            Serial.println("[ClockNet] Wi-Fi connection lost! Will attempt reconnect.");
            stopMDNS();
            wifiState = WIFI_STATE_DISCONNECTED;
            lastWifiAttempt = millis();
        }
        return;
    }

    if (wifiState == WIFI_STATE_DISCONNECTED && config.wifiSSID[0] != '\0') {
        unsigned long now = millis();
        if (now - lastWifiAttempt > 10000) {
            Serial.printf("[ClockNet] Attempting Wi-Fi reconnect to %s (attempt %d)...\n", 
                          config.wifiSSID, wifiRetryCount + 1);
            lastWifiAttempt = now;
            WiFi.disconnect();
            WiFi.mode(WIFI_STA);
            WiFi.setHostname(config.hostname);
            WiFi.begin(config.wifiSSID, config.wifiPassword);
            wifiState = WIFI_STATE_CONNECTING;
        }
    }
}

bool ClockNet::connectWiFi(const char* ssid, const char* password, uint32_t timeoutMs) {
    if (!ssid || ssid[0] == '\0') {
        return false;
    }

    strlcpy(config.wifiSSID, ssid, sizeof(config.wifiSSID));
    if (password) {
        strlcpy(config.wifiPassword, password, sizeof(config.wifiPassword));
    } else {
        config.wifiPassword[0] = '\0';
    }

    Serial.printf("[ClockNet] Connecting to Wi-Fi SSID '%s'...\n", config.wifiSSID);
    WiFi.disconnect();
    WiFi.mode(WIFI_STA);
    WiFi.setHostname(config.hostname);
    WiFi.begin(config.wifiSSID, config.wifiPassword);
    wifiState = WIFI_STATE_CONNECTING;
    lastWifiAttempt = millis();

    if (timeoutMs > 0) {
        unsigned long start = millis();
        while (WiFi.status() != WL_CONNECTED && (millis() - start < timeoutMs)) {
            delay(100);
            yield();
        }

        if (WiFi.status() == WL_CONNECTED) {
            wifiState = WIFI_STATE_CONNECTED;
            wifiRetryCount = 0;
            Serial.printf("[ClockNet] Wi-Fi connected! IP: %s\n", WiFi.localIP().toString().c_str());
            stopCaptiveDNS();
            startMDNS();
            applyTimeConfig();
            syncNTP(3000);
            lastNtpSyncCheck = millis();
            return true;
        } else {
            Serial.println("[ClockNet] Connection failed within timeout.");
            wifiRetryCount++;
            if (wifiRetryCount >= 3) {
                startAPMode();
            }
            return false;
        }
    }

    return false;
}

void ClockNet::disconnectWiFi() {
    stopMDNS();
    stopCaptiveDNS();
    WiFi.disconnect();
    wifiState = WIFI_STATE_DISCONNECTED;
}

void ClockNet::startAPMode(const char* apSSID, const char* apPassword) {
    if (apSSID && apSSID[0] != '\0') {
        strlcpy(config.apSSID, apSSID, sizeof(config.apSSID));
    }
    if (apPassword) {
        strlcpy(config.apPassword, apPassword, sizeof(config.apPassword));
    }

    Serial.printf("[ClockNet] Starting Access Point: '%s'...\n", config.apSSID);
    WiFi.mode(WIFI_AP_STA); // Allow STA reconnection in background if needed
    bool success;
    if (config.apPassword[0] != '\0') {
        success = WiFi.softAP(config.apSSID, config.apPassword);
    } else {
        success = WiFi.softAP(config.apSSID);
    }

    if (success) {
        // If the station is already online keep that state (AP runs alongside, NTP/weather keep working)
        wifiState = (WiFi.status() == WL_CONNECTED) ? WIFI_STATE_CONNECTED : WIFI_STATE_AP_MODE;
        Serial.printf("[ClockNet] AP active. Gateway IP: %s\n", WiFi.softAPIP().toString().c_str());
        if (wifiState == WIFI_STATE_AP_MODE) {
            startCaptiveDNS();
        }
        startMDNS();
    } else {
        Serial.println("[ClockNet] Failed to start SoftAP!");
    }
}

bool ClockNet::isConnected() const {
    return (wifiState == WIFI_STATE_CONNECTED) && (WiFi.status() == WL_CONNECTED);
}

WifiState ClockNet::getWifiState() const {
    return wifiState;
}

String ClockNet::getIPAddress() const {
    if (wifiState == WIFI_STATE_CONNECTED) {
        return WiFi.localIP().toString();
    } else if (wifiState == WIFI_STATE_AP_MODE) {
        return WiFi.softAPIP().toString();
    }
    return String("0.0.0.0");
}

String ClockNet::getSSID() const {
    if (wifiState == WIFI_STATE_CONNECTED) {
        return WiFi.SSID();
    } else if (wifiState == WIFI_STATE_AP_MODE) {
        return String(config.apSSID);
    }
    return String("");
}

int8_t ClockNet::getRSSI() const {
    if (isConnected()) {
        return WiFi.RSSI();
    }
    return -100;
}

void ClockNet::setHostname(const char* hostname) {
    if (!hostname || hostname[0] == '\0') {
        return;
    }
    strlcpy(config.hostname, hostname, sizeof(config.hostname));
    WiFi.setHostname(config.hostname);
    if (isConnected() || wifiState == WIFI_STATE_AP_MODE) {
        startMDNS();
    }
}

const char* ClockNet::getHostname() const {
    return config.hostname;
}

void ClockNet::startMDNS() {
    if (config.hostname[0] == '\0') {
        return;
    }
    if (mdnsStarted) {
        MDNS.end();
        mdnsStarted = false;
    }
    if (MDNS.begin(config.hostname)) {
        MDNS.addService("http", "tcp", 80);
        mdnsStarted = true;
        Serial.printf("[ClockNet] mDNS started: http://%s.local\n", config.hostname);
    } else {
        Serial.printf("[ClockNet] Failed to start mDNS for '%s.local'\n", config.hostname);
    }
}

void ClockNet::stopMDNS() {
    if (mdnsStarted) {
        MDNS.end();
        mdnsStarted = false;
    }
}

void ClockNet::startCaptiveDNS() {
    if (dnsServerStarted) {
        dnsServer.stop();
        dnsServerStarted = false;
    }
    if (dnsServer.start(53, "*", WiFi.softAPIP())) {
        dnsServerStarted = true;
        Serial.printf("[ClockNet] Captive DNS started on AP IP %s\n", WiFi.softAPIP().toString().c_str());
    }
}

void ClockNet::stopCaptiveDNS() {
    if (dnsServerStarted) {
        dnsServer.stop();
        dnsServerStarted = false;
    }
}

// ----------------- NTP & Time Services -----------------

void ClockNet::applyTimeConfig() {
    Serial.printf("[ClockNet] Configuring NTP: Offset=%ds, Server1=%s, Server2=%s\n",
                  config.gmtOffsetSeconds, config.ntpServer1, config.ntpServer2);
    configTime(config.gmtOffsetSeconds, config.daylightOffsetSeconds, 
               config.ntpServer1, config.ntpServer2);
}

bool ClockNet::syncNTP(uint32_t timeoutMs) {
    if (!isConnected()) {
        return false;
    }

    struct tm timeinfo;
    time_t now = time(nullptr);
    localtime_r(&now, &timeinfo);
    if (timeinfo.tm_year > 120 && sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED) {
        ntpSynchronized = true;
        sntp_stop();
        return true;
    }

    if (timeoutMs == 0) {
        return false;
    }

    unsigned long start = millis();
    while (millis() - start < timeoutMs) {
        now = time(nullptr);
        localtime_r(&now, &timeinfo);
        if (timeinfo.tm_year > 120 && sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED) {
            ntpSynchronized = true;
            sntp_stop();
            Serial.printf("[ClockNet] NTP resync complete: %02d:%02d:%02d\n",
                          timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
            return true;
        }
        delay(20);
        yield();
    }

    // Fallback check if time is valid (year > 120)
    now = time(nullptr);
    localtime_r(&now, &timeinfo);
    if (timeinfo.tm_year > 120) {
        ntpSynchronized = true;
        sntp_stop();
        return true;
    }

    return false;
}

bool ClockNet::isNtpSynced() const {
    return ntpSynchronized;
}

ClockTime ClockNet::getTime(bool blinkColon) const {
    ClockTime ct;
    memset(&ct, 0, sizeof(ct));

    time_t now = time(nullptr);
    struct tm timeinfo;
    localtime_r(&now, &timeinfo);

    ct.year = timeinfo.tm_year + 1900;
    ct.month = timeinfo.tm_mon + 1;
    ct.day = timeinfo.tm_mday;
    ct.dayOfWeek = timeinfo.tm_wday; // 0=Sun, 6=Sat
    ct.hour = timeinfo.tm_hour;
    ct.minute = timeinfo.tm_min;
    ct.second = timeinfo.tm_sec;
    ct.ntpSynced = ntpSynchronized && (timeinfo.tm_year > 120);

    char colon = blinkColon ? ' ' : ':';
    snprintf(ct.timeStr, sizeof(ct.timeStr), "%02d%c%02d%c%02d", ct.hour, colon, ct.minute, colon, ct.second);

    int dow = (ct.dayOfWeek >= 0 && ct.dayOfWeek < 7) ? ct.dayOfWeek : 0;
    int monIdx = (ct.month >= 1 && ct.month <= 12) ? (ct.month - 1) : 0;

    strlcpy(ct.dayName, DAY_NAMES_SHORT[dow], sizeof(ct.dayName));
    strlcpy(ct.monthName, MONTH_NAMES_SHORT[monIdx], sizeof(ct.monthName));

    snprintf(ct.dateStr, sizeof(ct.dateStr), "%s, %02d %s %04d", ct.dayName, ct.day, ct.monthName, ct.year);
    snprintf(ct.dateShortStr, sizeof(ct.dateShortStr), "%02d/%02d/%04d", ct.day, ct.month, ct.year);

    return ct;
}

void ClockNet::setTimezoneOffset(int offsetSeconds) {
    config.gmtOffsetSeconds = offsetSeconds;
    applyTimeConfig();
    if (isConnected()) {
        syncNTP(2000);
        lastNtpSyncCheck = millis();
    }
}

void ClockNet::setTimezone(int hours, int minutes) {
    int totalSeconds = (hours * 3600) + (minutes * 60);
    setTimezoneOffset(totalSeconds);
}

void ClockNet::setNtpServers(const char* server1, const char* server2) {
    if (server1 && server1[0] != '\0') {
        strlcpy(config.ntpServer1, server1, sizeof(config.ntpServer1));
    }
    if (server2 && server2[0] != '\0') {
        strlcpy(config.ntpServer2, server2, sizeof(config.ntpServer2));
    }
    applyTimeConfig();
    if (isConnected()) {
        syncNTP(2000);
        lastNtpSyncCheck = millis();
    }
}

// ----------------- Geolocation Services -----------------

bool ClockNet::updateGeoLocation() {
    if (!isConnected()) {
        return false;
    }
    if (s_weatherTaskRunning) {
        return false;
    }
    initialGeoFetched = false;
    return updateWeather();
}

bool ClockNet::fetchIpApiGeo() {
    return updateGeoLocation();
}

void ClockNet::applyFetchedGeo(const char* city, const char* country, const char* countryCode, const char* tz, float lat, float lon, int offset) {
    if (s_weatherMutex && xSemaphoreTake(s_weatherMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        strlcpy(geoLocation.city, city, sizeof(geoLocation.city));
        strlcpy(geoLocation.country, country, sizeof(geoLocation.country));
        strlcpy(geoLocation.countryCode, countryCode, sizeof(geoLocation.countryCode));
        strlcpy(geoLocation.timezone, tz, sizeof(geoLocation.timezone));
        geoLocation.latitude = lat;
        geoLocation.longitude = lon;
        geoLocation.gmtOffsetSeconds = offset;
        geoLocation.valid = true;
        initialGeoFetched = true;
        xSemaphoreGive(s_weatherMutex);
    }
    if (config.autoLocation && config.gmtOffsetSeconds != offset) {
        config.gmtOffsetSeconds = offset;
        applyTimeConfig();
    }
}

GeoLocation ClockNet::getGeoLocation() const {
    if (s_weatherMutex && xSemaphoreTake(s_weatherMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        GeoLocation gl = geoLocation;
        xSemaphoreGive(s_weatherMutex);
        return gl;
    }
    return geoLocation;
}

void ClockNet::setManualCoordinates(float lat, float lon, const char* city, const char* country) {
    config.manualLat = lat;
    config.manualLon = lon;
    if (city && city[0] != '\0') {
        strlcpy(config.manualCity, city, sizeof(config.manualCity));
        strlcpy(geoLocation.city, city, sizeof(geoLocation.city));
    }
    if (country && country[0] != '\0') {
        strlcpy(config.manualCountry, country, sizeof(config.manualCountry));
        strlcpy(geoLocation.country, country, sizeof(geoLocation.country));
    }
    geoLocation.latitude = lat;
    geoLocation.longitude = lon;
    geoLocation.valid = true;

    if (isConnected()) {
        updateWeather();
    }
}

void ClockNet::setAutoLocation(bool enable) {
    config.autoLocation = enable;
    if (enable && isConnected()) {
        updateGeoLocation();
    }
}

// ----------------- Weather Services (Asynchronous) -----------------

bool ClockNet::updateWeather() {
    if (!isConnected()) {
        return false;
    }

    if (s_weatherTaskRunning) {
        return false;
    }

    // Minimum 30 s between any two requests (protects against HTTP 429 from Open-Meteo)
    static unsigned long lastAttempt = 0;
    unsigned long nowMs = millis();
    if (lastAttempt != 0 && nowMs - lastAttempt < 30000UL) {
        return false;
    }
    lastAttempt = nowMs;
    lastWeatherFetch = nowMs;

    float targetLat = (geoLocation.valid && config.autoLocation) ? geoLocation.latitude : config.manualLat;
    float targetLon = (geoLocation.valid && config.autoLocation) ? geoLocation.longitude : config.manualLon;

    WeatherTaskParams* params = new WeatherTaskParams();
    params->instance = this;
    params->lat = targetLat;
    params->lon = targetLon;
    params->needGeo = (config.autoLocation && !initialGeoFetched);

    s_weatherTaskRunning = true;
    BaseType_t res = xTaskCreatePinnedToCore(
        weatherTaskFunc,
        "weatherAsync",
        8192,
        params,
        1,  // Low priority
        &s_weatherTaskHandle,
        0   // Core 0 (WiFi/Network core) - leaves Core 1 100% free for 25 FPS UI rendering!
    );

    if (res != pdPASS) {
        Serial.println("[ClockNet] Failed to spawn async weather task!");
        delete params;
        s_weatherTaskRunning = false;
        return false;
    }

    return true;
}

bool ClockNet::fetchOpenMeteoWeather(float lat, float lon) {
    (void)lat; (void)lon;
    return updateWeather();
}

void ClockNet::applyFetchedWeather(float temp, int humidity, int code, bool isDay) {
    if (s_weatherMutex && xSemaphoreTake(s_weatherMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        weatherData.temp = temp;
        weatherData.humidity = humidity;
        weatherData.weatherCode = code;
        weatherData.isDay = isDay;
        weatherData.lastFetchTime = millis();
        weatherData.valid = true;
        strlcpy(weatherData.conditionText, getWeatherConditionDescription(code), sizeof(weatherData.conditionText));
        strlcpy(weatherData.iconKey, getWeatherIconKey(code, isDay), sizeof(weatherData.iconKey));
        lastWeatherFetch = millis();
        xSemaphoreGive(s_weatherMutex);
    }
}

bool ClockNet::isWeatherFetching() const {
    return s_weatherTaskRunning;
}

WeatherData ClockNet::getWeather() const {
    if (s_weatherMutex && xSemaphoreTake(s_weatherMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        WeatherData wd = weatherData;
        xSemaphoreGive(s_weatherMutex);
        return wd;
    }
    return weatherData;
}

void ClockNet::setWeatherUpdateInterval(uint32_t intervalMs) {
    config.weatherIntervalMs = intervalMs;
}

ClockNetConfig& ClockNet::getConfig() {
    return config;
}

void ClockNet::setConfig(const ClockNetConfig& cfg) {
    config = cfg;
    applyTimeConfig();
    if (isConnected()) {
        updateWeather();
    }
}

// ----------------- Weather Helpers -----------------

const char* ClockNet::getWeatherConditionDescription(int wmoCode) {
    switch (wmoCode) {
        case 0: return "Clear Sky";
        case 1: return "Mainly Clear";
        case 2: return "Partly Cloudy";
        case 3: return "Overcast";
        case 45:
        case 48: return "Foggy";
        case 51:
        case 53:
        case 55: return "Drizzle";
        case 56:
        case 57: return "Freezing Drizzle";
        case 61:
        case 63: return "Rain";
        case 65: return "Heavy Rain";
        case 66:
        case 67: return "Freezing Rain";
        case 71:
        case 73:
        case 75: return "Snow Fall";
        case 77: return "Snow Grains";
        case 80:
        case 81: return "Rain Showers";
        case 82: return "Violent Showers";
        case 85:
        case 86: return "Snow Showers";
        case 95: return "Thunderstorm";
        case 96:
        case 99: return "Thunderstorm w/ Hail";
        default: return "Fair";
    }
}

const char* ClockNet::getWeatherIconKey(int wmoCode, bool isDay) {
    switch (wmoCode) {
        case 0:
            return isDay ? "sun" : "moon";
        case 1:
        case 2:
            return isDay ? "partly_cloudy_day" : "partly_cloudy_night";
        case 3:
            return "cloudy";
        case 45:
        case 48:
            return "fog";
        case 51:
        case 53:
        case 55:
            return "drizzle";
        case 56:
        case 57:
            return "snow";
        case 61:
        case 63:
            return "rain";
        case 65:
            return "heavy_rain";
        case 66:
        case 67:
            return "rain_snow";
        case 71:
        case 73:
        case 75:
        case 77:
            return "snow";
        case 80:
        case 81:
            return "rain";
        case 82:
            return "heavy_rain";
        case 85:
        case 86:
            return "snow";
        case 95:
        case 96:
        case 99:
            return "thunderstorm";
        default:
            return isDay ? "sun" : "moon";
    }
}
