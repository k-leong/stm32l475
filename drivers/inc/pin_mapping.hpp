#pragma once

#include <algorithm>
#include <array>
#include <cstdint>

// STM32L475VG alternate-function pin map (communication peripherals).
// Source: STMicroelectronics DS10969 Rev 5, Tables 17 and 18.
//
// Signal identifies the peripheral signal available on the pin. The AF value
// is the value to write into the corresponding GPIOx_AFR field.

namespace pin_mapping {

  enum class Port : std::uint8_t { A, B, C, D, E, H };

  enum class Signal : std::uint8_t {
    I2C1_SCL,
    I2C1_SDA,
    I2C1_SMBA,
    I2C2_SCL,
    I2C2_SDA,
    I2C2_SMBA,
    I2C3_SCL,
    I2C3_SDA,
    I2C3_SMBA,

    SPI1_NSS,
    SPI1_SCK,
    SPI1_MISO,
    SPI1_MOSI,
    SPI2_NSS,
    SPI2_SCK,
    SPI2_MISO,
    SPI2_MOSI,
    SPI3_NSS,
    SPI3_SCK,
    SPI3_MISO,
    SPI3_MOSI,

    USART1_CK,
    USART1_TX,
    USART1_RX,
    USART1_CTS,
    USART1_RTS_DE,
    USART2_CK,
    USART2_TX,
    USART2_RX,
    USART2_CTS,
    USART2_RTS_DE,
    USART3_CK,
    USART3_TX,
    USART3_RX,
    USART3_CTS,
    USART3_RTS_DE,

    UART4_TX,
    UART4_RX,
    UART4_CTS,
    UART4_RTS_DE,
    UART5_TX,
    UART5_RX,
    UART5_CTS,
    UART5_RTS_DE,
    LPUART1_TX,
    LPUART1_RX,
    LPUART1_CTS,
    LPUART1_RTS_DE,

    CAN1_RX,
    CAN1_TX
  };

  struct Entry {
      Port port;
      std::uint8_t pin;
      std::uint8_t af;
      Signal signal;
  };

