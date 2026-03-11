# 📂 firmware

Este directorio contiene los 4 pares de firmwares del proyecto, organizados por variante de comunicación.

| Carpeta | Rol | Protocolo |
|:--------|:----|:----------|
| `Master/` | Maestro — solicita `GET_DATA` cada 2 s | LoRa Ra-02 punto a punto |
| `Master_Ping/` | Maestro — envía `PING`, espera `ACK` | LoRa Ra-02 diagnóstico |
| `Master_Wifi/` | Maestro — solicita datos por socket TCP | WiFi 2.4 GHz |
| `Master_LoRa_Multi/` | Maestro — maneja 2 esclavos alternos | LoRa Ra-02 multi-nodo |
| `Slave/` | Esclavo — DHT11 + MQ-135, responde a `GET_DATA` | LoRa Ra-02 punto a punto |
| `Slave_Ping/` | Esclavo — responde `ACK` a cada `PING` | LoRa Ra-02 diagnóstico |
| `Slave_Wifi/` | Esclavo — servidor TCP que sirve datos de sensores | WiFi 2.4 GHz |
| `Slave_LoRa_Multi/` | Esclavo — DHT11 + LEDs, 1 de 2 nodos posibles | LoRa Ra-02 multi-nodo |

## Notas de uso

- Todos los sketches se abren directamente en **Arduino IDE** (≥ 1.8) o **Arduino IDE 2**.
- La placa a seleccionar es **ESP32 Dev Module** (paquete Espressif ESP32).
- Baudrate del Monitor Serial: **115200**.
- Para la variante WiFi, editar `ssid`, `password` y `slave_ip` antes de compilar.
- Para la variante Multi-Slave, descomentar el bloque correspondiente a `Slave 2` si el dispositivo es el segundo nodo.
