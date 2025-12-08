# Conexiones de Hardware - MKR WAN 1300

## Diagrama de Pines del MKR WAN 1300

El Arduino MKR WAN 1300 tiene el módulo LoRa integrado, por lo que no requiere conexiones externas adicionales excepto la antena.

### Conexiones Internas del Módulo LoRa

El chip Murata CMWX1ZZABZ está conectado internamente a los siguientes pines:

```
Pin    Función      Descripción
---    --------     -----------
3      SS           Chip Select (Slave Select)
2      RESET        Reset del módulo LoRa
1      DIO0         Data I/O 0 (interrupciones)
9      SCK          Serial Clock (SPI)
10     MISO         Master In Slave Out (SPI)
8      MOSI         Master Out Slave In (SPI)
```

⚠️ **Importante**: NO conectes dispositivos externos a estos pines, ya que están reservados para la comunicación con el módulo LoRa interno.

## Conexión de la Antena

### Antena LoRa (REQUERIDA)
- **Conector**: uFL (micro coaxial)
- **Ubicación**: En la placa MKR WAN 1300
- **Tipo de antena**: 
  - 915 MHz para América
  - 868 MHz para Europa
  - Omnidireccional recomendada
- **Ganancia típica**: 2-3 dBi

### Cómo Conectar la Antena
1. Localiza el conector uFL en la placa (pequeño conector dorado)
2. Alinea el conector de la antena sobre el conector uFL
3. Presiona firmemente hacia abajo hasta escuchar un "clic"
4. Para desconectar, tira suavemente hacia arriba (NO tuerzas)

⚠️ **¡NUNCA ENCIENDAS LA PLACA SIN LA ANTENA!** Esto puede dañar el módulo LoRa.

## Pines Disponibles para Sensores

Puedes conectar sensores a los siguientes pines:

### Pines Digitales
```
Pin    Función
---    --------
0      Digital I/O
4      Digital I/O
5      Digital I/O
6      Digital I/O (PWM)
7      Digital I/O (PWM)
11     Digital I/O
12     Digital I/O
13     Digital I/O
14     Digital I/O
```

### Pines Analógicos
```
Pin    Función        Voltaje
---    --------       -------
A0     Analog Input   0-3.3V
A1     Analog Input   0-3.3V
A2     Analog Input   0-3.3V
A3     Analog Input   0-3.3V
A4     Analog Input   0-3.3V
A5     Analog Input   0-3.3V
A6     Analog Input   0-3.3V
```

### Pines de Comunicación

#### I2C (para sensores digitales)
```
Pin    Función
---    --------
11     SDA (Data)
12     SCL (Clock)
```

#### UART (Serial adicional)
```
Pin    Función
---    --------
13     RX
14     TX
```

⚠️ **Nota sobre Voltaje**: El MKR WAN 1300 opera a **3.3V**. NO conectes dispositivos de 5V directamente.

## Ejemplos de Conexión de Sensores

### Sensor DHT22 (Temperatura y Humedad)
```
DHT22    →    MKR WAN 1300
VCC      →    3.3V
GND      →    GND
DATA     →    Pin 4 (Digital)
```

### Sensor BMP280 (Presión y Temperatura) - I2C
```
BMP280   →    MKR WAN 1300
VCC      →    3.3V
GND      →    GND
SDA      →    Pin 11
SCL      →    Pin 12
```

### LED Indicador
```
LED      →    MKR WAN 1300
Ánodo    →    Pin 6 (a través de resistencia 220Ω)
Cátodo   →    GND
```

### Pulsador
```
Pulsador →    MKR WAN 1300
Terminal1→    Pin 5
Terminal2→    GND
```
(Usa INPUT_PULLUP en el código)

## Alimentación

### Opciones de Alimentación
1. **USB**: 5V vía cable USB (para desarrollo)
2. **VIN**: 5-7V en el pin VIN
3. **Batería LiPo**: Conector JST integrado (3.7V)

### Consumo de Corriente
- **Transmitiendo (14 dBm)**: ~120 mA
- **Recibiendo**: ~12 mA
- **Modo sleep**: ~100 µA
- **Deep sleep**: ~5 µA

## Diagrama de Conexión Típica

```
                    ┌─────────────────────┐
                    │  MKR WAN 1300       │
                    │                     │
    [Antena uFL] ◄──┤ uFL                │
                    │                     │
    [DHT22] ────────┤ Pin 4              │
                    │                     │
    [BMP280]        │                     │
       SDA ─────────┤ Pin 11 (SDA)       │
       SCL ─────────┤ Pin 12 (SCL)       │
                    │                     │
    [LED] ──[220Ω]──┤ Pin 6              │
                    │                     │
    [USB Cable] ────┤ USB Port           │
                    │                     │
    [LiPo Battery]──┤ JST Connector      │
                    │                     │
                    └─────────────────────┘
```

## Consejos de Conexión

### ✅ Buenas Prácticas
- Siempre conecta la antena antes de encender
- Usa cables cortos para conexiones críticas
- Conecta GND primero al hacer conexiones
- Verifica polaridad antes de conectar alimentación
- Usa resistencias pull-up/pull-down según sea necesario

### ❌ Evitar
- Conectar dispositivos de 5V directamente
- Usar los pines reservados del módulo LoRa (1, 2, 3, 8, 9, 10)
- Encender sin antena conectada
- Cortocircuitar pines de alimentación
- Aplicar voltajes negativos

## Recursos Adicionales

- [Pinout oficial MKR WAN 1300](https://docs.arduino.cc/hardware/mkr-wan-1300)
- [Esquemático del MKR WAN 1300](https://docs.arduino.cc/resources/schematics/ABX00029-schematics.pdf)
- [Datasheet del Murata CMWX1ZZABZ](https://wireless.murata.com/products/rf-modules-1/lpwa/type-abz.html)

## Solución de Problemas de Hardware

### LED de encendido no se ilumina
- Verifica conexión USB
- Prueba otro cable USB
- Verifica alimentación en VIN o batería

### No se detecta en la computadora
- Presiona el botón RESET dos veces rápidamente (modo bootloader)
- Verifica drivers instalados
- Prueba otro puerto USB

### LoRa no funciona
- Verifica que la antena esté conectada correctamente
- Revisa que no haya obstáculos metálicos cerca de la antena
- Verifica la frecuencia configurada en el código
