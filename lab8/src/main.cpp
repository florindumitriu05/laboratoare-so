#include <memory>
#include <random>
#include <thread>
#include <vector>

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
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2, 3000));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 3));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2, 3000));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2, 3000));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2, 3000));
    cars_vector.push_back(std::make_unique<Car>(monitor, idx++, Direction::N, 2, 3000));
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
    constexpr int W = 4;
    constexpr int K = 3;
    constexpr int P = 1;
    constexpr int NUM_CARS = 50;

    auto* monitor = new BridgeMonitor(W, K, P);
    std::vector<std::unique_ptr<Car>> cars;
    cars.reserve(NUM_CARS);

    // Generator aleator cu seed fix (reproductibil) sau std::random_device{}() pentru rulări diferite
    std::mt19937 rng(78);
    std::uniform_int_distribution<int> dir_dist(0, 1);          // 0 = S, 1 = N
    std::uniform_int_distribution<int> weight_dist(1, 3);       // greutate între 1 și 3 tone
    std::uniform_int_distribution<int> cross_time_dist(15, 250); // timp traversare în microsecunde
    std::uniform_int_distribution<int> arrival_gap_dist(0, 30);  // pauză între sosiri în microsecunde

    for (int i = 0; i < NUM_CARS; ++i) {
        Direction dir = (dir_dist(rng) == 0) ? Direction::S : Direction::N;
        auto weight = static_cast<uint8_t>(weight_dist(rng));
        int cross_time_us = cross_time_dist(rng);

        cars.push_back(std::make_unique<Car>(monitor, i, dir, weight, cross_time_us));
    }

    for (const auto& car : cars) {
        car->start();
        int gap = arrival_gap_dist(rng);
        if (gap > 0) {
            std::this_thread::sleep_for(std::chrono::microseconds(gap));
        }
    }

    for (const auto& car : cars) {
        car->join();
    }

    delete monitor;
    return 0;
}