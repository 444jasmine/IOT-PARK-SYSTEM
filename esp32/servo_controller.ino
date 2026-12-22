
#include <WiFi.h>
#include <WebServer.h>

// Konfigurasi WiFi
const char* ssid = "Racotta 4";
const char* password = "racottacoffeespace";

// Konfigurasi servo SG90
#define SERVO_PIN 13

const int PWM_FREQ = 50;
const int PWM_RESOLUTION = 16;

const int POSISI_TUTUP = 0;
const int POSISI_BUKA = 90;

int posisiServo = POSISI_TUTUP;
String statusServo = "Tertutup";

WebServer server(80);

// Konversi sudut ke PWM
uint32_t angleToDuty(int angle) {
  int pulseWidth = map(angle, 0, 180, 500, 2400);

  return (uint32_t)(
    (pulseWidth / 20000.0) * 65535
  );
}

// Kontrol servo
void gerakkanServo(int angle) {
  posisiServo = angle;
  ledcWrite(SERVO_PIN, angleToDuty(angle));

  if (angle == POSISI_BUKA) {
    statusServo = "Terbuka";
  } else {
    statusServo = "Tertutup";
  }
}

// Header CORS
void setCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods",
                    "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers",
                    "Content-Type");
}

// Endpoint status servo
void handleStatus() {
  setCORS();

  String json = "{";
  json += "\"status\":\"" + statusServo + "\",";
  json += "\"angle\":" + String(posisiServo);
  json += "}";

  server.send(200, "application/json", json);
}

// Endpoint buka servo
void handleOpen() {
  gerakkanServo(POSISI_BUKA);

  setCORS();

  String json = "{\"message\":\"Servo berhasil dibuka\",";
  json += "\"status\":\"" + statusServo + "\",";
  json += "\"angle\":" + String(posisiServo) + "}";

  server.send(200, "application/json", json);

  Serial.println("Servo dibuka: 90 derajat");
}

// Endpoint tutup servo
void handleClose() {
  gerakkanServo(POSISI_TUTUP);

  setCORS();

  String json = "{\"message\":\"Servo berhasil ditutup\",";
  json += "\"status\":\"" + statusServo + "\",";
  json += "\"angle\":" + String(posisiServo) + "}";

  server.send(200, "application/json", json);

  Serial.println("Servo ditutup: 0 derajat");
}

// Menangani preflight request browser
void handleOptions() {
  setCORS();
  server.send(204);
}


void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("ESP32 SERVO CONTROLLER");
  Serial.println("================================");

  // Inisialisasi PWM servo
  Serial.println("[1] Inisialisasi servo...");

  if (!ledcAttach(SERVO_PIN, PWM_FREQ, PWM_RESOLUTION)) {
    Serial.println("ERROR: PWM gagal diinisialisasi!");
    while (true) {
      delay(1000);
    }
  }

  gerakkanServo(POSISI_TUTUP);
  Serial.println("Servo berhasil diinisialisasi.");

  // Koneksi WiFi
  Serial.println("[2] Menghubungkan ke WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  int percobaan = 0;

  while (WiFi.status() != WL_CONNECTED && percobaan < 40) {
    delay(500);
    Serial.print(".");
    percobaan++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi berhasil terhubung!");

    Serial.print("IP ESP32: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("ERROR: Gagal terhubung ke WiFi.");
    Serial.println("Periksa SSID dan password.");
    return;
  }

  // Routing API
  Serial.println("[3] Mengaktifkan WebServer...");

  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/servo/open", HTTP_POST, handleOpen);
  server.on("/api/servo/close", HTTP_POST, handleClose);

  server.on("/api/status", HTTP_OPTIONS, handleOptions);
  server.on("/api/servo/open", HTTP_OPTIONS, handleOptions);
  server.on("/api/servo/close", HTTP_OPTIONS, handleOptions);

  server.begin();

  Serial.println("WebServer berhasil dijalankan!");
  Serial.println("API ESP32 aktif!");
  Serial.println("================================");
}

void loop() {
  server.handleClient();
}
