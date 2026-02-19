#include "fdt.h"
#include "bigendian.h"
#include "stdio.h"
#include <stdint.h>

#define FDT_BEGIN_NODE  0x1
#define FDT_END_NODE    0x2
#define FDT_PROP        0x3
#define FDT_NOP         0x4
#define FDT_END         0x9

void enumerate_fdt(fdt_header* fdt) {
    uint8_t* struct_block = (uint8_t*)fdt + be32(fdt->off_dt_struct);
    uint8_t* string_block = (uint8_t*)fdt + be32(fdt->off_dt_strings);

    uint32_t* ptr = (uint32_t*)struct_block;

    while (1) {
        uint32_t token = be32(*ptr++);

        switch (token) {
            case FDT_END:
                return;
            case FDT_BEGIN_NODE:
                {
                    char* name = (char*)ptr;

                    kprintf("Node: %s\n", name);
                    while (*name)
                        name++;
                    name++; // skip name with terminator \0

                    ptr = (uint32_t*)(((uintptr_t)name + 3) & ~3); // align to 4 bytes 
                }
                break;
            case FDT_PROP:
                {
                    uint32_t length = be32(*ptr++);
                    uint32_t name_offset = be32(*ptr++);

                    char* prop_name = (char*)string_block + name_offset;
                    uint8_t* value = (uint8_t*)ptr;

                    kprintf("Property: %s\n", prop_name);

                    uintptr_t next = (uintptr_t)value + length;
                    next = (next + 3) & ~3;
                    ptr = (uint32_t*)next;
                }
                break;
            case FDT_END_NODE:
                break;
            case FDT_NOP:
                break;
            default:
                kprintf("Unknown node: 0x%x\n", token);
                return;
        }
    }
}