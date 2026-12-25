#include <iostream>
#include <sys/socket.h>
#include <cstring>
#include <netinet/ip.h>
#include <unistd.h>

void fatal(const std::string& str) {
    std::cout << str << "(): " << std::strerror(errno) << "\n";
    std::exit(-1);
}

int main() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        fatal("socket");
    }

    sockaddr_in client{};
    client.sin_family = AF_INET;
    client.sin_port = htons(1234);
    client.sin_addr.s_addr = htonl(0);

    if (connect(fd, (const struct sockaddr*)&client, sizeof(client)) < 0) {
        fatal("connect");
    }

    char wbuf[] = "ping";
    write(fd, wbuf, std::strlen(wbuf));

    char rbuf[64] = {};
    if (read(fd, rbuf, sizeof(rbuf) - 1)) {
        std::cout << rbuf << "\n";
    }

    close(fd);
}