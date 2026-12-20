#include "6502.h"

int main()
{
    Memory ram;

    CPU cpu;
    cpu.Reset(3, ram);

    /* Instructions */
    ram[12968] = 208;
    ram[12969] = 221;
    ram[12970] = 121;

    /* Setting up registers */
    cpu.PC = 12968;
    cpu.S = 35;
    cpu.A = 251;
    cpu.X = 13;
    cpu.Y = 151;
    cpu.P = 174;

    /* Execution */
    uint32_t cycles = cpu.Execute(2, ram);

    /* Debugging */
    cpu.Debug();
    // ram.DebugPage(1);
    // ram.DebugPage(0x0001);
    printf("Cycles consumed: %d.\n", cycles);

    printf("PC: %d\n S: %d\n A: %d\n X: %d\n Y: %d\n P: %d\n ", cpu.PC, cpu.S, cpu.A, cpu.X, cpu.Y, cpu.P);

    return 0;
}