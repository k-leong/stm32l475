#include "gpio.hpp"
#include "stm32l475xx.h"
#include <gtest/gtest.h>

class GpioTest : public ::testing::Test {
  protected:
    GPIO_TypeDef registers{};
    Gpio *pin = nullptr;
    void SetUp() override {
      // Initialize GPIO here if needed
      pin = new Gpio(&registers, static_cast<uint8_t>(5));
    }

    void TearDown() override {
      // Cleanup GPIO here if needed
      delete pin;
      pin = nullptr;
    }
};

// Test setting and getting the state of a GPIO pin
TEST_F(GpioTest, setStateHigh) {
  pin->setState(Gpio::State::high);
  EXPECT_EQ(registers.BSRR, 1U << 5);
}

TEST_F(GpioTest, setStateLow) {
  pin->setState(Gpio::State::low);
  EXPECT_EQ(registers.BSRR, 1U << (5 + 16));
}