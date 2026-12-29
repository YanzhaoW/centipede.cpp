#pragma once

#include <cstdint>
#include <format>
#include <string_view>

namespace centipede
{
    /**
     * @brief Enumerations for the centipede program
     */
    enum class Error : uint8_t
    {
        // TODO: duplication of comments
        invalid,                         //!< Error due to no evaluation!
        success,                         //!< No error. All good!
        any,                             //!< general error types with custom message
        api_incomp_n_locals,             //!< Incompatible number of local variables from the current entrypoint.
        major_version_mismatch,          //!< Major version is mismatched.
        invalid_proto_data,              //!< Invalid proto input data.
        writer_neg_or_zero_sigma,        //!< Zero or negative sigma occurs. See @ref writer::Binary.
        writer_buffer_overflow,          //!< Buffer size is too small for a new entry occurs. See @ref writer::Binary.
        writer_entrypoint_rejected,      //!< Entrypoint is rejected due to absence of non-zero derivs. See @ref
                                         //!< writer::Binary.
        writer_uninitialized,            //!< Write is not initialized.
        input_zero_error,                //!< Zero error value from the centipede input.
        analysis_local_fit_rank_deficit, //!< rank deficit occurs during the analysis.
        analysis_local_fit_low_stat,     //!< Sample size too small for the local fit.
        analysis_local_fit_rejected,     //!< Local fit result is rejected.
        analysis_rank_deficit,           //!< Rank deficit occurred during the analysis.
        analysis_zero_global_factor_mat, //!< Global factor matrix is zero.
        analysis_global_negative_definite, //!< Global factor matrix is not positive definite.
        analysis_global_idx_too_large,     //!< Global index value exceed the bound.
        analysis_factor_matrix_zero,       //!< Global factor matrix is zero matrix.
        analysis_empty_entry,              //!< Input entry is empty.
        analysis_rhs_vector_zero,          //!< Global right-hand-side vector is zero vector.
        reader_file_fail_to_open,          //!< Input file failed to be open.
        reader_file_fail_to_read,          //!< Input file failed to read
        reader_uninitialized,              //!< Reader is not initialized.
        reader_buffer_overflow, //!< Buffer size is too small for a new entry occurs. See @ref reader::Binary.
        cli_lua_read_error,     //!< Lua config file is ill formatted.
        cli_env_not_defined,    //!< Environment variable not defined.
    };

    auto convert_error_to_str(Error error) -> std::string_view;

} // namespace centipede

/**
 * @brief Formatter for @ref centipede::Error "Error"
 */
template <>
// NOLINTNEXTLINE (bugprone-std-namespace-modification)
struct std::formatter<centipede::Error>
{
    static constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    static constexpr auto format(centipede::Error error, std::format_context& ctx)
    {
        return std::format_to(ctx.out(), "{}", convert_error_to_str(error));
    }
};
