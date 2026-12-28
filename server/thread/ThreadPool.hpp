#pragma once

#include <vector>
#include <thread>
#include <queue>
#include <functional>
#include <mutex>

class ThreadPool {
public:
    ThreadPool(int limit) : limit(limit) {}

    void enqueue(std::function<void()> task);
    void try_run();
    void stop();
private:
    std::vector<std::thread> threads;
    std::queue<std::function<void()>> tasks;

    int limit{8};
    std::mutex mtx;
    std::atomic<bool> not_empty;
    std::atomic<bool> running{true};

    void thread_run();
    void thread_loop();
};