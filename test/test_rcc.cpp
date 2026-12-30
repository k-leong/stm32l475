#include "rcc.hpp"
#include "stm32l475xx.h"
#include <gtest/gtest.h>

class RccTest : public ::testing::Test {
  protected:
    RCC_TypeDef mockRegisters{};
    USART_TypeDef mockUsart{};
    I2C_TypeDef mockI2c{};
    static constexpr auto mockPeripheral = static_cast<rcc::Peripheral>(-1);
    void SetUp() override { rcc::setRegisters(&mockRegisters); }
    void TearDown() override { rcc::setRegisters(RCC); }
};

TEST_F(RccTest, enablePeripheralClock) {
  EXPECT_TRUE(rcc::enablePeripheralClock(rcc::Peripheral::gpioA));
  EXPECT_NE(mockRegisters.AHB2ENR & RCC_AHB2ENR_GPIOAEN, 0U);

  EXPECT_FALSE(rcc::enablePeripheralClock(mockPeripheral));
}

TEST_F(RccTest, disablePeripheralClock) {
  EXPECT_TRUE(rcc::disablePeripheralClock(rcc::Peripheral::gpioA));
  EXPECT_EQ(mockRegisters.AHB2ENR & RCC_AHB2ENR_GPIOAEN, 0U);

  EXPECT_FALSE(rcc::disablePeripheralClock(mockPeripheral));
}

TEST_F(RccTest, initializeMSI) {
  mockRegisters.CR |= RCC_CR_MSIRDY;
  mockRegisters.CFGR |= RCC_CFGR_SWS_MSI;
  mockRegisters.CFGR |= RCC_CFGR_HPRE_DIV1;
  mockRegisters.CFGR |= RCC_CFGR_PPRE1_DIV1;
  mockRegisters.CFGR |= RCC_CFGR_PPRE2_DIV1;

  rcc::initMSI();
  EXPECT_NE(mockRegisters.CR & RCC_CR_MSION, 0U);
  EXPECT_EQ(mockRegisters.CFGR & RCC_CFGR_HPRE_DIV1, 0U);
  EXPECT_EQ(mockRegisters.CFGR & RCC_CFGR_PPRE1_DIV1, 0U);
  EXPECT_EQ(mockRegisters.CFGR & RCC_CFGR_PPRE2_DIV1, 0U);
  EXPECT_EQ(mockRegisters.CFGR & RCC_CFGR_SW_MSI, 0U);
}

TEST_F(RccTest, enableUsartClock) {
  EXPECT_TRUE(rcc::enablePeripheralClock(rcc::Peripheral::usart1));

  EXPECT_NE(mockRegisters.AHB2ENR & RCC_AHB2ENR_GPIOAEN, 0U);
  EXPECT_NE(mockRegisters.AHB2ENR & RCC_AHB2ENR_GPIOBEN, 0U);
  EXPECT_NE(mockRegisters.APB2ENR & RCC_APB2ENR_USART1EN, 0U);
}

TEST_F(RccTest, enableI2cClock) {
  EXPECT_TRUE(rcc::enablePeripheralClock(rcc::Peripheral::i2c1));

  EXPECT_NE(mockRegisters.AHB2ENR & RCC_AHB2ENR_GPIOBEN, 0U);
  EXPECT_NE(mockRegisters.AHB2ENR & RCC_AHB2ENR_GPIOCEN, 0U);
  EXPECT_NE(mockRegisters.APB1ENR1 & RCC_APB1ENR1_I2C1EN, 0U);
}

TEST_F(RccTest, getPeripheralClockFrequency) {
  EXPECT_EQ(rcc::getPeripheralClockFrequency(rcc::Peripheral::gpioA),
            SystemCoreClock);
  EXPECT_EQ(rcc::getPeripheralClockFrequency(rcc::Peripheral::usart2),
            SystemCoreClock >>
                APBPrescTable[(mockRegisters.CFGR & RCC_CFGR_PPRE1_Msk) >>
                              RCC_CFGR_PPRE1_Pos]);
  EXPECT_EQ(rcc::getPeripheralClockFrequency(rcc::Peripheral::usart1),
            SystemCoreClock >>
                APBPrescTable[(mockRegisters.CFGR & RCC_CFGR_PPRE2_Msk) >>
                              RCC_CFGR_PPRE2_Pos]);
}