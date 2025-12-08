# Guía de Inicio Rápido - MKR WAN 1300 LoRa

## 🚀 Inicio Rápido en 5 Minutos

### Paso 1: Preparar el Hardware (2 min)
1. Conecta la **antena LoRa** al conector uFL del MKR WAN 1300
2. Conecta el **cable USB** a tu computadora
3. Verifica que el LED de encendido esté iluminado

⚠️ **IMPORTANTE**: Nunca enciendas el MKR WAN 1300 sin la antena conectada. Esto puede dañar el módulo LoRa.

### Paso 2: Configurar Arduino IDE (2 min)
1. Abre Arduino IDE
2. Ve a **Tools → Board → Boards Manager**
3. Busca e instala **"Arduino SAMD Boards"**
4. Ve a **Sketch → Include Library → Manage Libraries**
5. Busca e instala **"LoRa" by Sandeep Mistry**
6. Selecciona tu placa: **Tools → Board → Arduino SAMD → Arduino MKR WAN 1300**
7. Selecciona el puerto: **Tools → Port → [tu puerto COM/tty]**

### Paso 3: Primera Prueba P2P (1 min)
1. Abre **P2P_Communication/Receiver/Receiver.ino**
2. Modifica la frecuencia si es necesario (línea 16):
   ```cpp
   #define LORA_FREQUENCY 915E6  // Usa 868E6 para Europa
   ```
3. Haz clic en **Upload** (→)
4. Abre el **Monitor Serie** (Ctrl+Shift+M o icono de lupa)
5. Configura baud rate a **9600**

⚠️ **Nota**: Los ejemplos incluyen `while (!Serial);` para esperar la conexión del Monitor Serie, útil para desarrollo. Si usas alimentación por batería sin USB, comenta esta línea.

¡Listo! Tu receptor está esperando mensajes.

---

## 📡 Prueba Completa P2P (requiere 2 placas)

### Dispositivo 1 - Receptor
```
Archivo: P2P_Communication/Receiver/Receiver.ino
Función: Recibe y muestra mensajes
```

### Dispositivo 2 - Transmisor
```
Archivo: P2P_Communication/Sender/Sender.ino
Función: Envía mensajes cada 5 segundos
```

**Resultado esperado:**
- El receptor mostrará los mensajes recibidos con RSSI y SNR
- El transmisor confirmará cada envío

---

## 🌐 Prueba Gateway (requiere 2+ placas)

### Dispositivo 1 - Gateway
```
Archivo: Gateway_Communication/Gateway/Gateway.ino
Función: Recibe datos de todos los nodos y envía ACK
```

### Dispositivo 2+ - Nodos
```
Archivo: Gateway_Communication/Node/Node.ino
Función: Envía datos de sensores cada 10 segundos
```

**Configuración de múltiples nodos:**
En cada nodo, cambia el ID (línea 16):
```cpp
#define NODE_ID "NODE_01"  // NODE_02, NODE_03, etc.
```

**Resultado esperado:**
- El gateway mostrará datos de cada nodo (temperatura, humedad)
- Los nodos confirmarán la recepción del ACK

---

## 🔧 Ajuste de Frecuencia por Región

Busca esta línea en todos los archivos .ino y ajústala según tu región:

```cpp
#define LORA_FREQUENCY 915E6  // América
// #define LORA_FREQUENCY 868E6  // Europa
// #define LORA_FREQUENCY 433E6  // Asia
```

**Tabla de Frecuencias:**
| Región | Frecuencia |
|--------|-----------|
| 🇺🇸 América del Norte | 915 MHz |
| 🇪🇺 Europa | 868 MHz |
| 🇨🇳 Asia | 433 MHz |

---

## 📊 Ejemplo de Salida

### Transmisor P2P:
```
MKR WAN 1300 - LoRa P2P Sender
================================
LoRa inicializado correctamente
Frecuencia: 915.0 MHz
Iniciando envío de paquetes...

Enviando paquete: Paquete #0 - Enviado!
Enviando paquete: Paquete #1 - Enviado!
```

### Receptor P2P:
```
MKR WAN 1300 - LoRa P2P Receiver
=================================
LoRa inicializado correctamente
Frecuencia: 915.0 MHz
Esperando mensajes...

================================
Paquete recibido:
Mensaje: Paquete #0
RSSI: -45 dBm
SNR: 9.75 dB
Tamaño: 11 bytes
================================
```

### Gateway:
```
========================================
Paquete #1 recibido:
Timestamp: 10234 ms
----------------------------------------
Node ID: NODE_01
Counter: 5
Temperatura: 22.3 °C
Humedad: 54.7 %
----------------------------------------
RSSI: -52 dBm
SNR: 8.5 dB
Tamaño: 23 bytes
========================================
ACK enviado al nodo
```

---

## ❓ Problemas Comunes y Soluciones

### ❌ "LoRa begin failed"
**Problema**: No se puede inicializar LoRa  
**Solución**: 
- Verifica que la antena esté conectada
- Usa la frecuencia correcta para tu región
- Reinicia la placa

### ❌ No se reciben mensajes
**Problema**: El receptor no muestra nada  
**Solución**:
- Ambos dispositivos deben usar la misma frecuencia
- Verifica que ambos estén encendidos
- Reduce la distancia para prueba inicial (< 5 metros)

### ❌ Error de compilación
**Problema**: "LoRa.h: No such file or directory"  
**Solución**: 
- Instala la biblioteca LoRa desde Library Manager
- Reinicia Arduino IDE

### ❌ No aparece puerto COM
**Problema**: No se detecta el MKR WAN 1300  
**Solución**:
- Presiona el botón RESET dos veces rápidamente
- Prueba otro cable USB
- Instala drivers del fabricante si es necesario

---

## 🎯 Próximos Pasos

1. ✅ Prueba la comunicación P2P básica
2. ✅ Experimenta con diferentes distancias
3. ✅ Configura un gateway con múltiples nodos
4. 📈 Conecta sensores reales (DHT22, BMP280, etc.)
5. 💾 Implementa almacenamiento de datos
6. 🔒 Agrega seguridad y cifrado

---

## 📚 Documentación Completa

Para información detallada, consulta:
- **README.md** - Documentación completa del proyecto
- **CONFIGURATION.md** - Configuración avanzada y parámetros

---

## 🆘 Obtener Ayuda

¿Necesitas ayuda adicional?
1. Revisa la documentación oficial de Arduino
2. Consulta ejemplos en la biblioteca LoRa
3. Crea un issue en el repositorio GitHub

---

**¡Bienvenido al mundo de LoRa!** 📡✨
