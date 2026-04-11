# 6. Linker script — STM32F407VGTx.ld

## Rôle du linker script

Le linker script définit :
- La **carte mémoire** du microcontrôleur (Flash, RAM)
- L'**organisation des sections** dans la mémoire
- Les **symboles exportés** vers le code (startup file)

## Point d'entrée

```ld
ENTRY(Reset_Handler)
```

Définit le point d'entrée du programme pour les outils de debug.

## Stack Pointer initial

```ld
_estack = ORIGIN(RAM) + LENGTH(RAM);
```

`_estack` = `0x20000000 + 192*1024` = `0x20030000`

Le stack grandit vers le bas depuis la fin de la RAM.

## Carte mémoire MEMORY

```ld
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 192K
}
```

| Région | Accès | Origine | Taille |
|--------|-------|---------|--------|
| FLASH | r=lecture, x=exécution | 0x08000000 | 1024 KB |
| RAM | r=lecture, w=écriture, x=exécution | 0x20000000 | 192 KB |

## Sections SECTIONS

### .isr_vector — Table des vecteurs (doit être en premier)

```ld
.isr_vector :
{
    . = ALIGN(4);
    KEEP(*(.isr_vector))    ← Forcer la présence malgré --gc-sections
    . = ALIGN(4);
} > FLASH
```

> **`KEEP()`** est essentiel ! Avec `--gc-sections`, le linker
> supprimerait la table des vecteurs car elle n'est pas "appelée"
> par le code. `KEEP()` force sa présence.

### .text — Code et constantes

```ld
.text :
{
    . = ALIGN(4);
    *(.text.Reset_Handler)    ← Reset_Handler en premier
    *(.text.HardFault_Handler)
    *(.text)                  ← Tout le reste du code
    *(.text*)
    *(.rodata)                ← Constantes (const)
    *(.rodata*)
    . = ALIGN(4);
    _etext = .;               ← Symbole fin du code
} > FLASH
```

### .data — Variables initialisées

```ld
_sidata = LOADADDR(.data);    ← Adresse source en Flash
.data :
{
    . = ALIGN(4);
    _sdata = .;               ← Début en RAM
    *(.data)
    *(.data*)
    . = ALIGN(4);
    _edata = .;               ← Fin en RAM
} > RAM AT > FLASH            ← Stocké en Flash, exécuté en RAM
```

> **`AT > FLASH`** signifie : la section `.data` est **stockée**
> en Flash (après `.text`) mais **mappée** en RAM. Le startup
> la copie de Flash vers RAM au démarrage.
>
> `_sidata = LOADADDR(.data)` donne l'adresse en Flash où les
> données sont stockées.

### .bss — Variables non initialisées

```ld
.bss :
{
    . = ALIGN(4);
    _sbss = .;
    __bss_start__ = _sbss;
    *(.bss)
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
    __bss_end__ = _ebss;
} > RAM
```

Les variables `.bss` n'occupent pas de place en Flash — elles
sont zérorisées en RAM par le startup au démarrage.

## Symboles exportés

| Symbole | Valeur | Utilisé par |
|---------|--------|-------------|
| `_estack` | 0x20030000 | startup → initialiser SP |
| `_sdata` | 0x20000000 | startup → début copie .data en RAM |
| `_edata` | 0x20000000 | startup → fin copie .data en RAM |
| `_sidata` | 0x08000108 | startup → source .data en Flash |
| `_sbss` | 0x20000000 | startup → début zéroisation .bss |
| `_ebss` | 0x20000000 | startup → fin zéroisation .bss |

## Map file

Le linker génère un fichier `.map` utile pour analyser
l'utilisation mémoire :

```bash
cat build/bin/led_blink.map | grep -E "\.text|\.data|\.bss"
```

## Carte mémoire finale du projet
Flash (0x08000000)                    RAM (0x20000000)
┌─────────────────────┐               ┌──────────────────┐
│ 0x08000000          │               │ 0x20000000       │
│  .isr_vector (64B)  │               │  .data (0B)      │
│  Table vecteurs     │    copie →    │  .bss  (0B)      │
├─────────────────────┤               │                  │
│  .text (264B)       │               │                  │
│  Reset_Handler      │               │                  │
│  gpio_init          │               │                  │
│  gpio_led_on/off    │               │                  │
│  main + delay       │               │                  │
├─────────────────────┤               │                  │
│  .data source (0B)  │               │  Stack ↓         │
│  (vide ici)         │               │ 0x20030000 (_estack)
└─────────────────────┘               └──────────────────┘
