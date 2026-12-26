#include "Conn.hpp"
#include <unistd.h>

Conn::Conn(int fd) : fd_(fd) {}

Conn::~Conn() {
    if (fd_ < 0) return;
    close(fd_);
}

int Conn::fd() const noexcept { return fd_; }