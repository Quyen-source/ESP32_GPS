#include <TinyGPS++.h>
#include <TinyGPSPlus.h>

#include <HardwareSerial.h>

// Chân kết nối GPS
#define RXD2 42  // RX của ESP32-S3 (kết nối với TX của GPS)
#define TXD2 41 // TX của ESP32-S3 (kết nối với RX của GPS)
#define GPS_BAUD 9600                                               

// Khởi tạo TinyGPS++
TinyGPSPlus gps;
HardwareSerial gpsSerial(2); // Dùng UART2 cho GPS

void setup() {
  Serial.begin(115200);  // Debug
  gpsSerial.begin(GPS_BAUD, SERIAL_8N1, RXD2, TXD2); // Giao tiếp với GPS
  Serial.println("ESP32-S3 GPS NEO-6M Test");
}

void loop() {
  // Kiểm tra tín hiệu GPS
  while (gpsSerial.available()) {  
    char c = gpsSerial.read();
    Serial.write(c); // In dữ liệu thô từ GPS (chuỗi NMEA)
    gps.encode(c);  // Giải mã dữ liệu GPS
  }

  // Nếu GPS cập nhật vị trí mới
  if (gps.location.isUpdated()) {
    Serial.println("\n==== GPS Data ====");
    Serial.print("LAT: "); Serial.println(gps.location.lat(), 6);
    Serial.print("LONG: "); Serial.println(gps.location.lng(), 6);
    Serial.print("SPEED (km/h): "); Serial.println(gps.speed.kmph());
    Serial.print("ALT (m): "); Serial.println(gps.altitude.meters());
    Serial.print("HDOP: "); Serial.println(gps.hdop.value() / 100.0);
    Serial.print("Satellites: "); Serial.println(gps.satellites.value());
    Serial.print("Time (UTC): ");
    Serial.println(String(gps.date.year()) + "/" + String(gps.date.month()) + "/" + 
                   String(gps.date.day()) + " " + String(gps.time.hour()) + ":" + 
                   String(gps.time.minute()) + ":" + String(gps.time.second()));
    Serial.println("===================\n");
  }
}
