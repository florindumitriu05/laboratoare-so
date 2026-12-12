//
// Created by alex on 11/12/2026.
//

#include "Car.h"

#include <thread>
#include <bits/std_thread.h>

#include "BridgeMonitor.h"
#include "util/TimeService.h"

Car::Car(BridgeMonitor *monitor, int id, Direction direction, uint8_t weight, bool is_ambulance)
: id(id),
  direction(direction),
  weight(weight),
  is_ambulance(is_ambulance),
  monitor(monitor) {}

void Car::run() {
  monitor->enter(this);

  // traverseaza
  std::this_thread::sleep_for(std::chrono::milliseconds(15));

  monitor->exit(this);
}
