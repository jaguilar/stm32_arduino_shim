#ifndef ARDUINO_H
#define ARDUINO_H

#include <ctype.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include "perf_counter.h"

#ifndef NOT_SET
#define NOT_SET -1
#endif

using std::abs;
using std::max;
using std::min;

#define isDigit(x) isdigit(x)

// Define some Arduino-like types and constants
typedef uint8_t byte;
typedef bool boolean;

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

#define HIGH 0x1
#define LOW 0x0
#define INPUT 0x0
#define OUTPUT 0x1
#define INPUT_PULLUP 0x2

void delay(uint32_t ms);
void delayMicroseconds(uint32_t us);
uint32_t millis();
uint32_t micros();

class __FlashStringHelper;
#define F(x) (reinterpret_cast<const __FlashStringHelper*>(x))

class Print {
 public:
  virtual std::size_t write(uint8_t dat) { return write(&dat, 1); }
  virtual std::size_t write(const uint8_t* buffer, std::size_t size) = 0;

  std::size_t print(const char* s);
  std::size_t print(char c);
  std::size_t print(unsigned char b, int base = 10);
  std::size_t print(int n, int base = 10);
  std::size_t print(unsigned int n, int base = 10);
  std::size_t print(long n, int base = 10);
  std::size_t print(unsigned long n, int base = 10);
  std::size_t print(double n, int digits = 2);
  std::size_t print(const __FlashStringHelper* s);

  std::size_t println(const char* s);
  std::size_t println(char c);
  std::size_t println(unsigned char b, int base = 10);
  std::size_t println(int n, int base = 10);
  std::size_t println(unsigned int n, int base = 10);
  std::size_t println(long n, int base = 10);
  std::size_t println(unsigned long n, int base = 10);
  std::size_t println(double n, int digits = 2);
  std::size_t println(const __FlashStringHelper* s);
  std::size_t println();
};

class Stream : public Print {
 public:
  virtual int available() = 0;
  virtual int read() = 0;
  virtual int peek() = 0;
};

class PrintfPrint : public Print {
 public:
  std::size_t write(const uint8_t* buffer, std::size_t size) override;
};

// Global Serial pointer to be initialized in Setup()
extern PrintfPrint* SerialPtr;
#define Serial (*SerialPtr)

class StringSumHelper : public std::string {
 public:
  StringSumHelper(const char* s) : std::string(s) {}
  StringSumHelper(const std::string& s) : std::string(s) {}
};

#endif
