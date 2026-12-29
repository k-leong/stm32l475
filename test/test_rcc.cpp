#include "rcc.hpp"
#include "stm32l475xx.h"
#include <gtest/gtest.h>

class RccTest : public ::testing::Test {
  protected:
    RCC_TypeDef mockRegisters{};
    void SetUp() override { rcc::setRegisters(&mockRegisters); }
    void TearDown() override { rcc::setRegisters(RCC); }
};

TEST_F(RccTest, enablePeripheralClock) {
  EXPECT_TRUE(rcc::enablePeripheralClock(rcc::Peripheral::gpioA));

  EXPECT_NE(mockRegisters.AHB2ENR & RCC_AHB2ENR_GPIOAEN, 0U);
}