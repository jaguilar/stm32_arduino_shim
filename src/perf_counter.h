#ifndef PERF_COUNTER_H
#define PERF_COUNTER_H

#include <atomic>
#include <cstdint>

#if defined(STM32G474xx) || defined(STM32G4xx)
#include "stm32g4xx.h"
#endif

/**
 * A class to encapsulate cycle counting logic using the DWT cycle counter.
 * Designed for minimum performance overhead by inlining all functions.
 */
class PerfCounter {
 public:
  /**
   * RAII token that records the cycle count on creation and updates the parent
   * PerfCounter on destruction or manual Release().
   */
  class Token {
   public:
    /**
     * Creates a token and records the current cycle count.
     * @param parent The PerfCounter to update.
     */
    inline Token(PerfCounter& parent) : parent_(parent), start_(DWT->CYCCNT) {}

    /**
     * Automatically releases the token if it hasn't been manually released yet.
     */
    inline ~Token() { Release(); }

    /**
     * Calculates the difference in cycles and stores it in the parent's atomic.
     */
    inline void Release() {
      if (!released_) {
        uint32_t end = DWT->CYCCNT;
        parent_.cycles_.store(end - start_, std::memory_order_release);
        released_ = true;
      }
    }

    // Disable copy/move
    Token(const Token&) = delete;
    Token& operator=(const Token&) = delete;
    Token(Token&&) = delete;
    Token& operator=(Token&&) = delete;

   private:
    PerfCounter& parent_;
    uint32_t start_;
    bool released_ = false;
  };

  /**
   * Creates a timing token. Usage: auto t = counter.GetToken();
   */
  inline Token GetToken() { return Token(*this); }

  /**
   * Reports the number of nanoseconds elapsed the last time the class was used.
   */
  inline uint32_t ToNanos() const {
    uint32_t cyc = cycles_.load(std::memory_order_acquire);
    return static_cast<uint32_t>((static_cast<uint64_t>(cyc) * 1000000000ULL) /
                                SystemCoreClock);
  }

  /**
   * Returns the number of cycles recorded in the last measurement.
   */
  inline uint32_t cycles() const {
    return cycles_.load(std::memory_order_acquire);
  }

 private:
  friend class Token;
  std::atomic<uint32_t> cycles_{0};
};

#endif
