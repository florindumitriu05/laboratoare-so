#include <windows.h>
#include <cstdio>

#include "ResourceMonitor.h"
#include "Worker.h"

int main() {
    constexpr int nr_white_threads = 4;
    constexpr int nr_black_threads = 8;
    constexpr int total_threads = nr_white_threads + nr_black_threads;

    lab7::ResourceMonitor resource_monitor{};
    HANDLE threads[total_threads]{};

    int idx = 0;
    for (int i = 0; i < nr_white_threads; i++) {
        auto wargs = new lab7::WorkerArgs{ &resource_monitor, lab7::WHITE, i, 10 };
        threads[idx] = CreateThread(nullptr, 0, lab7::worker_routine, wargs, 0, nullptr);
        if (threads[idx] == nullptr) {
            delete wargs;
            fprintf(stderr, "CreateThread failed for WHITE-%d (error %lu)\n", i, GetLastError());
            return 1;
        }
        ++idx;
    }

    for (int i = 0; i < nr_black_threads; i++) {
        auto wargs = new lab7::WorkerArgs{ &resource_monitor, lab7::BLACK, i, 10 };
        threads[idx] = CreateThread(nullptr, 0, lab7::worker_routine, wargs, 0, nullptr);
        if (threads[idx] == nullptr) {
            delete wargs;
            fprintf(stderr, "CreateThread failed for BLACK-%d (error %lu)\n", i, GetLastError());
            return 1;
        }
        ++idx;
    }

    WaitForMultipleObjects(total_threads, threads, TRUE, INFINITE);

    for (int i = 0; i < total_threads; ++i) {
        CloseHandle(threads[i]);
    }

    return 0;
}