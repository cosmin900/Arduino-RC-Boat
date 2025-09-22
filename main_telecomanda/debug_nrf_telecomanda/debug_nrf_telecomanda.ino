#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// Define the radio with CE and CSN pins (adjust according to your board)
RF24 radio(9, 10); // CE, CSN pins

void setup() {
  Serial.begin(9600);
  Serial.println("NRF24L01 Connection Test");

  // Initialize the NRF24L01 module
  if (radio.begin()) {
    Serial.println("NRF24L01 module initialized successfully");
  } else {
    Serial.println("NRF24L01 module failed to initialize");
    while (1); // Halt the program
  }

  // Print NRF24L01 details to check connection and configuration
  radio.printDetails();

  // Check if the module is properly connected by testing if it's responding to commands
  if (radio.isChipConnected()) {
    Serial.println("NRF24L01 module is connected and working");
  } else {
    Serial.println("NRF24L01 module is not connected or faulty");
  }
}

void loop() {
  // Nothing to do in loop, the setup already checks everything
}
