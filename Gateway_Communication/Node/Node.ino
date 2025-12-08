/*
  MKR WAN 1300 - LoRa Node con Gateway
  
  Este sketch envía datos a través de un gateway usando LoRa.
  El nodo envía datos periódicamente al gateway con identificación.
  
  Circuito:
  - Arduino MKR WAN 1300
  - Antena conectada al conector uFL
  
  Creado para Practica 5 IoT
*/

#include <SPI.h>
#include <LoRa.h>

// Configuración de frecuencia LoRa (915 MHz para América, 868 MHz para Europa)
#define LORA_FREQUENCY 915E6

// Identificador único del nodo
#define NODE_ID "NODE_01"

// Variables para el envío de mensajes
int counter = 0;
unsigned long previousMillis = 0;
const long interval = 10000; // Intervalo de envío (10 segundos)

// Simulación de sensores
float temperature = 20.0;
float humidity = 50.0;

void setup() {
  // Inicializar comunicación serial
  Serial.begin(9600);
  while (!Serial);
  
  Serial.println("MKR WAN 1300 - LoRa Node (Gateway Mode)");
  Serial.println("=========================================");
  Serial.println("Node ID: " + String(NODE_ID));
  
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
  Serial.println("Enviando datos al Gateway...\n");
  
  // Inicializar generador de números aleatorios
  randomSeed(analogRead(0));
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Enviar mensaje cada 'interval' milisegundos
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    
    // Simular lecturas de sensores (valores aleatorios con variación pequeña)
    temperature += random(-10, 11) / 10.0;
    humidity += random(-10, 11) / 10.0;
    
    // Limitar rangos
    temperature = constrain(temperature, 15.0, 35.0);
    humidity = constrain(humidity, 30.0, 80.0);
    
    // Preparar mensaje en formato: NODE_ID,COUNTER,TEMP,HUM
    String message = String(NODE_ID) + "," + 
                     String(counter) + "," + 
                     String(temperature, 1) + "," + 
                     String(humidity, 1);
    
    // Enviar paquete LoRa
    Serial.print("Enviando: ");
    Serial.print(message);
    
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
    
    Serial.println(" - Enviado!");
    
    // Esperar posible respuesta del gateway (timeout 2 segundos)
    unsigned long startWait = millis();
    bool ackReceived = false;
    
    while (millis() - startWait < 2000) {
      int packetSize = LoRa.parsePacket();
      if (packetSize) {
        String response = "";
        while (LoRa.available()) {
          response += (char)LoRa.read();
        }
        
        if (response.indexOf("ACK") >= 0) {
          Serial.println("ACK recibido del Gateway!");
          ackReceived = true;
          break;
        }
      }
    }
    
    if (!ackReceived) {
      Serial.println("(Sin ACK del Gateway)");
    }
    
    Serial.println();
    counter++;
  }
}
