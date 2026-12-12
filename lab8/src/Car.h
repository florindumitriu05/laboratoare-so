//
// Created by alex on 11/12/2026.
//

#pragma once
#include <cstdint>
#include "Direction.h"

class BridgeMonitor;

class Car {
public:
  const int id;
  const Direction direction;
  const uint8_t weight;
  const bool is_ambulance;
  void run();

  Car(BridgeMonitor *monitor, int id, Direction direction, uint8_t weight, bool is_ambulance=false);
private:
  BridgeMonitor* const monitor;
};
