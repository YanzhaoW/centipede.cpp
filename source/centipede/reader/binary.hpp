#pragma once

#include "centipede/data/entrypoint.hpp"
#include "centipede/reader/base.hpp"
#include "centipede/util/common_definitions.hpp"
#include "centipede/util/return_types.hpp"
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace centipede::reader
{
    /**
     * @class Binary
     * @brief Class for reading binary files entry-wise.
     *
     * Data is read from the binary file entry-wise. Each entry contains multiple
     * entrypoints of type #centipede::EntryPoint. Before reading,
     * @ref centipede::reader::Binary::init() "init()" must be called to open the file and
     * initialize the internal buffers.
     *
     * The reader can be used as an input range. Each iteration reads one entry
     * from the file and returns an `EntrySpan` referencing the current entry stored
     * in the internal buffers.
     *
     * Iteration stops automatically once end-of-file is reached or a read/parsing
     * error occurs. The final reader state can be queried afterwards via
     * @ref centipede::reader::Binary::get_status "get_status()".
     *
     * Note that manual reading via
     * @ref centipede::reader::Binary::read_one_entry() "read_one_entry()" and
     * @ref centipede::reader::Binary::get_current_entry() "get_current_entry()" is also supported.
     *
     * Configuration of the class is done via Binary::Config.
     *
     * #### Example usage
     *
     * ```cpp
     * auto reader = centipede::reader::Binary{
     *     centipede::reader::Binary::Config{ .in_filename = "output.bin" }
     * };
     *
     * auto init_err = reader.init();
     * if (not init_err.has_value())
     * {
     *     std::println(stderr, "Error: {}", init_err.error());
     *     return EXIT_FAILURE;
     * }
     *
     * for (const auto& entry : reader)
     * {
     *     for (const auto& entrypoint : entry)
     *     {
     *         // handle entrypoint
     *     }
     * }
     *
     * if (not reader.is_ok())
     * {
     *     std::println(stderr, "Error: {}", reader.get_status());
     * }
     *
     * std::println("N Entries: {}", reader.get_n_entries());
     * ```
     */
    class Binary : public Base
    {
      public:
        /**
         * @class Config
         * @brief Class for configuring the binary writer class (#Binary)
         *
         * #### Example usage
         *
         * ```cpp
         * auto reader =
         *     Binary{ Binary::Config{ .in_filename = "output.bin", .max_bufferpoint_size = 1000 } };
         * ```
         *
         */
        struct Config
        {
            std::string in_filename;                                     //!< Input binary filename.
            uint32_t max_bufferpoint_size = common::DEFAULT_BUFFER_SIZE; //!< maximum bufferpoint for an entry.
        };
        using RawBufferType = std::pair<std::vector<uint32_t>, std::vector<float>>; //!< Type of #raw_entry_buffer_
        using BufferType = std::vector<EntryPoint<>>;                               //!< Type of #entry_buffer_

        /**
         * @brief Constructor takes an argument for  the configuration.
         *
         * The config argument will be moved (`std::move`) to its member variable `config_`
         * @param config Configuration struct.
         * @see Config
         */
        constexpr explicit Binary(Config config)
            : Base{ config.in_filename }
            , config_{ std::move(config) }
        {
        }

        /**
         * @brief Initialization.
         *
         * The initialization function must be called before calling the #read_one_entry() method. When calling this
         * function, #raw_entry_buffer_ and #entry_buffer_ get resized and a file is opened with the specified name in
         * #Config.
         * @return Returns ErrorCode::reader_file_fail_to_open if the file cannot be opened with the name specified by
         * Config::in_filename.
         * @see Config
         */
        [[nodiscard]] auto init_imp() -> VoidError;

        /**
         * @brief Reads one entry from file into the internal buffers.
         *
         * Reading an entry follows this crude sequence:
         * 1. if #init() is not called once after instantiating, returns an error
         * 2. Reads one entry to #raw_entry_buffer_, returns if read operation fails.
         * 3. Parses entry and stores individual entrypoints in #entry_buffer_, returns if file format is corrupted.
         * 4. Increases #n_entries_ for one entry is read and sets #size_ corresponding to the number of 32 Bit values
         *     (global and local derivs, sigmas and measurements) contained in current entry.
         * 5. returns #size_
         *
         * @return
         * - ErrorCode::reader_uninitialized if #init() is not called before reading
         * - ErrorCode::reader_buffer_overflow if buffer size is too small.
         * - ErrorCode::reader_file_fail_to_read if the file stream is broken or file format is corrupted.
         * - #size_ on success
         */
        [[maybe_unused]] auto read_one_entry() -> ResultError<std::size_t>;

        /**
         * @brief Getter of #entry_buffer_.
         *
         * @return Returns a std::span of #entry_buffer_
         */
        [[nodiscard]] auto get_current_entry() const -> auto { return std::span{ entry_buffer_.begin(), size_ }; }

        /**
         * @brief Getter of the configuration.
         *
         * @return Returns a const reference to the member variable #config_.
         */
        [[nodiscard]] constexpr auto get_config() const -> const Config& { return config_; }

        /**
         * @brief Checks if last read operation reached end of file.
         * @return Returns true if end of file is reached.
         */
        [[nodiscard]] auto is_end_of_file() -> bool
        {
            auto& input_file = get_file_handle();
            return input_file.peek() == std::char_traits<char>::eof();
        }

        /**
         * @brief Getter of raw_entry_buffer
         */
        [[nodiscard]] auto get_buffer() const -> const auto& { return raw_entry_buffer_; }

        using EntrySpan = std::span<const BufferType::value_type>;

      private:
        BufferType entry_buffer_;        //!< A vector containing all entrypoints of the current entry.
        RawBufferType raw_entry_buffer_; //!< A buffer to store raw data coming from file stream.
        Config config_;                  //!< Member variable for the configuration.
        std::size_t size_{};             //!< Number of Entrypoints in the current entry

        void reset();
        auto read_entry_to_buffer(uint32_t read_size) -> ResultError<std::size_t>;
    };
} // namespace centipede::reader
