//
// Created by alex on 11/12/2026.
//

#include "Car.h"

#include <thread>

#include "BridgeMonitor.h"
#include "util/TimeService.h"


Car::Car(BridgeMonitor *monitor, int id, Direction direction, uint8_t weight, bool is_ambulance, int cross_time_us)
: id(id),
  direction(direction),
  weight(weight),
  is_ambulance(is_ambulance),
  cross_time_us(cross_time_us),
  monitor(monitor) {}

void Car::run() {
  monitor->enter(this);

  // traverseaza
  std::this_thread::sleep_for(std::chrono::microseconds(cross_time_us));

  monitor->exit(this);
}
