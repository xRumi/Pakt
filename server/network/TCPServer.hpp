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
    ThreadPool threadPool;

    std::vector<TCPConnHandler> handlers{4};
    int handlerIndex{0};

    void setupHandlers();
    int nextHandlerIndex();
};