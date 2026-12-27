#pragma once

#include "core/IdGen.hpp"
#include <atomic>
#include <deque>

enum class ConnId : int {};
class Conn {
public:
    ConnId id{nextId<ConnId>()};

    std::deque<uint8_t> incoming;
    std::deque<uint8_t> outgoing;
    std::size_t outgoingOffset{0};

    Conn(int fd);
    ~Conn();

    int fd() const noexcept;
    void fd(int fd);
    void clearOutgoing();
private:
    std::atomic<int> fd_{-1};
};