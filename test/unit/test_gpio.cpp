#include "gpio.hpp"
#include "stm32l475xx.h"
#include <gtest/gtest.h>

#define BSRR_LOW_OFFSET 16
#define TEST_PIN 5
#define REG_SIZE 2
#define AF_SIZE 4

class GpioTest : public ::testing::Test {
  protected:
    GPIO_TypeDef registers{};
    Gpio *pin = nullptr;
    void SetUp() override {
      // Initialize GPIO here if needed
      pin = new Gpio(&registers, static_cast<uint8_t>(TEST_PIN));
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
  EXPECT_EQ(registers.BSRR, 1U << TEST_PIN);
}

TEST_F(GpioTest, setStateLow) {
  pin->setState(Gpio::State::low);
  EXPECT_EQ(registers.BSRR, 1U << (TEST_PIN + BSRR_LOW_OFFSET));
}

TEST_F(GpioTest, initializePin) {
  pin->init(Gpio::Mode::output, Gpio::OutputType::push_pull,
            Gpio::OutputSpeed::medium, Gpio::Pull::none,
            Gpio::AlternateFunction::af0);
  EXPECT_EQ(registers.MODER & (0x3U << (TEST_PIN * REG_SIZE)), 0x1U << (TEST_PIN * REG_SIZE));
  EXPECT_EQ(registers.OTYPER & (0x1U << TEST_PIN), 0x0U << TEST_PIN);
  EXPECT_EQ(registers.OSPEEDR & (0x3U << (TEST_PIN * REG_SIZE)), 0x1U << (TEST_PIN * REG_SIZE));
  EXPECT_EQ(registers.PUPDR & (0x3U << (TEST_PIN * REG_SIZE)), 0x0U << (TEST_PIN * REG_SIZE));
  EXPECT_EQ(registers.AFR[0] & (0xFU << (TEST_PIN * AF_SIZE)), 0x0U << (TEST_PIN * AF_SIZE));
}