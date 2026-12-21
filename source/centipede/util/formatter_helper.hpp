#pragma once

#include <format>

namespace centipede::internal
{

    /**
     * @brief Helper function for passing the parser options for the floating-point values.
     */
    template <typename T, typename Formatter>
    struct FormatHelper
    {

        /**
         * @brief Constructor
         *
         * @param data value to be formatted
         * @param formatter Formatter object.
         */
        FormatHelper(const T& data, const Formatter& formatter)
            : data_ptr{ &data }
            , formatter_ptr{ &formatter }
        {
        }

        [[nodiscard]] auto get_formatter_ptr() const -> const auto* { return formatter_ptr; }
        [[nodiscard]] auto get_data_ptr() const -> const auto* { return data_ptr; }

      private:
        const T* data_ptr = nullptr;
        const Formatter* formatter_ptr = nullptr;
    };
} // namespace centipede::internal

/**
 * @brief Formatter for format helper
 */
template <typename T, typename Formatter>
// NOLINTNEXTLINE (bugprone-std-namespace-modification)
struct std::formatter<centipede::internal::FormatHelper<T, Formatter>>
{
    static constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    static auto format(centipede::internal::FormatHelper<T, Formatter> formatter, std::format_context& ctx)
    {
        return formatter.get_formatter_ptr()->format(*formatter.get_data_ptr(), ctx);
    }
};
