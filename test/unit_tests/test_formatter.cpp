#include "centipede/centipede.hpp"
#include "centipede/cli/cxxopts_formatter.hpp"
#include <Eigen/Core>
#include <format>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <magic_enum/magic_enum.hpp>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>
#include <sstream>

namespace centipede::testing
{

    TEST(format, error_code)
    {
        constexpr auto enums = magic_enum::enum_values<centipede::Error>();

        for (const auto entry : enums)
        {
            const auto error_str = std::format("{}", entry);
            EXPECT_FALSE(error_str.empty());
            if (entry != centipede::Error::invalid)
            {
                EXPECT_NE(error_str, "Error due to no evaluation!");
            }
        }
    }

    TEST(format, error_code_msg)
    {
        const auto error_code = ErrorCode{ centipede::Error::any, "Message for the test" };

        const auto msg = error_code.what();

        EXPECT_FALSE(msg.empty());
    }

    TEST(format, error_code_fmt)
    {
        const auto error_code = ErrorCode{ centipede::Error::any };

        const auto msg = std::format("{}", error_code);

        EXPECT_FALSE(msg.empty());
    }

    TEST(format, error_code_invalid)
    {
        auto err = centipede::Error::invalid;
        const auto error_str = std::format("{}", err);
        EXPECT_EQ(error_str, "invalid");
    }

    TEST(format, result_success)
    {
        auto result = Result<float>{};
        result.error_status = Error::success;
        const auto format_str = std::format("{}", result);
        EXPECT_FALSE(format_str.empty());
    }

    TEST(format, result_error)
    {
        auto result = Result<float>{};
        result.error_status = Error::analysis_local_fit_rank_deficit;
        const auto format_str = std::format("{}", result);
        EXPECT_THAT(format_str, ::testing::HasSubstr(std::format("{}", Error::analysis_local_fit_rank_deficit)));
    }

    TEST(format, eigen_matrices)
    {
        auto mat = Eigen::Matrix3d{}.eval();
        const auto format_str = std::format("{}", mat);
        EXPECT_FALSE(format_str.empty());
    }

    TEST(format, spdlog_stream)
    {
        auto log = spdlog::level::level_enum{};
        std::istringstream{ "err" } >> log;
        EXPECT_EQ(log, spdlog::level::err);

        auto isstream = std::istringstream{ "invalid" };
        isstream >> log;
        EXPECT_TRUE(isstream.fail());
    }

    TEST(format, cxxopt_io)
    {
        auto str = std::stringstream{ "invalid" };
        auto io_obj = common::IO::json;
        str >> io_obj;
        EXPECT_TRUE(str.fail());
    }
} // namespace centipede::testing
