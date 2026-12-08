#include "uart.hpp"

Uart::Uart(GPIO_TypeDef* port, uint8_t txPin, uint8_t rxPin, uint8_t alternateFunction)
    : m_port(port), m_txPin(txPin), m_rxPin(rxPin), m_alternateFunction(alternateFunction) {}

void Uart::init(std::uint32_t baud) {

}

void Uart::putChar(char c) {

}

char Uart::getChar() {

}

void Uart::print(const char* s) {

}

