#include "rcc.hpp"

// Private helper functions for RCC initialization
namespace {
  void enableMSI() {
    RCC->CR &= ~RCC_CR_MSION_Msk; // clear MSI enable bit
    RCC->CR |= RCC_CR_MSION;      // enable MSI
    while (!((RCC->CR & RCC_CR_MSIRDY) == 1U)) {
      // Wait for MSI to be ready
    }
  }
  void configureMSI() {
    RCC->CR &= ~RCC_CR_MSIRANGE_Msk; // clear MSI range bits
    RCC->CR &= ~RCC_CR_MSIRGSEL_Msk; // clear MSI range selection bit
    RCC->CR |= RCC_CR_MSIRGSEL;      // enable MSI range selection
    RCC->CR |= RCC_CR_MSIRANGE_6;    // set MSI range to 4 MHz
  }
  void configurePrescalers() {
    RCC->CFGR &= ~RCC_CFGR_HPRE_Msk;  // clear AHB prescaler bits
    RCC->CFGR |= RCC_CFGR_HPRE_DIV1;  // set AHB prescaler to 1
    RCC->CFGR &= ~RCC_CFGR_PPRE1_Msk; // clear APB1 prescaler bits
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV1; // set APB1 prescaler to 1
    RCC->CFGR &= ~RCC_CFGR_PPRE2_Msk; // clear APB2 prescaler bits
    RCC->CFGR |= RCC_CFGR_PPRE2_DIV1; // set APB2 prescaler to 1
  }
  void selectSystemClock() {
    RCC->CFGR &= ~RCC_CFGR_SW_Msk; // clear system clock switch bits
    RCC->CFGR |= RCC_CFGR_SW_MSI;  // select MSI as system clock
    while ((RCC->CFGR & RCC_CFGR_SWS_Msk) != RCC_CFGR_SWS_MSI) {
    }; // wait for MSI to be system clock
  }
} // namespace

namespace rcc {
  void initMSI() {
    configureMSI();
    enableMSI();
    configurePrescalers();
    selectSystemClock();
  }
  uint32_t getSystemClockFrequency() {
    SystemCoreClockUpdate();
    return SystemCoreClock; // return the system clock frequency
  }
  uint32_t getPeripheralClockFrequency(Peripheral peripheral) { return 0; }
  bool enablePeripheralClock(Peripheral peripheral) {
    // Enable the peripheral clock
    switch (peripheral) {
    case Peripheral::gpioA:
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
      break;
    case Peripheral::gpioB:
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
      break;
    case Peripheral::gpioC:
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
      break;
    case Peripheral::gpioD:
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIODEN;
      break;
    case Peripheral::gpioE:
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOEEN;
      break;
    case Peripheral::gpioH:
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOHEN;
      break;
    case Peripheral::usart1:
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
      RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
      break;
    case Peripheral::usart2:
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIODEN;
      RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;
      break;
    case Peripheral::usart3:
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
      RCC->AHB2ENR |= RCC_AHB2ENR_GPIODEN;
      RCC->APB1ENR1 |= RCC_APB1ENR1_USART3EN;
      break;
    case Peripheral::i2c1:
    case Peripheral::i2c2:
    case Peripheral::i2c3:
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
      RCC->AHB2ENR &= ~RCC_AHB2ENR_GPIOAEN;
      RCC->AHB2RSTR |= RCC_AHB2RSTR_GPIOARST;
      break;
    case Peripheral::gpioB:
      RCC->AHB2ENR &= ~RCC_AHB2ENR_GPIOBEN;
      RCC->AHB2RSTR |= RCC_AHB2RSTR_GPIOBRST;
      break;
    case Peripheral::gpioC:
      RCC->AHB2ENR &= ~RCC_AHB2ENR_GPIOCEN;
      RCC->AHB2RSTR |= RCC_AHB2RSTR_GPIOCRST;
      break;
    case Peripheral::gpioD:
      RCC->AHB2ENR &= ~RCC_AHB2ENR_GPIODEN;
      RCC->AHB2RSTR |= RCC_AHB2RSTR_GPIODRST;
      break;
    case Peripheral::gpioE:
      RCC->AHB2ENR &= ~RCC_AHB2ENR_GPIOEEN;
      RCC->AHB2RSTR |= RCC_AHB2RSTR_GPIOERST;
      break;
    case Peripheral::gpioH:
      RCC->AHB2ENR &= ~RCC_AHB2ENR_GPIOHEN;
      RCC->AHB2RSTR |= RCC_AHB2RSTR_GPIOHRST;
      break;
    case Peripheral::usart1:
      RCC->APB2ENR &= ~RCC_APB2ENR_USART1EN;
      RCC->APB2RSTR |= RCC_APB2RSTR_USART1RST;
      break;
    case Peripheral::usart2:
      RCC->APB1ENR1 &= ~RCC_APB1ENR1_USART2EN;
      RCC->APB1RSTR1 |= RCC_APB1RSTR1_USART2RST;
      break;
    case Peripheral::usart3:
      RCC->APB1ENR1 &= ~RCC_APB1ENR1_USART3EN;
      RCC->APB1RSTR1 |= RCC_APB1RSTR1_USART3RST;
      break;
    case Peripheral::i2c1:
    case Peripheral::i2c2:
    case Peripheral::i2c3:
    case Peripheral::spi1:
    case Peripheral::spi2:
    case Peripheral::spi3:
      break;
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