#pragma once
#include <windows.h>

namespace lab7 {
    enum COLOR {
        NONE,
        WHITE = 0,
        BLACK = 1
    };

    class ResourceMonitor {
        static constexpr int MAX_BATCH = 4;

        int batch_count = 0;
        int active[2] = { 0, 0 };
        int waiting[2] = { 0, 0 };
        COLOR turn = WHITE;
        CRITICAL_SECTION cs;
        CONDITION_VARIABLE cv;

        static COLOR opposite_color(COLOR c);

        [[nodiscard]] bool can_enter(COLOR c) const;

    public:
        void acquire(COLOR c, int id);
        void release(COLOR c, int id);

        ResourceMonitor();
        ~ResourceMonitor();

        ResourceMonitor(const ResourceMonitor&) = delete;
        ResourceMonitor& operator=(const ResourceMonitor&) = delete;
    };
}
