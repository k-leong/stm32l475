#include "rcc.hpp"

// Private helper functions for RCC initialization
namespace {
  void enableMSI() {
    RCC->CR &= ~RCC_CR_MSION_Msk; // clear MSI enable bit
    RCC->CR |= RCC_CR_MSION; // enable MSI
    while (!(RCC->CR & RCC_CR_MSIRDY)); // wait for MSI ready
  }
  void configureMSI() {
    RCC->CR &= ~RCC_CR_MSIRANGE_Msk; // clear MSI range bits
    RCC->CR &= ~RCC_CR_MSIRGSEL_Msk; // clear MSI range selection bit
    RCC->CR |= RCC_CR_MSIRGSEL; // enable MSI range selection
    RCC->CR |= RCC_CR_MSIRANGE_6; // set MSI range to 4 MHz
  }
  void configurePrescalers() {
    RCC->CFGR &= ~RCC_CFGR_HPRE_Msk; // clear AHB prescaler bits
    RCC->CFGR |= RCC_CFGR_HPRE_DIV1; // set AHB prescaler to 1
    RCC->CFGR &= ~RCC_CFGR_PPRE1_Msk; // clear APB1 prescaler bits
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV1; // set APB1 prescaler to 1
    RCC->CFGR &= ~RCC_CFGR_PPRE2_Msk; // clear APB2 prescaler bits
    RCC->CFGR |= RCC_CFGR_PPRE2_DIV1; // set APB2 prescaler to 1
  }
  void selectSystemClock() {
    RCC->CFGR &= ~RCC_CFGR_SW_Msk; // clear system clock switch bits
    RCC->CFGR |= RCC_CFGR_SW_MSI; // select MSI as system clock
    while ((RCC->CFGR & RCC_CFGR_SWS_Msk) != RCC_CFGR_SWS_MSI){}; // wait for MSI to be system clock
  }
}

namespace rcc {
  void init() {
    configureMSI();
    enableMSI();
    configurePrescalers();
    selectSystemClock();
  }
  uint32_t getSystemClockFrequency() {
    return 4000000; // MSI is set to 4 MHz
  }
  uint32_t getPeripheralClockFrequency(Peripheral peripheral) {
    return 0;
  }
}