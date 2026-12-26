#pragma once

#include <mutex>
#include <unordered_map>
#include <atomic>
#include "Conn.hpp"

class TCPConnHandler {
public:
    void run();
    void addConn(Conn& conn);
    bool running();
private:
    std::unordered_map<ConnId, Conn*> connections;
    std::mutex mtx;
    std::atomic<bool> running_{false};
};