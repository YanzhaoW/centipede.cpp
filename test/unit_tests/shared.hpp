#pragma once
#include <gtest/gtest.h>
#include <source_location>

/**
 * @namespace centipede::test
 * @brief Test components of centipede library.
 *
 */

namespace centipede::test
{
    inline void EXPECT_TRUE_RES(const auto& result, std::source_location loc = std::source_location::current())
    {
        if (not result.has_value())
        {
            ADD_FAILURE_AT(loc.file_name(), loc.line())
                << std::format("Expected true value but got false value.\n{}", result.error());
        }
    }

    inline void ASSERT_TRUE_RES(const auto& result, std::source_location loc = std::source_location::current())
    {
        if (not result.has_value())
        {
            FAIL_AT(loc.file_name(), loc.line())
                << std::format("Expected true value but got false value.\n{}", result.error());
        }
    }

    inline void EXPECT_FALSE_RES(const auto& result, std::source_location loc = std::source_location::current())
    {
        if (result.has_value())
        {
            ADD_FAILURE_AT(loc.file_name(), loc.line())
                << std::format("Expected false value but got true value.\n{}", result.error());
        }
    }

    inline void ASSERT_FALSE_RES(const auto& result, std::source_location loc = std::source_location::current())
    {
        if (result.has_value())
        {
            FAIL_AT(loc.file_name(), loc.line())
                << std::format("Expected false value but got true value.\n{}", result.error());
        }
    }
} // namespace centipede::test
