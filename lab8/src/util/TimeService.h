//
// Created by alex on 12/12/2026.
//

#pragma once
#include <chrono>

class TimeService {
public:
  TimeService(const TimeService &other) = delete;
  TimeService(TimeService &&other) noexcept = delete;
  TimeService& operator=(const TimeService &other) = delete;
  TimeService& operator=(TimeService &&other) noexcept = delete;

  static TimeService *get_instance();
  [[nodiscard]] std::chrono::microseconds getTimestamp() const;

private:
  TimeService();
  static TimeService* instance;

  const std::chrono::time_point<std::chrono::system_clock> start_time;
};
