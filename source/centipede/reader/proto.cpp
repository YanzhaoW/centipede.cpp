#define KJ_STD_COMPAT

#include "proto.hpp"
#include "centipede/data/ValueError.hpp"
#include "centipede/reader/base.hpp"
#include "centipede/util/return_types.hpp"
#include "entry.capnp.h"
#include "proto_message_reader.hpp"
#include <capnp/common.h>
#include <capnp/serialize-packed.h>
#include <cstddef>
#include <memory>
#include <ranges>
#include <utility>

namespace centipede::reader
{
    Proto::Proto(Config config)
        : Base{ config.in_filename }
        , config_{ std::move(config) }
    {
    }

    Proto::~Proto() = default;

    Proto::Proto(Proto&&) = default;
    auto Proto::operator=(Proto&&) -> Proto& = default;

    auto Proto::init_imp() -> VoidError
    {
        message_reader_ = std::make_unique<internal::ProtoMessageReader>(get_file_handle().native_handle());
        return {};
    }

    auto Proto::is_end_of_file() const -> bool { return message_reader_->is_done(); }

    auto Proto::read_one_entry() -> ResultError<std::size_t>
    {
        auto reader = message_reader_->get_new_entry_reader();

        const auto entry = reader.getRoot<common::Entry>();
        const auto in_entrypoints = entry.getEntrypoint();

        const auto read_size_in_words = reader.sizeInWords();
        message_reader_->set_scratch_size(read_size_in_words);

        current_n_points_ = in_entrypoints.size();

        if (entrypoints_.size() < current_n_points_)
        {
            entrypoints_.resize(current_n_points_);
        }

        for (auto [entrypoint_in, entrypoint] :
             std::views::zip(std::views::all(in_entrypoints), entrypoints_ | std::views::take(current_n_points_)))
        {
            entrypoint.reset();

            const auto meas = entrypoint_in.getMeas();
            entrypoint.set_measurement(ValueError<DataType>{ meas.getValue(), meas.getError() });

            const auto local_coefficients = entrypoint_in.getLocalDerivs();
            entrypoint.set_locals(
                local_coefficients |
                std::views::transform([](auto local) -> auto
                                      { return ValueError<DataType>{ local.getValue(), local.getError() }; }));

            const auto global_coefficients = entrypoint_in.getGlobalDerivs();
            entrypoint.set_globals(global_coefficients |
                                   std::views::transform(
                                       [](auto global) -> auto
                                       {
                                           return std::pair{
                                               global.getId(),
                                               ValueError<DataType>{ global.getValue(), global.getError() },
                                           };
                                       }));
        }
        return read_size_in_words * sizeof(capnp::word);
    }

} // namespace centipede::reader
