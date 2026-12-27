#pragma once

#include "BasePacket.hpp"
#include <memory>
#include <optional>

class EchoPacket : public BasePacket {
public:
    EchoPacket() : BasePacket(BasePacketType::ECHO_PACKET) {}

    std::string msg;

    bool try_decode(std::span<uint8_t> payload) {
        return decode(payload);
    }

    void encode(std::vector<uint8_t>& payload) {
        BasePacket::encode(payload);
        payload_push(payload, msg);

        BasePacket::payload_setSize(payload);
    }
protected:
    bool decode(std::span<uint8_t>& payload) {
        RT_POP(BasePacket::decode(payload));
        RT_POP(payload_pop(payload, msg));

        return true;
    }
private:
};

class RunPacket : public BasePacket {
public:
    RunPacket() : BasePacket(BasePacketType::RUN_PACKET) {}

    std::string cmd;
    std::vector<std::string> args;

    bool try_decode(std::span<uint8_t> payload) {
        return decode(payload);
    }

    std::string getFullCmd() {
        std::string v = cmd;
        for (const std::string& arg : args) {
            v += " " + arg;
        }
        return v;
    }

    void encode(std::vector<uint8_t>& payload) {
        BasePacket::encode(payload);
        payload_push(payload, cmd);
        payload_push(payload, args);

        BasePacket::payload_setSize(payload);
    }
protected:
    bool decode(std::span<uint8_t>& payload) {
        RT_POP(BasePacket::decode(payload));
        RT_POP(payload_pop(payload, cmd));
        RT_POP(payload_pop(payload, args));

        return true;
    }
private:
};

inline std::optional<std::unique_ptr<BasePacket>> decodePacket(BasePacketType type, std::span<uint8_t> buf) {
    switch (type) {
        case BasePacketType::GENERIC: {
            auto basePacket = std::make_unique<BasePacket>(type);
            if (!basePacket->try_decode(buf)) return std::nullopt;
            return basePacket;
        }
        case BasePacketType::ECHO_PACKET: {
            auto echo = std::make_unique<EchoPacket>();
            if (!echo->try_decode(buf)) return std::nullopt;
            return echo;
        }
        case BasePacketType::RUN_PACKET: {
            auto run = std::make_unique<RunPacket>();
            if (!run->try_decode(buf)) return std::nullopt;
            return run;
        }
        case BasePacketType::MAX_COUNT:
        break;
    }
    return std::nullopt;
}