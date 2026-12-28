#include "alternate_function.hpp"
#include "gpio.hpp"
#include "stm32l475xx.h"
#include "uart.hpp"
#include <cstdint>

// Reads digits until Enter, echoing as the user types. Non-digits are ignored.
// static std::uint32_t readNumber() {
//   std::uint32_t value = 0;
//   bool gotDigit       = false;

//   for (;;) {
//     const char c = Uart::getChar();

//     if (c == '\r' || c == '\n') {
//       if (gotDigit) {
//         Uart::print("\n");
//         return value;
//       }
//       continue;
//     }
//     if (c >= '0' && c <= '9') {
//       Uart::putChar(c);
//       gotDigit = true;
//       if (value < 1000) {
//         value = value * 10 + static_cast<std::uint32_t>(c - '0');
//       }
//     }
//   }
// }

int main() {
  Gpio led(GPIOB, 14);
  // Uart uart(GPIOB, {6, 7}, af::usart1);
  // uart.init();

  // led.init(Gpio::Mode::output, Gpio::OutputType::push_pull,
  //          Gpio::OutputSpeed::low, Gpio::Pull::none);

  // while (1) {
  //   uart.print("Press 1 to turn on LED. Press 2 to turn off LED.\n");
  //   std::uint32_t n = readNumber();
  //   if (n == 1) {
  //     led.setState(Gpio::State::high);
  //     uart.print("LED is ON.\n");
  //   } else if (n == 2) {
  //     led.setState(Gpio::State::low);
  //     uart.print("LED is OFF.\n");
  //   } else {
  //     uart.print("Invalid input. Please enter 1 or 2.\n");
  //   }

  //   // Temporary software delay
  //   for (volatile uint32_t i = 0; i < 500000; ++i) {
  //     // Wait
  //   }
  // }
}