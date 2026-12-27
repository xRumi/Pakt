#pragma once

#include "core/IdGen.hpp"
#include <atomic>
#include <deque>
#include <memory>
#include "BasePacket.hpp"
#include "core/Logger.hpp"
#include "Packet.hpp"

enum class ConnId : int {};
class Conn {
public:
    Conn(int fd);
    ~Conn();

    const ConnId id{nextId<ConnId>()};

    std::deque<uint8_t> incoming;
    std::deque<uint8_t> outgoing;
    std::size_t outgoingOffset{0};

    int fd() const noexcept;
    void closeConn();
    void try_decodePacket();
private:
    std::atomic<int> fd_{-1};
    Logger logger;

    void processPacket(std::unique_ptr<BasePacket> packet);
    void processEchoPacket(EchoPacket* echo);
    void processRunPacket(RunPacket* run);
};