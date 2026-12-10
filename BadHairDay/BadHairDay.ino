// Original TTGO T-Display, Arduino ESP32 core 3.x.
// TFT_eSPI must use Setup25_TTGO_T_Display.
// Set the Wi-Fi details locally. Keep them out of your GitHub copy.
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <cJSON.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>

constexpr int SERVO_PIN = 27;
constexpr int BACKLIGHT_PIN = 4;
TFT_eSPI screen;
constexpr char WEATHER_URL[] =
    "https://api.open-meteo.com/v1/forecast"
    "?latitude=40.7128&longitude=-74.0060&current=relative_humidity_2m";
constexpr unsigned long FETCH_INTERVAL_MS = 60000;

bool servoReady = false;
bool testMode = false;
bool fetchNow = true;
unsigned long lastFetch = 0;

void showHumidity(int humidity, bool testReading) {
  const char* message = humidity < 45 ? "Good Hair Day" :
                        humidity < 75 ? "Frizz Alert" : "Don't Even Bother";
  // Start with a limited sweep. Adjust after testing clearance.
  const long pulseUs = map(humidity, 0, 100, 1150, 1850);
  if (servoReady) {
    const uint32_t duty = (pulseUs * 16384L + 10000) / 20000;
    ledcWrite(SERVO_PIN, duty);
  }
  screen.fillScreen(TFT_BLACK);
  screen.setTextColor(TFT_WHITE);
  screen.setTextSize(2);
  screen.setCursor(12, 12);
  screen.print(testReading ? "TEST HUMIDITY" : "NYC HUMIDITY");
  screen.setTextSize(5);
  screen.setCursor(12, 43);
  screen.print(humidity);
  screen.print('%');
  screen.setTextSize(2);
  screen.setCursor(12, 106);
  screen.print(message);
  Serial.printf("%s | NYC humidity: %d%% | %s\n",
                testReading ? "TEST" : "LIVE", humidity, message);
}

void fetchHumidity() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Waiting for Wi-Fi. Type l to retry or 1 / 2 for test readings.");
    return;
  }

  WiFiClientSecure client;
  // Prototype setting for the public weather endpoint. Add CA validation before deployment.
  client.setInsecure();
  HTTPClient http;
  http.setConnectTimeout(4000);
  http.setTimeout(4000);
  if (!http.begin(client, WEATHER_URL)) {
    Serial.println("Could not open the weather connection.");
    return;
  }

  const int status = http.GET();
  if (status == HTTP_CODE_OK) {
    const String body = http.getString();
    cJSON* data = cJSON_Parse(body.c_str());
    const cJSON* current = cJSON_GetObjectItemCaseSensitive(data, "current");
    const cJSON* humidity = cJSON_GetObjectItemCaseSensitive(current, "relative_humidity_2m");
    const double value = cJSON_IsNumber(humidity) ? humidity->valuedouble : -1;
    cJSON_Delete(data);
    if (value >= 0 && value <= 100) {
      showHumidity(static_cast<int>(value + 0.5), false);
      http.end();
      return;
    }
    Serial.println("Weather response did not contain a valid humidity reading.");
  } else {
    Serial.printf("Weather request failed (%d).\n", status);
  }
  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(BACKLIGHT_PIN, OUTPUT);
  digitalWrite(BACKLIGHT_PIN, LOW);
  screen.init();
  screen.setRotation(1);
  screen.fillScreen(TFT_BLACK);
  screen.setTextColor(TFT_WHITE);
  screen.setTextSize(2);
  screen.setCursor(12, 16);
  screen.println("Bad Hair Day");
  screen.setCursor(12, 50);
  screen.print("Connecting to Wi-Fi");
  digitalWrite(BACKLIGHT_PIN, HIGH);
  servoReady = ledcAttach(SERVO_PIN, 50, 14);
  if (!servoReady) Serial.println("Servo pin setup failed.");

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin();  // Reuse credentials saved on this ESP32, if present.
  Serial.println("Bad Hair Day: type 1 for 30%, 2 for 90%, or l for live.");
}

void loop() {
  while (Serial.available()) {
    switch (Serial.read()) {
      case 'w': {
        // USB setup. The password stays on the Mac and the ESP32.
        Serial.setTimeout(2000);
        const String name = Serial.readStringUntil('\n');
        const String password = Serial.readStringUntil('\n');
        if (name.length() == 0 || name.length() > 32 || password.length() > 64) {
          Serial.println("Invalid Wi-Fi details.");
          break;
        }
        WiFi.persistent(true);
        WiFi.disconnect(false, false);
        WiFi.begin(name.c_str(), password.c_str());
        testMode = false;
        fetchNow = true;
        Serial.println("Connecting to the supplied Wi-Fi network.");
        break;
      }
      case '1':
        testMode = true;
        showHumidity(30, true);
        break;
      case '2':
        testMode = true;
        showHumidity(90, true);
        break;
      case 'l':
        testMode = false;
        fetchNow = true;
        break;
    }
  }

  if (!testMode && (fetchNow || millis() - lastFetch >= FETCH_INTERVAL_MS)) {
    fetchNow = false;
    lastFetch = millis();
    if (WiFi.status() != WL_CONNECTED) lastFetch -= FETCH_INTERVAL_MS - 5000;
    fetchHumidity();
  }
  delay(20);
}
