#pragma once

#include "centipede/util/errors.hpp"
#include <expected>
#include <format>
#include <string>
#include <string_view>
#include <utility>

namespace centipede
{
    /**
     * @brief Error code class for error identification
     */
    class ErrorCode
    {
      public:
        /**
         * @brief Constructor with error type and custom message
         * @param error Error type enum
         * @param msg Error message
         */
        constexpr ErrorCode(Error error, std::string_view msg)
            : error_{ error }
            , message_{ msg }
        {
        }

        /**
         * @brief Constructor only with error type
         * @param error Error type enum
         */
        constexpr explicit ErrorCode(Error error)
            : ErrorCode{ error, "" }
        {
        }

        /**
         * @brief Default constructor
         */
        constexpr ErrorCode()
            : ErrorCode{ Error::success }
        {
        }

        auto operator=(Error error) -> ErrorCode&
        {
            error_ = error;
            return *this;
        }

        /**
         * @brief Return the stored error message
         *
         * If the error code is set without error message, the empty string would be returned.
         */
        [[nodiscard]] constexpr auto message() const -> const std::string& { return message_; };

        /**
         * @brief Return a message containing both the error type and error message
         *
         * If the error code is set without error message, the error message would be the format string of the error
         * type enum.
         *
         * @see @ref std::formatter<centipede::Error>
         */
        [[nodiscard]] constexpr auto what() const -> std::string
        {
            if (message_.empty())
            {
                return std::format("Error {:?}.", convert_error_to_str(error_));
            }
            return std::format("Error {:?}. {}", convert_error_to_str(error_), message_);
        };

        /**
         * @brief Return the error type enum stored in this error code
         */
        [[nodiscard]] constexpr auto error() const -> Error { return error_; }

        /**
         * @brief Implicit conversion to boolean
         */
        constexpr explicit operator bool() const { return error_ == Error::success; }

        /**
         * @brief Unitary comparison with a error type enum
         *
         * Equal when the stored error types are equal.
         */
        constexpr auto operator==(const Error& other) const -> bool { return error_ == other; };

        /**
         * @brief Binary comparison with a error type enum
         *
         * Equal when the stored error types are equal.
         */
        friend constexpr auto operator==(const Error& left, const ErrorCode& right) -> bool { return right == left; };

        /**
         * @brief Comparison with other error code.
         *
         * Equal when the stored error types are equal.
         */
        constexpr auto operator==(const ErrorCode& other) const -> bool { return error_ == other.error_; };

      private:
        Error error_ = Error::success;
        std::string message_;
    };

    /**
     * @brief Create an unexpected error with an @ref centipede::Error "Error" value and a message.
     *
     * @param error @ref centipede::Error "Error" enum value.
     * @param msg Message.
     * @return A centipede::ErrorCode object
     */
    inline auto make_error(Error error, std::string_view msg = "")
    {
        return std::unexpected{ ErrorCode{ error, msg } };
    }

    /**
     * @brief Create an unexpected error with a message.
     *
     * The @ref centipede::Error "Error" value is centipede::Error::any.
     * @param msg Message.
     * @return A centipede::ErrorCode object
     */
    inline auto make_error(std::string_view msg) { return make_error(Error::any, msg); }

    /**
     * @brief Create an unexpected error with an `std::expected` object and a message.
     *
     * @param res The result return value.
     * @param msg Message.
     * @return A centipede::ErrorCode object
     */
    template <typename T>
    auto make_error(const std::expected<T, ErrorCode>& res, std::string_view msg = "")
    {
        if (msg.empty())
        {
            return make_error(res.error().error(), res.error().message());
        }
        return make_error(res.error().error(), msg);
    }

    /**
     * @brief Create an unexpected error with a format message.
     *
     * @param fmt Formatter.
     * @param args Arguments in the formatter.
     * @return A centipede::ErrorCode object
     */
    template <class... Args>
    inline auto make_error(std::format_string<Args...> fmt, Args&&... args)
    {
        return make_error(std::format(fmt, std::forward<Args>(args)...));
    }

    /**
     * @brief Create an unexpected error with an @ref centipede::Error "Error" and a format message.
     *
     * @param error @ref centipede::Error "Error" enum value.
     * @param fmt Formatter.
     * @param args Arguments in the formatter.
     * @return A centipede::ErrorCode object
     */
    template <class... Args>
    inline auto make_error(Error error, std::format_string<Args...> fmt, Args&&... args)
    {
        return make_error(error, std::format(fmt, std::forward<Args>(args)...));
    }
} // namespace centipede

/**
 * @brief Formatter for @ref centipede::ErrorCode "ErrorCode"
 */
template <>
// NOLINTNEXTLINE (bugprone-std-namespace-modification)
struct std::formatter<centipede::ErrorCode>
{
    static constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    static constexpr auto format(const centipede::ErrorCode& error_code, std::format_context& ctx)
    {
        return std::format_to(ctx.out(), "{}", error_code.what());
    }
};
