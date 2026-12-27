#include "Conn.hpp"
#include <unistd.h>
#include "core/Logger.hpp"
#include <arpa/inet.h>

Conn::Conn(int fd) : fd_(fd) {
    sockaddr_in addr{};
    socklen_t addrLen = sizeof(addr);
    getpeername(fd, (struct sockaddr*)&addr, &addrLen);

    std::string connAddr(inet_ntoa(addr.sin_addr));
    logger.setPrefix(connAddr + ":" + std::to_string(addr.sin_port));
}

Conn::~Conn() {
    closeConn();
}

int Conn::fd() const noexcept {
    return fd_;
}

void Conn::closeConn() {
    if (fd_ < 0) return;
    close(fd_);
    fd_ = -1;
}

void Conn::try_decodePacket() {
    if (!incoming.size()) return;

    // TODO: Replace deque with custom container.
    // For now let's just copy to vector.
    std::vector<uint8_t> iv{incoming.begin(), incoming.end()};

    if (!BasePacket::decodable(iv)) return;

    BasePacket basePacket{BasePacketType::GENERIC};

    // If basePacket is invalid, close the connection.
    if (!basePacket.try_decode(iv) || !basePacket.valid()) closeConn();

    if (iv.size() < basePacket.totalSize()) return;

    auto packet = decodePacket(basePacket.type, iv);
    if (!packet.has_value()) closeConn();

    incoming.erase(incoming.begin(), incoming.begin() + packet.value()->totalSize());
    processPacket(std::move(packet.value()));
}

void Conn::processPacket(std::unique_ptr<BasePacket> packet) {
    switch (packet->type) {
        case BasePacketType::GENERIC: {
            logger.debug("Generic packet received");
            break;
        }
        case BasePacketType::ECHO_PACKET: {
            EchoPacket* echo = dynamic_cast<EchoPacket*>(packet.get());
            logger.debug("Echo packet received = %s", echo->msg.c_str());
            processEchoPacket(echo);
            break;
        }
        case BasePacketType::RUN_PACKET: {
            RunPacket* run = dynamic_cast<RunPacket*>(packet.get());
            logger.debug("Run packet received = %s", run->getFullCmd().c_str());
            processRunPacket(run);
            break;
        }
        case BasePacketType::MAX_COUNT:
        break;
    }
}

void Conn::processEchoPacket(EchoPacket* echo) {
    std::vector<uint8_t> payload;

    EchoPacket ec;
    ec.msg = echo->msg;
    ec.encode(payload);

    outgoing.insert(outgoing.begin(), payload.begin(), payload.end());
}
void Conn::processRunPacket(RunPacket *run) {}