# 11. SysTick — Délai précis 1ms

## Qu'est-ce que le SysTick ?

Le **SysTick** est un timer 24-bit intégré dans tous les Cortex-M.
Il génère une interruption périodique — typiquement toutes les **1ms**
— pour créer un délai précis basé sur l'horloge système.
HSI 16MHz → SysTick reload = 15999 → interruption toutes les 1ms
↓
tick_counter++
↓
delay_ms(500) attend 500 ticks

## Registres SysTick

| Registre | Adresse | Description |
|----------|---------|-------------|
| `SYSTICK_CTRL` | 0xE000E010 | Contrôle : enable, IRQ, clock source |
| `SYSTICK_LOAD` | 0xE000E014 | Valeur de reload (15999 pour 1ms @ 16MHz) |
| `SYSTICK_VAL`  | 0xE000E018 | Valeur courante du compteur |
| `SYSTICK_CALIB`| 0xE000E01C | Calibration |

## Calcul du reload
reload = (SystemClock / 1000) - 1
reload = (16 000 000 / 1000) - 1
reload = 15999 = 0x3E7F

## include/systick.h

```c
#define SYSTICK_BASE    0xE000E010UL
#define SYSTICK_CTRL    (*(volatile uint32_t *)(SYSTICK_BASE + 0x00UL))
#define SYSTICK_LOAD    (*(volatile uint32_t *)(SYSTICK_BASE + 0x04UL))
#define SYSTICK_VAL     (*(volatile uint32_t *)(SYSTICK_BASE + 0x08UL))

#define SYSTICK_CTRL_ENABLE     (1UL << 0)
#define SYSTICK_CTRL_TICKINT    (1UL << 1)
#define SYSTICK_CTRL_CLKSOURCE  (1UL << 2)

#define SYSTEM_CLOCK_HZ    16000000UL
#define SYSTICK_LOAD_1MS   (SYSTEM_CLOCK_HZ / 1000UL - 1UL)

void     systick_init(void);
void     delay_ms(uint32_t ms);
uint32_t systick_get_tick(void);
```

## src/systick.c

```c
static volatile uint32_t tick_counter = 0;

void systick_init(void)
{
    SYSTICK_CTRL = 0;
    SYSTICK_LOAD = SYSTICK_LOAD_1MS;   /* 15999 */
    SYSTICK_VAL  = 0;
    SYSTICK_CTRL = SYSTICK_CTRL_CLKSOURCE |
                   SYSTICK_CTRL_TICKINT   |
                   SYSTICK_CTRL_ENABLE;
}

void SysTick_Handler(void)
{
    tick_counter++;
}

void delay_ms(uint32_t ms)
{
    uint32_t start = tick_counter;
    while ((tick_counter - start) < ms);
}
```

## src/system_stm32f4xx.c

```c
void SystemInit(void)
{
    /* Activer FPU CP10/CP11 */
    (*(volatile uint32_t *)0xE000ED88UL) |= ((3UL << 10*2) | (3UL << 11*2));

    /* Configurer VTOR */
    (*(volatile uint32_t *)0xE000ED08UL) = 0x08000000UL;
}
```

---

## Problèmes rencontrés et solutions

### Problème 1 — NOCP (No Coprocessor) UsageFault

**Symptôme** :
CFSR = 0x00001400
bit 12 = NOCP → accès FPU sans activation
pc = Default_Handler

**Cause** : Le compilateur **STM32CubeCLT 14.3** génère automatiquement
des instructions FPU (`VPUSH`, `VPOP`) dans les prologues de fonctions,
même sans l'option `-mfloat-abi=hard`. Le FPU n'étant pas activé au
démarrage, chaque appel de fonction déclenchait un UsageFault.

**Tentatives échouées** :
- `-mfloat-abi=soft` → compilateur génère quand même du FPU
- `-mgeneral-regs-only` → libgcc STM32CubeCLT contient du FPU
- Activation FPU dans `main()` → trop tard, le prologue de `main` déclenche déjà le fault

**Solution** : Activer le FPU dans `SystemInit()` appelé depuis le
startup **avant** `main()` et avant tout `push` de fonction.

```asm
Reset_Handler:
    ldr   sp, =_estack
    bl    SystemInit    ← FPU activé ici
    bl    main
```

```c
void SystemInit(void)
{
    SCB_CPACR |= ((3UL << 10*2) | (3UL << 11*2));  /* CP10/CP11 full access */
}
```

---

### Problème 2 — Stack overflow → double fault

**Symptôme** :
Error: clearing lockup after double fault
msp: 0x2002ffd8  ← stack consommé
BFAR = 0xE000EDF8  ← accès CoreDebug invalide

**Cause** : Le stack pointer initial `_estack = 0x20030000` était
trop proche de la fin de RAM. Chaque appel de fonction + chaque
interruption SysTick consommait du stack :
0x20030000  ← _estack initial
main() push        → SP = 0x2002FFF8
gpio_init() push   → SP = 0x2002FFF4
systick_init()     → SP = 0x2002FFF0
SysTick IRQ (32B)  → SP = 0x2002FFD0
HardFault IRQ      → SP = 0x2002FFB0
↓
SP déborde → écrase CoreDebug → BusFault → double fault

**Solution** : Abaisser `_estack` pour laisser une zone de garde :

```ld
/* Avant — trop proche de la fin */
_estack = ORIGIN(RAM) + LENGTH(RAM);  /* 0x20030000 */

/* Après — avec marge suffisante */
_estack = 0x20020000;  /* 64KB de zone de garde */
```

---

### Problème 3 — Table des vecteurs incomplète (PendSV manquant)

**Symptôme** : `SysTick_Handler` pointait vers `Default_Handler`
au lieu de notre handler.

**Cause** : Notre table des vecteurs n'avait que **15 entrées**
au lieu de **16** — le vecteur `PendSV` (position 14) manquait,
décalant `SysTick` (position 15) vers une position incorrecte.

**Solution** : Ajouter `.word PendSV_Handler` à la bonne position.

```asm
g_pfnVectors:
    .word _estack
    .word Reset_Handler
    .word NMI_Handler
    .word HardFault_Handler
    .word MemManage_Handler
    .word BusFault_Handler
    .word UsageFault_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word SVC_Handler
    .word DebugMon_Handler
    .word 0
    .word PendSV_Handler      ← manquait !
    .word SysTick_Handler     ← maintenant à la bonne position
```

---

### Problème 4 — FPCCR remis à 0xC0000000 au reset

**Symptôme** : Malgré `FPCCR = 0` dans notre code, le registre
revenait à `0xC0000000` (lazy stacking activé) au prochain reset.

**Cause** : Le Cortex-M4 **réinitialise automatiquement FPCCR**
à `0xC0000000` au reset hardware. Il est impossible de le désactiver
de façon permanente — il faut le désactiver à chaque démarrage
dans le startup.

**Solution** : Appeler `SystemInit()` depuis le startup avant `main()`
pour désactiver le lazy stacking et activer le FPU à chaque démarrage.

---

## Leçons apprises

| Leçon | Description |
|-------|-------------|
| FPU avant main | Toujours activer le FPU dans SystemInit() via le startup |
| Stack sizing | Prévoir au moins 2-4 KB de stack pour bare-metal avec IRQ |
| Table vecteurs | Compter exactement 16 entrées pour Cortex-M4 (16 exceptions) |
| Compilateur | STM32CubeCLT 14.3 génère du FPU même avec -mfloat-abi=soft |
| FPCCR | Toujours désactiver le lazy stacking si FPU non utilisé |
