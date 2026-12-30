#include "rcc.hpp"

// Private helper functions for RCC initialization
namespace {
  RCC_TypeDef *registers = RCC;
  void enableMSI() {
    registers->CR &= ~RCC_CR_MSION_Msk; // clear MSI enable bit
    registers->CR |= RCC_CR_MSION;      // enable MSI
    while (!((registers->CR & RCC_CR_MSIRDY) != 0)) {
      // Wait for MSI to be ready
    }
  }
  void configureMSI() {
    registers->CR &= ~RCC_CR_MSIRANGE_Msk; // clear MSI range bits
    registers->CR &= ~RCC_CR_MSIRGSEL_Msk; // clear MSI range selection bit
    registers->CR |= RCC_CR_MSIRGSEL;      // enable MSI range selection
    registers->CR |= RCC_CR_MSIRANGE_6;    // set MSI range to 4 MHz
  }
  void configurePrescalers() {
    registers->CFGR &= ~RCC_CFGR_HPRE_Msk;  // clear AHB prescaler bits
    registers->CFGR |= RCC_CFGR_HPRE_DIV1;  // set AHB prescaler to 1
    registers->CFGR &= ~RCC_CFGR_PPRE1_Msk; // clear APB1 prescaler bits
    registers->CFGR |= RCC_CFGR_PPRE1_DIV1; // set APB1 prescaler to 1
    registers->CFGR &= ~RCC_CFGR_PPRE2_Msk; // clear APB2 prescaler bits
    registers->CFGR |= RCC_CFGR_PPRE2_DIV1; // set APB2 prescaler to 1
  }
  void selectSystemClock() {
    registers->CFGR &= ~RCC_CFGR_SW_Msk; // clear system clock switch bits
    registers->CFGR |= RCC_CFGR_SW_MSI;  // select MSI as system clock
    while ((registers->CFGR & RCC_CFGR_SWS_Msk) != RCC_CFGR_SWS_MSI) {
      // wait for MSI to be system clock
    }
  }
  uint32_t getCoreClockFrequency() { return SystemCoreClock; }
  uint32_t getAPB1ClockFrequency() {
    const uint32_t prescaler =
        (registers->CFGR & RCC_CFGR_PPRE1_Msk) >> RCC_CFGR_PPRE1_Pos;

    return getCoreClockFrequency() >> APBPrescTable[prescaler];
  }
  uint32_t getAPB2ClockFrequency() {
    const uint32_t prescaler =
        (registers->CFGR & RCC_CFGR_PPRE2_Msk) >> RCC_CFGR_PPRE2_Pos;

    return getCoreClockFrequency() >> APBPrescTable[prescaler];
  }
} // namespace

namespace rcc {
  void setRegisters(RCC_TypeDef *instance) { registers = instance; }
  void initMSI() {
    configureMSI();
    enableMSI();
    configurePrescalers();
    selectSystemClock();

    // update the system core clock variable after selecting the system clock
    SystemCoreClockUpdate();
  }
  // return the system clock frequency
  uint32_t getSystemClockFrequency() { return SystemCoreClock; }
  uint32_t getPeripheralClockFrequency(Peripheral peripheral) {
    switch (peripheral) {
    case Peripheral::gpioA:
    case Peripheral::gpioB:
    case Peripheral::gpioC:
    case Peripheral::gpioD:
    case Peripheral::gpioE:
    case Peripheral::gpioH:
      return getCoreClockFrequency();
    case Peripheral::usart2:
    case Peripheral::usart3:
    case Peripheral::i2c1:
    case Peripheral::i2c2:
    case Peripheral::i2c3:
      return getAPB1ClockFrequency();
    case Peripheral::usart1:
      return getAPB2ClockFrequency();
    default:
      return 0;
    }
  }
  bool enablePeripheralClock(Peripheral peripheral) {
    // Enable the peripheral clock
    switch (peripheral) {
    case Peripheral::gpioA:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
      break;
    case Peripheral::gpioB:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
      break;
    case Peripheral::gpioC:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
      break;
    case Peripheral::gpioD:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIODEN;
      break;
    case Peripheral::gpioE:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOEEN;
      break;
    case Peripheral::gpioH:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOHEN;
      break;
    case Peripheral::usart1:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
      registers->APB2ENR |= RCC_APB2ENR_USART1EN;
      break;
    case Peripheral::usart2:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
      registers->AHB2ENR |= RCC_AHB2ENR_GPIODEN;
      registers->APB1ENR1 |= RCC_APB1ENR1_USART2EN;
      break;
    case Peripheral::usart3:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
      registers->AHB2ENR |= RCC_AHB2ENR_GPIODEN;
      registers->APB1ENR1 |= RCC_APB1ENR1_USART3EN;
      break;
    case Peripheral::i2c1:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
      registers->APB1ENR1 |= RCC_APB1ENR1_I2C1EN;
      break;
    case Peripheral::i2c2:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
      registers->APB1ENR1 |= RCC_APB1ENR1_I2C2EN;
      break;
    case Peripheral::i2c3:
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
      registers->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
      registers->APB1ENR1 |= RCC_APB1ENR1_I2C3EN;
      break;
    case Peripheral::spi1:
    case Peripheral::spi2:
    case Peripheral::spi3:
      break;
    default:
      return false;
    }
    return true;
  }

