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
