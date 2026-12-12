#include "ThreadHelper.h"

#if defined(__linux__)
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

#elif defined(_WIN32)
DWORD WINAPI ThreadHelper::thread_helper(LPVOID args) {
  auto thread_obj = static_cast<ThreadHelper*>(args);
  thread_obj->run();
  return 0;
}

void ThreadHelper::start() {
	thread = CreateThread(nullptr, 0, thread_helper, this, 0, nullptr);
}

void ThreadHelper::join() {
	if (thread) {
		WaitForSingleObject(thread, INFINITE);
		CloseHandle(thread);
		thread = nullptr;
	}
}

#endif
