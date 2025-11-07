#define BLYNK_TEMPLATE_ID "TMPL6hJHM62t9"
#define BLYNK_TEMPLATE_NAME "TH3"
#define BLYNK_AUTH_TOKEN "hWvMhhqxz9n5XVahCq04ngejFHVFH8G9"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Thông tin WiFi
char ssid[] = "tungdc28";
char pass[] = "tungdc22";

// Chân điều khiển
#define EN   14    // R_EN và L_EN chung
#define RPWM 27
#define LPWM 26

// Biến điều khiển
bool turnRight = false;
bool turnLeft = false;
int motorSpeed = 20;   // tốc độ cố định (0–255)

void setup() {
  Serial.begin(115200);

  pinMode(EN, OUTPUT);
  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);

  digitalWrite(EN, LOW);
  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("ESP32 đã kết nối Blynk!");
}

void loop() {
  Blynk.run();
  controlMotor();
}

// Quay phải
BLYNK_WRITE(V1) {
  turnRight = param.asInt();
  if (turnRight) {
    turnLeft = false;
    Blynk.virtualWrite(V2, 0); // Tắt nút trái khi bật phải
  }
}

// Quay trái
BLYNK_WRITE(V2) {
  turnLeft = param.asInt();
  if (turnLeft) {
    turnRight = false;
    Blynk.virtualWrite(V1, 0); // Tắt nút phải khi bật trái
  }
}

void controlMotor() {
  if (turnRight && !turnLeft) {
    digitalWrite(EN, HIGH);
    analogWrite(RPWM, motorSpeed);
    analogWrite(LPWM, 0);
    Serial.println("Quay phải");
  } else if (turnLeft && !turnRight) {
    digitalWrite(EN, HIGH);
    analogWrite(RPWM, 0);
    analogWrite(LPWM, motorSpeed);
    Serial.println("Quay trái");
  } else {
    stopMotor();
  }
}

void stopMotor() {
  digitalWrite(EN, LOW);
  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);
  Serial.println("Dừng động cơ");
}