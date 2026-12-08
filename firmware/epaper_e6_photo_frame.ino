#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Preferences.h>

#include <Seeed_GFX.h>
#include "board/boards/XIAO_ePaper_Boards.h"
#include "panel/configs/Seeed_Panel_Configs.h"
#include "driver/epaper/Driver_ED2208.h"
#include "panel/Panel_EPaper.h"
#include "Helvetica18pt7b.h"
#include "secrets.h"
#include "image.h"

#define VOLTAGE_PIN A0
#define ADC_ENABLE_PIN A5

#define LED_PIN LED_BUILTIN

#define uS_TO_M_FACTOR 60000000ULL

Seeed_GFX display;
Preferences preferences;

bool lowBattery = false;
int sleepTime = 30;

void setup() {
  Serial.begin(115200);

  unsigned long startWait = millis();
  while (!Serial && (millis() - startWait < 2500)) {
    delay(10);
  }
  delay(200);

  //initialise epaper
  if (!display.begin<Board_XIAO_ePaper_EE04, Config_Seeed_ePaper_7inch3_Colorful_ED2208>()) {
    Serial.println("Displat init failed");
    Serial.println(display.lastResult().message);
    enterDeepSleep();
    return;
  }

  pinMode(LED_PIN, OUTPUT);
  checkBattery();

  preferences.begin("images", false);
  unsigned long bootCount = preferences.getInt("boot", 0);

  bootCount++;

  preferences.putInt("boot", bootCount);
  preferences.end();

  Serial.print("Boot #");
  Serial.println(bootCount);

  //reserve psram for array
  size_t bufSize = ((size_t)display.width() * (size_t)display.height()) / 2;  //192,000 bytes
  uint8_t* buf = (uint8_t*)ps_malloc(bufSize);
  if (!buf) {
    Serial.println("PSRAM failed.");
    enterDeepSleep();
    return;
  }

  WiFi.begin(WIFI_SSID, WIFI_PASS);

  const unsigned long WIFI_TIMEOUT_MS = 15000;
  unsigned long startAttemptTime = millis();

  while (WiFi.status() != WL_CONNECTED && (millis() - startAttemptTime < WIFI_TIMEOUT_MS)) {
    Serial.print(".");
    delay(300);
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected.");
    digitalWrite(LED_PIN, LOW);
  } else {
    Serial.println("WiFi timed out.");
    WiFi.disconnect(true);
    displayError(1);
  }

  String jsonUrl = "https://api.github.com/repos/" + String(GH_OWNER) + "/" + String(GH_REPO) + "/contents/playlist.json?ref=main";

  WiFiClientSecure client1;
  client1.setInsecure();
  HTTPClient http1;

  http1.begin(client1, jsonUrl);
  http1.addHeader("Authorization", String("Bearer ") + GITHUB_PAT);
  http1.addHeader("Accept", "application/vnd.github.raw");
  http1.addHeader("User-Agent", "ESP32");

  int code1 = http1.GET();
  Serial.print("JSON status: ");
  Serial.println(code1);

  if (code1 == 200) {
    String jsonText = http1.getString();
    //Serial.print(jsonText);
    http1.end();

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, jsonText);

    if (!err) {
      int rev = doc["rev"];
      sleepTime = doc["interval_min"];
      if (sleepTime < 5) sleepTime = 30;
      int totalItems = doc["items"].size();

      if (totalItems > 0) {
        preferences.begin("images", false);
        int lastRev = preferences.getInt("rev", -1);
        int lastIdx = preferences.getInt("idx", -1);

        int nextIdx = lastIdx + 1;

        if (rev != lastRev || nextIdx >= totalItems) {
          nextIdx = 0;
        }

        String imgPath = doc["items"][nextIdx].as<String>();
        Serial.print("Photo index: ");
        Serial.println(nextIdx);
        Serial.print("Photo name: ");
        Serial.println(imgPath);

        String imgUrl = "https://api.github.com/repos/" + String(GH_OWNER) + "/" + String(GH_REPO) + "/contents/" + imgPath + "?ref=main";

        WiFiClientSecure client2;
        client2.setInsecure();
        HTTPClient http2;

        http2.begin(client2, imgUrl);
        http2.addHeader("Authorization", String("Bearer ") + GITHUB_PAT);
        http2.addHeader("Accept", "application/vnd.github.raw");
        http2.addHeader("User-Agent", "ESP32");

        int code2 = http2.GET();
        Serial.print("BIN status: ");
        Serial.println(code2);

        if (code2 == 200) {
          WiFiClient* stream = http2.getStreamPtr();
          int got = 0;
          unsigned long dlStart = millis();
          while ((http2.connected() || stream->available() > 0) && got < bufSize && (millis() - dlStart < 20000)) {
            if (stream->available() > 0) {
              int n = stream->readBytes(buf + got, bufSize - got);
              got = got + n;
            } else {
              delay(1);
            }
          }
          if (got != bufSize) {
            Serial.println("Imcomplete BIN download");
            displayError(4);
          }
          Serial.print("Downloaded bytes: ");
          Serial.println(got);

          if (got == bufSize) {
            digitalWrite(LED_PIN, HIGH);
            display.fillScreen(TFT_WHITE);
            display.pushImage4BPP(0, 0, display.width(), display.height(), buf, true);
            if (lowBattery) display.pushImage4BPP(735, 434, 50, 31, battery, true);
            display.refresh();

            if (rev != lastRev) preferences.putInt("rev", rev);
            preferences.putInt("idx", nextIdx);
            Serial.print("Saved rev: ");
            Serial.println(rev);
            Serial.print("Saved idx: ");

            Serial.println(nextIdx);
          }
        } else {
          Serial.print("BIN: HTTP REQUEST FAILED: ");
          Serial.println(code2);
          displayError(4);
        }
        http2.end();
        preferences.end();
      }
    } else {
      Serial.print("JSON: JSON PARSING FAILED: ");
      Serial.println(err.f_str());
      displayError(3);
    }
  } else {
    http1.end();
    Serial.print("JSON: HTTP REQUEST FAILED: ");
    Serial.println(code1);
    displayError(2);
  }
  free(buf);

  enterDeepSleep();
}

