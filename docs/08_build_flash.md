# 8. Build et Flash

## Procédure de build

### Build release

```bash
make
```

Sortie attendue :
[INFO] Build mode : RELEASE
[CC]   src/gpio.c
[CC]   src/main.c
[AS]   src/startup_stm32f407.s
[LD]   build/bin/led_blink.elf
[HEX]  build/bin/led_blink.hex
text    data     bss     dec     hex filename
264       0       0     264     108 build/bin/led_blink.elf

### Build debug

```bash
make BUILD=debug
```

Sortie attendue :
[INFO] Build mode : DEBUG
[CC]   src/gpio.c
[CC]   src/main.c
[AS]   src/startup_stm32f407.s
[LD]   build/bin/led_blink.elf
[HEX]  build/bin/led_blink.hex

### Nettoyer

```bash
make clean
# [CLEAN] Removing build directory...
```

### Afficher l'utilisation mémoire

```bash
make size
#    text    data     bss     dec     hex filename
#     264       0       0     264     108 build/bin/led_blink.elf
```

## Connexion hardware

Branchez le câble **mini-USB** sur le port **CN1 (ST-Link)** de la carte :
STM32F407 Discovery
┌─────────────────────────────────┐
│                                 │
│  [CN1 USB ST-LINK]  [CN5 USB]   │
│   ↑ Brancher ici                │
└─────────────────────────────────┘

> **Attention** : brancher sur CN5 (USB User) ne permet pas
> le flash via ST-Link.

## Procédure de flash

### Via make (recommandé)

```bash
make flash
```

### Via OpenOCD directement (PowerShell)

```powershell
openocd -f interface/stlink.cfg `
        -f target/stm32f4x.cfg `
        -c "program build/bin/led_blink.hex verify reset exit"
```

### Via OpenOCD avec effacement complet (Git Bash)

```bash
openocd -f interface/stlink.cfg \
        -f target/stm32f4x.cfg \
        -c "init" \
        -c "reset init" \
        -c "flash write_image erase build/bin/led_blink.hex" \
        -c "reset run" \
        -c "exit"
```

Sortie attendue :
** Programming Started **
Info : device id = 0x10076413
Info : flash size = 1024 KiB
** Programming Finished **
** Verify Started **
** Verified OK **
** Resetting Target **

## Artefacts générés

| Fichier | Description |
|---------|-------------|
| `build/obj/*.o` | Fichiers objets compilés |
| `build/obj/*.d` | Fichiers de dépendances auto-générés |
| `build/bin/led_blink.elf` | ELF avec symboles de debug |
| `build/bin/led_blink.hex` | Intel HEX pour le flash |
| `build/bin/led_blink.map` | Map file du linker |

## Analyse du binaire

```bash
# Désassemblage complet
arm-none-eabi-objdump -d build/bin/led_blink.elf

# Symboles linker
arm-none-eabi-nm build/bin/led_blink.elf | grep -E "_sdata|_estack|_sbss"

# Sections
arm-none-eabi-objdump -h build/bin/led_blink.elf
```
