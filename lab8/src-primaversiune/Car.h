//
// Created by alex on 11/12/2026.
//

#pragma once
#include <cstdint>

#include "Direction.h"
#include "util/ThreadHelper.h"

class BridgeMonitor;

class Car : public ThreadHelper {
public:
  const int id;
  const Direction direction;
  const uint8_t weight;
  const bool is_ambulance;
  const int cross_time_us;

  Car(BridgeMonitor *monitor, int id, Direction direction, uint8_t weight, bool is_ambulance = false, int cross_time_us = 15);

protected:
  void run() override;
private:
  BridgeMonitor* const monitor;
};
