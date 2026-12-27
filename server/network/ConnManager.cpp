#include "ConnManager.hpp"
#include <unistd.h>

std::shared_ptr<Conn> ConnManager::addConn(int fd) {
    std::shared_ptr<Conn> conn = std::make_shared<Conn>(fd);
    connections.emplace(conn->id, conn);
    return conn;
}

Conn* ConnManager::findConn(ConnId id) {
    if (!connections.contains(id)) return nullptr;
    return connections.at(id).get();
}

void ConnManager::removeConn(ConnId id) {
    auto it = connections.find(id);
    if (it == connections.end()) return;

    int fd = it->second->fd();
    if (fd >= 0) close(fd);

    it->second->fd(-1);
    connections.erase(it);
}