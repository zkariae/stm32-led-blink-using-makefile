# 14. Button — Interruption bouton USER PA0

## Qu'est-ce qu'une interruption externe (EXTI) ?

Une **interruption externe (EXTI)** permet au CPU de réagir
immédiatement à un événement physique (appui bouton) sans
avoir besoin de scruter en permanence l'état d'une broche
(polling). Dès que le signal change, le CPU interrompt son
exécution et appelle le handler correspondant.
Bouton USER appuyé
│
▼
PA0 : 0 → 1 (front montant)
│
▼
EXTI0 détecte le front
│
▼
NVIC déclenche IRQ6
│
▼
EXTI0_IRQHandler() appelé
│
▼
button_callback() → changer vitesse LEDs

## Bouton USER sur STM32F407 Discovery

| Paramètre | Valeur |
|-----------|--------|
| Pin | PA0 |
| État repos | 0 (GND) |
| État appuyé | 1 (VDD) |
| Interruption | EXTI0 |
| IRQ number | 6 |
| Déclenchement | Front montant |

## Registres utilisés

### GPIOA
| Registre | Adresse | Description |
|----------|---------|-------------|
| GPIOA_MODER | 0x40020000 | Mode PA0 = entrée (00) |
| GPIOA_IDR   | 0x40020010 | Lire état PA0 |

### EXTI
| Registre | Adresse | Description |
|----------|---------|-------------|
| EXTI_IMR  | 0x40013C00 | Masque interruption EXTI0 |
| EXTI_RTSR | 0x40013C08 | Front montant EXTI0 |
| EXTI_FTSR | 0x40013C0C | Front descendant EXTI0 |
| EXTI_PR   | 0x40013C14 | Flag pending (effacer après IRQ) |

### SYSCFG
| Registre | Adresse | Description |
|----------|---------|-------------|
| SYSCFG_EXTICR1 | 0x40013808 | Connecter PA0 à EXTI0 |

### NVIC
| Registre | Adresse | Description |
|----------|---------|-------------|
| NVIC_ISER0 | 0xE000E100 | Activer IRQ6 (EXTI0) |

## Table des vecteurs — Position EXTI0
Position 0  : _estack
Position 1  : Reset_Handler
...
Position 15 : SysTick_Handler
Position 16 : WWDG_IRQHandler
Position 17 : PVD_IRQHandler
Position 18 : TAMP_STAMP_IRQHandler
Position 19 : RTC_WKUP_IRQHandler
Position 20 : FLASH_IRQHandler
Position 21 : RCC_IRQHandler
Position 22 : EXTI0_IRQHandler  ← Bouton USER PA0

## Séquence d'initialisation

```c
void button_init(void)
{
    /* 1. Clock GPIOA */
    RCC_AHB1ENR |= (1UL << 0);

    /* 2. PA0 en entrée */
    GPIOA_MODER &= ~(3UL << 0);

    /* 3. Clock SYSCFG */
    RCC_APB2ENR |= (1UL << 14);

    /* 4. PA0 → EXTI0 */
    SYSCFG_EXTICR1 &= ~(0xFUL << 0);

    /* 5. Activer EXTI0 */
    EXTI_IMR |= (1UL << 0);

    /* 6. Front montant */
    EXTI_RTSR |= (1UL << 0);

    /* 7. NVIC IRQ6 */
    NVIC_ISER0 |= (1UL << 6);
}
```

## Handler EXTI0 avec anti-rebond

```c
void EXTI0_IRQHandler(void)
{
    if (EXTI_PR & (1UL << 0))
    {
        /* Effacer le flag — OBLIGATOIRE */
        EXTI_PR |= (1UL << 0);

        /* Anti-rebond 200ms */
        static uint32_t last_tick = 0;
        uint32_t current_tick = systick_get_tick();

        if ((current_tick - last_tick) >= 200)
        {
            last_tick = current_tick;
            button_callback();
        }
    }
}
```

## Callback applicatif (main.c)

```c
void button_callback(void)
{
    led_speed = (led_speed % 4) + 1;  /* Cycle 1→2→3→4→1 */
    uart_send_string("[BTN] Speed = ");
    uart_send_int(led_speed);
    uart_send_string("\r\n");
}
```

## Problème rencontré — Rebond du bouton (Bouncing)

### Symptôme
Un seul appui physique → plusieurs interruptions déclenchées
[BTN] Speed = 3
[BTN] Speed = 4
[BTN] Speed = 1
[BTN] Speed = 2  ← un seul appui = 4+ interruptions !

### Cause
Les boutons mécaniques génèrent des **rebonds électriques**
au moment du contact — le signal oscille rapidement entre
0 et 1 pendant quelques millisecondes avant de se stabiliser.
Signal PA0 lors d'un appui :
 ┌─┐ ┌┐┌─────────────────
 │ │ ││
─────┘ └─┘└
↑ rebonds (quelques ms)

### Solution — Debounce logiciel 200ms
Ignorer toute interruption survenant moins de 200ms après
la précédente :

```c
static uint32_t last_tick = 0;
if ((systick_get_tick() - last_tick) >= 200)
{
    last_tick = systick_get_tick();
    button_callback();  /* appel unique par appui */
}
```

## Résultat validé sur hardware
=== STM32F407 LED Blink ===
Press USER button to change LED speed
[0] GREEN ON (speed=1)
[BTN] Button pressed ! Speed = 2
[5] GREEN ON (speed=2)
[BTN] Button pressed ! Speed = 3
[BTN] Button pressed ! Speed = 4
[BTN] Button pressed ! Speed = 1
