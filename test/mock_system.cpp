#include <cstdint>
#include "system_stm32l4xx.h"

extern "C" {
std::uint32_t SystemCoreClock = 4000000U;

const uint8_t APBPrescTable[8] = {
    0U, 0U, 0U, 0U, 1U, 2U, 3U, 4U
};

void SystemCoreClockUpdate() {
  // Mock implementation.
  // Do not access physical RCC registers.
}
}