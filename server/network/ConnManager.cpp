#include "ConnManager.hpp"

Conn& ConnManager::add(int fd) {
    std::unique_ptr<Conn> ptr = std::make_unique<Conn>(fd);
    Conn& conn = *ptr;

    connections.emplace(conn.id, std::move(ptr));
    return conn;
}

Conn *ConnManager::find(ConnId id) {
    if (!connections.contains(id)) return nullptr;
    return connections.at(id).get();
}

void ConnManager::remove(ConnId id) {
    connections.erase(id);
}