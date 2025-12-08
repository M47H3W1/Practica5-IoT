/*
  MKR WAN 1300 - LoRa Point-to-Point Receiver
  
  Este sketch recibe datos punto a punto usando LoRa.
  Utiliza la biblioteca LoRa para comunicación directa entre nodos.
  
  Circuito:
  - Arduino MKR WAN 1300
  - Antena conectada al conector uFL
  
  Creado para Practica 5 IoT
*/

#include <SPI.h>
#include <LoRa.h>

// Configuración de frecuencia LoRa (915 MHz para América, 868 MHz para Europa)
#define LORA_FREQUENCY 915E6

void setup() {
  // Inicializar comunicación serial
  Serial.begin(9600);
  while (!Serial);
  
  Serial.println("MKR WAN 1300 - LoRa P2P Receiver");
  Serial.println("=================================");
  
  // Inicializar LoRa
  if (!LoRa.begin(LORA_FREQUENCY)) {
    Serial.println("Error al iniciar LoRa!");
    while (1);
  }
  
  // Configurar parámetros LoRa (deben coincidir con el transmisor)
  LoRa.setSpreadingFactor(7);        // SF7 (más rápido, menor alcance)
  LoRa.setSignalBandwidth(125E3);    // 125 kHz
  LoRa.setCodingRate4(5);            // 4/5
  
  Serial.println("LoRa inicializado correctamente");
  Serial.println("Frecuencia: " + String(LORA_FREQUENCY/1E6) + " MHz");
  Serial.println("Esperando mensajes...\n");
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
    
    // Obtener RSSI (Received Signal Strength Indicator)
    int rssi = LoRa.packetRssi();
    
    // Obtener SNR (Signal to Noise Ratio)
    float snr = LoRa.packetSnr();
    
    // Mostrar información del paquete recibido
    Serial.println("================================");
    Serial.println("Paquete recibido:");
    Serial.println("Mensaje: " + received);
    Serial.println("RSSI: " + String(rssi) + " dBm");
    Serial.println("SNR: " + String(snr) + " dB");
    Serial.println("Tamaño: " + String(packetSize) + " bytes");
    Serial.println("================================\n");
  }
}
