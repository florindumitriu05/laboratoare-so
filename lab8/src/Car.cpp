//
// Created by alex on 11/12/2026.
//

#include "Car.h"

#include <thread>
#include <bits/std_thread.h>

#include "BridgeMonitor.h"
#include "util/TimeService.h"

void * Car::thread_helper(void *args) {
  Car* car = static_cast<Car*>(args);
  car->run();
  return nullptr;
}

void Car::start() {
  pthread_create(&thread, nullptr, thread_helper, (void*)this);
}

void Car::join() {
  void *thread_return;
  pthread_join(thread, &thread_return);
}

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
  std::this_thread::sleep_for(std::chrono::microseconds(100));

  monitor->exit(this);
}
