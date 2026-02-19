#include "fdt.h"
#include "bigendian.h"
#include "stdio.h"
#include "string.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#define FDT_BEGIN_NODE  0x1
#define FDT_END_NODE    0x2
#define FDT_PROP        0x3
#define FDT_NOP         0x4
#define FDT_END         0x9

bool parse_hex(char* str, size_t* out)
{
    size_t result = 0;

    while (*str) {
        char c = *str;
        unsigned int value;

        if (c >= '0' && c <= '9')
            value = c - '0';
        else if (c >= 'A' && c <= 'F')
            value = 10 + (c - 'A');
        else if (c >= 'a' && c <= 'f')
            value = 10 + (c - 'a');
        else {
            // Wrong symbol
            return false;
        }

        result = result * 16 + value;
        str++;
    }

    *out = result;
    return true;
}

void* get_node_addr(char* name) {
    char* old_name = name;

    bool found = false;

    while (*name != '@')
        name++;
    name++; // skip name and @

    size_t number;
    if (parse_hex(name, &number) != true) return NULL;

    name = old_name;

    return (void*)number;
}

void* find_pci_base(fdt_header* fdt) {
    uint8_t* struct_block = (uint8_t*)fdt + be32(fdt->off_dt_struct);
    uint8_t* string_block = (uint8_t*)fdt + be32(fdt->off_dt_strings);

    uint32_t* ptr = (uint32_t*)struct_block;

    while (1) {
        uint32_t token = be32(*ptr++);

        switch (token) {
            case FDT_END:
                return NULL;
            case FDT_BEGIN_NODE:
                {
                    char* name = (char*)ptr;

                    if (startswith(name, "pci")) return get_node_addr(name);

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
                return NULL;
        }
    }

    return NULL;
}