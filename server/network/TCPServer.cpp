#include "network/TCPServer.hpp"
#include <sys/socket.h>
#include <cstring>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <unistd.h>

void TCPServer::start() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        logger.error("socket() %s", std::strerror(errno));
    }

    this->fd = fd;

    int val = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));

    in_addr addr;
    if (inet_aton(this->addr.c_str(), &addr) == 0) {
        logger.error("inet_aton() invalid addr provided");
    }

    sockaddr_in addrIn{};
    addrIn.sin_family = AF_INET;
    addrIn.sin_port = htons(port);
    addrIn.sin_addr = addr;

    if (bind(fd, (struct sockaddr*)&addrIn, sizeof(addrIn)) < 0) {
        logger.error("bind() %s", std::strerror(errno));
    }

    if (listen(fd, SOMAXCONN) < 0) {
        logger.error("listen() %s", std::strerror(errno));
    }

    logger.info("Listening for connection on %s:%d", this->addr.c_str(), port);

    while (true) {
        sockaddr_in connAddr{};
        socklen_t connAddrLen = sizeof(connAddr);

        int connfd = accept(fd, (struct sockaddr*)&connAddr, &connAddrLen);
        if (connfd < 0) {
            continue;
        }

        // Connection established
        logger.info("client %s:%d connected", inet_ntoa(connAddr.sin_addr), connAddr.sin_port);
        auto conn = connManager.addConn(connfd);

        // Handle Conn.
        handleConn(conn);
    }
}

void TCPServer::handleConn(std::shared_ptr<Conn>& conn) {
    // Give Conn to ConnHandlers.
    static int handlerIndex = -1;
    handlerIndex = (handlerIndex + 1) % connHandler.size();

    TCPConnHandler& handler = connHandler.at(handlerIndex);
    handler.addConn(conn);

    // Run conn handler if it isn't running yet.
    std::lock_guard<std::mutex> lock(mtx);
    if (!handler.running()) {
        handler.running(true);

        threadPool.enqueue([h = &handler] {
            h->run();
        });

        threadPool.try_run();
    }
}

TCPServer::~TCPServer() {
    if (fd < 0) return;
    close(fd);
}
