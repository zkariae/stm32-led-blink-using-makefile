# 5. Startup file — startup_stm32f407.s

## Rôle

Le startup file est le **premier code exécuté** après un reset hardware.
Il prépare l'environnement C avant d'appeler `main()` :
Reset
│
├─ 1. Initialiser SP ← _estack (fin de RAM)
├─ 2. Copier .data   ← Flash → RAM
├─ 3. Zéroiser .bss  ← RAM
└─ 4. Appeler main()

## Directives assembleur ARM

```asm
.syntax unified     # Syntaxe unifiée ARM/Thumb
.cpu cortex-m4      # Cible Cortex-M4
.fpu softvfp        # FPU logiciel
.thumb              # Jeu d'instructions Thumb-2
```

## Section .isr_vector — Table des vecteurs

La table des vecteurs **doit** être la première chose en Flash
(adresse 0x08000000). Le Cortex-M4 lit les deux premiers mots
au reset :
- Mot 0 → valeur initiale du Stack Pointer
- Mot 1 → adresse du Reset_Handler

```asm
.section .isr_vector,"a",%progbits
.type g_pfnVectors, %object

g_pfnVectors:
    .word _estack            @ 0x00 : Stack Pointer initial
    .word Reset_Handler      @ 0x04 : Reset
    .word NMI_Handler        @ 0x08 : NMI
    .word HardFault_Handler  @ 0x0C : Hard Fault
    .word MemManage_Handler  @ 0x10 : Memory Management
    .word BusFault_Handler   @ 0x14 : Bus Fault
    .word UsageFault_Handler @ 0x18 : Usage Fault
    .word 0                  @ 0x1C : Reserved
    .word 0                  @ 0x20 : Reserved
    .word 0                  @ 0x24 : Reserved
    .word 0                  @ 0x28 : Reserved
    .word SVC_Handler        @ 0x2C : SVC
    .word DebugMon_Handler   @ 0x30 : Debug Monitor
    .word 0                  @ 0x34 : Reserved
    .word PendSV_Handler     @ 0x38 : PendSV
    .word SysTick_Handler    @ 0x3C : SysTick
```

> **Important** : la section `.isr_vector` doit être déclarée
> avec `KEEP(*(.isr_vector))` dans le linker script pour ne pas
> être supprimée par `--gc-sections`.

## Reset_Handler — Séquence d'initialisation

### Étape 1 : Initialiser le Stack Pointer

```asm
Reset_Handler:
    ldr   sp, =_estack    @ SP = 0x20030000 (fin de RAM)
```

### Étape 2 : Copier .data de Flash vers RAM

Les variables globales initialisées (`int x = 5;`) sont stockées
en Flash mais doivent être en RAM à l'exécution.

```asm
    movs  r1, #0
    b     LoopCopyDataInit

CopyDataInit:
    ldr   r3, =_sidata        @ Source en Flash
    ldr   r3, [r3, r1]        @ Lire word depuis Flash
    str   r3, [r0, r1]        @ Écrire word en RAM
    adds  r1, r1, #4          @ Incrémenter offset

LoopCopyDataInit:
    ldr   r0, =_sdata         @ Début .data en RAM
    ldr   r3, =_edata         @ Fin .data en RAM
    adds  r2, r0, r1
    cmp   r2, r3
    bcc   CopyDataInit        @ Continuer si r2 < r3
```

### Étape 3 : Zéroiser .bss

Les variables globales non initialisées (`int y;`) doivent
être à zéro selon le standard C.

```asm
    ldr   r2, =_sbss          @ Début .bss en RAM
    b     LoopFillZerobss

FillZerobss:
    movs  r3, #0
    str   r3, [r2], #4        @ Écrire 0 et incrémenter

LoopFillZerobss:
    ldr   r3, =_ebss          @ Fin .bss en RAM
    cmp   r2, r3
    bcc   FillZerobss         @ Continuer si r2 < r3
```

### Étape 4 : Appeler main()

```asm
call_main:
    bl    main                @ Branch + Link vers main()
    bx    lr                  @ Ne devrait jamais arriver ici
```

## Default_Handler — Gestionnaire par défaut

Toutes les interruptions non gérées bouclent indéfiniment.
Cela permet de détecter les exceptions non prévues avec un debugger.

```asm
Default_Handler:
Infinite_Loop:
    b Infinite_Loop
```

## Weak aliases

Les handlers sont définis comme `weak` — ils peuvent être
redéfinis dans l'application sans modifier le startup :

```asm
.weak NMI_Handler
.thumb_set NMI_Handler, Default_Handler

.weak HardFault_Handler
.thumb_set HardFault_Handler, Default_Handler
```

## Vérification en mémoire

Après flash, vérifier la table des vecteurs en Flash :

```powershell
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg `
        -c "init" -c "reset halt" -c "mdw 0x08000000 8" -c "exit"

# Résultat attendu :
# 0x08000000: 20030000  ← _estack ✅
# 0x08000004: 08000041  ← Reset_Handler (bit0=1 Thumb) ✅
# 0x0800000C: 08000105  ← HardFault_Handler ✅
```
