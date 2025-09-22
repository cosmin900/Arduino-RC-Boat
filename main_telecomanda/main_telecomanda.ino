#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <EventButton.h>
#include "RF24.h"

#define X_PIN  A0
#define Y_PIN  A1
#define BT_SPOT_1 2
#define BT_SPOT_2 3
#define BT_SPOT_3 4
#define BT_CUVA_2 5
#define BT_CUVA_1 6
#define BT_RETHOME 7
#define BT_FUNC 8

EventButton SPOT_1(BT_SPOT_1), SPOT_2(BT_SPOT_2), SPOT_3(BT_SPOT_3), FUNC(BT_FUNC), ALLCUVA(BT_RETHOME);

bool Stare_Cuva_1 = 0, Stare_Cuva_2 = 0, AllCuvaData = 0;
bool Stare_BT_Spot_1 = 0, Stare_BT_Spot_2 = 0, Stare_BT_Spot_3 = 0;
bool DEBUG = 0;

int Durata_BT_Spot = 2; //dupa cate secunde apasate pe buton sa actioneze locatia de salvat

int loadingBar = 0;

String MessageToDisplay = "0";

Adafruit_SSD1306 display = Adafruit_SSD1306(128, 32, &Wire);
/* Hardware configuration: Set up nRF24L01 radio on SPI bus plus pins 9 & 10 */
RF24 radio(9, 10);

byte node_A_address[14] = "TelecomandaBARC";
byte node_B_address[14] = "NavomodelRECEIV";

int DataToSend[10][10];
int DataReceived[10][10];

void onButton_SPOT_1_Press(EventButton& eb) {
  Serial.print("button1 longPressCount: ");
  Serial.println(eb.longPressCount());
  if(eb.isPressed()){
    Serial.print("button1 longPressCount: ");
  }
}

void onButton_SPOT_1_PressLong(EventButton& eb) {
  if(eb.longPressCount() >= Durata_BT_Spot){
    Stare_BT_Spot_1 = !Stare_BT_Spot_1;
  }
}

void onButton_SPOT_2_PressLong(EventButton& eb) {
  if(eb.longPressCount() >= Durata_BT_Spot){
    Stare_BT_Spot_2 = !Stare_BT_Spot_2;
  }
}

void onButton_SPOT_3_PressLong(EventButton& eb) {
  if(eb.longPressCount() >= Durata_BT_Spot){
    Stare_BT_Spot_3 = !Stare_BT_Spot_3;
  }
}

void onButton_FUNC_PressLong(EventButton& eb) {
  if(eb.longPressCount() >= 5){
    DEBUG = !DEBUG;
  }
}

void onButton_ALLCUVA_PressLong(EventButton& eb) {
  if(eb.longPressCount() >= 2){
    AllCuvaData = !AllCuvaData;
    if(AllCuvaData){
      MessageToDisplay = "Cuve arun";
    }else{
      MessageToDisplay = "Cuve ret";
    }
  }
}



void setup() {
  ////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////
  Serial.begin(9600);
  
  //setari si initializari antena
  radio.begin();

  //pt testant in casa, sau RF24_PA_MAX pentru afara distante lungi   RF24_PA_LOW
  radio.setPALevel(RF24_PA_MAX); 

  radio.openWritingPipe(node_B_address); // trimitem la B
  radio.openReadingPipe(1, node_A_address); // primim la A


  //pornim antena
  radio.stopListening();  

  ////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////

  //setari pt display
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C); // Address 0x3C for 128x32
  display.display();
  delay(1000);
  // curatare buffer si text settings
  display.clearDisplay();
  display.display();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  SPOT_1.setClickHandler(onButton_SPOT_1_Press);
  SPOT_1.setLongPressHandler(onButton_SPOT_1_PressLong, true);
  SPOT_2.setLongPressHandler(onButton_SPOT_2_PressLong, true);
  SPOT_3.setLongPressHandler(onButton_SPOT_3_PressLong, true);
  ALLCUVA.setLongPressHandler(onButton_ALLCUVA_PressLong, true);
  FUNC.setLongPressHandler(onButton_FUNC_PressLong, true);

  pinMode(BT_CUVA_1, INPUT_PULLUP);
  pinMode(BT_CUVA_2, INPUT_PULLUP);



  Serial.println(F("Asta e telecomanda"));
}

