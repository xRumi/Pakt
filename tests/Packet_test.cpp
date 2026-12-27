#include "Packet.hpp"
#include "gtest/gtest.h"

TEST(EchoPacketTest, EncodeDecode) {
    std::vector<uint8_t> payload;

    EchoPacket ec1;
    ec1.msg = "hello world";
    ec1.encode(payload);

    // Send the payload to the sever.
    // What server sees..
    EchoPacket ec2;

    // Decode the payload.
    EXPECT_TRUE(ec2.decodable(payload));
    EXPECT_TRUE(ec2.try_decode(payload));
    EXPECT_TRUE(ec2.valid());

    EXPECT_EQ(ec1.totalSize(), ec2.totalSize());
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
    RunPacket rp2;

    // Decode the payload.
    EXPECT_TRUE(rp2.decodable(payload));
    EXPECT_TRUE(rp2.try_decode(payload));
    EXPECT_TRUE(rp2.valid());

    EXPECT_EQ(rp1.totalSize(), rp2.totalSize());
    EXPECT_EQ(rp1.cmd, rp2.cmd);
    EXPECT_EQ(rp1.args.size(), rp2.args.size());

    for (int i = 0; i < rp1.args.size(); i++) {
        EXPECT_EQ(rp1.args[i], rp2.args[i]);
    }
}