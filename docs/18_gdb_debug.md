# 18. GDB — Debug pas à pas

## Architecture
WSL                          STM32F407
┌─────────────────┐          ┌──────────────┐
│  gdb-multiarch  │  SWD     │              │
│  port :3333     │◄────────►│  ST-Link     │
│                 │          │              │
│  OpenOCD        │          └──────────────┘
└─────────────────┘

## Installation

```bash
sudo apt install gdb-multiarch -y
```

## Utilisation

### Terminal 1 — Serveur OpenOCD
```bash
make debug-server
```

### Terminal 2 — Client GDB
```bash
make debug
```

## Commandes GDB essentielles

### Navigation
| Commande | Description |
|----------|-------------|
| `next` | Ligne suivante (sans entrer dans les fonctions) |
| `step` | Ligne suivante (entre dans les fonctions) |
| `continue` | Continuer jusqu'au prochain breakpoint |
| `finish` | Terminer la fonction courante |
| `until N` | Aller jusqu'à la ligne N |

### Breakpoints
| Commande | Description |
|----------|-------------|
| `break main` | Breakpoint sur la fonction main |
| `break src/main.c:34` | Breakpoint sur la ligne 34 |
| `break button_callback` | Breakpoint sur une fonction |
| `info breakpoints` | Lister les breakpoints |
| `delete 1` | Supprimer le breakpoint 1 |
| `disable 1` | Désactiver le breakpoint 1 |

### Variables et mémoire
| Commande | Description |
|----------|-------------|
| `print tick` | Afficher la variable tick |
| `print led_speed` | Afficher led_speed |
| `print/x 0x40023830` | Afficher en hexadécimal |
| `x/4x 0x20000000` | Afficher 4 mots en RAM |
| `set var tick = 0` | Modifier une variable |
| `watch tick` | Watchpoint — s'arrêter si tick change |

### Registres et pile
| Commande | Description |
|----------|-------------|
| `info registers` | Voir tous les registres CPU |
| `backtrace` | Voir la pile d'appels |
| `frame 3` | Aller au frame 3 de la pile |
| `info locals` | Variables locales du frame courant |

## Exemple de session
Breakpoint 1, main () at src/main.c:18
18          uint32_t tick = 0;
(gdb) next
20          gpio_init();
(gdb) next
21          systick_init();
(gdb) break button_callback
Breakpoint 2 at 0x8000238: file src/main.c, line 11.
(gdb) continue
Continuing.
Breakpoint 2, button_callback () at src/main.c:11
11          led_speed = (led_speed % 4) + 1;
(gdb) print led_speed
$1 = 1
(gdb) next
(gdb) print led_speed
$2 = 2
(gdb) backtrace
#0  button_callback () at src/main.c:11
#1  EXTI0_IRQHandler () at src/button.c:57
#2  <signal handler called>
#3  delay_ms (ms=500) at src/systick.c:30
#4  main () at src/main.c:34

## Backtrace — explication
#0  button_callback()        ← on est ici (appui bouton)
#1  EXTI0_IRQHandler()       ← handler interruption EXTI0
#2  <signal handler called>  ← interruption hardware Cortex-M4
#3  delay_ms()               ← main était en attente ici
#4  main()                   ← point de départ

## Quitter GDB
(gdb) quit
