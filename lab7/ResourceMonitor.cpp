#include "ResourceMonitor.h"

#include <iostream>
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
  pthread_mutex_lock(&mutex);
  waiting[c]++;

  while (!can_enter(c)) {
    pthread_cond_wait(&cond, &mutex);
  }

  waiting[c]--;
  active[c]++;

  if (turn == c)
    ++batch_count;

  assert(active[WHITE] == 0 || active[BLACK] == 0);

  printf("%s-%d acceseaza resursa | activ: %d alb %d negru | asteapta %d alb %d negru\n",
         (c == WHITE ? "ALB" : "NEGRU"), id, active[WHITE], active[BLACK], waiting[WHITE], waiting[BLACK]);

  pthread_mutex_unlock(&mutex);
}

void lab7::ResourceMonitor::release(COLOR c, int id) {
  pthread_mutex_lock(&mutex);
  active[c]--;

  printf("%s-%d a terminat treaba | activ: %d alb %d negru | asteapta %d alb %d negru\n",
         (c == WHITE ? "ALB" : "NEGRU"), id, active[WHITE], active[BLACK], waiting[WHITE], waiting[BLACK]);

  if (active[c] == 0) {
    COLOR opp = opposite_color(c);
    batch_count = 0;

    if (waiting[opp] > 0) {
      turn = opp;
    } else if (waiting[c] > 0) {
      turn = c;
    }
  }

  pthread_cond_broadcast(&cond);
  pthread_mutex_unlock(&mutex);
}

lab7::ResourceMonitor::ResourceMonitor() {
  pthread_mutex_init(&mutex, nullptr);
  pthread_cond_init(&cond, nullptr);
}
