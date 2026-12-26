#pragma once

#include "centipede/data/entrypoint.hpp"
#include "centipede/reader/base.hpp"
#include "centipede/util/return_types.hpp"
#include <cstddef>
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
    class Proto : public Base
    {
      public:
        struct Config
        {
            std::string in_filename;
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
        Proto(Proto&&);

        /**
         * @brief Default move assignment
         */
        auto operator=(Proto&&) -> Proto&;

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
         * @param name description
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

      private:
        using DataType = float;
        Config config_;
        std::unique_ptr<internal::ProtoMessageReader> message_reader_;
        std::vector<EntryPoint<>> entrypoints_;
        std::size_t current_n_points_ = 0;
    };

} // namespace centipede::reader
