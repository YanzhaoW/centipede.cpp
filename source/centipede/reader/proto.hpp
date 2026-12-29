#pragma once

#include "centipede/data/entrypoint.hpp"
#include "centipede/reader/base.hpp"
#include "centipede/util/return_types.hpp"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace centipede::internal
{
    class ProtoMessageReader;
}

namespace centipede::reader
{
    /**
     * @brief Reader for the proto binary file using capnproto
     */
    class Proto : public Base
    {
      public:
        /**
         * @brief Runtime configuration for the proto reader class.
         *
         */
        struct Config
        {
            std::string in_filename; //!< Filename of the input data file.
        };

        /**
         * @brief Constructor
         */
        explicit Proto(Config config);

        /**
         * @brief Deleted copy constructor
         */
        Proto(const Proto&) = delete;

        /**
         * @brief Deleted copy assignment
         */
        auto operator=(const Proto&) -> Proto& = delete;

        /**
         * @brief Default move constructor
         */
        Proto(Proto&&) noexcept;

        /**
         * @brief Default move assignment
         */
        auto operator=(Proto&&) noexcept -> Proto&;

        /**
         * @brief Default destructor
         */
        ~Proto();

        /**
         * @brief Initialize the current object.
         *
         * Opening the input file handler.
         */
        [[nodiscard]] auto init_imp() -> VoidError;

        /**
         * @brief Read the next entry
         *
         * If the true value is equal zero, the file reaches its end.
         * @return An error value or the number of entrypoints being read.
         */
        [[nodiscard]] auto read_one_entry() -> ResultError<std::size_t>;

        /**
         * @brief Get a span of the entrypoints from the current entry.
         *
         * @return A span of entrypoints
         */
        [[nodiscard]] auto get_current_entry() const -> std::span<const EntryPoint<>>
        {
            return std::span{ entrypoints_.data(), current_n_points_ };
        }

        [[nodiscard]] auto is_end_of_file() const -> bool;

        [[nodiscard]] auto get_config() const -> const auto& { return config_; }

        [[nodiscard]] auto get_fixed_global_ids() const -> const auto& { return fixed_global_ids_; }

        [[nodiscard]] auto get_num_of_globals() const -> const auto& { return num_of_globals_; }

        [[nodiscard]] auto get_input_data_version_str() const -> const auto& { return input_data_version_str_; }

      private:
        using DataType = float;
        Config config_;
        std::uint64_t num_of_globals_ = 0;            //!< The number of global parameters.
        std::vector<std::uint64_t> fixed_global_ids_; //!< The global fixed parameter IDs.
        std::unique_ptr<internal::ProtoMessageReader> message_reader_;
        std::string input_data_version_str_;
        std::vector<EntryPoint<>> entrypoints_;
        std::size_t current_n_points_ = 0;

        [[nodiscard]] auto read_meta_info() -> VoidError;
    };

} // namespace centipede::reader
