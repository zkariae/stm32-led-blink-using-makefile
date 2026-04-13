# 13. Screen — Moniteur série UART sous WSL

## Qu'est-ce que screen ?

`screen` est un multiplexeur de terminal Linux qui permet entre autres
d'ouvrir une connexion série sur un port COM pour visualiser les logs
UART d'un microcontrôleur.

## Installation

```bash
sudo apt install screen -y
```

## Configuration usbipd (WSL)

Sous WSL, les périphériques USB Windows ne sont pas accessibles
directement. Il faut les partager via **usbipd**.

### 1. Identifier les périphériques USB

```powershell
# Dans PowerShell
usbipd list
```

Résultat exemple :
BUSID  VID:PID    DEVICE                          STATE
1-3    0483:374b  ST-Link Debug                   Attached
3-4    0403:6001  USB Serial Converter            Not shared

### 2. Partager le port série (PowerShell admin)

```powershell
# Dans PowerShell administrateur
usbipd bind --busid 3-4
usbipd attach --wsl --busid 3-4
```

### 3. Vérifier le port dans WSL

```bash
ls /dev/ttyUSB*
# /dev/ttyUSB0
```

### 4. Permissions

```bash
sudo usermod -a -G plugdev $USER
sudo chmod 666 /dev/ttyUSB0
```

## Utilisation de screen

```bash
screen /dev/ttyUSB0 115200
```

Appuyez sur **RESET** sur la carte STM32 pour voir les messages.

## Résultat attendu
=== STM32F407 LED Blink ===
SysTick + UART initialized
[0] LED GREEN ON
[0] LED ORANGE ON
[0] LED RED ON
[0] LED BLUE ON
[1] LED GREEN ON
...

## Commandes screen essentielles

| Commande | Action |
|----------|--------|
| `Ctrl+A` puis `K` puis `Y` | Quitter screen |
| `Ctrl+A` puis `D` | Détacher (session en arrière-plan) |
| `Ctrl+A` puis `?` | Afficher l'aide |
| `Ctrl+A` puis `C` | Ouvrir un nouveau terminal |
| `screen -ls` | Lister les sessions actives |
| `screen -r` | Reprendre une session détachée |

## Correspondance ports Windows ↔ WSL

| Windows | WSL | Description |
|---------|-----|-------------|
| COM4 | /dev/ttyUSB0 | Convertisseur USB-TTL (UART) |
| ST-Link | /dev/ttyACM0 | ST-Link debug + flash |

## Résumé commandes complètes

```bash
# 1. PowerShell admin — partager le port
usbipd bind --busid 3-4
usbipd attach --wsl --busid 3-4

# 2. WSL — vérifier et ouvrir
ls /dev/ttyUSB*
screen /dev/ttyUSB0 115200

# 3. Quitter screen
Ctrl+A → K → Y
```
