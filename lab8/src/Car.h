//
// Created by alex on 11/12/2026.
//

#pragma once
#include <chrono>
#include <cstdint>
#include <bits/pthreadtypes.h>

#include "Direction.h"

class BridgeMonitor;

class Car {
public:
  const int id;
  const Direction direction;
  const uint8_t weight;
  const bool is_ambulance;
  const int cross_time_us;

  void start();
  void join();

  Car(BridgeMonitor *monitor, int id, Direction direction, uint8_t weight, bool is_ambulance = false, int cross_time_us = 15);

private:
  pthread_t thread{};
  static void* thread_helper(void* args);
  void run();
  BridgeMonitor* const monitor;
};
