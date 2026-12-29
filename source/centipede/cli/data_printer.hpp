#pragma once

#include "centipede/reader/proto.hpp"
#include "centipede/util/return_types.hpp"
#include <cstddef>
#include <cstdint>
#include <print>
#include <ranges>
#include <string>
#include <utility>

namespace centipede::cli
{
    class DataPrinter
    {
      public:
        struct Config
        {
            std::string in_filename;
            int64_t max_entry_id = 0;
        };

        DataPrinter() = default;
        explicit DataPrinter(Config config)
            : config_{ std::move(config) }
        {
        }

        auto print() -> VoidError
        {
            auto reader = reader::Proto{ { .in_filename = config_.in_filename } };

            if (const auto is_init_ok = reader.init(); not is_init_ok)
            {
                return is_init_ok;
            }

            std::println("==============meta data===================");
            std::println("Centipede version used in the data file: {}", reader.get_input_data_version_str());
            std::println("Number of global parameters: {}", reader.get_num_of_globals());
            std::println("Fixed global parameter indices: {}", reader.get_fixed_global_ids());

            for (const auto& [entry_idx, entry] : std::views::zip(std::views::iota(0UZ), reader))
            {
                if (config_.max_entry_id >= 0 and std::cmp_greater_equal(entry_idx, config_.max_entry_id))
                {
                    break;
                }
                std::println("======== Entry {} begins with {} entrypoints =========", entry_idx, entry.size());
                for (const auto& [point_idx, entrypoint] : std::views::zip(std::views::iota(0UZ), entry))
                {
                    std::println("-------- At entrypoint {} ---------", point_idx);
                    std::println("measurement: {}", entrypoint.get_measurement());
                    std::println("Global coefficients:");
                    std::println("{:<8} | {:<8}", "index", "value");
                    for (const auto& [global_idx, val] : entrypoint.get_globals())
                    {
                        std::println("{:<8} | {:<8}", global_idx, val);
                    }
                    std::println("Local coefficients:");
                    std::println("{:<8} | {:<8}", "index", "value");
                    for (const auto& [local_idx, val] : std::views::zip(std::views::iota(0UZ), entrypoint.get_locals()))
                    {
                        std::println("{:<8} | {:<8}", local_idx, val);
                    }
                }
            }
            return {};
        }

      private:
        Config config_{};
    };
} // namespace centipede::cli
