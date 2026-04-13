# 15. Système de Logs UART

## Pourquoi un système de logs ?

Dans un projet embarqué complexe avec plusieurs fichiers source,
il est difficile de savoir **d'où vient un message UART**.
Un système de logs ajoute automatiquement le **fichier source**
et le **numéro de ligne** à chaque message.
Sans logs :
GREEN ON
Button pressed !
Avec logs :
[DBG]  [src/main.c:33]    GREEN ON tick=0
[INFO] [src/button.c:45]  Button pressed !
[DBG]  [src/button.c:46]  Speed = 2

## Niveaux de log

| Niveau | Macro | Usage |
|--------|-------|-------|
| 0 | `LOG_DEBUG` | Développement — messages détaillés |
| 1 | `LOG_INFO` | Informations importantes |
| 2 | `LOG_WARN` | Avertissements |
| 3 | `LOG_ERROR` | Erreurs critiques |

## Filtrage des messages

```c
/* Dans include/log.h — changer le niveau pour filtrer */

#define LOG_LEVEL_CURRENT  LOG_LEVEL_DEBUG   /* Affiche tout */
#define LOG_LEVEL_CURRENT  LOG_LEVEL_INFO    /* Affiche INFO + WARN + ERROR */
#define LOG_LEVEL_CURRENT  LOG_LEVEL_WARN    /* Affiche WARN + ERROR */
#define LOG_LEVEL_CURRENT  LOG_LEVEL_ERROR   /* Affiche seulement ERROR */
```

## Macros disponibles

```c
LOG_DEBUG("Message")              /* [DBG]  [fichier:ligne] Message */
LOG_INFO("Message")               /* [INFO] [fichier:ligne] Message */
LOG_WARN("Message")               /* [WARN] [fichier:ligne] Message */
LOG_ERROR("Message")              /* [ERR]  [fichier:ligne] Message */
LOG_DEBUG_INT("valeur =", 42)     /* [DBG]  [fichier:ligne] valeur =42 */
```

## Implémentation — include/log.h

```c
#define LOG_INFO(msg) \
    do { \
        if (LOG_LEVEL_CURRENT <= LOG_LEVEL_INFO) { \
            uart_send_string("[INFO] ["); \
            uart_send_string(__FILE__); \
            uart_send_string(":"); \
            uart_send_int(__LINE__); \
            uart_send_string("] "); \
            uart_send_string(msg); \
            uart_send_string("\r\n"); \
        } \
    } while(0)
```

## Variables spéciales C utilisées

| Variable | Description |
|----------|-------------|
| `__FILE__` | Nom du fichier source courant |
| `__LINE__` | Numéro de ligne courant |
| `__FUNCTION__` | Nom de la fonction courante |

## Utilisation dans le projet

```c
/* main.c */
#include "log.h"

void button_callback(void)
{
    led_speed = (led_speed % 4) + 1;
    LOG_INFO("Button pressed !");           /* [INFO] [src/main.c:12] Button pressed ! */
    LOG_DEBUG_INT("Speed = ", led_speed);   /* [DBG]  [src/main.c:13] Speed = 2 */
}

int main(void)
{
    LOG_INFO("=== STM32F407 LED Blink ===");
    LOG_DEBUG_INT("GREEN ON tick=", tick);
    LOG_DEBUG_INT("ORANGE ON tick=", tick);
    LOG_DEBUG_INT("RED ON tick=", tick);
    LOG_DEBUG_INT("BLUE ON tick=", tick);
}
```

## Résultat dans screen
[INFO] [src/main.c:25] === STM32F407 LED Blink ===
[INFO] [src/main.c:26] Press USER button to change speed
[DBG]  [src/main.c:33] GREEN ON tick=0
[DBG]  [src/main.c:39] ORANGE ON tick=0
[DBG]  [src/main.c:45] RED ON tick=0
[DBG]  [src/main.c:51] BLUE ON tick=0
[INFO] [src/main.c:12] Button pressed !
[DBG]  [src/main.c:13] Speed = 2

## Avantages en projet complexe

- **Tracking** : savoir exactement d'où vient chaque message
- **Filtrage** : changer `LOG_LEVEL_CURRENT` pour réduire les messages
- **Zéro overhead** : les macros désactivées sont optimisées par le compilateur
- **Standard** : même principe que `printf` avec `__FILE__` et `__LINE__`
