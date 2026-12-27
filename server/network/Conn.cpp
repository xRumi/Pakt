#include "Conn.hpp"
#include <unistd.h>

Conn::Conn(int fd) : fd_(fd) {}

Conn::~Conn() {
    if (fd_ < 0) return;
    close(fd_);
}

int Conn::fd() const noexcept {
    return fd_;
}

void Conn::fd(int fd) {
    if (fd_ != -1) return;
    fd_ = fd;
}
void Conn::clearOutgoing() {
    outgoing.clear();
    outgoingOffset = 0;
}