#include <WiFi.h>
#include <DHT.h>

// ----------------- Konfigurasi WiFi -----------------
const char* ssid     = "GEDUNG B - WPA";
const char* password = "123123123";

// ----------------- Konfigurasi DHT22 ----------------
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// ----------------- Konfigurasi Sensor Hujan ---------
#define RAIN_DIGITAL 4    // D0 modul hujan
#define RAIN_ANALOG  34   // A0 modul hujan

// ----------------- Konfigurasi Sensor Cahaya --------
#define LIGHT_DIGITAL 5   // D0 modul cahaya

void setup() {
  Serial.begin(115200);

  dht.begin();
  pinMode(RAIN_DIGITAL, INPUT);
  pinMode(LIGHT_DIGITAL, INPUT);

  // --------- Koneksi ke WiFi ----------
  Serial.println("Menghubungkan ke WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("WiFi terhubung, IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // --------- Baca DHT22 -----------
  float suhu   = dht.readTemperature();
  float lembab = dht.readHumidity();

  if (isnan(suhu) || isnan(lembab)) {
    Serial.println("Gagal membaca DHT22!");
  }

  // --------- Baca Sensor Hujan -----
  int hujanDigital = digitalRead(RAIN_DIGITAL);
  int hujanAnalog  = analogRead(RAIN_ANALOG);
  String statusHujan = (hujanDigital == 0) ? "HUJAN" : "TIDAK HUJAN";

  // --------- Baca Sensor Cahaya ----
  int cahayaDigital = digitalRead(LIGHT_DIGITAL);
  String statusCahaya = (cahayaDigital == 0) ? "GELAP" : "TERANG";

  // --------- Tampilkan ke Serial Monitor -----
  Serial.println("===== MONITORING LINGKUNGAN ESP32 =====");
  Serial.print("Suhu       : "); Serial.print(suhu);   Serial.println(" °C");
  Serial.print("Kelembapan : "); Serial.print(lembab); Serial.println(" %");
  Serial.print("Hujan (D)  : "); Serial.print(hujanDigital);
  Serial.print(" | Hujan (A): "); Serial.println(hujanAnalog);
  Serial.print("Status Hujan   : "); Serial.println(statusHujan);
  Serial.print("Status Cahaya  : "); Serial.println(statusCahaya);
  Serial.print("IP Address     : "); Serial.println(WiFi.localIP());
  Serial.println("----------------------------------------");

  delay(2000);
}
