#include <iostream>

#include "BridgeMonitor.h"
#include "Car.h"

int main() {
  auto monitor = new BridgeMonitor(4, 3, 1);

  Car* car1 = new Car(monitor, 1, Direction::N, 2, false);

  delete monitor;
  return 0;
}
