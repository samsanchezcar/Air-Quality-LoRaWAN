#include <SPI.h>
#include <LoRa.h>

//---------------------------------------- LoRa Pin / GPIO configuration.
#define ss 5
#define dio0 2
//---------------------------------------- 

// Addresses for LoRa communication
byte LocalAddress = 0x01;       // Master Address
byte Destination_Slave = 0x02;  // Slave Address

// Timer for sending messages
unsigned long previousMillis_SendMSG = 0;
const long interval_SendMSG = 2000;

//________________________________________________________________________________ Subroutines for sending data (LoRa)
void sendMessage(String Outgoing, byte Destination) {
  LoRa.beginPacket();
  LoRa.write(Destination);
  LoRa.write(LocalAddress);
  LoRa.write(Outgoing.length());
  LoRa.print(Outgoing);
  LoRa.endPacket();
}
//________________________________________________________________________________ 

//________________________________________________________________________________ Subroutines for receiving data (LoRa)
void onReceive(int packetSize) {
  if (packetSize == 0) return;

  int recipient = LoRa.read();
  byte sender = LoRa.read();
  byte incomingLength = LoRa.read();
  String Incoming = "";

  while (LoRa.available()) {
    Incoming += (char)LoRa.read();
  }

  if (incomingLength != Incoming.length()) {
    Serial.println("Error: message length does not match length");
    return;
  }

  if (recipient != LocalAddress) {
    Serial.println("This message is not for me.");
    return;
  }

  Serial.println("📩 Data received from Slave:");
  Serial.println(Incoming);
}
//________________________________________________________________________________ 

//________________________________________________________________________________ VOID SETUP
void setup() {
  Serial.begin(115200);
  
  LoRa.setPins(ss, dio0);
  Serial.println("Starting LoRa...");

  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa init failed. Restarting...");
    delay(2000);
    ESP.restart();
  }

  Serial.println("LoRa init succeeded.");
}
//________________________________________________________________________________ 

//________________________________________________________________________________ VOID LOOP
void loop() {
  unsigned long currentMillis_SendMSG = millis();
  
  if (currentMillis_SendMSG - previousMillis_SendMSG >= interval_SendMSG) {
    previousMillis_SendMSG = currentMillis_SendMSG;

    Serial.println("📡 Requesting data from Slave...");
    sendMessage("GET_DATA", Destination_Slave);
  }

  onReceive(LoRa.parsePacket());
}
//________________________________________________________________________________ 
