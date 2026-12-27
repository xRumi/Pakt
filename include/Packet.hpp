#pragma once

#include "Frame.hpp"
#include <memory>
#include <optional>

class EchoPacket : public Frame {
public:
    EchoPacket() : Frame(FrameType::ECHO_PACKET) {}

    std::string msg;

    bool try_decode(std::span<uint8_t> payload) {
        return decode(payload);
    }

    void encode(std::vector<uint8_t>& payload) {
        Frame::encode(payload);
        payload_push(payload, msg);

        Frame::payload_setSize(payload);
    }
protected:
    bool decode(std::span<uint8_t>& payload) {
        RT_POP(Frame::decode(payload));
        RT_POP(payload_pop(payload, msg));

        return true;
    }
private:
};

class RunPacket : public Frame {
public:
    RunPacket() : Frame(FrameType::RUN_PACKET) {}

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
        Frame::encode(payload);
        payload_push(payload, cmd);
        payload_push(payload, args);

        Frame::payload_setSize(payload);
    }
protected:
    bool decode(std::span<uint8_t>& payload) {
        RT_POP(Frame::decode(payload));
        RT_POP(payload_pop(payload, cmd));
        RT_POP(payload_pop(payload, args));

        return true;
    }
private:
};

inline std::optional<std::unique_ptr<Frame>> createBasePacket(Frame frame, std::span<uint8_t> buf) {
    switch (frame.type) {
        case FrameType::GENERIC: {
            auto gen = std::make_unique<Frame>(frame);
            return gen;
        }
        case FrameType::ECHO_PACKET: {
            auto echo = std::make_unique<EchoPacket>();
            if (!echo->try_decode(buf)) return std::nullopt;
            return echo;
        }
        case FrameType::RUN_PACKET: {
            auto run = std::make_unique<RunPacket>();
            if (!run->try_decode(buf)) return std::nullopt;
            return run;
        }
        case FrameType::MAX_COUNT:
        break;
    }
    return std::nullopt;
}