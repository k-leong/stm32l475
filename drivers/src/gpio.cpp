#include "gpio.hpp"

Gpio::Gpio(GPIO_TypeDef *port, uint8_t pin) : m_port(port), m_pin(pin) {}

void Gpio::init(Mode mode, OutputType outputType, OutputSpeed outputSpeed,
                Pull pull, AlternateFunction alternateFunction) {
  setMode(mode);
  setOutputType(outputType);
  setOutputSpeed(outputSpeed);
  setPull(pull);
  setAlternateFunction(alternateFunction);
}

void Gpio::setMode(Mode mode) {
  // Clear the mode bits for the pin
  m_port->MODER &= ~(fieldMask(modeBits) << (m_pin * modeBits));
  // Set the new mode bits for the pin
  m_port->MODER |= (static_cast<uint32_t>(mode) << (m_pin * modeBits));
}

void Gpio::setOutputType(OutputType outputType) {
  // Clear the output type bit for the pin
  m_port->OTYPER &= ~(fieldMask(outputTypeBits) << m_pin);
  // Set the new output type bit for the pin
  m_port->OTYPER |= (static_cast<uint32_t>(outputType) << m_pin);
}

void Gpio::setOutputSpeed(OutputSpeed outputSpeed) {
  // Clear the speed bits for the pin
  m_port->OSPEEDR &= ~(fieldMask(outputSpeedBits) << (m_pin * outputSpeedBits));
  // Set the new speed bits for the pin
  m_port->OSPEEDR |=
      (static_cast<uint32_t>(outputSpeed) << (m_pin * outputSpeedBits));
}

void Gpio::setPull(Pull pull) {
  // Clear the pull-up/pull-down bits for the pin
  m_port->PUPDR &= ~(fieldMask(pullBits) << (m_pin * pullBits));
  // Set the new pull-up/pull-down bits for the pin
  m_port->PUPDR |= (static_cast<uint32_t>(pull) << (m_pin * pullBits));
}

void Gpio::setAlternateFunction(AlternateFunction alternateFunction) {
  // Check if the pin is in alternate function mode
  if (((m_port->MODER >> (m_pin * modeBits)) & fieldMask(modeBits)) ==
      static_cast<uint32_t>(Mode::alternate)) {
    if (m_pin < 8) {
      // Clear the alternate function bits for the pin
      m_port->AFR[0] &= ~(fieldMask(alternateFunctionBits)
                          << (m_pin * alternateFunctionBits));
      // Set the new alternate function bits for the pin
      m_port->AFR[0] |= (static_cast<uint32_t>(alternateFunction)
                         << (m_pin * alternateFunctionBits));
    } else if (m_pin <= 15 && m_pin >= 8) {
      // Clear the alternate function bits for the pin
      m_port->AFR[1] &= ~(fieldMask(alternateFunctionBits)
                          << ((m_pin - 8) * alternateFunctionBits));
      // Set the new alternate function bits for the pin
      m_port->AFR[1] |= (static_cast<uint32_t>(alternateFunction)
                         << ((m_pin - 8) * alternateFunctionBits));
    }
  }
}

void Gpio::setState(State state) {
  if (state == State::high) {
    // Set the pin
    m_port->BSRR = (1 << m_pin);
  } else if (state == State::low) {
    // Reset the pin
    m_port->BSRR = (1 << (m_pin + 16));
  }
}

void Gpio::toggleState() {
  // Toggle the pin
  m_port->ODR ^= (1 << m_pin);
}

Gpio::State Gpio::getState() const {
  // Read the pin state
  return (m_port->IDR & (1 << m_pin)) ? State::high : State::low;
}

void Gpio::setAnalogSwitch(AnalogSwitch analogSwitch) {
  if (analogSwitch == AnalogSwitch::on) {
    // Enable the analog switch for the pin
    m_port->ASCR = (1 << m_pin);
  } else if (analogSwitch == AnalogSwitch::off) {
    // Disable the analog switch for the pin
    m_port->ASCR &= ~(1 << m_pin);
  }
}