#include "TCPConnHandler.hpp"
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>

void TCPConnHandler::run() {
    running_ = true;

    while (running_) {
        mtx.lock();
        for (auto& [id, conn] : connections) {
            int fd = conn->fd();

            char wbuf[] = "ping";
            write(fd, wbuf, sizeof(wbuf));

            close(fd);
        }
        connections.clear();
        mtx.unlock();
    }
}

void TCPConnHandler::addConn(Conn& conn) {
    fcntl(conn.fd(), F_SETFL, fcntl(conn.fd(), F_GETFL) | O_NONBLOCK);

    auto lock = std::lock_guard<std::mutex>(mtx);
    connections.emplace(conn.id, &conn);
}
bool TCPConnHandler::running() { return running_; }