#pragma once

#include "centipede/util/common_definitions.hpp"
#include <cstddef>
#include <format>
#include <set>
#include <unordered_map>

namespace centipede
{
    /**
     * @class Opt
     * @brief Compile-time configuration for the @ref centipede::API "API" class
     */
    struct Opt
    {
        /**
         * @brief Enumerations for different fitting methods.
         */
        enum class Method : uint8_t
        {
            lms,          //!< Least mean square
            odr,          //!< ODR without implicit equation
            implicit,     //!< Implicit equation with the least mean square
            implicit_odr, //!< Implicit equation with the ODR
            mock,         //!< Used for testing
        };

        Method method = Method::lms;   //!< Method used in the engine
        bool has_multi_slaves = false; //!< Use taskflow or not.
    };

    /**
     * @class Config
     * @brief Runtime configuration for the @ref centipede::API "API" class
     */
    template <typename DataType>
    struct Config
    {
        DataType chi2_factor = common::default_chi2_factor; //!< Down scaling of the chi2 value filter.
        std::size_t n_globals = 0;                          //!< Number of global parameters.
        // NOLINTBEGIN (readability-redundant-member-init)
        std::set<std::size_t> fixed_parameter_ids = {};                 //!< IDs of the fixed global parameters.
        std::unordered_map<std::size_t, DataType> global_init_values{}; //!< Init values of global parameters.
        // NOLINTEND (readability-redundant-member-init)
        DataType alpha = static_cast<DataType>(
            common::significance_level_3_sigma); //!< Significance level to reject the current entry data.
    };

} // namespace centipede

/**
 * @brief Custom formatter for centipede::Config
 */
template <typename T>
// NOLINTNEXTLINE (bugprone-std-namespace-modification)
struct std::formatter<centipede::Config<T>>
{
    static constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }
    static constexpr auto format(const centipede::Config<T>& config, std::format_context& ctx)
    {
        return std::format_to(ctx.out(),
                              "chi2 factor: {}\n"
                              "n_globals: {}\n"
                              "fixed parameter ID list: {}\n"
                              "alpha: {}",
                              config.chi2_factor,
                              config.n_globals,
                              config.fixed_parameter_ids,
                              config.alpha);
    }
};