  bool disablePeripheralClock(Peripheral peripheral) {
    // Disable the peripheral clock and reset the peripheral
    switch (peripheral) {
    case Peripheral::gpioA:
      registers->AHB2ENR &= ~RCC_AHB2ENR_GPIOAEN;
      registers->AHB2RSTR |= RCC_AHB2RSTR_GPIOARST;
      break;
    case Peripheral::gpioB:
      registers->AHB2ENR &= ~RCC_AHB2ENR_GPIOBEN;
      registers->AHB2RSTR |= RCC_AHB2RSTR_GPIOBRST;
      break;
    case Peripheral::gpioC:
      registers->AHB2ENR &= ~RCC_AHB2ENR_GPIOCEN;
      registers->AHB2RSTR |= RCC_AHB2RSTR_GPIOCRST;
      break;
    case Peripheral::gpioD:
      registers->AHB2ENR &= ~RCC_AHB2ENR_GPIODEN;
      registers->AHB2RSTR |= RCC_AHB2RSTR_GPIODRST;
      break;
    case Peripheral::gpioE:
      registers->AHB2ENR &= ~RCC_AHB2ENR_GPIOEEN;
      registers->AHB2RSTR |= RCC_AHB2RSTR_GPIOERST;
      break;
    case Peripheral::gpioH:
      registers->AHB2ENR &= ~RCC_AHB2ENR_GPIOHEN;
      registers->AHB2RSTR |= RCC_AHB2RSTR_GPIOHRST;
      break;
    case Peripheral::usart1:
      registers->APB2ENR &= ~RCC_APB2ENR_USART1EN;
      registers->APB2RSTR |= RCC_APB2RSTR_USART1RST;
      break;
    case Peripheral::usart2:
      registers->APB1ENR1 &= ~RCC_APB1ENR1_USART2EN;
      registers->APB1RSTR1 |= RCC_APB1RSTR1_USART2RST;
      break;
    case Peripheral::usart3:
      registers->APB1ENR1 &= ~RCC_APB1ENR1_USART3EN;
      registers->APB1RSTR1 |= RCC_APB1RSTR1_USART3RST;
      break;
    case Peripheral::i2c1:
      registers->APB1ENR1 &= ~RCC_APB1ENR1_I2C1EN;
      registers->APB1RSTR1 |= RCC_APB1RSTR1_I2C1RST;
      break;
    case Peripheral::i2c2:
      registers->APB1ENR1 &= ~RCC_APB1ENR1_I2C2EN;
      registers->APB1RSTR1 |= RCC_APB1RSTR1_I2C2RST;
      break;
    case Peripheral::i2c3:
      registers->APB1ENR1 &= ~RCC_APB1ENR1_I2C3EN;
      registers->APB1RSTR1 |= RCC_APB1RSTR1_I2C3RST;
      break;
    case Peripheral::spi1:
    case Peripheral::spi2:
    case Peripheral::spi3:
      break;
    default:
      return false;
    }
    return true;
  }

  bool enablePeripheralClock(USART_TypeDef *usart) {
    if (usart == USART1) {
      return enablePeripheralClock(Peripheral::usart1);
    }
    if (usart == USART2) {
      return enablePeripheralClock(Peripheral::usart2);
    }
    if (usart == USART3) {
      return enablePeripheralClock(Peripheral::usart3);
    }
    return false;
  }

  bool enablePeripheralClock(I2C_TypeDef *i2c) {
    if (i2c == I2C1) {
      return enablePeripheralClock(Peripheral::i2c1);
    }
    if (i2c == I2C2) {
      return enablePeripheralClock(Peripheral::i2c2);
    }
    if (i2c == I2C3) {
      return enablePeripheralClock(Peripheral::i2c3);
    }
    return false;
  }
} // namespace rcc