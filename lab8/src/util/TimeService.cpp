#include "TimeService.h"

TimeService::TimeService()
  :start_time(std::chrono::steady_clock::now())
{

}

TimeService *TimeService::get_instance() {
  static auto* instance = new TimeService();

  return instance;
}

std::chrono::microseconds TimeService::getTimestamp() const {
  const auto now = std::chrono::steady_clock::now();
  return std::chrono::duration_cast<std::chrono::microseconds>(now-start_time);
}
