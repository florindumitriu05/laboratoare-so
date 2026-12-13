#include <memory>
#include <vector>
#include <bits/this_thread_sleep.h>

#include "BridgeMonitor.h"
#include "Car.h"

void exemplu_f(std::vector<std::unique_ptr<Car>>& cars_vector, BridgeMonitor* monitor) {
    int idx = 0;
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1, 200));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::S, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
}

void exemplu_g(std::vector<std::unique_ptr<Car>>& cars_vector, BridgeMonitor* monitor) {
    int idx = 0;
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2, 300));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 3));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::S, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::S, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::S, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::S, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::S, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::S, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 1));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::S, 1));
}

int main() {
  auto monitor = new BridgeMonitor(4, 3, 1);
  std::vector<std::unique_ptr<Car>> cars;

  exemplu_f(cars, monitor);
  // exemplu_g(cars, monitor);

  for (const auto & car : cars) {
    car->start();
    // std::this_thread::sleep_for(std::chrono::microseconds(5));
  }
  for (const auto & car : cars) {
    car->join();
  }

  return 0;
}

