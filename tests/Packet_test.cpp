#include "Packet.hpp"
#include "gtest/gtest.h"

TEST(EchoPacketTest, EncodeDecode) {
    std::vector<uint8_t> payload;

    EchoPacket ec1;
    ec1.msg = "hello world";
    ec1.encode(payload);

    // Send the payload to the sever.
    // What server sees..
    std::span<uint8_t> ps(payload);
    EchoPacket ec2;

    // Decode the payload.
    EXPECT_TRUE(ec2.decode(ps));
    EXPECT_EQ(ec1.size(), ec2.size());
    EXPECT_EQ(ec1.msg, ec2.msg);
}

TEST(RunTest, EncodeDecode) {
    std::vector<uint8_t> payload;

    RunPacket rp1;
    rp1.cmd = "sudo";
    rp1.args = {"-rf", "/"};
    rp1.encode(payload);

    // Send the payload to the server.
    // What server sees..
    std::span<uint8_t> ps(payload);
    RunPacket rp2;

    // Decode the payload.
    EXPECT_TRUE(rp2.decode(ps));

    EXPECT_EQ(rp1.size(), rp2.size());
    EXPECT_EQ(rp1.cmd, rp2.cmd);
    EXPECT_EQ(rp1.args.size(), rp2.args.size());

    for (int i = 0; i < rp1.args.size(); i++) {
        EXPECT_EQ(rp1.args[i], rp2.args[i]);
    }
}