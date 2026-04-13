# 2. Installation de l'environnement

## Outils requis

| Outil | Version | Rôle |
|-------|---------|------|
| GNU Make | 4.4.1 | Système de build |
| arm-none-eabi-gcc | 15.2.1 | Compilateur ARM |
| OpenOCD | 0.12.0 xPack | Flash + debug |
| Git | 2.x | Gestion de version |

## Installation sur Windows

### 1. GNU Make via Cygwin64

1. Télécharger `setup-x86_64.exe` sur https://cygwin.com
2. Dans la sélection des paquets, chercher `make`
3. Sélectionner `make 4.4.1-1` dans la catégorie **Devel**
4. Ajouter `C:\cygwin64\bin` au PATH Windows

```cmdVérification
make --version
GNU Make 4.4.1 Built for x86_64-pc-cygwin

### 2. ARM GCC Toolchain

Installé via **STM32CubeCLT 1.21.0** de ST Microelectronics.
Path : `C:\ST\STM32CubeCLT_1.21.0\GNU-tools-for-STM32\bin`

```cmdarm-none-eabi-gcc --version
arm-none-eabi-gcc 15.2.1 20251203

### 3. OpenOCD xPack

```cmdopenocd --version
xPack Open On-Chip Debugger 0.12.0+dev-02228

### 4. Variables d'environnement PATHC:\cygwin64\bin
C:\ST\STM32CubeCLT_1.21.0\GNU-tools-for-STM32\bin
C:\xpack-openocd\bin

## Vérification complète

```bashmake --version            # GNU Make 4.4.1
arm-none-eabi-gcc --version  # 15.2.1
openocd --version         # 0.12.0+dev
git --version             # 2.x

---

## Alternative — WSL (Windows Subsystem for Linux)

### Installation WSL Ubuntu

```powershell
# Dans PowerShell administrateur
wsl --install -d Ubuntu
```

### Installation des outils sous WSL

```bash
# Mettre à jour les paquets
sudo apt update && sudo apt upgrade -y

# ARM GCC Toolchain
sudo apt install gcc-arm-none-eabi -y

# GNU Make
sudo apt install make -y

# OpenOCD
sudo apt install openocd -y

# Git
sudo apt install git -y

# Vérification
make --version
arm-none-eabi-gcc --version
openocd --version
```

### Accès USB depuis WSL (usbipd)

Le ST-Link est un périphérique USB — il faut le partager depuis Windows vers WSL :

```powershell
# Dans PowerShell administrateur — installer usbipd
winget install usbipd

# Lister les périphériques USB
usbipd list

# Attacher le ST-Link à WSL (remplacer X-X par le BUSID du ST-Link)
usbipd attach --wsl --busid X-X
```

```bash
# Dans WSL — vérifier que le ST-Link est visible
lsusb | grep STMicro

# Permissions USB
sudo chmod 666 /dev/bus/usb/*/*
```

### Avantages WSL vs Windows natif

| Critère | Windows | WSL Ubuntu |
|---------|---------|------------|
| `make flash` | PowerShell séparé | Directement ✅ |
| Syntaxe bash | Limitée | Native ✅ |
| OpenOCD PATH | Manuel | Automatique ✅ |
| Chemins fichiers | Backslash `\` | Slash `/` ✅ |
| Scripts shell | Non supportés | Supportés ✅ |

### Résultat avec WSL
$ make flash
[FLASH] Flashing led_blink.hex via OpenOCD...
** Programming Started **
** Programming Finished **
** Verify Started **
** Verified OK **
** Resetting Target **
