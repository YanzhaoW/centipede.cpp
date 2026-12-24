#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace centipede::common
{
    constexpr auto LUA_PACKAGE_NAME = std::string_view{ "centipede" };
    constexpr auto DEFAULT_BUFFER_SIZE =
        std::size_t{ 10000 }; //!< Default maximum buffer size for binary readers/writers.

    constexpr auto EIGEN_APPROX_PRECISION =
        0.001; //!< Precision to compare whether two floating point values are equal. See Eigen::DenseBase::isApprox().
    constexpr auto significance_level_3_sigma = 0.0027;
    constexpr auto significance_level_5_sigma = 5.7e-7;
    constexpr auto default_chi2_factor = 50.;
    constexpr auto writer_default_buffer_size = 1UZ << 20UZ;           // 1 MiB buffer size
    constexpr auto writer_default_message_buffer_word_size = 8 * 1024; // 64 KiB buffer size
    constexpr auto default_arena_segment_size = 3 * 1UZ << 20UZ;       // 3 MiB buffer size
    constexpr auto initial_proto_reader_buffer_size = 8 * 1024;        //!<  64 KiB

    enum class IO : uint8_t
    {
        none,
        binary,
        json,
        proto,
    };

} // namespace centipede::common
