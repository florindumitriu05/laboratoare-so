#pragma once
#include <random>
#include <unistd.h>

#include "ResourceMonitor.h"

namespace lab7 {
  struct WorkerArgs {
    ResourceMonitor* monitor;
    COLOR c;
    int id;
    int iterations;
  };

  // ReSharper disable once CppNonInlineFunctionDefinitionInHeaderFile
  void* worker_routine(void* args) {
    auto wargs = static_cast<WorkerArgs*>(args);
    COLOR c = wargs->c;
    int id = wargs->id;

    std::mt19937 rng(wargs->id + (100)*wargs->c);
    std::uniform_int_distribution<int> work_time(10, 50);
    std::uniform_int_distribution<int> idle_time(20, 200);

    for (int i = 0; i < wargs->iterations; i++) {
      usleep(idle_time(rng)*1000);
      wargs->monitor->acquire(c, id);

      //printf("%s-%d utilizeaza resursa!\n", (c == WHITE ? "ALB" : "NEGRU"), id);
      usleep(work_time(rng)*1000);

      wargs->monitor->release(c, id);
    }

    delete wargs;
    return nullptr;
  }
}
