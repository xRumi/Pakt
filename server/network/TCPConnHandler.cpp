#include "TCPConnHandler.hpp"
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>
#include <sys/poll.h>
#include <sys/eventfd.h>
#include <core/Logger.hpp>
#include <cstring>

TCPConnHandler::TCPConnHandler() {
    int fd = eventfd(0, EFD_NONBLOCK);
    if (fd < 0) {
        logger.error("eventfd() %s", std::strerror(errno));
    }
    efd_ = fd;
}
TCPConnHandler::~TCPConnHandler() {
    close(efd_);
}

void TCPConnHandler::run() {
    while (running_) {
        std::vector<pollfd> pfds;
        std::vector<ConnId> connIds;

        pollfd pfd = {efd_, POLLIN, 0};
        pfds.push_back(pfd);
        connIds.push_back((ConnId)0);

        {
            std::lock_guard<std::mutex> lock(mtx);

            for (auto& [id, conn] : connections) {
                int fd = conn->fd();
                if (fd < 0) {
                    removeConn(conn->id);
                    continue;
                }

                pollfd pfd = {fd, POLLIN, 0};
                if (conn->outgoing.size()) pfd.events |= POLLOUT;

                pfds.push_back(pfd);
                connIds.push_back(conn->id);
            }
        }

        if (poll(pfds.data(), pfds.size(), -1) <= 0) continue;

        for (int i = 0; i < pfds.size(); i++) {
            pollfd pfd = pfds[i];
            if (!pfd.events) continue;

            // Event indicates that there are new Conn to handle.
            if (i == 0) {
                uint64_t val = 0;
                read(pfd.fd, &val, sizeof(val));
                continue;
            }

            ConnId id = connIds[i];

            if (pfd.revents & POLLIN) handleRWError(id, handleRead(id));
            if (pfd.revents & POLLOUT) handleRWError(id, handleWrite(id));
            if (pfd.revents & POLLERR) handleRWError(id, 0);
        }
    }
}

void TCPConnHandler::addConn(std::shared_ptr<Conn> conn) {
    fcntl(conn->fd(), F_SETFL, fcntl(conn->fd(), F_GETFL) | O_NONBLOCK);

    std::lock_guard<std::mutex> lock(mtx);
    connections.emplace(conn->id, std::move(conn));

    uint64_t v = 1;
    write(efd_, &v, sizeof(v));
}
Conn* TCPConnHandler::getConn(ConnId id) {
    auto it = connections.find(id);
    if (it == connections.end()) return nullptr;
    return it->second.get();
}

void TCPConnHandler::removeConn(ConnId id) {
    auto it = connections.find(id);
    if (it == connections.end()) return;
    connections.erase(it);
}

void TCPConnHandler::destoryConn(ConnId id) {
    auto it = connections.find(id);
    if (it == connections.end()) return;

    it->second->closeConn();
    connections.erase(it);
}

void TCPConnHandler::running(bool v) {
    if (running_ != v) {
        running_ = v;
        running_.notify_all();
    }
}

bool TCPConnHandler::running() const noexcept {
    return running_;
}

int TCPConnHandler::handleRead(ConnId id) {
    auto it = connections.find(id);
    if (it == connections.end()) return 0;

    Conn& conn = *it->second;
    if (conn.fd() < 0) return -1;

    uint8_t rbuf[64 * 1024];

    ssize_t rv = read(conn.fd(), rbuf, sizeof(rbuf));
    if (rv <= 0) return rv;

    conn.incoming.insert(conn.incoming.end(), rbuf, rbuf + rv);

    conn.try_decodePacket();
    return rv;
}

int TCPConnHandler::handleWrite(ConnId id) {
    auto it = connections.find(id);
    if (it == connections.end()) return 0;

    Conn& conn = *it->second;
    if (conn.fd() < 0) return -1;

    std::size_t size = conn.outgoing.size() - conn.outgoingOffset;
    if (size == 0) return -1;

    ssize_t wv = write(conn.fd(), &conn.outgoing.front() + conn.outgoingOffset, size);
    if (wv <= 0) return wv;

    conn.outgoingOffset += wv;
    if (conn.outgoingOffset == conn.outgoing.size()) {
        conn.outgoing.clear();
        conn.outgoingOffset = 0;
    }

    return wv;
}

void TCPConnHandler::handleRWError(ConnId id, int rwv) {
    if (rwv == 0) {
        destoryConn(id);
        return;
    }
}