#include "Arduino.h"

#include <format>
#include <iterator>
#include <string>

#if defined(STM32G474xx)
#include "stm32g4xx.h"

void delayMicroseconds(uint32_t us) {
  if (us > 1000 && __get_IPSR() == 0) {
    delay(us / 1000);
    us %= 1000;
  }

  uint32_t start_tick = DWT->CYCCNT;
  uint32_t delay_ticks = (SystemCoreClock / 1000000) * us;
  while ((DWT->CYCCNT - start_tick) < delay_ticks) {
  }
}

uint32_t micros() {
  uint32_t m0 = HAL_GetTick();
  __IO uint32_t u0 = SysTick->VAL;
  uint32_t m1 = HAL_GetTick();
  __IO uint32_t u1 = SysTick->VAL;
  const uint32_t tms = SysTick->LOAD + 1;

  if (m1 != m0) {
    return (m1 * 1000 + ((tms - u1) * 1000) / tms);
  } else {
    return (m0 * 1000 + ((tms - u0) * 1000) / tms);
  }
}

std::size_t Print::print(const char c[]) {
  return write(reinterpret_cast<const uint8_t*>(c), strlen(c));
}
std::size_t Print::print(char c) {
  return write(reinterpret_cast<const uint8_t*>(&c), 1);
}
std::size_t Print::print(unsigned char n, int base) {
  return print(static_cast<unsigned long>(n), base);
}
std::size_t Print::print(int n, int base) {
  return print(static_cast<long>(n), base);
}
std::size_t Print::print(unsigned int n, int base) {
  return print(static_cast<unsigned long>(n), base);
}
std::size_t Print::print(long n, int base) {
  // Implement the logic for printing long integers
  if (n < 0) {
    uint8_t minus = '-';
    write(&minus, 1);
    n = -n;
  }
  return print(static_cast<unsigned long>(n), base);
}
std::size_t Print::print(unsigned long n, int base) {
  char buf[64];
  switch (base) {
    case 10:
      std::format_to(buf, "{}", n);
      break;
    case 16:
      std::format_to(buf, "{:x}", n);
      break;
    case 8:
      std::format_to(buf, "{:o}", n);
      break;
    case 2:
      std::format_to(buf, "{:b}", n);
      break;
    default:
      break;
  }
  return write(reinterpret_cast<const uint8_t*>(buf), strlen(buf));
}

std::size_t Print::print(double n, int digits) {
  char buf[64];
  std::format_to(buf, "{:.{}f}", n, digits);
  return write(reinterpret_cast<const uint8_t*>(buf), strlen(buf));
}
#endif
