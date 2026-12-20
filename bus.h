#pragma once

#include <stdio.h>
#include <stdlib.h>

#include "memory.h"

struct Bus
{    
    Memory ram;

    Bus () { ram.Initialize(); }

    void Write(uint16_t address, uint8_t data)
    {
        if (address >= 0 && address <= 0xFFF)
            ram[address] = data;
    }

    uint8_t Read(uint16_t address, bool bReadOnly = false)
    {
        if (address >= 0 && address <= 0xFFF)
        {
            return ram[address];
        } else 
        {
            return 0;
        }
    }

    uint16_t FetchWord(uint32_t& cycles, Memory &memory, uint16_t PC) {
        /* 6502 is little endian */
        uint16_t Data = memory[PC];         /* Lower uint8_t */
        PC++;

        Data |= (memory[PC] << 8);     /* Higher uint8_t */
        PC++;

        cycles -= 2;

        return Data;
    }

    uint16_t ReadWord(uint32_t& cycles, uint32_t address, Memory &memory) {
        /* 6502 is little endian */
        uint16_t Data = memory[address];            /* Lower uint8_t */

        Data |= (memory[address + 1] << 8);     /* Higher uint8_t */

        cycles -= 2;

        return Data;
    }

    /* write 1 byte */
    void WriteByte(uint8_t Value, uint32_t address, uint32_t &cycles) {
        Data[address] = Value;

        cycles--;
    }
    
    /* write 2 bytes */
    void WriteWord(uint16_t Value, uint32_t address, uint32_t &cycles) {
        Data[address] = Value >> 8;
        Data[address - 1] = Value & 0xFF;

        cycles -= 2;
    }
};