#include "uart.hpp"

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

Uart::Uart(USART_TypeDef *usart, Pins pins) : m_usart(usart), m_pins(pins) {}

Uart::InitStatus Uart::init(std::uint32_t baud) {
  // Invalid pin mapping for this UART instance
  if (!isValidPinMapping(m_usart, m_pins)) {
    return InitStatus::invalidPinMapping;
  }
  // Failed to enable the peripheral clock for this UART instance
  if (!rcc::enablePeripheralClock(m_usart)) {
    return InitStatus::clockEnableFailed;
  }
  // Failed to set the pin mode for the TX and RX pins
  if (!setPinMode(m_pins.tx, m_pins.rx)) {
    return InitStatus::pinConfigurationFailed;
  }
  // Failed to set the baud rate for this UART instance
  if (!setBaudRate(baud)) {
    return InitStatus::invalidBaudRate;
  }
  // Failed to enable the UART instance
  if (!enableUart()) {
    return InitStatus::uartEnableFailed;
  }

  return InitStatus::success;
}

void Uart::putChar(char character) {
  while (!((m_usart->ISR & USART_ISR_TXE) == 0U)) {
  }
  m_usart->TDR = static_cast<std::uint8_t>(character);
}

char Uart::getChar() {
  for (;;) {
    if ((m_usart->ICR & USART_ISR_ORE) != 0U) {
      m_usart->ICR = USART_ICR_ORECF; // clear overrun so RX keeps working
    }
    if ((m_usart->ISR & USART_ISR_RXNE) != 0U) {
      return static_cast<char>(m_usart->RDR);
    }
  }
}

void Uart::print(const char *str) {
  while (*str != 0U) {
    if (*str == '\n') {
      putChar('\r');
    }
    putChar(*str++);
  }
}

bool Uart::isValidPinMapping(USART_TypeDef *usart, Pins pins) {
  return pin_mapping::supports(
             static_cast<pin_mapping::Port>(pins.tx.port - GPIOA),
             pins.tx.pinNumber,
             static_cast<std::uint8_t>(pins.tx.alternateFunction),
             getTxSignal(usart)) &&
         pin_mapping::supports(
             static_cast<pin_mapping::Port>(pins.rx.port - GPIOA),
             pins.rx.pinNumber,
             static_cast<std::uint8_t>(pins.rx.alternateFunction),
             getRxSignal(usart));
}

bool Uart::rxAvailable() const { return (m_usart->ISR & USART_ISR_RXNE) != 0U; }

void Uart::write(const char *data, size_t length) {
  for (size_t i = 0; i < length; i++) {
    putChar(data[i]);
  }
}

bool Uart::setPinMode(Pin txPin, Pin rxPin) {
  // Set the mode of the TX and RX pins to alternate function
  txPin.port->MODER &= ~((fieldMask(modeBits) << (txPin.pinNumber * modeBits)));
  txPin.port->MODER |= ((modeBits << (txPin.pinNumber * modeBits)));
  rxPin.port->MODER &= ~((fieldMask(modeBits) << (rxPin.pinNumber * modeBits)));
  rxPin.port->MODER |= ((modeBits << (rxPin.pinNumber * modeBits)));

  // Set the alternate function for the TX and RX pins
  if (txPin.pinNumber <= lowPinEnd && txPin.pinNumber >= lowPinStart) {
    txPin.port->AFR[0] &= ~((fieldMask(alternateFunctionBits)
                             << (txPin.pinNumber * alternateFunctionBits)));
    txPin.port->AFR[0] |= ((static_cast<std::uint8_t>(txPin.alternateFunction)
                            << (txPin.pinNumber * alternateFunctionBits)));
  } else if (txPin.pinNumber <= highPinEnd && txPin.pinNumber >= highPinStart) {
    txPin.port->AFR[1] &=
        ~((fieldMask(alternateFunctionBits)
           << ((txPin.pinNumber - highPinStart) * alternateFunctionBits)));
    txPin.port->AFR[1] |=
        ((static_cast<std::uint8_t>(txPin.alternateFunction)
          << ((txPin.pinNumber - highPinStart) * alternateFunctionBits)));
  } else {
    return false;
  }
  if (rxPin.pinNumber <= lowPinEnd && rxPin.pinNumber >= lowPinStart) {
    rxPin.port->AFR[0] &= ~((fieldMask(alternateFunctionBits)
                             << (rxPin.pinNumber * alternateFunctionBits)));
    rxPin.port->AFR[0] |= ((static_cast<std::uint8_t>(rxPin.alternateFunction)
                            << (rxPin.pinNumber * alternateFunctionBits)));
  } else if (rxPin.pinNumber <= highPinEnd && rxPin.pinNumber >= highPinStart) {
    rxPin.port->AFR[1] &=
        ~((fieldMask(alternateFunctionBits)
           << ((rxPin.pinNumber - highPinStart) * alternateFunctionBits)));
    rxPin.port->AFR[1] |=
        ((static_cast<std::uint8_t>(rxPin.alternateFunction)
          << ((rxPin.pinNumber - highPinStart) * alternateFunctionBits)));
  } else {
    return false;
  }
  return true;
}

bool Uart::setBaudRate(std::uint32_t baud) {
  // Calculate the baud rate based on the system clock frequency
  const std::uint32_t systemClockFrequency = rcc::getSystemClockFrequency();
  const std::uint32_t clockDivisor         = systemClockFrequency / baud;
  if (clockDivisor == 0) {
    return false;
  }
  m_usart->BRR = clockDivisor;
  return true;
}

bool Uart::enableUart() {
  m_usart->CR1 |= USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
  return (m_usart->CR1 & (USART_CR1_UE | USART_CR1_TE | USART_CR1_RE)) !=
         (USART_CR1_UE | USART_CR1_TE | USART_CR1_RE);
}

pin_mapping::Signal Uart::getTxSignal(USART_TypeDef *usart) {
  if (usart == USART1) {
    return pin_mapping::Signal::USART1_TX;
  }
  if (usart == USART2) {
    return pin_mapping::Signal::USART2_TX;
  }
  if (usart == USART3) {
    return pin_mapping::Signal::USART3_TX;
  }
  return pin_mapping::Signal::INVALID;
}

pin_mapping::Signal Uart::getRxSignal(USART_TypeDef *usart) {
  if (usart == USART1) {
    return pin_mapping::Signal::USART1_RX;
  }
  if (usart == USART2) {
    return pin_mapping::Signal::USART2_RX;
  }
  if (usart == USART3) {
    return pin_mapping::Signal::USART3_RX;
  }
  return pin_mapping::Signal::INVALID;
}