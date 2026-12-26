#pragma once
#include <gtest/gtest.h>

/**
 * @namespace centipede::test
 * @brief Test components of centipede library.
 *
 */

namespace centipede::test
{
    void EXPECT_TRUE_RES(const auto& result)
    {
        EXPECT_TRUE(result.has_value()) << std::format("Error: {}", result.error());
    }

    void ASSERT_TRUE_RES(const auto& result)
    {
        ASSERT_TRUE(result.has_value()) << std::format("Error: {}", result.error());
    }

    void EXPECT_FALSE_RES(const auto& result)
    {
        EXPECT_FALSE(result.has_value()) << std::format("Error: {}", result.error());
    }

    void ASSERT_FALSE_RES(const auto& result)
    {
        ASSERT_FALSE(result.has_value()) << std::format("Error: {}", result.error());
    }
} // namespace centipede::test
