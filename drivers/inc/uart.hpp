#pragma once

#include "gpio.hpp"
#include "pin_mapping.hpp"
#include "rcc.hpp"
#include "stm32l475xx.h"
#include <cstddef>
#include <cstdint>

#define UART_BAUDRATE 115200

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
    void putChar(char character);
    char getChar();
    void print(const char *str);
    bool rxAvailable() const;
    void write(const char *data, size_t length);

  private:
    USART_TypeDef *m_usart;
    Pins m_pins;
    bool isValidPinMapping(Pins pins) const;
    bool setPinMode(Pin txPin, Pin rxPin);
    bool setBaudRate(std::uint32_t baud);
    bool enableUart();
};