#include "ConnManager.hpp"
#include <unistd.h>

std::shared_ptr<Conn> ConnManager::addConn(int fd) {
    std::shared_ptr<Conn> conn = std::make_shared<Conn>(fd);
    connections.emplace(conn->id, conn);
    return conn;
}
void ConnManager::removeClosedConn() {
    std::vector<ConnId> toRemove;
    for (auto& [id, conn] : connections) {
        if (conn->fd() < 0) {
            toRemove.push_back(id);
        }
    }
    for (const auto& id : toRemove) {
        removeConn(id);
    }
}

void ConnManager::removeConn(ConnId id) {
    auto it = connections.find(id);
    if (it == connections.end()) return;

    it->second->closeConn();
    connections.erase(it);
}