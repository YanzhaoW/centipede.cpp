#include "centipede/cli/cxxopts_formatter.hpp" // IWYU pragma: keep
#include "centipede/data/entrypoint.hpp"
#include "centipede/reader/binary.hpp"
#include "centipede/reader/proto.hpp"
#include "centipede/util/common_definitions.hpp"
#include "centipede/writer/binary.hpp"
#include "centipede/writer/proto.hpp"
#include "utils.hpp"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cxxopts.hpp>
#include <format>
#include <functional>
#include <iostream>
#include <iterator>
#include <magic_enum/magic_enum.hpp>
#include <print>
#include <ranges>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#ifdef __APPLE__
#include <os/log.h>
#include <os/signpost.h>
#endif

constexpr auto N_ENTRIES = 4000;
constexpr auto MAX_N_ENTRYPOINTS = 20;
constexpr auto N_LOCALS = 3;
constexpr auto N_GLOBALS = 4;

namespace
{

    using Writers = std::variant<centipede::writer::Binary, centipede::writer::Proto>;
    using Readers = std::variant<centipede::reader::Binary, centipede::reader::Proto>;
    auto get_writer_reader(centipede::common::IO io_type, const std::string& filename) -> std::pair<Writers, Readers>
    {
        switch (io_type)
        {
            using enum centipede::common::IO;
            case binary:
            {
                return std::pair{
                    centipede::writer::Binary{ { .out_filename = filename } },
                    centipede::reader::Binary{ { .in_filename = filename } },
                };
            }
            case proto:
            default:
            {
                return std::pair{
                    centipede::writer::Proto{ { .out_filename = filename } },
                    centipede::reader::Proto{ { .in_filename = filename } },
                };
            }
        }
    }

    using Entries = std::vector<std::vector<centipede::EntryPoint<>>>;
    auto generate_data(std::size_t n_entries) -> Entries
    {

        return std::views::iota(0UZ, n_entries) |
               std::views::transform(
                   [](auto) -> auto
                   {
                       return centipede::test::generate_random_entry_points(
                           MAX_N_ENTRYPOINTS, N_GLOBALS, N_LOCALS, 0.F);
                   }) |
               std::ranges::to<Entries>();
    }

    auto write_data(auto& writer, const Entries& entries) -> int
    {
        auto init_err = writer.init();

        if (not init_err.has_value())
        {
            std::println(stderr, "Error: {}", init_err.error());
            return EXIT_FAILURE;
        }

        for (const auto& entry : entries)
        {
            for (const auto& point : entry)
            {
                auto err = writer.add_entrypoint(point);
                if (not err.has_value())
                {
                    std::println(stderr, "Error: {}", err.error());
                    return EXIT_FAILURE;
                }
            }
            [[maybe_unused]] auto size = writer.write_current_entry();
        }

        writer.close();
        return EXIT_SUCCESS;
    }

    auto read_data(auto& reader, Entries& out) -> int
    {

        auto init_err = reader.init();
        if (not init_err.has_value())
        {
            std::println(stderr, "Reader init Error: {}", init_err.error());
            return EXIT_FAILURE;
        }

        for (const auto& entry : reader)
        {
            auto& out_entry = out.emplace_back();
            std::ranges::copy(entry, std::back_inserter(out_entry));
        }

        if (not reader.is_ok())
        {
            std::println(
                stderr, "Reader reading error at entry {}: {}", reader.get_n_entries(), reader.get_status().message());
            return EXIT_FAILURE;
        }

        if (reader.get_n_entries() == 0U)
        {
            std::println(stderr, "Error: no entries read");
            return EXIT_FAILURE;
        }
        return EXIT_SUCCESS;
    }
} // namespace

auto main(int argc, char** argv) -> int
{

    auto app = cxxopts::Options{ "Testing with simulated data from MPS" };
    const auto write_entries = generate_data(N_ENTRIES);
    auto io_type = centipede::common::IO::proto;
    auto filename = std::string{};

    app.add_options()("h,help", "Print usage");
    app.add_options()("io-format",
                      std::format("Set the IO format: {}", magic_enum::enum_names<centipede::common::IO>()),
                      cxxopts::value(io_type)->default_value(std::string{ magic_enum::enum_name(io_type) }));
    app.add_options()("filename", "Set the filename of input/output file", cxxopts::value(filename));

    auto result = app.parse(argc, argv);

#ifdef __APPLE__
    auto* const log = os_log_create("com.example.myapp", OS_LOG_CATEGORY_POINTS_OF_INTEREST);
#endif

    if (result.contains("help"))
    {
        std::println("{}", app.help());
        return EXIT_SUCCESS;
    }

    auto [writer, reader] = get_writer_reader(io_type, filename);

    auto time_point = std::chrono::steady_clock::now();

#ifdef __APPLE__
    os_signpost_event_emit(log, OS_SIGNPOST_ID_EXCLUSIVE, "Writer begin");
#endif
    if (writer.visit([&write_entries](auto& obj) -> auto { return write_data(obj, write_entries); }) == EXIT_FAILURE)
    {
        return EXIT_FAILURE;
    }
    std::println("Writer successful. Running time: {}",
                 std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - time_point));
    std::cout << std::flush;

#ifdef __APPLE__
    os_signpost_event_emit(log, OS_SIGNPOST_ID_EXCLUSIVE, "Writer complete");
#endif

    auto read_entries = Entries{};

    time_point = std::chrono::steady_clock::now();
#ifdef __APPLE__
    os_signpost_event_emit(log, OS_SIGNPOST_ID_EXCLUSIVE, "Reader Begin");
#endif
    if (reader.visit([&read_entries](auto& obj) -> auto { return read_data(obj, read_entries); }) == EXIT_FAILURE)
    {
        return EXIT_FAILURE;
    }
    std::println("Reader successful. Running time: {}",
                 std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - time_point));
    std::cout << std::flush;

#ifdef __APPLE__
    os_signpost_event_emit(log, OS_SIGNPOST_ID_EXCLUSIVE, "Reader complete");
#endif

    if (read_entries.size() != write_entries.size())
    {
        std::println("Error: Read entries are not in the same size of the write entries! Write: {}, read: {}",
                     write_entries.size(),
                     read_entries.size());
        return EXIT_FAILURE;
    }

    if (not std::ranges::all_of(
            std::views::zip_transform(
                [](const auto& write, const auto& read, auto index) -> bool
                {
                    return std::ranges::all_of(
                        std::views::zip_transform(
                            [index](const auto& write_point, const auto& read_point, auto point_index) -> bool
                            {
                                auto is_equal = write_point == read_point;
                                if (not is_equal)
                                {

                                    std::println("Entrypoint {} in Entry {} contains different \nwrite: {} "
                                                 "\nand read: {}",
                                                 index,
                                                 point_index,
                                                 write_point,
                                                 read_point);
                                }
                                return is_equal;
                            },
                            write,
                            read,
                            std::views::iota(0)),
                        std::identity{});
                },
                write_entries,
                read_entries,
                std::views::iota(0)),
            std::identity{}))
    {
        std::println("Error: Read entries are not equal to write entries");
        return EXIT_FAILURE;
    }
    std::println("Success: Read entries are equal to write entries");
    return EXIT_SUCCESS;
}
