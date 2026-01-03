🌍 **Língua:** [English](README.md) | [Español](README_ES.md) | [中文](README_ZH.md) | [Deutsch](README_DE.md) | [Français](README_FR.md) | [Português](README_PT.md) | [Polski](README_PL.md)

---

# Sistema de Controle de Acesso com Leitor Duplo de Cartões RFID

Sistema de controle de acesso baseado em ESP32 com dois leitores de cartões RFID para gerenciamento de duas portas. Inclui painel de administração web, configuração WiFi com fallback para modo AP e atualizações de firmware OTA.

## Recursos

- Dois leitores de cartões RFID RDM6300 125KHz
- Controle de acesso independente por porta com duração de desbloqueio configurável
- Display OLED de status mostrando endereço IP e estado das portas
- Painel de gerenciamento web com autenticação
- Modo de aprendizado de cartões via interface web
- Modo estação WiFi com fallback automático para modo AP na configuração
- Atualizações de firmware Over-The-Air (OTA)

## Requisitos de Hardware

| Componente | Quantidade | Observações |
|------------|------------|-------------|
| Placa ESP32 Dev | 1 | Qualquer ESP32 com 4MB de flash |
| Leitor RFID RDM6300 | 2 | Leitores 125KHz |
| Display OLED SSD1306 | 1 | 128x64 I2C (0.96") |
| Módulo Relé | 2 | Para fechaduras eletromagnéticas |
| Fechadura Eletromagnética | 2 | Recomendado 12V |
| Fonte de Alimentação | 1 | 12V para fechaduras, 5V/3.3V para ESP32 |

### Configuração de Pinos

| Pino ESP32 | Função | Observações |
|------------|--------|-------------|
| GPIO16 | RX Leitor 1 | Conectar ao TX do RDM6300 |
| GPIO17 | RX Leitor 2 | Conectar ao TX do RDM6300 |
| GPIO18 | Fechadura Porta 1 | LOW = desbloqueada |
| GPIO19 | Fechadura Porta 2 | LOW = desbloqueada |
| GPIO21 | OLED SDA | Dados I2C |
| GPIO22 | OLED SCL | Clock I2C |
| GPIO2 | LED de Status | LED integrado |

### Pinagem do Módulo RDM6300

```
+---------------------------+
|       Módulo RDM6300      |
|                           |
|  P1          P2       P3  |
| [TX RX]   [ANT1 ANT2] [+5V GND]
|                           |
+---------------------------+

P1: Comunicação      P2: Antena     P3: Alimentação
  1 - TX               1 - ANT1       1 - VCC (+5V)
  2 - RX (não usado)   2 - ANT2       2 - GND
```

Nota: Conecte a antena de bobina incluída ao ANT1 e ANT2 (a polaridade não importa).

### Diagrama de Fiação

```
ESP32                Leitor RDM6300 1
-----                ----------------
GPIO16 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Leitor RDM6300 2
-----                ----------------
GPIO17 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Módulo Relé (por porta)
-----                -----------------------
GPIO18/19 ---------> IN
GND       ---------> GND

ESP32                Display OLED SSD1306 (128x64)
-----                -----------------------------
GPIO21    ---------> SDA
GPIO22    ---------> SCL
3.3V      ---------> VCC
GND       ---------> GND
```

## Compilação e Upload

### Pré-requisitos

- [PlatformIO](https://platformio.org/) CLI ou extensão para IDE

### Comandos

```bash
# Compilar
pio run

# Upload via USB
pio run --target upload

# Upload via OTA (após upload USB inicial)
pio run -e ota --target upload

# Monitorar saída serial
pio device monitor

# Limpar compilação
pio run --target clean
```

## OTA (Atualizações Over-The-Air)

Após o upload USB inicial, você pode atualizar o firmware sem fio.

### Requisitos

- ESP32 conectado à sua rede WiFi (não em modo AP)
- Computador na mesma rede

### Uso

```bash
# Usando hostname mDNS
pio run -e ota --target upload

# Usando endereço IP (se mDNS não funcionar)
pio run -e ota --target upload --upload-port 192.168.x.x
```

### Configuração

Configurações OTA em `src/config.h`:

| Configuração | Padrão | Descrição |
|--------------|--------|-----------|
| `OTA_HOSTNAME` | `cardreader` | Nome mDNS (`cardreader.local`) |
| `OTA_PASSWORD` | `ota_secret_123` | Senha de autenticação |
| `OTA_PORT` | `3232` | Porta do servidor OTA |

A senha deve ser igual em `src/config.h` e `platformio.ini`.

### Comportamento

- OTA só está ativo no modo Estação (desabilitado no modo AP)
- LED de status acende durante a atualização
- Dispositivo reinicia automaticamente após atualização bem-sucedida
- Leitores de cartões continuam funcionando até o início da gravação na flash

## Painel Web

### Acesso

- **Modo Estação:** `http://<ip-do-dispositivo>` (verificar IP no monitor serial)
- **Modo AP:** `http://192.168.4.1`

### Credenciais Padrão

| Configuração | Valor |
|--------------|-------|
| Usuário | `admin` |
| Senha | `admin123` |

### Funcionalidades

- Visualizar status do sistema (WiFi, cartões, portas)
- Configurar duração de desbloqueio das portas (1-30 segundos)
- Adicionar/remover cartões com permissões de acesso por porta
- Modo de aprendizado de cartões (escanear cartão no leitor para capturar ID)
- Testar desbloqueio de porta
- Configurar credenciais WiFi

## Configuração Inicial

1. **Ligar** - Dispositivo inicia em modo AP se não houver WiFi configurado
2. **Conectar ao AP** - SSID: `CardReader-Setup`, Senha: `cardreader123`
3. **Abrir painel web** - Navegar para `http://192.168.4.1`
4. **Configurar WiFi** - Inserir credenciais da sua rede
5. **Reiniciar** - Dispositivo conecta ao seu WiFi
6. **Acessar painel** - Usar o IP do dispositivo mostrado no monitor serial

## Endpoints da API

| Endpoint | Método | Descrição |
|----------|--------|-----------|
| `/` | GET | HTML do painel web |
| `/api/status` | GET | Status do sistema em JSON |
| `/api/config` | GET/POST | Configurações de tempo das portas |
| `/api/wifi` | POST | Salvar credenciais WiFi |
| `/api/cards` | GET/POST/DELETE | Gerenciamento de cartões |
| `/api/learn/1` | POST | Iniciar aprendizado no leitor 1 |
| `/api/learn/2` | POST | Iniciar aprendizado no leitor 2 |
| `/api/learn/status` | GET | Status do modo aprendizado |
| `/api/learn/cancel` | POST | Cancelar modo aprendizado |
| `/api/test/door1` | POST | Testar desbloqueio porta 1 |
| `/api/test/door2` | POST | Testar desbloqueio porta 2 |

## Configuração

Todas as configurações em `src/config.h`:

### Autenticação Web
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

### Parâmetros Operacionais
```cpp
#define LEARNING_MODE_TIMEOUT 30000  // 30 segundos
#define MAX_CARDS 100
```

## Armazenamento

Usa ESP32 NVS (Non-Volatile Storage):

| Namespace | Dados |
|-----------|-------|
| `wifi` | SSID, senha |
| `doors` | Durações de desbloqueio |
| `cards` | Banco de dados de cartões (máx. 100) |

## Solução de Problemas

| Problema | Solução |
|----------|---------|
| Não encontro o AP | Procurar rede `CardReader-Setup` |
| Cartão não detectado | Verificar fiação RDM6300 (TX para GPIO16/17) |
| Porta não desbloqueia | Verificar fiação do relé, checar permissões do cartão |
| WiFi não conecta | Garantir rede 2.4GHz (ESP32 não suporta 5GHz) |
| Upload OTA falha | Verificar mesma rede, verificar senha, tentar IP ao invés de mDNS |
| OTA: "Auth Failed" | Senha diferente entre config.h e platformio.ini |

## Uso de Memória

```
RAM:   16,5% (54KB de 320KB)
Flash: 50,7% (997KB de 1,9MB)
```

## Licença

MIT
