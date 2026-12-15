#include <csignal>
#include <iostream>
#include <pqrs/osx/autorelease_pool.hpp>
#include <pqrs/osx/input_source_selector.hpp>
#include <pqrs/thread_wait.hpp>

namespace {
auto global_wait = pqrs::make_thread_wait();
}

int main() {
  std::signal(SIGINT, [](int) {
    global_wait->notify();
  });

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

  std::thread thread([&selector] {
    global_wait->wait_notice();

    selector = nullptr;

    CFRunLoopStop(CFRunLoopGetMain());
  });

  // ============================================================

  CFRunLoopRun();

  // ============================================================

  thread.join();

  dispatcher->terminate();
  dispatcher = nullptr;

  std::cout << "finished" << std::endl;

  return 0;
}
