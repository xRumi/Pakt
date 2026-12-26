#pragma once

#include <vector>
#include <thread>
#include <queue>
#include <functional>
#include <mutex>

class ThreadPool {
public:
    int limit{8};

    void enqueue(std::function<void()> task);
    void try_run();
    void stop();
private:
    std::vector<std::thread> threads;
    std::queue<std::function<void()>> tasks;

    std::mutex mtx;
    std::atomic<bool> not_empty;
    std::atomic<bool> running{true};

    bool try_newThread();
    void thread_loop();
};