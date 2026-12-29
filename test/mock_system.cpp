#include <cstdint>
#include "system_stm32l4xx.h"

extern "C" {
std::uint32_t SystemCoreClock = 4000000U;

void SystemCoreClockUpdate() {
  // Mock implementation.
  // Do not access physical RCC registers.
}
}