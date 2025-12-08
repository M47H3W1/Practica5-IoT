# Ejemplos Adicionales y Extensiones

Este documento describe posibles extensiones y mejoras que puedes implementar sobre los ejemplos básicos.

## 🎯 Ejemplos Avanzados

### 1. Integración con Sensores Reales

#### DHT22 (Temperatura y Humedad)
Modifica `Gateway_Communication/Node/Node.ino` para leer datos reales:

```cpp
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // ... código existente ...
  dht.begin();
}

void loop() {
  // Leer sensor real
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Error leyendo DHT22!");
    return;
  }
  
  // ... resto del código ...
}
```

#### BMP280 (Presión Atmosférica)
```cpp
#include <Adafruit_BMP280.h>

Adafruit_BMP280 bmp;

void setup() {
  if (!bmp.begin(0x76)) {
    Serial.println("Error iniciando BMP280!");
    while (1);
  }
}

void loop() {
  float pressure = bmp.readPressure() / 100.0F; // hPa
  float altitude = bmp.readAltitude(1013.25);   // metros
  
  // Incluir en el mensaje
}
```

### 2. Modo de Bajo Consumo

Para nodos alimentados por batería:

```cpp
#include <ArduinoLowPower.h>

void loop() {
  // Enviar datos
  sendLoRaData();
  
  // Dormir por 10 minutos (600000 ms)
  LowPower.sleep(600000);
}
```

### 3. Almacenamiento Local con SD

```cpp
#include <SD.h>

File dataFile;

void logData(String data) {
  dataFile = SD.open("datalog.txt", FILE_WRITE);
  if (dataFile) {
    dataFile.println(data);
    dataFile.close();
  }
}
```

### 4. Comunicación Bidireccional Completa

Implementar comandos desde el gateway a los nodos:

**Gateway envía:**
```cpp
if (Serial.available()) {
  String command = Serial.readStringUntil('\n');
  
  // Enviar comando a nodo específico
  LoRa.beginPacket();
  LoRa.print("CMD:" + command);
  LoRa.endPacket();
}
```

**Nodo recibe y procesa:**
```cpp
if (received.startsWith("CMD:")) {
  String command = received.substring(4);
  processCommand(command);
}
```

### 5. GPS para Geolocalización

```cpp
#include <TinyGPS++.h>
#include <SoftwareSerial.h>

TinyGPSPlus gps;
SoftwareSerial gpsSerial(13, 14); // RX, TX

void loop() {
  if (gps.location.isValid()) {
    float lat = gps.location.lat();
    float lng = gps.location.lng();
    
    // Incluir coordenadas en el mensaje
    String message = String(NODE_ID) + "," + 
                     String(lat, 6) + "," + 
                     String(lng, 6);
  }
}
```

### 6. Encriptación de Mensajes

```cpp
#include "AES.h"

AES aes;
byte key[] = {0x00, 0x01, 0x02, ... }; // 16 bytes

void sendEncrypted(String message) {
  byte encrypted[16];
  aes.do_aes_encrypt((byte*)message.c_str(), 16, encrypted, key, 128);
  
  LoRa.beginPacket();
  LoRa.write(encrypted, 16);
  LoRa.endPacket();
}
```

### 7. Display OLED para Feedback Visual

```cpp
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
}

void updateDisplay(String message) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(message);
  display.display();
}
```

### 8. Botón para Envío Manual

```cpp
#define BUTTON_PIN 5
bool lastButtonState = HIGH;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);
  
  if (buttonState == LOW && lastButtonState == HIGH) {
    // Botón presionado - enviar mensaje inmediatamente
    sendLoRaData();
    delay(50); // Debounce
  }
  
  lastButtonState = buttonState;
}
```

## 🌐 Integración con Servicios Cloud

### 1. ThingSpeak
```cpp
// En el gateway, envía datos a ThingSpeak vía WiFi o Ethernet
#include <WiFi.h>
#include <ThingSpeak.h>

WiFiClient client;
unsigned long channelID = YOUR_CHANNEL_ID;
const char* apiKey = "YOUR_API_KEY";

void sendToThingSpeak(float temp, float hum) {
  ThingSpeak.setField(1, temp);
  ThingSpeak.setField(2, hum);
  ThingSpeak.writeFields(channelID, apiKey);
}
```

### 2. MQTT Broker
```cpp
#include <PubSubClient.h>
#include <WiFi.h>

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

void publishData(String topic, String payload) {
  mqtt.publish(topic.c_str(), payload.c_str());
}
```

### 3. HTTP POST a API REST
```cpp
#include <WiFi.h>
#include <HTTPClient.h>

void sendToAPI(String data) {
  HTTPClient http;
  http.begin("http://your-api.com/data");
  http.addHeader("Content-Type", "application/json");
  
  String jsonPayload = "{\"data\":\"" + data + "\"}";
  int httpCode = http.POST(jsonPayload);
  
  http.end();
}
```

