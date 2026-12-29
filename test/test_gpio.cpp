#include "gpio.hpp"
#include "stm32l475xx.h"
#include <gtest/gtest.h>

class GpioTest : public ::testing::Test {
  protected:
    static constexpr uint8_t testPin       = 5;
    static constexpr uint8_t bsrrLowOffset = 16;
    static constexpr uint8_t regSize       = 2;
    static constexpr uint8_t afSize        = 4;
    GPIO_TypeDef registers{};
    Gpio *pin = nullptr;
    void SetUp() override {
      // Initialize GPIO here if needed
      pin = new Gpio(&registers, static_cast<uint8_t>(testPin));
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
  EXPECT_EQ(registers.BSRR, 1U << testPin);
}

// Test setting the state of a GPIO pin to low
TEST_F(GpioTest, setStateLow) {
  pin->setState(Gpio::State::low);
  EXPECT_EQ(registers.BSRR, 1U << (testPin + bsrrLowOffset));
}

// Test initializing a GPIO pin with specific configuration
TEST_F(GpioTest, initializePin) {
  pin->init(Gpio::Mode::output, Gpio::OutputType::push_pull,
            Gpio::OutputSpeed::medium, Gpio::Pull::none,
            Gpio::AlternateFunction::af0);
  EXPECT_EQ(registers.MODER & (0x3U << (testPin * regSize)),
            0x1U << (testPin * regSize));
  EXPECT_EQ(registers.OTYPER & (0x1U << testPin), 0x0U << testPin);
  EXPECT_EQ(registers.OSPEEDR & (0x3U << (testPin * regSize)),
            0x1U << (testPin * regSize));
  EXPECT_EQ(registers.PUPDR & (0x3U << (testPin * regSize)),
            0x0U << (testPin * regSize));
  EXPECT_EQ(registers.AFR[0] & (0xFU << (testPin * afSize)),
            0x0U << (testPin * afSize));
}

// Test toggling the state of a GPIO pin
TEST_F(GpioTest, toggle) {
  pin->toggleState();
  EXPECT_EQ(registers.ODR, 1U << testPin);
  pin->toggleState();
  EXPECT_EQ(registers.ODR, 0U << testPin);
}

// Test setting the analog switch of a GPIO pin
TEST_F(GpioTest, analog) {
  pin->setAnalogSwitch(Gpio::AnalogSwitch::on);
  EXPECT_EQ(registers.ASCR, 1U << testPin);
  pin->setAnalogSwitch(Gpio::AnalogSwitch::off);
  EXPECT_EQ(registers.ASCR, 0U << testPin);
}