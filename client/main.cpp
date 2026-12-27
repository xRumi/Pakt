#include <iostream>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <unistd.h>
#include "Packet.hpp"

void fatal(const std::string& str) {
    std::cout << str << "\n";
    std::exit(-1);
}

void sendRequest(int fd);
void readRequest(int fd);

int main() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        fatal("socket");
    }

    sockaddr_in client{};
    client.sin_family = AF_INET;
    client.sin_port = htons(1234);
    client.sin_addr.s_addr = htonl(0);

    if (connect(fd, (const struct sockaddr*)&client, sizeof(client)) != 0) {
        fatal("connect");
    }

    sendRequest(fd);
    readRequest(fd);

    close(fd);
}

void sendRequest(int fd) {
    std::vector<uint8_t> payload;

    EchoPacket ep;
    ep.msg = "Hello world!";
    ep.encode(payload);

    ssize_t wOffset = 0;
    while (wOffset != payload.size()) {
        ssize_t wv = write(fd, payload.data() + wOffset, payload.size() - wOffset);
        if (wv <= 0) {
            if (wv == 0) fatal("write");
            continue;
        }
        wOffset += wv;
    }
}

void readRequest(int fd) {
    std::vector<uint8_t> buf;
    Frame frame{FrameType::GENERIC};

    uint8_t rbuf[64 * 1024];
    while (!frame.decodable(buf)) {
        ssize_t rv = read(fd, &rbuf, sizeof(rbuf));
        if (rv <= 0) {
            if (rv == 0) fatal("read");
            continue;
        }
        buf.insert(buf.begin(), rbuf, rbuf + rv);
    }

    if (!frame.try_decode(buf)) {
        fatal("decode");
    }

    auto packet = createBasePacket(frame, buf);
    if (!packet.has_value()) fatal("createBasePacket");

    if (EchoPacket* echo = dynamic_cast<EchoPacket*>(packet->get())) {
        std::cout << "res = " << echo->msg << "\n";
        return;
    }

    fatal("invalidPacket");
}