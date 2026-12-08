#pragma once

#include <cstdint>
#include "stm32l475xx.h"

class Uart {
  public:
    Uart(GPIO_TypeDef* port, uint8_t txPin, uint8_t rxPin, uint8_t alternateFunction);
    void init(std::uint32_t baud = 115200);
    void putChar(char c);
    char getChar();
    void print(const char* s);
  private:
    GPIO_TypeDef* m_port;
    uint8_t m_txPin;
    uint8_t m_rxPin;
    uint8_t m_alternateFunction;
};