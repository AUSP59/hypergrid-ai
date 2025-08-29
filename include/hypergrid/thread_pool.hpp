\
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <functional>
#include <future>

namespace hypergrid {

class ThreadPool {
  std::vector<std::thread> workers;
  std::mutex m;
  std::condition_variable cv;
  bool stop=false;
  std::queue<std::function<void()>> q;

public:
  explicit ThreadPool(unsigned n){
    if (n==0) n = std::thread::hardware_concurrency();
    if (n==0) n = 2;
    for (unsigned i=0;i<n;i++){
      workers.emplace_back([this]{
        for(;;){
          std::function<void()> job;
          {
            std::unique_lock<std::mutex> lk(m);
            cv.wait(lk, [this]{ return stop || !q.empty(); });
            if (stop && q.empty()) return;
            job = std::move(q.front()); q.pop();
          }
          job();
        }
      });
    }
  }
  ~ThreadPool(){
    {
      std::lock_guard<std::mutex> lk(m);
      stop = true;
    }
    cv.notify_all();
    for (auto &t: workers) if (t.joinable()) t.join();
  }
  template<class F, class...Args>
  auto submit(F&& f, Args&&...args) -> std::future<decltype(f(args...))>{
    using R = decltype(f(args...));
    auto task = std::make_shared<std::packaged_task<R()>>(std::bind(std::forward<F>(f), std::forward<Args>(args)...));
    std::future<R> fut = task->get_future();
    {
      std::lock_guard<std::mutex> lk(m);
      q.emplace([task]{ (*task)(); });
    }
    cv.notify_one();
    return fut;
  }
};

} // namespace hypergrid
