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
  const int cross_time_us;

  Car(BridgeMonitor *monitor, int id, Direction direction, uint8_t weight, int cross_time_us = 15);

protected:
  void run() override;
private:
  BridgeMonitor* const monitor;
};
