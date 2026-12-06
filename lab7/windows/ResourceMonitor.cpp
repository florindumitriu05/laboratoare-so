#include "ResourceMonitor.h"

#include <cstdio>
#include <cassert>

lab7::COLOR lab7::ResourceMonitor::opposite_color(COLOR c) {
    return c == WHITE ? BLACK : WHITE;
}

bool lab7::ResourceMonitor::can_enter(COLOR c) const {
    COLOR opp = opposite_color(c);

    if (active[opp] > 0)
        return false;

    if (waiting[opp] == 0)
        return true;

    return turn == c && batch_count < MAX_BATCH;
}

void lab7::ResourceMonitor::acquire(COLOR c, int id) {
    EnterCriticalSection(&cs);
    waiting[c]++;

    while (!can_enter(c)) {
        SleepConditionVariableCS(&cv, &cs, INFINITE);
    }

    waiting[c]--;
    active[c]++;

    if (turn == c)
        ++batch_count;

    assert(active[WHITE] == 0 || active[BLACK] == 0);

    printf("%s-%d acceseaza resursa | activ: %d alb %d negru | asteapta %d alb %d negru\n",
        (c == WHITE ? "ALB" : "NEGRU"), id, active[WHITE], active[BLACK], waiting[WHITE], waiting[BLACK]);

    LeaveCriticalSection(&cs);
}

void lab7::ResourceMonitor::release(COLOR c, int id) {
    EnterCriticalSection(&cs);
    active[c]--;

    printf("%s-%d a terminat treaba | activ: %d alb %d negru | asteapta %d alb %d negru\n",
        (c == WHITE ? "ALB" : "NEGRU"), id, active[WHITE], active[BLACK], waiting[WHITE], waiting[BLACK]);

    if (active[c] == 0) {
        COLOR opp = opposite_color(c);
        batch_count = 0;

        if (waiting[opp] > 0) {
            turn = opp;
        }
        else if (waiting[c] > 0) {
            turn = c;
        }
    }

    WakeAllConditionVariable(&cv);
    LeaveCriticalSection(&cs);
}

lab7::ResourceMonitor::ResourceMonitor() {
    InitializeCriticalSection(&cs);
    InitializeConditionVariable(&cv);
}

lab7::ResourceMonitor::~ResourceMonitor() {
    DeleteCriticalSection(&cs);
}