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

TEST_F(UartTest, putChar) {
  uart->putChar('A');
  EXPECT_EQ(mockUsart.TDR, 'A');
}

TEST_F(UartTest, getChar) {
  mockUsart.RDR = 'B';
  mockUsart.ICR |= USART_ICR_ORECF;
  mockUsart.ISR |= USART_ISR_RXNE;
  EXPECT_EQ(uart->getChar(), 'B');
}

TEST_F(UartTest, printString) {
  const char *str = "Hello";
  mockUsart.ICR |= USART_ICR_ORECF;
  mockUsart.ISR |= USART_ISR_RXNE;

  uart->print(str);
  EXPECT_EQ(mockUsart.TDR, str[strlen(str) - 1U]);
}

TEST_F(UartTest, printSingleChar) {
  const char *str = "A";
  mockUsart.ICR |= USART_ICR_ORECF;
  mockUsart.ISR |= USART_ISR_RXNE;

  uart->print(str);
  EXPECT_EQ(mockUsart.TDR, str[strlen(str) - 1U]);
}

TEST_F(UartTest, printEmptyString) {
  const char *str = "";
  mockUsart.ICR |= USART_ICR_ORECF;
  mockUsart.ISR |= USART_ISR_RXNE;

  uart->print(str);
  EXPECT_EQ(mockUsart.TDR, str[strlen(str) - 1U]);
}

TEST_F(UartTest, isRxReady) {
  mockUsart.ISR |= USART_ISR_RXNE;
  EXPECT_TRUE(uart->rxAvailable());
}

TEST_F(UartTest, isRxNotReady) {
  mockUsart.ISR &= ~USART_ISR_RXNE;
  EXPECT_FALSE(uart->rxAvailable());
}

TEST_F(UartTest, writeString) {
  const char *str = "Hello";
  mockUsart.ICR |= USART_ICR_ORECF;
  mockUsart.ISR |= USART_ISR_RXNE;

  uart->write(str, strlen(str));
  EXPECT_EQ(mockUsart.TDR, str[strlen(str) - 1U]);
}