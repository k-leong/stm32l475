#pragma once

#include <cstdint>
#include <cstddef>
#include "stm32l475xx.h"
#include "gpio.hpp"

class Uart {
  public:
    struct Pins {
      uint8_t tx;
      uint8_t rx;
    };
    Uart(GPIO_TypeDef* port, Pins pins, Gpio::AlternateFunction alternateFunction);
    void init(std::uint32_t baud = 115200);
    void putChar(char c);
    char getChar();
    void print(const char* s);
    bool rxAvailable() const;
    void write(const char* data, size_t length);
  private:
    GPIO_TypeDef* m_port;
    uint8_t m_txPin;
    uint8_t m_rxPin;
    Gpio::AlternateFunction m_alternateFunction;
};