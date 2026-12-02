#pragma once

#include "stm32l475xx.h"

class gpio {
  public:
    enum class Mode : uint8_t {
      input = 0b00,
      output = 0b01,
      alternate = 0b10,
      analog = 0b11
    };
    enum class OutputType : uint8_t {
      push_pull = 0b0,
      open_drain = 0b1
    };
    enum class OutputSpeed : uint8_t {
      low = 0b00,
      medium = 0b01,
      high = 0b10,
      very_high = 0b11
    };
    enum class Pull : uint8_t {
      none = 0b00,
      pull_up = 0b01,
      pull_down = 0b10
    };
    enum class AlternateFunction : uint8_t {
      af0 = 0b0000,
      af1 = 0b0001,
      af2 = 0b0010,
      af3 = 0b0011,
      af4 = 0b0100,
      af5 = 0b0101,
      af6 = 0b0110,
      af7 = 0b0111,
      af8 = 0b1000,
      af9 = 0b1001,
      af10 = 0b1010,
      af11 = 0b1011,
      af12 = 0b1100,
      af13 = 0b1101,
      af14 = 0b1110,
      af15 = 0b1111
    };
    explicit gpio(GPIO_TypeDef* port, uint8_t pin);
    void init(Mode mode = Mode::input, OutputType outputType = OutputType::push_pull, OutputSpeed outputSpeed = OutputSpeed::low, Pull pull = Pull::none, AlternateFunction alternateFunction = AlternateFunction::af0);
  private:
    GPIO_TypeDef* const port;
    const uint8_t pin;

    void setMode(Mode mode);
    void setOutputType(OutputType outputType);
    void setOutputSpeed(OutputSpeed outputSpeed);
    void setPull(Pull pull);
    void setAlternateFunction(AlternateFunction alternateFunction);
};