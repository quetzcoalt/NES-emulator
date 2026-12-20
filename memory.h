#pragma once

#include <stdio.h>
#include <stdlib.h>

#include "shared.h"

using namespace std;

struct Memory
{
    void Initialize()
    {
        for (uint32_t i = 0; i < MAX_MEMORY; i++)
        {
            Data[i] = 0;
        }
    }

    void Debug(uint32_t start, uint32_t end)
    {
        int counter = 0;
        for (uint32_t i = start; i < end; i++)
        {
            printf("[0x%04X:0x%04X]  ",i, Data[i]);
            
            if ((counter + 1) % 8 == 0) cout << endl;

            counter++;
        }

        cout << endl;
    }

    void DebugPage(uint8_t page)
    {
        if (page == 0)
        {
            printf("\n ---- ZERO PAGE MEMORY ---- \n");
        } else if (page == 1)
        {
            printf("\n ---- STACK MEMORY ---- \n");
        } else 
        {
            printf("\n ---- PAGE %04x ---- \n", page);
        }

        uint32_t PageBoundary = page << 8;
        PageBoundary |= PAGE_SIZE;

        uint32_t PageStart = page << 8;

        for (uint32_t i = PageStart; i <= PageBoundary; i++)
        {
            uint32_t val = Data[i];
            
            if (val == 0)
                printf("%02X ", Data[i]);
            else
                printf("\e%s%02X\e[0m ", MAGENTA, Data[i]);

            if ((i + 1) % 8 == 0) cout << endl;
        }
    }

    /* read 1 uint8_t */
    uint8_t operator[](uint32_t address) const {
        return Data[address];
    }

    /* write 1 uint8_t */
    uint8_t& operator[](uint32_t address) {
        return Data[address];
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