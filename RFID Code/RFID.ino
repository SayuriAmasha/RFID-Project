#define LightPin A0  // Define the pin for the light
int lightState = LOW; // Initialize the light state as OFF

#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 53
#define RST_PIN 5
MFRC522 mfrc522(SS_PIN, RST_PIN);   // Create MFRC522 instance.

void setup() {
  pinMode(LightPin, OUTPUT); // Set the light pin as an output
  Serial.begin(9600);        // Initiate serial communication
  SPI.begin();               // Initiate SPI bus
  mfrc522.PCD_Init();        // Initiate MFRC522
  Serial.println("Approximate your card to the reader...");
  Serial.println();
}

void loop() {
  // Look for new cards
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }
  // Select one of the cards
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }
  // Show UID on serial monitor
  Serial.print("UID tag :");
  String content = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  Serial.println();
  Serial.print("Message : ");
  content.toUpperCase();

  // Replace "B4 C4 48 27" with the UID of your authorized card
  if (content.substring(1) == "B4 C4 48 27") {
    Serial.println("Authorized card detected");
    Serial.println();
    
    // Toggle light state
    lightState = !lightState;          // Flip the light state
    digitalWrite(LightPin, lightState); // Update the light's state
    Serial.println(lightState);
    delay(250);                        // Debounce delay
  } else {
    Serial.println("Access denied");
    delay(50000); // Delay before the next scan
  }
}

