    .section .text.boot
    .globl _start
_start:
    la sp, __stack_top
    call entry

.section .bss
.align 16

.global stack_bottom
stack_bottom:
    .space 16384        # 16 KB stack

.global stack_top
stack_top: