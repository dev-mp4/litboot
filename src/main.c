#include "bigendian.h"
#include "fdt.h"
#include "stdio.h"
#include <stdint.h>

void entry(uint8_t hartID, fdt_header* fdt) {
    if (be32(fdt->magic) != 0xd00dfeed) {
        kprintf("FDT not found! Boot with OpenSBI!");
        goto loop;
    }

    enumerate_fdt(fdt);

loop:
    for (;;) {}
}