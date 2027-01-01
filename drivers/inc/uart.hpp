#pragma once

#include "gpio.hpp"
#include "pin_mapping.hpp"
#include "rcc.hpp"
#include "stm32l475xx.h"
#include <cstddef>
#include <cstdint>

class Uart {
  public:
    static constexpr std::uint32_t defaultBaudRate = 115200;
    struct Pin {
        GPIO_TypeDef *port;
        uint8_t pinNumber;
        Gpio::AlternateFunction alternateFunction;
    };
    struct Pins {
        Pin tx;
        Pin rx;
    };
    enum class InitStatus {
      success,
      invalidPinMapping,
      clockEnableFailed,
      pinConfigurationFailed,
      invalidBaudRate,
      uartEnableFailed
    };
    Uart(USART_TypeDef *usart, Pins pins);
    InitStatus init(std::uint32_t baud = defaultBaudRate);
    void putChar(char character);
    char getChar();
    void print(const char *str);
    bool rxAvailable() const;
    void write(const char *data, size_t length);

  private:
    USART_TypeDef *m_usart;
    Pins m_pins;
    static bool isValidPinMapping(USART_TypeDef *usart, Pins pins);
    static bool setPinMode(Pin txPin, Pin rxPin);
    bool setBaudRate(std::uint32_t baud);
    static pin_mapping::Signal getTxSignal(USART_TypeDef *usart);
    static pin_mapping::Signal getRxSignal(USART_TypeDef *usart);
    bool enableUart();
};