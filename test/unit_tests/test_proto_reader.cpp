#include "centipede/data/ValueError.hpp"
#include "centipede/data/entrypoint.hpp"
#include "centipede/reader/proto.hpp"
#include "centipede/util/common_definitions.hpp"
#include "centipede/writer/proto.hpp"
#include "shared.hpp"
#include <gtest/gtest.h>
#include <ranges>
#include <utility>

namespace centipede::test
{

    TEST(proto, reader_constructor)
    {
        [[maybe_unused]] const auto reader = reader::Proto{ { .in_filename = "test.proto" } };
    }

    TEST(proto, reader_move_constructor)
    {
        auto reader = reader::Proto{ { .in_filename = "test.proto" } };
        const auto other_writer = std::move(reader);
        const auto filename = other_writer.get_config().in_filename;
        EXPECT_STREQ("test.proto", filename.data());
    }

    TEST(proto, reader_move_assign)
    {
        auto reader = reader::Proto{ { .in_filename = "test.proto" } };
        auto other = reader::Proto{ { .in_filename = "test.other.proto" } };
        other = std::move(reader);
        const auto filename = other.get_config().in_filename;
        EXPECT_STREQ("test.proto", filename.data());
    }

    TEST(proto, reader_init_fail)
    {
        auto reader = reader::Proto{ { .in_filename = "" } };
        const auto is_ok = reader.init();
        EXPECT_FALSE_RES(is_ok);
    }

    TEST(proto, reader_large_entry)
    {
        auto writer = writer::Proto{ { .out_filename = "test.large.proto" } };
        EXPECT_TRUE_RES(writer.init());

        auto entrypoint = EntryPoint{};

        entrypoint.set_measurement(ValueError{ 1.F, 1.F });

        const auto factor = 10UZ;
        entrypoint.set_locals(std::views::iota(0UZ, common::initial_proto_reader_buffer_size * factor) |
                              std::views::transform([](auto) -> auto { return ValueError{ 1.F, 1.F }; }));

        EXPECT_TRUE_RES(writer.add_entrypoint(entrypoint));
        EXPECT_TRUE_RES(writer.write_current_entry());

        EXPECT_TRUE_RES(writer.add_entrypoint(entrypoint));
        EXPECT_TRUE_RES(writer.write_current_entry());
        writer.close();

        auto reader = reader::Proto{ { .in_filename = "test.large.proto" } };
        EXPECT_TRUE_RES(reader.init());

        for (const auto& in_entry : reader)
        {
            for (const auto& in_entrypoint : in_entry)
            {
                EXPECT_TRUE(in_entrypoint == entrypoint);
            }
        }
    }
} // namespace centipede::test
