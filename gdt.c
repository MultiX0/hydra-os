#include "gdt.h"

struct gdt_entry
{
    unsigned short limit_low;
    unsigned short base_low;
    unsigned char  base_middle;
    unsigned char  access;
    unsigned char  granularity;
    unsigned char  base_high;
} __attribute__((packed));

struct gdt_ptr
{
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));

struct gdt_entry gdt[5];
struct gdt_ptr gp;

void gdt_set_gate(
    int num,
    unsigned int base,
    unsigned int limit,
    unsigned char access,
    unsigned char gran)
{
    gdt[num].base_low    = base & 0xFFFF;
    gdt[num].base_middle = (base >> 16) & 0xFF;
    gdt[num].base_high   = (base >> 24) & 0xFF;

    gdt[num].limit_low   = limit & 0xFFFF;
    gdt[num].granularity = (limit >> 16) & 0x0F;

    gdt[num].granularity |= gran & 0xF0;
    gdt[num].access = access;
}

extern void load_gdt(void* gp);

void gdt_install(void)
{
    gp.limit = sizeof(gdt) - 1;
    gp.base  = (unsigned int)&gdt;

    /* Null */
    gdt_set_gate(0, 0, 0, 0, 0);

    /* 32-bit Code */
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);

    /* 32-bit Data */
    gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF);

    /* 16-bit Code */
    gdt_set_gate(3, 0, 0xFFFF, 0x9A, 0x0F);

    /* 16-bit Data */
    gdt_set_gate(4, 0, 0xFFFF, 0x92, 0x0F);

    load_gdt(&gp);
}