#include <SPI.h>
#include <LoRa.h>

//---------------------------------------- LoRa Pin / GPIO configuration.
#define ss 5
#define dio0 2
//---------------------------------------- 

// Initializes the addresses
byte LocalAddress = 0x02;       // Slave Address
byte Destination_Master = 0x01; // Master Address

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

  Serial.println("📨 Received from Master: " + Incoming);

  if (Incoming == "PING") {
    Serial.println("📤 Sending 'ACK' to Master...");
    sendMessage("ACK", Destination_Master);
  }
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
  onReceive(LoRa.parsePacket());
}
//________________________________________________________________________________ 
