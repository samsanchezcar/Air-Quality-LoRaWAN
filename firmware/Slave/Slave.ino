#include <SPI.h>
#include <LoRa.h>
#include "DHT.h"

//---------------------------------------- Defines the DHT11 Pin and the DHT type.
#define DHTPIN      15
#define DHTTYPE     DHT11
DHT dht(DHTPIN, DHTTYPE);
//---------------------------------------- 

//---------------------------------------- Defines the MQ-135 Pin.
#define MQ135_PIN   34
//---------------------------------------- 

//---------------------------------------- LoRa Pin / GPIO configuration.
#define ss 5
#define dio0 2
//---------------------------------------- 

// Initializes the addresses
byte LocalAddress = 0x02;       // Slave Address
byte Destination_Master = 0x01; // Master Address

//---------------------------------------- Variables to store sensor data
int humidity = 0;
float temperature = 0.0;
int mq135_value = 0;
//---------------------------------------- 

// Timer for reading sensors
unsigned long previousMillis_UpdateSensors = 0;
const long interval_UpdateSensors = 2000;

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

  Serial.println("📨 Request received from Master: " + Incoming);

  // If the Master requests data, send sensor readings
  if (Incoming == "GET_DATA") {
    humidity = dht.readHumidity();
    temperature = dht.readTemperature();
    mq135_value = analogRead(MQ135_PIN);

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("⚠️ Failed to read from DHT sensor!");
      humidity = 0;
      temperature = 0.0;
    }

    String response = "T:" + String(temperature) + "C, H:" + String(humidity) + "%, MQ135:" + String(mq135_value);
    Serial.println("📤 Sending data to Master: " + response);
    sendMessage(response, Destination_Master);
  }
}
//________________________________________________________________________________ 

//________________________________________________________________________________ VOID SETUP
void setup() {
  Serial.begin(115200);
  dht.begin();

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
  unsigned long currentMillis_UpdateSensors = millis();
  
  if (currentMillis_UpdateSensors - previousMillis_UpdateSensors >= interval_UpdateSensors) {
    previousMillis_UpdateSensors = currentMillis_UpdateSensors;

    humidity = dht.readHumidity();
    temperature = dht.readTemperature();
    mq135_value = analogRead(MQ135_PIN);

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("⚠️ Failed to read from DHT sensor!");
      humidity = 0;
      temperature = 0.0;
    }
  }

  onReceive(LoRa.parsePacket());
}
//________________________________________________________________________________ 
  