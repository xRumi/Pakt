#pragma once

#include "core/IdGen.hpp"

enum class ConnId : int {};
class Conn {
public:
    ConnId id{nextId<ConnId>()};

    Conn(int fd);
    ~Conn();

    int fd() const noexcept;
private:
    int fd_{-1};
};