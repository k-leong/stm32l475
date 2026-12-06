#include "gpio.hpp"

Gpio::Gpio(GPIO_TypeDef* port, uint8_t pin) : port(port), pin(pin) {}

void Gpio::init(Mode mode, OutputType outputType, OutputSpeed outputSpeed, Pull pull, AlternateFunction alternateFunction) {
  setMode(mode);
  setOutputType(outputType);
  setOutputSpeed(outputSpeed);
  setPull(pull);
  setAlternateFunction(alternateFunction);
}

void Gpio::setMode(Mode mode) {
  port->MODER &= ~(fieldMask(modeBits) << (pin * modeBits)); // Clear the mode bits for the pin
  port->MODER |= (static_cast<uint32_t>(mode) << (pin * modeBits)); // Set the new mode bits for the pin
}

void Gpio::setOutputType(OutputType outputType) {
  port->OTYPER &= ~(fieldMask(outputTypeBits) << pin); // Clear the output type bit for the pin
  port->OTYPER |= (static_cast<uint32_t>(outputType) << pin); // Set the new output type bit for the pin
}

void Gpio::setOutputSpeed(OutputSpeed outputSpeed) {
  port->OSPEEDR &= ~(fieldMask(outputSpeedBits) << (pin * outputSpeedBits)); // Clear the speed bits for the pin
  port->OSPEEDR |= (static_cast<uint32_t>(outputSpeed) << (pin * outputSpeedBits)); // Set the new speed bits for the pin
}

void Gpio::setPull(Pull pull) {
  port->PUPDR &= ~(fieldMask(pullBits) << (pin * pullBits)); // Clear the pull-up/pull-down bits for the pin
  port->PUPDR |= (static_cast<uint32_t>(pull) << (pin * pullBits)); // Set the new pull-up/pull-down bits for the pin
}

void Gpio::setAlternateFunction(AlternateFunction alternateFunction) {
  if (((port->MODER >> (pin * modeBits)) & fieldMask(modeBits)) == static_cast<uint32_t>(Mode::alternate)) { // Check if the pin is in alternate function mode
    if (pin < 8) {
      port->AFR[0] &= ~(fieldMask(alternateFunctionBits) << (pin * alternateFunctionBits)); // Clear the alternate function bits for the pin
      port->AFR[0] |= (static_cast<uint32_t>(alternateFunction) << (pin * alternateFunctionBits)); // Set the new alternate function bits for the pin
    }
    else if (pin <= 15 && pin >= 8){
      port->AFR[1] &= ~(fieldMask(alternateFunctionBits) << ((pin - 8) * alternateFunctionBits)); // Clear the alternate function bits for the pin
      port->AFR[1] |= (static_cast<uint32_t>(alternateFunction) << ((pin - 8) * alternateFunctionBits)); // Set the new alternate function bits for the pin
    }
  }
}

void Gpio::setState(State state){
  if (state == State::high) {
    port->BSRR = (1 << pin); // Set the pin
  }
  else if (state == State::low) {
    port->BSRR = (1 << (pin + 16)); // Reset the pin
  }
}

void Gpio::toggleState(){
  port->ODR ^= (1 << pin); // Toggle the pin
}

Gpio::State Gpio::getState() const {
  return (port->IDR & (1 << pin)) ? State::high : State::low; // Read the pin state
}

void Gpio::setAnalogSwitch(AnalogSwitch analogSwitch) {
  if (analogSwitch == AnalogSwitch::on) {
    port->ASCR = (1 << pin); // Enable the analog switch for the pin
  }
  else if (analogSwitch == AnalogSwitch::off) {
    port->ASCR &= ~(1 << pin); // Disable the analog switch for the pin
  }
}