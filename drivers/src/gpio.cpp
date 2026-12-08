#include "gpio.hpp"

Gpio::Gpio(GPIO_TypeDef* port, uint8_t pin) : m_port(port), m_pin(pin) {}

void Gpio::init(Mode mode, OutputType outputType, OutputSpeed outputSpeed, Pull pull, AlternateFunction alternateFunction) {
  setMode(mode);
  setOutputType(outputType);
  setOutputSpeed(outputSpeed);
  setPull(pull);
  setAlternateFunction(alternateFunction);
}

void Gpio::setMode(Mode mode) {
  m_port->MODER &= ~(fieldMask(modeBits) << (m_pin * modeBits)); // Clear the mode bits for the pin
  m_port->MODER |= (static_cast<uint32_t>(mode) << (m_pin * modeBits)); // Set the new mode bits for the pin
}

void Gpio::setOutputType(OutputType outputType) {
  m_port->OTYPER &= ~(fieldMask(outputTypeBits) << m_pin); // Clear the output type bit for the pin
  m_port->OTYPER |= (static_cast<uint32_t>(outputType) << m_pin); // Set the new output type bit for the pin
}

void Gpio::setOutputSpeed(OutputSpeed outputSpeed) {
  m_port->OSPEEDR &= ~(fieldMask(outputSpeedBits) << (m_pin * outputSpeedBits)); // Clear the speed bits for the pin
  m_port->OSPEEDR |= (static_cast<uint32_t>(outputSpeed) << (m_pin * outputSpeedBits)); // Set the new speed bits for the pin
}

void Gpio::setPull(Pull pull) {
  m_port->PUPDR &= ~(fieldMask(pullBits) << (m_pin * pullBits)); // Clear the pull-up/pull-down bits for the pin
  m_port->PUPDR |= (static_cast<uint32_t>(pull) << (m_pin * pullBits)); // Set the new pull-up/pull-down bits for the pin
}

void Gpio::setAlternateFunction(AlternateFunction alternateFunction) {
  if (((m_port->MODER >> (m_pin * modeBits)) & fieldMask(modeBits)) == static_cast<uint32_t>(Mode::alternate)) { // Check if the pin is in alternate function mode
    if (m_pin < 8) {
      m_port->AFR[0] &= ~(fieldMask(alternateFunctionBits) << (m_pin * alternateFunctionBits)); // Clear the alternate function bits for the pin
      m_port->AFR[0] |= (static_cast<uint32_t>(alternateFunction) << (m_pin * alternateFunctionBits)); // Set the new alternate function bits for the pin
    }
    else if (m_pin <= 15 && m_pin >= 8){
      m_port->AFR[1] &= ~(fieldMask(alternateFunctionBits) << ((m_pin - 8) * alternateFunctionBits)); // Clear the alternate function bits for the pin
      m_port->AFR[1] |= (static_cast<uint32_t>(alternateFunction) << ((m_pin - 8) * alternateFunctionBits)); // Set the new alternate function bits for the pin
    }
  }
}

void Gpio::setState(State state){
  if (state == State::high) {
    m_port->BSRR = (1 << m_pin); // Set the pin
  }
  else if (state == State::low) {
    m_port->BSRR = (1 << (m_pin + 16)); // Reset the pin
  }
}

void Gpio::toggleState(){
  m_port->ODR ^= (1 << m_pin); // Toggle the pin
}

Gpio::State Gpio::getState() const {
  return (m_port->IDR & (1 << m_pin)) ? State::high : State::low; // Read the pin state
}

void Gpio::setAnalogSwitch(AnalogSwitch analogSwitch) {
  if (analogSwitch == AnalogSwitch::on) {
    m_port->ASCR = (1 << m_pin); // Enable the analog switch for the pin
  }
  else if (analogSwitch == AnalogSwitch::off) {
    m_port->ASCR &= ~(1 << m_pin); // Disable the analog switch for the pin
  }
} 