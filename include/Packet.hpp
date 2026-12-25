#include "Frame.hpp"

class EchoPacket : Frame {
public:
    EchoPacket() : Frame(FrameType::ECHO_PACKET) {}

    std::string msg;

    void encode(std::vector<uint8_t>& payload) {
        Frame::encode(payload);
        payload_push(payload, msg);

        Frame::payload_setSize(payload);
    }
    bool decode(std::span<uint8_t>& payload) {
        RT_POP(Frame::decode(payload));
        RT_POP(payload_pop(payload, msg));

        return true;
    }
    std::size_t size() const { return Frame::size; }
private:
};

class RunPacket : Frame {
public:
    RunPacket() : Frame(FrameType::RUN_PACKET) {}

    std::string cmd;
    std::vector<std::string> args;

    void encode(std::vector<uint8_t>& payload) {
        Frame::encode(payload);
        payload_push(payload, cmd);
        payload_push(payload, args);

        Frame::payload_setSize(payload);
    }
    bool decode(std::span<uint8_t>& payload) {
        RT_POP(Frame::decode(payload));
        RT_POP(payload_pop(payload, cmd));
        RT_POP(payload_pop(payload, args));

        return true;
    }

    std::size_t size() const { return Frame::size; }
private:
};