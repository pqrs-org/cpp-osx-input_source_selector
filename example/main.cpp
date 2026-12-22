#include <atomic>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <pqrs/osx/autorelease_pool.hpp>
#include <pqrs/osx/input_source_selector.hpp>
#include <pthread.h>

int main() {
  // Worker threads inherit this mask. Wait for SIGINT outside a handler so
  // stopping the run loop and releasing the selector are safe.
  sigset_t signals;
  sigemptyset(&signals);
  sigaddset(&signals, SIGINT);
  if (const auto error = pthread_sigmask(SIG_BLOCK, &signals, nullptr); error != 0) {
    std::cerr << "pthread_sigmask failed: " << std::strerror(error) << std::endl;
    return EXIT_FAILURE;
  }

  auto time_source = std::make_shared<pqrs::dispatcher::hardware_time_source>();
  auto dispatcher = std::make_shared<pqrs::dispatcher::dispatcher>(
      time_source,
      pqrs::osx::autorelease_pool::execute_with_autorelease_pool);

  auto selector = std::make_shared<pqrs::osx::input_source_selector::selector>(dispatcher);

  std::vector<pqrs::osx::input_source_selector::specifier> specifiers;

  {
    pqrs::osx::input_source_selector::specifier s;
    s.set_language("^ja$");
    specifiers.push_back(s);
  }

  selector->async_select(specifiers);

  int wait_error = 0;
  std::atomic<bool> stopped{false};
  std::thread thread([&] {
    int received_signal = 0;
    wait_error = sigwait(&signals, &received_signal);

    selector = nullptr;

    stopped = true;
    CFRunLoopStop(CFRunLoopGetMain());
  });

  // ============================================================

  while (!stopped) {
    if (CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.5, false) == kCFRunLoopRunFinished) {
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
  }

  // ============================================================

  thread.join();
  if (wait_error != 0) {
    std::cerr << "sigwait failed: " << std::strerror(wait_error) << std::endl;
  }

  dispatcher->terminate();
  dispatcher = nullptr;

  std::cout << "finished" << std::endl;

  return wait_error == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
