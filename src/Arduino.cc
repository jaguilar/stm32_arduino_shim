#include "Arduino.h"

#include "cmsis_os2.h"

#if defined(STM32G474xx)
#include "stm32g4xx.h"
#include "stm32g4xx_ll_utils.h"
#include "stm32g4xx_ll_tim.h"
#endif

#include <cstring>
#include <cstdio>
#include <iterator>
#include <string>

// Global Serial pointer initialization
static PrintfPrint SerialInstance;
PrintfPrint* SerialPtr = &SerialInstance;

void delay(uint32_t ms) { osDelay(ms); }

void delayMicroseconds(uint32_t us) {
  uint32_t start = DWT->CYCCNT;
  uint32_t ticks = us * (SystemCoreClock / 1'000'000);
  while ((DWT->CYCCNT - start) < ticks) {
  }
}

uint32_t millis() {
  return HAL_GetTick();
}

uint32_t micros() { return DWT->CYCCNT / (SystemCoreClock / 1'000'000); }

std::size_t Print::print(const char* s) {
  return write(reinterpret_cast<const uint8_t*>(s), strlen(s));
}

std::size_t Print::print(char c) {
  return write(reinterpret_cast<const uint8_t*>(&c), 1);
}

std::size_t Print::print(unsigned char b, int base) {
  return print((unsigned long)b, base);
}

std::size_t Print::print(int n, int base) {
  return print((long)n, base);
}

std::size_t Print::print(unsigned int n, int base) {
  return print((unsigned long)n, base);
}

std::size_t Print::print(long n, int base) {
  char buf[65];
  int len = 0;
  if (base == 10) {
    len = std::snprintf(buf, sizeof(buf), "%ld", n);
  } else {
    len = std::snprintf(buf, sizeof(buf), (base == 16 ? "%lx" : (base == 8 ? "%lo" : "%lu")), (unsigned long)n);
  }
  return write(reinterpret_cast<const uint8_t*>(buf), len);
}

std::size_t Print::print(unsigned long n, int base) {
  char buf[65];
  if (base == 2) {
    char* p = buf + 64;
    *p = '\0';
    if (n == 0) *--p = '0';
    else {
      while (n > 0) {
        *--p = (n & 1) ? '1' : '0';
        n >>= 1;
      }
    }
    return write(reinterpret_cast<const uint8_t*>(p), strlen(p));
  }
  int len = std::snprintf(buf, sizeof(buf), (base == 16 ? "%lx" : (base == 8 ? "%lo" : "%lu")), n);
  return write(reinterpret_cast<const uint8_t*>(buf), len);
}

std::size_t Print::print(double n, int digits) {
  if (std::isnan(n)) return print("nan");
  if (std::isinf(n)) return print("inf");
  if (n > 4294967040.0) return print("ovf");
  if (n < -4294967040.0) return print("ovf");

  std::size_t n_chars = 0;
  if (n < 0.0) {
    n_chars += print('-');
    n = -n;
  }

  // Rounding
  double rounding = 0.5;
  for (int i = 0; i < digits; ++i) {
    rounding /= 10.0;
  }
  n += rounding;

  // Integer part
  unsigned long int_part = (unsigned long)n;
  double remainder = n - (double)int_part;
  n_chars += print(int_part);

  if (digits > 0) {
    n_chars += print('.');
    while (digits-- > 0) {
      remainder *= 10.0;
      unsigned int digit = (unsigned int)remainder;
      n_chars += print(digit);
      remainder -= (double)digit;
    }
  }
  return n_chars;
}

std::size_t Print::print(const __FlashStringHelper* s) {
  return print(reinterpret_cast<const char*>(s));
}

std::size_t Print::println(const char* s) {
  std::size_t len = strlen(s);
  char buf[len + 3];
  std::memcpy(buf, s, len);
  buf[len] = '\r';
  buf[len+1] = '\n';
  buf[len+2] = '\0';
  return write(reinterpret_cast<const uint8_t*>(buf), len + 2);
}

std::size_t Print::println(char c) {
  char buf[4] = {c, '\r', '\n', '\0'};
  return write(reinterpret_cast<const uint8_t*>(buf), 3);
}

std::size_t Print::println(unsigned char b, int base) {
  return println((unsigned long)b, base);
}

std::size_t Print::println(int n, int base) {
  return println((long)n, base);
}

std::size_t Print::println(unsigned int n, int base) {
  return println((unsigned long)n, base);
}

std::size_t Print::println(long n, int base) {
  char buf[67];
  int len = 0;
  if (base == 10) {
    len = std::snprintf(buf, sizeof(buf), "%ld\r\n", n);
  } else {
    len = std::snprintf(buf, sizeof(buf), (base == 16 ? "%lx\r\n" : (base == 8 ? "%lo\r\n" : "%lu\r\n")), (unsigned long)n);
  }
  return write(reinterpret_cast<const uint8_t*>(buf), len);
}

std::size_t Print::println(unsigned long n, int base) {
  char buf[67];
  int len = std::snprintf(buf, sizeof(buf), (base == 16 ? "%lx\r\n" : (base == 8 ? "%lo\r\n" : (base == 10 ? "%lu\r\n" : "%lu\r\n"))), n);
  if (base == 2) {
    return print(n, base) + println();
  }
  return write(reinterpret_cast<const uint8_t*>(buf), len);
}

std::size_t Print::println(double n, int digits) {
  return print(n, digits) + println();
}

std::size_t Print::println(const __FlashStringHelper* s) {
  return println(reinterpret_cast<const char*>(s));
}

std::size_t Print::println() {
  return write(reinterpret_cast<const uint8_t*>("\r\n"), 2);
}

extern "C" int _write(int file, char* ptr, int len);

std::size_t PrintfPrint::write(const uint8_t* buffer, std::size_t size) {
  return _write(1, (char*)buffer, size);
}
