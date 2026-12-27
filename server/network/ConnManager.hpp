#pragma once

#include <memory>
#include <unordered_map>
#include "Conn.hpp"

class ConnManager {
public:
    std::shared_ptr<Conn> addConn(int fd);

    Conn* findConn(ConnId id);
    void removeConn(ConnId id);
private:
    std::unordered_map<ConnId, std::shared_ptr<Conn>> connections;
};