void loop() {
  // put your main code here, to run repeatedly:
}

void checkBattery() {
  pinMode(VOLTAGE_PIN, INPUT);
  pinMode(ADC_ENABLE_PIN, OUTPUT);
  digitalWrite(ADC_ENABLE_PIN, HIGH);

  delay(10);

  analogReadResolution(12);
  int adcValue = analogRead(VOLTAGE_PIN);
  float voltage = (adcValue / 4096.0) * 7.16;
  int btyLevel = (int)(((voltage - 3.2) / (4.2 - 3.2)) * 100.0);
  btyLevel = constrain(btyLevel, 0, 100);

  Serial.print("ADC: ");
  Serial.print(adcValue);
  Serial.print(" Voltage: ");
  Serial.print(voltage);
  Serial.print(" Level: ");
  Serial.println(btyLevel);

  digitalWrite(ADC_ENABLE_PIN, LOW);

  delay(100);

  if (btyLevel <= 0) {
    displayError(0);
  }

  if (btyLevel <= 15) {
    lowBattery = true;
  }
}

void enterDeepSleep() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  Serial.print("Sleeping for ");
  Serial.print(sleepTime);
  Serial.println(" minutes.");
  Serial.flush();

  esp_sleep_enable_timer_wakeup(sleepTime * uS_TO_M_FACTOR);
  esp_deep_sleep_start();
}

void displayError(int type) {
  display.fillScreen(TFT_WHITE);
  display.pushImage4BPP(250, 44, 300, 300, angry_face, true);
  display.setTextColor(TFT_BLACK);
  display.setFreeFont(&Helvetica18pt7b);

  String errorText[] = {
    "no more battery liao..",            // 0
    "no wifi walao how i update ooo..",  // 1
    "idk json http broken..",            // 2
    "json parsing dunno why cannot..",   // 3
    "bin http cannot use walao.."        // 4
  };

  const int errorCount = sizeof(errorText) / sizeof(errorText[0]);
  if (type >= 0 && type < errorCount) {
    printCenteredText(errorText[type], 413, &Helvetica18pt7b);
  } else {
    printCenteredText("something spoilt liao idk why..", 413, &Helvetica18pt7b);
  }

  display.refresh();

  enterDeepSleep();
}

void printCenteredText(String text, int yPos, const GFXfont* font) {
  display.setFreeFont(font);
  int16_t xCentered = (display.width() - display.textWidth(text)) / 2;
  if (xCentered < 0) xCentered = 0;
  display.setCursor(xCentered, yPos);
  display.print(text);
}