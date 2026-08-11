#include <Arduino.h>
#include <ESPmDNS.h>
#include <M5Unified.h>
#include <Preferences.h>
#include <WebServer.h>
#include <WiFi.h>

#include "web_page.h"

#if __has_include("wifi_config.h")
#include "wifi_config.h"
#else
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#endif

namespace {
constexpr uint32_t WIFI_TIMEOUT_MS = 15000;
constexpr uint32_t RENDER_INTERVAL_MS = 16;
constexpr uint32_t NETWORK_STATUS_DURATION_MS = 5000;
constexpr size_t MAX_MESSAGE_CHARS = 80;
constexpr size_t MAX_MESSAGE_BYTES = 320;
constexpr uint16_t MIN_SCROLL_SPEED = 10;
constexpr uint16_t MAX_SCROLL_SPEED = 200;
constexpr uint16_t DEFAULT_SCROLL_SPEED = 200;
constexpr char HOST_NAME[] = "atoms3-sign";
constexpr char AP_SSID[] = "AtomS3-Message";
constexpr char AP_PASSWORD[] = "soundstone";
constexpr char DEFAULT_MESSAGE[] =
    "ぼくはネスだ。ぼくはここまできた。ぼくはもうすぐ…ぼくはもうすぐ…"
    "ぼくはもうすぐ？どうなるのだろう？";

WebServer server(80);
Preferences preferences;
M5Canvas canvas(&M5.Display);

String currentMessage = DEFAULT_MESSAGE;
float scrollX = 0.0f;
int32_t messageWidth = 0;
uint32_t lastFrameAt = 0;
uint16_t scrollSpeed = DEFAULT_SCROLL_SPEED;
bool networkStatusVisible = false;
uint32_t networkStatusUntil = 0;

bool isUtf8Continuation(uint8_t value) {
  return (value & 0xC0) == 0x80;
}

size_t utf8CharacterCount(const String &value) {
  size_t count = 0;
  for (size_t i = 0; i < value.length(); ++i) {
    if (!isUtf8Continuation(static_cast<uint8_t>(value[i]))) {
      ++count;
    }
  }
  return count;
}

bool isAcceptableMessage(const String &value) {
  if (value.isEmpty() || value.length() > MAX_MESSAGE_BYTES ||
      utf8CharacterCount(value) > MAX_MESSAGE_CHARS) {
    return false;
  }

  for (size_t i = 0; i < value.length(); ++i) {
    const uint8_t byte = static_cast<uint8_t>(value[i]);
    if (byte < 0x20 && byte != ' ') {
      return false;
    }
  }
  return true;
}

String jsonEscape(const String &value) {
  String escaped;
  escaped.reserve(value.length() + 8);
  for (size_t i = 0; i < value.length(); ++i) {
    const char c = value[i];
    switch (c) {
      case '\"': escaped += F("\\\""); break;
      case '\\': escaped += F("\\\\"); break;
      case '\b': escaped += F("\\b"); break;
      case '\f': escaped += F("\\f"); break;
      case '\n': escaped += F("\\n"); break;
      case '\r': escaped += F("\\r"); break;
      case '\t': escaped += F("\\t"); break;
      default:
        if (static_cast<uint8_t>(c) >= 0x20) {
          escaped += c;
        }
        break;
    }
  }
  return escaped;
}

void useMarqueeFont() {
  canvas.setFont(&fonts::efontJA_24);
  canvas.setTextSize(5);
  canvas.setTextDatum(middle_left);
}

void showNetworkStatus() {
  canvas.fillSprite(TFT_BLACK);
  canvas.setTextColor(TFT_WHITE, TFT_BLACK);
  canvas.setTextDatum(middle_center);

  if (WiFi.status() == WL_CONNECTED) {
    canvas.setFont(&fonts::efontJA_24);
    canvas.setTextSize(0.5f);
    canvas.drawString("IP ADDRESS", canvas.width() / 2, 37);
    canvas.drawString(WiFi.localIP().toString().c_str(), canvas.width() / 2, 78);
  } else {
    canvas.setFont(&fonts::efontJA_24);
    canvas.setTextSize(0.5f);
    canvas.drawString("Wi-Fi", canvas.width() / 2, 38);
    canvas.setTextSize(1);
    canvas.drawString("接続エラー", canvas.width() / 2, 78);
  }

  canvas.pushSprite(0, 0);
  useMarqueeFont();
  networkStatusVisible = true;
  networkStatusUntil = millis() + NETWORK_STATUS_DURATION_MS;
}

void resetMarquee() {
  messageWidth = canvas.textWidth(currentMessage.c_str());
  scrollX = static_cast<float>(M5.Display.width());
  lastFrameAt = millis();
}

void drawMarquee(bool force = false) {
  const uint32_t now = millis();
  if (!force) {
    const uint32_t elapsed = now - lastFrameAt;
    if (elapsed < RENDER_INTERVAL_MS) {
      return;
    }
    scrollX -= static_cast<float>(scrollSpeed) * elapsed / 1000.0f;
  }
  lastFrameAt = now;

  canvas.fillSprite(TFT_BLACK);
  canvas.drawString(currentMessage.c_str(), static_cast<int32_t>(scrollX),
                    canvas.height() / 2);
  canvas.pushSprite(0, 0);

  if (scrollX < -messageWidth - 20) {
    scrollX = static_cast<float>(canvas.width());
  }
}

void sendSettingsJson() {
  server.send(200, "application/json; charset=utf-8",
              String(F("{\"message\":\"")) + jsonEscape(currentMessage) +
                  F("\",\"speed\":") + scrollSpeed + F("}"));
}

bool parseScrollSpeed(const String &value, uint16_t &parsedSpeed) {
  if (value.isEmpty()) {
    return false;
  }

  char *end = nullptr;
  const long candidate = strtol(value.c_str(), &end, 10);
  if (*end != '\0' || candidate < MIN_SCROLL_SPEED || candidate > MAX_SCROLL_SPEED) {
    return false;
  }
  parsedSpeed = static_cast<uint16_t>(candidate);
  return true;
}

void handleMessageUpdate() {
  if (!server.hasArg("message")) {
    server.send(400, "application/json; charset=utf-8",
                F("{\"error\":\"message is required\"}"));
    return;
  }

  String nextMessage = server.arg("message");
  nextMessage.trim();
  if (!isAcceptableMessage(nextMessage)) {
    server.send(400, "application/json; charset=utf-8",
                F("{\"error\":\"message must be 1 to 80 characters\"}"));
    return;
  }

  uint16_t nextSpeed = scrollSpeed;
  if (server.hasArg("speed") && !parseScrollSpeed(server.arg("speed"), nextSpeed)) {
    server.send(400, "application/json; charset=utf-8",
                F("{\"error\":\"speed must be between 10 and 200\"}"));
    return;
  }

  currentMessage = nextMessage;
  scrollSpeed = nextSpeed;
  preferences.putString("message", currentMessage);
  preferences.putUShort("speed", scrollSpeed);
  networkStatusVisible = false;
  resetMarquee();
  drawMarquee(true);
  sendSettingsJson();
}

void startNetwork() {
  const bool hasCredentials = String(WIFI_SSID).length() > 0 &&
                              String(WIFI_SSID) != "YOUR_WIFI_SSID" &&
                              String(WIFI_SSID) != "YOUR_2_4_GHZ_WIFI_SSID";

  if (hasCredentials) {
    WiFi.mode(WIFI_STA);
    WiFi.setHostname(HOST_NAME);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.printf("Connecting to Wi-Fi: %s", WIFI_SSID);

    const uint32_t startedAt = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startedAt < WIFI_TIMEOUT_MS) {
      drawMarquee();
      delay(10);
      if ((millis() / 500) != ((millis() - 10) / 500)) {
        Serial.print('.');
      }
    }
    Serial.println();
  }

