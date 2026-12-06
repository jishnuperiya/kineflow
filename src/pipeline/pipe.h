//
// Created by jishnu on 21.09.2026.
//

#pragma once

#include <chrono>
#include <mutex>
#include <optional>
#include <thread>
#include <type_traits>
#include <vector>

namespace kineflow::pipeline
{

  /**
   * Types that can be sent through a pipe.
   *
   * Must be trivially copyable so items can be copied as raw bytes.
   */
  template <typename T>
  concept Payload = std::is_trivially_copyable_v<T>;

  /**
   * Thread-safe FIFO connection between two filters.
   *
   * One filter puts items in, another takes them out, in the same order.
   * Unbounded: put() never blocks.
   *
   * @tparam T Item type, see Payload.
   */
  template <Payload T>
  class pipe
  {
  public:
    /** Create an empty pipe. */
    pipe() = default;               // n8
    pipe(const pipe<T> &) = delete; // n7
    pipe &operator=(const pipe<T> &) = delete;

    /** Append an item to the end of the pipe. */
    void put(T item) // n5
    {
      auto _ = std::lock_guard(m_); // n1,n2,n3
      items_.emplace_back(item);    // n4
    }

    /**
     * Check whether the pipe is empty.
     *
     * @note Snapshot only: another thread may change the pipe right after.
     */
    bool empty() const
    {
      auto _ = std::lock_guard(m_);
      return items_.empty();
    }

    /**
     * Remove and return the oldest item, without waiting.
     *
     * @return The item, or std::nullopt if the pipe is empty.
     */
    std::optional<T> take()
    {
      auto _ = std::lock_guard(m_);
      if (items_.empty())
      {
        return std::nullopt;
      }
      auto item = items_.front();
      items_.erase(items_.begin()); // todo: this is O(n) - have to switch to deque and popfront
      return item;                  // n6
    }

    /**
     * Remove and return the oldest item, waiting until one is available.
     *
     * @warning Waits forever if no item is ever put.
     */
    T take_when_available()
    {
      while (true)
      {
        if (auto item = take())
        {
          return *item; // n9
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1)); // polling design - later CV
      }
    }

  private:
    std::vector<T> items_; ///< Items in FIFO order, oldest first.
    mutable std::mutex m_; ///< Guards items_.3
  };
} // namespace kineflow::pipeline
