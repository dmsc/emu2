#pragma once

#include <stdint.h>

// One I/O port range served by a device
struct port_range
{
    uint16_t lo, hi;
    uint8_t (*read)(unsigned port);
    void (*write)(unsigned port, uint8_t value);
};

// One interrupt vector served by a device
struct intr_entry
{
    uint8_t num;
    void (*fn)(void);
};

// One memory region watched by a device
struct mem_region
{
    uint32_t lo, hi;
    void (*read)(uint32_t addr, unsigned len);
    void (*write)(uint32_t addr, unsigned len);
};

// An emulated device. All lists end with a zeroed entry, all are optional.
struct device
{
    const char *name;
    const struct port_range *ports;
    const struct intr_entry *intrs;
    const struct mem_region *mem;
    void (*tick)(void);
    void (*init)(void);
};

// Runs the init function of each device, in the order of "devices.def"
void bus_init(void);
// Runs the update function of each device
void bus_tick(void);

// Range covering every watched memory region, empty if there are none.
extern uint32_t bus_mem_lo, bus_mem_hi;
// Notify devices of an access inside the range above
void bus_mem_read(uint32_t addr, unsigned len);
void bus_mem_write(uint32_t addr, unsigned len);
