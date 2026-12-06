#pragma once
#include <windows.h>
#include <random>

#include "ResourceMonitor.h"

namespace lab7 {
    struct WorkerArgs {
        ResourceMonitor* monitor;
        COLOR c;
        int id;
        int iterations;
    };

    // ReSharper disable once CppNonInlineFunctionDefinitionInHeaderFile
    DWORD WINAPI worker_routine(LPVOID args) {
        auto wargs = static_cast<WorkerArgs*>(args);
        COLOR c = wargs->c;
        int id = wargs->id;
        int iterations = wargs->iterations;
        ResourceMonitor* monitor = wargs->monitor;
        delete wargs;

        std::mt19937 rng(id + 100 * c);
        std::uniform_int_distribution<DWORD> work_time(10, 50);
        std::uniform_int_distribution<DWORD> idle_time(20, 200);

        for (int i = 0; i < iterations; i++) {
            Sleep(idle_time(rng));
            monitor->acquire(c, id);

            // printf("%s-%d utilizeaza resursa!\n", (c == WHITE ? "ALB" : "NEGRU"), id);
            Sleep(work_time(rng));

            monitor->release(c, id);
        }

        return 0;
    }
}
