#pragma once

#include <cstring>
#include <stdint.h>
#include <vector>
#include <string>
#include <span>

static uint32_t nextId() {
    static uint32_t id;
    return ++id;
}

#define RT_POP(x) if (!x) { return false; }
#define RT_NEQ(x, y) if (x != y) { return false; }

enum class BasePacketType : uint32_t {
    GENERIC,
    ECHO_PACKET,
    RUN_PACKET,
    MAX_COUNT
};

class BasePacket {
public:
    BasePacket(BasePacketType type) : type(type) {}
    virtual ~BasePacket() {};

    uint32_t magic{332211};
    uint32_t id{nextId()};
    uint32_t size{};
    BasePacketType type{};

    bool try_decode(std::span<uint8_t> payload) {
        if (decodable(payload)) return decode(payload);
        return false;
    }

    static bool decodable(std::span<uint8_t> payload) {
        return payload.size() >= baseSize_;
    }

    bool valid() {
        return _magic == magic &&
            type < BasePacketType::MAX_COUNT;
    }

    std::size_t baseSize() { return baseSize_; }
    std::size_t totalSize() { return baseSize_ + size; }

    void encode(std::vector<uint8_t>& payload) {
        encodeOffset = payload.size();

        payload_push(payload, magic);
        payload_push(payload, id);
        payload_push(payload, size);
        payload_push(payload, type);
    }

protected:
    // Push and pop generic types.
    template <typename T>
    void payload_push(std::vector<uint8_t>& payload, T&& v) {
        std::size_t offset = payload.size();
        payload.resize(offset + sizeof(v));
        memcpy(payload.data() + offset, &v, sizeof(v));
    }
    template<typename T>
    bool payload_pop(std::span<uint8_t>& payload, T& v) {
        if (payload.size() < sizeof(v)) return false;

        memcpy(&v, payload.data(), sizeof(v));
        payload = payload.subspan(sizeof(v));
        return true;
    }

    // String: [strLen, 4][str...]
    void payload_push(std::vector<uint8_t>& payload, std::string& str) {
        payload_push(payload, (uint32_t)str.size());

        std::size_t offset = payload.size();
        payload.resize(offset + str.size());
        memcpy(payload.data() + offset, str.data(), str.size());
    }
    bool payload_pop(std::span<uint8_t>& payload, std::string& str) {
        uint32_t strLen = 0;
        if (!payload_pop(payload, strLen)) return false;

        if (payload.size() < strLen) return false;
        str.assign((char*)payload.data(), strLen);

        payload = payload.subspan(strLen);
        return true;
    }

    // Array of strings: [size, 4][[strlen, 4][str...], ...]
    void payload_push(std::vector<uint8_t>& payload, std::vector<std::string>& strs) {
        payload_push(payload, (uint32_t)strs.size());

        for (std::string& str : strs) {
            payload_push(payload, str);
        }
    }
    bool payload_pop(std::span<uint8_t>& payload, std::vector<std::string>& strs) {
        uint32_t size = 0;
        if (!payload_pop(payload, size)) return false;

        strs.resize(size);
        for (std::string& str : strs) {
            if (!payload_pop(payload, str)) return false;
        }
        return true;
    }

    // Decode.
    bool decode(std::span<uint8_t>& payload) {
        RT_POP(payload_pop(payload, magic));
        RT_POP(payload_pop(payload, id));
        RT_POP(payload_pop(payload, size));
        RT_POP(payload_pop(payload, type));

        return true;
    }

    void payload_setSize(std::vector<uint8_t>& payload) {
        size = payload.size() - encodeOffset - sizeof(uint32_t) * 4;
        uint8_t* pSize = payload.data() + encodeOffset + sizeof(uint32_t) * 2;
        memcpy(pSize, &size, sizeof(size));
    }
private:
    const uint32_t _magic{332211};
    std::size_t encodeOffset{};
    static const std::size_t baseSize_{ sizeof(magic) + sizeof(id) + sizeof(size) + sizeof(type) };
};