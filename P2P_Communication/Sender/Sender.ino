/*
  MKR WAN 1300 - LoRa Point-to-Point Sender
  
  Este sketch envía datos punto a punto usando LoRa.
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

// Variables para el envío de mensajes
int counter = 0;
unsigned long previousMillis = 0;
const long interval = 5000; // Intervalo de envío (5 segundos)

void setup() {
  // Inicializar comunicación serial
  Serial.begin(9600);
  while (!Serial);
  
  Serial.println("MKR WAN 1300 - LoRa P2P Sender");
  Serial.println("================================");
  
  // Inicializar LoRa
  if (!LoRa.begin(LORA_FREQUENCY)) {
    Serial.println("Error al iniciar LoRa!");
    while (1);
  }
  
  // Configurar parámetros LoRa
  LoRa.setSpreadingFactor(7);        // SF7 (más rápido, menor alcance)
  LoRa.setSignalBandwidth(125E3);    // 125 kHz
  LoRa.setCodingRate4(5);            // 4/5
  LoRa.setTxPower(14);               // 14 dBm
  
  Serial.println("LoRa inicializado correctamente");
  Serial.println("Frecuencia: " + String(LORA_FREQUENCY/1E6) + " MHz");
  Serial.println("Iniciando envío de paquetes...\n");
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Enviar mensaje cada 'interval' milisegundos
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    
    // Preparar mensaje
    String message = "Paquete #" + String(counter);
    
    // Enviar paquete LoRa
    Serial.print("Enviando paquete: ");
    Serial.print(message);
    
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
    
    Serial.println(" - Enviado!");
    
    counter++;
  }
}
