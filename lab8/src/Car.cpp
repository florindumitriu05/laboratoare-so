#include "Car.h"

#include <thread>
#include "BridgeMonitor.h"
#include "util/TimeService.h"


Car::Car(BridgeMonitor *monitor, int id, Direction direction, uint8_t weight, int cross_time_us)
: id(id),
  direction(direction),
  weight(weight),
  cross_time_us(cross_time_us),
  monitor(monitor) {}

void Car::run() {
  monitor->acquire(this);

  // traverseaza
  std::this_thread::sleep_for(std::chrono::microseconds(cross_time_us));

  monitor->release(this);
}
