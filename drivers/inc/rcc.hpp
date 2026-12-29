#pragma once

#ifndef RCC_HPP
#define RCC_HPP

#include "stm32l475xx.h"

namespace rcc {
  enum class Peripheral {
    gpioA,
    gpioB,
    gpioC,
    gpioD,
    gpioE,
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
  void initMSI();
  void setRegisters(RCC_TypeDef *instance);
  uint32_t getSystemClockFrequency();
  uint32_t getPeripheralClockFrequency(Peripheral peripheral);
  bool enablePeripheralClock(Peripheral peripheral);
  bool enablePeripheralClock(USART_TypeDef *usart);
  bool enablePeripheralClock(I2C_TypeDef *i2c);
  bool disablePeripheralClock(Peripheral peripheral);
} // namespace rcc

#endif // RCC_HPP