#include "gpio.hpp"
#include "stm32l475xx.h"
#include "uart.hpp"
#include <gtest/gtest.h>

class UartTest : public ::testing::Test {
  protected:
    static constexpr uint8_t txPinNumber = 2;
    static constexpr uint8_t rxPinNumber = 3;
    USART_TypeDef fakeUsart{};
    GPIO_TypeDef fakeGpio{};
    Uart *uart = nullptr;
    Uart::Pin txPin{&fakeGpio, txPinNumber, Gpio::AlternateFunction::af7};
    Uart::Pin rxPin{&fakeGpio, rxPinNumber, Gpio::AlternateFunction::af7};
    void SetUp() override {
      // Initialize USART here if needed
      uart = new Uart(&fakeUsart, {txPin, rxPin});
    }

    void TearDown() override {
      // Cleanup USART here if needed
      delete uart;
      uart = nullptr;
    }
};