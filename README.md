# Practica5-IoT
Comunicación entre nodos y un Gateway utilizando tecnología LoRa

## Descripción

Este repositorio contiene ejemplos de código para el **Arduino MKR WAN 1300** que demuestran la comunicación inalámbrica usando tecnología LoRa en dos escenarios:

1. **Comunicación Punto a Punto (P2P)**: Comunicación directa entre dos nodos LoRa
2. **Comunicación mediante Gateway**: Comunicación de múltiples nodos a través de un gateway central

## Hardware Requerido

- **Arduino MKR WAN 1300** (uno o más, dependiendo del escenario)
- **Antena LoRa** (conectada al conector uFL)
- **Cable USB** para programación y alimentación
- **Computadora** con Arduino IDE instalado

## Requisitos de Software

### Arduino IDE
- **Versión**: 1.8.x o superior (o Arduino IDE 2.x)
- Descarga: [https://www.arduino.cc/en/software](https://www.arduino.cc/en/software)

### Bibliotecas Necesarias

Instala las siguientes bibliotecas desde el Administrador de Bibliotecas de Arduino IDE:

1. **LoRa by Sandeep Mistry** (versión 0.8.0 o superior)
   - Para instalar: Sketch → Include Library → Manage Libraries → Buscar "LoRa"

### Configuración de la Placa

1. Abre Arduino IDE
2. Ve a: Tools → Board → Board Manager
3. Busca e instala: "Arduino SAMD Boards (32-bits ARM Cortex-M0+)"
4. Selecciona: Tools → Board → Arduino SAMD → Arduino MKR WAN 1300

## Estructura del Proyecto

```
Practica5-IoT/
├── P2P_Communication/          # Comunicación Punto a Punto
│   ├── Sender/                 # Código del nodo transmisor
│   │   └── Sender.ino
│   └── Receiver/               # Código del nodo receptor
│       └── Receiver.ino
├── Gateway_Communication/      # Comunicación mediante Gateway
│   ├── Node/                   # Código del nodo
│   │   └── Node.ino
│   └── Gateway/                # Código del gateway
│       └── Gateway.ino
└── README.md
```

## Ejemplos de Uso

### 1. Comunicación Punto a Punto (P2P)

Este ejemplo demuestra la comunicación directa entre dos nodos LoRa.

#### Hardware Necesario:
- 2 × Arduino MKR WAN 1300
- 2 × Antenas LoRa

#### Configuración:

**Nodo Transmisor:**
1. Abre `P2P_Communication/Sender/Sender.ino`
2. Ajusta la frecuencia LoRa según tu región:
   - `915E6` para América (915 MHz)
   - `868E6` para Europa (868 MHz)
3. Carga el código en el primer MKR WAN 1300
4. Abre el Monitor Serie (9600 baud)

**Nodo Receptor:**
1. Abre `P2P_Communication/Receiver/Receiver.ino`
2. Usa la misma frecuencia que el transmisor
3. Carga el código en el segundo MKR WAN 1300
4. Abre el Monitor Serie (9600 baud)

#### Funcionamiento:
- El **Sender** envía paquetes cada 5 segundos con un contador
- El **Receiver** recibe los paquetes y muestra:
  - Mensaje recibido
  - RSSI (intensidad de señal)
  - SNR (relación señal/ruido)
  - Tamaño del paquete

### 2. Comunicación mediante Gateway

Este ejemplo demuestra cómo múltiples nodos pueden comunicarse con un gateway central.

#### Hardware Necesario:
- 1 × Arduino MKR WAN 1300 (Gateway)
- 1+ × Arduino MKR WAN 1300 (Nodos)
- Antenas LoRa para cada dispositivo

#### Configuración:

**Gateway:**
1. Abre `Gateway_Communication/Gateway/Gateway.ino`
2. Ajusta la frecuencia LoRa según tu región
3. Carga el código en el MKR WAN 1300 designado como gateway
4. Abre el Monitor Serie (9600 baud)

**Nodo:**
1. Abre `Gateway_Communication/Node/Node.ino`
2. Usa la misma frecuencia que el gateway
3. Modifica el `NODE_ID` para identificar cada nodo de forma única:
   ```cpp
   #define NODE_ID "NODE_01"  // Cambia a NODE_02, NODE_03, etc.
   ```
4. Carga el código en cada MKR WAN 1300 nodo
5. Abre el Monitor Serie (9600 baud)

#### Funcionamiento:
- Cada **Nodo** envía datos cada 10 segundos:
  - ID del nodo
  - Contador de mensajes
  - Temperatura simulada (°C)
  - Humedad simulada (%)
- El **Gateway** recibe los datos y:
  - Muestra la información parseada
  - Muestra RSSI y SNR
  - Envía un ACK (acknowledgment) de vuelta al nodo
- Los nodos esperan el ACK del gateway

## Configuración de Parámetros LoRa

Ambos ejemplos usan los siguientes parámetros LoRa:

```cpp
Spreading Factor: 7 (SF7)      // Mayor velocidad, menor alcance
Bandwidth: 125 kHz             // Ancho de banda estándar
Coding Rate: 4/5               // Protección contra errores
TX Power: 14 dBm               // Potencia de transmisión (solo en transmisores)
```

### Ajuste de Parámetros

Para **mayor alcance** pero **menor velocidad de datos**:
```cpp
LoRa.setSpreadingFactor(12);   // SF12 - máximo alcance
```

Para **mayor velocidad** pero **menor alcance**:
```cpp
LoRa.setSpreadingFactor(7);    // SF7 - mínimo alcance
```

## Frecuencias LoRa por Región

| Región | Frecuencia | Código |
|--------|-----------|--------|
| América del Norte | 915 MHz | `915E6` |
| Europa | 868 MHz | `868E6` |
| Asia | 433 MHz | `433E6` |

⚠️ **Importante**: Verifica las regulaciones de tu país antes de usar cualquier frecuencia.

## Solución de Problemas

### El LoRa no se inicializa
- Verifica que la antena esté correctamente conectada
- Asegúrate de haber seleccionado la placa correcta en Arduino IDE
- Verifica las conexiones físicas

### No se reciben paquetes
- Confirma que ambos dispositivos usen la misma frecuencia
- Verifica que los parámetros LoRa (SF, BW, CR) sean idénticos
- Reduce la distancia entre dispositivos para pruebas iniciales
- Verifica que las antenas estén conectadas correctamente

### ACK no recibido en modo Gateway
- Es normal en distancias largas o con obstáculos
- El gateway puede estar ocupado procesando otro paquete
- Aumenta el tiempo de espera del ACK en el código del nodo

### RSSI muy bajo (< -120 dBm)
- Los dispositivos están muy lejos
- Hay obstáculos significativos (paredes, edificios)
- Considera usar un Spreading Factor más alto

## Próximos Pasos

- Conectar sensores reales (temperatura, humedad, etc.) a los nodos
- Implementar un backend para almacenar datos del gateway
- Agregar cifrado a las comunicaciones
- Implementar duty cycle para cumplir con regulaciones
- Agregar gestión de batería para nodos remotos

## Recursos Adicionales

- [Documentación Arduino MKR WAN 1300](https://docs.arduino.cc/hardware/mkr-wan-1300)
- [Biblioteca LoRa](https://github.com/sandeepmistry/arduino-LoRa)
- [Especificaciones LoRa](https://lora-alliance.org/)

## Licencia

Este proyecto es de código abierto y está disponible para uso educativo.

## Autor

Creado para Práctica 5 - Internet of Things (IoT)
