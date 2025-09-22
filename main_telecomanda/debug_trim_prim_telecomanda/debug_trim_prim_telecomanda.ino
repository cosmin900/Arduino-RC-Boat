#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// Define the radio
RF24 radio(9, 10); // CE, CSN pins for Arduino Uno

// Define the addresses for communication
const byte address[6] = "00001";

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();
}
void loop() {
  if (radio.available()) {
    char receivedMessage[32] = {0};
    radio.read(&receivedMessage, sizeof(receivedMessage));
    Serial.print("Received from remote: ");
    Serial.println(receivedMessage);
    
    // Responding back to the remote
    radio.stopListening();
    delay(20);
    const char text[] = "Hello from Boat";
    bool success = radio.write(&text, sizeof(text));

    if (success) {
      Serial.println("Message sent successfully.");
    } else {
      Serial.println("Failed to send message.");
    }
    
    radio.startListening();
  }
}