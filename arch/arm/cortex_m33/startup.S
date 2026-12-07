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
    bl kernel_main

halt:
    b halt
