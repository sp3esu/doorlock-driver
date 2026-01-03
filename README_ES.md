🌍 **Idioma:** [English](README.md) | [Español](README_ES.md) | [中文](README_ZH.md) | [Deutsch](README_DE.md) | [Français](README_FR.md) | [Português](README_PT.md) | [Polski](README_PL.md)

---

# Sistema de Control de Acceso con Doble Lector de Tarjetas RFID

Sistema de control de acceso basado en ESP32 con dos lectores de tarjetas RFID para gestión de dos puertas. Incluye panel de administración web, configuración WiFi con modo AP de respaldo y actualizaciones de firmware OTA.

## Características

- Dos lectores de tarjetas RFID RDM6300 de 125KHz
- Control de acceso independiente por puerta con duración de desbloqueo configurable
- Pantalla OLED de estado mostrando dirección IP y estado de las puertas
- Panel de gestión web con autenticación
- Modo de aprendizaje de tarjetas mediante interfaz web
- Modo estación WiFi con respaldo automático a modo AP para configuración
- Actualizaciones de firmware por aire (OTA)

## Requisitos de Hardware

| Componente | Cantidad | Notas |
|------------|----------|-------|
| Placa ESP32 Dev | 1 | Cualquier ESP32 con 4MB de flash |
| Lector RFID RDM6300 | 2 | Lectores de 125KHz |
| Pantalla OLED SSD1306 | 1 | 128x64 I2C (0.96") |
| Módulo de Relé | 2 | Para cerraduras electromagnéticas |
| Cerradura Electromagnética | 2 | Se recomienda 12V |
| Fuente de Alimentación | 1 | 12V para cerraduras, 5V/3.3V para ESP32 |

### Configuración de Pines

| Pin ESP32 | Función | Notas |
|-----------|---------|-------|
| GPIO16 | RX Lector 1 | Conectar a TX del RDM6300 |
| GPIO17 | RX Lector 2 | Conectar a TX del RDM6300 |
| GPIO18 | Cerradura Puerta 1 | LOW = desbloqueado |
| GPIO19 | Cerradura Puerta 2 | LOW = desbloqueado |
| GPIO21 | OLED SDA | Datos I2C |
| GPIO22 | OLED SCL | Reloj I2C |
| GPIO2 | LED de Estado | LED integrado |

### Pinout del Módulo RDM6300

```
+---------------------------+
|       Módulo RDM6300      |
|                           |
|  P1          P2       P3  |
| [TX RX]   [ANT1 ANT2] [+5V GND]
|                           |
+---------------------------+

P1: Comunicación     P2: Antena     P3: Alimentación
  1 - TX               1 - ANT1       1 - VCC (+5V)
  2 - RX (no usado)    2 - ANT2       2 - GND
```

Nota: Conecte la antena de bobina incluida a ANT1 y ANT2 (la polaridad no importa).

### Cableado

```
ESP32                Lector RDM6300 1
-----                ----------------
GPIO16 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Lector RDM6300 2
-----                ----------------
GPIO17 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Módulo de Relé (por puerta)
-----                ---------------------------
GPIO18/19 ---------> IN
GND       ---------> GND

ESP32                Pantalla OLED SSD1306 (128x64)
-----                ------------------------------
GPIO21    ---------> SDA
GPIO22    ---------> SCL
3.3V      ---------> VCC
GND       ---------> GND
```

## Compilación y Carga

### Requisitos Previos

- [PlatformIO](https://platformio.org/) CLI o extensión para IDE

### Comandos

```bash
# Compilar
pio run

# Cargar por USB
pio run --target upload

# Cargar por OTA (después de la carga inicial por USB)
pio run -e ota --target upload

# Monitorear salida serial
pio device monitor

# Limpiar compilación
pio run --target clean
```

## OTA (Actualizaciones por Aire)

Después de la carga inicial por USB, puedes actualizar el firmware de forma inalámbrica.

### Requisitos

- ESP32 conectado a tu red WiFi (no en modo AP)
- Computadora en la misma red

### Uso

```bash
# Usando nombre mDNS
pio run -e ota --target upload

# Usando dirección IP (si mDNS no funciona)
pio run -e ota --target upload --upload-port 192.168.x.x
```

### Configuración

Ajustes OTA en `src/config.h`:

| Ajuste | Predeterminado | Descripción |
|--------|----------------|-------------|
| `OTA_HOSTNAME` | `cardreader` | Nombre mDNS (`cardreader.local`) |
| `OTA_PASSWORD` | `ota_secret_123` | Contraseña de autenticación |
| `OTA_PORT` | `3232` | Puerto del servidor OTA |

La contraseña debe coincidir en `src/config.h` y `platformio.ini`.

### Comportamiento

- OTA solo está activo en modo Estación (deshabilitado en modo AP)
- El LED de estado se enciende durante la actualización
- El dispositivo se reinicia automáticamente después de una actualización exitosa
- Los lectores de tarjetas continúan funcionando hasta que comienza la escritura en flash

## Panel Web

### Acceso

- **Modo Estación:** `http://<ip-del-dispositivo>` (verificar IP en monitor serial)
- **Modo AP:** `http://192.168.4.1`

### Credenciales Predeterminadas

| Ajuste | Valor |
|--------|-------|
| Usuario | `admin` |
| Contraseña | `admin123` |

### Funciones

- Ver estado del sistema (WiFi, tarjetas, puertas)
- Configurar duración de desbloqueo de puertas (1-30 segundos)
- Agregar/eliminar tarjetas con permisos de acceso por puerta
- Modo de aprendizaje de tarjetas (escanear tarjeta en lector para capturar ID)
- Probar desbloqueo de puerta
- Configurar credenciales WiFi

## Configuración Inicial

1. **Encender** - El dispositivo inicia en modo AP si no hay WiFi configurado
2. **Conectar al AP** - SSID: `CardReader-Setup`, Contraseña: `cardreader123`
3. **Abrir panel web** - Navegar a `http://192.168.4.1`
4. **Configurar WiFi** - Ingresar las credenciales de tu red
5. **Reiniciar** - El dispositivo se conecta a tu WiFi
6. **Acceder al panel** - Usar la IP del dispositivo mostrada en el monitor serial

## Endpoints de la API

| Endpoint | Método | Descripción |
|----------|--------|-------------|
| `/` | GET | HTML del panel web |
| `/api/status` | GET | Estado del sistema en JSON |
| `/api/config` | GET/POST | Ajustes de tiempo de puertas |
| `/api/wifi` | POST | Guardar credenciales WiFi |
| `/api/cards` | GET/POST/DELETE | Gestión de tarjetas |
| `/api/learn/1` | POST | Iniciar aprendizaje en lector 1 |
| `/api/learn/2` | POST | Iniciar aprendizaje en lector 2 |
| `/api/learn/status` | GET | Estado del modo aprendizaje |
| `/api/learn/cancel` | POST | Cancelar modo aprendizaje |
| `/api/test/door1` | POST | Probar desbloqueo puerta 1 |
| `/api/test/door2` | POST | Probar desbloqueo puerta 2 |

## Configuración

Todos los ajustes en `src/config.h`:

### Autenticación Web
```cpp
#define WEB_USERNAME "admin"
#define WEB_PASSWORD "admin123"
```

### Modo AP WiFi
```cpp
#define AP_SSID "CardReader-Setup"
#define AP_PASSWORD "cardreader123"
#define WIFI_CONNECT_TIMEOUT 10000  // 10 segundos
```

### Parámetros Operativos
```cpp
#define LEARNING_MODE_TIMEOUT 30000  // 30 segundos
#define MAX_CARDS 100
```

## Almacenamiento

Usa ESP32 NVS (Non-Volatile Storage):

| Espacio de Nombres | Datos |
|--------------------|-------|
| `wifi` | SSID, contraseña |
| `doors` | Duraciones de desbloqueo |
| `cards` | Base de datos de tarjetas (máx. 100) |

## Solución de Problemas

| Problema | Solución |
|----------|----------|
| No encuentro el AP | Buscar la red `CardReader-Setup` |
| Tarjeta no detectada | Verificar cableado RDM6300 (TX a GPIO16/17) |
| La puerta no se desbloquea | Verificar cableado del relé, comprobar permisos de tarjeta |
| WiFi no conecta | Asegurar red 2.4GHz (ESP32 no soporta 5GHz) |
| Carga OTA falla | Verificar misma red, comprobar contraseña, intentar IP en lugar de mDNS |
| OTA: "Auth Failed" | Contraseña no coincide entre config.h y platformio.ini |

## Uso de Memoria

```
RAM:   16.5% (54KB de 320KB)
Flash: 50.7% (997KB de 1.9MB)
```

## Licencia

MIT
