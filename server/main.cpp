#include "network/TCPServer.hpp"

int main() {
    TCPServer server;
    server.port = 1234;

    server.start();
    return 0;
}