#include "BridgeMonitor.h"

#include "Car.h"
#include "util/TimeService.h"

#if defined(__linux__)
struct Waiter {
  sem_t gate{};
  const Car* car;
  int overtakes=0;  // overtakes from the same direction
  int opp_turns=0; // cars from the opposite direction that passed before this

  Waiter(const Car* car);
  ~Waiter();
};
#elif defined(_WIN32)
struct Waiter {
  HANDLE gate{};
  const Car* car;
  int overtakes=0;  // overtakes from the same direction
  int opp_turns=0; // cars from the opposite direction that passed before this

  Waiter(const Car* car);
  ~Waiter();
};
#endif


void BridgeMonitor::log_event(const Car *car, const std::string& event_name) const {
  auto timestamp_us = TimeService::get_instance()->getTimestamp();
  printf("%-4lld %-2d %s %d %-4s %-5s %d\n",
    static_cast<long long>(timestamp_us.count()),
    car->id,
    to_string(car->direction),
    car->weight,
    "NORM",
    event_name.c_str(),
    current_weight);
  //printf("waiting: %dS, %dN\n", waiting[0], waiting[1]);
}

bool BridgeMonitor::can_enter(const Car *car) const {
  // Regula a)
  if (current_weight > 0 && current_direction != car->direction)
    return false;

  // Regula b)
  if (current_weight + car->weight > W)
    return false;

  for (auto w : queue) {
    if (w->car == car) {
      break;
    }

    // Regula f) Din momentul în care o mașină cere accesul, pot intra înaintea ei cel mult K mașini din sens opus.
    if (w->opp_turns >= K && w->car->direction != car->direction)
      return false;

    // Regula g) Din momentul în care o mașină cere accesul, pot intra înaintea ei cel mult P mașini din același sens care au cerut accesul după ea.
    if (w->overtakes >= P && w->car->direction == car->direction)
      return false;
  }

  return true;
}

void BridgeMonitor::admit(const Car *car) {
  current_weight += car->weight;
  current_direction = car->direction;

  bool ahead_of_current_car = true;
  for (auto w : queue) {
    if (w->car == car) {
      ahead_of_current_car = false;
      continue;
    }

    // Regula f)
    if (w->car->direction != car->direction)
      w->opp_turns++;

    // Regula g)
    if (ahead_of_current_car && w->car->direction == car->direction)
      w->overtakes++;
  }

  log_event(car, "ENTER");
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
      admit(waiter->car);
      sem_post(&waiter->gate);
      it = queue.erase(it);
    } else {
      ++it;
    }
  }
}

void BridgeMonitor::acquire(const Car *car) {
  sem_wait(&sem_lock);

  log_event(car, "REQ");

  if (can_enter(car)) {
    // Regula e)
    admit(car);
    sem_post(&sem_lock);
    return;
  }

  auto waiter = std::make_shared<Waiter>(car);
  queue.push_back(waiter);

  sem_post(&sem_lock);

  sem_wait(&waiter->gate);
}

void BridgeMonitor::release(const Car *car) {
  sem_wait(&sem_lock);

  current_weight -= car->weight;

  log_event(car, "EXIT");
  wakeup_cars();

  sem_post(&sem_lock);
}

#elif defined(_WIN32)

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

void BridgeMonitor::wakeup_cars() {
  for (auto it = queue.begin(); it != queue.end();) {
    auto waiter = *it;
    if (can_enter(waiter->car)) {
      admit(waiter->car);
      ReleaseSemaphore(waiter->gate, 1, nullptr);
      it = queue.erase(it);
    } else {
      ++it;
    }
  }
}

void BridgeMonitor::acquire(const Car *car) {
    WaitForSingleObject(sem_lock, INFINITE);

  log_event(car, "REQ");

  if (can_enter(car)) {
    // Regula e)
    admit(car);
    ReleaseSemaphore(sem_lock, 1, 0);
    return;
  }

  auto waiter = std::make_shared<Waiter>(car);
  queue.push_back(waiter);

    ReleaseSemaphore(sem_lock, 1, 0);

  WaitForSingleObject(waiter->gate, INFINITE);
}

void BridgeMonitor::release(const Car *car) {
    WaitForSingleObject(sem_lock, INFINITE);

  current_weight -= car->weight;

  log_event(car, "EXIT");
  wakeup_cars();

    ReleaseSemaphore(sem_lock, 1, 0);
}

#endif