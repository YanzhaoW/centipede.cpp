#pragma once

/**
 * @brief Types for returns
 */

#include "centipede/util/error_code.hpp"
#include <expected>
#include <format>
#include <string>

namespace centipede
{
    /**
     * @brief Template alias for expected return values.
     */
    template <typename T = void>
    using ResultError = std::expected<T, ErrorCode>;

    /**
     * @brief Template alias for an expected void result or an enum class error.
     */
    using VoidError = std::expected<void, ErrorCode>;

    using VoidErrorMsg = std::expected<void, std::string>;

    template <class... Args>
    auto error_message(std::format_string<Args...> fmt, Args&&... args)
    {
        return std::unexpected{ std::format(fmt, std::forward<Args>(args)...) };
    }
} // namespace centipede
