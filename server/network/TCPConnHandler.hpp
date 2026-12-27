#pragma once

#include <memory>
#include <mutex>
#include <unordered_map>
#include <atomic>
#include "Conn.hpp"

class TCPConnHandler {
public:
    TCPConnHandler();
    ~TCPConnHandler();

    void run();
    void addConn(std::shared_ptr<Conn> conn);
    Conn* getConn(ConnId id);
    void removeConn(ConnId id);
    void destoryConn(ConnId id);

    bool running() const noexcept;
    void running(bool v);
private:
    std::unordered_map<ConnId, std::shared_ptr<Conn>> connections;
    std::mutex mtx;
    std::atomic<bool> running_{false};

    int efd_;

    int handleRead(ConnId id);
    int handleWrite(ConnId id);
    void handleRWError(ConnId id, int rwv);
};