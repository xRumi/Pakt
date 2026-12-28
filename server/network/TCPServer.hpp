#pragma once

#include "core/Logger.hpp"
#include "ConnManager.hpp"
#include "thread/ThreadPool.hpp"
#include "TCPConnHandler.hpp"

class TCPServer {
public:
    std::string addr{"0.0.0.0"};
    uint16_t port{};

    ~TCPServer();

    void start();
private:
    int fd{-1};

    Logger logger{"TCPServer"};
    ConnManager connManager;
    ThreadPool threadPool{4};
    std::mutex mtx;

    std::vector<TCPConnHandler> connHandler{4};
    void handleConn(std::shared_ptr<Conn>& conn);
};