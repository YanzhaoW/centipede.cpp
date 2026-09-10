#include "centipede/centipede.hpp"
#include <gtest/gtest.h>

TEST(proto_writer, constructor)
{
    auto proto_writer = centipede::writer::Capnproto{ { .out_filename = "test.proto" } };
    const auto is_ok = proto_writer.init();
    EXPECT_TRUE(is_ok);
}

TEST(proto_writer, wrong_file)
{
    auto proto_writer = centipede::writer::Capnproto{ { .out_filename = "test/test.proto" } };
    const auto is_ok = proto_writer.init();
    EXPECT_FALSE(is_ok);
}
