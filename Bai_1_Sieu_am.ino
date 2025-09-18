#define TRIG_PIN 13   // GPIO13 nối với TRIGGER
#define ECHO_PIN 4    // GPIO04 nối với ECHO

long duration;
float distance;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println("Bat dau do khoang cach voi cam bien US-015...");
}

void loop() {
  // Phát xung siêu âm
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Đo thời gian xung phản hồi
  duration = pulseIn(ECHO_PIN, HIGH);

  // Tính khoảng cách (tốc độ âm thanh ~ 343 m/s)
  distance = duration * 0.0343 / 2;  // đơn vị cm

  // In kết quả
  Serial.print("Khoang cach: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(500); // chờ 0.5s đo lại
}
