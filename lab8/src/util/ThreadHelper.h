#pragma once
#if defined(__linux__)
#include <pthread.h>
#elif defined(_WIN32)
#include <windows.h>
#endif

class ThreadHelper {
public:
  void start();
  void join();

  virtual ~ThreadHelper() = default;
protected:
  virtual void run() = 0;
private:
#if defined(__linux__)
  pthread_t thread{};
  static void* thread_helper(void* args);
#elif defined(_WIN32)
	HANDLE thread{};
	static DWORD WINAPI thread_helper(LPVOID args);
#endif
};
