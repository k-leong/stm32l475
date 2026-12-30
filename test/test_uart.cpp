#include "gpio.hpp"
#include "stm32l475xx.h"
#include "uart.hpp"
#include <gtest/gtest.h>

class UartTest : public ::testing::Test {
  protected:
    static constexpr uint8_t txPinNumber = 2;
    static constexpr uint8_t rxPinNumber = 3;
    USART_TypeDef mockUsart{};
    GPIO_TypeDef mockGpio{};
    Uart *uart = nullptr;
    Uart::Pin txPin{&mockGpio, txPinNumber, Gpio::AlternateFunction::af7};
    Uart::Pin rxPin{&mockGpio, rxPinNumber, Gpio::AlternateFunction::af7};
    void SetUp() override {
      // Initialize USART here if needed
      uart = new Uart(&mockUsart, {txPin, rxPin});
    }

    void TearDown() override {
      // Cleanup USART here if needed
      delete uart;
      uart = nullptr;
    }
};