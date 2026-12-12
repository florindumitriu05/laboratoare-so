//
// Created by alex on 12/12/2026.
//

#pragma once
#include <pthread.h>

class ThreadHelper {
public:
  void start();
  void join();

  virtual ~ThreadHelper() = default;
protected:
  virtual void run() = 0;
private:
  pthread_t thread{};
  static void* thread_helper(void* args);
};
