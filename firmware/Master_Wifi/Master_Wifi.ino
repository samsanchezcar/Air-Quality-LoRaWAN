#include <WiFi.h>

// Configuración de la red WiFi
const char* ssid = "Familia_Cardenas";
const char* password = "1020823312Antonia_";

// IP del Slave (ajustar con la IP real)
const char* slave_ip = "192.168.1.11";
const uint16_t slave_port = 80;

WiFiClient client;

// Dirección del Master y Slave (simulación de LoRa)
byte LocalAddress = 0x01;
byte Destination_Slave = 0x02;

// Número de intentos para conectar al Slave antes de declarar fallo
const int max_attempts = 3;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  Serial.print("Conectando a ");
  Serial.print(ssid);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado.");
  Serial.print("Dirección IP del Master: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  Serial.println("📡 Enviando solicitud al Slave...");

  bool connected = false;
  for (int attempt = 1; attempt <= max_attempts; attempt++) {
    Serial.print("🔄 Intento ");
    Serial.print(attempt);
    Serial.println(" de conexión al Slave...");

    if (client.connect(slave_ip, slave_port)) {
      connected = true;
      break;
    }
    delay(500);  // Espera entre intentos
  }

  if (!connected) {
    Serial.println("❌ No se pudo conectar al Slave tras varios intentos.");
    return;
  }

  // Formato LoRa
  String message = "";
  message += (char)Destination_Slave;
  message += (char)LocalAddress;
  message += (char)strlen("GET_DATA");
  message += "GET_DATA";

  client.println(message);
  Serial.println("📤 Mensaje enviado al Slave");

  String response = "";
  unsigned long start_time = millis();
  
  // Espera hasta recibir la respuesta o hasta que pasen 2 segundos
  while (millis() - start_time < 2000) {
    if (client.available()) {
      response += char(client.read());
    }
  }

  if (response.length() > 0) {
    Serial.println("📩 Respuesta del Slave:");
    Serial.println(response);
  } else {
    Serial.println("⚠️ No se recibió respuesta del Slave.");
  }

  client.stop();
  delay(2000); // Intervalo entre solicitudes
}
