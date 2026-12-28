#include "ChainBuffer.hpp"
#include "gtest/gtest.h"

TEST(ChainBuffer, ReadWrite) {
    ChainBuffer cb;

    char wbuf[] = "hello world!";
    cb.write_back(wbuf, sizeof(wbuf));

    std::size_t size = cb.size();
    EXPECT_EQ(sizeof(wbuf), size);

    char pbuf[1024];
    cb.peek_front(pbuf, cb.size());
    EXPECT_EQ(size, cb.size());
    EXPECT_TRUE(std::strcmp(pbuf, wbuf) == 0);

    char rbuf[1024];
    cb.read_front(rbuf, size);

    EXPECT_EQ(cb.size(), 0);
    EXPECT_TRUE(std::strcmp(rbuf, wbuf) == 0);
}