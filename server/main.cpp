#include <iostream>
#include <cstring>
#include <cerrno>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

static void do_something(int connfd) {
    char rbuf[64] = {};
    if (read(connfd, rbuf, sizeof(rbuf) - 1)) {
        std::cout << rbuf << "\n";
    }

    char wbuf[] = "pong";
    write(connfd, wbuf, std::strlen(wbuf));
}

void fatal(const std::string& str) {
    std::cout << str << "(): " << std::strerror(errno) << "\n";
    std::exit(-1);
}

int main() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        fatal("socket");
    }

    int val = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1234); // port
    addr.sin_addr.s_addr = htonl(0); // wildcard ip: 0.0.0.0

    if (bind(fd, (const struct sockaddr*)&addr, sizeof(addr)) < 0) {
        fatal("bind");
    }

    if (listen(fd, SOMAXCONN) < 0) fatal("listen");

    std::cout << "Listening for connection..\n";

    while (true) {
        sockaddr_in client_addr{};
        socklen_t addrlen = sizeof(client_addr);

        int connfd = accept(fd, (sockaddr*)&client_addr, &addrlen);
        if (connfd < 0) {
            continue;
        }

        // Client connected.
        std::cout << "client(" << ntohs(client_addr.sin_port) << ") connected\n";
        do_something(connfd);

        close(connfd);
    }

    close(fd);
}