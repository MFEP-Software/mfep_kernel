.syntax unified
.cpu cortex-m33
.thumb

.global Vector_Table
.global Reset_Handler
.global SVC_Handler

.extern _estack
.extern kernel_main

.section .vectors, "a", %progbits
.align 2
Vector_Table:
    .word _estack
    .word Reset_Handler
    .word Default_Handler
    .word Default_Handler
    .word Default_Handler
    .word Default_Handler
    .word Default_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word SVC_Handler
    .word Default_Handler
    .word 0
    .word Default_Handler
    .word Default_Handler

.section .text.Default_Handler, "ax", %progbits
.thumb_func
Default_Handler:
    b Default_Handler

.section .text.Reset_Handler, "ax", %progbits
Reset_Handler:
    /* This image's vector table starts at flash base, not at the RP2040 boot2 offset. */
    ldr r0, =0xE000ED08       /* SCB->VTOR */
    ldr r1, =Vector_Table
    str r1, [r0]
    dsb
    isb
    bl kernel_main

halt:
    b halt
