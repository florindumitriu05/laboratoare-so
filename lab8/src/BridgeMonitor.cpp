#include "BridgeMonitor.h"

#include "Car.h"
#include "util/TimeService.h"

bool BridgeMonitor::can_enter(const Car *car) const {
  if (current_weight+car->weight > W)
    return false;

  if (current_weight > 0 && current_direction != car->direction)
    return false;

  return true;
}

void BridgeMonitor::log_event(const Car *car, const std::string& event_name) const {
  auto timestamp_us = TimeService::get_instance()->getTimestamp();
  printf("%-4lld %d %s %d %-4s %-5s %d\n",
    static_cast<long long>(timestamp_us.count()),
    car->id,
    to_string(car->direction),
    car->weight,
    (car->is_ambulance ? "AMB" : "NORM"),
    event_name.c_str(),
    current_weight);
}

#if defined(__linux__)
Waiter::Waiter(const Car *car):car(car) {
  sem_init(&gate, 0, 0);
}

Waiter::~Waiter() {
  sem_destroy(&gate);
}

BridgeMonitor::BridgeMonitor(int w, int k, int p): W(w),
                                                   K(k),
                                                   P(p) {
  sem_init(&sem_lock, 0, 1);
}

BridgeMonitor::~BridgeMonitor() {
  sem_destroy(&sem_lock);
}

void BridgeMonitor::wakeup_cars() {
  for (auto it = queue.begin(); it != queue.end();) {
    auto waiter = *it;
    if (can_enter(waiter->car)) {
      current_weight += waiter->car->weight;
      current_direction = waiter->car->direction;

      sem_post(&waiter->gate);
      it = queue.erase(it);
    } else {
      ++it;
    }
  }
}


void BridgeMonitor::enter(const Car *car) {
  sem_wait(&sem_lock);

  log_event(car, "REQ");

  if (can_enter(car)) {
    current_weight += car->weight;
    current_direction = car->direction;
    log_event(car, "ENTER");
    sem_post(&sem_lock);
    return;
  }

  auto waiter = std::make_shared<Waiter>(car);
  queue.push_back(waiter);

  sem_post(&sem_lock);

  sem_wait(&waiter->gate);

  sem_wait(&sem_lock);
  log_event(car, "ENTER");
  sem_post(&sem_lock);
}

void BridgeMonitor::exit(const Car *car) {
  sem_wait(&sem_lock);

  current_weight -= car->weight;
  log_event(car, "EXIT");
  wakeup_cars();

  sem_post(&sem_lock);
}

#elif defined(_WIN32)
void BridgeMonitor::wakeup_cars() {
  for (auto it = queue.begin(); it != queue.end();) {
    auto waiter = *it;
    if (can_enter(waiter->car)) {
      current_weight += waiter->car->weight;
      current_direction = waiter->car->direction;

      ReleaseSemaphore(waiter->gate, 1, nullptr);
      it = queue.erase(it);
    } else {
      ++it;
    }
  }
}

Waiter::Waiter(const Car *car):car(car) {
    gate = CreateSemaphore(nullptr, 0, 1, nullptr);
}

Waiter::~Waiter() {
    CloseHandle(gate);
}

BridgeMonitor::BridgeMonitor(int w, int k, int p): W(w),
                                                   K(k),
                                                   P(p) {
    sem_lock = CreateSemaphore(nullptr, 1, 1, nullptr);
}

BridgeMonitor::~BridgeMonitor() {
    CloseHandle(sem_lock);
}

void BridgeMonitor::enter(const Car *car) {
  WaitForSingleObject(sem_lock, INFINITE);

  log_event(car, "REQ");

  if (can_enter(car)) {
    current_weight += car->weight;
    current_direction = car->direction;
    log_event(car, "ENTER");
    ReleaseSemaphore(sem_lock, 1, nullptr);
    return;
  }

  auto waiter = std::make_shared<Waiter>(car);
  queue.push_back(waiter);

  ReleaseSemaphore(sem_lock, 1, nullptr);

  WaitForSingleObject(waiter->gate, INFINITE);
  WaitForSingleObject(sem_lock, INFINITE);
  log_event(car, "ENTER");
  ReleaseSemaphore(sem_lock, 1, nullptr);
}

void BridgeMonitor::exit(const Car *car) {
  WaitForSingleObject(sem_lock, INFINITE);

  current_weight -= car->weight;
  log_event(car, "EXIT");
  wakeup_cars();

  ReleaseSemaphore(sem_lock, 1, nullptr);
}

#endif