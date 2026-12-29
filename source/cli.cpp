#include "centipede/cli/application.hpp"
#include "centipede/cli/cxxopts_formatter.hpp" // IWYU pragma: keep
#include "centipede/cli/data_printer.hpp"
#include "centipede/util/return_types.hpp"
#include <cstdio> // IWYU pragma: keep
#include <cstdlib>
#include <cxxopts.hpp>
#include <format>
#include <magic_enum/magic_enum.hpp>
#include <print>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>
#include <string>

using centipede::VoidError;

auto main(int argc, const char* const* argv) -> int
{
    auto args = cxxopts::Options{ "centipede", "Command line interface of centipede project." };

    auto log_level = spdlog::level::info;
    auto input_filename = std::string{};
    auto output_par_filename = std::string{};
    auto config_filename = std::string{};
    auto print_entry_number = 0UZ;

    args.add_options()("h,help", "Print usage");
    args.add_options()("l,log",
                       std::format("Set the log level among: {}", magic_enum::enum_names<spdlog::level::level_enum>()),
                       cxxopts::value(log_level)->default_value(std::string{ magic_enum::enum_name(log_level) }));
    args.add_options()(
        "c,config", "Configuration lua file to be used.", cxxopts::value(config_filename)->default_value("config.lua"));
    args.add_options()(
        "input-filename", "Set the input data filename", cxxopts::value(input_filename)->default_value(""));
    args.add_options()("o,output-filename",
                       "Set the output parameter filename.",
                       cxxopts::value(output_par_filename)->default_value(""));
    args.add_options()("p,print-entry-number",
                       "Print the binary data from the proto data file",
                       cxxopts::value(print_entry_number)->default_value("100"));

    args.parse_positional({ "input-filename" });

    const auto result = args.parse(argc, argv);

    if (result.contains("help"))
    {
        std::println("{}", args.help());
        return EXIT_SUCCESS;
    }

    spdlog::set_level(log_level);

    if (result.contains("print-entry-number"))
    {
        if (not result.contains("input-filename"))
        {
            spdlog::critical("--print-entry-number option requires at least a filename!");
            return EXIT_FAILURE;
        }
        auto printer = centipede::cli::DataPrinter{ {
            .in_filename = input_filename,
            .max_entry_id = 0,
        } };
        if (const auto is_ok = printer.print(); not is_ok)
        {
            spdlog::critical("{}", is_ok.error());
            return EXIT_FAILURE;
        }

        return EXIT_SUCCESS;
    }

    if (not result.contains("config"))
    {
        std::println(stderr, "Error: -c or --config is required!");
        return EXIT_FAILURE;
    }

    auto app = centipede::cli::Application{ {
        .input = { .data_filename = input_filename },
        .output = { .par_filename = output_par_filename },
    } };

    auto is_ok = app.use_config(config_filename)
                     .and_then([&app] -> VoidError { return app.init(); })
                     .and_then([&app] -> VoidError { return app.run(); })
                     .and_then([&app] -> VoidError { return app.save_output(); });

    if (not is_ok)
    {
        spdlog::critical("{}", is_ok.error());
        return EXIT_FAILURE;
    }

    spdlog::info("Application exits successfully!");
    return EXIT_SUCCESS;
}
