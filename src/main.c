#include "bigendian.h"
#include "fdt.h"
#include "stdio.h"
#include <stddef.h>
#include <stdint.h>

void entry(uint8_t hartID, fdt_header* fdt) {
    if (be32(fdt->magic) != 0xd00dfeed) {
        kprintf("FDT not found! Boot with OpenSBI!");
        goto loop;
    }

    kprintf("Trying to find PCI...\n");

    void* pci = find_pci_base(fdt);
    if (pci == NULL) {
        kprintf("PCI not found!\n");
        goto loop;
    }

    kprintf("Found PCI at 0x%x\n", pci);

loop:
    for (;;) {}
}