#include <TinyGPS++.h>

TinyGPSPlus gps;

void setup() {
  Serial.begin(9600);      // Pentru Serial Monitor
  Serial1.begin(9600);     // GPS conectat la TX1 (18) / RX1 (19)

  Serial.println(F("Test GPS - Arduino Mega - Serial1"));
}

void loop() {
  while (Serial1.available() > 0) {
    gps.encode(Serial1.read());
  }

  if (gps.location.isUpdated()) {
    Serial.print(F("Lat: ")); Serial.println(gps.location.lat(), 6);
    Serial.print(F("Lng: ")); Serial.println(gps.location.lng(), 6);
    Serial.print(F("Satellites: ")); Serial.println(gps.satellites.value());
    Serial.print(F("Date: "));
    Serial.print(gps.date.day()); Serial.print("/");
    Serial.print(gps.date.month()); Serial.print("/");
    Serial.println(gps.date.year());

    Serial.print(F("Time: "));
    Serial.print(gps.time.hour()); Serial.print(":");
    Serial.print(gps.time.minute()); Serial.print(":");
    Serial.println(gps.time.second());

    Serial.println(F("-----"));
  }
}
