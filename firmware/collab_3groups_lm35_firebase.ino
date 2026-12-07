#include <WiFi.h>
#include <FirebaseESP32.h>
#include <math.h>

// ================= KONFIGURASI WIFI & FIREBASE =================
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define FIREBASE_HOST "your-project-default-rtdb.asia-southeast1.firebasedatabase.app"
#define FIREBASE_AUTH "YOUR_FIREBASE_DATABASE_SECRET_OR_TOKEN"

// ================= IDENTITAS KELOMPOK =================
// Pilih salah satu: "VarelAngga" | "NafisTasya" | "AnggaraDhiaz"
#define MY_GROUP "VarelAngga"

// ================= PARAMETER SENSOR, OP-AMP & LPF =================
const int LM35_PIN = 34;
const int NUM_SAMPLES = 50;
const float OPAMP_GAIN = 1.0;       // Sesuaikan dengan gain Op-Amp non-inverting
float calibrationOffset = 1.0;     // Offset kalibrasi (°C)

// ================= PARAMETER DETEKSI & TIMING =================
const float FIRE_THRESHOLD_C = 30.0;
const float TRIANGLE_SIDE_CM = 7.0;
const unsigned long SEND_INTERVAL_MS = 1000;
const unsigned long WIFI_RETRY_MS    = 3000;

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

unsigned long lastSendMs = 0;
unsigned long lastWifiTryMs = 0;
float lastGoodTemp = 28.0;
float tempGroup1 = 0.0;
float tempGroup2 = 0.0;
float tempGroup3 = 0.0;
bool firebaseOk = false;

float estimateHotspotDistCm(float tempC) {
  if (tempC < FIRE_THRESHOLD_C) return TRIANGLE_SIDE_CM;
  float ratio = (tempC - FIRE_THRESHOLD_C) / 25.0f;
  if (ratio > 1.0f) ratio = 1.0f;
  float distCm = TRIANGLE_SIDE_CM * (1.0f - (0.85f * ratio));
  if (distCm < 0.5f) distCm = 0.5f;
  return distCm;
}

float readFilteredTemperatureC() {
  long totalMv = 0;
  int validCount = 0;

  for (int i = 0; i < NUM_SAMPLES; i++) {
    uint32_t mv = analogReadMilliVolts(LM35_PIN);
    float rawC = ((float)mv / OPAMP_GAIN / 10.0f) - calibrationOffset;

    if (rawC >= 0.0f && rawC <= 120.0f) {
      totalMv += mv;
      validCount++;
    }
    delay(4);
  }

  if (validCount == 0) return lastGoodTemp;

  float avgMv = (float)totalMv / validCount;
  float lm35Mv = avgMv / OPAMP_GAIN;
  float tempC = (lm35Mv / 10.0f) - calibrationOffset;
  if (tempC < 0.0f) tempC = 0.0f;
  lastGoodTemp = tempC;
  return tempC;
}

String buildZoneStatus(float t1, float t2, float t3) {
  if (t1 >= FIRE_THRESHOLD_C || t2 >= FIRE_THRESHOLD_C || t3 >= FIRE_THRESHOLD_C) {
    float maxT = t1;
    if (t2 > maxT) maxT = t2;
    if (t3 > maxT) maxT = t3;

    if (maxT == t1) return "PERINGATAN! Titik panas di Zona Varel-Angga (S1)";
    if (maxT == t2) return "PERINGATAN! Titik panas di Zona Nafis-Tasya (S2)";
    return "PERINGATAN! Titik panas di Zona Anggara-Dhiaz-Hafidz (S3)";
  }
  return "Aman (Suhu di bawah ambang 30.0 C)";
}

void ensureWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  unsigned long now = millis();
  if (now - lastWifiTryMs >= WIFI_RETRY_MS) {
    lastWifiTryMs = now;
    firebaseOk = false;
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }
}

float readGroupTempFallback(const char* nodePath, const char* legacyPath, float currentVal) {
  if (Firebase.getFloat(fbdo, nodePath)) {
    if (fbdo.dataType() == "float" || fbdo.dataType() == "int" || fbdo.dataType() == "double") {
      return fbdo.floatData();
    }
  }
  if (Firebase.getFloat(fbdo, legacyPath)) {
    if (fbdo.dataType() == "float" || fbdo.dataType() == "int" || fbdo.dataType() == "double") {
      return fbdo.floatData();
    }
  }
  return currentVal;
}

