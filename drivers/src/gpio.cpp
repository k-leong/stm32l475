#include "gpio.hpp"

namespace {
  // Each pin has 2 bits for mode
  constexpr uint8_t modeBits = 2;
  // Each pin has 1 bit for output type
  constexpr uint8_t outputTypeBits = 1;
  // Each pin has 2 bits for output speed
  constexpr uint8_t outputSpeedBits = 2;
  // Each pin has 2 bits for pull-up/pull-down
  constexpr uint8_t pullBits = 2;
  // Each pin has 4 bits for alternate function
  constexpr uint8_t alternateFunctionBits = 4;
  // High and Low pin numbers for GPIO ports
  constexpr uint8_t lowPinStart    = 0;
  constexpr uint8_t lowPinEnd      = 7;
  constexpr uint8_t highPinStart   = 8;
  constexpr uint8_t highPinEnd     = 15;
  constexpr uint8_t bitResetOffset = 16;

  constexpr uint32_t fieldMask(uint8_t width) { return (1U << width) - 1U; }
} // namespace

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
    if (m_pin <= lowPinEnd && m_pin >= lowPinStart) {
      // Clear the alternate function bits for the pin
      m_port->AFR[0] &= ~(fieldMask(alternateFunctionBits)
                          << (m_pin * alternateFunctionBits));
      // Set the new alternate function bits for the pin
      m_port->AFR[0] |= (static_cast<uint32_t>(alternateFunction)
                         << (m_pin * alternateFunctionBits));
    } else if (m_pin <= highPinEnd && m_pin >= highPinStart) {
      // Clear the alternate function bits for the pin
      m_port->AFR[1] &= ~(fieldMask(alternateFunctionBits)
                          << ((m_pin - highPinStart) * alternateFunctionBits));
      // Set the new alternate function bits for the pin
      m_port->AFR[1] |= (static_cast<uint32_t>(alternateFunction)
                         << ((m_pin - highPinStart) * alternateFunctionBits));
    }
  }
}

void Gpio::setState(State state) {
  if (state == State::high) {
    // Set the pin
    m_port->BSRR = (1 << m_pin);
  } else if (state == State::low) {
    // Reset the pin
    m_port->BSRR = (1 << (m_pin + bitResetOffset));
  }
}

void Gpio::toggleState() {
  // Toggle the pin
  m_port->ODR ^= (1 << m_pin);
}

Gpio::State Gpio::getState() const {
  // Read the pin state
  return ((m_port->IDR & static_cast<uint32_t>(1U << m_pin)) != 0U)
             ? State::high
             : State::low;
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