.syntax unified
.cpu cortex-m4
.thumb

/*==============================================================
  Vecteur d'interruption — section .isr_vector
==============================================================*/
.section .isr_vector, "a", %progbits
.type g_pfnVectors, %object

g_pfnVectors:
    .word  _estack                /* Stack pointer initial    */
    .word  Reset_Handler          /* Reset                    */
    .word  0                      /* NMI                      */
    .word  0                      /* HardFault                */
    .word  0                      /* MemManage                */
    .word  0                      /* BusFault                 */
    .word  0                      /* UsageFault               */
    .word  0                      /* Reserved                 */
    .word  0                      /* Reserved                 */
    .word  0                      /* Reserved                 */
    .word  0                      /* Reserved                 */
    .word  0                      /* SVC                      */
    .word  0                      /* DebugMon                 */
    .word  0                      /* Reserved                 */
    .word  0                      /* PendSV                   */
    .word  0                      /* SysTick                  */

/*==============================================================
  Reset Handler
==============================================================*/
.section .text.Reset_Handler
.weak Reset_Handler
.type Reset_Handler, %function

Reset_Handler:
    /* 1. Copier .data de FLASH vers RAM */
    ldr  r0, =_sdata
    ldr  r1, =_edata
    ldr  r2, =_sidata
    movs r3, #0
    b    copy_data_loop

copy_data_loop:
    cmp  r0, r1
    ittt lt
    ldrlt  r3, [r2], #4
    strlt  r3, [r0], #4
    blt  copy_data_loop

    /* 2. Mettre .bss à zéro */
    ldr  r2, =_sbss
    ldr  r4, =_ebss
    movs r3, #0
    b    zero_bss_loop

zero_bss_loop:
    cmp  r2, r4
    itt  lt
    strlt  r3, [r2], #4
    blt  zero_bss_loop

    /* 3. Appeler main */
    bl   main

    /* Ne jamais revenir */
infinite_loop:
    b    infinite_loop

.size Reset_Handler, .-Reset_Handler
