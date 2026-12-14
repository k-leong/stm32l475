#pragma once

#ifndef RCC_HPP
#define RCC_HPP

#include "stm32l475xx.h"

namespace rcc {
enum class Peripheral {
  gpioA,
  gpioB,
  gpioC,
  gpioH,
  usart1,
  usart2,
  usart3,
  i2c1,
  i2c2,
  i2c3,
  spi1,
  spi2,
  spi3,
};
void init();
uint32_t getSystemClockFrequency();
uint32_t getPeripheralClockFrequency(Peripheral peripheral);
} // namespace rcc

#endif // RCC_HPP