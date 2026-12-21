#include "centipede/centipede.hpp"
#include "shared.hpp"
#include <gtest/gtest.h>
#include <vector>

namespace centipede::test
{
    TEST(api, constructor) { const auto api = centipede::create({ .n_globals = DEFAULT_MAX_GLOBAL_ID }); }

    TEST(api, constructor_float_eigen)
    {
        const auto api = centipede::create<float>({ .n_globals = DEFAULT_MAX_GLOBAL_ID });
        ASSERT_TRUE(api);
    }

    TEST(api, constructor_double_eigen)
    {
        const auto api = centipede::create<float>({ .n_globals = DEFAULT_MAX_GLOBAL_ID });
        ASSERT_TRUE(api);
    }

    // NOLINTBEGIN(readability-function-cognitive-complexity)
    TEST(api, add_entrypoint)
    {
        auto api = centipede::create({ .n_globals = DEFAULT_MAX_GLOBAL_ID });
        ASSERT_TRUE(api);
        constexpr auto n_points = 100;
        const auto entrypoints = generate_random_entry_points(n_points);
        EXPECT_EQ(n_points, entrypoints.size());

        for (const auto& entry_point : entrypoints)
        {
            const auto err = api->add_entrypoint(entry_point);
            EXPECT_TRUE(err.has_value());
        }
        const auto& state = api->get_current_state();
        const auto& current_entry = state.entry;
        EXPECT_EQ(current_entry.n_locals, DEFAULT_N_LOCALS);
        EXPECT_EQ(current_entry.local_derivs.size(), DEFAULT_N_LOCALS * n_points);
        EXPECT_EQ(current_entry.global_derivs.size(), DEFAULT_N_GLOBALS * n_points);
        EXPECT_EQ(current_entry.measurements.size(), n_points);
    }
    // NOLINTEND(readability-function-cognitive-complexity)

    TEST(api, empty_entry)
    {
        auto api = centipede::create<float>({ .n_globals = DEFAULT_MAX_GLOBAL_ID });

        ASSERT_TRUE(api);
        auto res = api->analyze_current_entry();
        EXPECT_FALSE(res);
        EXPECT_EQ(res.error(), Error::analysis_empty_entry);
    }

    TEST(api, local_derivs_incomp_numbers)
    {
        auto api = centipede::create<float>({ .n_globals = DEFAULT_MAX_GLOBAL_ID });

        ASSERT_TRUE(api);
        constexpr auto n_points = 10;
        const auto entrypoints = generate_random_entry_points(n_points);
        for (const auto& entry_point : entrypoints)
        {
            const auto err = api->add_entrypoint(entry_point);
            EXPECT_TRUE(err.has_value());
        }
        const auto new_entrypoints = generate_random_entry_points(1, 1, 1);
        for (const auto& entry_point : new_entrypoints)
        {
            auto err = api->add_entrypoint(entry_point);
            ASSERT_FALSE(err.has_value());
            EXPECT_EQ(err.error(), centipede::Error::api_incomp_n_locals);
        }
    }

    TEST(api, n_globals_too_small)
    {
        const auto api = centipede::create<float>({ .n_globals = 3, .fixed_parameter_ids = { 1, 2, 3 } });

        ASSERT_FALSE(api);
    }
} // namespace centipede::test
