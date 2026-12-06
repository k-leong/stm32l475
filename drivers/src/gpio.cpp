#include "gpio.hpp"

gpio::gpio(GPIO_TypeDef* port, uint8_t pin) : port(port), pin(pin) {}

void gpio::init(Mode mode, OutputType outputType, OutputSpeed outputSpeed, Pull pull, AlternateFunction alternateFunction) {
  setMode(mode);
  setOutputType(outputType);
  setOutputSpeed(outputSpeed);
  setPull(pull);
  setAlternateFunction(alternateFunction);
}

void gpio::setMode(Mode mode) {
  port->MODER &= ~(FIELD_MASK(MODE_BITS) << (pin * MODE_BITS)); // Clear the mode bits for the pin
  port->MODER |= (static_cast<uint32_t>(mode) << (pin * MODE_BITS)); // Set the new mode bits for the pin
}

void gpio::setOutputType(OutputType outputType) {
  port->OTYPER &= ~(FIELD_MASK(OUTPUT_TYPE_BITS) << pin); // Clear the output type bit for the pin
  port->OTYPER |= (static_cast<uint32_t>(outputType) << pin); // Set the new output type bit for the pin
}

void gpio::setOutputSpeed(OutputSpeed outputSpeed) {
  port->OSPEEDR &= ~(FIELD_MASK(OUTPUT_SPEED_BITS) << (pin * OUTPUT_SPEED_BITS)); // Clear the speed bits for the pin
  port->OSPEEDR |= (static_cast<uint32_t>(outputSpeed) << (pin * OUTPUT_SPEED_BITS)); // Set the new speed bits for the pin
}

void gpio::setPull(Pull pull) {
  port->PUPDR &= ~(FIELD_MASK(PULL_BITS) << (pin * PULL_BITS)); // Clear the pull-up/pull-down bits for the pin
  port->PUPDR |= (static_cast<uint32_t>(pull) << (pin * PULL_BITS)); // Set the new pull-up/pull-down bits for the pin
}

void gpio::setAlternateFunction(AlternateFunction alternateFunction) {
  if (((port->MODER >> (pin * MODE_BITS)) & FIELD_MASK(MODE_BITS)) == static_cast<uint32_t>(Mode::alternate)) { // Check if the pin is in alternate function mode
    if (pin < 8) {
      port->AFR[0] &= ~(FIELD_MASK(ALTERNATE_FUNCTION_BITS) << (pin * ALTERNATE_FUNCTION_BITS)); // Clear the alternate function bits for the pin
      port->AFR[0] |= (static_cast<uint32_t>(alternateFunction) << (pin * ALTERNATE_FUNCTION_BITS)); // Set the new alternate function bits for the pin
    }
    else if (pin <= 15 && pin >= 8){
      port->AFR[1] &= ~(FIELD_MASK(ALTERNATE_FUNCTION_BITS) << ((pin - 8) * ALTERNATE_FUNCTION_BITS)); // Clear the alternate function bits for the pin
      port->AFR[1] |= (static_cast<uint32_t>(alternateFunction) << ((pin - 8) * ALTERNATE_FUNCTION_BITS)); // Set the new alternate function bits for the pin
    }
  }
}

void gpio::setState(State state){
  if (state == State::high) {
    port->BSRR = (1 << pin); // Set the pin
  }
  else if (state == State::low) {
    port->BSRR = (1 << (pin + 16)); // Reset the pin
  }
}

void gpio::toggleState(){
  port->ODR ^= (1 << pin); // Toggle the pin
}

gpio::State gpio::getState() const {
  return (port->IDR & (1 << pin)) ? State::high : State::low; // Read the pin state
}

void gpio::setAnalogSwitch(AnalogSwitch analogSwitch) {
  if (analogSwitch == AnalogSwitch::on) {
    port->ASCR = (1 << pin); // Enable the analog switch for the pin
  }
  else if (analogSwitch == AnalogSwitch::off) {
    port->ASCR &= ~(1 << pin); // Disable the analog switch for the pin
  }
}