#pragma once

#include "stm32l475xx.h"

namespace {
  constexpr uint8_t MODE_BITS = 2; // Each pin has 2 bits for mode
  constexpr uint8_t OUTPUT_TYPE_BITS = 1; // Each pin has 1 bit for output type
  constexpr uint8_t OUTPUT_SPEED_BITS = 2; // Each pin has 2 bits for output speed
  constexpr uint8_t PULL_BITS = 2; // Each pin has 2 bits for pull-up/pull-down
  constexpr uint8_t ALTERNATE_FUNCTION_BITS = 4; // Each pin has 4 bits for alternate function

  constexpr uint32_t FIELD_MASK(uint8_t width) {
    return (1U << width) - 1U;
  }
}

class gpio {
  public:
    enum class Mode : uint8_t {
      input = 0,
      output = 1,
      alternate = 2,
      analog = 3
    };
    enum class OutputType : uint8_t {
      push_pull = 0,
      open_drain = 1
    };
    enum class OutputSpeed : uint8_t {
      low = 0,
      medium = 1,
      high = 2,
      very_high = 3
    };
    enum class Pull : uint8_t {
      none = 0,
      pull_up = 1,
      pull_down = 2
    };
    enum class AlternateFunction : uint8_t {
      af0 = 0, af1 = 1, af2 = 2, af3 = 3,
      af4 = 4, af5 = 5, af6 = 6, af7 = 7,
      af8 = 8, af9 = 9, af10 = 10, af11 = 11,
      af12 = 12, af13 = 13, af14 = 14, af15 = 15
    };
    enum class State : uint8_t {
      low = 0,
      high = 1
    };
    enum class AnalogSwitch : uint8_t {
      off = 0,
      on = 1
    };
    explicit gpio(GPIO_TypeDef* port, uint8_t pin);
    void init(Mode mode = Mode::input, 
      OutputType outputType = OutputType::push_pull, 
      OutputSpeed outputSpeed = OutputSpeed::low, 
      Pull pull = Pull::none, 
      AlternateFunction alternateFunction = AlternateFunction::af0);

    void setState(State state);
    State getState() const;
    void toggleState();
    void setAnalogSwitch(AnalogSwitch analogSwitch);
  private:
    GPIO_TypeDef* const port;
    const uint8_t pin;

    void setMode(Mode mode);
    void setOutputType(OutputType outputType);
    void setOutputSpeed(OutputSpeed outputSpeed);
    void setPull(Pull pull);
    void setAlternateFunction(AlternateFunction alternateFunction);
};