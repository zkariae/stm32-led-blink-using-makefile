# 9. Débogage — Leçons apprises

## Méthodologie de débogage bare-metal

Le débogage d'un firmware bare-metal suit toujours cet ordre :
Étape 1 → Valider hardware    → La carte est-elle détectée ?
Étape 2 → Valider vecteurs    → La table est-elle en 0x08000000 ?
Étape 3 → Valider startup     → Le Reset_Handler s'exécute-t-il ?
Étape 4 → Valider main()      → Le CPU atteint-il main() ?
Étape 5 → Valider GPIO        → Les registres sont-ils écrits ?
Étape 6 → Test sans debugger  → Débrancher/rebrancher USB

## Commandes OpenOCD utiles

```powershell
# Détecter la carte
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg `
        -c "init" -c "reset halt" -c "exit"

# Lire la table des vecteurs
openocd ... -c "init" -c "reset halt" -c "mdw 0x08000000 8" -c "exit"

# Poser un breakpoint hardware
openocd ... -c "init" -c "reset halt" `
            -c "bp 0x08000040 2 hw" `
            -c "resume" -c "wait_halt 3000" `
            -c "reg pc" -c "exit"

# Lire les registres GPIO
openocd ... -c "init" -c "halt" `
            -c "mdw 0x40023830" `
            -c "mdw 0x40020C00" `
            -c "mdw 0x40020C14" -c "exit"

# Écrire directement dans un registre
openocd ... -c "init" -c "reset halt" `
            -c "mww 0x40023830 0x00000008" `
            -c "mww 0x40020C00 0x55000000" `
            -c "mww 0x40020C14 0x00001000" `
            -c "resume" -c "exit"
```

## Problèmes rencontrés et solutions

### Problème 1 — Ancien firmware factory en Flash

**Symptôme** :
pc: 0x08000d38  ← pas notre Reset_Handler !

**Cause** : La carte STM32F407 Discovery est livrée avec un firmware
ST demo préinstallé. Notre code ne remplace pas complètement l'ancien.

**Solution** : Effacer entièrement la Flash avant le premier flash.
```powershell
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg `
        -c "init" -c "reset halt" `
        -c "flash erase_sector 0 0 11" -c "exit"
```

---

### Problème 2 — Section .isr_vector non reconnue

**Symptôme** :
0x08000000: 4b0b490a  ← code C au lieu des vecteurs !

**Cause** : Le startup file n'utilisait pas la directive
`.section .isr_vector,"a",%progbits`. La table des vecteurs
était placée au mauvais endroit en mémoire.

**Solution** :
```asm
# startup file
.section .isr_vector,"a",%progbits
g_pfnVectors:
    .word _estack
    .word Reset_Handler
    ...
```
```ld
# linker script
.isr_vector : { KEEP(*(.isr_vector)) } > FLASH
```

---

### Problème 3 — -mfloat-abi=hard sans init FPU

**Symptôme** : UsageFault silencieux, CPU bloqué au démarrage.

**Cause** : Le Cortex-M4 avec `-mfloat-abi=hard` génère des
instructions FPU. Mais le coprocesseur FPU est désactivé par
défaut — accéder à une instruction FPU sans l'avoir activé
déclenche un UsageFault.

**Solution** : Utiliser `-mfloat-abi=soft` pour un projet
bare-metal sans initialisation FPU explicite.
```makefile
FLOAT = -mfloat-abi=soft
```

---

### Problème 4 — BusFault après flash corrompu

**Symptôme** :
Error: clearing lockup after double fault
halted due to debug-request, current mode: Handler HardFault
pc: 00000000

**Cause** : Le CPU tentait d'exécuter depuis l'adresse 0x00000000
(Flash effacée = 0xFFFFFFFF partout). Notre vecteur de Reset
pointait vers 0.

**Solution** : Utiliser `reset init` et `flash write_image erase`
pour garantir l'effacement avant l'écriture.
```powershell
openocd ... -c "reset init" `
            -c "flash write_image erase build/bin/led_blink.hex" `
            -c "reset run"
```

---

### Problème 5 — Délai instable dans gpio_init

**Symptôme** : CPU bloqué dans `gpio_init`, breakpoint jamais atteint.

**Cause** : Une boucle `for` avec variable locale sur stack dans
`gpio_init` créait un accès stack non aligné dans certains contextes.

**Solution** : Supprimer la boucle de délai, utiliser la double
lecture du registre RCC pour la stabilisation.
```c
RCC_AHB1ENR |= (1UL << 3);
RCC_AHB1ENR |= (1UL << 3);  /* double lecture suffit */
```

---

### Problème 6 — reset run ne démarre pas le CPU

**Symptôme** :
Warn: target was in unknown state when halt was requested
0x40023830: 00100000  ← GPIOD clock jamais activé

**Cause** : `reset run` d'OpenOCD ne garantit pas un boot propre
depuis 0x08000000 dans tous les cas.

**Solution** : Débrancher/rebrancher le câble USB pour un reset
hardware propre sans interférence d'OpenOCD.

## Leçon principale

> Le test définitif d'un firmware embarqué est toujours le
> **test hardware autonome** : débrancher le câble USB,
> rebrancher, et observer le comportement sans debugger.
> Si ça ne fonctionne qu'avec OpenOCD connecté, le firmware
> a un problème de séquence de démarrage.
