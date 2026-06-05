#include <WiFi.h>
#include <WebSocketsServer.h>

const char* ssid = "TAN";
const char* password = "ngoctan123";

WebSocketsServer webSocket(81);

// ===== PIN =====
#define SOUND_PIN 34
#define R_PIN 25
#define G_PIN 26
#define B_PIN 27

// ===== SIGNAL =====
float filtered = 0;
float baseline = 0;
float sig = 0;
float energy = 0;

// ===== HISTORY =====
float history[100];
int hIndex = 0;

// ===== TIMER =====
unsigned long lastWS = 0;

// ================= PWM SETUP (ESP32 CORE 3.x) =================
void setupPWM() {
  ledcAttach(R_PIN, 5000, 8);
  ledcAttach(G_PIN, 5000, 8);
  ledcAttach(B_PIN, 5000, 8);
}

// ================= LED RGB (SÁNG MẠNH HƠN) =================
void setRGB(int r, int g, int b) {
  // 🔥 tăng độ sáng tổng thể (boost 20%)
  r = constrain(r * 1.2, 0, 255);
  g = constrain(g * 1.2, 0, 255);
  b = constrain(b * 1.2, 0, 255);

  ledcWrite(R_PIN, r);
  ledcWrite(G_PIN, g);
  ledcWrite(B_PIN, b);
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  setupPWM();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }

  Serial.println("\nWiFi OK");
  Serial.println(WiFi.localIP());

  webSocket.begin();

  // ===== CALIBRATION =====
  long sum = 0;
  for (int i = 0; i < 120; i++) {
    sum += analogRead(SOUND_PIN);
    delay(5);
  }
  baseline = sum / 120.0;
}

// ================= LOOP =================
void loop() {
  webSocket.loop();

  int raw = analogRead(SOUND_PIN);

  // ===== FILTER =====
  filtered = filtered * 0.85 + raw * 0.15;
  baseline = baseline * 0.995 + filtered * 0.005;

  sig = filtered - baseline;
  energy = abs(sig);

  // ===== HISTORY =====
  history[hIndex] = energy;
  hIndex = (hIndex + 1) % 100;

  // ================= LED CONTROL (SÁNG + RÕ) =================
  if (energy < 30) {
    setRGB(0, 255, 0);       // 🟢 xanh sáng mạnh
  }
  else if (energy < 120) {
    setRGB(255, 255, 0);     // 🟡 vàng sáng mạnh
  }
  else {
    setRGB(255, 0, 0);       // 🔴 đỏ max sáng
  }

  // ================= SERIAL DEBUG =================
  Serial.print("RAW:");
  Serial.print(raw);

  Serial.print(" | SIG:");
  Serial.print(sig);

  Serial.print(" | ENERGY:");
  Serial.println(energy);

  // ================= WEB SOCKET =================
  if (millis() - lastWS > 150) {

    String json = "{";

    json += "\"signal\":" + String(sig, 2) + ",";
    json += "\"energy\":" + String(energy, 2) + ",";

    // FFT giả lập
    json += "\"fft\":[";
    for (int i = 0; i < 8; i++) {
      float v = energy * (0.3 + random(0, 100) / 250.0);
      json += String(v, 1);
      if (i < 7) json += ",";
    }
    json += "],";

    // history
    json += "\"history\":[";
    for (int i = 0; i < 60; i++) {
      int idx = (hIndex + i) % 100;
      json += String(history[idx]);
      if (i < 59) json += ",";
    }
    json += "]";

    json += "}";

    webSocket.broadcastTXT(json);

    lastWS = millis();
  }

  delay(5);
}