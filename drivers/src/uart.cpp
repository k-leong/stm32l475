#include "uart.hpp"

Uart::Uart(USART_TypeDef *usart, Pins pins) : m_usart(usart), m_pins(pins) {}

void Uart::init(std::uint32_t baud) {
  if (!isValidPinMapping(m_pins)) {
    // Invalid pin mapping for this UART instance
    return;
  }
  rcc::enablePeripheralClock(m_usart);
  // RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
  // RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

  // PB6 and PB7: alternate function mode, AF7 (USART1)
  GPIOB->MODER &= ~((3U << (6 * 2)) | (3U << (7 * 2)));
  GPIOB->MODER |= ((2U << (6 * 2)) | (2U << (7 * 2)));
  GPIOB->AFR[0] &= ~((0xFU << (6 * 4)) | (0xFU << (7 * 4)));
  GPIOB->AFR[0] |= ((7U << (6 * 4)) | (7U << (7 * 4)));

  USART1->BRR = SystemCoreClock / baud; // OVER8 = 0
  USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

void Uart::putChar(char character) {
  while (!(USART1->ISR & USART_ISR_TXE)) {
  }
  USART1->TDR = static_cast<std::uint8_t>(character);
}

char Uart::getChar() {
  for (;;) {
    if (USART1->ISR & USART_ISR_ORE) {
      USART1->ICR = USART_ICR_ORECF; // clear overrun so RX keeps working
    }
    if (USART1->ISR & USART_ISR_RXNE) {
      return static_cast<char>(USART1->RDR);
    }
  }
}

void Uart::print(const char *str) {
  while (*str) {
    if (*str == '\n')
      putChar('\r');
    putChar(*str++);
  }
}

bool Uart::isValidPinMapping(Pins pins) const {
  return pin_mapping::supports(
             static_cast<pin_mapping::Port>(pins.tx.port - GPIOA),
             pins.tx.pinNumber,
             static_cast<std::uint8_t>(pins.tx.alternateFunction),
             pin_mapping::Signal::USART1_TX) &&
         pin_mapping::supports(
             static_cast<pin_mapping::Port>(pins.rx.port - GPIOA),
             pins.rx.pinNumber,
             static_cast<std::uint8_t>(pins.rx.alternateFunction),
             pin_mapping::Signal::USART1_RX);
}