## 📊 Procesamiento de Datos

### 1. Promedio Móvil
```cpp
#define SAMPLES 10
float tempSamples[SAMPLES];
int sampleIndex = 0;

float getAverageTemp() {
  float sum = 0;
  for (int i = 0; i < SAMPLES; i++) {
    sum += tempSamples[i];
  }
  return sum / SAMPLES;
}

void addSample(float temp) {
  tempSamples[sampleIndex] = temp;
  sampleIndex = (sampleIndex + 1) % SAMPLES;
}
```

### 2. Detección de Anomalías
```cpp
float threshold = 30.0;

void checkTemperature(float temp) {
  if (temp > threshold) {
    // Enviar alerta urgente
    sendAlert("ALTA TEMPERATURA: " + String(temp));
  }
}
```

### 3. Compresión de Datos
```cpp
// Enviar solo cambios significativos
float lastTemp = 0;
float threshold = 0.5;

void sendIfChanged(float newTemp) {
  float diff = newTemp - lastTemp;
  if (diff > threshold || diff < -threshold) {
    sendData(newTemp);
    lastTemp = newTemp;
  }
}
```

## 🔒 Seguridad

### 1. Autenticación de Nodos
```cpp
const String NODE_SECRET = "mi_secreto_compartido";

void sendAuthenticated(String message) {
  String hash = calculateHash(message + NODE_SECRET);
  String authenticatedMsg = message + "|" + hash;
  
  LoRa.beginPacket();
  LoRa.print(authenticatedMsg);
  LoRa.endPacket();
}
```

### 2. Rate Limiting
```cpp
unsigned long lastSend = 0;
const long minInterval = 5000; // Mínimo 5 segundos entre envíos

void sendWithRateLimit() {
  unsigned long now = millis();
  if (now - lastSend >= minInterval) {
    sendData();
    lastSend = now;
  }
}
```

## 🛠️ Herramientas de Diagnóstico

### 1. Logger Serial Avanzado
```cpp
#define DEBUG_LEVEL 2 // 0=none, 1=error, 2=info, 3=debug

void logInfo(String message) {
  if (DEBUG_LEVEL >= 2) {
    Serial.println("[INFO] " + message);
  }
}

void logError(String message) {
  if (DEBUG_LEVEL >= 1) {
    Serial.println("[ERROR] " + message);
  }
}
```

### 2. Monitor de Calidad de Enlace
```cpp
struct LinkQuality {
  int rssi;
  float snr;
  int packetLoss;
};

LinkQuality analyzeLinkQuality() {
  LinkQuality lq;
  lq.rssi = LoRa.packetRssi();
  lq.snr = LoRa.packetSnr();
  // Calcular packet loss basado en contador de secuencia
  return lq;
}
```

### 3. Watchdog Timer
```cpp
#include <Adafruit_SleepyDog.h>

void setup() {
  Watchdog.enable(8000); // 8 segundos timeout
}

void loop() {
  // Realizar operaciones
  processData();
  
  // Resetear watchdog
  Watchdog.reset();
}
```

## 📚 Recursos de Aprendizaje

### Tutoriales Recomendados
- LoRa Parameters Explained: https://www.thethingsnetwork.org/docs/lorawan/
- Low Power Arduino: https://www.gammon.com.au/power
- Arduino Sensors: https://create.arduino.cc/projecthub/tutorials/sensors

### Bibliotecas Útiles
- DHT Sensor Library
- Adafruit BMP280
- ArduinoLowPower
- RTCZero (para timestamps)
- FlashStorage (almacenamiento persistente)

## 🎓 Proyectos de Ejemplo

1. **Estación Meteorológica Remota**: Node con múltiples sensores enviando datos a gateway con display
2. **Sistema de Monitoreo Agrícola**: Múltiples nodos en campo midiendo humedad del suelo, temperatura, luz
3. **Rastreador de Assets**: GPS + LoRa para seguimiento de ubicación
4. **Sistema de Alarma Distribuido**: Sensores de movimiento/puertas reportando al gateway
5. **Monitor de Calidad del Aire**: Sensores de CO2, PM2.5, temperatura en múltiples ubicaciones

## 💡 Consejos de Implementación

1. **Siempre testea en distancias cortas primero** antes de despliegue final
2. **Usa checksums** para validar integridad de datos
3. **Implementa retry logic** para transmisiones críticas
4. **Documenta tu formato de mensaje** para facilitar debugging
5. **Considera duty cycle regulations** en tu región
6. **Planifica para mantenimiento** (acceso a batería, actualización OTA si es posible)

---

¿Tienes ideas para más ejemplos? ¡Contribuye al proyecto!
