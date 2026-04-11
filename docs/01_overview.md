# 1. Vue d'ensemble du projet

## Objectif

Ce projet implémente un firmware **bare-metal** pour la carte STM32F407VGT
Discovery permettant de faire clignoter séquentiellement les 4 LEDs onboard
(PD12 à PD15) **sans HAL, sans CMSIS, sans framework externe**.

Tout est écrit à la main :
- Accès direct aux registres périphériques
- Startup file en assembleur ARM
- Linker script personnalisé
- Makefile complet

## Caractéristiques techniques

| Paramètre | Valeur |
|-----------|--------|
| Microcontrôleur | STM32F407VGTx — Cortex-M4 @ 168 MHz |
| Mémoire Flash | 1 MB @ 0x08000000 |
| Mémoire RAM | 192 KB @ 0x20000000 |
| LED verte | PD12 |
| LED orange | PD13 |
| LED rouge | PD14 |
| LED bleue | PD15 |
| Toolchain | arm-none-eabi-gcc 15.2.1 |
| Build system | GNU Make 4.4.1 |
| Flasher | OpenOCD 0.12.0 xPack |
| Taille firmware | 264 bytes |

## Architecture du système┌─────────────────────────────────────────────┐
│           STM32F407VGT Discovery             │
│                                              │
│  ┌──────────┐    ┌──────────────────────┐   │
│  │  Cortex  │    │   Périphériques       │   │
│  │   M4     │───▶│   RCC   : 0x40023800 │   │
│  │ 168 MHz  │    │   GPIOD : 0x40020C00 │   │
│  └──────────┘    └──────────────────────┘   │
│       │                    │                 │
│  ┌────▼─────┐    ┌─────────▼────────────┐   │
│  │  Flash   │    │   LEDs PD12-PD15      │   │
│  │  1 MB    │    │   🟢 🟠 🔴 🔵        │   │
│  └──────────┘    └──────────────────────┘   │
└─────────────────────────────────────────────┘

## Séquence de démarrageReset
│
▼
startup_stm32f407.s
│  1. Initialiser SP = _estack (0x20030000)
│  2. Copier .data FLASH → RAM
│  3. Zéroiser .bss RAM
│
▼
main()
│  1. gpio_init() — configurer PD12-PD15 en sortie
│  2. Boucle infinie — clignoter les LEDs
│
▼
while(1)
│  PD12 ON → delay → PD12 OFF
│  PD13 ON → delay → PD13 OFF
│  PD14 ON → delay → PD14 OFF
└  PD15 ON → delay → PD15 OFF → retour début

## Valeur ajoutée pédagogique

Ce projet démontre :
- Comment fonctionne un Makefile pour embedded C
- Ce que fait un IDE comme Eclipse en coulisses
- La structure mémoire d'un microcontrôleur ARM
- L'accès direct aux registres périphériques
- Le workflow Git professionnel avec branches et MR
