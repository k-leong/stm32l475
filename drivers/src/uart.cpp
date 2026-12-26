#include "uart.hpp"

Uart::Uart(USART_TypeDef *usart, Pins pins) : m_usart(usart), m_pins(pins) {}

bool Uart::init(std::uint32_t baud) {
  bool initialized = false;
  if (!isValidPinMapping(m_pins)) {
    // Invalid pin mapping for this UART instance
    return initialized;
  }
  if (!rcc::enablePeripheralClock(m_usart)) {
    // Failed to enable the peripheral clock for this UART instance
    return initialized;
  }
  if (!setPinMode(m_pins.tx, m_pins.rx)) {
    // Failed to set the pin mode for the TX and RX pins
    return initialized;
  }
  // PB6 and PB7: alternate function mode, AF7 (USART1)
  // GPIOB->MODER &= ~((3U << (6 * 2)) | (3U << (7 * 2)));
  // GPIOB->MODER |= ((2U << (6 * 2)) | (2U << (7 * 2)));
  // GPIOB->AFR[0] &= ~((0xFU << (6 * 4)) | (0xFU << (7 * 4)));
  // GPIOB->AFR[0] |= ((7U << (6 * 4)) | (7U << (7 * 4)));

  USART1->BRR = SystemCoreClock / baud; // OVER8 = 0
  USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;

  initialized = true;
  return initialized;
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

bool Uart::rxAvailable() const { return true; }

void Uart::write(const char *data, size_t length) {}

bool Uart::setPinMode(Pin tx, Pin rx) {
  // Set the mode of the TX and RX pins to alternate function
  tx.port->MODER &= ~((fieldMask(modeBits) << (tx.pinNumber * modeBits)));
  tx.port->MODER |= ((modeBits << (tx.pinNumber * modeBits)));
  rx.port->MODER &= ~((fieldMask(modeBits) << (rx.pinNumber * modeBits)));
  rx.port->MODER |= ((modeBits << (rx.pinNumber * modeBits)));

  // Set the alternate function for the TX and RX pins
  if (tx.pinNumber <= lowPinEnd && tx.pinNumber >= lowPinStart) {
    tx.port->AFR[0] &= ~((fieldMask(alternateFunctionBits)
                          << (tx.pinNumber * alternateFunctionBits)));
    tx.port->AFR[0] |= ((static_cast<std::uint8_t>(tx.alternateFunction)
                         << (tx.pinNumber * alternateFunctionBits)));
  } else if (tx.pinNumber <= highPinEnd && tx.pinNumber >= highPinStart) {
    tx.port->AFR[1] &=
        ~((fieldMask(alternateFunctionBits)
           << ((tx.pinNumber - highPinStart) * alternateFunctionBits)));
    tx.port->AFR[1] |=
        ((static_cast<std::uint8_t>(tx.alternateFunction)
          << ((tx.pinNumber - highPinStart) * alternateFunctionBits)));
  } else {
    return false;
  }
  if (rx.pinNumber <= lowPinEnd && rx.pinNumber >= lowPinStart) {
    rx.port->AFR[0] &= ~((fieldMask(alternateFunctionBits)
                          << (rx.pinNumber * alternateFunctionBits)));
    rx.port->AFR[0] |= ((static_cast<std::uint8_t>(rx.alternateFunction)
                         << (rx.pinNumber * alternateFunctionBits)));
  } else if (rx.pinNumber <= highPinEnd && rx.pinNumber >= highPinStart) {
    rx.port->AFR[1] &=
        ~((fieldMask(alternateFunctionBits)
           << ((rx.pinNumber - highPinStart) * alternateFunctionBits)));
    rx.port->AFR[1] |=
        ((static_cast<std::uint8_t>(rx.alternateFunction)
          << ((rx.pinNumber - highPinStart) * alternateFunctionBits)));
  } else {
    return false;
  }
  return true;
}