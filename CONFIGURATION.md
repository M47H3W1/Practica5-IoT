# Configuración del Proyecto LoRa MKR WAN 1300

## Información del Proyecto
- **Nombre**: Practica5-IoT
- **Plataforma**: Arduino MKR WAN 1300
- **Tecnología**: LoRa (Long Range)
- **Propósito**: Demostración de comunicación P2P y mediante Gateway

## Dependencias

### Bibliotecas Arduino Requeridas

#### 1. LoRa by Sandeep Mistry
- **Versión mínima**: 0.8.0
- **Repositorio**: https://github.com/sandeepmistry/arduino-LoRa
- **Instalación**: 
  ```
  Arduino IDE → Sketch → Include Library → Manage Libraries → Buscar "LoRa"
  ```
- **Licencia**: MIT

#### 2. Arduino SAMD Boards
- **Versión mínima**: 1.8.11
- **Descripción**: Soporte para placas ARM Cortex-M0+
- **Instalación**:
  ```
  Arduino IDE → Tools → Board → Boards Manager → Buscar "Arduino SAMD"
  ```

## Configuración de Hardware

### Pines utilizados por la biblioteca LoRa en MKR WAN 1300
- **SS (Slave Select)**: Pin 3
- **RESET**: Pin 2  
- **DIO0**: Pin 1
- **SCK**: Pin 9
- **MISO**: Pin 10
- **MOSI**: Pin 8

Nota: Estos pines están configurados automáticamente por la biblioteca LoRa para el MKR WAN 1300.

## Configuración de Red LoRa

### Parámetros Configurables

```cpp
// Frecuencia (según región)
#define LORA_FREQUENCY 915E6  // 915 MHz para América
// #define LORA_FREQUENCY 868E6  // 868 MHz para Europa

// Spreading Factor (rango: 6-12)
// Menor = más rápido pero menor alcance
// Mayor = más lento pero mayor alcance
LoRa.setSpreadingFactor(7);

// Ancho de banda (valores: 7.8E3, 10.4E3, 15.6E3, 20.8E3, 31.25E3, 
//                         41.7E3, 62.5E3, 125E3, 250E3, 500E3)
LoRa.setSignalBandwidth(125E3);

// Coding Rate (rango: 5-8 para 4/5 a 4/8)
// Mayor = más protección contra errores pero más lento
LoRa.setCodingRate4(5);

// Potencia de transmisión (rango: 2-20 dBm)
LoRa.setTxPower(14);
```

### Alcance Estimado

Los rangos aproximados dependen del Spreading Factor y del entorno:

| SF | Velocidad (bps) | Alcance (campo abierto) | Alcance (urbano) |
|----|----------------|------------------------|------------------|
| 7  | 5470           | 2-3 km                 | 500-800 m        |
| 8  | 3125           | 3-4 km                 | 800-1200 m       |
| 9  | 1760           | 4-5 km                 | 1200-1800 m      |
| 10 | 980            | 6-8 km                 | 1800-2500 m      |
| 11 | 440            | 8-10 km                | 2500-3500 m      |
| 12 | 250            | 10-15 km               | 3500-5000 m      |

*Nota: Estos valores son aproximados y pueden variar según las condiciones ambientales.*

## Estructura de Mensajes

### Comunicación P2P
```
Formato: "Paquete #N"
Ejemplo: "Paquete #42"
```

### Comunicación Gateway
```
Formato: "NODE_ID,COUNTER,TEMPERATURE,HUMIDITY"
Ejemplo: "NODE_01,42,23.5,55.2"
```

### ACK del Gateway
```
Formato: "ACK"
```

## Consideraciones de Desarrollo

### Modo de Desarrollo vs. Producción
Los ejemplos incluyen `while (!Serial);` que espera la conexión del Monitor Serie. Esto es útil para desarrollo y debugging, pero causará que el dispositivo no inicie si no está conectado por USB.

**Para producción/batería**, comenta o elimina esta línea en todos los sketches:
```cpp
void setup() {
  Serial.begin(9600);
  // while (!Serial);  // Comentar para uso con batería
  // O usar timeout:
  // unsigned long start = millis();
  // while (!Serial && millis() - start < 5000);  // Espera máximo 5 segundos
  ...
}
```

### Regulaciones LoRa
- **Duty Cycle**: En Europa (868 MHz) existe un límite de duty cycle del 1%
- **Potencia máxima**: Varía según la región (típicamente 14-20 dBm)
- **Bandas permitidas**: Verifica las regulaciones locales antes de desplegar

### Optimización de Batería
Para nodos alimentados por batería:
1. Usar sleep modes entre transmisiones
2. Reducir la frecuencia de transmisión
3. Usar el menor Spreading Factor posible para tu aplicación
4. Desactivar periféricos no utilizados

### Seguridad
- Los ejemplos actuales NO implementan cifrado
- Para aplicaciones de producción, considera:
  - Cifrado AES-128
  - Autenticación de mensajes
  - Rotación de claves

## Troubleshooting Común

### Error: "LoRa begin failed"
- Causa: Fallo al inicializar el módulo LoRa
- Solución: Verificar antena, frecuencia correcta, y conexiones

### Error: Compilación falla
- Causa: Biblioteca LoRa no instalada
- Solución: Instalar biblioteca desde el Library Manager

### Warning: "Low voltage detected"
- Causa: Alimentación insuficiente por USB
- Solución: Usar fuente de alimentación externa o hub USB alimentado

## Versiones Probadas

- Arduino IDE: 1.8.19, 2.2.1
- LoRa Library: 0.8.0
- Arduino SAMD Boards: 1.8.13
- Sistema Operativo: Windows 10/11, macOS 12+, Ubuntu 20.04+

## Contacto y Soporte

Para preguntas, problemas o sugerencias:
- Crear un issue en el repositorio GitHub
- Consultar la documentación oficial de Arduino

## Referencias

1. [Arduino MKR WAN 1300 Documentation](https://docs.arduino.cc/hardware/mkr-wan-1300)
2. [LoRa Library Documentation](https://github.com/sandeepmistry/arduino-LoRa/blob/master/API.md)
3. [LoRa Alliance](https://lora-alliance.org/)
4. [Semtech SX1276 Datasheet](https://www.semtech.com/products/wireless-rf/lora-core/sx1276)
