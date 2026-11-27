.syntax unified
.cpu cortex-m0plus
.thumb

.section .vectors,"a",%progbits
.balign 256
vectors:
    .word _stack_top
    .word Reset_Handler
    .word Default_Handler
    .word Default_Handler
    .rept 7
    .word 0
    .endr
    .word SVC_Handler
    .word 0
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler
    .rept 32
    .word Default_Handler
    .endr

.section .text.Reset_Handler,"ax",%progbits
.global Reset_Handler
.thumb_func
Reset_Handler:
    cpsid i
    ldr r0, =_stack_top
    mov sp, r0

    ldr r0, =0xE000ED08
    ldr r1, =vectors
    str r1, [r0]

    ldr r0, =0xE000E010
    movs r1, #0
    str r1, [r0]

    ldr r0, =0xE000ED04
    ldr r1, =0x0A000000
    str r1, [r0]

    ldr r0, =0xE000E180
    ldr r1, =0xFFFFFFFF
    str r1, [r0]

    ldr r0, =0xE000E280
    str r1, [r0]
    dsb
    isb

    ldr r0, =_data_load
    ldr r1, =_data_start
    ldr r2, =_data_end

1:  cmp r1, r2
    bhs 2f
    ldr r3, [r0]
    str r3, [r1]
    adds r0, #4
    adds r1, #4
    b 1b

2:  ldr r0, =_bss_start
    ldr r1, =_bss_end
    movs r2, #0

3:  cmp r0, r1
    bhs 4f
    str r2, [r0]
    adds r0, #4
    b 3b

4:  cpsie i
    bl main

.thumb_func
Default_Handler:
    cpsid i
    b .