# 3. Structure du projet

## Arborescence complètestm32-led-blink-using-mikefile/
│
├── Makefile                     ← Build system principal
├── README.md                    ← Description du projet
├── .gitignore                   ← Exclusion build/ *.o *.d *.elf *.hex
│
├── src/                         ← Fichiers sources
│   ├── main.c                   ← Point d'entrée — boucle blink
│   ├── gpio.c                   ← Driver GPIO bare-metal
│   └── startup_stm32f407.s      ← Vecteurs + Reset_Handler (assembleur)
│
├── include/                     ← Headers
│   └── gpio.h                   ← Interface driver GPIO + adresses registres
│
├── linker/                      ← Scripts de linkage
│   └── STM32F407VGTx.ld         ← Carte mémoire + sections
│
├── docs/                        ← Documentation (ce dossier)
│   ├── README.md                ← Index de la documentation
│   ├── 01_overview.md           ← Vue d'ensemble
│   ├── 02_environment.md        ← Installation environnement
│   ├── 03_project_structure.md  ← Ce fichier
│   ├── 04_makefile.md           ← Makefile détaillé
│   ├── 05_startup.md            ← Startup file
│   ├── 06_linker.md             ← Linker script
│   ├── 07_gpio_driver.md        ← Driver GPIO
│   ├── 08_build_flash.md        ← Build et Flash
│   ├── 09_debugging.md          ← Débogage
│   └── 10_git_workflow.md       ← Workflow Git
│
└── build/                       ← Généré par make — ignoré par git
├── obj/                     ← Fichiers objets
│   ├── main.o
│   ├── gpio.o
│   ├── startup_stm32f407.o
│   ├── main.d               ← Dépendances auto-générées
│   └── gpio.d
└── bin/                     ← Binaires finaux
├── led_blink.elf        ← ELF avec symboles de debug
├── led_blink.hex        ← Intel HEX pour le flash
└── led_blink.map        ← Map file linker

## Rôle de chaque fichier

### src/startup_stm32f407.s
Premier code exécuté après reset. Initialise le stack pointer, copie
`.data` de Flash vers RAM, zérorise `.bss`, puis appelle `main()`.
Contient également la table des vecteurs d'interruption.

### linker/STM32F407VGTx.ld
Définit la carte mémoire (Flash/RAM) et l'organisation des sections
(.isr_vector, .text, .data, .bss). Exporte les symboles utilisés par
le startup file (_estack, _sdata, _edata, _sidata, _sbss, _ebss).

### include/gpio.h
Définit les adresses physiques des registres RCC et GPIOD via des
macros `volatile uint32_t *`. Déclare l'interface du driver GPIO.

### src/gpio.c
Implémente le driver GPIO : activation du clock, configuration des
pins en sortie, fonctions on/off/toggle des LEDs.

### src/main.c
Appelle `gpio_init()` puis boucle infinie allumant/éteignant les 4
LEDs séquentiellement avec un délai par comptage.

### Makefile
Orchestre toute la compilation : découverte automatique des sources,
génération des objets, linkage, conversion ELF → HEX, flash via OpenOCD.
