#include "ThreadPool.hpp"

void ThreadPool::enqueue(std::function<void()> task) {
    {
        std::lock_guard<std::mutex> lock(mtx);
        tasks.push(task);

        not_empty = true;
        not_empty.notify_one();
    }
    thread_run();
}

/**
 * @brief Creates a new thread if within limit, otherwise notifies others.
 * 
 */
void ThreadPool::thread_run() {
    std::lock_guard<std::mutex> lock(mtx);
    if (tasks.size() == 0) return;

    not_empty = true;

    // Prefer creating new thread.
    if (threads.size() < limit) {
        std::thread thread = std::thread(&ThreadPool::thread_loop, this);
        threads.push_back(std::move(thread));
        return;
    }

    // Limit reached, new thread won't be created.
    // Notify others to complete the task.
    if (tasks.size() == 1) not_empty.notify_one();
    else not_empty.notify_all();
}

void ThreadPool::thread_loop() {
    while (running.load(std::memory_order_relaxed)) {
        not_empty.wait(false, std::memory_order_relaxed);

        std::function<void()> task;

        {
            std::lock_guard<std::mutex> lock(mtx);
            if (!tasks.size()) {
                not_empty = false;
                continue;
            }

            task = tasks.front();
            tasks.pop();

            if (!tasks.size()) not_empty = false;
        }

        task();
    }
}

void ThreadPool::try_run() {
    thread_run();
}

void ThreadPool::stop() {
    running = false;
    not_empty = true;
    not_empty.notify_all();
}