void syncToFirebase(float myTemp, float myDistCm, bool isHot) {
  if (WiFi.status() != WL_CONNECTED || !Firebase.ready()) {
    firebaseOk = false;
    return;
  }

  float tRound = roundf(myTemp * 100.0f) / 100.0f;
  float dRound = roundf(myDistCm * 100.0f) / 100.0f;

  FirebaseJson payload;
  payload.set("suhu", tRound);
  payload.set("jarak_api_cm", dRound);
  payload.set("api_terdeteksi", isHot);
  payload.set("ts", (int)(millis() / 1000));

  String nodePath = String("/Monitoring_Kebakaran/Nodes/") + String(MY_GROUP);
  if (!Firebase.setJSON(fbdo, nodePath, payload)) {
    firebaseOk = false;
    return;
  }

  if (String(MY_GROUP) == "VarelAngga") {
    tempGroup1 = tRound;
    Firebase.setFloat(fbdo, "/Monitoring_Kebakaran/Suhu_VarelAngga", tRound);
    tempGroup2 = readGroupTempFallback("/Monitoring_Kebakaran/Nodes/NafisTasya/suhu",
                                       "/Monitoring_Kebakaran/Suhu_NafisTasya", tempGroup2);
    tempGroup3 = readGroupTempFallback("/Monitoring_Kebakaran/Nodes/AnggaraDhiaz/suhu",
                                       "/Monitoring_Kebakaran/Suhu_AnggaraDhiaz", tempGroup3);
  } else if (String(MY_GROUP) == "NafisTasya") {
    tempGroup2 = tRound;
    Firebase.setFloat(fbdo, "/Monitoring_Kebakaran/Suhu_NafisTasya", tRound);
    tempGroup1 = readGroupTempFallback("/Monitoring_Kebakaran/Nodes/VarelAngga/suhu",
                                       "/Monitoring_Kebakaran/Suhu_VarelAngga", tempGroup1);
    tempGroup3 = readGroupTempFallback("/Monitoring_Kebakaran/Nodes/AnggaraDhiaz/suhu",
                                       "/Monitoring_Kebakaran/Suhu_AnggaraDhiaz", tempGroup3);
  } else {
    tempGroup3 = tRound;
    Firebase.setFloat(fbdo, "/Monitoring_Kebakaran/Suhu_AnggaraDhiaz", tRound);
    tempGroup1 = readGroupTempFallback("/Monitoring_Kebakaran/Nodes/VarelAngga/suhu",
                                       "/Monitoring_Kebakaran/Suhu_VarelAngga", tempGroup1);
    tempGroup2 = readGroupTempFallback("/Monitoring_Kebakaran/Nodes/NafisTasya/suhu",
                                       "/Monitoring_Kebakaran/Suhu_NafisTasya", tempGroup2);
  }

  String zoneStatus = buildZoneStatus(tempGroup1, tempGroup2, tempGroup3);
  firebaseOk = Firebase.setString(fbdo, "/Monitoring_Kebakaran/Status_Lokasi_Api", zoneStatus);
}

void setup() {
  Serial.begin(115200);
  analogSetPinAttenuation(LM35_PIN, ADC_11db);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  lastWifiTryMs = millis();

  config.database_url = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;
  config.timeout.serverResponse = 10000;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {
  ensureWiFi();

  float t = readFilteredTemperatureC();
  float dCm = estimateHotspotDistCm(t);
  bool isHot = (t >= FIRE_THRESHOLD_C);

  unsigned long now = millis();
  if (now - lastSendMs >= SEND_INTERVAL_MS || lastSendMs == 0) {
    lastSendMs = now;
    syncToFirebase(t, dCm, isHot);
  }

  Serial.printf("[%s] Suhu: %.1f C | Est. Jarak: %.1f cm | FB: %s\n",
                MY_GROUP, t, dCm, firebaseOk ? "OK" : "RETRY");
}