void loop() {
  ////////////////////////////////////////////////////////
  ////////////////////Non stop send///////////////////////
  
  Stare_Cuva_1 = digitalRead(BT_CUVA_1);
  Stare_Cuva_2 = digitalRead(BT_CUVA_2);

  if(AllCuvaData){
    Stare_Cuva_1 = 0;
    Stare_Cuva_2 = 0;
  }

  DataToSend[1][0] = 0;
  DataToSend[1][1] = !Stare_Cuva_1;
  DataToSend[1][2] = !Stare_Cuva_2;

  DataToSend[0][0] = 1;
  DataToSend[0][1] = analogRead(X_PIN);
  DataToSend[0][2] = analogRead(Y_PIN);

  

  if(DEBUG){
    DSPMain_DEBUG();
  }else{
    DSPMain();
  }
  



  ////////////////////////////////////////////////////////
  ///////////////aici trimitem mereu//////////////////////
  
  radio.stopListening(); 
  radio.write(&DataToSend, sizeof(DataToSend));
  delay(20);

  // TODO //
  //radio.startListening();
  //if ( radio.available()) {
  //  while (radio.available()) {
  //    radio.read( &DataReceived, sizeof(DataReceived)); 
  //  }
  //}

  ////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////

  UpdateButtons();
}

void DSPMain(){
  display.clearDisplay();
  display.drawRect(0, 0, 128,32, WHITE);

  display.drawFastVLine(96, 1, 31, WHITE);
  display.drawFastHLine(96, 11, 31, WHITE);
  display.drawFastHLine(1, 21, 127, WHITE);
  display.drawFastVLine(104, 1, 31, WHITE);

  if(loadingBar > 0){
    display.fillRect(1, 22, loadingBar, 9, WHITE);
    loadingBar += 1;
    if(loadingBar > 95){
      loadingBar = 1;
    }
  }
  

  SendText("Stare: ", 3, 3, 1, false);
  if (MessageToDisplay != "0"){
    SendText(MessageToDisplay, 38, 3, 1, false);
  }else{
    SendText("Pornita", 38, 3, 1, false);
  }

  SendText("1", 98, 3, 1, false);
  SendText("2", 98, 13, 1, false);
  SendText("3", 98, 23, 1, false);

  if(Stare_BT_Spot_1){
    display.fillRect(111, 3, 10, 6, WHITE);
  }
  if(Stare_BT_Spot_2){
    display.fillRect(111, 14, 10, 6, WHITE);
  }
  if(Stare_BT_Spot_3){
    display.fillRect(111, 24, 10, 6, WHITE);
  }
  


  display.display();
}

void DSPMain_DEBUG(){
  display.clearDisplay();
  display.drawRect(0, 0, 128,32, WHITE);

  display.drawFastVLine(96, 1, 31, WHITE);
  display.drawFastHLine(96, 11, 31, WHITE);
  display.drawFastHLine(1, 21, 127, WHITE);
  SendText("DEBUG ON", 3, 23, 1, false);
  display.drawFastVLine(104, 1, 31, WHITE);


  SendText("Acc: " + String(map(DataToSend[0][1], 299, 540, 900, 2100)), 3, 3, 1, false);
  SendText("Dir: " + String(map(DataToSend[0][2], 135, 402, 0, 180)), 3, 12, 1, false);
  SendText("1", 98, 3, 1, false);
  SendText("2", 98, 13, 1, false);
  SendText("3", 98, 23, 1, false);

  if(Stare_BT_Spot_1){
    display.fillRect(111, 3, 10, 6, WHITE);
  }
  if(Stare_BT_Spot_2){
    display.fillRect(111, 14, 10, 6, WHITE);
  }
  if(Stare_BT_Spot_3){
    display.fillRect(111, 24, 10, 6, WHITE);
  }
  display.display();
}

/*
 * text is the text string to be printed
 * x is the integer x position of text
 * y is the integer y position of text
 * z is the text size, 1, 2, 3 etc
 * d is either "true" or "false". wait or send to display
 */
void SendText(String text, int x, int y,int size, boolean d) {

  display.setTextSize(size);
  display.setTextColor(WHITE);
  display.setCursor(x,y);
  display.println(text);
  if(d){
    display.display();
  }
}

void UpdateButtons(){
  SPOT_1.update();
  SPOT_2.update();
  SPOT_3.update();
  FUNC.update();
  ALLCUVA.update();
}


