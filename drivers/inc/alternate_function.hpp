#pragma once

#include "gpio.hpp"

namespace af {
  constexpr auto sys = Gpio::AlternateFunction::af0;

  constexpr auto i2c1 = Gpio::AlternateFunction::af4;
  constexpr auto i2c2 = Gpio::AlternateFunction::af4;
  constexpr auto i2c3 = Gpio::AlternateFunction::af4;

  constexpr auto spi1 = Gpio::AlternateFunction::af5;
  constexpr auto spi2 = Gpio::AlternateFunction::af5;

  constexpr auto usart1 = Gpio::AlternateFunction::af7;
  constexpr auto usart2 = Gpio::AlternateFunction::af7;
  constexpr auto usart3 = Gpio::AlternateFunction::af7;
} // namespace af