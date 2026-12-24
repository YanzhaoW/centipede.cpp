#include "centipede/writer/proto.hpp"
#include "shared.hpp"
#include <gtest/gtest.h>
#include <utility>

namespace centipede::test
{

    TEST(proto, writer_constructor)
    {
        [[maybe_unused]] const auto writer = writer::Proto{ { .out_filename = "test.proto" } };
    }

    TEST(proto, writer_move_assign)
    {
        auto writer = writer::Proto{ { .out_filename = "test.proto" } };
        auto other = writer::Proto{ { .out_filename = "test.other.proto" } };
        other = std::move(writer);
        const auto filename = other.get_config().out_filename;
        EXPECT_STREQ("test.proto", filename.data());
    }

    TEST(proto, writer_move_constructor)
    {
        auto writer = writer::Proto{ { .out_filename = "test.proto" } };
        const auto other_writer = std::move(writer);
        const auto filename = other_writer.get_config().out_filename;
        EXPECT_STREQ("test.proto", filename.data());
    }

    TEST(proto, writer_init_fail)
    {
        auto writer = writer::Proto{ { .out_filename = "" } };
        const auto is_ok = writer.init();
        EXPECT_FALSE_RES(is_ok);
    }
} // namespace centipede::test
