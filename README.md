<div align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=gradient&height=180&section=header&text=Air%20Quality%20LoRaWAN&fontSize=36&desc=ESP32%20%E2%80%A2%20LoRa%20Ra-02%20%E2%80%A2%20DHT11%20%E2%80%A2%20MQ-135%20%E2%80%A2%20WiFi&descSize=16&animation=fadeIn" width="100%" />
</div>

---

# 📡 Air Quality LoRaWAN — ESP32 · LoRa Ra-02 · DHT11 · MQ-135 · WiFi

<div align="center">

![ESP32](https://img.shields.io/badge/Hardware-ESP32-red?style=for-the-badge)
![LoRa](https://img.shields.io/badge/LoRa-Ra--02%20433MHz-0a66c2?style=for-the-badge)
![DHT11](https://img.shields.io/badge/Sensor-DHT11-orange?style=for-the-badge)
![MQ-135](https://img.shields.io/badge/Sensor-MQ--135-yellow?style=for-the-badge)
![WiFi](https://img.shields.io/badge/Fallback-WiFi%20TCP-green?style=for-the-badge)
![Arduino](https://img.shields.io/badge/Framework-Arduino%20IDE-5c7cfa?style=for-the-badge)

**Sistema de monitoreo de calidad del aire con comunicación inalámbrica de largo alcance usando LoRa Ra-02 y ESP32. Arquitectura Maestro–Esclavo con sensores de temperatura, humedad y gases. Incluye variante de respaldo por WiFi TCP.**

[📖 Descripción](#-descripción) • [🏗️ Arquitectura](#️-arquitectura-del-sistema) • [⚡ Firmware](#-firmware) • [🔌 Conexiones](#-conexiones-de-hardware) • [📁 Estructura](#-estructura-del-repositorio) • [📦 Dependencias](#-dependencias)

</div>

---

## 📖 Descripción

Este proyecto implementa un sistema de **monitoreo de calidad del aire** basado en la arquitectura **Maestro–Esclavo** sobre comunicación **LoRa 433 MHz** usando módulos Ra-02 y microcontroladores ESP32.

El Esclavo adquiere datos ambientales cada 2 segundos mediante:

- **DHT11** → temperatura y humedad relativa
- **MQ-135** → calidad del aire / concentración de gases

El Maestro solicita estos datos periódicamente con el comando `GET_DATA` y los imprime por Serial. Como alternativa al radio LoRa, el proyecto incluye versiones **WiFi TCP** que replican el mismo protocolo de mensajes sobre una red local.

### Características principales

- ✅ Comunicación bidireccional punto a punto Maestro ↔ Esclavo por LoRa
- ✅ Protocolo de mensajes con dirección de destino, remitente y longitud
- ✅ Verificación de integridad del paquete (longitud declarada vs. real)
- ✅ Lectura periódica de DHT11 y MQ-135 sin bloqueo (`millis`)
- ✅ Variante **Ping–ACK** para validación del enlace de radio
- ✅ Variante **WiFi TCP** como respaldo cuando LoRa no está disponible
- ✅ Variante **Multi-Slave** para manejar hasta 2 esclavos alternos
- ✅ Manejo de errores: sensor NaN, fallo de LoRa init, reintentos de conexión

---

## 🖼️ Resultados del Sistema

<div align="center">

| Recurso | Descripción | Vista |
|:-------:|:------------|:-----:|
| **Live PC** | Monitoreo en tiempo real desde el Serial del Maestro | <img src="./assets/img/Live_PC.png" alt="Live PC" width="260"/> |
| **Resultados A** | Captura de datos recibidos en el terminal | <img src="./assets/img/ResultsA.png" alt="Results A" width="260"/> |
| **Resultados B** | Segunda sesión de captura de datos | <img src="./assets/img/ResultsB.png" alt="Results B" width="260"/> |
| **Ping Test** | Validación del enlace de radio con Ping–ACK | <img src="./assets/img/PING.png" alt="PING" width="260"/> |
| **1 Hora** | Registro continuo de datos durante 1 hora | <img src="./assets/img/Results_1H.png" alt="1H Results" width="260"/> |
| **1H PC** | Visualización del log de 1 hora en PC | <img src="./assets/img/1H_PC.png" alt="1H PC" width="260"/> |

</div>

---

## 🏗️ Arquitectura del Sistema

```mermaid
flowchart LR
    A[Maestro ESP32<br/>LoRa Ra-02<br/>0x01] -- GET_DATA --> B[Esclavo ESP32<br/>LoRa Ra-02<br/>0x02]
    B -- T, H, MQ135 --> A
    A --> C[Serial Monitor<br/>PC]
    B --- D[DHT11<br/>GPIO 15]
    B --- E[MQ-135<br/>GPIO 34]
```

### Protocolo de paquete LoRa

Cada paquete contiene un encabezado de 3 bytes seguido del payload:

```
[ Destination (1B) ][ Sender (1B) ][ Length (1B) ][ Payload (N bytes) ]
```

| Campo | Maestro → Esclavo | Esclavo → Maestro |
|:------|:------------------|:------------------|
| Destination | `0x02` | `0x01` |
| Sender | `0x01` | `0x02` |
| Payload | `"GET_DATA"` | `"T:XX.XC, H:XX%, MQ135:XXXX"` |

### Variantes implementadas

```mermaid
flowchart TD
    A[Proyecto Air Quality LoRaWAN] --> B[LoRa punto a punto<br/>Master / Slave]
    A --> C[Ping – ACK<br/>Master_Ping / Slave_Ping]
    A --> D[WiFi TCP<br/>Master_Wifi / Slave_Wifi]
    A --> E[Multi-Slave LoRa<br/>Master_LoRa_Multi / Slave_LoRa_Multi]
```

---

## ⚡ Firmware

El proyecto contiene **4 pares de firmwares** según la modalidad de comunicación:

### 1) `Master` / `Slave` — LoRa punto a punto (producción)

La implementación principal. El Maestro envía `GET_DATA` al Esclavo cada **2 segundos**. El Esclavo responde con temperatura, humedad y lectura del MQ-135.

**Flujo del Maestro:**
1. Espera el intervalo de 2 s con `millis`.
2. Llama a `sendMessage("GET_DATA", 0x02)`.
3. Llama a `onReceive()` para capturar la respuesta.
4. Imprime los datos recibidos por Serial.

**Flujo del Esclavo:**
1. Actualiza sensores cada 2 s en background.
2. Al recibir `GET_DATA`, lee DHT11 y MQ-135.
3. Construye el string de respuesta y lo envía al Maestro.

---

### 2) `Master_Ping` / `Slave_Ping` — Validación del enlace

Versión simplificada para verificar que el enlace de radio funciona:

- Maestro envía `"PING"` cada 2 s.
- Esclavo responde `"ACK"` inmediatamente.
- Útil para medir RSSI y diagnosticar problemas físicos de RF antes de desplegar el sistema completo.

---

### 3) `Master_Wifi` / `Slave_Wifi` — Respaldo por WiFi TCP

Misma arquitectura de mensajes, pero sobre una **red WiFi local** mediante socket TCP en el puerto **80**.

> ⚠️ Antes de flashear, actualizar `ssid`, `password` y `slave_ip` en ambos archivos.

- El Esclavo actúa como servidor TCP (`WiFiServer`).
- El Maestro realiza hasta **3 intentos de conexión** antes de reportar error.
- El encabezado del paquete mantiene el formato LoRa para intercambiabilidad.

---

### 4) `Master_LoRa_Multi` / `Slave_LoRa_Multi` — Multi-Slave

Versión extendida con soporte para **2 esclavos simultáneos**:

- Maestro alterna mensajes `"SDS1"` y `"SDS2"` cada 1 s a `0x02` y `0x03`.
- Cada Esclavo responde con ID (`SL1` o `SL2`), temperatura, humedad y estado de dos LEDs.
- Incluye control de LEDs remotos desde el Maestro.

---

## 🔌 Conexiones de Hardware

### ESP32 ↔ LoRa Ra-02

| LoRa Ra-02 | ESP32 |
|:-----------|:------|
| NSS / CS | GPIO 5 |
| DIO0 | GPIO 2 |
| RST *(solo Multi)* | GPIO 14 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| SCK | GPIO 18 |
| 3.3V | 3.3V |
| GND | GND |

> ⚠️ El módulo Ra-02 puede requerir **fuente de alimentación externa de 3.3 V** si la regulación del ESP32 no es suficiente y se obtiene `"LoRa init failed"`.

### ESP32 (Esclavo) ↔ Sensores

| Sensor | Pin | GPIO ESP32 |
|:-------|:----|:-----------|
| DHT11 | DATA | GPIO 15 |
| MQ-135 | AOUT | GPIO 34 (ADC) |

---

## 📁 Estructura del Repositorio

```text
Air-Quality-LoRaWAN/
├── README.md
├── assets/
│   └── img/
│       ├── Live_PC.png
│       ├── ResultsA.png
│       ├── ResultsB.png
│       ├── PING.png
│       ├── Results_1H.png
│       └── 1H_PC.png
├── docs/
│   └── Air_Quality_LoRaWAN.pdf
└── firmware/
    ├── Master/
    │   └── Master.ino               ← LoRa p2p · solicita GET_DATA
    ├── Master_Ping/
    │   └── Master_Ping.ino          ← LoRa · envía PING y espera ACK
    ├── Master_Wifi/
    │   └── Master_Wifi.ino          ← WiFi TCP · solicita GET_DATA por socket
    ├── Master_LoRa_Multi/
    │   └── Master_LoRa_Multi.ino    ← LoRa · maneja 2 esclavos alternos
    ├── Slave/
    │   └── Slave.ino                ← LoRa p2p · DHT11 + MQ-135
    ├── Slave_Ping/
    │   └── Slave_Ping.ino           ← LoRa · responde ACK a PING
    ├── Slave_Wifi/
    │   └── Slave_Wifi.ino           ← WiFi TCP · servidor HTTP simple
    └── Slave_LoRa_Multi/
        └── Slave_LoRa_Multi.ino     ← LoRa · DHT11 + LEDs, 1 de 2 esclavos
```

---

## 📦 Dependencias

Instalar desde el **Gestor de Bibliotecas** de Arduino IDE:

| Biblioteca | Autor | Uso |
|:-----------|:------|:----|
| `LoRa` | sandeepmistry | Driver LoRa Ra-02 vía SPI |
| `DHT sensor library` | Adafruit | Lectura del sensor DHT11 |
| `Adafruit Unified Sensor` | Adafruit | Dependencia de DHT |
| `WiFi` | Espressif (built-in) | Conectividad WiFi para variante TCP |

---

## 🚀 Inicio Rápido

### Variante LoRa (recomendada)

1. Cablear el Maestro y el Esclavo según la tabla de [conexiones](#-conexiones-de-hardware).
2. Abrir `firmware/Slave/Slave.ino` en Arduino IDE y flashear el ESP32 Esclavo.
3. Abrir `firmware/Master/Master.ino` y flashear el ESP32 Maestro.
4. Abrir el **Monitor Serial** a **115200 baud** en el Maestro.
5. Cada 2 s se imprimirá: `📩 Data received from Slave: T:XX.XC, H:XX%, MQ135:XXXX`.

### Variante WiFi

1. Editar en `Master_Wifi.ino` y `Slave_Wifi.ino`: `ssid`, `password` y `slave_ip`.
2. Flashear primero el Esclavo y anotar su IP del Serial (`Dirección IP del Slave:`).
3. Actualizar `slave_ip` en `Master_Wifi.ino` y flashear el Maestro.

### Validación del enlace (Ping)

1. Flashear `Slave_Ping.ino` y `Master_Ping.ino`.
2. Observar en el Maestro: `📡 Sending 'PING' to Slave...` seguido de `📩 Received from Slave: ACK`.

---

## 📄 Documentación

El archivo [`docs/Air_Quality_LoRaWAN.pdf`](./docs/Air_Quality_LoRaWAN.pdf) contiene el informe técnico completo del proyecto con esquemáticos, análisis de resultados y conclusiones.

---

## 📄 Licencia

Este repositorio se distribuye bajo licencia académica y de uso educativo no comercial.

---

<div align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=gradient&height=100&section=footer&text=Air%20Quality%20LoRaWAN&fontSize=18&animation=fadeIn" width="100%" />

  **Proyecto de IoT · LoRa · Monitoreo ambiental · ESP32 · Arduino**
</div>
