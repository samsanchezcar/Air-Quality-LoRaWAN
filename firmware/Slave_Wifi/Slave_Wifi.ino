#include <WiFi.h>
#include "DHT.h"

// Configuración de la red WiFi
const char* ssid = "Familia_Cardenas";
const char* password = "1020823312Antonia_";

// Configuración del servidor TCP
WiFiServer server(80);

// Dirección del Master y Slave (simulación de LoRa)
byte LocalAddress = 0x02;
byte Destination_Master = 0x01;

// Definición del DHT11
#define DHTPIN 15
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Definición del MQ-135
#define MQ135_PIN 34

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  WiFi.begin(ssid, password);
  
  Serial.print("Conectando a ");
  Serial.print(ssid);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado.");
  Serial.print("Dirección IP del Slave: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (!client || !client.connected()) {
    return;
  }

  Serial.println("📨 Conexión recibida del Master.");

  String request = "";
  while (client.available()) {
    request += char(client.read());
  }

  if (request.length() < 3) {
    client.stop();
    return;
  }

  // Extrae los valores simulando el formato LoRa
  byte recipient = request[0];
  byte sender = request[1];
  byte length = request[2];
  String message = request.substring(3, 3 + length);

  Serial.println("📩 Mensaje recibido:");
  Serial.print("Destino: 0x"); Serial.println(recipient, HEX);
  Serial.print("Remitente: 0x"); Serial.println(sender, HEX);
  Serial.print("Mensaje: "); Serial.println(message);

  if (recipient != LocalAddress) {
    Serial.println("❌ Mensaje no destinado a este Slave.");
    client.stop();
    return;
  }

  if (message == "GET_DATA") {
    int humidity = dht.readHumidity();
    float temperature = dht.readTemperature();
    int mq135_value = analogRead(MQ135_PIN);

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("⚠️ Error al leer DHT11!");
      humidity = 0;
      temperature = 0.0;
    }

    // Respuesta en formato LoRa
    String response = "";
    response += (char)(String("T:" + String(temperature) + "C, H:" + String(humidity) + "%, MQ135:" + String(mq135_value)).length());
    response += "T:" + String(temperature) + "C, H:" + String(humidity) + "%, MQ135:" + String(mq135_value);

    Serial.println("📤 Enviando datos al Master: " + response);
    client.println(response);
  }

  client.stop();
}
