#include <Adafruit_Sensor.h>
#include <DHT.h>

#define DHTPIN 4        // Chân DATA của DHT11 nối với GPIO4 (IO04 ESP32)
#define DHTTYPE DHT11   // Sử dụng cảm biến DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);   // Mở Serial Monitor ở baudrate 115200
  dht.begin();            // Khởi động cảm biến
  Serial.println("Bat dau doc du lieu nhiet do, do am tu cam bien DHT11...");
}

void loop() {
  float h = dht.readHumidity();       // Độ ẩm (%)
  float t = dht.readTemperature();    // Nhiệt độ (Celsius)
  float f = dht.readTemperature(true); // Nhiệt độ (Fahrenheit)

  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println("Loi: Khong doc duoc du lieu tu cam bien DHT11!");
    delay(2000);
    return;
  }

  Serial.print("Nhiet do: ");
  Serial.print(t);
  Serial.print(" *C  |  ");
  Serial.print(f);
  Serial.print(" *F  |  ");
  Serial.print("Do am: ");
  Serial.print(h);
  Serial.println(" %");

  delay(2000);
}