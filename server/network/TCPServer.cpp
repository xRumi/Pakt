#include "network/TCPServer.hpp"
#include <sys/socket.h>
#include <cstring>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <unistd.h>

void TCPServer::start() {
    setupHandlers();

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
        Conn& conn = connManager.add(connfd);

        handlers.at(nextHandlerIndex()).addConn(conn);
        threadPool.try_run();
    }
}

void TCPServer::setupHandlers() {
    for (auto& handler : handlers) {
        if (handler.running()) continue;
        threadPool.enqueue([h = &handler] { h->run(); });
    }
}

int TCPServer::nextHandlerIndex() {
  int index = handlerIndex;
  handlerIndex = (handlerIndex + 1) % handlers.size();
  return index;
}

TCPServer::~TCPServer() {
    if (fd < 0) return;
    close(fd);
}
