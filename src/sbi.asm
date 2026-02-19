    .section .text
    .globl sbi_putc
sbi_putc:
    li a7, 1 # SBI console putchar function
    # the char is already in a0
    ecall
    ret