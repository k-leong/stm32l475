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

}

void gpio::setOutputType(OutputType outputType) {

}

void gpio::setOutputSpeed(OutputSpeed outputSpeed) {

}

void gpio::setPull(Pull pull) {

}

void gpio::setAlternateFunction(AlternateFunction alternateFunction) {

}