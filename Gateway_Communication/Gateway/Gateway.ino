/*
  MKR WAN 1300 - LoRa Gateway
  
  Este sketch actúa como gateway para recibir datos de múltiples nodos.
  Recibe datos de los nodos, los procesa y envía confirmaciones (ACK).
  
  Circuito:
  - Arduino MKR WAN 1300
  - Antena conectada al conector uFL
  
  Creado para Practica 5 IoT
*/

#include <SPI.h>
#include <LoRa.h>

// Configuración de frecuencia LoRa (915 MHz para América, 868 MHz para Europa)
#define LORA_FREQUENCY 915E6

// Variables para estadísticas
int packetsReceived = 0;
unsigned long lastPacketTime = 0;

void setup() {
  // Inicializar comunicación serial
  Serial.begin(9600);
  while (!Serial);
  
  Serial.println("MKR WAN 1300 - LoRa Gateway");
  Serial.println("============================");
  
  // Inicializar LoRa
  if (!LoRa.begin(LORA_FREQUENCY)) {
    Serial.println("Error al iniciar LoRa!");
    while (1);
  }
  
  // Configurar parámetros LoRa (deben coincidir con los nodos)
  LoRa.setSpreadingFactor(7);        // SF7 (más rápido, menor alcance)
  LoRa.setSignalBandwidth(125E3);    // 125 kHz
  LoRa.setCodingRate4(5);            // 4/5
  
  Serial.println("LoRa inicializado correctamente");
  Serial.println("Frecuencia: " + String(LORA_FREQUENCY/1E6) + " MHz");
  Serial.println("Gateway listo. Esperando datos de nodos...\n");
}

void loop() {
  // Intentar parsear el paquete
  int packetSize = LoRa.parsePacket();
  
  if (packetSize) {
    // Recibir el paquete
    String received = "";
    
    while (LoRa.available()) {
      received += (char)LoRa.read();
    }
    
    // Obtener información de la señal
    int rssi = LoRa.packetRssi();
    float snr = LoRa.packetSnr();
    
    // Actualizar estadísticas
    packetsReceived++;
    lastPacketTime = millis();
    
    // Mostrar información del paquete recibido
    Serial.println("========================================");
    Serial.println("Paquete #" + String(packetsReceived) + " recibido:");
    Serial.println("Timestamp: " + String(lastPacketTime) + " ms");
    Serial.println("----------------------------------------");
    
    // Parsear datos (formato: NODE_ID,COUNTER,TEMP,HUM)
    int firstComma = received.indexOf(',');
    int secondComma = received.indexOf(',', firstComma + 1);
    int thirdComma = received.indexOf(',', secondComma + 1);
    
    if (firstComma > 0 && secondComma > 0 && thirdComma > 0) {
      String nodeId = received.substring(0, firstComma);
      String counter = received.substring(firstComma + 1, secondComma);
      String temp = received.substring(secondComma + 1, thirdComma);
      String hum = received.substring(thirdComma + 1);
      
      Serial.println("Node ID: " + nodeId);
      Serial.println("Counter: " + counter);
      Serial.println("Temperatura: " + temp + " °C");
      Serial.println("Humedad: " + hum + " %");
    } else {
      Serial.println("Datos: " + received);
    }
    
    Serial.println("----------------------------------------");
    Serial.println("RSSI: " + String(rssi) + " dBm");
    Serial.println("SNR: " + String(snr) + " dB");
    Serial.println("Tamaño: " + String(packetSize) + " bytes");
    Serial.println("========================================");
    
    // Enviar ACK al nodo
    delay(100); // Pequeña pausa antes de transmitir
    
    LoRa.beginPacket();
    LoRa.print("ACK");
    LoRa.endPacket();
    
    Serial.println("ACK enviado al nodo\n");
  }
  
  // Mostrar estado cada 30 segundos si no hay actividad
  static unsigned long lastStatusTime = 0;
  if (millis() - lastStatusTime > 30000 && millis() - lastPacketTime > 30000) {
    lastStatusTime = millis();
    Serial.println("[STATUS] Gateway activo. Paquetes recibidos: " + String(packetsReceived));
  }
}
