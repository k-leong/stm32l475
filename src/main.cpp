#include <cstdint>
#include "stm32l475xx.h"
#include "gpio.hpp"

// Polled USART1 on PB6 (TX) / PB7 (RX), AF7. This is wired to the ST-LINK
// virtual COM port. The core stays on the default 4 MHz MSI clock.
class Uart {
public:
  static void init(std::uint32_t baud = 115200) {
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    // PB6 and PB7: alternate function mode, AF7 (USART1)
    GPIOB->MODER &= ~((3U << (6 * 2)) | (3U << (7 * 2)));
    GPIOB->MODER |=  ((2U << (6 * 2)) | (2U << (7 * 2)));
    GPIOB->AFR[0] &= ~((0xFU << (6 * 4)) | (0xFU << (7 * 4)));
    GPIOB->AFR[0] |=  ((7U << (6 * 4)) | (7U << (7 * 4)));

    USART1->BRR = SystemCoreClock / baud;  // OVER8 = 0
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
  }

  static void putChar(char c) {
    while (!(USART1->ISR & USART_ISR_TXE)) {}
    USART1->TDR = static_cast<std::uint8_t>(c);
  }

  static char getChar() {
    for (;;) {
      if (USART1->ISR & USART_ISR_ORE) {
          USART1->ICR = USART_ICR_ORECF;  // clear overrun so RX keeps working
      }
      if (USART1->ISR & USART_ISR_RXNE) {
          return static_cast<char>(USART1->RDR);
      }
    }
  }

  static void print(const char* s) {
    while (*s) {
      if (*s == '\n') putChar('\r');
      putChar(*s++);
    }
  }
};

// Reads digits until Enter, echoing as the user types. Non-digits are ignored.
static std::uint32_t readNumber() {
  std::uint32_t value = 0;
  bool gotDigit = false;

  for (;;) {
    const char c = Uart::getChar();

    if (c == '\r' || c == '\n') {
      if (gotDigit) {
          Uart::print("\n");
          return value;
      }
      continue;
    }
    if (c >= '0' && c <= '9') {
      Uart::putChar(c);
      gotDigit = true;
      if (value < 1000) {
          value = value * 10 + static_cast<std::uint32_t>(c - '0');
      }
    }
  }
}

int main() {
  Gpio led(GPIOB, 14);
  Uart::init();

  led.init(
    Gpio::Mode::output,
    Gpio::OutputType::push_pull,
    Gpio::OutputSpeed::low,
    Gpio::Pull::none
  );

  while (1) {
    Uart::print("Press 1 to turn on LED. Press 2 to turn off LED.\n");
    std::uint32_t n = readNumber();
    if (n == 1) {
      led.setState(Gpio::State::high);
      Uart::print("LED is ON.\n");
    } else if (n == 2) {
      led.setState(Gpio::State::low);
      Uart::print("LED is OFF.\n");
    } else {
      Uart::print("Invalid input. Please enter 1 or 2.\n");
    }

    // Temporary software delay
    for (volatile uint32_t i = 0; i < 500000; ++i) {
        // Wait
    }
  }
}