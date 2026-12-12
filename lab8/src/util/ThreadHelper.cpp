//
// Created by alex on 12/12/2026.
//

#include "ThreadHelper.h"

void* ThreadHelper::thread_helper(void *args) {
  auto thread_obj = static_cast<ThreadHelper*>(args);
  thread_obj->run();
  return nullptr;
}

void ThreadHelper::start() {
  pthread_create(&thread, nullptr, thread_helper, (void*)this);
}

void ThreadHelper::join() {
  void *thread_return;
  pthread_join(thread, &thread_return);
}
