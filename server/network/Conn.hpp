#pragma once

#include "core/IdGen.hpp"
#include <atomic>
#include <memory>
#include "BasePacket.hpp"
#include "core/Logger.hpp"
#include "Packet.hpp"
#include "ChainBuffer.hpp"

enum class ConnId : int {};
class Conn {
public:
    Conn(int fd);
    ~Conn();

    const ConnId id{nextId<ConnId>()};

    ChainBuffer incoming;
    ChainBuffer outgoing;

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