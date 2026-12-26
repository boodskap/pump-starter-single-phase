// The port expander at the other end of the bus
#pragma once
#include "Arduino.h"
struct SPISettings { SPISettings(int, int, int) {} };
struct FakeExpander {
  uint8_t reg[0x16] = {};
  bool broken = false;
  uint8_t n = 0, op = 0, at = 0;
  void select() { n = 0; }
  uint8_t exchange(uint8_t in) {
    if (broken) return 0xFF;
    uint8_t out = 0;
    if (n == 0) op = in;
    else if (n == 1) at = in;
    else {
      if (op == 0x41) out = reg[at];
      else if (at < 0x12) reg[at] = in;
      else if (at >= 0x14) reg[at] = in;
      at++;
    }
    n++;
    return out;
  }
};
extern FakeExpander expanderChip;
struct FakeSpi {
  void beginTransaction(SPISettings) {}
  uint8_t transfer(uint8_t v) { return expanderChip.exchange(v); }
};
extern FakeSpi SPI;