  if (WiFi.status() == WL_CONNECTED) {
    if (MDNS.begin(HOST_NAME)) {
      MDNS.addService("http", "tcp", 80);
    }
    Serial.println("Wi-Fi connected.");
    Serial.printf("URL: http://%s.local/\n", HOST_NAME);
    Serial.printf("IP : http://%s/\n", WiFi.localIP().toString().c_str());
    return;
  }

  WiFi.disconnect(true);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.println("Access point mode started.");
  Serial.printf("SSID: %s\n", AP_SSID);
  Serial.printf("PASS: %s\n", AP_PASSWORD);
  Serial.printf("URL : http://%s/\n", WiFi.softAPIP().toString().c_str());
  showNetworkStatus();
}

void startWebServer() {
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
  });
  server.on("/api/message", HTTP_GET, sendSettingsJson);
  server.on("/api/message", HTTP_POST, handleMessageUpdate);
  server.onNotFound([]() {
    server.send(404, "text/plain; charset=utf-8", "Not found");
  });
  server.begin();
  Serial.println("Web server started.");
}
}  // namespace

void setup() {
  auto config = M5.config();
  config.serial_baudrate = 115200;
  M5.begin(config);

  M5.Display.setRotation(0);
  M5.Display.setBrightness(80);
  M5.Display.fillScreen(TFT_BLACK);

  canvas.setColorDepth(16);
  canvas.createSprite(M5.Display.width(), M5.Display.height());
  canvas.setTextColor(TFT_WHITE, TFT_BLACK);
  useMarqueeFont();

  preferences.begin("atom-sign", false);
  currentMessage = preferences.getString("message", DEFAULT_MESSAGE);
  scrollSpeed = preferences.getUShort("speed", DEFAULT_SCROLL_SPEED);
  if (!isAcceptableMessage(currentMessage)) {
    currentMessage = DEFAULT_MESSAGE;
  }
  if (scrollSpeed < MIN_SCROLL_SPEED || scrollSpeed > MAX_SCROLL_SPEED) {
    scrollSpeed = DEFAULT_SCROLL_SPEED;
  }

  resetMarquee();
  drawMarquee(true);
  startNetwork();
  startWebServer();
}

void loop() {
  M5.update();
  server.handleClient();

  if (M5.BtnA.wasClicked()) {
    showNetworkStatus();
  }

  if (networkStatusVisible) {
    if (static_cast<int32_t>(millis() - networkStatusUntil) >= 0) {
      networkStatusVisible = false;
      resetMarquee();
      drawMarquee(true);
    }
  } else {
    drawMarquee();
  }
  delay(1);
}
