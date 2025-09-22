#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// Define the radio
RF24 radio(7, 8); // CE, CSN pins for Arduino Mega

// Define the addresses for communication
const byte address[6] = "00001";

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MIN);
  radio.startListening();
}


void loop() {
  const char text[] = "Hello from Remote";
  radio.write(&text, sizeof(text));
  Serial.println("Message sent to boat");

  // Listening for the response from the boat
  radio.startListening();
  //delay(1000);
  
  if (radio.available()) {
    char receivedMessage[32] = {0};
    radio.read(&receivedMessage, sizeof(receivedMessage));
    Serial.print("Received from boat: ");
    Serial.println(receivedMessage);
  }
  
  radio.stopListening();
  delay(20); // Wait before sending the next message
}

