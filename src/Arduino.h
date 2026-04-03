#ifndef ARDUINO_H
#define ARDUINO_H

#include <stdint.h>
#include <string.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <format>
#include <string>
#include <utility>

#include "cmsis_os2.h"

inline void delay(uint32_t ms) { osDelay(ms); }
void delayMicroseconds(uint32_t us);
uint32_t micros();

using std::abs;
using std::fabs;
using std::isdigit;
using std::max;
using std::min;

inline bool isDigit(char c) { return isdigit(c); }

class __FlashStringHelper {
 public:
};

class Print {
 public:
  virtual std::size_t write(const uint8_t* buffer, std::size_t size);

  std::size_t print(const char[]);
  std::size_t print(char);
  std::size_t print(unsigned char n, int base = 10);
  std::size_t print(int n, int base = 10);
  std::size_t print(unsigned int n, int base = 10);
  std::size_t print(long n, int base = 10);
  std::size_t print(unsigned long n, int base = 10);
  std::size_t print(double n, int digits = 2);
  std::size_t print(const __FlashStringHelper* str) {
    (void)str;
    return 0;
  }

  std::size_t println(void) { return print('\n'); }

  template <typename... Args>
  std::size_t println(Args&&... args) {
    std::size_t n = 0;
    n += print(args...);
    n += print('\n');
    return n;
  }
};

class Stream : public Print {
 public:
  virtual int available() const;
  virtual int read();
};

extern Print Serial;

class StringSumHelper : public std::string {};

#define F(msg) msg

#endif
