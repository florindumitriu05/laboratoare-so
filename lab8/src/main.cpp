#include <iostream>
#include <vector>

#include "BridgeMonitor.h"
#include "Car.h"

int main() {
  auto monitor = new BridgeMonitor(4, 3, 1);
  const int n = 50;

  int idx = 0;
  std::unique_ptr<ThreadHelper> cars[n] = {
    std::make_unique<Car>(monitor, idx++, Direction::N, 1, false, 200),
    std::make_unique<Car>(monitor, idx++, Direction::N, 1),
    std::make_unique<Car>(monitor, idx++, Direction::N, 1),
    std::make_unique<Car>(monitor, idx++, Direction::S, 1),
    std::make_unique<Car>(monitor, idx++, Direction::N, 1),
    std::make_unique<Car>(monitor, idx++, Direction::N, 1),
    std::make_unique<Car>(monitor, idx++, Direction::N, 1),
    std::make_unique<Car>(monitor, idx++, Direction::N, 1),
    std::make_unique<Car>(monitor, idx++, Direction::N, 1),
    std::make_unique<Car>(monitor, idx++, Direction::N, 1),
  };

  for (int i = 0; i < idx; i++) {
    cars[i]->start();
  }
  for (int i = 0; i < idx; i++) {
    cars[i]->join();
  }

  delete monitor;
  return 0;
}
