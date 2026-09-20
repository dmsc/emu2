#include "bus.h"
#include "dbg.h"
#include "emu.h"

#define DEVICE(n) extern const struct device dev_##n;
#include "devices.def"
#undef DEVICE

static const struct device *const devices[] = {
#define DEVICE(n) &dev_##n,
#include "devices.def"
#undef DEVICE
};

#define NUM_DEVICES (sizeof(devices) / sizeof(devices[0]))

// Empty range, no device watches memory until one registers a region.
uint32_t bus_mem_lo = 0xFFFFFFFF, bus_mem_hi = 0;

void bus_init(void)
{
    for(unsigned i = 0; i < NUM_DEVICES; i++)
    {
        const struct device *d = devices[i];
        for(const struct mem_region *m = d->mem; m && m->hi; m++)
        {
            if(m->lo < bus_mem_lo)
                bus_mem_lo = m->lo;
            if(m->hi > bus_mem_hi)
                bus_mem_hi = m->hi;
        }
        debug(debug_int, "bus: device '%s'\n", d->name);
        if(d->init)
            d->init();
    }
}

void bus_tick(void)
{
    for(unsigned i = 0; i < NUM_DEVICES; i++)
        if(devices[i]->tick)
            devices[i]->tick();
}

uint8_t read_port(unsigned port)
{
    for(unsigned i = 0; i < NUM_DEVICES; i++)
        for(const struct port_range *p = devices[i]->ports; p && p->hi; p++)
            if(port >= p->lo && port <= p->hi && p->read)
                return p->read(port);
    debug(debug_port, "port read %04x\n", port);
    return 0xFF;
}

void write_port(unsigned port, uint8_t value)
{
    for(unsigned i = 0; i < NUM_DEVICES; i++)
        for(const struct port_range *p = devices[i]->ports; p && p->hi; p++)
            if(port >= p->lo && port <= p->hi && p->write)
            {
                p->write(port, value);
                return;
            }
    debug(debug_port, "port write %04x <- %02x\n", port, value);
}

// Calls every device registered on this vector, in device order.
void bios_routine(unsigned inum)
{
    int served = 0;
    for(unsigned i = 0; i < NUM_DEVICES; i++)
        for(const struct intr_entry *e = devices[i]->intrs; e && e->num; e++)
            if(e->num == inum)
            {
                e->fn();
                served = 1;
            }
    if(!served)
        debug(debug_int, "UNHANDLED INT %02x, AX=%04x\n", inum, cpuGetAX());
}

void bus_mem_read(uint32_t addr, unsigned len)
{
    for(unsigned i = 0; i < NUM_DEVICES; i++)
        for(const struct mem_region *m = devices[i]->mem; m && m->hi; m++)
            if(m->read && addr <= m->hi && addr + len > m->lo)
                m->read(addr, len);
}

void bus_mem_write(uint32_t addr, unsigned len)
{
    for(unsigned i = 0; i < NUM_DEVICES; i++)
        for(const struct mem_region *m = devices[i]->mem; m && m->hi; m++)
            if(m->write && addr <= m->hi && addr + len > m->lo)
                m->write(addr, len);
}
