#include "bus.h"
#include "dbg.h"
#include "emu.h"
#include "os.h"

#include <stdlib.h>

// BIOS - GET EQUIPMENT FLAG
static void intr11(void)
{
    cpuSetAX(0x0021);
}

// BIOS - GET MEMORY
static void intr12(void)
{
    cpuSetAX(640);
}

// Network access, ignored.
static void intr2a(void) {}

// Absolute disk read
static void intr25(void)
{
    debug(debug_int, "D-25%04X: CX=%04X\n", cpuGetAX(), cpuGetCX());
    // AH=80 : timeout
    // AL=02 : drive not ready
    cpuSetAX(0x8002);
    cpuSetFlag(cpuFlag_CF);

    // This call returns via RETF instead of IRET, we simulate this by
    // manipulating stack directly.
    // POP IP / CS / FLAGS
    int ip = cpuPopWord();
    int cs = cpuPopWord();
    int flags = cpuPopWord();
    // PUSH flags twice
    cpuPushWord(flags);
    cpuPushWord(flags);
    cpuPushWord(cs);
    cpuPushWord(ip);
}

// System Reset
NORETURN static void intr19(void)
{
    debug(debug_int, "INT 19: System reset!\n");
    exit(0);
}

static void intr06(void)
{
    uint16_t ip = cpuGetStack(0);
    uint16_t cs = cpuGetStack(2);
    print_error("error, unimplemented opcode %02X at cs:ip = %04X:%04X\n",
                memory[cpuGetAddress(cs, ip)], cs, ip);
}

static const struct intr_entry sysbios_intrs[] = {
    {0x06, intr06}, // Unimplemented opcode
    {0x11, intr11}, // Equipment list
    {0x12, intr12}, // Memory size
    {0x19, intr19}, // System reset
    {0x25, intr25}, // Absolute disk read
    {0x2A, intr2a}, // Network
    {0},
};

const struct device dev_sysbios = {
    .name = "sysbios",
    .intrs = sysbios_intrs,
};
