#pragma once
#include "Direction.h"
#include <string>
#include <list>
#include <memory>

class Car;

#if defined(__linux__)
#include <semaphore.h>

struct Waiter {
  const Car* car;
  sem_t gate{};

  Waiter(const Car* car);
  ~Waiter();
};

class BridgeMonitor {
public:
  const int W; // greutatea maxima admisa pe pod
  const int K; // numarul maxim de masini din sens opus care pot intra inaintea unei masini care asteapta
  const int P; // numarul maxim de masini din acelasi sens, venite dupa ea, care pot intra inaintea unei masini care asteapta

  BridgeMonitor(int w, int k, int p);
  ~BridgeMonitor();
  void enter(const Car* car);
  void exit(const Car* car);

private:
  std::list<std::shared_ptr<Waiter>> queue;
  sem_t sem_lock{};
  int current_weight = 0;
  Direction current_direction = Direction::N;

  bool can_enter(const Car* car) const;
  void wakeup_cars();
  void log_event(const Car* car, const std::string& event_name) const;
};

#elif defined(_WIN32)
#include <windows.h>

struct Waiter {
  const Car* car;
  HANDLE gate{};

  Waiter(const Car* car);
  ~Waiter();
};

class BridgeMonitor {
public:
  const int W; // greutatea maxima admisa pe pod
  const int K; // numarul maxim de masini din sens opus care pot intra inaintea unei masini care asteapta
  const int P; // numarul maxim de masini din acelasi sens, venite dupa ea, care pot intra inaintea unei masini care asteapta

  BridgeMonitor(int w, int k, int p);
  ~BridgeMonitor();
  void enter(const Car* car);
  void exit(const Car* car);

private:
  std::list<std::shared_ptr<Waiter>> queue;
  HANDLE sem_lock{};
  int current_weight = 0;
  Direction current_direction = Direction::N;

  bool can_enter(const Car* car) const;
  void wakeup_cars();
  void log_event(const Car* car, const std::string& event_name) const;
};

#endif