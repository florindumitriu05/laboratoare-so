#include <array>

#include "ResourceMonitor.h"
#include "Worker.h"

int main() {
  const int nr_white_threads = 4,
            nr_black_threads = 8;
  constexpr int total_threads = nr_black_threads+nr_white_threads;

  lab7::ResourceMonitor resource_monitor{};
  std::array<pthread_t, total_threads> threads{};

  int idx = 0;
  for (int i = 0; i < nr_white_threads; i++) {
    auto wargs = new lab7::WorkerArgs{&resource_monitor, lab7::WHITE, i, 10};
    pthread_create(&threads[idx++], nullptr, lab7::worker_routine, wargs);
  }
  for (int i = 0; i < nr_black_threads; i++) {
    auto wargs = new lab7::WorkerArgs{&resource_monitor, lab7::BLACK, i, 10};
    pthread_create(&threads[idx++], nullptr, lab7::worker_routine, wargs);
  }

  for (int i = 0; i < total_threads; ++i) {
    pthread_join(threads[i], nullptr);
  }

  return 0;
}
