#pragma once

#include "centipede/data/cluster.hpp"
#include "centipede/data/entrypoint.hpp"
#include "centipede/util/common_definitions.hpp"
#include "centipede/util/return_types.hpp"
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

namespace centipede::internal
{
    class ProtoMessageWriter;
}

namespace centipede::writer
{
    /**
     * @brief Class for writing capnproto data
     */
    class Proto
    {
      public:
        /**
         * @brief Configuration struct for Capnproto class
         */
        struct Config
        {
            std::string out_filename = "output.proto"; //!< Output binary filename.
            std::size_t buffer_size =
                common::writer_default_buffer_size; //!< Buffer size of the message writer. A small buffer size will
                                                    //!< cause more system calls, thus less performant.
            std::uint64_t num_of_globals = 0;       //!< The number of global parameters.
            // NOLINTNEXTLINE (readability-redundant-member-init)
            std::vector<std::uint64_t> fixed_global_ids = {}; //!< The global fixed parameter IDs.
        };

        /**
         * @brief Constructor with configuration
         * @param config Configuration struct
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
         * @brief Initialization
         */
        [[nodiscard]] auto init() -> VoidError;

        auto add_entrypoint(const auto& entrypoint) -> VoidError;

        /**
         * @brief Getter of the configuration.
         *
         * @return Returns a const reference to the member variable #config_.
         */
        constexpr auto get_config() const -> const Config& { return config_; }

        constexpr auto get_buffer() const -> const std::vector<ClusterEntryPoint>& { return entrypoints_.get_data(); }

        auto write_current_entry() -> ResultError<std::size_t>;

        void close();

        void reset_entrypoints()
        {
            entrypoints_.reset();
            current_n_points_ = 0;
        }

      private:
        Config config_;
        std::ofstream output_file_;
        std::size_t current_n_points_ = 0;
        std::unique_ptr<internal::ProtoMessageWriter> message_writer_;
        internal::Cluster<ClusterEntryPoint> entrypoints_;

        void write_meta_info();
    };

    auto Proto::add_entrypoint(const auto& entrypoint) -> VoidError
    {
        auto& point = entrypoints_.push();
        point = entrypoint;
        return {};
    }
} // namespace centipede::writer
