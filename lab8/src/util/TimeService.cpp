//
// Created by alex on 12/12/2026.
//

#include "TimeService.h"

TimeService::TimeService()
  :start_time(std::chrono::high_resolution_clock::now())
{

}

TimeService* TimeService::instance = nullptr;

TimeService *TimeService::get_instance() {
  if (instance == nullptr) {
    instance = new TimeService();
  }
  return instance;
}

std::chrono::microseconds TimeService::getTimestamp() const {
  const auto now = std::chrono::high_resolution_clock::now();
  return std::chrono::duration_cast<std::chrono::microseconds>(now-start_time);
}