  inline constexpr std::array<Entry, 103> entries = {
      // I2C1 — AF4
      Entry{Port::B, 5, 4, Signal::I2C1_SMBA},
      Entry{Port::B, 6, 4, Signal::I2C1_SCL},
      Entry{Port::B, 7, 4, Signal::I2C1_SDA},
      Entry{Port::B, 8, 4, Signal::I2C1_SCL},
      Entry{Port::B, 9, 4, Signal::I2C1_SDA},

      // I2C2 — AF4
      Entry{Port::B, 10, 4, Signal::I2C2_SCL},
      Entry{Port::B, 11, 4, Signal::I2C2_SDA},
      Entry{Port::B, 12, 4, Signal::I2C2_SMBA},
      Entry{Port::B, 13, 4, Signal::I2C2_SCL},
      Entry{Port::B, 14, 4, Signal::I2C2_SDA},

      // I2C3 — AF4
      Entry{Port::B, 2, 4, Signal::I2C3_SMBA},
      Entry{Port::C, 0, 4, Signal::I2C3_SCL},
      Entry{Port::C, 1, 4, Signal::I2C3_SDA},

      // SPI1 — AF5
      Entry{Port::A, 4, 5, Signal::SPI1_NSS},
      Entry{Port::A, 5, 5, Signal::SPI1_SCK},
      Entry{Port::A, 6, 5, Signal::SPI1_MISO},
      Entry{Port::A, 7, 5, Signal::SPI1_MOSI},
      Entry{Port::A, 15, 5, Signal::SPI1_NSS},
      Entry{Port::B, 3, 5, Signal::SPI1_SCK},
      Entry{Port::B, 4, 5, Signal::SPI1_MISO},
      Entry{Port::B, 5, 5, Signal::SPI1_MOSI},
      Entry{Port::E, 12, 5, Signal::SPI1_NSS},
      Entry{Port::E, 13, 5, Signal::SPI1_SCK},
      Entry{Port::E, 14, 5, Signal::SPI1_MISO},
      Entry{Port::E, 15, 5, Signal::SPI1_MOSI},

      // SPI2 — AF5
      Entry{Port::B, 9, 5, Signal::SPI2_NSS},
      Entry{Port::B, 10, 5, Signal::SPI2_SCK},
      Entry{Port::B, 12, 5, Signal::SPI2_NSS},
      Entry{Port::B, 13, 5, Signal::SPI2_SCK},
      Entry{Port::B, 14, 5, Signal::SPI2_MISO},
      Entry{Port::B, 15, 5, Signal::SPI2_MOSI},
      Entry{Port::C, 2, 5, Signal::SPI2_MISO},
      Entry{Port::C, 3, 5, Signal::SPI2_MOSI},
      Entry{Port::D, 0, 5, Signal::SPI2_NSS},
      Entry{Port::D, 1, 5, Signal::SPI2_SCK},
      Entry{Port::D, 3, 5, Signal::SPI2_MISO},
      Entry{Port::D, 4, 5, Signal::SPI2_MOSI},

      // SPI3 — AF6
      Entry{Port::B, 3, 6, Signal::SPI3_SCK},
      Entry{Port::B, 4, 6, Signal::SPI3_MISO},
      Entry{Port::B, 5, 6, Signal::SPI3_MOSI},
      Entry{Port::C, 10, 6, Signal::SPI3_SCK},
      Entry{Port::C, 11, 6, Signal::SPI3_MISO},
      Entry{Port::C, 12, 6, Signal::SPI3_MOSI},

      // USART1 — AF7
      Entry{Port::A, 8, 7, Signal::USART1_CK},
      Entry{Port::A, 9, 7, Signal::USART1_TX},
      Entry{Port::A, 10, 7, Signal::USART1_RX},
      Entry{Port::A, 11, 7, Signal::USART1_CTS},
      Entry{Port::A, 12, 7, Signal::USART1_RTS_DE},
      Entry{Port::B, 3, 7, Signal::USART1_RTS_DE},
      Entry{Port::B, 4, 7, Signal::USART1_CTS},
      Entry{Port::B, 5, 7, Signal::USART1_CK},
      Entry{Port::B, 6, 7, Signal::USART1_TX},
      Entry{Port::B, 7, 7, Signal::USART1_RX},

      // USART2 — AF7
      Entry{Port::A, 0, 7, Signal::USART2_CTS},
      Entry{Port::A, 1, 7, Signal::USART2_RTS_DE},
      Entry{Port::A, 2, 7, Signal::USART2_TX},
      Entry{Port::A, 3, 7, Signal::USART2_RX},
      Entry{Port::A, 4, 7, Signal::USART2_CK},
      Entry{Port::D, 3, 7, Signal::USART2_CTS},
      Entry{Port::D, 4, 7, Signal::USART2_RTS_DE},
      Entry{Port::D, 5, 7, Signal::USART2_TX},
      Entry{Port::D, 6, 7, Signal::USART2_RX},
      Entry{Port::D, 7, 7, Signal::USART2_CK},

      // USART3 — AF7
      Entry{Port::A, 6, 7, Signal::USART3_CTS},
      Entry{Port::B, 0, 7, Signal::USART3_CK},
      Entry{Port::B, 1, 7, Signal::USART3_RTS_DE},
      Entry{Port::B, 10, 7, Signal::USART3_TX},
      Entry{Port::B, 11, 7, Signal::USART3_RX},
      Entry{Port::B, 12, 7, Signal::USART3_CK},
      Entry{Port::B, 13, 7, Signal::USART3_CTS},
      Entry{Port::B, 14, 7, Signal::USART3_RTS_DE},
      Entry{Port::C, 4, 7, Signal::USART3_TX},
      Entry{Port::C, 5, 7, Signal::USART3_RX},
      Entry{Port::C, 10, 7, Signal::USART3_TX},
      Entry{Port::C, 11, 7, Signal::USART3_RX},
      Entry{Port::C, 12, 7, Signal::USART3_CK},
      Entry{Port::D, 2, 7, Signal::USART3_RTS_DE},
      Entry{Port::D, 8, 7, Signal::USART3_TX},
      Entry{Port::D, 9, 7, Signal::USART3_RX},
      Entry{Port::D, 10, 7, Signal::USART3_CK},
      Entry{Port::D, 11, 7, Signal::USART3_CTS},
      Entry{Port::D, 12, 7, Signal::USART3_RTS_DE},

      // UART4 — AF8
      Entry{Port::A, 0, 8, Signal::UART4_TX},
      Entry{Port::A, 1, 8, Signal::UART4_RX},
      Entry{Port::B, 7, 8, Signal::UART4_CTS},
      Entry{Port::C, 10, 8, Signal::UART4_TX},
      Entry{Port::C, 11, 8, Signal::UART4_RX},

      // UART5 — AF8
      Entry{Port::B, 4, 8, Signal::UART5_RTS_DE},
      Entry{Port::B, 5, 8, Signal::UART5_CTS},
      Entry{Port::C, 12, 8, Signal::UART5_TX},
      Entry{Port::D, 2, 8, Signal::UART5_RX},

      // LPUART1 — AF8
      Entry{Port::B, 10, 8, Signal::LPUART1_RX},
      Entry{Port::B, 11, 8, Signal::LPUART1_TX},
      Entry{Port::B, 12, 8, Signal::LPUART1_RTS_DE},
      Entry{Port::B, 13, 8, Signal::LPUART1_CTS},
      Entry{Port::C, 0, 8, Signal::LPUART1_RX},
      Entry{Port::C, 1, 8, Signal::LPUART1_TX},

      // CAN1 — AF9
      Entry{Port::A, 11, 9, Signal::CAN1_RX},
      Entry{Port::A, 12, 9, Signal::CAN1_TX},
      Entry{Port::B, 8, 9, Signal::CAN1_RX},
      Entry{Port::B, 9, 9, Signal::CAN1_TX},
      Entry{Port::D, 0, 9, Signal::CAN1_RX},
      Entry{Port::D, 1, 9, Signal::CAN1_TX},
  };

  // Returns true when this exact port/pin/AF/signal combination appears above.
  [[nodiscard]] constexpr bool supports(Port port, std::uint8_t pin,
                                        std::uint8_t altfunc,
                                        Signal signal) noexcept {
    return std::any_of(entries.begin(), entries.end(), [=](const auto &entry) {
      return entry.port == port && entry.pin == pin && entry.af == altfunc &&
             entry.signal == signal;
    });
  }

  // Returns true when the pin/AF combination appears in this communication
  // peripheral subset, regardless of which signal is selected.
  [[nodiscard]] constexpr bool supportsPinAf(Port port, std::uint8_t pin,
                                             std::uint8_t altfunc) noexcept {
    return std::any_of(entries.begin(), entries.end(), [=](const auto &entry) {
      return entry.port == port && entry.pin == pin && entry.af == altfunc;
    });
  }

} // namespace pin_mapping
