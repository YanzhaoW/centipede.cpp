#include "centipede/centipede.hpp"
#include "centipede/data/ValueError.hpp"
#include <format>
#include <gtest/gtest.h>
#include <utility>
#include <vector>

template <typename T>
using ValueError = centipede::ValueError<T>;

TEST(static_entrypoint, constructor) { [[maybe_unused]] const auto entry = centipede::EntryPoint<1, 1>{}; }

TEST(dynamic_entrypoint, constructor) { const auto entry = centipede::EntryPoint{}; }

TEST(static_entrypoint, setters)
{
    // NOLINTBEGIN (cppcoreguidelines-avoid-magic-numbers)
    auto entry = centipede::EntryPoint<2, 3>{};
    entry.set_locals(1., 3.).set_globals(std::pair{ 3, 1. }, std::pair{ 10, 2. }, std::pair{ 11, 3. });
    entry.set_locals(1., 3.F).set_globals(std::pair{ 3, 1.F }, std::pair{ 10, 2. }, std::pair{ 11, 3. });
    auto is_equal =
        entry.get_locals() == centipede::EntryPoint<2, 3>::LocalDerivs{ ValueError{ 1.F }, ValueError{ 3.F } };
    EXPECT_TRUE(is_equal);
    is_equal = entry.get_globals() == centipede::EntryPoint<2, 3>::GlobalDerivs{ std::pair{ 3, ValueError{ 1.F } },
                                                                                 std::pair{ 10, ValueError{ 2.F } },
                                                                                 std::pair{ 11, ValueError{ 3.F } } };
    // NOLINTEND (cppcoreguidelines-avoid-magic-numbers)
    EXPECT_TRUE(is_equal);
}

TEST(dynamic_entrypoint, setters)
{
    // NOLINTBEGIN (cppcoreguidelines-avoid-magic-numbers)
    auto entry = centipede::EntryPoint{};
    entry.reserve_globals(2);
    entry.reserve_locals(2);
    entry.add_global(0, 2., 1.);
    entry.add_global(1, 2., 1.);
    entry.add_local(1., 0.5);
    entry.add_local(2., 1.);
    entry.set_measurement(3.0, 1.0);

    const auto other_entry =
        centipede::EntryPoint{}
            .set_globals(std::pair{ 0, ValueError{ 2.F, 1.F } }, std::pair{ 1, ValueError{ 2.F, 1.F } })
            .set_locals(ValueError{ 1.F, 0.5F }, ValueError{ 2.F, 1.F })
            .set_measurement(ValueError{ 3.F, 1.F });
    const auto is_equal = entry == other_entry;
    // NOLINTEND (cppcoreguidelines-avoid-magic-numbers)
    EXPECT_TRUE(is_equal);
}

TEST(dynamic_entrypoint, add_value)
{
    auto entry = centipede::EntryPoint{}.set_locals(1.F).set_globals(std::pair{ 1U, 1.F }).set_measurement(1.);

    entry.reset();

    EXPECT_EQ(entry.get_globals().size(), 0);
    EXPECT_EQ(entry.get_locals().size(), 0);
    EXPECT_EQ(entry.get_measurement(), ValueError{ 0.F });
}

TEST(static_entrypoint, clear)
{
    auto entry = centipede::EntryPoint<1, 1>{}.set_locals(1.F).set_globals(std::pair{ 1U, 1.F }).set_measurement(1.);
    const auto old_entry = entry;

    entry.reset();

    const auto default_entry = decltype(entry){};
    EXPECT_EQ(entry, default_entry);
    EXPECT_NE(entry, old_entry);
}

TEST(dynamic_entrypoint, clear)
{
    auto entry = centipede::EntryPoint{}.set_locals(1.F).set_globals(std::pair{ 1U, 1.F }).set_measurement(1.);

    entry.reset();

    EXPECT_EQ(entry.get_globals().size(), 0);
    EXPECT_EQ(entry.get_locals().size(), 0);
    EXPECT_EQ(entry.get_measurement(), ValueError{ 0.F });
}

TEST(static_entrypoint, format)
{
    auto entry = centipede::EntryPoint<1, 1>{}.set_locals(1.F).set_globals(std::pair{ 1U, 1.F }).set_measurement(1.);

    auto format_str = std::format("{}", entry);
    EXPECT_STREQ(format_str.data(),
                 "local derivatives: [1 +/- 0], global derivatives: [{1: 1 +/- 0}], measurement: 1 +/- 0")
        << format_str;
}

TEST(dynamic_entrypoint, format)
{
    // NOLINTBEGIN (cppcoreguidelines-avoid-magic-numbers)
    auto entry = centipede::EntryPoint{}
                     .set_locals(1.23232F)
                     .set_globals(std::pair{ 1U, 3.87864F })
                     .set_measurement(ValueError{ 1.23456F, 0.2345234F });
    // NOLINTEND (cppcoreguidelines-avoid-magic-numbers)

    auto format_str = std::format("{:.2f}", entry);
    EXPECT_STREQ(
        format_str.data(),
        "local derivatives: [1.23 +/- 0.00], global derivatives: [{1: 3.88 +/- 0.00}], measurement: 1.23 +/- 0.23")
        << format_str;
}

// NOLINTBEGIN (cppcoreguidelines-avoid-magic-numbers)
TEST(dynamic_entrypoint, add_elements)
{
    auto entry = centipede::EntryPoint{};

    entry.reserve_locals(3).add_local(1.).add_local(2.F).add_local(3.);
    auto local_test = std::vector{ ValueError{ 1.F }, ValueError{ 2.F }, ValueError{ 3.F } };
    EXPECT_EQ(entry.get_locals(), local_test);
    entry.reserve_globals(4).add_global(0, 2.).add_global(2, 2.2).add_global(4, 1.9).add_global(8, 2.8);
    auto global_test = std::vector{
        std::pair{ 0U, ValueError{ 2.F } },
        std::pair{ 2U, ValueError{ 2.2F } },
        std::pair{ 4U, ValueError{ 1.9F } },
        std::pair{ 8U, ValueError{ 2.8F } },
    };
    EXPECT_EQ(entry.get_globals(), global_test);
}
// NOLINTEND (cppcoreguidelines-avoid-magic-numbers)
