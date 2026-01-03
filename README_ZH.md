🌍 **语言:** [English](README.md) | [Español](README_ES.md) | [中文](README_ZH.md) | [Deutsch](README_DE.md) | [Français](README_FR.md) | [Português](README_PT.md) | [Polski](README_PL.md)

---

# 双RFID读卡器门禁控制系统

基于ESP32的门禁控制系统，配备双RFID读卡器，用于管理两扇门。具有基于Web的管理面板、WiFi配置（支持AP回退模式）和OTA固件更新功能。

## 功能特点

- 双RDM6300 125KHz RFID读卡器
- 独立的门禁控制，可配置解锁时间
- OLED状态显示屏，显示IP地址和门状态
- 带身份验证的Web管理面板
- 通过Web界面学习新卡
- WiFi站点模式，自动回退到AP模式进行设置
- 空中固件更新（OTA）

## 硬件要求

| 组件 | 数量 | 备注 |
|------|------|------|
| ESP32开发板 | 1 | 任何带4MB闪存的ESP32 |
| RDM6300 RFID读卡器 | 2 | 125KHz读卡器 |
| SSD1306 OLED显示屏 | 1 | 128x64 I2C (0.96英寸) |
| 继电器模块 | 2 | 用于电磁锁 |
| 电磁锁 | 2 | 建议使用12V |
| 电源 | 1 | 12V用于锁，5V/3.3V用于ESP32 |

### 引脚配置

| ESP32引脚 | 功能 | 备注 |
|-----------|------|------|
| GPIO16 | 读卡器1 RX | 连接到RDM6300 TX |
| GPIO17 | 读卡器2 RX | 连接到RDM6300 TX |
| GPIO18 | 门1锁 | LOW = 解锁 |
| GPIO19 | 门2锁 | LOW = 解锁 |
| GPIO21 | OLED SDA | I2C数据 |
| GPIO22 | OLED SCL | I2C时钟 |
| GPIO2 | 状态LED | 内置LED |

### RDM6300模块引脚图

```
+---------------------------+
|       RDM6300 模块        |
|                           |
|  P1          P2       P3  |
| [TX RX]   [ANT1 ANT2] [+5V GND]
|                           |
+---------------------------+

P1: 通信             P2: 天线       P3: 电源
  1 - TX               1 - ANT1       1 - VCC (+5V)
  2 - RX (未使用)      2 - ANT2       2 - GND
```

注意：将附带的线圈天线连接到ANT1和ANT2（极性无关紧要）。

### 接线图

```
ESP32                RDM6300读卡器1
-----                --------------
GPIO16 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                RDM6300读卡器2
-----                --------------
GPIO17 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                继电器模块（每扇门）
-----                -----------------
GPIO18/19 ---------> IN
GND       ---------> GND

ESP32                SSD1306 OLED显示屏 (128x64)
-----                --------------------------
GPIO21    ---------> SDA
GPIO22    ---------> SCL
3.3V      ---------> VCC
GND       ---------> GND
```

## 编译和上传

### 前提条件

- [PlatformIO](https://platformio.org/) CLI或IDE扩展

### 命令

```bash
# 编译
pio run

# 通过USB上传
pio run --target upload

# 通过OTA上传（首次USB上传后）
pio run -e ota --target upload

# 监控串口输出
pio device monitor

# 清理编译
pio run --target clean
```

## OTA（空中更新）

首次USB上传后，您可以无线更新固件。

### 要求

- ESP32已连接到您的WiFi网络（非AP模式）
- 计算机在同一网络中

### 使用方法

```bash
# 使用mDNS主机名
pio run -e ota --target upload

# 使用IP地址（如果mDNS不工作）
pio run -e ota --target upload --upload-port 192.168.x.x
```

### 配置

`src/config.h`中的OTA设置：

| 设置 | 默认值 | 描述 |
|------|--------|------|
| `OTA_HOSTNAME` | `cardreader` | mDNS名称（`cardreader.local`） |
| `OTA_PASSWORD` | `ota_secret_123` | 认证密码 |
| `OTA_PORT` | `3232` | OTA服务器端口 |

密码必须在`src/config.h`和`platformio.ini`中保持一致。

### 行为

- OTA仅在站点模式下激活（AP模式下禁用）
- 更新期间状态LED点亮
- 成功更新后设备自动重启
- 读卡器在闪存写入开始前继续工作

## Web面板

### 访问

- **站点模式：** `http://<设备IP>`（在串口监视器中查看IP）
- **AP模式：** `http://192.168.4.1`

### 默认凭据

| 设置 | 值 |
|------|-----|
| 用户名 | `admin` |
| 密码 | `admin123` |

### 功能

- 查看系统状态（WiFi、卡片、门）
- 配置门解锁时间（1-30秒）
- 添加/删除卡片及每扇门的访问权限
- 卡片学习模式（在读卡器上扫描卡片以获取ID）
- 测试门解锁
- 配置WiFi凭据

## 初始设置

1. **开机** - 如果未配置WiFi，设备启动进入AP模式
2. **连接到AP** - SSID：`CardReader-Setup`，密码：`cardreader123`
3. **打开Web面板** - 导航到`http://192.168.4.1`
4. **配置WiFi** - 输入您的网络凭据
5. **重启** - 设备连接到您的WiFi
6. **访问面板** - 使用串口监视器中显示的设备IP

## API端点

| 端点 | 方法 | 描述 |
|------|------|------|
| `/` | GET | Web面板HTML |
| `/api/status` | GET | 系统状态JSON |
| `/api/config` | GET/POST | 门时间设置 |
| `/api/wifi` | POST | 保存WiFi凭据 |
| `/api/cards` | GET/POST/DELETE | 卡片管理 |
| `/api/learn/1` | POST | 在读卡器1上开始学习 |
| `/api/learn/2` | POST | 在读卡器2上开始学习 |
| `/api/learn/status` | GET | 学习模式状态 |
| `/api/learn/cancel` | POST | 取消学习模式 |
| `/api/test/door1` | POST | 测试解锁门1 |
| `/api/test/door2` | POST | 测试解锁门2 |

## 配置

所有设置在`src/config.h`中：

### Web认证
```cpp
#define WEB_USERNAME "admin"
#define WEB_PASSWORD "admin123"
```

### WiFi AP模式
```cpp
#define AP_SSID "CardReader-Setup"
#define AP_PASSWORD "cardreader123"
#define WIFI_CONNECT_TIMEOUT 10000  // 10秒
```

### 运行参数
```cpp
#define LEARNING_MODE_TIMEOUT 30000  // 30秒
#define MAX_CARDS 100
```

## 存储

使用ESP32 NVS（非易失性存储）：

| 命名空间 | 数据 |
|----------|------|
| `wifi` | SSID、密码 |
| `doors` | 解锁时间 |
| `cards` | 卡片数据库（最多100张） |

## 故障排除

| 问题 | 解决方案 |
|------|----------|
| 找不到AP | 查找`CardReader-Setup`网络 |
| 未检测到卡片 | 检查RDM6300接线（TX到GPIO16/17） |
| 门无法解锁 | 验证继电器接线，检查卡片权限 |
| WiFi无法连接 | 确保是2.4GHz网络（ESP32不支持5GHz） |
| OTA上传失败 | 检查是否在同一网络，验证密码，尝试使用IP而非mDNS |
| OTA："Auth Failed" | config.h和platformio.ini之间密码不匹配 |

## 内存使用

```
RAM:   16.5%（320KB中的54KB）
Flash: 50.7%（1.9MB中的997KB）
```

## 许可证

MIT
