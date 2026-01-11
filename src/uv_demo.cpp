#include <uv.h>
#include <iostream>
#include <atomic>

static uv_loop_t* g_loop = nullptr;
static std::atomic<int> g_done{0};

void on_timer_hi(uv_timer_t* handle) {
  std::cout << "hi" << std::endl;
  uv_timer_stop(handle);
  if (g_done.fetch_add(1) + 1 == 2) uv_stop(g_loop);
}

void on_timer_hello(uv_timer_t* handle) {
  std::cout << "hello" << std::endl;
  uv_timer_stop(handle);
  if (g_done.fetch_add(1) + 1 == 2) uv_stop(g_loop);
}

int main() {
  g_loop = uv_default_loop();

  uv_timer_t t1;
  uv_timer_t t2;

  uv_timer_init(g_loop, &t1);
  uv_timer_init(g_loop, &t2);

  // start timers with zero timeout so they run on the next loop iteration
  uv_timer_start(&t1, on_timer_hi, 0, 0);
  uv_timer_start(&t2, on_timer_hello, 0, 0);

  uv_run(g_loop, UV_RUN_DEFAULT);

  uv_loop_close(g_loop);
  return 0;
}
