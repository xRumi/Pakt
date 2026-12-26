#include "ThreadPool.hpp"

void ThreadPool::enqueue(std::function<void()> task) {
    auto lock = std::lock_guard<std::mutex>(mtx);

    tasks.push(task);
    if (!try_newThread()) not_empty.notify_one();
}

bool ThreadPool::try_newThread() {
    if (threads.size() >= limit) return false;
    std::thread thread = std::thread(&ThreadPool::thread_loop, this);
    threads.push_back(std::move(thread));
    return true;
}

void ThreadPool::thread_loop() {
    while (running.load(std::memory_order_relaxed)) {
        not_empty.wait(false, std::memory_order_relaxed);

        mtx.lock();
        if (!tasks.size()) continue;

        std::function<void()> task = tasks.front();
        tasks.pop();

        mtx.unlock();

        task();
    }
}

void ThreadPool::try_run() {
    auto lock = std::lock_guard<std::mutex>(mtx);
    if (tasks.size()) {
        not_empty = true;
        if (!try_newThread()) not_empty.notify_one();
    }
}

void ThreadPool::stop() {
    running = false;
    not_empty.notify_all();
}