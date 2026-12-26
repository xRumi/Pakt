#pragma once

#include <memory>
#include <unordered_map>
#include "Conn.hpp"

class ConnManager {
public:
    Conn& add(int fd);
    Conn* find(ConnId id);
    void remove(ConnId id);
private:
    std::unordered_map<ConnId, std::unique_ptr<Conn>> connections;
};

