#pragma once

#define NORMAL  "\x1B[0m"
#define RED  "\x1B[31m"
#define GREEN  "\x1B[32m"
#define YELLOW  "\x1B[33m"
#define BLUE  "\x1B[34m"
#define MAGENTA  "\x1B[35m"
#define CYAN  "\x1B[36m"
#define WHITE  "\x1B[37m"

uint16_t STACK_ADDRESS = 0x0100;
uint16_t STACK_ADDRESS_END = 0x01FF;

uint16_t ZERO_PAGE = 0x0100;
uint16_t ZERO_PAGE_END = 0x01FF;

uint16_t RESET_VECTOR = 0xFFFC;

static constexpr uint32_t MAX_MEMORY = 1024 * 64;
static constexpr uint8_t PAGE_SIZE = 0xFF;
uint8_t Data[MAX_MEMORY];