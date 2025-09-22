#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <TinyGPS++.h>
#include <SoftwareSerial.h>
#include <Servo.h>
#include "RF24.h"

/* Hardware configuration: Set up nRF24L01 radio on SPI bus plus pins 7 & 8 */
RF24 radio(7, 8);
Servo Motor, ServoCarma, ServoCuva1, ServoCuva2;

static const uint32_t GPSBaud = 9600;

unsigned long lastSignalMillis = 0;
const unsigned long noSignalTimeout = 1000;  // 1 sec

int acceleratie = 1500, dir = 90;
int DataToSend[10][10];
int DataReceived[10][10];

bool DescarcaCuva1 = false;
bool DescarcaCuva2 = false;
bool DispenserPornit = false;
bool SetNewHome = false;
bool ReturnHome = false;
int Spot1 = 0;
int Spot2 = 0;
int Spot3 = 0;

byte node_A_address[14] = "TelecomandaBARC";
byte node_B_address[14] = "NavomodelRECEIV";

void setup() {
  Serial.begin(9600);
  Serial.println(F("Asta e barca"));

  DataReceived[1][1] = 0;
  DataReceived[1][2] = 0;

  radio.begin();
  radio.setPALevel(RF24_PA_MAX); 
  radio.openWritingPipe(node_A_address);
  radio.openReadingPipe(1, node_B_address);
  radio.startListening();

  Motor.attach(2);
  ServoCarma.attach(3);
  ServoCuva1.attach(4);   // STANGA
  ServoCuva2.attach(5);   // DREAPTA

  lastSignalMillis = millis(); // inițializare
}

void loop() {
  // CONTROL CUVE
  ServoCuva1.write(DataReceived[1][1] == 1 ? 125 : 10);
  ServoCuva2.write(DataReceived[1][2] == 1 ? 35 : 150);

  // RECEPȚIE RADIO
  if (radio.available()) {
    radio.read(DataReceived, sizeof(DataReceived));
    lastSignalMillis = millis(); // resetăm timerul când primim date

    if (DataReceived[0][0] == 1) {
      acceleratie = map(DataReceived[0][1], 299, 540, 1000, 2000); 
      acceleratie = constrain(acceleratie, 1000, 2000);
      if (acceleratie > 1450 && acceleratie < 1550) acceleratie = 1500;

      dir = map(DataReceived[0][2], 135, 402, 180, 0);

      Serial.print(F("Acc: "));
      Serial.println(acceleratie);
      Serial.print(F("Y: "));
      Serial.println(DataReceived[0][2]);

      DataToSend[9][0] = 1;
      // radio.write(&DataToSend, sizeof(DataToSend));
    }
  }

  // VERIFICĂM TIMP FĂRĂ SEMNAL
  if (millis() - lastSignalMillis > noSignalTimeout) {
    acceleratie = 1500;
    dir = 90;
  }

  // ACTUALIZĂM SERVO
  Motor.writeMicroseconds(acceleratie);
  delayMicroseconds(500);
  ServoCarma.write(dir);
}

void SaveSettings(int** Data){
  DescarcaCuva1 = DataReceived[1][1];
  DescarcaCuva2 = DataReceived[1][2];
  DispenserPornit = DataReceived[1][3];
  SetNewHome = DataReceived[1][4];
  ReturnHome = DataReceived[1][5];
  Spot1 = DataReceived[1][6];
  Spot2 = DataReceived[1][7];
  Spot3 = DataReceived[1][8];
}
