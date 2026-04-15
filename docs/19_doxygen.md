# 19. Doxygen — Documentation automatique

## Qu'est-ce que Doxygen ?

Doxygen est un outil qui génère automatiquement de la **documentation
HTML** à partir des commentaires dans le code source C.
Code source + commentaires Doxygen
│
▼
doxygen Doxyfile
│
▼
docs/doxygen/html/index.html

## Installation

```bash
sudo apt install doxygen graphviz -y
doxygen --version
# 1.9.1
```

## Génération

```bash
# Via Makefile
make docs

# Ouvrir dans le navigateur Windows
explorer.exe docs/doxygen/html/index.html
```

## Syntaxe des commentaires

### Fichier
```c
/**
 * @file    gpio.h
 * @brief   Driver GPIO — LEDs PD12-PD15 STM32F407 Discovery
 * @author  z_benakka193
 * @version v1.4.6
 */
```

### Fonction sans paramètres
```c
/**
 * @brief  Initialiser les GPIOs pour les LEDs PD12-PD15
 * @retval None
 * @note   Active le clock GPIOD et configure PD12-PD15 en sortie
 */
void gpio_init(void);
```

### Fonction avec paramètres
```c
/**
 * @brief  Attendre un délai en millisecondes
 * @param  ms  Nombre de millisecondes à attendre
 * @retval None
 * @note   Fonction bloquante basée sur tick_counter
 */
void delay_ms(uint32_t ms);
```

### Fonction avec valeur de retour
```c
/**
 * @brief  Retourner le nombre de ticks depuis le démarrage
 * @retval uint32_t  Nombre de millisecondes écoulées
 */
uint32_t systick_get_tick(void);
```

### Groupe de registres
```c
/** @defgroup GPIO_Registers Registres GPIO
 *  @{
 */
#define GPIOD_BASE  0x40020C00UL  /**< Adresse base GPIOD */
#define GPIOD_MODER (*(volatile uint32_t *)(GPIOD_BASE + 0x00UL)) /**< Mode Register */
/** @} */
```

## Tags Doxygen essentiels

| Tag | Description |
|-----|-------------|
| `@file` | Description du fichier |
| `@brief` | Description courte |
| `@param` | Paramètre de la fonction |
| `@retval` | Valeur de retour |
| `@note` | Note importante |
| `@warning` | Avertissement |
| `@author` | Auteur |
| `@version` | Version |
| `@defgroup` | Définir un groupe |
| `@{` / `@}` | Début/fin de groupe |

## Configuration — Doxyfile
PROJECT_NAME    = "STM32F407 LED Blink"
PROJECT_NUMBER  = v1.4.6
PROJECT_BRIEF   = "Bare-metal STM32F407 embedded C project"
INPUT           = src/ include/
OUTPUT_DIRECTORY = docs/doxygen
EXTRACT_ALL     = YES
RECURSIVE       = YES
HAVE_DOT        = YES

## Résultat
docs/doxygen/html/
├── index.html        ← page principale
├── gpio_8h.html      ← documentation gpio.h
├── systick_8h.html   ← documentation systick.h
├── uart_8h.html      ← documentation uart.h
├── button_8h.html    ← documentation button.h
└── ...

## Ouvrir dans le navigateur

```bash
# Depuis WSL
explorer.exe docs/doxygen/html/index.html
```

## Bénéfices

| Sans Doxygen | Avec Doxygen |
|--------------|--------------|
| Lire le code source | Navigation HTML intuitive |
| Recherche manuelle | Recherche intégrée |
| Pas de graphes | Graphes d'appels automatiques |
| Doc obsolète | Toujours synchronisée avec le code |
