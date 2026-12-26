#pragma once

#include "gpio.hpp"
#include "pin_mapping.hpp"
#include "rcc.hpp"
#include "stm32l475xx.h"
#include <cstddef>
#include <cstdint>

#define UART_BAUDRATE 115200

namespace {
  // Each pin has 2 bits for mode
  constexpr uint8_t modeBits = 2;
  // Each pin has 4 bits for alternate function
  constexpr uint8_t alternateFunctionBits = 4;
  // High and Low pin numbers for GPIO ports
  constexpr uint8_t lowPinStart  = 0;
  constexpr uint8_t lowPinEnd    = 7;
  constexpr uint8_t highPinStart = 8;
  constexpr uint8_t highPinEnd   = 15;

  constexpr uint32_t fieldMask(uint8_t width) { return (1U << width) - 1U; }
} // namespace

class Uart {
  public:
    struct Pin {
        GPIO_TypeDef *port;
        uint8_t pinNumber;
        Gpio::AlternateFunction alternateFunction;
    };
    struct Pins {
        Pin tx;
        Pin rx;
    };
    Uart(USART_TypeDef *usart, Pins pins);
    bool init(std::uint32_t baud = UART_BAUDRATE);
    static void putChar(char character);
    static char getChar();
    static void print(const char *str);
    bool rxAvailable() const;
    void write(const char *data, size_t length);

  private:
    USART_TypeDef *m_usart;
    Pins m_pins;
    bool isValidPinMapping(Pins pins) const;
    bool setPinMode(Pin tx, Pin rx);
};