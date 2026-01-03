🌍 **Langue:** [English](README.md) | [Español](README_ES.md) | [中文](README_ZH.md) | [Deutsch](README_DE.md) | [Français](README_FR.md) | [Português](README_PT.md) | [Polski](README_PL.md)

---

# Système de Contrôle d'Accès à Double Lecteur de Cartes RFID

Système de contrôle d'accès basé sur ESP32 avec deux lecteurs de cartes RFID pour la gestion de deux portes. Comprend un panneau d'administration web, une configuration WiFi avec repli en mode AP et des mises à jour de firmware OTA.

## Fonctionnalités

- Deux lecteurs de cartes RFID RDM6300 125KHz
- Contrôle d'accès indépendant pour chaque porte avec durée de déverrouillage configurable
- Écran OLED de statut affichant l'adresse IP et l'état des portes
- Panneau de gestion web avec authentification
- Mode d'apprentissage des cartes via interface web
- Mode station WiFi avec repli automatique en mode AP pour la configuration
- Mises à jour de firmware par voie aérienne (OTA)

## Exigences Matérielles

| Composant | Quantité | Notes |
|-----------|----------|-------|
| Carte ESP32 Dev | 1 | Tout ESP32 avec 4Mo de flash |
| Lecteur RFID RDM6300 | 2 | Lecteurs 125KHz |
| Écran OLED SSD1306 | 1 | 128x64 I2C (0,96") |
| Module Relais | 2 | Pour serrures électromagnétiques |
| Serrure Électromagnétique | 2 | 12V recommandé |
| Alimentation | 1 | 12V pour serrures, 5V/3.3V pour ESP32 |

### Configuration des Broches

| Broche ESP32 | Fonction | Notes |
|--------------|----------|-------|
| GPIO16 | RX Lecteur 1 | Connecter au TX du RDM6300 |
| GPIO17 | RX Lecteur 2 | Connecter au TX du RDM6300 |
| GPIO18 | Serrure Porte 1 | LOW = déverrouillée |
| GPIO19 | Serrure Porte 2 | LOW = déverrouillée |
| GPIO21 | OLED SDA | Données I2C |
| GPIO22 | OLED SCL | Horloge I2C |
| GPIO2 | LED de Statut | LED intégrée |

### Brochage du Module RDM6300

```
+---------------------------+
|       Module RDM6300      |
|                           |
|  P1          P2       P3  |
| [TX RX]   [ANT1 ANT2] [+5V GND]
|                           |
+---------------------------+

P1: Communication    P2: Antenne    P3: Alimentation
  1 - TX               1 - ANT1       1 - VCC (+5V)
  2 - RX (non utilisé) 2 - ANT2       2 - GND
```

Note : Connectez l'antenne bobine fournie à ANT1 et ANT2 (la polarité n'a pas d'importance).

### Câblage

```
ESP32                Lecteur RDM6300 1
-----                -----------------
GPIO16 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Lecteur RDM6300 2
-----                -----------------
GPIO17 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Module Relais (par porte)
-----                -------------------------
GPIO18/19 ---------> IN
GND       ---------> GND

ESP32                Écran OLED SSD1306 (128x64)
-----                ---------------------------
GPIO21    ---------> SDA
GPIO22    ---------> SCL
3.3V      ---------> VCC
GND       ---------> GND
```

## Compilation et Téléversement

### Prérequis

- [PlatformIO](https://platformio.org/) CLI ou extension IDE

### Commandes

```bash
# Compiler
pio run

# Téléverser via USB
pio run --target upload

# Téléverser via OTA (après le téléversement USB initial)
pio run -e ota --target upload

# Surveiller la sortie série
pio device monitor

# Nettoyer la compilation
pio run --target clean
```

## OTA (Mises à Jour par Voie Aérienne)

Après le téléversement USB initial, vous pouvez mettre à jour le firmware sans fil.

### Exigences

- ESP32 connecté à votre réseau WiFi (pas en mode AP)
- Ordinateur sur le même réseau

### Utilisation

```bash
# Avec le nom d'hôte mDNS
pio run -e ota --target upload

# Avec l'adresse IP (si mDNS ne fonctionne pas)
pio run -e ota --target upload --upload-port 192.168.x.x
```

### Configuration

Paramètres OTA dans `src/config.h` :

| Paramètre | Par Défaut | Description |
|-----------|------------|-------------|
| `OTA_HOSTNAME` | `cardreader` | Nom mDNS (`cardreader.local`) |
| `OTA_PASSWORD` | `ota_secret_123` | Mot de passe d'authentification |
| `OTA_PORT` | `3232` | Port du serveur OTA |

Le mot de passe doit correspondre dans `src/config.h` et `platformio.ini`.

### Comportement

- OTA n'est actif qu'en mode Station (désactivé en mode AP)
- La LED de statut s'allume pendant la mise à jour
- L'appareil redémarre automatiquement après une mise à jour réussie
- Les lecteurs de cartes continuent de fonctionner jusqu'au début de l'écriture flash

## Panneau Web

### Accès

- **Mode Station :** `http://<ip-appareil>` (vérifier l'IP dans le moniteur série)
- **Mode AP :** `http://192.168.4.1`

### Identifiants par Défaut

| Paramètre | Valeur |
|-----------|--------|
| Nom d'utilisateur | `admin` |
| Mot de passe | `admin123` |

### Fonctionnalités

- Voir le statut du système (WiFi, cartes, portes)
- Configurer la durée de déverrouillage des portes (1-30 secondes)
- Ajouter/supprimer des cartes avec permissions d'accès par porte
- Mode d'apprentissage des cartes (scanner la carte sur le lecteur pour capturer l'ID)
- Tester le déverrouillage des portes
- Configurer les identifiants WiFi

## Configuration Initiale

1. **Mise sous tension** - L'appareil démarre en mode AP si aucun WiFi n'est configuré
2. **Se connecter à l'AP** - SSID : `CardReader-Setup`, Mot de passe : `cardreader123`
3. **Ouvrir le panneau web** - Naviguer vers `http://192.168.4.1`
4. **Configurer le WiFi** - Entrer les identifiants de votre réseau
5. **Redémarrer** - L'appareil se connecte à votre WiFi
6. **Accéder au panneau** - Utiliser l'IP de l'appareil affichée dans le moniteur série

## Points de Terminaison API

| Point de Terminaison | Méthode | Description |
|---------------------|---------|-------------|
| `/` | GET | HTML du panneau web |
| `/api/status` | GET | Statut système JSON |
| `/api/config` | GET/POST | Paramètres de temps des portes |
| `/api/wifi` | POST | Sauvegarder les identifiants WiFi |
| `/api/cards` | GET/POST/DELETE | Gestion des cartes |
| `/api/learn/1` | POST | Démarrer l'apprentissage sur lecteur 1 |
| `/api/learn/2` | POST | Démarrer l'apprentissage sur lecteur 2 |
| `/api/learn/status` | GET | Statut du mode apprentissage |
| `/api/learn/cancel` | POST | Annuler le mode apprentissage |
| `/api/test/door1` | POST | Tester le déverrouillage porte 1 |
| `/api/test/door2` | POST | Tester le déverrouillage porte 2 |

## Configuration

Tous les paramètres dans `src/config.h` :

### Authentification Web
```cpp
#define WEB_USERNAME "admin"
#define WEB_PASSWORD "admin123"
```

### Mode AP WiFi
```cpp
#define AP_SSID "CardReader-Setup"
#define AP_PASSWORD "cardreader123"
#define WIFI_CONNECT_TIMEOUT 10000  // 10 secondes
```

### Paramètres Opérationnels
```cpp
#define LEARNING_MODE_TIMEOUT 30000  // 30 secondes
#define MAX_CARDS 100
```

## Stockage

Utilise ESP32 NVS (Non-Volatile Storage) :

| Espace de Noms | Données |
|----------------|---------|
| `wifi` | SSID, mot de passe |
| `doors` | Durées de déverrouillage |
| `cards` | Base de données des cartes (max. 100) |

## Dépannage

| Problème | Solution |
|----------|----------|
| AP introuvable | Chercher le réseau `CardReader-Setup` |
| Carte non détectée | Vérifier le câblage RDM6300 (TX vers GPIO16/17) |
| La porte ne se déverrouille pas | Vérifier le câblage du relais, vérifier les permissions de la carte |
| WiFi ne se connecte pas | S'assurer que c'est un réseau 2,4GHz (ESP32 ne supporte pas 5GHz) |
| Téléversement OTA échoué | Vérifier le même réseau, vérifier le mot de passe, essayer l'IP au lieu de mDNS |
| OTA : "Auth Failed" | Mot de passe différent entre config.h et platformio.ini |

## Utilisation Mémoire

```
RAM:   16,5% (54Ko sur 320Ko)
Flash: 50,7% (997Ko sur 1,9Mo)
```

## Licence

MIT
